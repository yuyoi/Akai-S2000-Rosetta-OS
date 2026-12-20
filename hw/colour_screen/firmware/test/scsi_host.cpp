// The disk in scsi_target.h against a made-up Akai on a PC. Build: g++ -O2 -std=c++17 -static scsi_host.cpp -o scsi_host.exe
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <vector>
#include "../s2000_panel/scsi_target.h"
using namespace scsi;
enum { ATN = 1, BSY = 2, ACK = 4, RST = 8, SEL = 16, REQ = 32, IO = 64, CD = 128, MSG = 256, DBP = 1 << 9, DB = 1 << 10 };
std::atomic<uint32_t> us_{0}, akai{0}; std::atomic<bool> quit{false};
uint32_t bus() { return us_ | akai; }
uint32_t code(uint8_t b) { return b * (uint32_t)DB | (__builtin_popcount(b) & 1 ? 0 : DBP); }
uint32_t now() { using namespace std::chrono; return (uint32_t)duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count(); }
struct PC {
  static void set(uint32_t m, bool on) { if (on) us_ |= m; else us_ &= ~m; }
  static uint32_t lines() { return bus() & 31; }
  static uint32_t ackRst() { return bus() & (ACK | RST); } static void next(uint8_t b) { put(b); } static constexpr uint32_t TICKS = 1; static uint32_t ticks() { return us(); }
  static bool io() { return bus() & IO; }
  static uint8_t data(bool& ok) { uint32_t b = bus(); uint8_t d = b / DB; ok = (b & (DB * 255 | DBP)) == code(d); return d; }
  static void letGo() { us_ &= ~(DB * 255u | DBP); }
  static void put(uint8_t b) { uint32_t o = us_; us_ = (o & ~(DB * 255u | DBP)) | code(b); }
  static void phase(Phase p) { uint32_t o = us_; us_ = (o & ~(IO | CD | MSG)) | (p & 1 ? IO : 0) | (p & 2 ? CD : 0) | (p & 4 ? MSG : 0); }
  static void bsy(bool on) { set(BSY, on); } static void req(bool on) { set(REQ, on); } static void freeAll() { us_ = 0; }
  static void settle() {} static void nap() { std::this_thread::yield(); }
  static uint32_t us() { return now(); } static uint32_t ms() { return now() / 1000; }
};
Disk<PC> disk; int bad = 0;
#define CHECK(x) do { if (!(x)) { printf("  WRONG: line %d %s\n", __LINE__, #x); bad++; } } while (0)
bool wait(uint32_t m, bool on, uint32_t lim = 200000) { uint32_t t = now(); while (!!(bus() & m) != on) if (now() - t > lim) return false; return true; }
struct Got { bool answered = false, done = false; int status = -1; std::vector<uint8_t> in; std::vector<int> msgs; int phases = 0; };
// hang: stop answering after this many data bytes; rst: pull RST there instead
Got talk(int id, std::vector<uint8_t> cdb, std::vector<uint8_t> out = {}, std::vector<uint8_t> msgs = {0x80}, int hang = -1, bool rst = false) {
  Got g; size_t ci = 0, oi = 0, mi = 0; int n = 0;
  if (!wait(BSY | SEL, false)) { printf("  bus not free\n"); bad++; return g; }
  akai = SEL | code(1 << 6 | 1 << id) | (msgs.size() ? ATN : 0);
  if (!wait(BSY, true, 50000)) { akai = 0; return g; }
  g.answered = true; akai &= ATN;
  uint32_t t = now();
  while (bus() & BSY) {
    if (now() - t > 8000000) { printf("  stuck\n"); bad++; akai = 0; return g; }
    if (!(bus() & REQ)) continue;
    uint32_t b = bus(); int ph = (b & IO ? 1 : 0) | (b & CD ? 2 : 0) | (b & MSG ? 4 : 0); g.phases |= 1 << ph;
    if (ph < 2 && n++ == hang) { if (rst) { akai = RST; std::this_thread::sleep_for(std::chrono::milliseconds(1)); } else std::this_thread::sleep_for(std::chrono::seconds(6)); akai = 0; wait(BSY, false); return g; }
    uint32_t atn = akai & ATN, put = 0;
    if (ph & 1) { uint8_t d = b / DB; CHECK((b & (DB * 255 | DBP)) == code(d)); if (ph == DATA_IN) g.in.push_back(d); else if (ph == STATUS) g.status = d; else { g.msgs.push_back(d); g.done = d == 0; } }
    else { uint8_t d = 0; if (ph == COMMAND) d = ci < cdb.size() ? cdb[ci++] : 0; else if (ph == DATA_OUT) { CHECK(oi < out.size()); d = oi < out.size() ? out[oi++] : 0; } else if (ph == MSG_OUT) { d = mi < msgs.size() ? msgs[mi++] : 8; if (mi >= msgs.size()) atn = 0; } put = code(d); CHECK(!(us_ & (DB * 255u | DBP))); }
    akai = atn | put; akai = atn | put | ACK;
    if (!wait(REQ, false)) { printf("  REQ stays on\n"); bad++; akai = 0; return g; }
    akai = atn;
  }
  if (out.size() && g.status == 0) CHECK(oi == out.size());
  return g;
}
int main() {
  std::vector<uint8_t> mem(8192 * 512); disk.mem = mem.data(); disk.blocks = 8192;
  std::thread esp([] { while (!quit) { if (disk.called()) disk.answer(); else std::this_thread::yield(); } });
  Got g = talk(3, {0, 0, 0, 0, 0, 0}); CHECK(!g.answered);                                          // not our ID
  g = talk(5, {0, 0, 0, 0, 0, 0}); CHECK(g.answered && g.done && g.status == 0);
  g = talk(5, {0, 0, 0, 0, 0, 0}, {}, {}); CHECK(g.done && g.status == 0);                           // an old one without ATN
  g = talk(5, {0, 0, 0, 0, 0, 0}, {}, {0x80, 1, 3, 1, 50, 8}); CHECK(g.done && g.status == 0 && g.msgs.size() == 2 && g.msgs[0] == 7);
  g = talk(5, {0x12, 0, 0, 0, 36, 0}); CHECK(g.in.size() == 36 && !memcmp(&g.in[8], "ROSETTA S2000 PANEL     0.01", 28));
  g = talk(5, {0x12, 0, 0, 0, 5, 0}); CHECK(g.in.size() == 5);
  g = talk(5, {0x12, 0x20, 0, 0, 36, 0}, {}, {}); CHECK(g.in.size() == 36 && g.in[0] == 0x7F);
  g = talk(5, {0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0}); CHECK(g.in.size() == 8 && g.in[2] == 31 && g.in[3] == 255 && g.in[6] == 2);
  g = talk(5, {0x1A, 0, 4, 0, 255, 0}); CHECK(g.in.size() == 12 && g.in[6] == 32 && g.in[10] == 2);
  std::vector<uint8_t> a(256 * 512); for (size_t i = 0; i < a.size(); i++) a[i] = i * 31 + (i >> 8) * 7;
  g = talk(5, {0x0A, 0, 100, 0, 0, 0}, a); CHECK(g.status == 2 && !(g.phases & 1 << DATA_OUT));          // past the end: refused, nothing taken
  g = talk(5, {0x0A, 0, 1, 0, 0, 0}, a); CHECK(g.status == 0 && !memcmp(&mem[256 * 512], a.data(), a.size()));   // 256 blocks at 256
  g = talk(5, {0x08, 0, 1, 0, 0, 0}); CHECK(g.status == 0 && g.in == a);
  g = talk(5, {0x28, 0, 0, 0, 1, 1, 0, 0, 2, 0}); CHECK(g.in.size() == 1024 && !memcmp(g.in.data(), &a[512], 1024));
  g = talk(5, {0x28, 0, 0, 0, 0x1F, 0xFF, 0, 0, 1, 0}); CHECK(g.status == 0 && g.in.size() == 512);   // the very last block
  g = talk(5, {0x28, 0, 0, 0, 0x1F, 0xFF, 0, 0, 2, 0}); CHECK(g.status == 2 && g.in.empty());         // one too many
  g = talk(5, {0x28, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0xFF, 0xFF, 0}); CHECK(g.status == 2);
  g = talk(5, {3, 0, 0, 0, 18, 0}); CHECK(g.in.size() == 18 && g.in[2] == 5 && g.in[12] == 0x21);
  g = talk(5, {3, 0, 0, 0, 18, 0}); CHECK(g.in[2] == 0);
  g = talk(5, {0xC5, 0, 0, 0, 0, 0}); CHECK(g.done && g.status == 2);
  g = talk(5, {0x15, 0x10, 0, 0, 12, 0}, std::vector<uint8_t>(12)); CHECK(g.status == 0);
  uint32_t p = disk.parityErrors; CHECK(p == 0);
  talk(5, {0x08, 0, 0, 0, 1, 0}, {}, {0x80}, 100, true); CHECK(wait(BSY, false));                      // reset in the middle
  g = talk(5, {0, 0, 0, 0, 0, 0}); CHECK(g.done && g.status == 0);
  talk(5, {0x08, 0, 0, 0, 1, 0}, {}, {0x80}, 100); CHECK(!(us_ & 0xFFFFFFFF));                         // the Akai hangs: let go after 5 s
  g = talk(5, {0, 0, 0, 0, 0, 0}); CHECK(g.done && g.status == 0);
  for (int f = 0; f < 2; f++) {                                                                       // the simple and the fast way give the same bytes
    disk.fast = f; std::vector<uint8_t> r(8192); for (auto& x : r) x = rand(); memcpy(&mem[50 * 8192], r.data(), 8192);
    for (int k = 0; k < 20; k++) { g = talk(5, {0x08, 0, 3, 0x20, 16, 0}); CHECK(g.status == 0 && g.in == r); }
    talk(5, {0x08, 0, 0, 0, 1, 0}, {}, {0x80}, f ? 0 : 511, true); CHECK(wait(BSY, false)); talk(5, {0x08, 0, 0, 0, 1, 0}, {}, {0x80}, 511, true); CHECK(wait(BSY, false));
    g = talk(5, {0, 0, 0, 0, 0, 0}); CHECK(g.done && g.status == 0);
  }
  CHECK(disk.parityErrors == p);
  static std::vector<uint8_t> far(100000 * 512); for (auto& x : far) x = rand(); static bool gone = false; static int asked = 0;      // a CD that comes from elsewhere, 64 blocks at a time
  disk.many = 100000; disk.fetch = [](uint32_t b, uint32_t& n) -> const uint8_t* { asked++; if (gone) return nullptr; std::this_thread::sleep_for(std::chrono::milliseconds(30)); n = 64 - b % 64; return &far[b * 512]; };
  for (int f = 0; f < 2; f++) { disk.fast = f;
    g = talk(5, {0x08, 1, 0x86, 0x9F, 1, 0}); CHECK(g.status == 0 && g.in.size() == 512 && !memcmp(g.in.data(), &far[99999 * 512], 512));
    g = talk(5, {0x08, 1, 0, 60, 16, 0}); CHECK(g.status == 0 && g.in.size() == 8192 && !memcmp(g.in.data(), &far[(65536 + 60) * 512], 8192));
    g = talk(5, {0x08, 0, 1, 33, 0, 0}); CHECK(g.status == 0 && g.in.size() == 131072 && !memcmp(g.in.data(), &far[(256 + 33) * 512], 131072)); }
  g = talk(5, {0x08, 1, 0x86, 0x9F, 2, 0}); CHECK(g.status == 2);
  std::vector<uint8_t> was = mem; g = talk(5, {0x0A, 0, 1, 0, 1, 0}, std::vector<uint8_t>(512)); CHECK(g.status == 2 && !(g.phases & 1 << DATA_OUT) && mem == was);      // no writing
  g = talk(5, {0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0}); CHECK(g.in[1] == 1 && g.in[2] == 0x86 && g.in[3] == 0x9F);
  gone = true; g = talk(5, {0x08, 0, 0, 0, 1, 0}); CHECK(g.done && g.status == 2 && g.in.empty()); g = talk(5, {3, 0, 0, 0, 18, 0}); CHECK(g.in[2] == 3);
  disk.fetch = nullptr; g = talk(5, {0x08, 0, 1, 0, 1, 0}); CHECK(g.status == 0 && !memcmp(g.in.data(), &mem[256 * 512], 512));       // and the old drive is back
  quit = true; esp.join();
  printf("%u commands, %d wrong\n", (unsigned)disk.count, bad); return bad != 0;
}
