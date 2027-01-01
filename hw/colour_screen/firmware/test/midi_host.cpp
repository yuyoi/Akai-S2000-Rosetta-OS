// A page that goes away (s2000_panel/midi.h) on a PC: it puts back what it changed itself, and everything of the other pages stays.
// midi_body.h = midi.h without its #include lines:
//   grep -v '^#include "\|^#pragma once' s2000_panel/midi.h > midi_body.h ; g++ -std=c++17 -static -I. test/midi_host.cpp -o midi_host
#include <cstdint>
#include <cstdio>
#include <deque>
#include <string>
#define WEBSOCKETS_SERVER_CLIENT_MAX 5
static uint32_t now = 0; static int bad = 0; static std::string out, keys; static std::deque<int> queue; static size_t most = 0;      // out = what the S2000 gets
namespace akai {
enum State : uint8_t { AWAY, OLD_OS, READY }; static State state = READY; static uint32_t down = 0; static const uint8_t KEY = 1;
static bool push(uint8_t a, uint8_t b, uint8_t c) { if (state == AWAY || queue.size() >= 96) return false; char t[12]; snprintf(t, sizeof t, "%02x%02x%02x ", a, b, c);
  if (a == KEY) keys += (c ? "+" : "-") + std::to_string(b) + " "; else out += t; queue.push_back(0); if (queue.size() > most) most = queue.size(); return true; }
static void key(uint8_t k, bool d) { down = d ? down | 1u << k : down & ~(1u << k); push(KEY, k, d); }
static void letGo() { for (int k = 0; k < 32; k++) if (down >> k & 1) key(k, false); }
}
static void delay(uint32_t ms) { now += ms; for (uint32_t i = 0; i < ms * 2 && !queue.empty(); i++) queue.pop_front(); }                // the S2000 takes two messages a millisecond
#include "midi_body.h"
static void is(const char* what, const std::string& want) { bool ok = out == want; bad += !ok; printf("%-78s %s%s\n", what, ok ? "ok" : "WRONG  ", ok ? "" : (out + "| wanted " + want).c_str()); out.clear(); queue.clear(); }
static int count(const std::string& s, const char* what) { int n = 0; for (size_t p = 0; (p = s.find(what, p)) != std::string::npos; p++) n++; return n; }
static void said(const char* what, bool ok) { bad += !ok; printf("%-78s %s\n", what, ok ? "ok" : "WRONG"); out.clear(); queue.clear(); keys.clear(); }
int main() {
  using namespace midi; auto quiet = [] { out.clear(); queue.clear(); };
  send(0x90, 62, 100, 1); send(0xB0, 74, 20, 1); send(0x90, 60, 100, 2); quiet(); gone(2); is("a page that holds a note is closed: only that note ends", "803c00 ");
  gone(2); is("   and closed again: nothing", ""); send(0x80, 62, 0, 1); quiet(); gone(1); is("a page that turned a 303 knob: slide off and knobs back, on its channel only", "b04100 b07900 ");
  send(0xB0, 74, 20, 1); send(0xB3, 71, 20, 2); quiet(); gone(2, 0); is("another page goes while the riff plays on channel 1: only its own channel 4", "b34100 b37900 ");
  gone(1, 0); is("   the page with the riff's knobs goes, the clock plays on: they stay", "");
  send(0xB0, 74, 20, 1); send(0xB0, 121, 0, 1); quiet(); gone(1); is("knobs already put back by the page: nothing", "");
  send(0xB1, 10, 3, 3); send(0xB1, 7, 40, 3); send(0xE1, 0, 90, 3); send(0xB2, 10, 90, 3); send(0xB2, 10, 64, 3); send(0xB2, 7, 127, 3); quiet(); gone(3); is("SPACE: pan, volume and bend back to the middle, where they are not at rest", "b10a40 b1077f e10040 ");
  send(0xB0, 7, 50, 4); quiet(); gone(4); is("the XY pad's Volume stays as the player left it", "");
  key(3, true, 1); key(9, true, 2); keys.clear(); gone(2); said("a page that held a key of the S2000: only that one is let go", keys == "-9 " && akai::down == 1u << 3); gone(1); keys.clear();
  auto loop = [](int riff = -1) { for (int i = 0; i < 300; i++) { delay(1); poll(riff); } };                                      // the panel's main loop goes on
  for (int ch = 0; ch < 16; ch++) { for (int n = 40; n < 44; n++) send(0x90 | ch, n, 90, 1); for (int c : {74, 10, 7}) send(0xB0 | ch, c, 20, 1); send(0xE0 | ch, 0, 20, 1); queue.clear(); } quiet(); most = 0; uint32_t t = now; gone(1);
  bool stood = now != t; loop(); said("everything on all 16 channels: more than the queue holds, all of it arrives, nobody waits", !stood && count(out, " ") == 16 * 9 && most <= 96 && !due);
  for (int ch = 0; ch < 16; ch++) { for (int n = 40; n < 50; n++) send(0x90 | ch, n, 90, 1); queue.clear(); }
  quiet(); akai::state = akai::AWAY; t = now; gone(1); said("the S2000 doesn't answer: nobody waits for it", now == t && out.empty()); akai::state = akai::READY; loop(); said("   it answers again: all of it arrives", count(out, " ") == 160 && !due);
  auto full = [] { while (queue.size() < 96) queue.push_back(0); };
  send(0x90, 60, 90, 1); send(0xB0, 74, 20, 1); send(0xB0, 10, 3, 1); key(7, true, 1); full(); out.clear(); keys.clear(); send(0x80, 60, 0, 1); gone(1); said("the S2000 loads, the queue is full: the note's end is refused, the page goes", out.empty() && keys.empty() && due);
  for (int i = 0; i < 40; i++) { full(); queue.pop_front(); poll(); } said("   one place at a time gets free: everything arrives, each once", out == "803c00 b04100 b07900 b00a40 " && keys == "-7 " && !due);
  send(0x90, 60, 90, 1); send(0xB0, 74, 20, 1); send(0xB0, 10, 3, 1); send(0xB1, 74, 20, 1); full(); out.clear(); gone(1); queue.clear(); send(0x90, 60, 90, 2); send(0xB0, 10, 9, 2); out.clear(); loop(1); said("   in between another page plays there, and the riff on channel 2: that stays", out == "b04100 b07900 " && !due);
  gone(2); quiet();
  send(0x90, 50, 90, 0); send(0x91, 51, 90, 4); key(5, true, 2); quiet(); keys.clear(); allOff(); said("a new firmware comes in: everybody lets go", out == "803200 813300 " && !akai::down);
  send(0x90, 50, 90, 200); send(0xF8, 0, 0, 1); send(0x90, 200, 1, 1); quiet(); gone(77); is("an odd page number does no harm, odd bytes are not sent", "803200 ");
  quiet(); gone(2); loop(); quiet(); full(); send(0xB1, 10, 3, 3); queue.pop_front(); send(0xB1, 7, 40, 3); quiet(); gone(3); is("SPACE: the full queue refuses the pan and takes the volume: that goes back", "b1077f ");
  for (int id : {1, 2}) { send(0x91, 60, 90, id); send(0xB1, 74, 20, id); send(0xB1, 10, 3, id); key(4, true, id); }
  quiet(); keys.clear(); gone(1); said("a phone is back before its old connection ends: what it holds and has turned stays", out.empty() && keys.empty());
  gone(2); said("   the new one ends too: all of it is put back", out == "813c00 b14100 b17900 b10a40 " && keys == "-4 ");
  printf(bad ? "%d WRONG\n" : "ALL OK\n", bad); return bad != 0;
}
