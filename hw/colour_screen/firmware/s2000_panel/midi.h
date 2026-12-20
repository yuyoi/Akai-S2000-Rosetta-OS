// Notes and controllers from the phone to the S2000, and what it still holds
#pragma once
#include "akai.h"

namespace midi {
static uint8_t held[16][16];                         // notes the phone holds, per channel
static uint16_t turned = 0;                          // channels with a 303 knob (CC 12, 71, 74, 75) or the slide (65) turned: page_303.h

static void (*heard)(uint8_t note, uint8_t velocity) = nullptr;      // the dance screen listens

static bool send(uint8_t s, uint8_t a, uint8_t b) {  // whole channel messages only, checked
  if (s < 0x80 || s >= 0xF0 || a > 127 || b > 127) return false;
  uint8_t ch = s & 15, k = s & 0xF0;
  if (k == 0x90 && b) held[ch][a >> 3] |= 1 << (a & 7);
  if (k == 0x80 || (k == 0x90 && !b)) held[ch][a >> 3] &= ~(1 << (a & 7));
  if (k == 0xB0) { if (a == 121) turned &= ~(1 << ch); else if (a == 12 || a == 71 || a == 74 || a == 75 || (a == 65 && b)) turned |= 1 << ch; }
  if (heard && (k == 0x90 || k == 0x80)) heard(a, k == 0x90 ? b : 0);
  return akai::push(s, a, b);
}
static void allOff() {                               // the phone went away: let go of everything it held
  for (int ch = 0; ch < 16; ch++) for (int n = 0; n < 128; n++)
    if (held[ch][n >> 3] >> (n & 7) & 1) send(0x80 | ch, n, 0);
  for (int ch = 0; ch < 16; ch++) if (turned >> ch & 1) { send(0xB0 | ch, 65, 0); send(0xB0 | ch, 121, 0); }      // the program is itself again
  akai::letGo();
}
}  // namespace midi
