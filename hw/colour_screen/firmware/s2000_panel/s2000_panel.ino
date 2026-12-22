// Akai S2000 colour screen + phone panel, ESP32-S3. Part of Rosetta OS.
// Talks to the S2000 over its SCSI header: shows its 16x2 text big on an NV3007 and on a web page, and plays and steers
// it from there. Build with build.ps1: the Arduino loop MUST run on core 0 (core 1 belongs to the LCD tap).
#include <WiFi.h>
#include <WebServer.h>
#include <esp_wifi.h>
#include "config.h"
#include "phones.h"
#include "nv3007.h"
#include "web_es5.h"   // every page as served: made from the page sources by web/oldweb.js, so old tablets (Chrome 31 and up) get the same pages
static String jsErr;   // what old browsers told /jserr
#include "hd44780.h"
#include "lcdtap.h"
#include "scsi.h"
#include "akai.h"
#include "store.h"
#include "cd.h"
#include "knobs.h"
#include "sx.h"
#include "midi.h"
#include "page.h"
#include "page_303.h"
#include "lite.h"
#include "seq.h"
#include "bass.h"
#include "drums.h"
#include "space.h"
#include "rs.h"
#include "fwupdate.h"
#include "home.h"
#include "wires.h"
#if HEADLESS
#include "noshow.h"
#include "led.h"
#else
#include "showtask.h"
#endif

#if ARDUINO_RUNNING_CORE != 0
#error "Build with LoopCore=0 (use build.ps1)"
#endif

Screen tft;
HD44780 lcd;
WebServer http(80);
static String uas[4]; static uint8_t uaAt = 0;
static void seenBy() { String u = http.header("User-Agent"); for (auto& x : uas) if (x == u) return; uas[uaAt++ & 3] = u; }   // the last 4 different browsers, for /ua
Phones ws(81);

enum View { LIVE, HOME, DANCE, SHOW, FIT, COLOURS, INFO, NVIEWS };
int view = HEADLESS ? LIVE : SHOW;                                     // the boot screen, then the home page
bool redraw = true, demo = true, apUp = false;
uint8_t rom[256][8];                                 // 5x8 dots per character, bit 4 = left
uint8_t shown[32][8]; uint32_t shownKey[32];
const uint16_t BG = 0x0862;                          // the info page
#include "theme.h"

void makeRom() {                                     // the library's 5x7 font is close to the LCD's own
  memset(rom, 0, sizeof rom);
  lgfx::LGFX_Sprite s(nullptr);
  s.setColorDepth(16);
  if (!s.createSprite(6, 8)) return;
  s.setFont(&lgfx::fonts::Font0); s.setTextColor(TFT_WHITE);
  for (int c = 33; c < 126; c++) {
    s.fillSprite(0);
    s.drawChar((uint16_t)c, 0, 0);
    for (int y = 0; y < 8; y++) for (int x = 0; x < 5; x++) if (s.readPixel(x, y)) rom[c][y] |= 16 >> x;
  }
  const uint8_t yen[8] = {17, 10, 31, 4, 31, 4, 4, 0}, right[8] = {0, 4, 2, 31, 2, 4, 0, 0}, left[8] = {0, 4, 8, 31, 8, 4, 0, 0};
  memcpy(rom[0x5C], yen, 8); memcpy(rom[0x7E], right, 8); memcpy(rom[0x7F], left, 8);
  memset(rom[0xFF], 31, 8);
}

void cellBits(int i, uint8_t out[8]) {
  uint8_t c = lcd.at(i & 15, i >> 4);
  memcpy(out, c < 16 ? &lcd.cg[(c & 7) * 8] : rom[c], 8);
  if (lcd.cursorCell() == i) {
    if (lcd.blink && (millis() / 400 & 1)) memset(out, 31, 8);
    else if (lcd.cursor) out[7] = 31;
  }
}

int liveUs = 0, liveList = -1, liveSel = 0;

// The S2000's text. A menu Rosetta knows is drawn as a list. Colours that flow are drawn 8 characters per call, so the phone's
// notes never wait for it.
void drawLive() {
  static int at = 0; static uint32_t seen = 0; uint32_t t0 = micros(), now = millis();
  char text[32]; for (int i = 0; i < 32; i++) text[i] = lcd.at(i & 15, i >> 4);
  int sel = 0, l = menu::find(text, sel);
  if (l >= 0) seen = now; else if (liveList >= 0 && now - seen < 60) { l = liveList; sel = liveSel; }      // half-written text between two menus
  if (theme::plain || (l >= 0 && !menu::ready())) l = -1;
  if ((l >= 0) != (liveList >= 0)) redraw = true;
  liveList = l; liveSel = sel;
  if (redraw) { tft.fillScreen(theme::bg); memset(shown, 0xFF, sizeof shown); menu::forget(); at = 0; }
  if (l >= 0) { menu::draw(l, sel); liveUs = micros() - t0; return; }
  tft.startWrite();
  for (int i = 0; i < 32; i++) {
    uint8_t b[8]; cellBits(i, b);
    bool same = !memcmp(b, shown[i], 8), turn = theme::flows() && i >= at && i < at + 8;
    if (same && !turn) continue;                      // a changed character is drawn at once
    int x0 = 6 + (i & 15) * 26, y0 = 18 + (i >> 4) * 56;
    for (int y = 0; y < 8; y++) for (int x = 0; x < 5; x++) {
      bool on = b[y] >> (4 - x) & 1;
      if (on || !same) tft.fillRect(x0 + x * 5, y0 + y * 6, 4, 5, on ? theme::ink(x0 + x * 5, y0 + y * 6, now) : theme::off);
    }
    memcpy(shown[i], b, 8);
  }
  tft.endWrite(); at = (at + 8) & 31; liveUs = micros() - t0;
}

// for fitting the printed frame: a 1-pixel line on the very edge, rings at 2 / 4 / 6 / 8, centre cross
void drawFit() {
  if (!redraw) return;
  int w = tft.width(), h = tft.height();
  tft.fillScreen(0);
  tft.drawRect(0, 0, w, h, 0xFFFF);
  const uint16_t c[4] = {0xF800, 0xFFE0, 0x07E0, 0x07FF};
  for (int i = 1; i <= 4; i++) tft.drawRect(i * 2, i * 2, w - i * 4, h - i * 4, c[i - 1]);
  tft.drawFastHLine(0, h / 2, w, 0x7BEF); tft.drawFastVLine(w / 2, 0, h, 0x7BEF);
  tft.setTextDatum(textdatum_t::middle_center); tft.setFont(&lgfx::fonts::FreeSansBold12pt7b);
  tft.setTextColor(0xFFFF, 0); tft.drawString("FIT: white line = edge", w / 2, h / 2 - 22);
  tft.setFont(&lgfx::fonts::Font2); tft.drawString("red 2  yellow 4  green 6  cyan 8 pixels in", w / 2, h / 2 + 20);
}

void drawColours() {
  if (!redraw) return;
  const uint16_t c[8] = {0xF800, 0x07E0, 0x001F, 0xFFFF, 0xFFE0, 0x07FF, 0xF81F, 0x0000};
  const char* n[8] = {"RED", "GREEN", "BLUE", "WHITE", "YELLOW", "CYAN", "PINK", "BLACK"};
  int w = tft.width(), h = tft.height();
  tft.setTextDatum(textdatum_t::middle_center); tft.setFont(&lgfx::fonts::Font2);
  for (int i = 0; i < 8; i++) {
    tft.fillRect(i * w / 8, 0, w / 8 + 1, h - 40, c[i]);
    tft.setTextColor(i == 7 || i == 2 || i == 0 ? 0xFFFF : 0x0000);
    tft.drawString(n[i], i * w / 8 + w / 16, 50);
  }
  for (int x = 0; x < w; x++) { uint8_t v = x * 255 / w; tft.drawFastVLine(x, h - 40, 40, tft.color565(v, v, v)); }
}

int phoneSignal() {                                  // the strongest phone on our network, 0 = none
  wifi_sta_list_t l; int best = -999;
  if (esp_wifi_ap_get_sta_list(&l) != ESP_OK) return 0;
  for (int i = 0; i < l.num; i++) best = max(best, (int)l.sta[i].rssi);
  return l.num ? best : 0;
}

String tapLine() {
  if (!LCD_TAP) return "LCD tap off";
  uint32_t s = lcdtap::shortest;
  return "LCD writes " + String(lcdtap::writes) + "  reads " + String(lcdtap::reads) + "  lost " + String(lcdtap::lost) +
         "  E min " + (s == 0xFFFFFFFF ? String("-") : String(s)) + " samples";
}

void drawInfo() {
  static uint32_t t = 0;
  if (!redraw && millis() - t < 500) return;
  t = millis();
  if (redraw) tft.fillScreen(BG);
  tft.setTextDatum(textdatum_t::top_left); tft.setFont(&lgfx::fonts::FreeSansBold18pt7b);
  int r = phoneSignal();
  tft.setTextColor(r == 0 ? 0x9CF3 : r > -67 ? 0x57F1 : r > -78 ? 0xFD48 : 0xF9C7, BG);
  tft.setTextPadding(416);
  tft.drawString(r ? "Phone " + String(r) + " dBm" : String("No phone connected"), 8, 10);
  tft.setFont(&lgfx::fonts::Font2); tft.setTextColor(0xFFFF, BG);
  tft.drawString("Wi-Fi: " WIFI_NAME "   http://" + WiFi.softAPIP().toString() + (home::up ? "   home: " + home::address() : String("")), 8, 58);
  tft.drawString(tapLine(), 8, 80);
  tft.drawString("better than -67 good, -78 is the limit for playing", 8, 98);
  tft.drawString(String("version ") + fwupdate::VERSION + "  (" + fwupdate::slot() + ")", 8, 118);
  tft.setTextPadding(0);
}

void drawUpdate(int kb, bool first) {
  if (first) tft.fillScreen(0);
  tft.setTextDatum(textdatum_t::middle_center); tft.setFont(&lgfx::fonts::FreeSansBold18pt7b); tft.setTextColor(0xFFFF, 0);
  if (first) tft.drawString("Updating", tft.width() / 2, 50);
  tft.setTextPadding(200); tft.drawString(String(kb) + " KB", tft.width() / 2, 95); tft.setTextPadding(0);
}

void sendLcd(int client = -1) {                      // 'L' + 32 cells x 8 rows: the phone needs no font of its own
  uint8_t b[257]; b[0] = 'L';
  for (int i = 0; i < 32; i++) cellBits(i, b + 1 + i * 8);
  if (client < 0) ws.screen(b, sizeof b); else ws.sendBIN(client, b, sizeof b);
}

int shows() { return view == DANCE ? 2 : view == HOME ? 3 : view != LIVE ? 4 : theme::plain ? 0 : 1; }      // for the phones: 16 x 2, lists, she dances, something else
void show1(int v) { if (HEADLESS) return; view = v % NVIEWS; redraw = true; }
void nextView() { show1(view + 1); }
#if !HEADLESS
// The home page (show.h): the program and its number from the S2000's own first line when that is its home page, the effect from the Akai,
// the first sample's shape from our drive (programs that are on it), and the notes that went out from here. Nothing made up.
static uint8_t homeKeys[24]; static char homeSays[240] = "";      // homeSays: for /stat
void homeFill() {
  static uint32_t at = 0; if (millis() - at < 60) return; at = millis();
  static show::Page p; static char num[3] = ""; static uint8_t drawn[12] = {255}; char l0[17], fn[9]; uint8_t f[36];
  for (int i = 0; i < 16; i++) l0[i] = lcd.at(i, 0); l0[16] = 0;
  char l1[5]; for (int i = 0; i < 4; i++) l1[i] = lcd.at(i, 1); l1[4] = 0;      // its home page: "RS PLUCK      36" over "LOAD  OFF  EDIT"
  bool homeLine = (l0[12] == ' ' || l0[12] == '*') && l0[13] == ' ' && l0[15] >= '0' && l0[15] <= '9' && (l0[14] == ' ' || (l0[14] >= '0' && l0[14] <= '9')) && l0[0] > ' ' && !strcmp(l1, "LOAD");
  if (homeLine) {
    int n = 12; while (n > 0 && l0[n - 1] == ' ') n--; memcpy(p.name, l0, n); p.name[n] = 0;
    num[0] = l0[14] == ' ' ? l0[15] : l0[14]; num[1] = l0[14] == ' ' ? 0 : l0[15]; num[2] = 0;
    wavebox::mem = scsi::disk.mem; wavebox::follow(l0);
  }
  bool fxOk = akai::takeFx(f, fn);
  if (num[0]) snprintf(p.sub, sizeof p.sub, "PROG %s  %s", num, fxOk ? fn : ""); else snprintf(p.sub, sizeof p.sub, "%s", fxOk ? fn : "");
  auto q = [](int v, int lo, int hi) { int r = hi > lo ? (v - lo) * 99 / (hi - lo) : 0; return (int8_t)(r < 0 ? 0 : r > 99 ? 99 : r); };
  if (!fxOk) for (auto& k : p.knob) k = -1;
  else { bool on = f[1]; p.knob[0] = q(f[3], 0, 99); p.knob[1] = on ? q(f[8] | f[9] << 8, 25, 200) : -1; p.knob[2] = on && f[5] ? q(f[4], 0, f[5]) : -1; p.knob[3] = on ? q(f[10] | f[11] << 8, 10, 400) : -1; }
  bool known = wavebox::known && homeLine && wavebox::nKg > 0;
  if (!known) { if (p.sound) { memset(p.wave, 0, sizeof p.wave); p.sound = false; drawn[0] = 255; } }
  else if (memcmp(drawn, wavebox::prog, 12)) {                        // a new program: its sample around middle C, the loudest bit of each 1/412
    memcpy(drawn, wavebox::prog, 12); int g = 0; for (int i = 0; i < wavebox::nKg; i++) if (60 >= wavebox::kg[i].lo && 60 <= wavebox::kg[i].hi) { g = i; break; }
    int z = wavebox::kg[g].smp[0] >= 0 ? wavebox::kg[g].smp[0] : wavebox::kg[g].smp[1]; static uint16_t col[412]; uint16_t top = 1;
    if (z >= 0 && wavebox::smp[z].ok) {
      const wavebox::Smp& s = wavebox::smp[z];
      const bool cyc = s.loop && s.n < 412 * 8; for (int x = 0; x < 412; x++) { uint32_t a = (uint64_t)s.n * x / 412, b = (uint64_t)s.n * (x + 1) / 412, st = (b - a) / 48 + 1; int pk = 0;
        if (cyc) { a = (uint64_t)x * s.n * 4 / 412 % s.n; b = a + 1; }      // one short loop: four turns of its own shape
        for (uint32_t i = a; i < b; i += st) { int v = abs((int)wavebox::peek(s, i)); if (v > pk) pk = v; } col[x] = pk; if (pk > top) top = pk; }
      for (int x = 0; x < 412; x++) p.wave[x] = 1 + col[x] * 23 / top;
      p.sound = true;
    }
  }
  for (int i = 0; i < 24; i++) p.key[i] = homeKeys[i] > 33 ? 33 : homeKeys[i];
  static uint32_t redraws = 0; static char why[40] = "";
  if (memcmp(&p, &show::page, sizeof p)) {
    redraws++; why[0] = 0; const show::Page& o = show::page;
    if (strcmp(p.name, o.name)) strcat(why, "name "); if (strcmp(p.sub, o.sub)) strcat(why, "sub "); if (memcmp(p.knob, o.knob, 4)) strcat(why, "knobs ");
    if (memcmp(p.wave, o.wave, sizeof p.wave) || p.sound != o.sound) strcat(why, "wave "); if (memcmp(p.key, o.key, 24)) strcat(why, "keys ");
    show::page = p; show::news = true;
  }
  snprintf(homeSays, sizeof homeSays, "home %s / %s / %d %d %d %d / wave %s", p.name, p.sub, p.knob[0], p.knob[1], p.knob[2], p.knob[3], p.sound ? "yes" : "no");
  snprintf(homeSays + strlen(homeSays), sizeof homeSays - strlen(homeSays), " / redraws %lu (%s) / fx reads %lu odd %lu %s", (unsigned long)redraws, why, (unsigned long)akai::fxReads, (unsigned long)akai::fxOdd, akai::fxOddHex);
}
#endif

const char* WHY_START() {                            // why the panel started: a crash must not look like a power-on
  switch (esp_reset_reason()) { case ESP_RST_POWERON: return "power"; case ESP_RST_SW: return "an update"; case ESP_RST_BROWNOUT: return "LOW VOLTAGE"; case ESP_RST_PANIC: return "A CRASH"; case ESP_RST_INT_WDT: case ESP_RST_TASK_WDT: case ESP_RST_WDT: return "A HANG"; default: return "something else"; }
}

String akaiLine() {                                  // for the page: 0 = no S2000, 1 = too old, 2 + version
  char v[14], l[2] = {akai::letter, 0}; snprintf(v, sizeof v, "%d %x.%02x%s", akai::state, akai::version >> 8, akai::version & 255, l); return v;
}

void onWs(uint8_t id, WStype_t type, uint8_t* p, size_t n) {
  if (type == WStype_CONNECTED) { ws.drums &= ~(1u << id); ws.basses &= ~(1u << id); sendLcd(id); String s = String("build ") + fwupdate::VERSION; ws.sendTXT(id, s); s = akaiLine(); ws.sendTXT(id, s); s = "theme " + String(theme::now); ws.sendTXT(id, s); s = "show " + String(shows()); ws.sendTXT(id, s); }
  else if (type == WStype_DISCONNECTED) { ws.drums &= ~(1u << id); ws.basses &= ~(1u << id); midi::allOff(); }      // the drum clock keeps going
  else if (type == WStype_BIN && n == 3) {           // see page.h
    if (p[0] == akai::KEY) akai::key(p[1], p[2]); else if (p[0] == akai::WHEEL) akai::wheel((int8_t)p[1]); else midi::send(p[0], p[1], p[2]);
  }
  else if (type == WStype_TEXT && seq::socket(ws, id, p, n)) {}
  else if (type == WStype_TEXT && bass::socket(ws, id, p, n)) {}
  else if (type == WStype_TEXT && n == 4 && !memcmp(p, "view", 4)) nextView();
  else if (type == WStype_TEXT && n == 6 && !memcmp(p, "show ", 5) && p[5] >= '0' && p[5] <= '3') { if (p[5] < '2') { theme::plain = p[5] == '0'; theme::save(); } show1(p[5] == '2' ? DANCE : p[5] == '3' ? HOME : LIVE); }
  else if (type == WStype_TEXT && n == 3 && !memcmp(p, "tap", 3)) show::tapped = true;
  else if (type == WStype_TEXT && n > 6 && n < 10 && !memcmp(p, "theme ", 6)) { theme::use(atoi((const char*)p + 6)); theme::save(); redraw = true; String s = "theme " + String(theme::now); ws.tell(s); }
}

void say(int row, const char* s) { lcd.cmd(0x80 | (row ? 0x40 : 0)); while (*s) lcd.data(*s++); }

void selfTest() {                                    // the LCD decoder, without an S2000
  HD44780 t; t.reset(); int bad = 0;
  t.cmd(0x38); t.cmd(0x0C); t.cmd(0x06); t.cmd(0x01);
  for (const char* s = "HELLO"; *s; s++) t.data(*s);
  if (t.at(0, 0) != 'H' || t.at(4, 0) != 'O' || t.at(5, 0) != ' ') bad |= 1;
  t.cmd(0xC0); t.data('X'); if (t.at(0, 1) != 'X') bad |= 2;
  t.cmd(0x48); for (int i = 0; i < 8; i++) t.data(i); if (t.cg[8] != 0 || t.cg[15] != 7) bad |= 4;
  t.cmd(0x80 | 0x27); t.data('A'); t.data('B'); if (t.dd[0x27] != 'A' || t.at(0, 1) != 'B') bad |= 8;
  t.cmd(0x18); if (t.at(0, 0) != 'E') bad |= 16;
  t.cmd(0x02); t.cmd(0x08); if (t.at(0, 0) != ' ') bad |= 32;
  t.cmd(0x0E); t.cmd(0xC3); if (t.cursorCell() != 19) bad |= 64;
  Serial.printf("LCD decoder self test: %s (%d)\n", bad ? "FAILED" : "ok", bad);
}

void setup() {
  Serial.begin(115200);
#if ARDUINO_USB_CDC_ON_BOOT
  Serial.setTxTimeoutMs(0);                          // never wait for a PC that isn't listening
#endif
  scsi::begin(); store::begin(); seq::begin(); bass::begin();                     // early: the Akai calls its drives while it starts
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  selfTest();
#if HEADLESS
  led::begin();
#else
  Serial.printf("screen init: %s\n", tft.init() ? "sent" : "FAILED");
  tft.setRotation(TFT_ROTATION); tft.setBrightness(255);
#endif
  makeRom(); theme::load();
  lcd.reset();
  say(0, "ROSETTA OS PANEL"); say(1, "Ready");
  akai::begin();
  WiFi.persistent(false);
  home::load();
  WiFi.setHostname("s2000");
  WiFi.mode(WIFI_AP_STA);
  apUp = WiFi.softAP(WIFI_NAME, strlen(WIFI_PASS) ? WIFI_PASS : nullptr);
  WiFi.setSleep(false);
  Serial.printf("wifi \"%s\": %s, http://%s\n", WIFI_NAME, apUp ? "up" : "FAILED", WiFi.softAPIP().toString().c_str());
  http.on("/", [] { seenBy(); String p = FPSTR(WEB_PAGE); p.replace("__CH__", String(MIDI_CHANNEL - 1)); p.replace("__VER__", fwupdate::VERSION); http.sendHeader("Cache-Control", "no-store"); http.send(200, "text/html", p); });
  fwupdate::begin(http);
  wires::begin(http);
  scsi::page(http); store::page(http); cd::begin(http); sx::page(http);
  http.on("/drums", [] { http.sendHeader("Cache-Control", "no-store"); http.send_P(200, "text/html", WEB_DRUMS); });
  http.on("/lite", [] { seenBy(); String p = FPSTR(LITE); p.replace("__CH__", String(MIDI_CHANNEL - 1)); http.sendHeader("Cache-Control", "no-store"); http.send(200, "text/html", p); });   // old tablets (lite.h)
  http.on("/303", [] { http.sendHeader("Cache-Control", "no-store"); http.send_P(200, "text/html", WEB_303); });
  http.on("/space", [] { http.sendHeader("Cache-Control", "no-store"); http.send_P(200, "text/html", WEB_SPACE); });
  http.on("/jserr", HTTP_POST, [] { if (jsErr.length() < 6000) jsErr += http.arg("plain").substring(0, 700) + "\n"; http.send(200, "text/plain", "ok"); });   // old browsers tell their script errors (web/compat.js)
  http.on("/jserr", HTTP_GET, [] { http.sendHeader("Cache-Control", "no-store"); http.send(200, "text/plain", jsErr.length() ? jsErr : String("nothing yet\n")); });
  http.on("/rs.js", [] { http.sendHeader("Cache-Control", "no-store"); http.send_P(200, "application/javascript", WEB_RSJS); });   // RESAMPLE, every page that plays
  http.onNotFound([] { http.sendHeader("Location", "/"); http.send(302, "text/plain", ""); });
  http.on("/ua", [] { String s; for (auto& u : uas) if (u.length()) s += u + "\n"; http.send(200, "text/plain", s.length() ? s : String("nobody yet\n")); });   // which browsers opened the page
  http.begin();
  // Its own task at the lowest priority: the server waits up to 5 s for a slow phone, and notes must not wait with it.
  xTaskCreatePinnedToCore([](void*) { for (;;) { http.handleClient(); delay(2); } }, "web", 8192, nullptr, 0, nullptr, 0);
#if HEADLESS
  http.on("/stat", [] { http.send(200, "text/plain", "headless, light " + led::words() + ", free memory " + String(ESP.getFreeHeap() / 1024) + " KB, smallest so far " + String(ESP.getMinFreeHeap() / 1024) + " KB, S2000 " + akaiLine() + " (" + String(akai::polls) + " looks, " + String(akai::sent) + " sent, " + String(akai::lost) + " lost, " + akai::waits() + "), " + ws.dropped + " phones dropped, started by " + WHY_START()); });
#else
  http.on("/stat", [] { http.send(200, "text/plain", String(showtask::ok ? "show ok, " : "show FAILED, ") + (showtask::quick ? "" : "unzipper in SLOW memory, ") + String(showtask::fps10 / 10.f, 1) + " fps, drawing " + String(showtask::drawUs / 1000.f, 1) + " ms, free memory " + String(ESP.getFreeHeap() / 1024) + " KB, smallest so far " + String(ESP.getMinFreeHeap() / 1024) + " KB, S2000 " + akaiLine() + " (" + String(akai::polls) + " looks, " + String(akai::sent) + " sent, " + String(akai::lost) + " lost, " + akai::waits() + "), " + ws.dropped + " phones dropped, started by " + WHY_START() + ", view " + String(view) + (view == LIVE ? String(liveList >= 0 ? ", menu list" : ", the S2000's text") : view == DANCE ? String(", she dances, ") + String(beat::bpm, 1) + " a minute, wave of " + (wavebox::known ? show::playing : "plain tones") + " in " + show::danceUs + " us" : view == HOME ? String(", ") + homeSays : view != SHOW ? String("") : String(showtask::still ? ", home page, still" : ", boot screen")) + ", letters " + String(liveUs) + " us; last picture: unpack " + String(show::us[0]) + " background " + String(show::us[1]) + " her " + String(show::us[2]) + " text " + String(show::us[4]) + " us"); });
#endif
  http.on("/list", [] {                              // for checking a list on a PC: /list?l=0&sel=3 -> 428 x 142 dots, as they go to the screen
    int l = constrain(http.arg("l").toInt(), 0, NLISTS - 1), sel = constrain(http.arg("sel").toInt(), 0, LISTS[l].n - 1);
    if (!menu::ready()) { http.send(500, "text/plain", "no memory"); return; }
    http.setContentLength(428 * 142 * 2); http.send(200, "application/octet-stream", "");
    for (int r = 0; r <= menu::ROWS; r++) { menu::paint(l, sel, r); http.sendContent((const char*)menu::row->getBuffer(), 428 * 2 * (r ? menu::ROW : menu::HEAD)); }
  });
  http.on("/boot", [] { show1(SHOW); showtask::boot = true; http.send(200, "text/plain", "playing the boot screen\n"); });
  home::begin();
  ws.start(); ws.onEvent(onWs);
#if HEADLESS
  led::wifi = apUp; midi::heard = [](uint8_t, uint8_t v) { if (v) led::note = millis() | 1; };
  http.on("/led", [] { http.send(200, "text/plain", led::words() + "\n"); });
#else
  midi::heard = [](uint8_t n, uint8_t v) { if (showtask::dance) show::note(n, v); homeKeys[n % 24] = v ? 1 + v / 4 : 0; };
  show::colours = theme::glow; showtask::begin();
#endif
#if LCD_TAP
  lcdtap::begin();                                   // last: from here core 1 is taken
#endif
}

void loop() {
#if HEADLESS
  led::poll();
#endif
  bool rs; uint8_t d;
  while (lcdtap::next(rs, d)) {
    if (demo) { demo = false; lcd.reset(); view = LIVE; redraw = true; }
    if (rs) lcd.data(d); else lcd.cmd(d);
  }
  if (akai::take(lcd) && demo) demo = false;
  if (!demo && view == SHOW && showtask::still) { view = LIVE; redraw = true; }      // the boot screen is over and the S2000 is talking
  static uint8_t wasAkai = 99;
  if (akai::state != wasAkai) { wasAkai = akai::state; String s = akaiLine(); ws.tell(s); }
  ws.loop(); { int c = ws.late(); if (c >= 0) sendLcd(c); }
  fwupdate::poll(apUp); sx::poll(); seq::poll(ws, midi::heard); bass::poll(ws);
  home::serial(); home::poll(WiFi.softAPgetStationNum() > 0);

  static uint32_t drawn = 0, told = 0; static bool was = true;
  bool now = digitalRead(PIN_BUTTON);
  static uint32_t pressed = 0;
  if (was && !now && millis() - pressed > 200) { pressed = millis(); nextView(); }
  was = now;

  static int kbShown = -1;
  static int showed = -1;                            // only here: the phones' line belongs to this loop
  if (showed != shows()) { showed = shows(); showtask::dance = showed == 2; String s = "show " + String(showed); ws.tell(s); }
  bool play = (view == SHOW || view == DANCE || view == HOME) && fwupdate::kb < 0;
#if !HEADLESS
  akai::wantFx = view == HOME; if (view == HOME) homeFill();
  if (view == DANCE) {
    static uint32_t wrote = 0; wavebox::mem = scsi::disk.mem; for (int i = 0; i < 16; i++) showtask::line[i] = lcd.at(i, 0);
    if (wrote != store::touched) { wrote = store::touched; show::changed = true; }
  }
#endif
  if (!play && showtask::want) showtask::stop();
  if (fwupdate::kb != kbShown) {
    int kb = fwupdate::kb;
    if (kb < 0) redraw = true; else if (!HEADLESS) drawUpdate(kb, kbShown < 0);
    if (kbShown < 0) midi::allOff();
    kbShown = kb;
  }

  static uint32_t lit = 0;
  if (!HEADLESS && kbShown < 0 && view == LIVE && (redraw || millis() - lit >= 8)) { lit = millis(); drawLive(); }      // all the letters 30 times a second
  if (kbShown < 0 && (millis() - drawn >= 20 || redraw)) {            // 50 times a second at most
    drawn = millis();
    bool news = lcd.dirty || lcd.blink; lcd.dirty = false;
    if (view == FIT) drawFit();
    if (view == COLOURS) drawColours();
    if (view == INFO) drawInfo();
    redraw = false;
    if (play) showtask::want = true;
    static uint8_t sent[257];
    if (news && ws.connectedClients()) {
      uint8_t b[257]; b[0] = 'L';
      for (int i = 0; i < 32; i++) cellBits(i, b + 1 + i * 8);
      if (memcmp(b, sent, sizeof b)) { memcpy(sent, b, sizeof b); ws.screen(b, sizeof b); }
    }
  }
  if (millis() - told >= 2000) {
    told = millis();
    int r = phoneSignal();
    Serial.println(String("version ") + fwupdate::VERSION + " in " + fwupdate::slot() + "  " + tapLine() + "  phone " + String(r) + "  home " + (home::up ? home::address() : String("-")) + "  up " + String(millis() / 1000) + " s  show " + String(showtask::fps10 / 10.f, 1) + " fps, drawing " + String(showtask::drawUs / 1000) + " ms, heap " + String(ESP.getFreeHeap() / 1024) + " KB");
  }
  delay(1);                                          // lets the Wi-Fi task and the watchdog breathe
}
