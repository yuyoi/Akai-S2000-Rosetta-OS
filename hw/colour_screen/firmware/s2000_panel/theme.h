// Themes, and the S2000's menus as real lists. The names are in the same order as TH in page.h.
#pragma once
#include <Preferences.h>

struct Theme {
  const char* name; uint32_t bg, off;                // the background, the unlit dots
  uint8_t n; uint32_t stop[6];                       // the letters: n colours, once around
  int16_t xw, yw; uint8_t slow;                      // how far the colours turn across and down the screen (256 = once), ms per step (0 = they stand still)
  uint32_t dim, bar, barInk;                         // lists: the other lines, the chosen line and its letters (bar 0 = the letters' own colours)
};
const Theme THEMES[] = {
  {"RAINBOW", 0x080C10, 0x101820, 6, {0xFF0000, 0xFFFF00, 0x00FF00, 0x00FFFF, 0x4B4BFF, 0xFF00FF}, 256, 47, 16, 0x9FB0BC, 0, 0x000000},
  {"CLASSIC", 0xB9C49A, 0xB0BB91, 1, {0x1F2A1C}, 0, 0, 0, 0x4C5A42, 0x1F2A1C, 0xB9C49A},
  {"AMBER", 0x120A00, 0x1F1300, 1, {0xFFA726}, 0, 0, 0, 0xB07020, 0xFFA726, 0x120A00},
  {"ICE", 0x0B2D8F, 0x1438A0, 1, {0xF2F8FF}, 0, 0, 0, 0xA9C4F2, 0xF2F8FF, 0x0B2D8F},
  {"SUNSET", 0x0D0428, 0x1B0C3C, 3, {0xFFD24A, 0xFF7F50, 0xFF4F9A}, 0, 170, 0, 0xB08AD0, 0, 0x1A0530},
  {"GREEN", 0x020A03, 0x081407, 1, {0x3DFF5A}, 0, 0, 0, 0x2C9A41, 0x3DFF5A, 0x020A03},
  {"STEEL", 0x0B0E10, 0x171B1E, 6, {0x8D979E, 0x8D979E, 0xA9B2B8, 0xFFFFFF, 0xA9B2B8, 0x8D979E}, 170, 40, 14, 0x8D979E, 0, 0x0B0E10},
  {"PURPLE", 0x070612, 0x110F22, 6, {0x8F45FF, 0x6450FF, 0x4A74FF, 0x6450FF, 0x9A45FF, 0xD05CFF}, 200, 40, 40, 0x8E86C8, 0, 0x070612},
};
const int NTHEMES = sizeof THEMES / sizeof *THEMES;

namespace theme {
static int saver = 0;                                // the screen saver (the scopes) after this many minutes, 0 = never
static bool plain = false;                           // plain = always the S2000's own 16 x 2 letters, never a list
static int now = 0; static uint16_t ramp[256], glow[256], bg, off, dim, bar, barInk;
static uint16_t c565(uint32_t c) { return (c >> 8 & 0xF800) | (c >> 5 & 0x07E0) | (c >> 3 & 0x001F); }
static void use(int i) {
  now = i < 0 || i >= NTHEMES ? 0 : i; const Theme& t = THEMES[now];
  for (int k = 0; k < 256; k++) {
    int p = k * t.n, a = p >> 8, f = p & 255; uint32_t x = t.stop[a], y = t.stop[(a + 1) % t.n], c = 0;
    for (int s = 0; s < 24; s += 8) c |= ((x >> s & 255) * (256 - f) + (y >> s & 255) * f >> 8) << s;
    ramp[k] = c565(c);
    int lum = ((c >> 16) * 3 + (c >> 8 & 255) * 6 + (c & 255)) / 10; glow[k] = lum < 70 ? c565(t.bg) : ramp[k];      // for the wave: dark letters don't glow, their background does
  }
  bg = c565(t.bg); off = c565(t.off); dim = c565(t.dim); bar = c565(t.bar); barInk = c565(t.barInk);
}
static uint16_t ink(int x, int y, uint32_t ms) { const Theme& t = THEMES[now]; return ramp[(x * t.xw / 428 + y * t.yw / 142 - (t.slow ? ms / t.slow : 0)) & 255]; }
static bool flows() { return THEMES[now].slow; }
static void load() { Preferences p; p.begin("look", true); use(p.getInt("theme", 0)); plain = p.getBool("plain", false); saver = p.getInt("saver", 0); p.end(); }
static void save() { Preferences p; p.begin("look", false); if (p.getInt("theme", -1) != now) p.putInt("theme", now); if (p.getBool("plain", false) != plain) p.putBool("plain", plain); if (p.getInt("saver", 0) != saver) p.putInt("saver", saver); p.end(); }
}  // namespace theme

// ---------------------------------------------------------------- lists: Rosetta's menus (src/rosetta_prog.asm: a_title, g_names)
struct List { const char* title; uint8_t n; const char* item[8]; };
const List LISTS[] = {
  {"EDIT PROGRAM", 8, {"SAMPLES+ZONES", "AMP ENVELOPE", "FILTER+ENV2", "PITCH+BEND", "OUTPUT", "KEYGROUPS", "PROGRAM", "MODS+LFO"}},
  {"EDIT SAMPLE", 6, {"SAMPLE+PITCH", "TRIM", "LOOP", "NORM+REV+FADE", "RESAMPLE", "TIMESTRETCH"}},
  {"GLOBAL", 4, {"TUNE+LEVEL", "MIDI", "DISK+SCSI", "SONG PLAYER"}},
};
const int NLISTS = sizeof LISTS / sizeof *LISTS;

namespace menu {
const int HEAD = 26, ROW = 29, ROWS = 4;             // 26 + 4 x 29 = the 142 lines
static LGFX_Sprite* row = nullptr; static uint32_t drawn[ROWS + 1];

// which list the text is, -1 = none. Both lines have to fit, so an unknown screen is never dressed up as a list.
static int find(const char* text, int& sel) {        // text: 32 characters
  for (int l = 0; l < NLISTS; l++) {
    const List& L = LISTS[l]; size_t k = strlen(L.title);
    if (memcmp(text, L.title, k) || text[14] != '/' || text[15] != '0' + L.n) continue;
    bool gap = true; for (size_t i = k; i < 13; i++) gap &= text[i] == ' ';
    sel = text[13] - '1'; if (!gap || sel < 0 || sel >= L.n || text[16] != '>') continue;
    const char* it = L.item[sel]; size_t n = strlen(it); bool same = !memcmp(text + 17, it, n);
    for (size_t i = 17 + n; i < 32; i++) same &= text[i] == ' ';
    if (same) return l;
  }
  return -1;
}
static bool ready() {
  if (row) return true;
  row = new LGFX_Sprite(&tft); row->setColorDepth(16);
  if (!row->createSprite(428, ROW)) { delete row; row = nullptr; }
  return row;
}
static int top(const List& L, int sel) { return constrain(sel - 1, 0, max(0, (int)L.n - ROWS)); }
static int y0(int r) { return r ? HEAD + (r - 1) * ROW : 0; }
static void paint(int l, int sel, int r) {           // r = 0: the title, 1-4: a line. Into `row`
  const List& L = LISTS[l]; int t = top(L, sel);
  row->fillSprite(theme::bg);
  if (r == 0) {
    row->setFont(&lgfx::fonts::FreeSansBold9pt7b); row->setTextColor(theme::dim); row->setTextDatum(textdatum_t::middle_left); row->drawString(L.title, 12, 13);
    row->setTextDatum(textdatum_t::middle_right); row->drawString(String(sel + 1) + " / " + String(L.n), 416, 13);
    return;
  }
  int i = t + r - 1; bool on = i == sel;
  if (on) {
    if (THEMES[theme::now].bar) row->fillRoundRect(4, 0, 408, ROW - 1, 6, theme::bar);
    else for (int x = 0; x < 408; x++) { int e = min(x, 407 - x), cut = e < 6 ? 6 - (int)sqrtf(36 - (6 - e) * (6 - e)) : 0; row->drawFastVLine(4 + x, cut, ROW - 1 - 2 * cut, theme::ink(4 + x, y0(r), 0)); }
  }
  row->setFont(&lgfx::fonts::FreeSansBold12pt7b); row->setTextDatum(textdatum_t::middle_left); row->setTextColor(on ? theme::barInk : theme::dim); row->drawString(L.item[i], 16, ROW / 2 + 2);
  if (L.n > ROWS) {                                  // where we are in a list that is longer than the screen
    int H = ROWS * ROW, a = H * t / L.n - (r - 1) * ROW, b = H * (t + ROWS) / L.n - (r - 1) * ROW;
    row->fillRect(419, 0, 4, ROW, theme::off); a = max(a, 0); b = min(b, ROW); if (b > a) row->fillRect(419, a, 4, b - a, theme::dim);
  }
}
static void forget() { memset(drawn, 0xFF, sizeof drawn); }
static void draw(int l, int sel) {                   // one line per call, the chosen one first
  int t = top(LISTS[l], sel), order[ROWS + 1] = {sel - t + 1, 0, 1, 2, 3}; for (int r = 1, k = 2; r <= ROWS; r++) if (r != order[0]) order[k++] = r;
  for (int r : order) {
    uint32_t key = l << 16 | (r ? t + r - 1 : 99) << 8 | (r ? (t + r - 1 == sel) << 7 | t : sel);
    if (drawn[r] == key) continue;
    drawn[r] = key; paint(l, sel, r); tft.startWrite(); tft.setClipRect(0, y0(r), 428, r ? ROW : HEAD); row->pushSprite(0, y0(r)); tft.clearClipRect(); tft.endWrite(); return;
  }
}
}  // namespace menu
