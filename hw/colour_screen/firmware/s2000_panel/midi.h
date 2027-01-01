// Notes and controllers from the phones to the S2000, and what each page still holds or has turned: a page that goes away
// lets go of its own notes and puts back its own changes, and leaves everything of the other pages as it is
#pragma once
#include "akai.h"

namespace midi {
struct Page {                                        // one per socket. The 16-bit numbers have a bit for each MIDI channel
  uint8_t held[16][16];                              // notes it holds, per channel
  uint16_t turned;                                   // a 303 knob (CC 12, 71, 74, 75) or the slide (65) turned: page_303.h, and SPACE's Damping
  uint16_t moves, pan, vol, bend;                    // SPACE: it sent a pan (CC 10) there; pan, volume, bend that are not at rest now
  uint16_t slide;                                    // only in rest: CC 65 = 0 still has to go there
  uint32_t keys;                                     // the S2000's own keys it holds down
};
static Page pages[WEBSOCKETS_SERVER_CLIENT_MAX];
static Page& page(uint8_t id) { return pages[id < WEBSOCKETS_SERVER_CLIENT_MAX ? id : 0]; }

static void (*heard)(uint8_t note, uint8_t velocity) = nullptr;      // the dance screen listens

static bool send(uint8_t s, uint8_t a, uint8_t b, uint8_t id = 0) {      // whole channel messages only, checked. id = the page's socket
  if (s < 0x80 || s >= 0xF0 || a > 127 || b > 127) return false;
  uint8_t ch = s & 15, k = s & 0xF0; uint16_t me = 1u << ch; Page& p = page(id);
  if (heard && (k == 0x90 || k == 0x80)) heard(a, k == 0x90 ? b : 0);
  if (k == 0xB0 && a == 10) p.moves |= me;           // also one that is refused now: its volume may still get through
  if (!akai::push(s, a, b)) return false;            // the queue is full or the S2000 is off: there it is still as it was
  auto mark = [me](uint16_t& m, bool on) { if (on) m |= me; else m &= ~me; };
  if (k == 0x90 && b) p.held[ch][a >> 3] |= 1 << (a & 7);
  if (k == 0x80 || (k == 0x90 && !b)) p.held[ch][a >> 3] &= ~(1 << (a & 7));
  if (k == 0xB0) {
    if (a == 121) mark(p.turned, false); else if (a == 12 || a == 71 || a == 74 || a == 75 || (a == 65 && b)) mark(p.turned, true);
    if (a == 10) mark(p.pan, b != 64);
    if (a == 7 && p.moves & me) mark(p.vol, b != 127);                 // only SPACE's: the XY pad's Volume stays where the player put it
  }
  if (k == 0xE0) mark(p.bend, a || b != 64);
  return true;
}
static void key(uint8_t k, bool down, uint8_t id) { if (k > 31) return; uint32_t& u = page(id).keys; if (down) u |= 1u << k; else u &= ~(1u << k); akai::key(k, down); }

static Page rest; static bool due = false;           // what pages that are gone have left behind, until poll() has put it back

// In loop(): puts it back as fast as the S2000 takes it. While that loads, the queue is full for seconds: then the next time goes on with it.
// riff = the channel the 303's clock plays on (-1 = none): the knobs there stay as they are, the clock itself puts them back at STOP (bass.h).
static void poll(int riff = -1) {
  if (!due || akai::state == akai::AWAY) return;
  if (riff >= 0) rest.turned &= ~(1u << riff);
  for (const Page& o : pages) {                      // what another page has too stays: often the same phone, back before its old connection ended
    for (int ch = 0; ch < 16; ch++) for (int n = 0; n < 16; n++) rest.held[ch][n] &= ~o.held[ch][n];
    rest.turned &= ~o.turned; rest.pan &= ~o.pan; rest.vol &= ~o.vol; rest.bend &= ~o.bend; rest.keys &= ~o.keys;
  }
  rest.slide &= rest.turned;
  for (int ch = 0; ch < 16; ch++) for (int n = 0; n < 128; n++) if (rest.held[ch][n >> 3] >> (n & 7) & 1) {
    if (!akai::push(0x80 | ch, n, 0)) return;
    rest.held[ch][n >> 3] &= ~(1 << (n & 7)); if (heard) heard(n, 0);
  }
  for (int ch = 0; ch < 16; ch++) {
    auto put = [ch](uint16_t& m, uint8_t s, uint8_t a, uint8_t b) -> bool { if (!(m >> ch & 1)) return true; if (!akai::push(s | ch, a, b)) return false; m &= ~(1u << ch); return true; };
    if (!put(rest.slide, 0xB0, 65, 0) || !put(rest.turned, 0xB0, 121, 0) ||      // the program is itself again
        !put(rest.pan, 0xB0, 10, 64) || !put(rest.vol, 0xB0, 7, 127) || !put(rest.bend, 0xE0, 0, 64)) return;
  }
  for (int k = 0; k < 32; k++) if (rest.keys >> k & 1) { akai::down &= ~(1u << k); if (!akai::push(akai::KEY, k, 0)) return; rest.keys &= ~(1u << k); }
  due = false;
}
// This page is gone: closed, another page, or its phone asleep for good.
static void gone(uint8_t id, int riff = -1) {
  Page& p = page(id); due = true;
  for (int ch = 0; ch < 16; ch++) for (int n = 0; n < 16; n++) rest.held[ch][n] |= p.held[ch][n];
  rest.turned |= p.turned; rest.slide |= p.turned; rest.pan |= p.pan; rest.vol |= p.vol; rest.bend |= p.bend; rest.keys |= p.keys;
  p = Page{}; poll(riff);
}
static void allOff() { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) gone(i); akai::letGo(); }      // all pages at once: a new firmware comes in
}  // namespace midi
