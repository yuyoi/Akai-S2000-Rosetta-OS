// A SCSI-1/2 hard disk, one command at a time, no disconnect: the part that knows the protocol. The pins are the HW class,
// so the same code runs against a made-up Akai on a PC (test/scsi_host.cpp). Every wait ends by itself, on RST too.
#pragma once
#include <stdint.h>
#include <string.h>


namespace scsi {

enum : uint32_t { L_ATN = 1, L_BSY = 2, L_ACK = 4, L_RST = 8, L_SEL = 16 };                         // HW::lines(), 1 = pulled low = "on"
enum Phase { DATA_OUT = 0, DATA_IN = 1, COMMAND = 2, STATUS = 3, MSG_OUT = 6, MSG_IN = 7 };         // bit 0 I/O, bit 1 C/D, bit 2 MSG

struct Note { uint32_t ms; uint8_t cdb[10], len, status, sense; uint32_t in, out; uint32_t gap, lead, data, held; };      // one command, for the log page. us: since the one before, until the data, the data, and how much of that we waited for the Akai

// HW needs: lines(), data(bool& parityOk), put(byte), letGo() (data lines), phase(Phase), bsy(bool), req(bool), freeAll(),
// ackRst() (only L_ACK and L_RST, as fast as it goes), next(byte) (like put, without its pause), ticks() / TICKS (a fine clock, ticks per us),
// settle() (at least 0.5 us), nap() (let others work, we are waiting for a slow Akai), us(), ms()
template <class HW> struct Disk {
  static constexpr uint32_t BLOCK = 512, WAIT = 5000000;
  uint8_t* mem = nullptr; uint32_t blocks = 0; uint8_t id = 5;
  Note notes[48]; volatile uint32_t count = 0; volatile uint32_t parityErrors = 0, gaveUp = 0;
  uint8_t sense = 0, asc = 0; bool dead = false, fast = true; uint32_t held = 0, began = 0, ended = 0;      // fast = false: the simple way, to compare
  const uint8_t* (*volatile fetch)(uint32_t block, uint32_t& n) = nullptr; volatile uint32_t many = 0;      // set = a read-only disk of that many blocks that comes from elsewhere: block -> memory, n = how many are there in a row
  void (*wrote)(uint32_t at, uint32_t n) = nullptr;         // told after every write: which bytes are new

  bool until(uint32_t line, bool on) {                     // false = the Akai went away or reset the bus
    uint32_t l = HW::lines();
    if (!(l & L_RST) && !!(l & line) == on) return true;
    uint32_t t = HW::us();
    for (;;) {
      l = HW::lines();
      if (l & L_RST) { dead = true; return false; }
      if (!!(l & line) == on) return true;
      uint32_t gone = HW::us() - t;
      if (gone > 2000) HW::nap();
      if (gone > WAIT) { dead = true; gaveUp = gaveUp + 1; return false; }
    }
  }

  // the same for ACK, without looking at a clock unless it takes long
  inline __attribute__((always_inline)) bool ack(bool on) {
    for (int i = 0; i < 300; i++) { uint32_t l = HW::ackRst(); if (l & L_RST) break; if (!!(l & L_ACK) == on) return true; }
    return until(L_ACK, on);
  }
  bool giveFast(const uint8_t* p, uint32_t n) {            // the next byte goes on the wires as soon as the Akai has taken this one, while ACK goes away
    if (!n) return true;
    uint32_t w = 0; HW::put(*p);
    for (;;) {
      HW::req(true); uint32_t a = HW::ticks(); if (!ack(true)) return false;
      w += HW::ticks() - a; if (--n) HW::next(*++p);
      HW::req(false); a = HW::ticks(); if (!ack(false)) return false;
      w += HW::ticks() - a; if (!n) { held = w / HW::TICKS; return true; }
    }
  }

  bool take(uint8_t* p, uint32_t n) {                      // Akai -> us
    for (; n; n--) {
      HW::req(true); if (!until(L_ACK, true)) return false;
      bool ok; *p++ = HW::data(ok); if (!ok) parityErrors = parityErrors + 1;
      HW::req(false); if (!until(L_ACK, false)) return false;
    }
    return true;
  }
  bool give(const uint8_t* p, uint32_t n) {                // us -> Akai
    for (; n; n--) {
      HW::put(*p++); HW::req(true); if (!until(L_ACK, true)) return false;
      HW::req(false); if (!until(L_ACK, false)) return false;
    }
    return true;
  }
  void to(Phase p) { HW::letGo(); HW::phase(p); HW::settle(); }

  bool sendFetched(uint32_t at, uint32_t n, Note& note) {            // everything is there before the first byte goes out: until then we can still say no
    const uint8_t* p[10]; uint32_t k[10]; int c = 0; auto f = fetch; note.in = n * BLOCK;
    for (uint32_t a = at, left = n; left; c++) {
      if (c == 10 || !f || !(p[c] = f(a, k[c]))) { note.in = 0; return fail(3, 0x11); }
      if (k[c] > left) k[c] = left;
      a += k[c]; left -= k[c];
    }
    if (!n) return true;
    to(DATA_IN); uint32_t t = HW::us(); note.lead = t - began; note.held = 0;
    for (int i = 0; i < c && !dead; i++) { held = 0; if (fast) giveFast(p[i], k[i] * BLOCK); else give(p[i], k[i] * BLOCK); note.held += held; }
    note.data = HW::us() - t; return true;
  }

  bool fail(uint8_t key, uint8_t code) { sense = key; asc = code; return false; }

  // true = GOOD, false = CHECK CONDITION with sense/asc set
  bool run(const uint8_t* c, uint8_t lun, Note& n) {
    auto send = [&](const uint8_t* p, uint32_t have, uint32_t want) { uint32_t k = have < want ? have : want; n.in = k; if (k) { to(DATA_IN); uint32_t t = HW::us(); held = 0; n.lead = t - began; if (fast) giveFast(p, k); else give(p, k); n.data = HW::us() - t; n.held = held; } return true; };
    uint8_t op = c[0], b[36] = {};
    if (op == 0x03) {                                                // REQUEST SENSE
      b[0] = 0x70; b[2] = lun ? 5 : sense; b[7] = 10; b[12] = lun ? 0x25 : asc; sense = asc = 0;
      return send(b, 18, c[4] ? c[4] : 4);
    }
    sense = asc = 0;
    if (op == 0x12) {                                                // INQUIRY
      b[0] = lun ? 0x7F : 0; b[2] = 2; b[3] = 2; b[4] = 31; memcpy(b + 8, "ROSETTA S2000 PANEL     0.01", 28);
      if (c[1] & 1) return fail(5, 0x24);
      return send(b, 36, c[4]);
    }
    if (lun) return fail(5, 0x25);
    bool far = fetch != nullptr; uint32_t blocks = far ? this->many : this->blocks;
    uint32_t at = 0, many = 0;
    if (op == 0x08 || op == 0x0A || op == 0x0B) { at = (c[1] & 31u) << 16 | c[2] << 8 | c[3]; many = op == 0x0B ? 0 : c[4] ? c[4] : 256; }
    if (op == 0x28 || op == 0x2A || op == 0x2B || op == 0x2E || op == 0x2F) { at = (uint32_t)c[2] << 24 | c[3] << 16 | c[4] << 8 | c[5]; many = op == 0x2B ? 0 : c[7] << 8 | c[8]; }
    if (at > blocks || many > blocks - at) return fail(5, 0x21);
    if (far && (op == 0x04 || op == 0x0A || op == 0x2A || op == 0x2E)) return fail(7, 0x27);                                          // write protected
    if (far && (op == 0x08 || op == 0x28)) return sendFetched(at, many, n);
    switch (op) {
      case 0x00: case 0x01: case 0x0B: case 0x16: case 0x17: case 0x1B: case 0x1E: case 0x2B: case 0x2F: case 0x35: return true;   // nothing to do
      case 0x04: if (c[1] & 0x10) return fail(5, 0x24); return true;                                                                // FORMAT UNIT
      case 0x08: case 0x28: return send(mem + at * BLOCK, many * BLOCK, many * BLOCK);
      case 0x0A: case 0x2A: case 0x2E: n.out = many * BLOCK; if (many) { to(DATA_OUT); take(mem + at * BLOCK, many * BLOCK); if (wrote) wrote(at * BLOCK, many * BLOCK); } return true;
      case 0x15: { uint8_t x[255]; n.out = c[4]; if (c[4]) { to(DATA_OUT); take(x, c[4]); } return true; }                           // MODE SELECT
      case 0x1A: b[0] = 11; b[2] = far ? 0x80 : 0; b[3] = 8; b[5] = blocks >> 16; b[6] = blocks >> 8; b[7] = blocks; b[10] = BLOCK >> 8; b[11] = BLOCK & 255; return send(b, 12, c[4]);
      case 0x25: { uint32_t last = blocks - 1; b[0] = last >> 24; b[1] = last >> 16; b[2] = last >> 8; b[3] = last; b[6] = BLOCK >> 8; b[7] = BLOCK & 255; return send(b, 8, 8); }
    }
    return fail(5, 0x20);
  }

  bool called() {                                                    // somebody selects our ID, and nobody answered yet
    uint32_t l = HW::lines(); bool ok;
    if ((l & (L_SEL | L_BSY | L_RST)) != L_SEL || HW::io()) return false;
    uint8_t d = HW::data(ok);
    return d >> id & 1 && __builtin_popcount(d) <= 2;
  }

  // Call when called() stays true. Runs one whole command and lets go of the bus.
  void answer() {
    dead = false; began = HW::us();
    HW::bsy(true);
    if (!until(L_SEL, false)) { HW::freeAll(); return; }
    Note& n = notes[count % 48]; n = Note(); n.ms = HW::ms(); n.gap = began - ended;
    uint8_t lun = 0, msg = 0; bool gotId = false, stop = false, refuse = false;
    for (int i = 0; i < 16 && !dead && HW::lines() & L_ATN; i++) {
      if (!i) to(MSG_OUT);
      if (!take(&msg, 1)) break;
      if (msg & 0x80) { lun = msg & 7; gotId = true; } else if (msg == 6 || msg == 12) { stop = true; break; }      // ABORT, BUS DEVICE RESET
      else if (msg == 1) {                                           // a longer one, like "shall we go synchronous": no thanks
        uint8_t more = 0, x; if (!take(&more, 1)) break;
        for (int k = more ? more : 256; k && take(&x, 1); k--) {}
        refuse = true;
      }
    }
    if (refuse && !dead && !stop) { uint8_t no = 7; to(MSG_IN); give(&no, 1); }
    if (!dead && !stop) {
      to(COMMAND);
      if (take(n.cdb, 1)) {
        uint8_t g = n.cdb[0] >> 5, len = g == 0 ? 6 : g == 1 || g == 2 ? 10 : g == 5 ? 12 : 6, c[12] = {n.cdb[0]};
        bool in = take(c + 1, len - 1);
        memcpy(n.cdb, c, 10); n.len = len > 10 ? 10 : len;
        if (in) {
          if (!gotId) lun = c[1] >> 5;
          uint8_t st = run(c, lun, n) ? 0 : 2; n.status = st; n.sense = asc;
          if (!dead) { to(STATUS); give(&st, 1); }
          if (!dead) { uint8_t done = 0; to(MSG_IN); give(&done, 1); }
        }
      }
    }
    if (dead) n.status = 0xFF;
    HW::freeAll(); ended = HW::us(); count = count + 1;
  }
};
}  // namespace scsi
