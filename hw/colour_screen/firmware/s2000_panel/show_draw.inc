// The drawing half of the show. show.h includes it twice, once per core, so each core has its own strip and nothing is shared
// while drawing. CORE = 0 or 1.
static uint16_t *px; static int y0;                                   // the strip being drawn

// ---------------------------------------------------------------- flat drawing, in screen coordinates
static void rect(int x, int y, int w, int h, uint16_t c, int k = 32) {
  int x1 = x + w, y1 = y + h; if (x < 0) x = 0; if (x1 > W) x1 = W; if (y < y0) y = y0; if (y1 > y0 + SH) y1 = y0 + SH; if (y1 > H) y1 = H;
  for (; y < y1; y++) { uint16_t* p = px + (y - y0) * W; if (k >= 32) for (int i = x; i < x1; i++) p[i] = c; else for (int i = x; i < x1; i++) p[i] = mix(p[i], c, k); }
}
static inline void dot(int x, int y, uint16_t c, int k = 32) { if ((unsigned)x < W && y >= y0 && y < y0 + SH && y < H) { uint16_t& p = px[(y - y0) * W + x]; p = k >= 32 ? c : mix(p, c, k); } }
static int width(const ShowFont& f, const char* s) { int w = 0; for (; *s; s++) w += f.w[*s - 32]; return w; }
// n = how many letters (typing effect), c2 = the colour at the bottom
static void text(const ShowFont& f, int x, int y, const char* s, uint16_t c, int n = 99, uint16_t c2 = 0, bool two = false) {
  if (y >= y0 + SH || y + 32 < y0) return;
  for (; *s && n > 0; s++, n--) {
    const uint32_t* col = f.col + f.at[*s - 32];
    for (int i = 0; i < f.w[*s - 32]; i++, x++) for (int b = 0; b < 32; b++) if (col[i] >> b & 1) dot(x, y + b, two ? mix(c, c2, b * 32 / f.h > 32 ? 32 : b * 32 / f.h) : c);
  }
}
static void knob(int cx, int cy, float v, uint16_t c, uint16_t dim) {                      // a ring from -135 to 135 degrees, 18 pixels big
  static uint8_t cov[39][39]; static int16_t ang[39][39]; static bool ready = false;
  if (!ready) { ready = true; for (int y = 0; y < 39; y++) for (int x = 0; x < 39; x++) {
    float dx = x - 19, dy = y - 19, d = sqrtf(dx * dx + dy * dy), e = fminf(d - 13, 18 - d) + .5f; cov[y][x] = e <= 0 ? 0 : e >= 1 ? 32 : (int)(e * 32); ang[y][x] = (int)(atan2f(dx, -dy) * 57.2958f); } }
  int top = -135 + (int)(270 * v);
  for (int y = 0; y < 39; y++) { int yy = cy - 19 + y; if (yy < y0 || yy >= y0 + SH) continue; for (int x = 0; x < 39; x++) if (cov[y][x] && ang[y][x] >= -135 && ang[y][x] <= 135) dot(cx - 19 + x, yy, ang[y][x] <= top ? c : dim, cov[y][x]); }
}

// ---------------------------------------------------------------- her
static void HOT her() {
  uint32_t c0 = CLOCK();
  int a = herY > y0 ? herY : y0, b = herY + herH < y0 + SH ? herY + herH : y0 + SH;
  for (int y = a; y < b && herW; y++) {
    const uint8_t *c = m.pic + (y - herY) * herW, *k = c + herW * herH; uint16_t* p = px + (y - y0) * W + herX;
    for (int x = 0; x < herW; x++) { int v = k[x]; if (v == 15) p[x] = inks[c[x]]; else if (v) p[x] = mix(p[x], inks[c[x]], v * 32 / 15); }
  }
  us[2] += CLOCK() - c0;
}

// ---------------------------------------------------------------- the pages
static void sunset() {
  const int HZ = 92; float a = t; const int SX = sunX;
  for (int y = y0; y < y0 + SH && y < H; y++) {
    uint16_t* p = px + (y - y0) * W, c;
    if (y < HZ) c = y < 50 ? mix(0x0826, 0x4810, y * 32 / 50) : mix(0x4810, 0xD9AF, (y - 50) * 32 / (HZ - 50));
    else c = mix(0x1004, 0x3009, (y - HZ) * 32 / (H - HZ));
    for (int x = 0; x < W; x++) p[x] = c;
    if (y < HZ) {                                                     // the sun, cut by stripes that get wider
      int dy = y - 62, hw = 1600 * 2 - dy * dy; hw = hw > 0 ? (int)sqrtf(hw) : 0; int cut = y > 58 ? (y - 58) / 6 + 1 : 0;
      if (hw && !(cut && (int)(y * 1 + a * 5) % 7 < cut)) { uint16_t s = mix(0xFF2B, 0xF992, (y - 10) * 32 / 82 > 32 ? 32 : (y - 10) * 32 / 82); for (int x = SX - hw; x <= SX + hw; x++) if ((unsigned)x < W) p[x] = s; }
    } else {                                                          // the floor: lines running at us
      float d = 14.f / (y - HZ + 1), f = d * 5 + a * 1.6f, f2 = 14.f / (y - HZ + 2) * 5 + a * 1.6f; bool cross = floorf(f) != floorf(f2);
      if (cross || y == HZ) for (int x = 0; x < W; x++) p[x] = mix(p[x], 0x57FF, y == HZ ? 28 : y - HZ > 14 ? 18 : 2 + (y - HZ));
      for (int i = -14; i <= 14; i++) { int x = 214 + (int)(i * (16 + (y - HZ) * 1.5f)); if ((unsigned)x < W) p[x] = mix(p[x], 0x57FF, y - HZ > 14 ? 16 : 2 + (y - HZ)); }
    }
  }
  for (int i = 0; i < 70; i++) { uint32_t h = hash(i); int x = (h % W + W - (int)(a * (1 + i % 3) * 3) % W) % W, y = (h >> 12) % 70; dot(x, y, 0xFFFF, 8 + (int)(10 * (1 + sinf(a * 3 + i)))); }
}
static void sunsetText() {                                            // slides out before she comes
  int n = (int)(t * 45), x = 16 - (int)(ramp(D + .02f, D + .36f) * 260); if (x < -240) return;
  const char* s = "ROSETTA OS"; text(fBig, x + 2, 26, s, 0x2004, n); text(fBig, x, 24, s, 0xFFFF, n, 0x57FF, true);
  text(fMid, x + 1, 63, "S2000 COLOUR", 0x2004, n - 8); text(fMid, x, 62, "S2000 COLOUR", 0xFE6F, n - 8, 0xFB56, true);
  text(fSmall, x, 112, "FIRST LIGHT 19.12.2026", 0xFFFF, n - 16);
}

static void HOT stage() {                                             // dusk, a sun that jumps on the beat, the floor, and the wave of what you play
  const int HZ = 104, R = 56 + (int)(kick * 5); const float a = beat::at;
  for (int y = y0; y < y0 + SH && y < H; y++) {
    uint16_t* p = px + (y - y0) * W, c = y < HZ ? (y < 56 ? mix(0x0004, 0x200C, y * 32 / 56) : mix(0x200C, 0x7010, (y - 56) * 32 / (HZ - 56))) : mix(0x0802, 0x2007, (y - HZ) * 32 / (H - HZ));
    for (int x = 0; x < W; x++) p[x] = c;
    if (y < HZ) {
      int dy = y - 66, hw = R * R - dy * dy; hw = hw > 0 ? (int)sqrtf(hw) : 0; int cut = y > 60 ? (y - 60) / 7 + 1 : 0;
      if (hw && !(cut && y % 7 < cut)) { int k = (y - 10) * 32 / 94; uint16_t s = mix(0xFD8C, 0xD0F3, k < 0 ? 0 : k > 32 ? 32 : k); for (int x = W / 2 - hw; x <= W / 2 + hw; x++) p[x] = mix(p[x], s, 20 + (int)(kick * 10)); }
    } else {
      float f = 14.f / (y - HZ + 1) * 5 + a, g = 14.f / (y - HZ + 2) * 5 + a; int d = y - HZ; bool cross = floorf(f) != floorf(g);      // one line per beat runs at us
      if (cross || !d) for (int x = 0; x < W; x++) p[x] = mix(p[x], 0x7C9F, d ? (d > 12 ? 20 : 6 + d) : 26);
      for (int i = -14; i <= 14; i++) { int x = W / 2 + (int)(i * (16 + d * 1.5f)); if ((unsigned)x < W) p[x] = mix(p[x], 0x7C9F, d > 14 ? 14 : 2 + d); }
    }
    for (int x = 0; x < W; x++) {                                     // the wave: a white-hot line, its colour around it, a soft fill to the middle
      int d = y < crest[x] ? crest[x] - y : y > trough[x] ? y - trough[x] : 0;
      if (d <= 1) p[x] = d ? neon[x] : mix(neon[x], 0xFFFF, 22);
      else if (d < 9) p[x] = mix(p[x], neon[x], (9 - d) * (10 + glow / 3) >> 3);
      else if ((y > trough[x] && y < 71) || (y < crest[x] && y > 71)) p[x] = mix(p[x], neon[x], 7);
    }
  }
  for (int i = 0; i < 50; i++) { uint32_t h = hash(i); int x = h % W, y = (h >> 12) % 60; if (y < crest[x] - 3 || y > trough[x] + 3) dot(x, y, 0xFFFF, 6 + (int)(9 * (1 + sinf(t * 2 + i)))); }
}

static void home() {                                                  // stands still: every dot comes from show::page
  const uint16_t BG = 0x0862, DIM = 0x31A7, G = 0x56F1;
  rect(0, 0, W, H, BG);
  text(fMid, 8, 6, page.name, 0xFFFF); text(fSmall, 8, 34, page.sub, 0x7E5F);
  const char* nm[4] = {"WET", "TIME", "FB", "RATE"}; const uint16_t kc[4] = {0x56F1, 0x7DBF, 0xFD48, 0xCBDF};
  for (int i = 0; i < 4; i++) {
    int cx = 242 + i * 52, q = page.knob[i]; char b[3] = {'-', '-', 0}; if (q >= 0) { b[0] = '0' + q / 10; b[1] = '0' + q % 10; }
    knob(cx, 23, q < 0 ? 0 : q / 99.f, q < 0 ? DIM : kc[i], DIM);
    text(fSmall, cx - width(fSmall, b) / 2, 17, b, q < 0 ? 0x6B6E : 0xFFFF); text(fSmall, cx - width(fSmall, nm[i]) / 2, 43, nm[i], kc[i]);
  }
  for (int x = 0; x < 412; x++) { int h = page.wave[x] > 24 ? 24 : page.wave[x] < 1 ? 1 : page.wave[x]; rect(8 + x, 82 - h, 1, h * 2, page.sound ? G : DIM, 28); }
  for (int i = 0; i < 24; i++) rect(8 + (i * 412 + 12) / 24, 112, 14, 24, page.key[i] ? mix(0x2C8E, 0xFC88, page.key[i] - 1) : DIM);
}

static void dark() {                                                  // opens from the middle, and closes from both sides like her arms
  if (open_ >= .999f) return;
  static uint8_t k[W]; const int mx = act ? W / 2 : sunX, R = (int)(open_ * 560);
  if (y0 == 0 || CORE == 0) for (int x = 0; x < W; x++) { int q = (R - abs(x - mx)) * 32 / 150; k[x] = q <= 0 ? 0 : q > 32 ? 32 : q; }
  for (int y = y0; y < y0 + SH && y < H; y++) { uint16_t* p = px + (y - y0) * W; for (int x = 0; x < W; x++) if (k[x] < 32) p[x] = k[x] ? mix(0, p[x], k[x]) : 0; }
}

static void strip(int n, uint16_t* to) {                              // to: SH lines
  px = to; y0 = n * SH;
  uint32_t c0 = CLOCK(); if (act == 2) stage(); else if (act == 0) sunset(); else home(); us[1] += CLOCK() - c0;
  if (act == 2) { text(fSmall, 9, 125, playing, 0x0802); text(fSmall, 8, 124, playing, 0xC61F); her(); return; }      // she is always in front
  if (act == 0) her();
  c0 = CLOCK(); if (act == 0) sunsetText(); us[4] += CLOCK() - c0;
  dark();
}

