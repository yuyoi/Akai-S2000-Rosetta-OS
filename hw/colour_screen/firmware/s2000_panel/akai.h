// Everything between the panel and the sampler, over the SCSI wires: notes, keys and the wheel go in, the LCD's text comes out.
// Needs Rosetta 0.36C (src/rosetta_panel.asm) for notes and text; keys and wheel are in the stock OS. One task does all the talking.
#pragma once
#include "hd44780.h"
#include "scsi.h"

namespace akai {
enum State : uint8_t { AWAY, OLD_OS, READY };                         // OLD_OS = it answers, but it isn't Rosetta 0.36 or newer
static volatile State state = AWAY; static volatile uint16_t version = 0;   // 0x0036 = 0.36
static volatile char letter = 0;                                      // C = the colour line (0.36C)
static volatile uint32_t polls = 0, sent = 0, lost = 0, waitMax = 0, deepMax = 0;   // waitMax: ms from a phone to the S2000, deepMax: queue; /stat reads and clears them static volatile uint8_t mode = 0, pageNo = 0;

static const uint8_t ID = 6, KEY = 1, WHEEL = 2;                      // the Akai's SCSI ID from the factory
struct Ev { uint8_t a, b, c; uint32_t born; };                        // a >= 80h: MIDI. KEY, number, down. WHEEL, steps. born = when (ms)
static QueueHandle_t q = nullptr;
static uint32_t down = 0;                                             // keys we hold
static struct { char text[32]; uint8_t cg[64], cur; } glass; static volatile bool fresh = false; static SemaphoreHandle_t look = nullptr;

static bool ask(uint8_t c0, uint8_t c1, const uint8_t* c, const uint8_t* out, uint8_t n, uint8_t* in, uint8_t room) {
  uint8_t cdb[6] = {c0, c1, c[0], c[1], c[2], 0}, st; uint32_t got;
  return scsi::ask(ID, cdb, 6, out, n, in, room, got, st) == scsi::OK && st == 0 && got == room;
}
static bool get(uint8_t page, uint8_t in[36]) { const uint8_t c[3] = {page, 0, 36}; return ask(0x12, 0x12, c, nullptr, 0, in, 36); }
static bool readGlass();
// The effect, for the home page: its state page (src/rosetta_fxpage.asm) 5 times a second while that page is on the screen, and its name when it changes.
static uint8_t fx[36]; static char fxName[9] = ""; static volatile uint32_t fxSeen = 0, fxOdd = 0, fxReads = 0; static char fxOddHex[80] = ""; static volatile bool wantFx = false;
static void readFx() {
  static uint32_t at = 0; static int named = -1;
  if (!wantFx || state != READY || millis() - at < 200 || scsi::driveActive(1000)) return;
  at = millis(); uint8_t in[36], p[36]; char nm[9] = "OFF"; const uint8_t c[3] = {4, 0, 36};
  if (!ask(0x12, 0x12, c, nullptr, 0, in, 36) || in[0] != 'F') return;
  fxReads = fxReads + 1;
  if (fxSeen && memcmp(in, fx, 12)) { fxOdd = fxOdd + 1; for (int i = 0; i < 12; i++) snprintf(fxOddHex + 2 * i, 3, "%02x", in[i]); }      // for /stat: a look that differs
  bool rename = in[1] != named;
  if (rename && in[1]) {
    const uint8_t c2[3] = {4, in[1], 36}; if (!ask(0x12, 0x12, c2, nullptr, 0, p, 36)) return;
    int n = 0; for (int i = 0; i < 8; i++) nm[i] = p[23 + i] >= ' ' && p[23 + i] < 127 ? p[23 + i] : ' ';
    nm[8] = 0; for (n = 8; n > 0 && nm[n - 1] == ' '; n--) nm[n - 1] = 0;
  }
  xSemaphoreTake(look, portMAX_DELAY); memcpy(fx, in, 36); if (rename) { memcpy(fxName, nm, 9); named = in[1]; } fxSeen = millis() | 1; xSemaphoreGive(look);
}
// The voices, for the scopes (0.49J, src/rosetta_panel.asm page >= 5 = a read-only look at 2D95:xxxx): per voice its MIDI channel,
// key, envelope stage (0 = silent) and loudness 0-3FFF, straight from the OS's voice table (2D95:9F80, 32 x 1BCh). 8 voices a pass,
// so a sweep takes 4 passes (about 120 ms) and notes from the phones never wait for more than a few looks.
struct Vx { uint8_t ch, key, stage; uint16_t lvl; };
static Vx vox[32]; static volatile uint32_t voxGen = 0, voxUs = 0, voxWant = 0;  // voxWant: millis() until which somebody watches
static volatile bool voxNo = false;                                   // the running build answers the LCD page instead: it is older than 0.49J
static bool peek36(uint16_t off, uint8_t out[36]) {                   // a page byte under 5 is one of the old pages: start 5 sooner
  uint8_t s = (off & 0xFF) < 5 ? 5 : 0, in[36]; uint16_t a = off - s; const uint8_t c[3] = {(uint8_t)a, (uint8_t)(a >> 8), 36};
  if (!ask(0x12, 0x12, c, nullptr, 0, in, 36)) return false;
  memcpy(out, in + s, 36 - s); return true;
}
static void readVox() {
  static uint8_t part = 0; static Vx got[32]; static uint32_t t0;
  static uint32_t retry = 0;
  if ((int32_t)(voxWant - millis()) < 0 || state != READY || version < 0x49 || scsi::driveActive(1000)) { part = 0; return; }
  if (voxNo && millis() - retry < 10000) return;
  if (!part) t0 = micros();
  for (int v = part * 8; v < part * 8 + 8; v++) {
    uint16_t at = 0x9F80 + v * 0x1BC; uint8_t b[36];
    if (!peek36(at + 0x10C, b)) { part = 0; return; }
    if (!v) { voxNo = b[0] == 'R'; retry = millis(); if (voxNo) return; }   // voice 0's stage is 0-6; the LCD page starts with 'R'
    got[v].stage = b[0]; got[v].lvl = b[28] | b[29] << 8;
    if (got[v].stage && got[v].lvl) { if (!peek36(at + 0x0A, b)) { part = 0; return; } got[v].ch = b[0] & 15; got[v].key = b[1] & 127; }
    else got[v].lvl = 0;
  }
  if (++part < 4) return;
  part = 0; xSemaphoreTake(look, portMAX_DELAY); memcpy(vox, got, sizeof vox); voxUs = micros() - t0; voxGen = voxGen + 1; xSemaphoreGive(look);
}
static uint32_t takeVox(Vx out[32]) { xSemaphoreTake(look, portMAX_DELAY); memcpy(out, vox, sizeof vox); uint32_t g = voxGen; xSemaphoreGive(look); return g; }
static bool takeFx(uint8_t out[36], char name[9]) {                   // main loop: false = not known (lately)
  uint32_t seen = fxSeen; if (!seen || (int32_t)(millis() - seen) > 20000) return false;      // seen first: the akai task may write it while we look (it blinked)      // a look that fails or reads wrong now and then keeps the last one: no blinking. Gone 20 s = blank
  xSemaphoreTake(look, portMAX_DELAY); memcpy(out, fx, 36); memcpy(name, fxName, 9); xSemaphoreGive(look); return true;
}
static uint8_t used = 0;                                              // bytes waiting in the Akai's mailbox (48 fit), from page 0

// While the Akai loads from our drive it only looks at us between two disk commands, and it plays nothing. So: what may not get
// lost (a note-off, a key let go) waits as long as it takes; a new note that comes too late is dropped, it would only sound wrong.
static bool tell(uint8_t c1, const uint8_t c[3], const uint8_t out[5], uint32_t born, bool late) {
  uint32_t seen = millis(); int tries = 0;
  for (;;) {
    bool disk = scsi::driveActive(1000);
    if (disk && c1 == 0x13 && (!readGlass() || used > 42)) {}         // a full mailbox drops things without a word: look first
    else if (ask(0x20, c1, c, out, 5, nullptr, 0)) { sent = sent + 1; uint32_t w = millis() - born; if (w > waitMax) waitMax = w; return true; }
    else tries++;
    uint32_t now = millis();
    if (disk ? now - born > (late ? 30000 : 300) : tries >= 6 && now - born > (late ? 2500 : 0)) break;
    if (now - seen > 60) { seen = now; readGlass(); }                 // the screen goes on
    vTaskDelay(disk ? 3 : 1);
  }
  lost = lost + 1; return false;
}

static String waits() { uint32_t w = waitMax, d = deepMax; waitMax = 0; deepMax = 0; return "MIDI waited up to " + String(w) + " ms, queue up to " + String(d); }   // since the last /stat
static bool readGlass() {
  static uint8_t gen = 0; static bool first = true; uint8_t in[36], cg[64];
  if (!get(0, in)) return false;
  polls = polls + 1; used = in[0] == 'R' ? in[35] : 0;
  if (in[0] != 'R') { state = OLD_OS; first = true; return true; }
  if (state != READY) { uint8_t s[36]; if (!get(3, s)) return false; version = s[4] | s[5] << 8; letter = s[6] == 'C' ? 'C' : 0; first = true; state = READY; }
  if (!first && in[1] == gen) return true;
  bool own = first; for (int i = 3; i < 35; i++) own |= in[i] < 16;   // the custom characters are only worth two calls when they show
  if (own) { uint8_t p[36]; for (int k = 0; k < 2; k++) { if (!get(1 + k, p)) return false; memcpy(cg + 32 * k, p, 32); } }
  gen = in[1]; first = false;
  xSemaphoreTake(look, portMAX_DELAY);
  memcpy(glass.text, in + 3, 32); glass.cur = in[2]; if (own) memcpy(glass.cg, cg, 64); fresh = true;
  xSemaphoreGive(look); return true;
}

static void talk(void*) {
  int bad = 0; uint32_t last = 0; const uint8_t none[5] = {};
  for (;;) {
    uint32_t every = state == AWAY ? 700 : scsi::disk.fast && scsi::driveActive(250) ? 200 : 30,      // it loads: every question costs it time
             gone = millis() - last; Ev e;
    if (xQueueReceive(q, &e, gone >= every ? 0 : pdMS_TO_TICKS(every - gone))) {
      { uint32_t w = uxQueueMessagesWaiting(q) + 1; if (w > deepMax) deepMax = w; }
      if (state == AWAY) continue;
      bool late = e.a < 0x90 || e.a >= 0xA0 || !e.c;                  // anything but a note-on (a key going down is "late" too: its release follows)
      if (e.a >= 0x80) {
        if (state != READY) continue;
        uint8_t c[3] = {e.a, e.b, e.c}, o[5] = {}; Ev n;              // two messages fit in one call
        if (xQueuePeek(q, &n, 0) && n.a >= 0x80 && (n.a < 0x90 || n.a >= 0xA0 || !n.c) == late) { xQueueReceive(q, &n, 0); o[0] = n.a; o[1] = n.b; o[2] = n.c; }
        tell(0x13, c, o, e.born, late);
      } else if (e.a == KEY) { uint8_t o[5] = {(uint8_t)((e.c ? 0x40 : 0xC0) | e.b)}; tell(0, none, o, e.born, true); }
      else if (e.a == WHEEL) {
        int n = (int8_t)e.b; Ev m; while (xQueuePeek(q, &m, 0) && m.a == WHEEL && abs(n) < 60) { xQueueReceive(q, &m, 0); n += (int8_t)m.b; }
        uint8_t o[5] = {0, 0, (uint8_t)(int8_t)n}; tell(0, none, o, e.born, false);
      }
      if (millis() - last < 80) continue;                             // playing comes first, but the screen never stops
    } else if (millis() - last < every) continue;
    last = millis();
    if (readGlass()) { bad = 0; readFx(); readVox(); } else if (scsi::driveActive(3000)) bad = 0; else if (++bad >= 5) { bad = 5; state = AWAY; }
  }
}

static bool push(uint8_t a, uint8_t b, uint8_t c) { Ev e = {a, b, c, millis()}; return state != AWAY && xQueueSend(q, &e, 0); }
static void key(uint8_t n, bool d) { if (n > 31) return; if (d) down |= 1u << n; else down &= ~(1u << n); push(KEY, n, d); }
static void wheel(int8_t n) { push(WHEEL, (uint8_t)n, 0); }
static void letGo() { for (int n = 0; n < 32; n++) if (down >> n & 1) key(n, false); }

static bool take(HD44780& l) {                                        // main loop: the new text, if there is any
  if (!fresh) return false;
  xSemaphoreTake(look, portMAX_DELAY); fresh = false;
  memcpy(l.dd, glass.text, 16); memcpy(l.dd + 0x40, glass.text + 16, 16); memcpy(l.cg, glass.cg, 64); uint8_t c = glass.cur;
  xSemaphoreGive(look);
  l.cgmode = false; l.on = true; l.shift = 0; l.cursor = c & 0x80; l.blink = c & 0x40; l.ac = (c & 15) | (c & 16 ? 0x40 : 0); l.dirty = true;
  return true;
}
static void begin() {                                                 // after scsi::begin()
  q = xQueueCreate(96, sizeof(Ev)); look = xSemaphoreCreateMutex(); memset(&glass, 0, sizeof glass);
  xTaskCreatePinnedToCore(talk, "akai", 4096, nullptr, 2, nullptr, 0);
}
}  // namespace akai
