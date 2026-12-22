// SysEx for the phone page, over the SCSI wires: POST /sx?n=ANSWERS with whole messages in hex, back comes what the Akai answered, in hex.
// Uses the stock OS's MIDI over SCSI (09h on / off, 0Ch in, 0Dh count, 0Eh fetch), so it works on any OS 2.0. While it is on a stock
// MIDI IN plug is deaf; Rosetta 0.37 keeps what comes in, up to 200 bytes = 64 ms of a full cable, and plays it at "off". So it goes off
// between messages every BREATH ms, and is never left on. The Akai waits about 10 ms for somebody to fetch its answer, then
// drops bytes: so all of it happens here, not over Wi-Fi. Keep one answer under 200 bytes.
#pragma once
#include "akai.h"
#include "web_es5.h"

namespace sx {
constexpr uint32_t IN = 4096, OUT = 8192, BREATH = 15;
static volatile bool stuck = false;                                  // it didn't hear "off": poll() keeps trying
static uint8_t *in = nullptr, *back = nullptr;

static scsi::Result once(const uint8_t cdb[6], const uint8_t* out, uint32_t n, uint8_t* to, uint32_t room, uint32_t& got) {
  uint8_t st; scsi::Result r = scsi::ask(akai::ID, cdb, 6, out, n, to, room, got, st);
  return r == scsi::OK && st ? scsi::WRONG_PHASE : r;
}
static bool cmd(uint8_t op, uint8_t a, uint32_t n, const uint8_t* out, uint8_t* to, uint32_t room, uint32_t& got, int tries = 25) {
  const uint8_t cdb[6] = {op, (uint8_t)0, (uint8_t)(op == 9 ? a : n >> 16), (uint8_t)(n >> 8), (uint8_t)n, 0};
  while (tries--) {
    scsi::Result r = once(cdb, out, out ? n : 0, to, room, got);
    if (r == scsi::OK) return true;
    if (out && r != scsi::BUS_BUSY && r != scsi::NO_ANSWER) return false;      // it may have them already: never twice
    vTaskDelay(2);
  }
  return false;
}
static bool turn(bool on) { uint32_t g; bool ok = cmd(9, on, 0, nullptr, nullptr, 0, g, on ? 25 : 60); if (!on) stuck = !ok; return ok; }
static void poll() { static uint32_t t = 0; if (stuck && millis() - t > 500) { t = millis(); uint32_t g; if (cmd(9, 0, 0, nullptr, nullptr, 0, g, 1)) stuck = false; } }

// Fetches what is waiting. False = the wires failed.
static bool fetch(uint32_t& have, int& ends) {
  uint8_t c[3]; uint32_t g;
  if (!cmd(0x0D, 0, 0, nullptr, c, 3, g) || g != 3) return false;
  uint32_t n = min(min((uint32_t)(c[0] << 16 | c[1] << 8 | c[2]), (uint32_t)192), OUT - have);
  if (!n) return true;
  if (!cmd(0x0E, 0, n, nullptr, back + have, n, g) || g != n) return false;
  for (uint32_t i = 0; i < n; i++) ends += back[have + i] == 0xF7;
  have += n; return true;
}

// One message at a time, its answer before the next one goes: the Akai's input ring holds 256 bytes.
static const char* talk(uint32_t n, uint32_t& have) {
  have = 0; uint32_t g;
  if (!turn(true)) { turn(false); return "The S2000 doesn't answer"; }
  const char* why = nullptr; int ends = 0, want = 0; uint32_t on = millis(); bool quiet = false;
  for (uint32_t i = 0; !why && i < n;) {
    if (!quiet && millis() - on >= BREATH) {                         // every answer is in: nothing of ours is under way
      if (!turn(false) || !turn(true)) { why = "Lost it halfway"; break; }
      on = millis();
    }
    uint32_t e = i; while (e < n && in[e] != 0xF7) e++;
    if (e == n || in[i] != 0xF0 || e + 1 - i > 200) { why = "Not a whole SysEx message"; break; }
    if (!cmd(0x0C, 0, e + 1 - i, in + i, nullptr, 0, g)) { why = "Lost it halfway"; break; }
    quiet = in[i + 1] == 0x7D && in[i + 2] == 0x53 && in[i + 3] == 3;   // Rosetta's "write this" has no answer: the look at it that follows has one
    i = e + 1; if (quiet) continue; want++;
    for (uint32_t t = millis(); ends < want;) {
      if (!fetch(have, ends)) { why = "Lost it halfway"; break; }
      if (ends < want && millis() - t > 400) { why = "No answer to a message"; break; }
      if (have >= OUT) { why = "Too long"; break; }
    }
  }
  turn(false); return why;
}

static void page(WebServer& http) {
  http.on("/knobs", [&http] { http.sendHeader("Cache-Control", "no-store"); http.send_P(200, "text/html", WEB_KNOBS); });
  // The effect's settings, 36 bytes in hex (src/rosetta_fxpage.asm): ?n=N with the name of effect N, ?n=all = one after the other for all.
  http.on("/fx", [&http] {
    if (akai::state == akai::AWAY) { http.send(503, "text/plain", "The S2000 is off or still starting."); return; }
    if (scsi::driveActive(1000)) { http.send(503, "text/plain", "The S2000 is loading."); return; }
    bool all = http.arg("n") == "all"; int n = all ? 0 : http.arg("n").toInt(), last = n; String s; static const char X[] = "0123456789abcdef";
    for (; n <= last && n < 64; n++) {
      const uint8_t cdb[6] = {0x12, 0x12, 4, (uint8_t)n, 36, 0}; uint8_t b[36]; uint32_t g;
      bool ok = false; for (int t = 0; t < 10 && !ok; t++) { ok = once(cdb, nullptr, 0, b, 36, g) == scsi::OK && g == 36; if (!ok) vTaskDelay(2); }
      if (!ok) { http.send(502, "text/plain", "The S2000 doesn't answer."); return; }
      for (uint8_t v : b) { s += X[v >> 4]; s += X[v & 15]; }
      if (all && b[0] == 'F') last = b[2] - 1;
    }
    http.send(200, "text/plain", s);
  });
  http.on("/sx", HTTP_POST, [&http] {
    if (!in) { in = (uint8_t*)heap_caps_malloc(IN, MALLOC_CAP_SPIRAM); back = (uint8_t*)heap_caps_malloc(OUT, MALLOC_CAP_SPIRAM); }
    if (!in || !back) { http.send(500, "text/plain", "No memory"); return; }
    const String& h = http.arg("plain");
    if (!h.length() || h.length() > 2 * IN) { http.send(400, "text/plain", "Too much at once"); return; }
    if (akai::state == akai::AWAY) { http.send(503, "text/plain", "The S2000 is off or still starting"); return; }
    if (scsi::driveActive(1000)) { http.send(503, "text/plain", "The S2000 is loading"); return; }
    uint32_t n = scsi::unhex(h, in, IN), have; const char* why = talk(n, have);
    if (why) { http.send(502, "text/plain", why); return; }
    String s; s.reserve(2 * have + 1); static const char X[] = "0123456789abcdef";
    for (uint32_t i = 0; i < have; i++) { s += X[back[i] >> 4]; s += X[back[i] & 15]; }
    http.send(200, "text/plain", s);
  });
}
}  // namespace sx
