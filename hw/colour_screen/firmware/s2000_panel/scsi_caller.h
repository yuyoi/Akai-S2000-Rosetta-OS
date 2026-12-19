// The other direction: the ESP calls the Akai. The stock S2000 OS answers on SCSI as a "processor" (its own ID, 6 from the
// factory) and takes MIDI, front panel keys and the wheel from there. Protocol only, pins = HW, so test/caller_host.cpp can
// run it on a PC. We never use ATN, so there are no messages to the Akai, and never RST.
#pragma once
#include "scsi_target.h"

namespace scsi {

enum Result { OK = 0, NO_ANSWER, BUS_BUSY, LOST, WRONG_PHASE, WRONG_PARITY };

// HW needs, on top of scsi_target.h: now() (the Phase on the wires), reqOn(), bsyOn(), selOn(), ack(bool), sel(bool), drop(),
// hold() / resume() (nothing may interrupt us in between)
template <class HW> struct Caller {
  static constexpr uint32_t WAIT = 1500000;                          // the Akai's main loop can be away for a while
  uint8_t me = 7; uint32_t calls = 0, failed = 0, longest = 0;

  static bool wait(bool (*f)(), bool want, uint32_t lim) {
    if (f() == want) return true;
    uint32_t t = HW::us();
    while (f() != want) { uint32_t gone = HW::us() - t; if (gone > lim) return f() == want; if (gone > 2000) HW::nap(); }
    return true;
  }
  Result end(Result r) { HW::drop(); if (r) failed++; return r; }

  // out: bytes for the Akai, in: room for `room` bytes. got = how many came.
  Result call(uint8_t id, const uint8_t* cdb, uint8_t len, const uint8_t* out, uint32_t outLen, uint8_t* in, uint32_t room, uint32_t& got, uint8_t& status) {
    got = 0; status = 0xFF; calls++; uint32_t t0 = HW::us();
    // Take the bus: free for a moment, then BSY + our own ID; the highest ID wins. Until it is ours we don't touch a single wire:
    // our own drive (scsi_target.h) may be using them. And nothing may come between "it is free" and BSY, or we would barge in late.
    auto busy = [&] { failed++; return BUS_BUSY; };
    if (!wait([] { return HW::bsyOn() || HW::selOn(); }, false, 20000)) return busy();
    HW::hold();
    bool taken = HW::bsyOn() || HW::selOn(); HW::settle(); taken |= HW::bsyOn() || HW::selOn();
    if (taken) { HW::resume(); return busy(); }
    HW::bsy(true); HW::putRaw(1 << me); HW::settle(); HW::settle(); HW::settle();
    if (HW::selOn() || HW::raw() >> (me + 1)) { HW::drop(); HW::resume(); return busy(); }
    HW::sel(true); HW::resume(); HW::settle(); HW::settle();
    HW::put(1 << me | 1 << id); HW::settle();
    HW::bsy(false); HW::settle();
    if (!wait([] { return HW::bsyOn(); }, true, 250000)) return end(NO_ANSWER);
    HW::settle(); HW::sel(false); HW::letGo();

    uint32_t c = 0, o = 0; bool parity = true;
    for (;;) {                                                       // the Akai drives it from here, byte by byte
      uint32_t t = HW::us();
      while (!HW::reqOn()) {
        if (!HW::bsyOn()) { HW::settle(); if (!HW::bsyOn()) return end(LOST); }
        uint32_t gone = HW::us() - t; if (gone > WAIT) return end(LOST); if (gone > 2000) HW::nap();
      }
      HW::settle0(); Phase p = HW::now(); uint8_t b = 0; bool ok = true;
      if (p & 1) { b = HW::data(ok); if (!ok) parity = false; }
      else {
        if (p == COMMAND) b = c < len ? cdb[c] : 0; else if (p == DATA_OUT) b = o < outLen ? out[o] : 0; else return end(WRONG_PHASE);
        HW::put(b);
      }
      HW::ack(true);
      if (!wait([] { return HW::reqOn(); }, false, WAIT)) return end(LOST);
      if (p == COMMAND) c++; else if (p == DATA_OUT) o++; else if (p == DATA_IN) { if (got < room) in[got] = b; got++; } else if (p == STATUS) status = b;
      if (!(p & 1)) HW::letGo();
      HW::ack(false);
      if (p == MSG_IN && b == 0) {                                   // COMMAND COMPLETE
        wait([] { return HW::bsyOn(); }, false, 20000); uint32_t took = HW::us() - t0; if (took > longest) longest = took;
        return end(parity ? OK : WRONG_PARITY);
      }
    }
  }
};
}  // namespace scsi
