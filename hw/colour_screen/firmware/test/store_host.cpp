// How the panel keeps its drive without power (s2000_panel/store.h) on a PC: the power is cut at every single step of the writing, and after
// it the drive has to be the one from before or the new one, never a mix.
// store_body.h = store.h without its #include lines and its web part:
//   sed '/^#/d;/^static void chunk/,$d' s2000_panel/store.h > store_body.h ; g++ -std=c++17 -O2 -static -I. test/store_host.cpp -o store_host
#include <bitset>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <vector>
using std::min; using std::max;
struct String { std::string s; String(const char* t = "") : s(t) {} String(uint32_t n) : s(std::to_string(n)) {} friend String operator+(String a, const String& b) { a.s += b.s; return a; } };
struct Cut {}; struct Stop {};
static uint32_t now = 0, until = 0, notes = 0; static int bad = 0; static std::function<bool()> done;      // notes: until then something plays
static uint32_t millis() { return now; }
namespace akai { enum State : uint8_t { AWAY, OLD_OS, READY }; static State state = READY; static uint32_t sent = 0; }
static void delay(uint32_t ms) { now += ms; if (now < notes) akai::sent++; if (now >= until || done()) throw Stop{}; }
namespace scsi {
constexpr uint32_t DRIVE = 4u << 20; static uint8_t ram[DRIVE]; static bool on = false; static uint32_t used = 0;
static struct { uint8_t* mem = nullptr; void (*wrote)(uint32_t, uint32_t) = nullptr; } disk;
static bool room() { if (!disk.mem) { disk.mem = ram; memset(ram, 0, DRIVE); } return true; }
static String turn(bool want) { if (want) room(); on = want; return ""; }
static bool driveActive(uint32_t within) { return used && now - used < within; }
}
// the flash: erasing makes ones, writing only makes zeros; a cut leaves the piece half done
struct esp_partition_t { uint32_t size; }; static esp_partition_t area{0x7E0000}; static std::vector<uint8_t> flash(0x7E0000, 0xA5);
enum { ESP_OK, ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_FAT }; static long ops = 0, cutAt = -1; static std::bitset<2016> broken;
static const esp_partition_t* esp_partition_find_first(int, int, const char*) { return &area; }
static int esp_partition_read(const esp_partition_t*, uint32_t at, void* to, uint32_t n) { if (at + n > flash.size()) { bad++; return 1; } memcpy(to, &flash[at], n); return ESP_OK; }
static int esp_partition_erase_range(const esp_partition_t*, uint32_t at, uint32_t n) {
  if (at % 4096 || n != 4096) bad++;
  bool cut = ++ops == cutAt; for (uint32_t i = 0; i < n; i++) if (!cut || rand() & 1) flash[at + i] = 0xFF;
  now += 45; if (cut) throw Cut{}; return ESP_OK;
}
static int esp_partition_write(const esp_partition_t*, uint32_t at, const void* from, uint32_t n) {
  bool cut = ++ops == cutAt; if (cut) n = rand() % n;
  for (uint32_t i = 0; i < n; i++) flash[at + i] &= ((const uint8_t*)from)[i];
  if (broken[at / 4096]) flash[at + 7] = 0;
  now += 12; if (cut) throw Cut{}; return ESP_OK;
}
static uint32_t esp_rom_crc32_le(uint32_t c, const uint8_t* p, uint32_t n) { c = ~c; while (n--) { c ^= *p++; for (int k = 0; k < 8; k++) c = c >> 1 ^ (c & 1 ? 0xEDB88320u : 0); } return ~c; }
#include "store_body.h"
}  // namespace store

using Drive = std::vector<uint8_t>; using Change = std::function<void()>;
static void power() {                                                // off and on again: only the flash stays
  using namespace store; memset(dirty, 0, sizeof dirty); memset(buf, 0, sizeof buf); kept.reset(); next.reset(); headOk = loaded = old = news = false;
  places = turn = waiting = failed = touched = 0; scsi::disk.mem = nullptr; scsi::used = 0; now += 10000; begin(); scsi::room();
}
static Drive drive() { return Drive(scsi::ram, scsi::ram + scsi::DRIVE); }
static bool run(uint32_t ms, std::function<bool()> f) { until = now + ms; done = f; try { store::task(nullptr); } catch (Stop) { return true; } catch (Cut) {} return false; }      // false = the power went
static bool keepAll() { return run(900000, [] { return !store::waiting; }); }
static void put(uint32_t at, const Drive& d) { memcpy(scsi::disk.mem + at, d.data(), d.size()); scsi::disk.wrote(at, d.size()); }                  // as /disk and the S2000 do it
static Drive noise(uint32_t n) { Drive d(n); for (auto& b : d) b = rand() >> 3 | 1; return d; }
static void is(const char* what, bool ok, const std::string& more = "") { bad += !ok; printf("%-86s %s %s\n", what, ok ? "ok" : "WRONG", more.c_str()); }
// one change on top of what is kept: whole in the end, and with the power cut at every step (or every nth): old or new
static void cuts(const char* what, const Change& change, int step = 1, bool mayBeEmpty = false) {
  Drive before = drive(), none(scsi::DRIVE); auto start = flash; change(); Drive after = drive(); long from = ops; cutAt = -1; bool all = keepAll(); long n = ops - from; auto end = flash; power();
  int olds = 0, news = 0, empty = 0, mix = 0; bool same = all && drive() == after;
  for (long k = 1; k <= n; k += step) {
    flash = start; power(); change(); cutAt = ops + k; bool went = !keepAll(); cutAt = -1; power(); Drive d = drive();
    if (!went) mix++; else if (d == after) news++; else if (d == before) olds++; else if (mayBeEmpty && d == none) empty++; else mix++;
    if (k % (step * 16) == 1) { change(); keepAll(); power(); if (drive() != after) mix++; }       // and after such a cut the same change goes through
  }
  flash = end; power();
  is(what, same && !mix && olds, std::to_string(n) + " steps, after a cut: " + std::to_string(olds) + " x old, " + std::to_string(news) + " x new" + (empty ? ", " + std::to_string(empty) + " x empty" : "") + ", " + std::to_string(mix) + " x a mix");
}
int main() {
  constexpr uint32_t K = 1024, CL = 8 * K; srand(1);
  power(); is("a new panel: empty", drive() == Drive(scsi::DRIVE) && store::line().s.find("nothing to keep yet") != std::string::npos, store::line().s.substr(0, 26));
  Drive list = noise(3 * K), list2 = noise(3 * K), list3 = noise(3 * K);
  cuts("the first kit (sounds, then the list)", [&] { srand(2); put(3 * CL, noise(20 * CL)); put(0, list); });
  cuts("a second kit", [&] { srand(3); put(23 * CL, noise(25 * CL)); put(0, list2); });
  cuts("the first one erased and another one sent over it at once", [&] { srand(4); put(0, list); put(3 * CL, noise(18 * CL)); put(0, list3); });
  cuts("only the list", [&] { put(0, list2); });
  cuts("the S2000 saves into a folder that is there", [&] { srand(5); put(5 * CL, noise(600)); put(60 * CL, noise(3 * CL)); put(0, list); });
  cuts("a folder made empty (zeros)", [&] { put(3 * CL, Drive(18 * CL)); put(0, list3); });
  // notes: nothing is written while something plays, then it goes on by itself
  put(100 * CL, noise(4 * CL)); long o = ops; uint32_t t; notes = now + 60000; run(60000, [] { return false; }); is("something plays for a minute: nothing is written", ops == o && store::waiting >= 8, store::line().s.substr(0, 32));
  t = now; run(30000, [&] { return ops != o; }); is("then it starts within 3 s", now - t < 3100, std::to_string(now - t) + " ms after the last note");
  keepAll(); is("and says when it is kept", store::line().s.find("kept without power") != std::string::npos);
  // an older panel's flash: each piece in its own place and a head
  auto olden = [&](const Drive& d) { store::Head h; memcpy(h.magic, "S2KDISK1", 8); h.blocks = scsi::DRIVE / 512; h.sure = ~h.blocks; memset(&flash[0], 255, 4096); memcpy(&flash[0], &h, sizeof h); memcpy(&flash[store::DATA], d.data(), d.size()); power(); };
  srand(6); Drive a = noise(scsi::DRIVE); flash.assign(flash.size(), 0xFF); olden(a); is("what an older panel kept is there", drive() == a && store::line().s.find("kept without power") != std::string::npos);
  cuts("   a kit on top of it", [&] { srand(7); put(200 * CL, noise(12 * CL)); put(0, list); });
  srand(8); Drive b = noise(scsi::DRIVE); olden(b); is("an older panel wrote in between: its drive counts", drive() == b);
  cuts("   and a kit on top of that", [&] { srand(9); put(300 * CL, noise(12 * CL)); put(0, list2); });
  for (int k = 0; k < 2; k++) cuts(k ? "a whole other drive once more" : "a whole other drive (the flash has no room for both: may be empty)", [&] { srand(10 + k); put(0, noise(scsi::DRIVE)); }, 29, true);
  // bad places in the flash
  for (int i = 16; i < 2016; i += 7) broken[i] = 1;
  flash.assign(flash.size(), 0xFF); power(); srand(12); put(3 * CL, noise(30 * CL)); put(0, list); Drive d = drive(); bool all = keepAll(); uint32_t f = store::failed; power(); is("bad places in the flash are passed by", all && f && drive() == d, std::to_string(f) + " of them");
  printf(bad ? "%d WRONG\n" : "ALL OK\n", bad); return bad != 0;
}
