// The wave on the dance screen. The panel has no audio input, so it plays along in silence: it finds the program the S2000 shows on
// its own drive, and follows the same samples at the same pitch for every note that went out from here. Notes from another keyboard
// don't pass the panel and are not seen. A program that is not on the drive gets a plain soft tone instead.
// No Arduino code in here: show/dance_host.cpp runs it on a PC.
#pragma once
#include <stdint.h>
#include <string.h>
#include <math.h>

namespace wavebox {
const uint32_t CL = 8192, NC = 512; const int W = 428, LOOK = 300, STEP = 3, VOICES = 16, GROUPS = 99, SAMPLES = 24;      // one dot = 4 samples, the screen = 29 ms
struct Smp { uint8_t name[12]; uint16_t first, head; uint32_t n, from, len; uint8_t root; bool loop, ok; float cents; };
struct Kg { uint8_t lo, hi, att, rel, loud[2]; int8_t smp[2]; float tune; };
struct Voice { const Smp* s; double pos; float step, vol, env, up, down; uint8_t note; bool held; uint32_t born; };

static const uint8_t* mem = nullptr;                                  // the drive's 4 MB
static uint16_t chain[NC]; static uint16_t chained;                   // the pieces of every sample in use, one after the other
static Smp smp[SAMPLES]; static Kg kg[GROUPS]; static Voice voice[VOICES]; static int nSmp, nKg; static uint8_t prog[12]; static bool known;
static float wave[W], power;            // wave: -1..1

static uint16_t u16(uint32_t a) { return mem[a] | mem[a + 1] << 8; }
static uint32_t u32(uint32_t a) { return u16(a) | (uint32_t)u16(a + 2) << 16; }
static uint16_t next(uint16_t c) { return c > 2 && c < NC ? u16(0x70A + 2 * c) : 0xC000; }
static uint8_t code(char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'A' && c <= 'Z') return c - 'A' + 11; if (c >= 'a' && c <= 'z') return c - 'a' + 11; return c == '#' ? 37 : c == '+' ? 38 : c == '-' ? 39 : c == '.' ? 40 : 10; }

// a file of the folder whose list starts at piece `dir`. Returns where its directory line is, 0 = not there
static uint32_t file(uint16_t dir, const uint8_t* name, bool program) {
  for (int k = 0; k < 2 && dir > 2 && dir < NC; k++, dir = next(dir)) for (uint32_t e = dir * CL; e + 24 <= (dir + 1u) * CL; e += 24) {
    uint8_t t = mem[e + 16]; if (program ? t == 0x70 || t == 0xF0 : t == 0x73 || t == 0xF3) if (!memcmp(mem + e, name, 12)) return e;
  }
  return 0;
}
static int addSample(uint16_t dir, const uint8_t* name) {
  for (int i = 0; i < nSmp; i++) if (!memcmp(smp[i].name, name, 12)) return smp[i].ok ? i : -1;
  if (nSmp >= SAMPLES) return -1;
  Smp& s = smp[nSmp]; memset(&s, 0, sizeof s); memcpy(s.name, name, 12); int me = nSmp++;
  uint32_t e = file(dir, name, false); if (!e) return -1;
  uint32_t size = mem[e + 17] | mem[e + 18] << 8 | mem[e + 19] << 16; s.head = mem[e + 16] == 0xF3 ? 192 : 150; s.first = chained;
  uint32_t have = 0; for (uint16_t c = u16(e + 20); have < size && c > 2 && c < NC && chained < NC; c = next(c)) { chain[chained++] = c; have += CL; }
  if (have < size || size < s.head + 16u) return -1;
  uint32_t h = chain[s.first] * CL; s.n = u32(h + 26); if (s.n > (size - s.head) / 2) s.n = (size - s.head) / 2; if (s.n < 8) return -1;
  s.root = mem[h + 2]; s.cents = (int16_t)u16(h + 20) / 2.56f; uint32_t at = u32(h + 38), len = u32(h + 44);
  s.loop = mem[h + 19] < 2 && mem[h + 16] && len >= 8 && len <= at && at <= s.n; s.from = at - len; s.len = len; s.ok = true; return me;
}
static inline int16_t peek(const Smp& s, uint32_t i) { uint32_t b = s.head + 2 * i; const uint8_t* p = mem + chain[s.first + b / CL] * CL + b % CL; return (int16_t)(p[0] | p[1] << 8); }

// text = the S2000's first line: on its home page it starts with the program's name. Any other page: the last one stays
static uint8_t miss[12] = {255};
static void follow(const char* text) {
  uint8_t n[12]; for (int i = 0; i < 12; i++) n[i] = code(text[i]);
  if (!mem || (known && !memcmp(n, prog, 12)) || !memcmp(n, miss, 12)) return;
  for (int v = 0; v < 100; v++) {
    uint32_t a = 0xCA + 16 * v; if (!u16(a + 12)) continue;
    uint16_t dir = u16(a + 14); uint32_t e = file(dir, n, true); if (!e) continue;
    uint32_t size = mem[e + 17] | mem[e + 18] << 8 | mem[e + 19] << 16, head = mem[e + 16] == 0xF0 ? 192 : 150, got = 0;      // the header, and every keygroup: 192 bytes in the S2000's own files, 150 in S1000 ones
    uint16_t c = u16(e + 20);
    uint16_t pc[3]; while (got < 3 * CL && got < size && c > 2 && c < NC) { pc[got / CL] = c; got += CL; c = next(c); }      // 99 keygroups fit in three pieces
    auto f = [&](uint32_t k) { return mem[pc[k / CL] * CL + k % CL]; };
    if (got < size) size = got; if (size < head + 150) continue;
    for (auto& x : voice) x.s = nullptr;
    nSmp = nKg = 0; chained = 0;
    for (uint32_t k = head; k + 150 <= size && nKg < GROUPS && f(k) == 2; k += head) {
      Kg& g = kg[nKg]; g.lo = f(k + 3); g.hi = f(k + 4); g.tune = (int8_t)f(k + 6) + (int8_t)f(k + 5) / 100.f; g.att = f(k + 12); g.rel = f(k + 15); g.smp[0] = g.smp[1] = -1;
      for (int z = 0; z < 2; z++) if (f(k + 34 + 24 * z) != 10) { uint8_t nm[12]; for (int i = 0; i < 12; i++) nm[i] = f(k + 34 + 24 * z + i); g.smp[z] = addSample(dir, nm); g.loud[z] = (int8_t)f(k + 50 + 24 * z) + 50; }
      nKg++;
    }
    memcpy(prog, n, 12); known = true; return;
  }
  memcpy(miss, n, 12);                                                // looked once, don't look again for the same text
}
static void forget() { known = false; miss[0] = 255; }                              // the drive changed

static void start(const Smp* s, float semis, float vol, uint8_t att, uint8_t rel, uint8_t note) {
  Voice* v = voice; for (auto& x : voice) { if (!x.s) { v = &x; break; } if (x.env * x.vol * (x.held ? 4 : 1) < v->env * v->vol * (v->held ? 4 : 1)) v = &x; }
  static uint32_t n = 0; v->s = s; v->pos = 0; v->step = powf(2, semis / 12); v->vol = vol; v->env = 0; v->note = note; v->held = true; v->born = ++n;
  v->up = 1 / (.004f + .00012f * att * att); v->down = 2.5f / (.02f + .0003f * rel * rel);      // seconds, close to what the S2000 does
}
static const Smp PLAIN = {};                                         // stands for "a plain tone"
static void note(uint8_t n, uint8_t vel) {
  if (!vel) { for (auto& v : voice) if (v.s && v.note == n) v.held = false; return; }
  float vol = vel / 127.f;
  if (!known || !mem) { start(&PLAIN, n - 60, vol * .6f, 5, 45, n); return; }
  for (int i = 0; i < nKg; i++) if (n >= kg[i].lo && n <= kg[i].hi) {
    int z = kg[i].smp[0] >= 0 ? 0 : 1; if (kg[i].smp[z] < 0) continue;   // of a left and right pair one side is enough for a picture
    const Smp& s = smp[kg[i].smp[z]]; start(&s, n - s.root + kg[i].tune + s.cents / 100, vol * powf(10, ((int)kg[i].loud[z] - 50) / 80.f), kg[i].att, kg[i].rel, n);
  }
}
static void quiet() { for (auto& v : voice) v.held = false; }

static void HOT run(float dt) {                                       // dt = seconds since the last picture: move on, then draw what sounds now
  const int L = W + LOOK; static int32_t mix[W + LOOK]; memset(mix, 0, sizeof mix); bool any = false;
  for (auto& v : voice) {
    if (!v.s) continue;
    const bool plain = v.s == &PLAIN; const Smp& s = *v.s; v.pos += dt * 44100 * v.step;
    if (v.held) { v.env += dt * v.up; if (v.env > 1) v.env = 1; } else { v.env *= expf(-dt * v.down); if (v.env < .004f) { v.s = nullptr; continue; } }
    if (plain) { if (v.held) v.vol *= expf(-dt * .5f); while (v.pos > 44100 * 60.) v.pos -= 44100 * 60.; }
    else if (s.loop) { uint32_t end = s.from + s.len; if (v.pos >= end) v.pos = s.from + fmod(v.pos - s.from, s.len); }
    else if (v.pos >= s.n) { v.s = nullptr; continue; }
    any = true; int g = (int)(v.env * v.vol * 256); float st = v.step * STEP;
    if (plain) { float w = 6.2831853f * 261.63f / 44100; for (int i = 0; i < L; i++) { float a = fmodf((float)fmod(v.pos * w, 6.283185307) + i * st * w, 6.2831853f); mix[i] += (int)((sinf(a) + .3f * sinf(2 * a)) * 12000) * g >> 8; } continue; }
    uint32_t a = (uint32_t)v.pos, f = (uint32_t)((v.pos - a) * 65536), sa = (uint32_t)st, sf = (uint32_t)((st - sa) * 65536), end = s.loop ? s.from + s.len : s.n;
    for (int i = 0; i < L; i++) {
      if (a >= end) { if (!s.loop) break; a -= s.len; if (a >= end) a = s.from; }
      mix[i] += peek(s, a) * g >> 8; f += sf; a += sa + (f >> 16); f &= 65535;
    }
  }
  // hold it still like a scope: begin where a smoothed copy of it crosses zero on the way up, the steepest place
  int best = 0; float top = 0, lo = 0, was = 0;
  if (any) { for (int i = 0; i < 24; i++) lo += (mix[i] - lo) * .12f; for (int i = 0; i < LOOK; i++) { was = lo; lo += (mix[i] - lo) * .12f; if (was < 0 && lo >= 0 && lo - was > top) { top = lo - was; best = i; } } }
  static float gain = 1 / 30000.f; float peak = 1, e = 0; for (int i = 0; i < W; i++) { float x = fabsf((float)mix[best + i]); if (x > peak) peak = x; e += x; }
  for (int k = 0; k < 2; k++) { int32_t l = mix[best]; for (int i = best; i < best + W - 1; i++) { int32_t c = mix[i]; mix[i] = (l + 2 * c + mix[i + 1]) / 4; l = c; } }      // a calm line
  float want = .95f / (peak > 14000 ? peak : 14000); gain += (want - gain) * (want < gain ? .6f : .04f);      // quiet sounds stay smaller
  for (int i = 0; i < W; i++) { float y = mix[best + i] * gain; wave[i] = y > 1 ? 1 : y < -1 ? -1 : y; }
  power += ((any ? fminf(1, e / W * gain * 2.4f) : 0) - power) * .35f;
}
}  // namespace wavebox

// Finds the beat in the notes you play, and keeps it going when you stop
namespace beat {
static float bpm = 100, at = 0;                                       // at: 0..8 beats
static uint32_t last = 0; static float gap[4]; static int n = 0;
static float fold(float s) { while (s > 60 / 72.f) s /= 2; while (s < 60 / 144.f) s *= 2; return s; }      // seconds -> one beat between 72 and 144 a minute
static void nudge(float k) { float f = at - floorf(at + .5f); at -= f * k; if (at < 0) at += 8; }           // the nearest beat is now
static void hit(uint32_t ms) {
  uint32_t d = ms - last; if (last && d < 90) return;                  // a chord is one hit
  last = ms; if (d > 5000) { n = 0; nudge(1); return; }
  gap[n++ & 3] = fold(d / 1000.f);
  if (n >= 3) {
    float s = 0; int m = n < 4 ? n : 4; bool same = true; for (int i = 0; i < m; i++) s += gap[i] / m; for (int i = 0; i < m; i++) same &= fabsf(gap[i] - s) < s * .09f;
    if (same) { bpm += (60 / s - bpm) * .6f; nudge(.6f); return; }
  }
}
static void tap(uint32_t ms) {                                        // the button on the phone: this is the beat, no guessing
  static uint32_t t[5]; static int k = 0; if (k && ms - t[(k - 1) % 5] > 1500) k = 0;
  t[k++ % 5] = ms; if (k >= 3) { int m = k < 5 ? k : 5; float b = 60000.f * (m - 1) / (ms - t[(k - m) % 5]); if (b > 50 && b < 190) bpm = b; }
  nudge(1); last = 0; n = 0;
}
static void run(float dt) { at += dt * bpm / 60; while (at >= 8) at -= 8; }
}  // namespace beat
