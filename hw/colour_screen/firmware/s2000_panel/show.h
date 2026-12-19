// The boot screen (a little dance, then a hug: finished pictures of her from her_clip.h, over a sunset that is drawn live) and the
// home page. Drawn in strips of 18 lines, so the picture never needs a whole frame of fast memory. No Arduino code in here:
// show/back.cpp runs it on a PC.
#pragma once
#ifdef ESP_PLATFORM
#pragma GCC optimize("O3")
#include <esp_attr.h>
#define HOT IRAM_ATTR
#define CLOCK() micros()
#else
#define HOT
#define CLOCK() 0
#endif
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "show_font.h"
#if __has_include("her_clip.h")
#include "her_clip.h"
#else                                                // her pictures are private: without them the sunset runs without her
#define CLIP_N 109
#define CLIP_FPS 30
#endif

namespace show {

const int W = 428, H = 142, SH = 18, STRIPS = 8;
struct Mem { uint8_t* pic; };                                         // the picture of her for this frame: W * H colours, then W * H times how solid (0-15)
static Mem m;
static uint32_t us[5];                                                // where the time goes: unpack, background, her, -, text
static uint16_t pal[256];
static int act;

static inline uint16_t rgb(int r, int g, int b) { return (r & 0xF8) << 8 | (g & 0xFC) << 3 | b >> 3; }
static inline uint16_t hex(uint32_t c) { return rgb(c >> 16 & 255, c >> 8 & 255, c & 255); }
static inline uint16_t mix(uint16_t a, uint16_t b, int k) {           // k 0..32: a -> b
  uint32_t x = (a | (uint32_t)a << 16) & 0x07E0F81F, y = (b | (uint32_t)b << 16) & 0x07E0F81F;
  x = (x + ((y - x) * k >> 5)) & 0x07E0F81F; return x | x >> 16;
}
static inline float clamp01(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
static inline float ease(float x) { x = clamp01(x); return x * x * (3 - 2 * x); }
static inline uint32_t hash(uint32_t v) { v ^= v >> 16; v *= 0x7feb352d; v ^= v >> 15; v *= 0x846ca68b; return v ^ v >> 16; }

// ---------------------------------------------------------------- her
static int sunX = 322, herX, herY, herW, herH;                        // where her picture goes
// UNPACK(to, room, from, length) -> true when it filled exactly `room` bytes; showtask.h brings it
static bool (*unpack)(uint8_t*, uint32_t, const uint8_t*, uint32_t) = nullptr;
static void pickHer(float t) {
  herW = 0;
#ifdef CLIP_H
  int n = (int)(t * CLIP_FPS + .5f); if (n < 0) n = 0; if (n >= CLIP_N) n = CLIP_N - 1;
  const ClipPic& c = clipPic[n]; sunX = c.cx;
  if (unpack && m.pic && unpack(m.pic, c.w * c.h * 2, clipData + c.at, clipPic[n + 1].at - c.at)) { herX = c.x; herY = c.y; herW = c.w; herH = c.h; }
#endif
}

// ---------------------------------------------------------------- the home page: what the Akai tells us, nothing made up
struct Page { char name[17] = "S2000", sub[25] = "WAITING FOR THE AKAI"; int8_t knob[4] = {-1, -1, -1, -1};      // 0-99, -1 = not known
              uint8_t wave[412] = {0}, key[24] = {0}; bool sound = false; };                                     // key: 0 = not known, 1-33 = green to orange
static Page page; static volatile bool news = false;                  // set news after changing the page: it is drawn once, then stands still

// ---------------------------------------------------------------- act 0 = boot, act 1 = home
const float D = 2.6f, T1 = D + 1.04f, LEN = T1 + .45f;               // D = how long she dances before the hug (clip.py has the same numbers)
static float t;
static inline float ramp(float a, float b) { return ease((t - a) / (b - a)); }

static void begin(const Mem& mem) {
  m = mem;
#ifdef CLIP_H
  for (int i = 0; i < 256; i++) pal[i] = hex(clipPal[i]);
#endif
}

static float open_;                                                   // 1 = the whole picture, 0 = black
static void frame(float seconds) {                                    // once per picture, before the strips
  t = fminf(seconds, LEN); act = t < T1 ? 0 : 1;
  open_ = act ? ramp(T1, T1 + .4f) : t < 1 ? ramp(0, .4f) : 1 - ramp(D + .72f, D + 1.02f);
  uint32_t c0 = CLOCK(); if (act == 0) pickHer(t); us[0] = CLOCK() - c0; us[1] = us[2] = us[3] = us[4] = 0;
}

#define CORE 0
namespace core0 {
#include "show_draw.inc"
}
#undef CORE
#define CORE 1
namespace core1 {
#include "show_draw.inc"
}
#undef CORE

}  // namespace show
