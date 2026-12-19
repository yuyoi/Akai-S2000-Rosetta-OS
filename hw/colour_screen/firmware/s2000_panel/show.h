// The boot screen (her Mk1 model drawn live in 3D: a little dance, then a hug) and the home page. Drawn in strips of 18 lines,
// so the picture never needs a whole frame of fast memory. No Arduino code in here: show/host.cpp runs it on a PC.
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
#if __has_include("her_mesh.h")
#include "her_mesh.h"
#else                                                // her model is private: without it the show runs without her
#define HER_V 1
#define HER_T 0
#define HER_FACE 0
#define HER_POSES 15
static const int16_t herPos[3] = {0}; static const int8_t herNor[3] = {0}; static const uint16_t herUv[2] = {0}, herTri[3] = {0};
static const uint8_t herMat[1] = {0}, herTex0[1] = {0}, herTex2[1] = {0}, herTex3[1] = {0}, herFace[1] = {0}, herFaceS[1] = {0}; static const uint32_t herPal[256] = {0}, herFacePal[128] = {0};
#endif

namespace show {

const int W = 428, H = 142, SH = 18, STRIPS = 8;
struct Vtx { int16_t x, y; uint16_t z; uint8_t s, pad; };            // 1/16 pixel, nearness (0 = too near), light
struct Her { const int16_t* pos; const int8_t* nor; const uint16_t *uv, *tri; const uint8_t *mat, *tex[4], *faceS; };   // copied to faster memory on the ESP
static Her hm = {herPos, herNor, herUv, herTri, herMat, {herTex0, herFace, herTex2, herTex3}, herFaceS};
static uint32_t us[5];                                                // where the time goes: turn, background, her, ink, text
struct Mem { Vtx* v; uint16_t* bin[STRIPS]; uint16_t* z[2]; };         // a z picture per core: SH + 1 lines, the first one is the line above the strip
static Mem m;
static uint16_t nbin[STRIPS];
static uint16_t pal5[3][256], palF[3][256];                                        // normal, in shadow, catching the light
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
struct Cam { float yaw, pitch, dist, f, ty, cx, cy; };                // dist = from her middle, ty = the height it looks at (she is 1.79 tall)
static int poseA, poseB, look; static float poseK; static bool far_;  // between which two poses, and which of her faces
const float NEAR = .17f;

static void HOT transform(const Cam& c) {
  float sy = sinf(c.yaw), cy = cosf(c.yaw), sp = sinf(c.pitch), cp = cosf(c.pitch);
  const float kb = poseK / 16000.f, ka = (1 - poseK) / 16000.f, nb = poseK / 127, na = (1 - poseK) / 127;
  const int16_t *pa = hm.pos + poseA * HER_V * 3, *pb = hm.pos + poseB * HER_V * 3; const int8_t *qa = hm.nor + poseA * HER_V * 3, *qb = hm.nor + poseB * HER_V * 3;
  for (int i = 0; i < STRIPS; i++) nbin[i] = 0;
  for (int i = 0; i < HER_V; i++, pa += 3, pb += 3, qa += 3, qb += 3) {
    float X = pa[0] * ka + pb[0] * kb, Y = pa[1] * ka + pb[1] * kb - c.ty, Z = pa[2] * ka + pb[2] * kb, nx = qa[0] * na + qb[0] * nb, ny = qa[1] * na + qb[1] * nb, nz = qa[2] * na + qb[2] * nb;
    float x = X * cy + Z * sy, z = Z * cy - X * sy, n = nx * cy + nz * sy, o = nz * cy - nx * sy;
    float y = Y * cp - z * sp, dd = c.dist - (z * cp + Y * sp), oo = o * cp + ny * sp, nn = ny * cp - o * sp;
    Vtx& v = m.v[i];
    if (dd < NEAR) { v.z = 0; continue; }                             // behind the glass: its triangles are left out
    float q = 1 / dd;
    v.x = (int16_t)((c.cx + c.f * x * q) * 16); v.y = (int16_t)((c.cy - c.f * y * q) * 16); v.z = (uint16_t)(NEAR * q * 65000);
    float l = n * -.40f + nn * .50f + oo * .77f; l = l * .5f + .5f; int si = (int)(l * 235); if (si < 0) si = 0;
    float r = 1 - fabsf(oo); if (r > .77f && si > 150) si = 255; v.s = si;        // 255 = the light on her hair
  }
  for (int t = 0; t < HER_T; t++) {
    const Vtx &a = m.v[hm.tri[t * 3]], &b = m.v[hm.tri[t * 3 + 1]], &d = m.v[hm.tri[t * 3 + 2]];
    if (!a.z || !b.z || !d.z) continue;
    int32_t area = (b.x - a.x) * (d.y - a.y) - (b.y - a.y) * (d.x - a.x);
    if (area == 0 || (area < 0 && hm.mat[t] < 2)) continue;           // the body has an inside, the hair is single sheets
    int lo = a.y, hi = a.y, xl = a.x, xh = a.x;
    if (b.y < lo) lo = b.y; if (d.y < lo) lo = d.y; if (b.y > hi) hi = b.y; if (d.y > hi) hi = d.y;
    if (b.x < xl) xl = b.x; if (d.x < xl) xl = d.x; if (b.x > xh) xh = b.x; if (d.x > xh) xh = d.x;
    if (hi < 0 || lo >= H * 16 || xh < 0 || xl >= W * 16) continue;
    int s0 = lo < 0 ? 0 : lo / (SH * 16), s1 = (hi + 16) / (SH * 16); if (s1 >= STRIPS) s1 = STRIPS - 1;
    for (int s = s0; s <= s1; s++) m.bin[s][nbin[s]++] = t;
  }
}

// ---------------------------------------------------------------- the home page: what the Akai tells us, nothing made up
struct Page { char name[17] = "S2000", sub[25] = "WAITING FOR THE AKAI"; int8_t knob[4] = {-1, -1, -1, -1};      // 0-99, -1 = not known
              uint8_t wave[412] = {0}, key[24] = {0}; bool sound = false; };                                     // key: 0 = not known, 1-33 = green to orange
static Page page; static volatile bool news = false;                  // set news after changing the page: it is drawn once, then stands still

// ---------------------------------------------------------------- act 0 = boot, act 1 = home
const float D = 2.6f, T1 = D + 2.65f, LEN = T1 + .45f;                // D = how long she dances before the hug
static float t; static Cam cam;
static inline float ramp(float a, float b) { return ease((t - a) / (b - a)); }

static void begin(const Mem& mem) {
  m = mem;
  for (int i = 0; i < 256; i++) { uint16_t c = hex(herPal[i]); pal5[0][i] = c; pal5[1][i] = mix(c, 0x3A14, 12); pal5[2][i] = mix(c, 0xFFFF, 10); }
  for (int i = 0; i < 256; i++) { uint16_t c = hex(herFacePal[i & 127]); palF[0][i] = c; palF[1][i] = mix(c, 0x3A14, 5); palF[2][i] = c; }    // her face stays light
}
static int blink(float s) { float b = fmodf(s, 3.4f); return b < .07f || (b > .16f && b < .23f) ? 3 : b < .16f ? 4 : 0; }      // half, shut, half

static float open_;                                                   // 1 = the whole picture, 0 = black
static void frame(float seconds) {                                    // once per picture, before the strips
  t = fminf(seconds, LEN); act = t < T1 ? 0 : 1;
  float idle = .5f + .5f * sinf(t * 1.7f); poseA = 10; poseB = 11; poseK = idle; look = blink(t + 1);
  if (act == 0) {
    float s = ramp(D + 1.2f, D + 2.4f), in = ramp(D + 1.4f, D + 2.6f);      // the dark closes around you as she gets close
    float bar = t * 2, d = ramp(0, .5f) * (1 - ramp(D + .6f, D + 1.3f)), hit = expf(-4 * (bar - (int)bar)) * d;      // the dance: 120 a minute
    poseK = idle + (.5f + .5f * sinf(bar * 3.1416f) - idle) * d;
    if (s > 0 && s < 1) {                                             // out of the standing pose, then step by step into the hug
      float k = s * 9; poseA = (int)k; poseB = poseA < 9 ? poseA + 1 : 9; poseK = k - poseA; if (poseA == 0) poseA = idle > .5f ? 11 : 10;
    } else if (s >= 1) { poseA = 9; poseB = 13; poseK = 0; }
    if (t > D + 1) look = 1; if (t > D + 2.02f) look = t < D + 2.08f ? 3 : 2;
    cam = {.34f * sinf(bar * 1.5708f) * d, .0f, 1.45f - in * .60f, 300, 1.50f + in * .04f - hit * .018f, 322 - 108 * in + 9 * sinf(bar * 1.5708f) * d, 72};
  }
  open_ = act == 0 ? fminf(ramp(0, .35f), 1 - ramp(D + 1.95f, D + 2.42f)) : ramp(T1, T1 + .4f);
  far_ = cam.dist > .95f;
  uint32_t c0 = CLOCK(); if (act == 0) transform(cam); us[0] = CLOCK() - c0; us[1] = us[2] = us[3] = us[4] = 0;
}

#ifndef SAW                                          // host.cpp uses these to find the triangles that are never seen
#define SAW(z, t)
#define SEEN(z)
#endif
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
