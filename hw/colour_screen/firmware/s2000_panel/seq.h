// The drum sequencer's clock (page /drums). The beat runs HERE, not on the phone: phones slow their timers down
// (the 303 on the phone went off after the first loop), and the beat keeps going with the phone locked or gone.
// From the page (socket text):  "seq BPM10 SWING CH N  NOTE LEN MUTE STEPS ..."  (one group per track, STEPS = one hex
//   digit a step: 0 = off, 1-F = loudness, F = 127)   "play"   "stop"
// To every page: the same "seq ..." line when it changes, "run 1" / "run 0", and "step K" (steps since PLAY; a track
//   with LEN steps is at K % LEN).
#pragma once
#include "akai.h"
#include <esp_timer.h>

namespace seq {
const int TRACKS = 16, STEPS = 64;
struct Track { uint8_t note, len, mute; uint8_t v[STEPS]; };   // v = MIDI velocity, 0 = off
struct Pat { uint16_t bpm10 = 1200; uint8_t swing = 50, ch = 0, n = 0; Track t[TRACKS]; };
static Pat now, next;                                // the clock plays `now`; the socket writes `next`, taken at the next step
static volatile bool fresh = false, run = false;
static volatile uint32_t steps = 0;                  // steps sounded since PLAY (the loop tells the pages)
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
static String text;                                  // the last "seq ..." line, for a phone that opens the page later
static TaskHandle_t task = nullptr;
static volatile uint8_t hn[32], hv[32], hw = 0, hr = 0;   // notes for the dance screen: the loop hands them on

static uint8_t vel(char c) {
  int k = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
  return k <= 0 ? 0 : k == 15 ? 127 : k * 8 + 7;
}

static bool take(const char* s) {                    // "seq ..." -> next; false (and nothing changes) if anything is off
  static Pat p; char* e; const char* c = s + 4;
  long b = strtol(c, &e, 10); if (e == c || b < 200 || b > 3000) return false; c = e;
  long sw = strtol(c, &e, 10); if (e == c || sw < 50 || sw > 75) return false; c = e;
  long ch = strtol(c, &e, 10); if (e == c || ch < 0 || ch > 15) return false; c = e;
  long n = strtol(c, &e, 10); if (e == c || n < 0 || n > TRACKS) return false; c = e;
  p.bpm10 = b; p.swing = sw; p.ch = ch; p.n = n;
  for (int i = 0; i < n; i++) {
    Track& t = p.t[i];
    long no = strtol(c, &e, 10); if (e == c || no < 0 || no > 127) return false; c = e;
    long ln = strtol(c, &e, 10); if (e == c || ln < 1 || ln > STEPS) return false; c = e;
    long mu = strtol(c, &e, 10); if (e == c || mu < 0 || mu > 1) return false; c = e;
    while (*c == ' ') c++;
    for (int k = 0; k < ln; k++) { if (!isxdigit((unsigned char)c[k])) return false; t.v[k] = vel(c[k]); }
    c += ln; t.note = no; t.len = ln; t.mute = mu;
  }
  portENTER_CRITICAL(&mux); next = p; fresh = true; portEXIT_CRITICAL(&mux);
  return true;
}

static void waitUntil(int64_t t) {                   // to the microsecond; a STOP wakes it early
  for (;;) {
    int64_t d = t - esp_timer_get_time();
    if (d <= 0 || !run) return;
    if (d > 2500) ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(d / 1000 - 1)); else if (d > 50) esp_rom_delay_us(d - 20); else esp_rom_delay_us(d);
  }
}

static void clock(void*) {
  struct Off { uint8_t s, n; int64_t t; } offs[TRACKS]; int nOff = 0;
  auto sendOff = [&](int i) { akai::push(0x80 | offs[i].s, offs[i].n, 0); uint8_t w = hw; hn[w & 31] = offs[i].n; hv[w & 31] = 0; hw = w + 1; offs[i] = offs[--nOff]; };
  for (;;) {
    if (!run) { while (nOff) sendOff(0); ulTaskNotifyTake(pdTRUE, portMAX_DELAY); continue; }
    uint32_t k = 0; int64_t grid = esp_timer_get_time() + 3000;
    while (run) {
      if (fresh) { portENTER_CRITICAL(&mux); now = next; fresh = false; portEXIT_CRITICAL(&mux); }
      int64_t dur = 150000000LL / now.bpm10;                             // one 16th, in microseconds
      int64_t when = grid + ((k & 1) ? dur * (now.swing * 2 - 100) / 100 : 0);   // swing 50 = straight, 66 = triplets
      for (;;) {                                                         // the note-offs that fall before this step
        int f = -1; for (int i = 0; i < nOff; i++) if (offs[i].t < when && (f < 0 || offs[i].t < offs[f].t)) f = i;
        if (f < 0) break; waitUntil(offs[f].t); sendOff(f);
      }
      waitUntil(when); if (!run) break;
      uint8_t ch = now.ch; int64_t gate = min<int64_t>(dur / 2, 80000);
      for (int i = 0; i < now.n; i++) {
        const Track& t = now.t[i]; uint8_t v = t.v[k % t.len];
        if (!v || t.mute) continue;
        for (int j = 0; j < nOff; j++) if (offs[j].n == t.note && offs[j].s == ch) { sendOff(j); break; }   // the same drum again: let go first
        akai::push(0x90 | ch, t.note, v);
        if (nOff < TRACKS) offs[nOff++] = {ch, t.note, when + gate};
        uint8_t w = hw; hn[w & 31] = t.note; hv[w & 31] = v; hw = w + 1;
      }
      steps = k + 1; k++; grid += dur;
    }
  }
}

static void play(bool on) { if (on && !run) steps = 0; run = on; if (task) xTaskNotifyGive(task); }
static void begin() { xTaskCreatePinnedToCore(clock, "seq", 4096, nullptr, 4, &task, 1); }

template <class Ws> static bool socket(Ws& ws, uint8_t id, const uint8_t* p, size_t n) {   // true if it was ours
  if (n == 5 && !memcmp(p, "drums", 5)) {             // a drum page opened
    ws.drums |= 1u << id;
    if (text.length()) { String t = text; ws.sendTXT(id, t); }
    String r = run ? "run 1" : "run 0"; ws.sendTXT(id, r); return true;
  }
  if (n > 4 && !memcmp(p, "seq ", 4)) {
    String s((const char*)p, n);
    if (take(s.c_str())) { text = s; ws.tellDrums(text); } else { String e = "seqbad"; ws.sendTXT(id, e); }
    return true;
  }
  if (n == 4 && !memcmp(p, "play", 4)) { if (now.n || fresh) play(true); String r = "run 1"; ws.tellDrums(r); return true; }
  if (n == 4 && !memcmp(p, "stop", 4)) { play(false); String r = "run 0"; ws.tellDrums(r); return true; }
  return false;
}
template <class Ws> static void poll(Ws& ws, void (*heard)(uint8_t, uint8_t)) {   // from loop(): tell the pages where it is
  static uint32_t told = 0;
  if (steps != told && run) { told = steps; String s = "step " + String(told - 1); ws.tellDrums(s); }
  while (hr != hw) { uint8_t r = hr; if (heard) heard(hn[r & 31], hv[r & 31]); hr = r + 1; }
}
}  // namespace seq
