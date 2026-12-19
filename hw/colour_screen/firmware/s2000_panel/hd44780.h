// What the stock 16x2 LCD shows, rebuilt from the bytes the S2000 writes to it. No Arduino code in here.
#pragma once
#include <stdint.h>
#include <string.h>

struct HD44780 {
  uint8_t dd[128], cg[64];
  uint8_t ac; int8_t shift; bool cgmode, inc, autoshift, on, cursor, blink, dirty;

  void reset() {
    memset(dd, ' ', sizeof dd); memset(cg, 0, sizeof cg);
    ac = 0; shift = 0; cgmode = autoshift = cursor = blink = false; inc = on = dirty = true;
  }
  // the two lines are 00-27 and 40-67: the address counter skips the gap
  static uint8_t step(uint8_t a, bool up) {
    if (up) return a == 0x27 ? 0x40 : a == 0x67 ? 0x00 : (a + 1) & 0x7F;
    return a == 0x40 ? 0x27 : a == 0x00 ? 0x67 : (a - 1) & 0x7F;
  }
  void move(bool right) { shift += right ? -1 : 1; if (shift < 0) shift += 40; if (shift >= 40) shift -= 40; }

  void cmd(uint8_t c) {
    if (c & 0x80)      { ac = c & 0x7F; cgmode = false; }
    else if (c & 0x40) { ac = c & 0x3F; cgmode = true; }
    else if (c & 0x20) { }                                   // function set: always 8 bit, 2 lines here
    else if (c & 0x10) { if (c & 8) move(c & 4); else if (!cgmode) ac = step(ac, c & 4); }
    else if (c & 0x08) { on = c & 4; cursor = c & 2; blink = c & 1; }
    else if (c & 0x04) { inc = c & 2; autoshift = c & 1; }
    else if (c & 0x02) { ac = 0; shift = 0; cgmode = false; }
    else if (c & 0x01) { memset(dd, ' ', sizeof dd); ac = 0; shift = 0; cgmode = false; inc = true; }
    dirty = true;
  }
  void data(uint8_t d) {
    if (cgmode) { cg[ac & 63] = d; ac = (ac + (inc ? 1 : -1)) & 63; }
    else { dd[ac & 127] = d; ac = step(ac, inc); if (autoshift) move(!inc); }
    dirty = true;
  }
  uint8_t at(int col, int row) const { return on ? dd[(row ? 0x40 : 0) + (col + shift) % 40] : ' '; }
  // the cell the cursor is in, -1 = not on the glass
  int cursorCell() const {
    if (!on || cgmode || !(cursor || blink)) return -1;
    int c = ((ac & 0x3F) - shift + 40) % 40;
    return c < 16 ? c + ((ac & 0x40) ? 16 : 0) : -1;
  }
};
