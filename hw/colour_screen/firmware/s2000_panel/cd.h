// A whole sample CD as the panel's drive. The image stays on a computer: tools/cdserve.py dials in on port 82, and while it is
// connected the Akai sees the CD (read only) instead of the 4 MB drive. Blocks come over Wi-Fi when the Akai asks for them, 32 KB
// at a time, and the next ones are fetched ahead. The Akai just waits: a disk may take its time before the first byte.
// From the computer: "S2KCD1\0\0", blocks (32 bit), 0 (32 bit). Then for every piece number (32 bit) we send, it sends 32 KB.
#pragma once
#include <lwip/sockets.h>
#include <esp_rom_crc.h>
#include "scsi.h"

namespace cd {
constexpr uint32_t PIECE = 32768, PER = PIECE / 512, SLOTS = 24, NONE = ~0u, AHEAD = 3;
struct Slot { volatile uint32_t key = NONE, used = 0; };
static Slot slots[SLOTS]; static uint8_t* mem = nullptr;
static volatile uint32_t want = NONE, ahead = 0, aheadEnd = 0, clock_ = 0, last = NONE, blocks = 0;
static volatile uint32_t loads = 0, loadUs = 0, waits = 0, waitMs = 0, longest = 0, broken = 0, refused = 0;
static volatile bool in = false; static TaskHandle_t job = nullptr; static int line = -1;

static int find(uint32_t k) { for (uint32_t i = 0; i < SLOTS; i++) if (slots[i].key == k) return i; return -1; }

// the SCSI task: block -> where it is in memory, and how many follow it there. nullptr = the computer is gone or too slow
static const uint8_t* fetch(uint32_t block, uint32_t& n) {
  uint32_t k = block / PER; int s = find(k);
  if (s < 0) {
    uint32_t t = millis(); want = k; waits = waits + 1;
    while ((s = find(k)) < 0) {
      if (!in || millis() - t > 4000) { want = NONE; broken = broken + 1; return nullptr; }
      xTaskNotifyGive(job); vTaskDelay(1);
    }
    t = millis() - t; waitMs = waitMs + t; if (t > longest) longest = t;
  }
  slots[s].used = clock_ = clock_ + 1;
  if (k == last || k == last + 1) { ahead = k + 1; aheadEnd = min(k + 1 + AHEAD, (blocks + PER - 1) / PER); xTaskNotifyGive(job); }       // it reads on: be there first
  last = k; n = PER - block % PER;
  return mem + s * PIECE + block % PER * 512;
}

static bool all(uint8_t* p, uint32_t n) {
  while (n) { int g = recv(line, p, n, 0); if (g <= 0) return false; p += g; n -= g; }
  return true;
}
static bool load(uint32_t k) {
  uint32_t t = micros(); int s = 0;
  for (uint32_t i = 1; i < SLOTS; i++) if (slots[i].key == NONE ? slots[s].key != NONE : slots[s].key != NONE && slots[i].used < slots[s].used) s = i;
  slots[s].key = NONE;
  if (send(line, &k, 4, 0) != 4 || !all(mem + s * PIECE, PIECE)) return false;
  slots[s].used = clock_; slots[s].key = k;                            // the key last: from here the SCSI task may use it
  loads = loads + 1; loadUs = loadUs + (micros() - t); return true;
}
static void out() { in = false; scsi::disk.fetch = nullptr; delay(20); for (auto& s : slots) s.key = NONE; want = last = NONE; ahead = aheadEnd = 0; }

static void serve() {                                                 // one computer, until it hangs up
  struct { char magic[8]; uint32_t blocks, zero; } h;
  if (!all((uint8_t*)&h, sizeof h) || memcmp(h.magic, "S2KCD1\0", 8) || h.blocks < 64 || h.blocks > 1u << 21) { refused = refused + 1; return; }
  if (!mem) mem = (uint8_t*)heap_caps_malloc(SLOTS * PIECE, MALLOC_CAP_SPIRAM);
  if (!mem) { refused = refused + 1; return; }
  while (scsi::driveActive(1500)) delay(50);
  loads = loadUs = waits = waitMs = longest = broken = 0; blocks = h.blocks; scsi::disk.many = h.blocks; in = true; scsi::disk.fetch = fetch; scsi::turn(true);
  for (;;) {
    ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(200));
    for (;;) {
      uint32_t k = want;
      if (k != NONE && find(k) >= 0) { want = NONE; k = NONE; }
      if (k == NONE) { for (uint32_t a = ahead; a < aheadEnd; a++) if (find(a) < 0) { k = a; break; } }
      if (k == NONE) break;
      if (!load(k)) return;
    }
    char c; int g = recv(line, &c, 1, MSG_PEEK | MSG_DONTWAIT);
    if (!g || (g < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) return;
  }
}
static void task(void*) {
  int door = -1;
  for (;;) {
    if (door < 0) {
      door = socket(AF_INET, SOCK_STREAM, 0); int yes = 1; setsockopt(door, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
      sockaddr_in a = {}; a.sin_family = AF_INET; a.sin_port = htons(82); a.sin_addr.s_addr = htonl(INADDR_ANY);
      if (door < 0 || bind(door, (sockaddr*)&a, sizeof a) || listen(door, 1)) { if (door >= 0) close(door); door = -1; delay(2000); continue; }
    }
    line = accept(door, nullptr, nullptr);
    if (line < 0) { close(door); door = -1; delay(500); continue; }
    int yes = 1, idle = 5, gap = 2, cnt = 3; timeval t = {3, 0};
    setsockopt(line, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof yes); setsockopt(line, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t); setsockopt(line, SOL_SOCKET, SO_SNDTIMEO, &t, sizeof t);
    setsockopt(line, SOL_SOCKET, SO_KEEPALIVE, &yes, sizeof yes); setsockopt(line, IPPROTO_TCP, TCP_KEEPIDLE, &idle, sizeof idle);
    setsockopt(line, IPPROTO_TCP, TCP_KEEPINTVL, &gap, sizeof gap); setsockopt(line, IPPROTO_TCP, TCP_KEEPCNT, &cnt, sizeof cnt);      // a computer that just vanishes
    serve(); out(); close(line); line = -1;
  }
}

static String report() {
  char t[260];
  if (!in) { snprintf(t, sizeof t, "no CD in (the 4 MB drive is there), %lu refused, %lu KB of slow memory free\n", (unsigned long)refused, (unsigned long)heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024); return t; }
  snprintf(t, sizeof t, "CD in, %lu MB\n%lu pieces of 32 KB fetched, %lu KB a second over Wi-Fi\nthe Akai waited %lu times, %lu ms in all, %lu ms the longest, %lu given up\n", (unsigned long)blocks / 2048, (unsigned long)loads,
           (unsigned long)(loadUs ? loads * 32ull * 1000000 / loadUs : 0), (unsigned long)waits, (unsigned long)waitMs, (unsigned long)longest, (unsigned long)broken);
  return t;
}
static void begin(WebServer& http) {
  http.on("/cd", [&http] {                                           // ?test=N&at=K: read N pieces from piece K as the Akai would, and say how fast and what came
    String s; uint32_t n = http.arg("test").toInt(), at = http.arg("at").toInt();
    if (n && in && n <= 512 && !scsi::driveActive(1000)) {
      uint32_t sum = 0, t = millis(), got = 0, left; const uint8_t* p;
      for (uint32_t i = 0; i < n && (p = fetch((at + i) * PER, left)); i++, got++) sum = esp_rom_crc32_le(sum, p, PIECE);
      t = millis() - t; char b[90]; snprintf(b, sizeof b, "test: %lu of %lu pieces, %lu KB a second, crc %08lx\n", (unsigned long)got, (unsigned long)n, (unsigned long)(t ? got * 32000 / t : 0), (unsigned long)sum); s = b;
    }
    http.send(200, "text/plain", s + report());
  });
  xTaskCreatePinnedToCore(task, "cd", 4096, nullptr, 3, &job, 0);
}
}  // namespace cd
