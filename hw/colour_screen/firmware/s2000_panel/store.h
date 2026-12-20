// Keeps the drive's 4 MB without power: a copy in the flash's data area ("ffat" in partitions.csv, used raw). The drive itself
// always works in fast memory; changed pieces go to the flash afterwards, while nobody plays and the Akai leaves the drive alone
// (writing flash stops the whole ESP for about 50 ms). Over Wi-Fi: GET /disk?at=&n= reads it, POST /disk?at= writes it.
#pragma once
#include <esp_partition.h>
#include <Preferences.h>
#include "scsi.h"
#include "akai.h"
#include "sounds.h"

namespace store {
constexpr uint32_t SECTOR = 4096, DATA = 0x10000;                    // the flash copy starts after one 64 KB block for the header
struct Head { char magic[8]; uint32_t blocks, sure; };
static const esp_partition_t* part = nullptr;
static uint8_t dirty[scsi::DRIVE / SECTOR]; static bool headOk = false, automatic = false, loaded = false;
static volatile uint32_t waiting = 0, saved = 0, failed = 0; static volatile bool uploading = false; static volatile uint32_t touched = 0;
static String error; static uint32_t upAt = 0, upFrom = 0; static bool wasOn = false;

static void mark(uint32_t at, uint32_t n) { touched = millis(); for (uint32_t s = at / SECTOR; n && s <= (at + n - 1) / SECTOR && s < sizeof dirty; s++) dirty[s] = 1; }

static void begin() {                                                // early in setup(): the Akai calls its drives while it starts
  part = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_FAT, nullptr);
  if (part && part->size < DATA + scsi::DRIVE) part = nullptr;
  scsi::disk.wrote = mark;
  Preferences p; p.begin("drive", true); automatic = p.getBool("auto", false); p.end();
  Head h;
  if (!part || esp_partition_read(part, 0, &h, sizeof h) != ESP_OK || memcmp(h.magic, "S2KDISK1", 8) || h.blocks != scsi::DRIVE / 512 || h.sure != ~h.blocks) return;
  headOk = true;
  if (!scsi::room()) return;
  loaded = esp_partition_read(part, DATA, scsi::disk.mem, scsi::DRIVE) == ESP_OK;
  if (loaded && automatic) scsi::turn(true);
}

static bool same(const uint8_t* a, uint32_t at) {
  static uint8_t b[SECTOR];
  return esp_partition_read(part, at, b, SECTOR) == ESP_OK && !memcmp(a, b, SECTOR);
}
static void task(void*) {
  static uint8_t now[SECTOR]; uint32_t sent = 0, quiet = 0;
  for (;;) {
    delay(30);
    if (sent != akai::sent) { sent = akai::sent; quiet = millis(); }
    uint32_t n = 0; int first = -1; for (uint32_t i = 0; i < sizeof dirty; i++) if (dirty[i]) { n++; if (first < 0) first = i; }
    waiting = n;
    if (!n || !part || !scsi::disk.mem || uploading || scsi::driveActive(3000) || millis() - touched < 2000 || millis() - quiet < 1500) continue;
    if (!headOk) {                                                   // first time: the whole disk has to be there before the header says so
      static bool all = false; if (!all) { all = true; memset(dirty, 1, sizeof dirty); continue; }
    }
    dirty[first] = 0; memcpy(now, scsi::disk.mem + first * SECTOR, SECTOR);
    uint32_t at = DATA + first * SECTOR;
    if (!same(now, at)) {
      if (esp_partition_erase_range(part, at, SECTOR) != ESP_OK || esp_partition_write(part, at, now, SECTOR) != ESP_OK || !same(now, at)) { failed = failed + 1; dirty[first] = 1; delay(1000); continue; }
      saved = saved + 1;
    }
    if (n == 1 && !headOk) {
      Head h; memcpy(h.magic, "S2KDISK1", 8); h.blocks = scsi::DRIVE / 512; h.sure = ~h.blocks;
      headOk = esp_partition_erase_range(part, 0, SECTOR) == ESP_OK && esp_partition_write(part, 0, &h, sizeof h) == ESP_OK;
    }
    waiting = n - 1;
  }
}

static String line() {
  return String("disk: ") + (!part ? "no flash area, it forgets without power" : waiting ? String(waiting * 4) + " KB still to be kept" : headOk ? "kept without power" : "nothing to keep yet") +
         ", " + saved + " pieces written, " + failed + " failed, " + (loaded ? "read back at the start, " : "") + (automatic ? "drive comes on by itself\n" : "drive starts off\n");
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
  http.on("/sounds", [&http] { http.send_P(200, "text/html", SOUNDS); });
  http.on("/disk", HTTP_GET, [&http] {
    if (http.hasArg("auto")) { automatic = http.arg("auto") == "1"; Preferences p; p.begin("drive", false); p.putBool("auto", automatic); p.end(); }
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
