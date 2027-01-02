// Keeps the drive's 4 MB without power: a copy in the flash's data area ("ffat" in partitions.csv, used raw). The drive itself
// always works in fast memory; changed pieces go to the flash afterwards, while nobody plays and the Akai leaves the drive alone
// (writing flash stops the whole ESP for about 50 ms). Over Wi-Fi: GET /disk?at=&n= reads it, POST /disk?at= writes it.
// A power cut leaves the drive as it was before or as it is now, never a mix of both: a changed piece goes to a free place (the
// flash holds nearly two drives), and when all of them are there, a new table says where each piece lies. Two tables take turns.
#pragma once
#include <bitset>
#include <esp_partition.h>
#include <esp_rom_crc.h>
#include "scsi.h"
#include "akai.h"
#include "sounds.h"
#include "web_es5.h"

namespace store {
constexpr uint32_t SECTOR = 4096, DATA = 0x10000, PIECES = scsi::DRIVE / SECTOR, PLACES = 2000;       // the pieces start after one 64 KB block for the tables
constexpr uint16_t NONE = 0xFFFF;                                    // no place: this piece is all zeros
struct Head { char magic[8]; uint32_t blocks, sure; };               // at 0, from an older panel: each piece in its own place. It counts as long as it is there
struct Table { char magic[8]; uint32_t turn; uint16_t place[PIECES]; uint32_t sum; };               // at SECTOR and 2 * SECTOR: the whole one with the higher turn counts
static const esp_partition_t* part = nullptr;
static uint8_t dirty[PIECES]; static bool headOk = false, loaded = false, old = false, news = false;  // old = a Head is there, news = place[] is not in the flash yet
alignas(4) static uint8_t buf[SECTOR]; static uint16_t place[PIECES]; static std::bitset<PLACES> kept, next;       // places in use: by the table in the flash, by place[]
static uint32_t places = 0, turn = 0;
static volatile uint32_t waiting = 0, saved = 0, failed = 0; static volatile bool uploading = false; static volatile uint32_t touched = 0;
static String error; static uint32_t upAt = 0, upFrom = 0; static bool wasOn = false;

static void mark(uint32_t at, uint32_t n) { touched = millis(); if (!waiting) waiting = 1; for (uint32_t s = at / SECTOR; n && s <= (at + n - 1) / SECTOR && s < sizeof dirty; s++) dirty[s] = 1; }

static uint32_t sum(const Table& t) { return esp_rom_crc32_le(0, (const uint8_t*)&t, sizeof t - sizeof t.sum); }
static uint32_t table(uint32_t k) {                                  // reads table 1 or 2 into buf: its turn, 0 = not a whole one
  Table& t = *(Table*)buf;
  return esp_partition_read(part, k * SECTOR, &t, sizeof t) == ESP_OK && !memcmp(t.magic, "S2KDISK2", 8) && t.sum == sum(t) ? t.turn : 0;
}
static bool load(const Table& t) {                                   // neighbours in one go
  for (uint32_t i = 0, n; i < PIECES; i += n) {
    for (n = 1; t.place[i] != NONE && i + n < PIECES && t.place[i + n] == t.place[i] + n; n++) {}
    if (t.place[i] != NONE && esp_partition_read(part, DATA + t.place[i] * SECTOR, scsi::disk.mem + i * SECTOR, n * SECTOR) != ESP_OK) return false;
  }
  return true;
}
static void begin() {                                                // early in setup(): the Akai calls its drives while it starts
  part = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_FAT, nullptr);
  if (part && part->size < DATA + scsi::DRIVE) part = nullptr;
  scsi::disk.wrote = mark; memset(place, 0xFF, sizeof place);
  if (!part) return;
  places = min(PLACES, (part->size - DATA) / SECTOR);
  Table& t = *(Table*)buf; Head h; uint32_t a = table(1), b = table(2); turn = max(a, b);
  old = esp_partition_read(part, 0, &h, sizeof h) == ESP_OK && !memcmp(h.magic, "S2KDISK1", 8) && h.blocks == scsi::DRIVE / 512 && h.sure == ~h.blocks;
  if (old) for (uint32_t i = 0; i < PIECES; i++) t.place[i] = i; else if (!turn) return; else if (a > b) table(1);
  headOk = true; for (uint16_t p : t.place) if (p < places) kept[p] = 1;
  if (!scsi::room()) return;
  loaded = load(t);
  if (loaded) { memcpy(place, t.place, sizeof place); next = kept; } else memset(scsi::disk.mem, 0, scsi::DRIVE);
}

static bool same(uint32_t p) {                                       // buf = what lies in place p?
  static uint8_t b[SECTOR];
  return esp_partition_read(part, DATA + p * SECTOR, b, SECTOR) == ESP_OK && !memcmp(buf, b, SECTOR);
}
static bool wipe(uint32_t at) { return esp_partition_erase_range(part, at, SECTOR) == ESP_OK; }
static bool write(uint32_t at, uint32_t n) { return wipe(at) && esp_partition_write(part, at, buf, n) == ESP_OK; }
static bool forget() {                                               // the stale table first: it may point at pieces that are gone
  for (uint32_t k : {1 + (turn + 1) % 2, 1 + turn % 2, uint32_t(0)}) if (!wipe(k * SECTOR)) return false;
  headOk = old = false; kept.reset(); return true;
}
static uint32_t spot() {                                             // a free place, each time a later one: it wears the flash evenly and passes a bad place
  static uint32_t at = 0;
  for (uint32_t n = 0; n < places; n++) { uint32_t p = at; at = (at + 1) % places; if (!kept[p] && !next[p]) return p; }
  return places;
}
static bool keep(uint32_t i) {                                       // piece i as it is now
  uint16_t p = place[i]; bool empty = true; memcpy(buf, scsi::disk.mem + i * SECTOR, SECTOR);
  for (uint32_t k = 0; k < SECTOR && empty; k++) empty = !buf[k];
  if (p == NONE ? empty : same(p)) return true;
  if (p != NONE) next[p] = 0;
  place[i] = NONE; news = true; if (empty) return true;
  uint32_t to = spot();
  if (to == places) { if (!forget()) return false; to = spot(); }    // almost a whole drive of changes at once: the old one has to go first
  if (!write(DATA + to * SECTOR, SECTOR) || !same(to)) return false;
  place[i] = to; next[to] = 1; saved = saved + 1; return true;
}
static bool tell() {                                                 // every piece is there: from here on the new table counts
  Table& t = *(Table*)buf; uint32_t k = 1 + (turn + 1) % 2;
  memcpy(t.magic, "S2KDISK2", 8); t.turn = turn + 1; memcpy(t.place, place, sizeof place); t.sum = sum(t);
  if (!write(k * SECTOR, sizeof t) || table(k) != turn + 1 || (old && !wipe(0))) return false;
  old = news = false; headOk = true; turn++; kept = next; return true;
}
static void task(void*) {
  uint32_t sent = 0, quiet = 0;
  for (;;) {
    delay(30);
    static bool up = false;                                          // the drive comes on once the Akai has started: it can't get in the way of that
    if (!up && akai::state == akai::READY) { up = true; if (!uploading) scsi::turn(true); }
    if (sent != akai::sent) { sent = akai::sent; quiet = millis(); }
    uint32_t n = 0; int first = -1; for (uint32_t i = 0; i < PIECES; i++) if (dirty[i]) { n++; if (first < 0) first = i; }
    waiting = n + news;
    if (!waiting || !part || !scsi::disk.mem || uploading || scsi::driveActive(3000) || millis() - touched < 2000 || millis() - quiet < 1500) continue;
    if (n) dirty[first] = 0;
    if (n ? keep(first) : tell()) continue;
    if (n) dirty[first] = 1;
    failed = failed + 1; delay(1000);
  }
}

static String line() {
  return String("disk: ") + (!part ? "no flash area, it forgets without power" : waiting ? String(waiting * 4) + " KB still to be kept" : headOk ? "kept without power" : "nothing to keep yet") +
         ", " + saved + " pieces written, " + failed + " failed, " + (loaded ? "read back at the start" : "empty at the start") + (scsi::on ? ", drive on\n" : ", drive off\n");
}

static void chunk(WebServer& http) {                                 // runs in the web task
  HTTPUpload& u = http.upload();
  if (u.status == UPLOAD_FILE_START) {
    error = ""; upFrom = upAt = strtoul(http.arg("at").c_str(), nullptr, 0);
    if (http.header("X-Rosetta") != "1") { error = "Use the panel's page."; return; }
    if (!scsi::room()) { error = "No memory for the drive."; return; }
    if (scsi::driveActive(1000)) { error = "The S2000 is using the drive. Try again in a moment."; return; }
    wasOn = scsi::on; scsi::on = false; uploading = true;             // a half-sent disk is not shown to the Akai
  } else if (u.status == UPLOAD_FILE_WRITE && !error.length()) {
    if (upAt > scsi::DRIVE || u.currentSize > scsi::DRIVE - upAt) { error = "Too big for the 4 MB drive."; return; }
    memcpy(scsi::disk.mem + upAt, u.buf, u.currentSize); mark(upAt, u.currentSize); upAt += u.currentSize;
  } else if (u.status == UPLOAD_FILE_ABORTED) { error = "Cut off"; if (uploading) { uploading = false; scsi::on = wasOn; } }
}

static void page(WebServer& http) {
  http.on("/sounds", [&http] { http.send_P(200, "text/html", WEB_SOUNDS); });
  http.on("/disk", HTTP_GET, [&http] {
    if (!http.hasArg("n")) { http.send(200, "text/plain", line()); return; }
    uint32_t at = strtoul(http.arg("at").c_str(), nullptr, 0), n = strtoul(http.arg("n").c_str(), nullptr, 0);
    if (!scsi::disk.mem || at > scsi::DRIVE || n > scsi::DRIVE - at) { http.send(400, "text/plain", "nothing there\n"); return; }
    http.setContentLength(n); http.send(200, "application/octet-stream", "");
    while (n) { uint32_t k = min(n, (uint32_t)4096); http.sendContent((const char*)scsi::disk.mem + at, k); at += k; n -= k; }
  });
  http.on("/disk", HTTP_POST, [&http] {
    if (uploading) { uploading = false; scsi::on = wasOn; if (!error.length() && http.arg("on") == "1") scsi::turn(true); }
    if (error.length()) http.send(400, "text/plain", error + "\n"); else http.send(200, "text/plain", String(upAt - upFrom) + " bytes\n");
  }, [&http] { chunk(http); });
  xTaskCreatePinnedToCore(task, "store", 4096, nullptr, 0, nullptr, 0);
}
}  // namespace store
