// Taking turns on one bus, on a PC: the Akai loads from our drive while we keep calling it. Both of our halves (the drive and the
// caller) share ONE set of wires, as on the ESP. The Akai behaves like its driver (0FE4:FA8C): before every disk command it
// serves whoever called it, and if it is called while it waits for the bus, it serves that first and tries again.
#include <atomic>
#include <chrono>
#include <cstdio>
#include <mutex>
#include <random>
#include <thread>
#include <vector>
#include "../s2000_panel/scsi_caller.h"
using namespace scsi;
enum { ATN = 1, BSY = 2, ACK = 4, RST = 8, SEL = 16, REQ = 32, IO = 64, CD = 128, MSG = 256, DBP = 1 << 9, DB = 1 << 10 };
std::atomic<uint32_t> side[2]; std::atomic<bool> quit{false}, go{true}; std::mutex taking;      // taking: deciding who gets the bus happens in one go, as in the chips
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
  static Phase now() { uint32_t b = bus(); return (Phase)((b & IO ? 1 : 0) | (b & CD ? 2 : 0) | (b & MSG ? 4 : 0)); }
  static bool reqOn() { return bus() & REQ; } static bool bsyOn() { return bus() & BSY; } static bool selOn() { return bus() & SEL; }
  static void ack(bool on) {
    if (S == 1 && on) { static uint32_t n = 0; if (++n % 40009 == 0) std::this_thread::sleep_for(std::chrono::milliseconds(35)); }      // the Akai is slow halfway a transfer, longer than our patience
    set(ACK, on); } static void sel(bool on) { set(SEL, on); } static void drop() { side[S] = 0; }
  static uint8_t raw() { return bus() / DB; } static void putRaw(uint8_t b) { side[S] |= b * (uint32_t)DB; }
  static void hold() { taking.lock(); } static void resume() { taking.unlock(); }
};
Disk<PC<0>> drive; Caller<PC<0>> esp; Disk<PC<1>> remote; Caller<PC<1>> akai; std::atomic<int> bad{0};
#define CHECK(x) do { if (!(x)) { if (bad++ < 12) printf("  WRONG: line %d %s\n", __LINE__, #x); } } while (0)

int main(int argc, char** argv) {
  int seconds = argc > 1 ? atoi(argv[1]) : 10;
  std::vector<uint8_t> disk(8192 * 512), box(2048 * 512), truth;
  std::mt19937 seed(7); for (auto& b : disk) b = seed(); truth = disk;
  drive.mem = disk.data(); drive.blocks = 8192; drive.id = 5; remote.mem = box.data(); remote.blocks = 2048; remote.id = 6; akai.me = 6; esp.me = 7;
  std::atomic<uint32_t> loads{0}, waits{0}, calls{0}, busy{0}, worst{0};

  std::thread worker([&] { while (!quit) { if (drive.called()) drive.answer(); else std::this_thread::yield(); } });
  std::thread sampler([&] {
    std::mt19937 r(1); std::vector<uint8_t> in(64 * 512);
    auto serve = [&] { while (remote.called()) remote.answer(); };
    auto command = [&](std::vector<uint8_t> c, const uint8_t* out, uint32_t n, uint32_t& got, uint8_t& st) {
      for (int i = 0; i < 2000; i++) { serve(); Result x = akai.call(5, c.data(), c.size(), out, n, in.data(), in.size(), got, st); if (x != BUS_BUSY) return x; waits++; }
      return BUS_BUSY; };
    while (go) {
      uint32_t at = r() % 8100, n = 1 + r() % 60, got; uint8_t st; bool write = r() % 4 == 0; std::vector<uint8_t> w(n * 512);
      if (write) { for (auto& b : w) b = r(); CHECK(command({0x2A, 0, 0, 0, uint8_t(at >> 8), uint8_t(at), 0, 0, uint8_t(n), 0}, w.data(), w.size(), got, st) == OK && st == 0); std::copy(w.begin(), w.end(), truth.begin() + at * 512); }
      else { CHECK(command({0x28, 0, 0, 0, uint8_t(at >> 8), uint8_t(at), 0, 0, uint8_t(n), 0}, nullptr, 0, got, st) == OK && st == 0 && got == n * 512 && !memcmp(in.data(), &truth[at * 512], got)); }
      loads++;
      if (r() % 20 == 0) { uint32_t t = now_(), away = r() % 8000; while (now_() - t < away) { if (r() % 2) serve(); std::this_thread::yield(); } }      // it does something else
    }
    uint32_t t = now_(); while (now_() - t < 400000 && !quit) serve();
    while (!quit) serve();
  });
  std::thread panel([&] {
    std::mt19937 r(2); std::vector<uint8_t> in(4096); uint32_t count = 0;
    while (go) {
      uint8_t msg[512]; for (auto& b : msg) b = r(); uint8_t at = count++ % 200; uint32_t t = now_(), got; uint8_t st; Result x;
      uint8_t wr[6] = {0x0A, 0, 0, at, 1, 0}, rd[6] = {0x08, 0, 0, at, 1, 0};
      auto call = [&](const uint8_t* c, const uint8_t* o, uint32_t n) { while ((x = esp.call(6, c, 6, o, n, in.data(), in.size(), got, st)) == BUS_BUSY || x == NO_ANSWER) { busy++; std::this_thread::yield(); } return x; };
      CHECK(call(wr, msg, 512) == OK && st == 0); CHECK(call(rd, nullptr, 0) == OK && got == 512 && !memcmp(in.data(), msg, 512));
      uint32_t d = now_() - t; if (d > worst) worst = d; calls += 2;
      t = now_(); while (now_() - t < r() % 2000) std::this_thread::yield();
    }
  });
  std::this_thread::sleep_for(std::chrono::seconds(seconds)); go = false; panel.join(); std::this_thread::sleep_for(std::chrono::milliseconds(100)); quit = true; sampler.join(); worker.join();
  CHECK(disk == truth); CHECK(!side[0] && !side[1]); CHECK(drive.parityErrors == 0 && remote.parityErrors == 0 && drive.gaveUp == 0 && remote.gaveUp == 0); CHECK(loads > 50 && calls > 50);
  printf("%u disk commands, %u calls to the Akai, we waited %u times, it waited %u times, our worst wait %u ms, %d wrong\n", (unsigned)loads, (unsigned)calls, (unsigned)busy, (unsigned)waits, (unsigned)worst / 1000, (int)bad);
  return bad != 0;
}
