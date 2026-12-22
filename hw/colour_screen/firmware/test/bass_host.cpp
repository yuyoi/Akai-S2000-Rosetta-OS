// The 303 clock (s2000_panel/bass.h) on a PC, in made-up time: the MIDI it sends for the riffs test_303.js used to check
// on the page, before the clock moved to the panel.   Build (from firmware/):
//   g++ -std=c++17 -static -O2 -o build/bass_host.exe test/bass_host.cpp && build/bass_host.exe
#define BASS_HOST
#include "../s2000_panel/bass.h"
#include <cstdio>
#include <string>
#include <vector>
#include <cstdint>
#include <climits>
using namespace bass;
struct Ev { double step; uint8_t a, b, c; };
static int bad = 0;
static bool near(double a, double b) { return a - b < .001 && b - a < .001; }
static void ok(const char* what, bool good, const std::string& more = "") { printf("%s %s%s%s\n", good ? "ok  " : "FAIL", what, more.size() ? "  " : "", more.c_str()); bad += !good; }

static std::vector<Ev> play(const char* line, int nSteps, bool stopAtEnd = true, double stopAfter = -1) {     // PLAY, n steps, STOP
  Pat p; std::vector<Ev> ev;
  if (!parse(line, p)) { ok(line, false, "does not parse"); return ev; }
  Run r; int64_t grid = 0, dur = 150000000LL / p.bpm10; uint32_t k = 0;
  auto out = [&](int64_t t, const Out& o) { for (int i = 0; i < o.n; i++) ev.push_back({double(t) / dur, o.m[i][0], o.m[i][1], o.m[i][2]}); };
  int64_t stopAt = stopAfter < 0 ? INT64_MAX : int64_t(stopAfter * dur);    // STOP at this time (in steps), in the middle of things
  auto at = [&](int64_t t) { return t < stopAt; };
  for (; k < (uint32_t)nSteps; k++) if (!tick(r, p, k, grid, at, out)) break;
  if (stopAtEnd) { Out o; stopped(r, o); out(stopAfter < 0 ? grid : stopAt, o); }
  return ev;
}
static std::string text(const std::vector<Ev>& ev, bool full = false) {
  std::string s; char b[24];
  for (auto& e : ev) { snprintf(b, sizeof b, "%s%x %d %d", s.empty() ? "" : ",", full ? e.a : e.a >> 4, e.b, e.c); s += b; }
  return s;
}
static double held(const std::vector<Ev>& ev, int n) {
  double on = -1; for (auto& e : ev) { if (e.a >> 4 == 9 && e.b == n && on < 0) on = e.step; if (e.a >> 4 == 8 && e.b == n && on >= 0) return e.step - on; }
  return -1;
}

int main() {
  // '0 5s 5s 7 - - ...' at 190 BPM: normal note, slide, slide to the same note, slide on, rests. Then STOP.
  auto a = play("bass 1900 0 16 36,84,0 41,84,1 41,84,1 43,84,0 r r r r r r r r r r r r", 16);
  std::string ta = text(a);
  ok("normal note: slide off first. Slide: on, new note, old one off. To the same note: nothing. STOP puts the program back",
     ta == "b 65 0,9 36 84,8 36 0,b 65 0,9 41 84,b 65 127,9 43 84,8 41 0,8 43 0,b 65 0,b 121 0", ta);
  ok("a note that is not held lets go 55% into its step", near(a[2].step, 0.55) && near(a[8].step, 3.55));

  // DEVILFISH: a 4th number = CC 75 just before that note on, a slide too; notes without it send none; a bad one = no pattern
  auto f = play("bass 1900 0 4 36,84,0,20 41,120,1,90 43,84,0 r", 4);
  std::string tf = text(f);
  ok("DEVILFISH: CC 75 = the note's decay right before it",
     tf == "b 65 0,b 75 20,9 36 84,8 36 0,b 65 0,b 75 90,9 41 120,b 65 127,9 43 84,8 41 0,8 43 0,b 65 0,b 121 0", tf);
  { Pat q; ok("a decay over 127 is refused", !parse("bass 1900 0 1 36,84,0,128", q)); ok("so is a 5th number", !parse("bass 1900 0 1 36,84,0,20,1", q)); }

  // ties: note, tie, tie, rest, note, tie with slide, note, rests = 3 hits, 36 rings 2.55 steps, 41 slides on into 43
  auto b = play("bass 1900 0 16 36,84,1 t1 t0 r 41,84,1 t1 43,84,0 r r r r r r r r r", 16);
  std::string ons; for (auto& e : b) if (e.a >> 4 == 9) ons += (ons.empty() ? "" : ",") + std::to_string(e.b);
  ok("a tie hits nothing new", ons == "36,41,43", ons);
  ok("note + 2 ties ring 2.55 steps", near(held(b, 36), 2.55), std::to_string(held(b, 36)));
  ok("a tie can slide on", near(held(b, 41), 2), std::to_string(held(b, 41)));

  // a riff with accents, played 3 times round (the page went off after the first loop): steps on the grid, nothing hanging
  auto c = play("bass 1900 0 16 36,84,0 36,112,0 48,84,1 46,84,0 r 36,84,0 39,112,1 41,84,0 36,84,0 r 43,84,1 t0 36,112,0 r 48,84,0 46,84,0", 48);
  bool grid = true, two = true; int open = 0, most = 0; std::vector<int> on;
  for (auto& e : c) { int k = e.a >> 4; if (k == 9) { open++; if (e.step != (int)e.step) grid = false; } if (k == 8) open--; most = open > most ? open : most; }
  ok("every note on lands exactly on its step, 3 times round", grid);
  ok("a slide overlaps, 2 notes at most", most == 2, std::to_string(most));
  ok("none is left hanging after STOP", open == 0, std::to_string(open));
  int n1 = 0; for (auto& e : c) if (e.a >> 4 == 9 && e.step < 16) n1++;
  int n3 = 0; for (auto& e : c) if (e.a >> 4 == 9 && e.step >= 32) n3++;
  ok("the third loop plays what the first did", n1 == n3 && n1 > 6, std::to_string(n1) + " / " + std::to_string(n3));
  ok("accent velocity passes through", ta.find("9 36 84") != std::string::npos && text(c).find("9 36 112") != std::string::npos);

  // a held note across the loop end, and a shorter pattern
  auto d = play("bass 1200 3 2 36,100,1 t0", 4);
  ok("channel 4, 2 steps, a tie round the loop", text(d, true) == "b3 65 0,93 36 100,83 36 0,b3 65 0,93 36 100,83 36 0,b3 65 0,b3 121 0", text(d, true));

  // what the panel refuses
  Pat p;
  const char* no[] = {"bass 1900 0 16 36,84,0", "bass 99 0 1 r", "bass 1200 16 1 r", "bass 1200 0 1 x", "bass 1200 0 2 r r r", "bass 1200 0 1 200,84,0", "bass 1200 0 1 36,0,0", "bass 1200 0 1 t2"};
  bool all = true; for (auto s : no) if (parse(s, p)) { all = false; printf("     took: %s\n", s); }
  ok("a bad line is refused", all);
  ok("a good one is taken", parse("bass 1250 0 1 r", p) && p.len == 1 && p.bpm10 == 1250);
  // STOP while a note sounds (before its 55% let-go), and while a slide holds two: nothing may hang
  auto hang = [](const std::vector<Ev>& ev) { int open = 0; for (auto& e : ev) { if (e.a >> 4 == 9) open++; if (e.a >> 4 == 8) open--; } return open; };
  auto s1 = play("bass 1900 0 4 36,84,0 r r r", 16, true, 0.3);
  ok("STOP while a note sounds: it lets go", hang(s1) == 0 && text(s1) == "b 65 0,9 36 84,8 36 0,b 65 0,b 121 0", text(s1));
  auto s2 = play("bass 1900 0 4 36,84,1 43,84,1 t0 r", 16, true, 1.9);
  ok("STOP in a slide: it lets go of the note it holds", hang(s2) == 0, text(s2));
  bool all2 = true; for (double at = 0; at < 9; at += 0.05) { auto s = play("bass 1900 0 8 36,84,1 43,112,1 t1 41,84,0 r 41,84,1 41,84,1 t0", 16, true, at); if (hang(s)) { all2 = false; printf("     hangs at step %.2f: %s\n", at, text(s).c_str()); break; } }
  ok("STOP at any moment: nothing hangs", all2);
  printf(bad ? "%d FAILED\n" : "ALL OK\n", bad);
  return bad != 0;
}
