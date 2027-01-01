// The 303's clock (page /303 with S2000 OUT on). The steps run HERE, like the drums (seq.h): a phone's timers and its
// Wi-Fi wobble by tens of ms (an old tablet made the riff limp), the panel's clock does not.
// From the page (socket text): "303" (a 303 page opened)
//   "bass BPM10 CH LEN  T1 .. TLEN"   T = "r" rest, "t0"/"t1" tie, "N,V,0"/"N,V,1" note N at velocity V.
//     The last digit of a tie or a note = 1: it is still held when the next step comes (a slide, or a tie follows).
//     A note may carry a 4th number, "N,V,H,D": CC 75 (DECAY) = D goes out just before it (DEVILFISH on the page: accents get
//     their own decay). Without it the page's DECAY knob is the only CC 75.
//     The page works out note, octave, TUNE and ACCENT; the panel only keeps time and does the MIDI order below.
//   "bplay"   "bstop"
// To the 303 pages: "brun 1" / "brun 0", "bstep K" (steps since PLAY).
// The MIDI is the order Rosetta 0.39C asks for (as page_303 sent it before): a new note = CC 65 0 (no slide), note on;
// a slide = CC 65 127, the new note on, then the old one off; the same note again while held: nothing, it rings on;
// a note that is not held lets go 55% into its step; STOP = note off, CC 65 0, CC 121 0 (the program is itself again).
// The knobs (CC 74 71 12 75) come straight from the page as they turn.
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifndef BASS_HOST
#include "akai.h"
#include <esp_timer.h>
#endif

namespace bass {
struct Step { uint8_t on, n, v, h, d; };              // on: 0 rest, 1 note, 2 tie; d: CC 75 before the note, 255 = none
struct Pat { uint16_t bpm10 = 1200; uint8_t ch = 0, len = 0; Step s[16]; };
struct Out { uint8_t m[8][3]; int n = 0; void add(uint8_t a, uint8_t b, uint8_t c) { if (n < 8) { m[n][0] = a; m[n][1] = b; m[n][2] = c; n++; } } };
struct Voice { int held = -1; };                       // the note the S2000 is holding now

static bool parse(const char* c, Pat& p) {            // "bass ..." -> p; false if anything is off
  char* e; c += 5;
  long b = strtol(c, &e, 10); if (e == c || b < 200 || b > 3000) return false; c = e;
  long ch = strtol(c, &e, 10); if (e == c || ch < 0 || ch > 15) return false; c = e;
  long n = strtol(c, &e, 10); if (e == c || n < 1 || n > 16) return false; c = e;
  Pat q; q.bpm10 = b; q.ch = ch; q.len = n;
  for (int i = 0; i < n; i++) {
    while (*c == ' ') c++;
    Step& s = q.s[i];
    if (*c == 'r') { s = {0, 0, 0, 0, 255}; c++; }
    else if (*c == 't') { c++; if (*c != '0' && *c != '1') return false; s = {2, 0, 0, (uint8_t)(*c - '0'), 255}; c++; }
    else {
      long no = strtol(c, &e, 10); if (e == c || no < 0 || no > 127 || *e != ',') return false; c = e + 1;
      long v = strtol(c, &e, 10); if (e == c || v < 1 || v > 127 || *e != ',') return false; c = e + 1;
      if (*c != '0' && *c != '1') return false; s = {1, (uint8_t)no, (uint8_t)v, (uint8_t)(*c - '0'), 255}; c++;
      if (*c == ',') { c++; long d = strtol(c, &e, 10); if (e == c || d < 0 || d > 127) return false; s.d = d; c = e; }
    }
    if (*c && *c != ' ') return false;
  }
  while (*c == ' ') c++;
  if (*c) return false;
  p = q; return true;
}

// One step: what goes out now, and which note (if any) lets go 55% into the step (-1: none)
static int step(Voice& v, const Pat& p, int i, Out& o) {
  const Step& s = p.s[i]; uint8_t ch = p.ch;
  if (s.on == 2 && v.held >= 0) return s.h ? -1 : v.held;                   // a tie: nothing new, it rings on
  if (s.on != 1) { if (v.held >= 0) { o.add(0x80 | ch, v.held, 0); v.held = -1; } return -1; }
  int old = v.held;
  if (old != s.n) { v.held = s.n; o.add(0xB0 | ch, 65, old < 0 ? 0 : 127); if (s.d < 128) o.add(0xB0 | ch, 75, s.d); o.add(0x90 | ch, s.n, s.v); if (old >= 0) o.add(0x80 | ch, old, 0); }
  return s.h ? -1 : s.n;
}
static void let(Voice& v, uint8_t ch, int n, Out& o) { if (v.held == n) { o.add(0x80 | ch, n, 0); v.held = -1; } }
static void rest(Voice& v, uint8_t ch, Out& o) { if (v.held >= 0) o.add(0x80 | ch, v.held, 0); v.held = -1; o.add(0xB0 | ch, 65, 0); o.add(0xB0 | ch, 121, 0); }

// The clock's steps, in microseconds. tick() = everything up to and including step k at `grid`, in time order:
// at(t) waits for time t (false = STOP came: give up, nothing of it happened), out(t, o) sends o. Then grid moves one 16th on.
// What the S2000 holds only changes once it was sent: a STOP in between lets go of the right note.
struct Run { Voice v; int offN = -1; int64_t offT = 0; uint8_t ch = 0; bool played = false; };
template <class A, class F> static bool tick(Run& r, const Pat& p, uint32_t k, int64_t& grid, A at, F out) {
  if (r.ch != p.ch && r.played) { if (!at(grid)) return false; Out o; rest(r.v, r.ch, o); r.offN = -1; out(grid, o); }   // a new MIDI channel: let go on the old one
  r.ch = p.ch;
  int64_t dur = 150000000LL / p.bpm10;                                   // one 16th
  if (r.offN >= 0 && r.offT < grid) { if (!at(r.offT)) return false; Out o; let(r.v, r.ch, r.offN, o); r.offN = -1; out(r.offT, o); }
  if (!at(grid)) return false;
  Out o; int n = step(r.v, p, k % p.len, o); r.played = true;
  if (n >= 0) { r.offN = n; r.offT = grid + dur * 55 / 100; }
  out(grid, o);
  grid += dur; return true;
}
static void stopped(Run& r, Out& o) { if (r.played) rest(r.v, r.ch, o); r.played = false; r.offN = -1; }

#ifndef BASS_HOST                                      // the ESP part: the clock task and the socket
static Pat now, next;
static volatile bool fresh = false, run = false;
static volatile uint32_t steps = 0;
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
static TaskHandle_t task = nullptr;
static bool known = false;                             // a pattern came

static void send(const Out& o) { for (int i = 0; i < o.n; i++) akai::push(o.m[i][0], o.m[i][1], o.m[i][2]); }
static void waitUntil(int64_t t) {
  for (;;) {
    int64_t d = t - esp_timer_get_time();
    if (d <= 0 || !run) return;
    if (d > 2500) ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(d / 1000 - 1)); else if (d > 50) esp_rom_delay_us(d - 20); else esp_rom_delay_us(d);
  }
}
static void clock(void*) {
  Run r;
  auto at = [](int64_t t) { waitUntil(t); return (bool)run; };
  auto out = [](int64_t, const Out& o) { send(o); };
  for (;;) {
    if (!run) { Out o; stopped(r, o); send(o); ulTaskNotifyTake(pdTRUE, portMAX_DELAY); continue; }
    uint32_t k = 0; int64_t grid = esp_timer_get_time() + 3000;
    while (run) {
      if (fresh) { portENTER_CRITICAL(&mux); now = next; fresh = false; portEXIT_CRITICAL(&mux); }
      if (!tick(r, now, k, grid, at, out)) break;
      steps = k + 1; k++;
    }
  }
}
static void play(bool on) { if (on && !run) steps = 0; run = on; if (task) xTaskNotifyGive(task); }
static int riff() { return run ? (fresh ? next.ch : now.ch) : -1; }      // the MIDI channel it plays on, -1 = it stands still (midi::gone)
static void begin() { xTaskCreatePinnedToCore(clock, "bass", 4096, nullptr, 4, &task, 1); }

template <class Ws> static bool socket(Ws& ws, uint8_t id, const uint8_t* p, size_t n) {   // true if it was ours
  if (n == 3 && !memcmp(p, "303", 3)) { ws.basses |= 1u << id; String r = run ? "brun 1" : "brun 0"; ws.sendTXT(id, r); return true; }
  if (n > 5 && !memcmp(p, "bass ", 5)) {
    String s((const char*)p, n); Pat q;
    if (parse(s.c_str(), q)) { portENTER_CRITICAL(&mux); next = q; fresh = true; portEXIT_CRITICAL(&mux); known = true; }
    else { String e = "bassbad"; ws.sendTXT(id, e); }
    return true;
  }
  if (n == 5 && !memcmp(p, "bplay", 5)) { if (known) play(true); String r = known ? "brun 1" : "brun 0"; ws.tellBass(r); return true; }
  if (n == 5 && !memcmp(p, "bstop", 5)) { play(false); String r = "brun 0"; ws.tellBass(r); return true; }
  return false;
}
template <class Ws> static void poll(Ws& ws) {          // from loop(): tell the 303 pages where it is
  static uint32_t told = 0;
  if (steps != told && run) { told = steps; String s = "bstep " + String(told - 1); ws.tellBass(s); }
}
#endif
}  // namespace bass
