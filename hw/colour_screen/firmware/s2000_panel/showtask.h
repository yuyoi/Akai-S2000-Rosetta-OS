// Plays the boot screen once on core 1 (free as long as the LCD tap is off), then the home page: that is drawn when something
// changes and otherwise stands still. Sends the picture to the screen strip by strip.
// Core 0 draws every other strip, at the main loop's own priority: the loop (MIDI, phone) keeps getting its turn.
#pragma once
#include <esp_heap_caps.h>
#include <miniz.h>
#include "nv3007.h"
#include "show.h"

extern Screen tft;

namespace showtask {

volatile bool want = false, busy = false, boot = true, still = false;      // boot = play it (again), still = home is on the screen
volatile bool dance = false; char line[17] = "                ";                // dance = that screen instead, line = the S2000's first line
 volatile int fps10 = 0, drawUs = 0; bool ok = false, quick = false;

static TaskHandle_t helper = nullptr, mainTask = nullptr; static volatile int helpStrip; static uint16_t* volatile helpTo;
static inline void swap(uint16_t* p, int h) { uint32_t* w = (uint32_t*)p; for (int i = 0; i < show::W * h / 2; i++) { uint32_t v = w[i]; w[i] = (v & 0x00FF00FF) << 8 | (v >> 8 & 0x00FF00FF); } }
static inline int rows(int s) { return min(show::SH, show::H - s * show::SH); }

static tinfl_decompressor* box = nullptr;                             // the unzipper in the ESP's ROM
static bool unpack(uint8_t* to, uint32_t room, const uint8_t* from, uint32_t len) {
  size_t in = len, out = room; tinfl_init(box);
  return tinfl_decompress(box, from, &in, to, to, &out, TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF) == TINFL_STATUS_DONE && out == room;
}

void help(void*) {
  for (;;) { ulTaskNotifyTake(pdTRUE, portMAX_DELAY); show::core0::strip(helpStrip, helpTo); swap(helpTo, rows(helpStrip)); xTaskNotifyGive(mainTask); }
}

void run(void*) {
  static uint16_t* buf[4] = {}; show::Mem q; int b = 0;
  auto slow = [](size_t n) { return (uint16_t*)heap_caps_malloc(n, MALLOC_CAP_SPIRAM); };
  auto fast = [](size_t n) { return (uint16_t*)heap_caps_malloc(n, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT | MALLOC_CAP_DMA); };
  const size_t S = show::W * show::SH * 2;
  q.pic = (uint8_t*)slow(show::W * show::H * 2); box = (tinfl_decompressor*)fast(sizeof(tinfl_decompressor)); quick = box; if (!box) box = (tinfl_decompressor*)slow(sizeof(tinfl_decompressor));
  ok = q.pic && box; show::unpack = unpack;
  for (auto& x : buf) { x = fast(S); ok = ok && x; }
  mainTask = xTaskGetCurrentTaskHandle(); if (ok) xTaskCreatePinnedToCore(help, "show2", 4096, nullptr, 1, &helper, 0);
  if (!ok) { Serial.println("show: not enough memory"); vTaskDelete(nullptr); }
  show::begin(q);
  uint32_t t0 = 0, n = 0, from = 0; bool in = false, danced = false; // in = our picture is on the screen
  for (;;) {
    if (!want) { busy = false; still = false; in = false; delay(10); continue; }
    if (still && !boot && !show::news && !dance) { busy = false; delay(20); continue; }
    busy = true; if (!want) continue;
    uint32_t now = millis();
    if (boot || !in) { t0 = now - (boot ? 0 : (uint32_t)(show::LEN * 1000) + 1); from = now; n = 0; in = true; boot = false; }
    bool d = dance; if (d != danced) { danced = d; from = now; n = 0; if (d) { show::noteOut = show::noteIn; show::hush = true; } else if (!boot) t0 = now - (uint32_t)(show::LEN * 1000) - 1; }
    show::news = false; still = !d && now - t0 > show::LEN * 1000;          // this picture is the last one for now
    uint32_t a = micros(), wait = 0;
    if (d) show::dance(now, line); else show::frame((now - t0) / 1000.f);
    tft.startWrite();
    for (int s = 0; s < show::STRIPS; s += 2) {                       // two strips at a time, while the two before go out to the screen
      uint16_t *p = buf[b], *p2 = buf[b + 1]; b ^= 2;
      helpStrip = s + 1; helpTo = p2; xTaskNotifyGive(helper);
      show::core1::strip(s, p); swap(p, rows(s));
      ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
      uint32_t c = micros(); tft.waitDMA(); wait += micros() - c;
      tft.pushImageDMA(0, s * show::SH, show::W, rows(s), (lgfx::swap565_t*)p);
      tft.pushImageDMA(0, (s + 1) * show::SH, show::W, rows(s + 1), (lgfx::swap565_t*)p2);
    }
    drawUs = micros() - a - wait;
    tft.waitDMA(); tft.endWrite();
    if (++n, millis() - from >= 2000) { fps10 = n * 10000 / (millis() - from); from = millis(); n = 0; }
    delay(1);
  }
}

void begin() { if (!LCD_TAP) xTaskCreatePinnedToCore(run, "show", 8192, nullptr, 2, nullptr, 1); }
void stop() { want = false; uint32_t t = millis(); while (busy && millis() - t < 500) delay(1); }     // the screen is free after this

}  // namespace showtask
