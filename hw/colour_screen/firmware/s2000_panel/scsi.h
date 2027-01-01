// The SCSI wires on the ESP. Always: writes down who the Akai calls (listens only). Switched on at /scsi?on=1: answers as a
// hard disk (scsi_target.h). http://<panel>/scsi shows both.
#pragma once
#include <driver/gpio.h>
#include <esp_heap_caps.h>
#include <soc/gpio_reg.h>
#include <WebServer.h>
#include "config.h"
#include "scsi_target.h"
#include "scsi_caller.h"

namespace scsi {

enum { P_DBP = 8, P_ATN = 2, P_BSY = 42, P_ACK = 41, P_RST = 40, P_MSG = 39, P_SEL = 38, P_CD = 48, P_REQ = 47, P_IO = 21 };   // = the table in config.h
constexpr uint32_t hi(int p) { return 1u << (p - 32); }
constexpr uint32_t DATA = 1u << 4 | 1u << 5 | 1u << 6 | 1u << 7 | 1u << 15 | 1u << 16 | 1u << 17 | 1u << 18 | 1u << P_DBP;
static DRAM_ATTR uint32_t pull[256];                                 // which pins go low for a byte, parity included
static volatile bool on = false;

struct Pins {                                                        // open drain: 0 pulls a line low ("on"), 1 lets go
  static inline __attribute__((always_inline)) uint32_t lines() {
    uint32_t h = ~REG_READ(GPIO_IN1_REG), l = ~REG_READ(GPIO_IN_REG);
    return (l >> P_ATN & 1 ? L_ATN : 0) | (h & hi(P_BSY) ? L_BSY : 0) | (h & hi(P_ACK) ? L_ACK : 0) | (h & hi(P_RST) ? L_RST : 0) | (h & hi(P_SEL) ? L_SEL : 0);
  }
  static inline __attribute__((always_inline)) bool io() { return !(REG_READ(GPIO_IN_REG) >> P_IO & 1); }
  static inline __attribute__((always_inline)) uint8_t data(bool& ok) {
    uint32_t l = ~REG_READ(GPIO_IN_REG) & DATA; uint8_t d = (l >> 4 & 15) | (l >> 15 & 15) << 4;                                  // DB0-3 = GPIO 4-7, DB4-7 = 15-18
    ok = l == pull[d]; return d;
  }
  static inline __attribute__((always_inline)) void letGo() { REG_WRITE(GPIO_OUT_W1TS_REG, DATA); }
  static inline __attribute__((always_inline)) void put(uint8_t b) {
    REG_WRITE(GPIO_OUT_W1TS_REG, DATA & ~pull[b]); REG_WRITE(GPIO_OUT_W1TC_REG, pull[b]);
    for (int i = 0; i < 12; i++) __asm__ __volatile__("nop");        // the byte has to stand on the wires 55 ns before REQ
  }
  static inline __attribute__((always_inline)) void next(uint8_t b) { REG_WRITE(GPIO_OUT_W1TS_REG, DATA & ~pull[b]); REG_WRITE(GPIO_OUT_W1TC_REG, pull[b]); }
  static inline __attribute__((always_inline)) uint32_t ackRst() { uint32_t h = ~REG_READ(GPIO_IN1_REG); return (h & hi(P_ACK) ? L_ACK : 0) | (h & hi(P_RST) ? L_RST : 0); }
  static constexpr uint32_t TICKS = 240; static inline __attribute__((always_inline)) uint32_t ticks() { return xthal_get_ccount(); }
  static inline __attribute__((always_inline)) void hiPin(int p, bool low) { REG_WRITE(low ? GPIO_OUT1_W1TC_REG : GPIO_OUT1_W1TS_REG, hi(p)); }
  static void phase(Phase p) { REG_WRITE(p & 1 ? GPIO_OUT_W1TC_REG : GPIO_OUT_W1TS_REG, 1u << P_IO); hiPin(P_CD, p & 2); hiPin(P_MSG, p & 4); }
  static void bsy(bool b) { hiPin(P_BSY, b); }
  static inline __attribute__((always_inline)) void req(bool b) { hiPin(P_REQ, b); }
  static void freeAll() { letGo(); REG_WRITE(GPIO_OUT_W1TS_REG, 1u << P_IO); REG_WRITE(GPIO_OUT1_W1TS_REG, hi(P_REQ) | hi(P_CD) | hi(P_MSG) | hi(P_BSY)); }
  static void settle() { delayMicroseconds(1); }
  static void nap() { vTaskDelay(1); }
  static inline __attribute__((always_inline)) uint32_t us() { return micros(); }
  static uint32_t ms() { return millis(); }
  // ---- for scsi_caller.h: we are the one who calls
  static Phase now() { uint32_t h = ~REG_READ(GPIO_IN1_REG); return (Phase)((io() ? 1 : 0) | (h & hi(P_CD) ? 2 : 0) | (h & hi(P_MSG) ? 4 : 0)); }
  static bool reqOn() { return ~REG_READ(GPIO_IN1_REG) & hi(P_REQ); }
  static bool bsyOn() { return ~REG_READ(GPIO_IN1_REG) & hi(P_BSY); }
  static bool selOn() { return ~REG_READ(GPIO_IN1_REG) & hi(P_SEL); }
  static void ack(bool b) { hiPin(P_ACK, b); }
  static inline volatile bool ours = false;                          // it is us who pulls SEL: not news for the log
  static void sel(bool b) { ours = b; hiPin(P_SEL, b); }
  static void drop() { hiPin(P_ACK, false); hiPin(P_SEL, false); freeAll(); ours = false; }
  static inline portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
  static void hold() { portENTER_CRITICAL(&lock); }                  // about 6 us
  static void resume() { portEXIT_CRITICAL(&lock); }
  static uint8_t raw() { bool ok; return data(ok); }
  static void putRaw(uint8_t b) { REG_WRITE(GPIO_OUT_W1TC_REG, pull[b] & ~(1u << P_DBP)); }
  static void settle0() { for (int i = 0; i < 24; i++) __asm__ __volatile__("nop"); }
};
static Disk<Pins> disk;
static Caller<Pins> caller;
static SemaphoreHandle_t mine = nullptr;
static volatile bool serving = false; static volatile uint32_t servedAt = 0;        // our drive is answering; when it last did

// One command to the Akai, from any task. With the drive on the two take turns: BUS_BUSY = the Akai is talking to our drive.
static Result ask(uint8_t id, const uint8_t* cdb, uint8_t len, const uint8_t* out, uint32_t outLen, uint8_t* in, uint32_t room, uint32_t& got, uint8_t& status) {
  got = 0; status = 0xFF;
  if (serving) return BUS_BUSY;
  xSemaphoreTake(mine, portMAX_DELAY);
  Result r = caller.call(id, cdb, len, out, outLen, in, room, got, status);
  xSemaphoreGive(mine); return r;
}

static bool driveActive(uint32_t within) { return on && (serving || (servedAt && millis() - servedAt < within)); }

// ---- the log
struct Call { uint32_t ms, us, times; uint8_t ids; bool parity, atn, busy; };     // busy = somebody answered
static Call calls[40]; static volatile uint32_t nCalls = 0, resets = 0, edges = 0, resetUs = 0;
static volatile uint32_t calledAt = 0, resetAt = 0;
static TaskHandle_t worker = nullptr;

static void IRAM_ATTR edge(void*) {
  uint32_t l = Pins::lines(), now = micros(); edges = edges + 1;
  static DRAM_ATTR uint32_t was = 0; uint32_t up = l & ~was, down = was & ~l; was = l;
  if (up & L_RST) { resets = resets + 1; resetAt = now; }
  if (down & L_RST) resetUs = now - resetAt;
  if (Pins::ours) return;
  bool calling = (l & (L_SEL | L_BSY | L_RST)) == L_SEL && !Pins::io();
  if (calling && !calledAt) {
    bool ok; uint8_t d = Pins::data(ok);
    Call* last = nCalls ? &calls[(nCalls - 1) % 40] : nullptr;
    if (last && last->ids == d && last->parity == ok && last->atn == !!(l & L_ATN)) last->times++;
    else { Call& c = calls[nCalls % 40]; c.ms = millis(); c.us = 0; c.times = 1; c.ids = d; c.parity = ok; c.atn = l & L_ATN; c.busy = false; nCalls = nCalls + 1; }
    calledAt = now ? now : 1;
  }
  if (calledAt && nCalls && l & L_BSY) calls[(nCalls - 1) % 40].busy = true;
  if (calledAt && !(l & L_SEL)) { calls[(nCalls - 1) % 40].us = now - calledAt; calledAt = 0; }
  if (on && calling && worker) { BaseType_t w = pdFALSE; vTaskNotifyGiveFromISR(worker, &w); if (w) portYIELD_FROM_ISR(); }
}

static void work(void*) {
  for (;;) {
    ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(100));
    if (!on || !disk.called()) continue;
    delayMicroseconds(2);
    if (disk.called()) { serving = true; disk.answer(); servedAt = millis(); serving = false; }
  }
}

static void begin() {
  mine = xSemaphoreCreateMutex();
  for (int b = 0; b < 256; b++) pull[b] = (b & 15) << 4 | (b >> 4) << 15 | (__builtin_popcount(b) & 1 ? 0 : 1u << P_DBP);
  for (auto& p : SCSI) {
    gpio_num_t g = (gpio_num_t)p.gpio; gpio_set_level(g, 1);         // let go BEFORE it becomes an output
    gpio_config_t c = {}; c.pin_bit_mask = 1ull << p.gpio; c.mode = GPIO_MODE_INPUT_OUTPUT_OD; c.pull_down_en = GPIO_PULLDOWN_ENABLE; c.intr_type = GPIO_INTR_DISABLE;
    gpio_config(&c); gpio_set_level(g, 1); gpio_set_drive_capability(g, GPIO_DRIVE_CAP_3);                                           // 110 ohm to 2.85 V = 22 mA when low
  }
  gpio_install_isr_service(0);                                       // "already there" is fine
  for (int p : {P_SEL, P_BSY, P_RST}) { gpio_set_intr_type((gpio_num_t)p, GPIO_INTR_ANYEDGE); gpio_isr_handler_add((gpio_num_t)p, edge, nullptr); gpio_intr_enable((gpio_num_t)p); }
}

constexpr uint32_t DRIVE = 4u << 20;
static bool room() {                                                 // the drive's memory, taken when it is first needed
  if (!disk.mem && (disk.mem = (uint8_t*)heap_caps_calloc(1, DRIVE, MALLOC_CAP_SPIRAM))) disk.blocks = DRIVE / 512;
  return disk.mem;
}
static String turn(bool want) {
  if (want && !room()) return "no room for the 4 MB drive\n";
  if (want && !worker) xTaskCreatePinnedToCore(work, "scsi", 4096, nullptr, 5, &worker, 1);
  on = want; return "";
}

static String report() {
  String s; char t[160];
  snprintf(t, sizeof t, "drive %s, ID %d, %lu KB in memory\nup %lu s, %lu edges, %lu resets (last %lu us), %lu different calls\n\n", on ? "ON" : "off (listening only)", disk.id,
           (unsigned long)disk.blocks / 2, (unsigned long)millis() / 1000, (unsigned long)edges, (unsigned long)resets, (unsigned long)resetUs, (unsigned long)nCalls); s += t;
  uint32_t n = nCalls;
  for (uint32_t i = n > 40 ? n - 40 : 0; i < n; i++) {
    Call c = calls[i % 40]; String ids; for (int b = 0; b < 8; b++) if (c.ids >> b & 1) ids += String(" ") + b;
    snprintf(t, sizeof t, "%8lu ms  IDs%s  parity %s  ATN %s  %lu us  x%lu%s\n", (unsigned long)c.ms, ids.c_str(), c.parity ? "ok" : "WRONG", c.atn ? "yes" : "no", (unsigned long)c.us, (unsigned long)c.times, c.busy ? "  answered" : ""); s += t;
  }
  n = disk.count;
  snprintf(t, sizeof t, "\n%lu commands, %lu bytes with wrong parity, gave up %lu times\n", (unsigned long)n, (unsigned long)disk.parityErrors, (unsigned long)disk.gaveUp); s += t;
  uint32_t k = 0, by = 0, sum[4] = {};                                // reads of a whole cluster that follow each other
  for (uint32_t i = n > 48 ? n - 48 : 0; i < n; i++) { const Note& c = disk.notes[i % 48]; if (c.in == 8192 && c.gap < 100000) { k++; by += c.in; sum[0] += c.gap; sum[1] += c.lead; sum[2] += c.data; sum[3] += c.held; } }
  if (k) { snprintf(t, sizeof t, "%s: 8 KB takes %lu us on the wires (%lu of them waiting for the Akai), %lu before it, %lu between two", disk.fast ? "fast" : "simple", (unsigned long)(sum[2] / k), (unsigned long)(sum[3] / k), (unsigned long)(sum[1] / k), (unsigned long)(sum[0] / k)); s += t;
    snprintf(t, sizeof t, " = %lu KB a second\n", (unsigned long)(by * 1000ull / 1024 * 1000 / (sum[0] + sum[1] + sum[2]))); s += t; }
  for (uint32_t i = n > 48 ? n - 48 : 0; i < n; i++) {
    Note c = disk.notes[i % 48]; String h; for (int b = 0; b < c.len; b++) { snprintf(t, 4, "%02X ", c.cdb[b]); h += t; }
    snprintf(t, sizeof t, "%8lu ms  %-30s status %02X  asc %02X  in %lu  out %lu  gap %lu lead %lu data %lu us\n", (unsigned long)c.ms, h.c_str(), c.status, c.sense, (unsigned long)c.in, (unsigned long)c.out, (unsigned long)c.gap, (unsigned long)c.lead, (unsigned long)c.data); s += t;
  }
  return s;
}

static uint32_t unhex(const String& h, uint8_t* to, uint32_t room) {
  uint32_t n = 0; int half = -1;
  for (char c : h) { int v = c >= '0' && c <= '9' ? c - '0' : (c | 32) >= 'a' && (c | 32) <= 'f' ? (c | 32) - 'a' + 10 : -1; if (v < 0) continue; if (half < 0) half = v; else { if (n < room) to[n++] = half << 4 | v; half = -1; } }
  return n;
}
// /akai?cdb=120000002400&id=6   &out=hex   one raw command to the Akai, the answer in hex (for testing)
static void askPage(WebServer& http) {
  static const char* WHY[] = {"ok", "no answer", "bus busy", "lost it halfway", "odd phase", "wrong parity"};
  static uint8_t out[1024], in[2048]; uint8_t cdb[10] = {}, st; uint32_t got;
  uint32_t len = unhex(http.arg("cdb"), cdb, 10), n = unhex(http.arg("out"), out, sizeof out);
  if (len != 6 && len != 10) { http.send(400, "text/plain", "cdb = 6 or 10 bytes in hex\n"); return; }
  uint32_t t = micros(); Result r = ask(http.hasArg("id") ? http.arg("id").toInt() & 7 : 6, cdb, len, out, n, in, sizeof in, got, st); t = micros() - t;
  String s = String(WHY[r]) + "\nstatus " + st + "\nus " + t + "\nbytes " + got + "\n"; char h[4];
  for (uint32_t i = 0; i < got && i < sizeof in; i++) { snprintf(h, 4, "%02X", in[i]); s += h; }
  http.send(200, "text/plain", s + "\n");
}

static void page(WebServer& http) {
  http.on("/akai", [&http] { askPage(http); });
  http.on("/scsi", [&http] {
    String s;
    if (http.hasArg("id")) { int i = http.arg("id").toInt(); if (i >= 0 && i < 8 && !on) disk.id = i; else s += "ID not changed: 0-7, and only with the drive off\n"; }
    if (http.hasArg("fast")) disk.fast = http.arg("fast") != "0";
    if (http.hasArg("on")) s += turn(true);
    if (http.hasArg("off")) s += turn(false);
    if (http.hasArg("clear")) { nCalls = 0; resets = 0; edges = 0; if (!on) disk.count = 0; }
    http.send(200, "text/plain", s + report());
  });
}
}  // namespace scsi
