// Everything between the panel and the sampler, over the SCSI wires: notes, keys and the wheel go in, the LCD's text comes out.
// Needs Rosetta 0.36C (src/rosetta_panel.asm) for notes and text; keys and wheel are in the stock OS. One task does all the talking.
#pragma once
#include "hd44780.h"
#include "scsi.h"

namespace akai {
enum State : uint8_t { AWAY, OLD_OS, READY };                         // OLD_OS = it answers, but it isn't Rosetta 0.36 or newer
static volatile State state = AWAY; static volatile uint16_t version = 0;   // 0x0036 = 0.36
static volatile char letter = 0;                                      // C = the colour line (0.36C)
static volatile uint32_t polls = 0, sent = 0, lost = 0; static volatile uint8_t mode = 0, pageNo = 0;

static const uint8_t ID = 6, KEY = 1, WHEEL = 2;                      // the Akai's SCSI ID from the factory
struct Ev { uint8_t a, b, c; };                                       // a >= 80h: MIDI. KEY, number, down. WHEEL, steps
static QueueHandle_t q = nullptr;
static uint32_t down = 0;                                             // keys we hold
static struct { char text[32]; uint8_t cg[64], cur; } glass; static volatile bool fresh = false; static SemaphoreHandle_t look = nullptr;

static bool ask(uint8_t c0, uint8_t c1, const uint8_t* c, const uint8_t* out, uint8_t n, uint8_t* in, uint8_t room) {
  uint8_t cdb[6] = {c0, c1, c[0], c[1], c[2], 0}, st; uint32_t got;
  return scsi::ask(ID, cdb, 6, out, n, in, room, got, st) == scsi::OK && st == 0 && got == room;
}
static bool get(uint8_t page, uint8_t in[36]) { const uint8_t c[3] = {page, 0, 36}; return ask(0x12, 0x12, c, nullptr, 0, in, 36); }
static bool tell(uint8_t c1, const uint8_t c[3], const uint8_t out[5]) {                       // a lost note-off would hang: try again
  for (int i = 0; i < 6; i++) { if (ask(0x20, c1, c, out, 5, nullptr, 0)) { sent = sent + 1; return true; } vTaskDelay(1); }
  lost = lost + 1; return false;
}

static bool readGlass() {
  static uint8_t gen = 0; static bool first = true; uint8_t in[36], cg[64];
  if (!get(0, in)) return false;
  polls = polls + 1;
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
    uint32_t every = state == AWAY ? 700 : 30, gone = millis() - last; Ev e;
    if (xQueueReceive(q, &e, gone >= every ? 0 : pdMS_TO_TICKS(every - gone))) {
      if (state == AWAY) continue;
      if (e.a >= 0x80) {
        if (state != READY) continue;
        uint8_t c[3] = {e.a, e.b, e.c}, o[5] = {}; Ev n;              // two messages fit in one call
        if (xQueuePeek(q, &n, 0) && n.a >= 0x80) { xQueueReceive(q, &n, 0); o[0] = n.a; o[1] = n.b; o[2] = n.c; }
        tell(0x13, c, o);
      } else if (e.a == KEY) { uint8_t o[5] = {(uint8_t)((e.c ? 0x40 : 0xC0) | e.b)}; tell(0, none, o); }
      else if (e.a == WHEEL) {
        int n = (int8_t)e.b; Ev m; while (xQueuePeek(q, &m, 0) && m.a == WHEEL && abs(n) < 60) { xQueueReceive(q, &m, 0); n += (int8_t)m.b; }
        uint8_t o[5] = {0, 0, (uint8_t)(int8_t)n}; tell(0, none, o);
      }
      if (millis() - last < 80) continue;                             // playing comes first, but the screen never stops
    } else if (millis() - last < every) continue;
    last = millis();
    if (readGlass()) bad = 0; else if (++bad >= 5) { bad = 5; state = AWAY; }
  }
}

static bool push(uint8_t a, uint8_t b, uint8_t c) { Ev e = {a, b, c}; return state != AWAY && xQueueSend(q, &e, 0); }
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
