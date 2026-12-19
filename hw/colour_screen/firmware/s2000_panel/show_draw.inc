// The drawing half of the show. show.h includes it twice, once per core, so each core has its own strip and nothing is shared
// while drawing. CORE = 0 or 1.
static uint16_t *px; static int y0;                                   // the strip being drawn; the line above it exists too (only for her z)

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
static inline int top16(int v) { return (v + 15) >> 4; }              // first pixel centre at or after v

// OVER: only her eyes and brows, and they show through the hair in front of them, like in a drawing
template <bool OVER> static void HOT triangle(int t) {
  const uint16_t *ix = hm.tri + t * 3, *uv = hm.uv + t * 6;
  const Vtx *a = m.v + ix[0], *b = m.v + ix[1], *d = m.v + ix[2]; const uint16_t *tb = uv + 2, *td = uv + 4;
  int32_t area = (b->x - a->x) * (d->y - a->y) - (b->y - a->y) * (d->x - a->x);
  if (area < 0) { const Vtx* q = b; b = d; d = q; const uint16_t* i = tb; tb = td; td = i; area = -area; }
  int xl = a->x, xh = a->x, yl = a->y, yh = a->y;
  if (b->x < xl) xl = b->x; if (d->x < xl) xl = d->x; if (b->x > xh) xh = b->x; if (d->x > xh) xh = d->x;
  if (b->y < yl) yl = b->y; if (d->y < yl) yl = d->y; if (b->y > yh) yh = b->y; if (d->y > yh) yh = d->y;
  int x0 = top16(xl), x1 = xh >> 4, ya = top16(yl), yb = yh >> 4;
  if (x0 < 0) x0 = 0; if (x1 > W - 1) x1 = W - 1; if (ya < y0 - 1) ya = y0 - 1; if (yb > y0 + SH - 1) yb = y0 + SH - 1; if (yb > H - 1) yb = H - 1;
  if (x0 > x1 || ya > yb) return;
  // w0 belongs to a, w1 to b, w2 to d; each is the edge opposite
  int A0 = b->y - d->y, B0 = d->x - b->x, A1 = d->y - a->y, B1 = a->x - d->x, A2 = a->y - b->y, B2 = b->x - a->x;
  int X = x0 * 16, Y = ya * 16;
  int32_t w0 = B0 * (Y - b->y) + A0 * (X - b->x), w1 = B1 * (Y - d->y) + A1 * (X - d->x), w2 = B2 * (Y - a->y) + A2 * (X - a->x);
  static const uint8_t size[4] = {9, 8, 5, 8}; int mt = hm.mat[t], bits = size[mt]; const uint8_t* tex = hm.tex[mt]; uint16_t (*pal)[256] = mt == 1 ? palF : pal5;
  if (mt == 1) { if (far_) { bits = 7; tex = hm.faceS + look * 128 * 128; } else tex += look * 256 * 256; }
  if (!OVER && mt != 1 && x1 - x0 < 4 && yh - yl < 64) {               // a few dots big: one colour is enough
    const int A0s = A0 * 16, A1s = A1 * 16, A2s = A2 * 16, sh = 16 - bits; int zi = (a->z + b->z + d->z) / 3, s = (a->s + b->s + d->s) / 3;
    uint16_t c = 0; bool got = false;
    for (int y = ya; y <= yb; y++, w0 += B0 * 16, w1 += B1 * 16, w2 += B2 * 16) {
      int32_t e0 = w0, e1 = w1, e2 = w2; uint16_t *zb = m.z[CORE] + (y - y0 + 1) * W + x0;
      for (int x = x0; x <= x1; x++, zb++, e0 += A0s, e1 += A1s, e2 += A2s) if ((e0 | e1 | e2) >= 0 && zi > *zb) {
        if (!got) { got = true; int u = (uv[0] + tb[0] + td[0]) / 3, v = (uv[1] + tb[1] + td[1]) / 3; c = pal[s < 112 ? 1 : s >= 250 && mt == 3 ? 2 : 0][tex[(v >> sh) << bits | u >> sh]]; }
        *zb = zi; SAW(zb, t); px[(y - y0) * W + x] = c;
      }
    }
    return;
  }
  float ia = 256.f / area, fA1 = A1 * 16 * ia, fA2 = A2 * 16 * ia, fB1 = B1 * 16 * ia, fB2 = B2 * 16 * ia, f1 = w1 * ia, f2 = w2 * ia;
#define GRAD(N, va, vb, vd) float N##b = (int)(vb) - (int)(va), N##d = (int)(vd) - (int)(va); \
    int32_t N##x = (int32_t)(fA1 * N##b + fA2 * N##d), N##y = (int32_t)(fB1 * N##b + fB2 * N##d), N##r = (int32_t)(f1 * N##b + f2 * N##d) + (int)(va) * 256;
  GRAD(z, a->z, b->z, d->z) GRAD(u, uv[0], tb[0], td[0]) GRAD(v, uv[1], tb[1], td[1]) GRAD(s, a->s, b->s, d->s)
  int sh = 24 - bits, mask = (1 << bits) - 1; const int A0s = A0 * 16, A1s = A1 * 16, A2s = A2 * 16;
  for (int y = ya; y <= yb; y++) {
    int32_t e0 = w0, e1 = w1, e2 = w2; int x = x0;
    while ((e0 | e1 | e2) < 0) { if (++x > x1) goto next; e0 += A0s; e1 += A1s; e2 += A2s; }
    {
      int n = x - x0; int32_t z = zr + zx * n, u = ur + ux * n, v = vr + vx * n, s = sr + sx * n;
      uint16_t *p = px + (y - y0) * W + x, *zb = m.z[CORE] + (y - y0 + 1) * W + x;
      do {
        uint16_t zi = (uint32_t)z >> 8;
        if (OVER) {
          uint8_t c = tex[(((v >> sh) & mask) << bits) | ((u >> sh) & mask)];
          if (c & 128 && zi + (zi >> 3) > *zb) *p = pal[0][c & 127];
        } else if (zi > *zb) {
          *zb = zi; SAW(zb, t); *p = pal[s < 112 << 8 ? 1 : s >= 250 << 8 && mt == 3 ? 2 : 0][tex[(((v >> sh) & mask) << bits) | ((u >> sh) & mask)]];   // three tones, like a drawing
        }
        p++; zb++; e0 += A0s; e1 += A1s; e2 += A2s; z += zx; u += ux; v += vx; s += sx;
      } while (++x <= x1 && (e0 | e1 | e2) >= 0);
    }
   next:
    w0 += B0 * 16; w1 += B1 * 16; w2 += B2 * 16; zr += zy; ur += uy; vr += vy; sr += sy;
  }
}

static void HOT her(int strip, uint16_t ink) {
  uint32_t c0 = CLOCK(); memset(m.z[CORE], 0, W * (SH + 1) * 2);
  const uint16_t* list = m.bin[strip]; int n = nbin[strip];
  for (int i = 0; i < n; i++) triangle<false>(list[i]);
  SEEN(m.z[CORE]); uint32_t c1 = CLOCK(); us[2] += c1 - c0;
  // ink lines where the depth jumps
  int rows = y0 + SH > H ? H - y0 : SH;
  for (int y = 0; y < rows; y++) {
    uint16_t *z = m.z[CORE] + (y + 1) * W, *up = y + y0 ? z - W : z, *p = px + y * W;
    for (int x = 1; x < W; x++) { int c = z[x], l = z[x - 1], u = up[x]; if (!(c | l | u)) continue; int j = (c > l ? c : l) >> 4, k = (c > u ? c : u) >> 4; if (c - l > j || l - c > j || c - u > k || u - c > k) p[x] = mix(p[x], ink, 24); }
  }
  for (int i = 0; i < n && list[i] < HER_FACE; i++) triangle<true>(list[i]);
 us[3] += CLOCK() - c1;
}

// ---------------------------------------------------------------- the pages
static void sunset() {
  const int HZ = 92; float a = t; const int SX = (int)cam.cx;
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
  int n = (int)(t * 45), x = 16 - (int)(ramp(D + 1.3f, D + 1.9f) * 260); if (x < -240) return;
  const char* s = "ROSETTA OS"; text(fBig, x + 2, 26, s, 0x2004, n); text(fBig, x, 24, s, 0xFFFF, n, 0x57FF, true);
  text(fMid, x + 1, 63, "S2000 COLOUR", 0x2004, n - 8); text(fMid, x, 62, "S2000 COLOUR", 0xFE6F, n - 8, 0xFB56, true);
  text(fSmall, x, 112, "FIRST LIGHT 19.12.2026", 0xFFFF, n - 16);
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

static void iris() {                                                  // black from the edges inward, with a soft rim
  if (open_ >= .999f) return;
  const float R = 500 * open_, ry = R * .45f + .01f; const int mx = act == 0 ? (int)cam.cx : W / 2;
  for (int y = y0; y < y0 + SH && y < H; y++) {
    uint16_t* p = px + (y - y0) * W; float d = (y - 72) / ry; int w = d * d < 1 ? (int)(R * sqrtf(1 - d * d)) : 0;
    for (int x = 0; x < W; x++) { int q = w - abs(x - mx); if (q <= 0) p[x] = 0; else if (q < 24) p[x] = mix(p[x], 0, 31 - q * 31 / 24); }
  }
}

static void strip(int n, uint16_t* to) {                              // to: SH + 1 lines, the picture starts at the second
  px = to + W; y0 = n * SH;
  uint32_t c0 = CLOCK(); if (act == 0) sunset(); else home(); us[1] += CLOCK() - c0;
  if (act == 0) her(n, 0x1004);
  c0 = CLOCK(); if (act == 0) sunsetText(); us[4] += CLOCK() - c0;
  iris();
}

