// New firmware from the phone: http://192.168.4.1/update. The new version goes in the other slot and only counts as good
// after it has run for 15 s with its Wi-Fi up. If it crashes before that, the ESP starts the old one again.
#pragma once
#include <Update.h>
#include <WebServer.h>
#include "web_es5.h"
#include <WiFi.h>
#include <esp_ota_ops.h>

extern "C" bool verifyRollbackLater() { return true; }   // the core would approve a new version before it has done anything

namespace fwupdate {
static String error; static bool good = false; static uint32_t restartAt = 0;
static volatile int kb = -1;                          // how much has arrived, -1 = no update running; the main loop draws it
static const char VERSION[] = __DATE__ " " __TIME__;

static const char FORM[] PROGMEM = R"HTML(<!doctype html><html lang=en><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1"><title>S2000 update</title>
<style>body{margin:0;padding:20px;background:#15171c;color:#e8e6e0;font:17px system-ui,sans-serif;max-width:480px}
input,button{display:block;width:100%;box-sizing:border-box;margin:14px 0;padding:14px;font:inherit;color:inherit;background:#262a33;border:1px solid #3a404c;border-radius:6px}
button{background:#5adc8c;color:#10130f}button:disabled{opacity:.4}progress{width:100%;height:20px}a{color:#5adc8c}</style>
<h2>Update the panel</h2><p>Running now: __VER__ (slot __SLOT__)</p>
<input type=file id=f><button id=go disabled>Install</button><progress id=p max=1 value=0></progress><p id=s>Pick s2000_panel.ino.bin</p><p><a href="/">Back</a></p>
<script>const $=i=>document.getElementById(i);$('f').onchange=()=>{$('go').disabled=!$('f').files.length};
$('go').onclick=()=>{const x=new XMLHttpRequest,d=new FormData;d.append('f',$('f').files[0]);$('go').disabled=true;$('s').textContent='Installing. Leave the power on.';
x.upload.onprogress=e=>{$('p').value=e.loaded/e.total};x.onload=()=>{$('s').textContent=x.responseText;$('go').disabled=x.status==200};
x.onerror=()=>{$('s').textContent='Lost the connection. The old version is still there.';$('go').disabled=false};
x.open('POST','/update?rosetta=1');x.setRequestHeader('X-Rosetta','1');x.send(d)}</script></html>)HTML";

static const char* slot() { const esp_partition_t* p = esp_ota_get_running_partition(); return p ? p->label : "?"; }

// a program for this chip: image magic, chip id 9 = ESP32-S3, and the app header that a bootloader or full dump lacks
static bool looksRight(const uint8_t* b, size_t n) {
  return n >= 36 && b[0] == 0xE9 && b[12] == 9 && b[32] == 0x32 && b[33] == 0x54 && b[34] == 0xCD && b[35] == 0xAB;
}

static void chunk(WebServer& http) {                 // runs in the web task: never touches the screen or MIDI
  HTTPUpload& u = http.upload();
  static bool first;
  if (u.status == UPLOAD_FILE_START) {
    error = ""; good = false; first = true;
    if (http.header("X-Rosetta") != "1" && http.arg("rosetta") != "1") { error = "Use the update page."; return; }   // the ?rosetta=1 also works: an update must never hang on one header
    kb = 0;
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) error = Update.errorString();
  } else if (u.status == UPLOAD_FILE_WRITE && !error.length()) {
    if (first) { first = false; if (!looksRight(u.buf, u.currentSize)) { error = "That file isn't a panel update. Pick s2000_panel.ino.bin."; Update.abort(); return; } }
    if (Update.write(u.buf, u.currentSize) != u.currentSize) { error = Update.errorString(); Update.abort(); return; }
    kb = u.totalSize / 1024;
  } else if (u.status == UPLOAD_FILE_END && !error.length()) {
    if (first) { error = "The file is empty."; Update.abort(); }
    else if (Update.end(true)) good = true;             // checks the whole image before it becomes the next one to start
    else error = Update.errorString();
  } else if (u.status == UPLOAD_FILE_ABORTED) { Update.abort(); error = "Cut off"; kb = -1; }
}

static void begin(WebServer& http) {
  static const char* keep[] = {"X-Rosetta", "User-Agent"};   // ALL headers any page needs go here: every collectHeaders() call REPLACES the list
  http.collectHeaders(keep, 2);
  http.on("/update", HTTP_GET, [&http] { String p = FPSTR(WEB_FORM); p.replace("__VER__", VERSION); p.replace("__SLOT__", slot()); http.send(200, "text/html", p); });
  http.on("/update", HTTP_POST, [&http] {
    if (good) { http.send(200, "text/plain", "Done. The panel restarts now: join the S2000 Wi-Fi again."); restartAt = millis() + 800; }
    else { http.send(400, "text/plain", "Not installed: " + (error.length() ? error : String("no file"))); kb = -1; }
    good = false;
  }, [&http] { chunk(http); });
}

static void poll(bool healthy) {
  static bool told = false;
  if (restartAt && (int32_t)(millis() - restartAt) > 0) ESP.restart();
  if (!told && healthy && millis() > 15000) {
    told = true;
    esp_ota_img_states_t s;
    if (esp_ota_get_state_partition(esp_ota_get_running_partition(), &s) == ESP_OK && s == ESP_OTA_IMG_PENDING_VERIFY) {
      esp_ota_mark_app_valid_cancel_rollback(); Serial.println("update: the new version is good, keeping it");
    }
  }
}
}
