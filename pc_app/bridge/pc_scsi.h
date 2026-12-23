// Rosetta PC: the panel code's scsi:: calls, on a PC's SCSI card (src/scsi_win.c, src/scsi_linux.c). Copied as scsi.h next to the
// panel's own headers at build time, so akai.h and sx.h find this one instead of the ESP's bit-banged bus.
#pragma once
#include "Arduino.h"
#include "../../src/scsi_pc.h"

namespace scsi {
enum Result { OK = 0, NO_ANSWER, BUS_BUSY, LOST, WRONG_PHASE, WRONG_PARITY };
static Link link; static PcSig lineLock;                // one command at a time on the cable
static volatile uint32_t nCalls = 0;
struct PcDisk { bool fast = false; uint8_t* mem = nullptr; };   // the ESP is also the S2000's drive; a PC card can't be one
static PcDisk disk;
static bool driveActive(uint32_t) { return false; }

static Result ask(uint8_t id, const uint8_t* cdb, uint8_t len, const uint8_t* out, uint32_t outLen, uint8_t* in, uint32_t room, uint32_t& got, uint8_t& status) {
  int g = 0; got = 0; status = 0;
  if (link.kind == TR_NONE) return NO_ANSWER;
  lineLock.lock();
  (void)id;                                             // the S2000 is wherever scsi_find saw it, not always ID 6
  int r = scsi_cmd(&link, cdb, len, out ? out : nullptr, out ? (int)outLen : 0, out ? nullptr : in, out ? 0 : (int)room, &g);
  nCalls = nCalls + 1;
  lineLock.unlock();
  if (r < 0) return NO_ANSWER;
  got = (uint32_t)g; status = r ? 2 : 0;                  // 2 = CHECK CONDITION
  return OK;
}
static uint32_t unhex(const String& h, uint8_t* to, uint32_t room) {
  uint32_t n = 0; int half = -1;
  for (unsigned i = 0; i < h.length(); i++) { char c = h[i]; int v = c >= '0' && c <= '9' ? c - '0' : (c | 32) >= 'a' && (c | 32) <= 'f' ? (c | 32) - 'a' + 10 : -1;
    if (v < 0) continue; if (half < 0) half = v; else { if (n < room) to[n++] = (uint8_t)(half << 4 | v); half = -1; } }
  return n;
}
static void begin() {}
}  // namespace scsi
