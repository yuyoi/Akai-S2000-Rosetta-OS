// Rosetta Panel for PC: every page of the colour panel (home, ANALOG, 303, drums, mods, knobs, space, scopes) in the PC's own
// browser, talking to the S2000 over the PC's SCSI card only. The panel's own code (hw/colour_screen/firmware/s2000_panel: akai.h,
// sx.h, midi.h, seq.h, bass.h and the pages) builds unchanged on top of a thin PC layer (shim/, pc_net.h, pc_scsi.h).
// Windows XP .. 11 (one 32-bit .exe) and Linux.
//
//   rosetta_panel                 find the S2000 on the SCSI card, open http://localhost:2000 in the browser
//   rosetta_panel --lan           also let other machines on the network in (a tablet as the panel, through this PC)
//   rosetta_panel --relay ADDR    through a colour panel's /akai test page instead of a card (development)
//   rosetta_panel --no-browser    don't open the browser
#include "Arduino.h"
#include "pc_net.h"
#include "config.h"
#include "hd44780.h"
#include "scsi.h"
#include "akai.h"
#include "web_es5.h"
#include "sx.h"
#include "midi.h"
#include "seq.h"
#include "bass.h"
#include "lite.h"
#include "../src/font5x8.h"
#ifdef _WIN32
#include <shellapi.h>
#include <mmsystem.h>
#endif

namespace fwupdate { static const char* VERSION = "PC 0.2"; }
namespace theme { static int now = 0, saver = 0; static bool plain = false; }

static const int HTTP_PORT = 2000, WS_PORT = 2001;
static WebServer http(HTTP_PORT);
static Phones ws(WS_PORT);
static HD44780 lcd;
static String jsErr, uas[4]; static int uaAt = 0;
static char relayHost[64] = "";
static bool relaying() { return relayHost[0] != 0; }

// ---- the screen for the pages: 'L' + 32 cells x 8 rows (s2000_panel.ino: cellBits / sendLcd) ----
static void cellBits(int i, uint8_t out[8]) {
  uint8_t c = lcd.at(i & 15, i >> 4);
  memcpy(out, c < 16 ? &lcd.cg[(c & 7) * 8] : ROM5X8[c], 8);
  if (lcd.cursorCell() == i) { if (lcd.blink && (millis() / 400 & 1)) memset(out, 31, 8); else if (lcd.cursor) out[7] = 31; }
}
static void sendLcd(int client = -1) {
  uint8_t b[257]; b[0] = 'L';
  for (int i = 0; i < 32; i++) cellBits(i, b + 1 + i * 8);
  if (client < 0) ws.screen(b, sizeof b); else ws.sendBIN((uint8_t)client, b, sizeof b);
}
static String akaiLine() {
  char v[14], l[2] = {akai::letter, 0}; snprintf(v, sizeof v, "%d %x.%02x%s", (int)akai::state, akai::version >> 8, akai::version & 255, l); return v;
}

// ---- the pages: as the panel serves them, with the websocket on this PC's port ----
static String pageFor(const char* src) {
  String p = FPSTR(src);
  p.replace(":81/'", String(":") + WS_PORT + "/'"); p.replace(":81/\"", String(":") + WS_PORT + "/\"");
  p.replace("__CH__", String(MIDI_CHANNEL - 1)); p.replace("__VER__", fwupdate::VERSION);
  return p;
}
static void servePage(const char* src) { http.sendHeader("Cache-Control", "no-store"); http.send(200, "text/html", pageFor(src)); }
static void seenBy() { String u = http.header("User-Agent"); for (auto& x : uas) if (x == u) return; uas[uaAt++ & 3] = u; }

// relay only: the S2000 waits ~10 ms for its SysEx answer to be fetched, an HTTP round trip per SCSI command is too slow for that,
// so /sx and /fx go to the panel's own pages (which do it next to the cable). With a SCSI card all of it happens here.
static bool proxy(const char* pathQuery, const String& body, String& out, int& code) {
  netStart(); SOCKET s = socket(AF_INET, SOCK_STREAM, 0); if (s == INVALID_SOCKET) return false;
  hostent* he = gethostbyname(relayHost); if (!he) { CLOSESOCK(s); return false; }
  sockaddr_in a; memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons(80); memcpy(&a.sin_addr, he->h_addr_list[0], 4);
  if (connect(s, (sockaddr*)&a, sizeof a)) { CLOSESOCK(s); return false; }
  std::string r = std::string(body.length() ? "POST " : "GET ") + pathQuery + " HTTP/1.0\r\nHost: " + relayHost + "\r\nContent-Type: text/plain\r\nContent-Length: " +
                  std::to_string(body.length()) + "\r\nConnection: close\r\n\r\n" + body.str();
  sendAll(s, r.data(), r.size()); std::string in; char b[4096]; int k;
  while ((k = recv(s, b, sizeof b, 0)) > 0) in.append(b, (size_t)k);
  CLOSESOCK(s);
  size_t e = in.find("\r\n\r\n"); if (e == std::string::npos) return false;
  code = atoi(in.c_str() + 9); out = String(in.substr(e + 4)); return true;
}

// ---- the websocket: s2000_panel.ino onWs, without the panel's own screen ----
static void onWs(uint8_t id, WStype_t type, uint8_t* p, size_t n) {
  if (type == WStype_CONNECTED) {
    ws.scopes &= ~(1u << id); ws.drums &= ~(1u << id); ws.basses &= ~(1u << id); sendLcd(id);
    ws.sendTXT(id, String("build ") + fwupdate::VERSION); ws.sendTXT(id, akaiLine());
    ws.sendTXT(id, String("theme ") + theme::now); ws.sendTXT(id, String("show 0")); ws.sendTXT(id, String("saver ") + theme::saver);
  }
  else if (type == WStype_DISCONNECTED) { ws.scopes &= ~(1u << id); ws.drums &= ~(1u << id); ws.basses &= ~(1u << id); midi::gone(id, bass::riff()); }
  else if (type == WStype_BIN && n == 3) {
    if (p[0] == akai::KEY) midi::key(p[1], p[2], id); else if (p[0] == akai::WHEEL) akai::wheel((int8_t)p[1]); else midi::send(p[0], p[1], p[2], id);
  }
  else if (type == WStype_TEXT && n == 5 && !memcmp(p, "scope", 5)) ws.scopes |= 1u << id;
  else if (type == WStype_TEXT && seq::socket(ws, id, p, n)) {}
  else if (type == WStype_TEXT && bass::socket(ws, id, p, n)) {}
  else if (type == WStype_TEXT && n > 6 && n < 10 && !memcmp(p, "theme ", 6)) { theme::now = atoi((const char*)p + 6); ws.tell(String("theme ") + theme::now); }
  else if (type == WStype_TEXT && n > 6 && n < 10 && !memcmp(p, "saver ", 6)) { theme::saver = constrain(atoi((const char*)p + 6), 0, 60); ws.tell(String("saver ") + theme::saver); }
}

// ---- finding the S2000 ----
static void logLine(const char* s) { Serial.printf("  %s\n", s); }
static void finder(void*) {
  uint32_t away = millis();
  for (;;) {
    if (akai::state != akai::AWAY) away = millis();
    else if (scsi::link.kind == TR_NONE || millis() - away > 6000) {
      scsi::lineLock.lock();
      if (relaying()) scsi_relay(&scsi::link, relayHost);
      else { Serial.printf("looking for the S2000 on the SCSI card(s)...\n"); if (!scsi_find(&scsi::link, logLine)) Serial.printf("  not found: is it on, on the cable, terminated, and on its own ID?\n"); }
      scsi::lineLock.unlock();
      if (scsi::link.kind != TR_NONE) Serial.printf("S2000: %s\n", scsi::link.what);
      away = millis();
    }
    vTaskDelay(1000);
  }
}

static void routes() {
  http.on("/", [] { seenBy(); servePage(WEB_PAGE); });
  if (!relaying()) sx::page(http);
  else {
    http.on("/knobs", [] { servePage(WEB_KNOBS); });
    http.on("/fx", [] { String o; int c = 502; std::string q = "/fx?n=" + http.arg("n").str();
      if (proxy(q.c_str(), String(), o, c)) http.send(c, "text/plain", o); else http.send(502, "text/plain", "The colour panel doesn't answer"); });
    http.on("/sx", HTTP_POST, [] { String o; int c = 502;
      if (proxy("/sx", http.arg("plain"), o, c)) http.send(c, "text/plain", o); else http.send(502, "text/plain", "The colour panel doesn't answer"); });
  }
  http.on("/drums", [] { servePage(WEB_DRUMS); });
  http.on("/analog", [] { servePage(WEB_ANALOG); });
  http.on("/juno", [] { servePage(WEB_JUNO); });
  http.on("/mods", [] { servePage(WEB_MODS); });
  http.on("/scope", [] { servePage(WEB_SCOPE); });
  http.on("/303", [] { servePage(WEB_303); });
  http.on("/space", [] { servePage(WEB_SPACE); });
  http.on("/lite", [] { seenBy(); servePage(LITE); });
  http.on("/sounds", [] { http.send(200, "text/html", "<!doctype html><meta charset=utf-8><body style='font:16px sans-serif;background:#141516;color:#ddd;padding:2em'>"
    "<h2>SOUNDS needs the colour panel</h2><p>Loading sounds this way uses the panel as the S2000's own drive. A PC's SCSI card can't be a drive, so this page "
    "only works on the panel. Everything else is here: <a style='color:#ffb547' href='/'>home</a>.</p>"); });
  http.on("/rs.js", [] { http.sendHeader("Cache-Control", "no-store"); http.send_P(200, "application/javascript", WEB_RSJS); });
  http.on("/vox", [] {
    if (http.hasArg("w")) akai::voxWant = millis() + 3000;
    akai::Vx v[32]; uint32_t g = akai::takeVox(v); String s = "sweep " + String(g) + ", " + String((unsigned long)akai::voxUs) + " us" + (akai::voxNo ? ", OLD BUILD" : "") + "\n";
    for (int i = 0; i < 32; i++) s += String(i) + " stage " + String(v[i].stage) + " ch " + String(v[i].ch + 1) + " key " + String(v[i].key) + " lvl " + String(v[i].lvl) + "\n";
    http.send(200, "text/plain", s); });
  http.on("/jserr", HTTP_POST, [] { if (jsErr.length() < 6000) jsErr += http.arg("plain").substring(0, 700) + "\n"; http.send(200, "text/plain", "ok"); });
  http.on("/jserr", HTTP_GET, [] { http.send(200, "text/plain", jsErr.length() ? jsErr : String("nothing yet\n")); });
  http.on("/ua", [] { String s; for (auto& u : uas) if (u.length()) s += u + "\n"; http.send(200, "text/plain", s.length() ? s : String("nobody yet\n")); });
  http.on("/stat", [] { http.send(200, "text/plain", String("Rosetta Panel ") + fwupdate::VERSION + " on a PC, S2000 " + akaiLine() + " " + scsi::link.what + " (" + String((unsigned long)akai::polls) +
    " looks, " + String((unsigned long)akai::sent) + " sent, " + String((unsigned long)akai::lost) + " lost, " + akai::waits() + ", " + String((unsigned long)scsi::nCalls) + " SCSI commands)"); });
  http.on("/scsi", [] { http.send(200, "text/plain", "No drive on a PC: the colour panel is the S2000's drive, a SCSI card can't be one.\n"); });
  http.on("/akai", [] {                              // one raw command, the panel's test page (scsi.h askPage): for the testers
    uint8_t cdb[10] = {}, out[1024], in[2048], st; uint32_t got;
    uint32_t len = scsi::unhex(http.arg("cdb"), cdb, 10), n = scsi::unhex(http.arg("out"), out, sizeof out);
    if (len != 6 && len != 10) { http.send(400, "text/plain", "cdb = 6 or 10 bytes in hex\n"); return; }
    uint32_t t = micros(); scsi::Result r = scsi::ask(6, cdb, (uint8_t)len, n ? out : nullptr, n, in, sizeof in, got, st); t = micros() - t;
    static const char* WHY[] = {"ok", "no answer", "bus busy", "lost it halfway", "odd phase", "wrong parity"};
    String s = String(WHY[r]) + "\nstatus " + String((unsigned)st) + "\nus " + String((unsigned long)t) + "\nbytes " + String((unsigned long)got) + "\n"; char h[4];
    for (uint32_t i = 0; i < got && i < sizeof in; i++) { snprintf(h, 4, "%02X", in[i]); s += h; }
    http.send(200, "text/plain", s + "\n"); });
  http.onNotFound([] { http.sendHeader("Location", "/"); http.send(302, "text/plain", ""); });
}

int main(int argc, char** argv) {
  bool lan = false, browser = true;
  for (int i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "--relay") && i + 1 < argc) { strncpy(relayHost, argv[++i], sizeof relayHost - 1); }
    else if (!strcmp(argv[i], "--lan")) lan = true;
    else if (!strcmp(argv[i], "--no-browser")) browser = false;
  }
#ifdef _WIN32
  timeBeginPeriod(1);
#endif
  Serial.printf("Rosetta Panel %s for PC: the colour panel's pages, over the SCSI cable\n", fwupdate::VERSION);
  lcd.reset();
  { const char* a = "ROSETTA PANEL PC"; lcd.cmd(0x80); while (*a) lcd.data(*a++); const char* b = "looking for it.."; lcd.cmd(0xC0); while (*b) lcd.data(*b++); }
  midi::heard = [](uint8_t, uint8_t) {};
  seq::begin(); bass::begin();
  http.listenAnyone(lan); ws.listenAnyone(lan);
  routes();
  if (!http.begin()) { Serial.printf("port %d is taken: is Rosetta Panel already running?\n", HTTP_PORT); return 1; }
  if (!ws.start()) { Serial.printf("port %d is taken\n", WS_PORT); return 1; }
  ws.onEvent(onWs);
  xTaskCreatePinnedToCore([](void*) { for (;;) http.handleClient(); }, "web", 0, nullptr, 0, nullptr, 0);
  akai::begin();
  xTaskCreatePinnedToCore(finder, "find", 0, nullptr, 0, nullptr, 0);
  Serial.printf("open http://localhost:%d in a browser%s\n", HTTP_PORT, lan ? " (other machines: this PC's address, same port)" : "");
  if (browser) {
    char u[40]; snprintf(u, sizeof u, "http://localhost:%d/", HTTP_PORT);
#ifdef _WIN32
    ShellExecuteA(NULL, "open", u, NULL, NULL, SW_SHOWNORMAL);
#else
    char c[80]; snprintf(c, sizeof c, "xdg-open %s >/dev/null 2>&1 &", u); if (system(c)) {}
#endif
  }
  uint8_t wasAkai = 99; static uint8_t sent[257];
  for (;;) {                                         // s2000_panel.ino loop(), what applies on a PC
    akai::take(lcd);
    if (akai::state != wasAkai) { wasAkai = akai::state; ws.tell(akaiLine()); }
    ws.loop(); { int c = ws.late(); if (c >= 0) sendLcd(c); }
    sx::poll(); seq::poll(ws, midi::heard); bass::poll(ws); midi::poll(bass::riff());
    if (ws.scopes) {
      static uint32_t voxSent = 0, oldSaid = 0; akai::voxWant = millis() + 3000;
      if (akai::voxNo) { if (millis() - oldSaid > 2000) { oldSaid = millis(); ws.tellScopes("vox old"); } }
      else if (akai::voxGen != voxSent) {
        akai::Vx v[32]; voxSent = akai::takeVox(v); String s = "vox"; char b[12];
        for (int i = 0; i < 32; i++) if (v[i].lvl) { snprintf(b, sizeof b, " %x%02x%03x", v[i].ch, v[i].key, v[i].lvl >> 2); s += b; }
        ws.tellScopes(s);
      }
    }
    static uint32_t drawn = 0;
    if (millis() - drawn >= 20) {
      drawn = millis(); bool news = lcd.dirty || lcd.blink; lcd.dirty = false;
      if (news && ws.connectedClients()) { uint8_t b[257]; b[0] = 'L'; for (int i = 0; i < 32; i++) cellBits(i, b + 1 + i * 8);
        if (memcmp(b, sent, sizeof b)) { memcpy(sent, b, sizeof b); ws.screen(b, sizeof b); } }
    }
    delay(1);
  }
}
