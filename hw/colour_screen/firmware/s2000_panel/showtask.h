// Plays the boot screen once on core 1 (free as long as the LCD tap is off), then the home page: that is drawn when something
// changes and otherwise stands still. Sends the picture to the screen strip by strip.
// Core 0 draws every other strip, at the main loop's own priority: the loop (MIDI, phone) keeps getting its turn.
#pragma once
#include <esp_heap_caps.h>
#include "nv3007.h"
#include "show.h"

extern Screen tft;

namespace showtask {

volatile bool want = false, busy = false, boot = true, still = false;      // boot = play it (again), still = home is on the screen
 volatile int fps10 = 0, drawUs = 0; bool ok = false, quick = false;

static TaskHandle_t helper = nullptr, mainTask = nullptr; static volatile int helpStrip; static uint16_t* volatile helpTo;
static inline void swap(uint16_t* p, int h) { uint32_t* w = (uint32_t*)p; for (int i = 0; i < show::W * h / 2; i++) { uint32_t v = w[i]; w[i] = (v & 0x00FF00FF) << 8 | (v >> 8 & 0x00FF00FF); } }
static inline int rows(int s) { return min(show::SH, show::H - s * show::SH); }

void help(void*) {
  for (;;) { ulTaskNotifyTake(pdTRUE, portMAX_DELAY); show::core0::strip(helpStrip, helpTo); swap(helpTo + show::W, rows(helpStrip)); xTaskNotifyGive(mainTask); }
}

void run(void*) {
  static uint16_t* buf[4] = {}; show::Mem q; int b = 0;
  auto slow = [](size_t n) { return (uint16_t*)heap_caps_malloc(n, MALLOC_CAP_SPIRAM); };
  auto fast = [](size_t n) { return (uint16_t*)heap_caps_malloc(n, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT | MALLOC_CAP_DMA); };
  const size_t S = show::W * (show::SH + 1) * 2;
  q.v = (show::Vtx*)fast(HER_V * sizeof(show::Vtx));                  // first, while there is one big piece of fast memory
  if (!q.v) q.v = (show::Vtx*)slow(HER_V * sizeof(show::Vtx));
  quick = (uint32_t)q.v < 0x3FD00000 && (uint32_t)q.v >= 0x3FC88000;
  ok = true;
  for (auto& x : q.bin) { x = slow(HER_T * 2 + 2); ok = ok && x; }
  for (auto& x : q.z) { x = fast(S); ok = ok && x; }
  for (auto& x : buf) { x = fast(S); ok = ok && x; }
  ok = ok && q.v;
  mainTask = xTaskGetCurrentTaskHandle(); if (ok) xTaskCreatePinnedToCore(help, "show2", 4096, nullptr, 1, &helper, 0);
  if (!ok) { Serial.println("show: not enough memory"); vTaskDelete(nullptr); }
  auto copy = [](auto& p, size_t n) { void* to = heap_caps_malloc(n, MALLOC_CAP_SPIRAM); if (to) { memcpy(to, p, n); p = (typeof(p))to; } };   // PSRAM is faster than flash
  copy(show::hm.pos, sizeof herPos); copy(show::hm.nor, sizeof herNor); copy(show::hm.uv, sizeof herUv); copy(show::hm.tri, sizeof herTri); copy(show::hm.mat, sizeof herMat);
  copy(show::hm.tex[0], sizeof herTex0); copy(show::hm.tex[1], sizeof herFace); copy(show::hm.tex[2], sizeof herTex2); copy(show::hm.tex[3], sizeof herTex3); copy(show::hm.faceS, sizeof herFaceS);
  show::begin(q);
  uint32_t t0 = 0, n = 0, from = 0; bool in = false;                 // in = our picture is on the screen
  for (;;) {
    if (!want) { busy = false; still = false; in = false; delay(10); continue; }
    if (still && !boot && !show::news) { busy = false; delay(20); continue; }
    busy = true; if (!want) continue;
    uint32_t now = millis();
    if (boot || !in) { t0 = now - (boot ? 0 : (uint32_t)(show::LEN * 1000) + 1); from = now; n = 0; in = true; boot = false; }
    show::news = false; still = now - t0 > show::LEN * 1000;          // this picture is the last one for now
    uint32_t a = micros(), wait = 0;
    show::frame((now - t0) / 1000.f);
    tft.startWrite();
    for (int s = 0; s < show::STRIPS; s += 2) {                       // two strips at a time, while the two before go out to the screen
      uint16_t *p = buf[b], *p2 = buf[b + 1]; b ^= 2;
      helpStrip = s + 1; helpTo = p2; xTaskNotifyGive(helper);
      show::core1::strip(s, p); swap(p + show::W, rows(s));
      ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
      uint32_t c = micros(); tft.waitDMA(); wait += micros() - c;
      tft.pushImageDMA(0, s * show::SH, show::W, rows(s), (lgfx::swap565_t*)(p + show::W));
      tft.pushImageDMA(0, (s + 1) * show::SH, show::W, rows(s + 1), (lgfx::swap565_t*)(p2 + show::W));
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
