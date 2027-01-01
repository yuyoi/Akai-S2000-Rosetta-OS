// scsi_caller.h against our own disk (scsi_target.h) as the one that answers, on a PC.
#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>
#include <vector>
#include "../s2000_panel/scsi_caller.h"
using namespace scsi;
enum { ATN = 1, BSY = 2, ACK = 4, RST = 8, SEL = 16, REQ = 32, IO = 64, CD = 128, MSG = 256, DBP = 1 << 9, DB = 1 << 10 };
std::atomic<uint32_t> side[2]; std::atomic<bool> quit{false}, deaf{false};
uint32_t code(uint8_t b) { return b * (uint32_t)DB | (__builtin_popcount(b) & 1 ? 0 : DBP); }
uint32_t now_() { using namespace std::chrono; return (uint32_t)duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count(); }
template <int S> struct PC {
  static uint32_t bus() { return side[0] | side[1]; }
  static void set(uint32_t m, bool on) { if (on) side[S] |= m; else side[S] &= ~m; }
  static uint32_t lines() { return bus() & 31; }
  static uint32_t ackRst() { return bus() & (ACK | RST); } static void next(uint8_t b) { put(b); } static constexpr uint32_t TICKS = 1; static uint32_t ticks() { return us(); }
  static bool io() { return bus() & IO; }
  static uint8_t data(bool& ok) { uint32_t b = bus(); uint8_t d = b / DB; ok = (b & (DB * 255 | DBP)) == code(d); return d; }
  static void letGo() { side[S] &= ~(DB * 255u | DBP); }
  static void put(uint8_t b) { uint32_t o = side[S]; side[S] = (o & ~(DB * 255u | DBP)) | code(b); }
  static void phase(Phase p) { uint32_t o = side[S]; side[S] = (o & ~(IO | CD | MSG)) | (p & 1 ? IO : 0) | (p & 2 ? CD : 0) | (p & 4 ? MSG : 0); }
  static void bsy(bool on) { set(BSY, on); } static void req(bool on) { set(REQ, on); } static void freeAll() { side[S] = 0; }
  static void settle() { uint32_t t = now_(); while (now_() - t < 2) std::this_thread::yield(); } static void settle0() {} static void nap() { std::this_thread::yield(); }
  static uint32_t us() { return now_(); } static uint32_t ms() { return now_() / 1000; }
  // the caller's
  static Phase now() { uint32_t b = bus(); return (Phase)((b & IO ? 1 : 0) | (b & CD ? 2 : 0) | (b & MSG ? 4 : 0)); }
  static bool reqOn() { return bus() & REQ; } static bool bsyOn() { return bus() & BSY; } static bool selOn() { return bus() & SEL; }
  static void ack(bool on) { set(ACK, on); } static void sel(bool on) { set(SEL, on); } static void drop() { side[S] = 0; }
  static void hold() {} static void resume() {}
  static uint8_t raw() { return bus() / DB; } static void putRaw(uint8_t b) { side[S] |= b * (uint32_t)DB; }
};
Disk<PC<1>> akai; Caller<PC<0>> esp; int bad = 0;
#define CHECK(x) do { if (!(x)) { printf("  WRONG: line %d %s\n", __LINE__, #x); bad++; } } while (0)
int main() {
  std::vector<uint8_t> mem(8192 * 512), in(200000); akai.mem = mem.data(); akai.blocks = 8192; akai.id = 6;
  std::thread t([] { while (!quit) { if (!deaf && akai.called()) akai.answer(); else std::this_thread::yield(); } });
  uint32_t got; uint8_t st; Result r;
  auto go = [&](int id, std::vector<uint8_t> c, std::vector<uint8_t> out = {}) { r = esp.call(id, c.data(), c.size(), out.data(), out.size(), in.data(), in.size(), got, st); CHECK(!side[0]); };
  for (int id = 0; id < 6; id++) { go(id, {0x12, 0, 0, 0, 36, 0}); CHECK(r == NO_ANSWER); }
  go(6, {0x12, 0, 0, 0, 36, 0}); CHECK(r == OK && st == 0 && got == 36 && !memcmp(&in[8], "ROSETTA", 7));
  go(6, {0, 0, 0, 0, 0, 0}); CHECK(r == OK && st == 0 && got == 0);
  go(6, {0xC5, 0, 0, 0, 0, 0}); CHECK(r == OK && st == 2);
  std::vector<uint8_t> a(20 * 512); for (size_t i = 0; i < a.size(); i++) a[i] = i * 31 + (i >> 8) * 7;
  for (int n = 0; n < 50; n++) { a[3] = n; go(6, {0x0A, 0, 0, 9, 20, 0}, a); CHECK(r == OK && st == 0 && !memcmp(&mem[9 * 512], a.data(), a.size()));
    go(6, {0x08, 0, 0, 9, 20, 0}); CHECK(r == OK && got == a.size() && !memcmp(in.data(), a.data(), a.size())); }
  deaf = true; go(6, {0, 0, 0, 0, 0, 0}); CHECK(r == NO_ANSWER);
  side[1] = BSY; go(6, {0, 0, 0, 0, 0, 0}); CHECK(r == BUS_BUSY); side[1] = 0;                    // somebody else is talking
  std::thread h([] { while (!(side[0] & SEL) || side[0] & BSY) std::this_thread::yield(); side[1] = BSY; });   // answers, then says nothing
  go(6, {0, 0, 0, 0, 0, 0}); CHECK(r == LOST); h.join(); side[1] = 0; deaf = false;
  go(6, {0, 0, 0, 0, 0, 0}); CHECK(r == OK && st == 0);
  CHECK(akai.parityErrors == 0);
  quit = true; t.join(); printf("%u calls, longest %u us, %d wrong\n", (unsigned)esp.calls, (unsigned)esp.longest, bad); return bad != 0;
}
