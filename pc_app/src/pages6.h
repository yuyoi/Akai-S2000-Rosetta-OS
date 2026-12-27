/* Rosetta PC: the JUNO page. A Juno-style panel for the program picked at the top: LFO, DCO, VCF, VCA, ENV, CHORUS.
   Included once by rosetta_pc.c after pages5.h. Everything goes through what the other pages already have:
   - program bytes = the KNOBS page's keys (setWant: the worker writes them, "You hear a change on the next note"),
   - Rosetta's synth CCs 20 DRIFT, 22 DETUNE, 23 FLT LFO, 24 LFO RATE (0.20+),
   - the effect = CC 102 to the S2000's JUNO effect, then its TIME (104), WET (103) and RATE (106).
   Not on an S2000, so not here: the high-pass filter, PWM, sub oscillator and noise. WAVE picks Rosetta's RS programs. */

typedef struct { const char* lab; int key, key2, cc; } JSl;     /* key = KNOBS page key (-1 none); key2 = also (ENV -> VCA); cc = Rosetta CC */
static const JSl JS[15] = {
  {"RATE", 12, -1, 24}, {"DELAY", 14, -1, -1},
  {"LFO", 13, -1, -1}, {"DRIFT", -1, -1, 20}, {"DETUNE", -1, -1, 22},
  {"FREQ", 0, -1, -1}, {"RES", 1, -1, -1}, {"ENV", 3, -1, -1}, {"LFO", -1, -1, 23}, {"KYBD", 2, -1, -1},
  {"LEVEL", 16, -1, -1},
  {"A", 8, 4, -1}, {"D", 9, 5, -1}, {"S", 10, 6, -1}, {"R", 11, 7, -1}};
typedef struct { const char* t; COLORREF c; int first, n; } JSec;
static const JSec JSEC[6] = {{"LFO", RGB(0xE0, 0x4A, 0x3A), 0, 2}, {"DCO", RGB(0xF0, 0x8A, 0x24), 2, 3}, {"VCF", RGB(0xE8, 0xC2, 0x2A), 5, 5},
                             {"VCA", RGB(0x4C, 0xB0, 0x5C), 10, 1}, {"ENV", RGB(0x3A, 0x8C, 0xE0), 11, 4}, {"CHORUS", RGB(0x9B, 0x4D, 0xFF), 15, 0}};
static const char* JWAVE[6] = {"RS SAW", "RS SQUARE", "RS PULSE", "RS TRI", "RS SINE", "RS SUPERSAW"};
static const char* JWLAB[6] = {"SAW", "SQR", "PULSE", "TRI", "SINE", "SUPER"};
static const char* JCHO[4] = {"OFF", "I", "II", "I+II"};
static RECT jSec[6], jTrack[15], jWave[6], jRange[3], jVca[2], jCho[4], jMake;
static int jCC[128], jDrag = -1, jCho0 = 1;

static int jLo(int i) { return JS[i].key >= 0 ? F[JS[i].key].lo : 0; }
static int jHi(int i) { return JS[i].key >= 0 ? F[JS[i].key].hi : 127; }
static int jVal(const Snd* v, int i) { return JS[i].key >= 0 ? valOf(v, JS[i].key) : jCC[JS[i].cc]; }
static int jGate(const Snd* v) { return valOf(v, 4) == 0 && valOf(v, 6) == 99 && valOf(v, 7) <= 5 && (valOf(v, 8) || valOf(v, 9) != 99 || valOf(v, 10) != 99 || valOf(v, 11) > 5); }
static int jProgIdx(const char* nm) {
  int i, n = (int)strlen(nm);
  for (i = 0; i < nProg; i++) { const char* p = progName[i]; int k = n; if (strncmp(p, nm, n)) continue;
    while (p[k] == ' ') k++;
    if (!p[k]) return i; }
  return -1;
}
static int jJunoFx(void) { int k; for (k = 1; k < fxCount; k++) if (!strcmp(fxName[k], "JUNO")) return k; return -1; }

static RECT jPanel, jBand, jSeg, jDisp; static int jLast = -1; static DWORD jLastT;
static void jLayout(int w, int h) {
  int top, bot = pianoR.top - 16, x = 30, i, s, sw, gap = 12, cw, ncol = 15 + 2;     /* 15 sliders + the CHORUS column (2 wide) */
  (void)h;
  SetRect(&jPanel, 16, 44 + 46, w - 16, pianoR.top - 6);
  SetRect(&jBand, jPanel.left + 6, jPanel.top + 6, jPanel.right - 6, jPanel.top + 50);
  SetRect(&jSeg, (jBand.left + jBand.right) / 2 - 40, jBand.top + 6, (jBand.left + jBand.right) / 2 + 30, jBand.bottom - 6);
  SetRect(&jDisp, jSeg.right + 10, jBand.top + 6, jSeg.right + 10 + 230, jBand.bottom - 6);
  top = jBand.bottom + 10;
  cw = (w - 60 - gap * 5) / ncol;
  for (s = 0; s < 6; s++) {
    int n = s == 5 ? 2 : JSEC[s].n; sw = n * cw;
    SetRect(&jSec[s], x, top, x + sw, bot);
    for (i = 0; s < 5 && i < n; i++) { int cx = x + i * cw + cw / 2 + 6; SetRect(&jTrack[JSEC[s].first + i], cx - 3, top + 64, cx + 3, bot - 42); }
    x += sw + gap;
  }
  /* buttons, each with its LED above: DCO = WAVE (2 rows of 3) + RANGE, VCA = ENV / GATE, CHORUS = 4 + MAKE JUNO */
  { RECT d = jSec[1]; int bw = (d.right - d.left - 12) / 3, y0 = d.bottom - 108;
    for (i = 0; i < 6; i++) SetRect(&jWave[i], d.left + 6 + (i % 3) * bw + 3, y0 + (i / 3) * 32, d.left + 6 + (i % 3) * bw + bw - 3, y0 + (i / 3) * 32 + 20);
    for (i = 0; i < 3; i++) SetRect(&jRange[i], d.left + 6 + i * bw + 3, y0 + 78, d.left + 6 + i * bw + bw - 3, y0 + 98); }
  { RECT d = jSec[3]; SetRect(&jVca[0], d.left + 8, d.bottom - 64, d.right - 8, d.bottom - 44); SetRect(&jVca[1], d.left + 8, d.bottom - 32, d.right - 8, d.bottom - 12); }
  { RECT d = jSec[5]; for (i = 0; i < 4; i++) SetRect(&jCho[i], d.left + 14, d.top + 50 + i * 36, d.right - 14, d.top + 50 + i * 36 + 22);
    SetRect(&jMake, d.left + 10, d.bottom - 40, d.right - 10, d.bottom - 14); }
  for (i = 2; i < 5; i++) jTrack[i].bottom = jWave[0].top - 54;
  jTrack[10].bottom = jVca[0].top - 44;
}
static HFONT jFont(int hgt, int wt, int it) { return CreateFontA(hgt, 0, 0, 0, wt, it, 0, 0, ANSI_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, "Arial"); }
static HFONT jfLogo, jfSub, jfLab, jfNum, jfBtn, jfDisp;
static int jSecOf(int i) { int s; for (s = 0; s < 5; s++) if (i >= JSEC[s].first && i < JSEC[s].first + JSEC[s].n) return s; return 0; }
static void jFonts(void) { if (jfLogo) return; jfLogo = jFont(30, FW_HEAVY, 1); jfSub = jFont(11, FW_BOLD, 0); jfLab = jFont(12, FW_BOLD, 0); jfNum = jFont(10, FW_NORMAL, 0); jfBtn = jFont(11, FW_BOLD, 0); jfDisp = CreateFontA(14, 0, 0, 0, FW_BOLD, 0, 0, 0, ANSI_CHARSET, 0, 0, NONANTIALIASED_QUALITY, FIXED_PITCH, "Courier New"); }
static void jText(HDC d, HFONT f, COLORREF c, RECT* r, const char* t, UINT fl) { SelectObject(d, f); SetTextColor(d, c); SetBkMode(d, TRANSPARENT); DrawTextA(d, t, -1, r, fl | DT_SINGLELINE | DT_NOPREFIX); }
/* a Roland-style button: coloured square cap with a lighter top edge, a red LED above it */
static void jBtn(HDC d, const RECT* r, const char* t, int lit, int dim, COLORREF cap) {
  RECT c = *r, led; int cy = (r->top + r->bottom) / 2;
  if (dim) cap = mix(cap, RGB(0x30, 0x30, 0x30), 3, 4);
  { RECT sh = c; OffsetRect(&sh, 0, 2); fillR(d, &sh, RGB(0x05, 0x05, 0x05)); }
  vgrad(d, &c, mix(cap, RGB(0xFF, 0xFF, 0xFF), 1, 4), mix(cap, RGB(0, 0, 0), 1, 5));
  { RECT e = c; e.bottom = e.top + 1; fillR(d, &e, mix(cap, RGB(0xFF, 0xFF, 0xFF), 1, 2)); }
  FrameRect(d, &c, (HBRUSH)GetStockObject(BLACK_BRUSH));
  SetRect(&led, r->left + 5, cy - 3, r->left + 11, cy + 3);           /* the LED in the cap, like a lit Roland button */
  { RECT f = led; InflateRect(&f, 1, 1); fillR(d, &f, RGB(0x10, 0x08, 0x06)); }
  fillR(d, &led, lit ? RGB(0xFF, 0x30, 0x18) : RGB(0x5A, 0x16, 0x10));
  if (lit) { RECT hl = led; hl.right = hl.left + 2; hl.bottom = hl.top + 2; fillR(d, &hl, RGB(0xFF, 0xC0, 0xA0)); }
  { int lum = GetRValue(cap) * 3 + GetGValue(cap) * 6 + GetBValue(cap); RECT u = *r; u.left += 12;
    jText(d, jfBtn, dim ? RGB(0x80, 0x80, 0x80) : lum > 1300 ? RGB(0x14, 0x14, 0x14) : RGB(0xF6, 0xF6, 0xF2), &u, t, DT_CENTER | DT_VCENTER); }
}
/* a section in silk-screen print: thin frame, the name on a colour plate in the top edge */
static void jSection(HDC d, const RECT* b, const char* t, COLORREF c) {
  HPEN p = CreatePen(PS_SOLID, 1, RGB(0x9A, 0x9A, 0x96)), op = (HPEN)SelectObject(d, p); HBRUSH ob = (HBRUSH)SelectObject(d, GetStockObject(NULL_BRUSH));
  RECT pl; SIZE z; int cx = (b->left + b->right) / 2;
  Rectangle(d, b->left, b->top + 9, b->right, b->bottom);
  SelectObject(d, jfLab); GetTextExtentPoint32A(d, t, (int)strlen(t), &z);
  SetRect(&pl, cx - z.cx / 2 - 10, b->top, cx + z.cx / 2 + 10, b->top + 18);
  fillR(d, &pl, c); { RECT hl = pl; hl.bottom = hl.top + 1; fillR(d, &hl, mix(c, RGB(0xFF, 0xFF, 0xFF), 1, 2)); }
  jText(d, jfLab, RGB(0x10, 0x10, 0x10), &pl, t, DT_CENTER | DT_VCENTER);
  SelectObject(d, ob); SelectObject(d, op); DeleteObject(p);
}
/* the fake front display: red 7-segment digits (the program number, or the value being moved) and an amber window */
static void jDigit(HDC d, int x, int y, int w, int h, int ch, COLORREF on, COLORREF off) {
  static const unsigned char SEG[11] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x40};   /* gfedcba; 10 = '-' */
  int m = ch < 0 ? 0 : SEG[ch], t = 3, k, hh = h / 2; RECT r[7];
  SetRect(&r[0], x + t, y, x + w - t, y + t); SetRect(&r[1], x + w - t, y + t, x + w, y + hh); SetRect(&r[2], x + w - t, y + hh + 1, x + w, y + h - t);
  SetRect(&r[3], x + t, y + h - t, x + w - t, y + h); SetRect(&r[4], x, y + hh + 1, x + t, y + h - t); SetRect(&r[5], x, y + t, x + t, y + hh);
  SetRect(&r[6], x + t, y + hh - 1, x + w - t, y + hh + 2);
  for (k = 0; k < 7; k++) fillR(d, &r[k], m >> k & 1 ? on : off);
}
static void jScreen(HDC d, int have) {
  RECT b = jSeg, a = jDisp; char t[40]; int v = -1, i, x, live = jLast >= 0 && GetTickCount() - jLastT < 2500, neg = 0;
  fillR(d, &b, RGB(0x10, 0x02, 0x02)); FrameRect(d, &b, (HBRUSH)GetStockObject(BLACK_BRUSH));
  { RECT e = b; e.top = e.bottom - 1; fillR(d, &e, RGB(0x70, 0x70, 0x74)); }
  if (live) { makeView(); v = jVal(&view, jLast); if (jDrag == jLast && JS[jLast].key >= 0 && (wSet[JS[jLast].key] || wFly[JS[jLast].key])) v = wV[JS[jLast].key]; }
  else if (have) v = progNo[kItem] + 1;
  if (v < 0 && live) { neg = 1; v = -v; }
  { char ds[8]; if (v < 0) strcpy(ds, "---"); else sprintf(ds, neg ? "-%2d" : "%3d", v % 1000);
    for (i = 0, x = b.left + 8; i < 3; i++, x += 20)
      jDigit(d, x, b.top + 6, 13, b.bottom - b.top - 12, ds[i] == '-' ? 10 : ds[i] == ' ' ? -1 : ds[i] - '0', RGB(0xFF, 0x26, 0x14), RGB(0x2C, 0x06, 0x04)); }
  fillR(d, &a, RGB(0x0C, 0x0A, 0x04)); FrameRect(d, &a, (HBRUSH)GetStockObject(BLACK_BRUSH));
  { RECT e = a; e.top = e.bottom - 1; fillR(d, &e, RGB(0x70, 0x70, 0x74)); }
  { RECT l1 = a, l2 = a; l1.left += 8; l2.left += 8; l1.bottom = (a.top + a.bottom) / 2; l2.top = l1.bottom;
    if (have) { sprintf(t, "%.12s", progName[kItem]); for (i = (int)strlen(t) - 1; i >= 0 && t[i] == ' '; i--) t[i] = 0; } else strcpy(t, "NO PROGRAM");
    jText(d, jfDisp, RGB(0xFF, 0xB0, 0x30), &l1, t, DT_LEFT | DT_VCENTER);
    if (live) { int lo = jLo(jLast); makeView(); { int vv = jVal(&view, jLast); sprintf(t, "%s %s %s%d", JSEC[jSecOf(jLast)].t, JS[jLast].lab, lo < 0 && vv > 0 ? "+" : "", vv); } }
    else strcpy(t, kgSel < 0 ? "ALL KEYGROUPS" : "ONE KEYGROUP");
    jText(d, jfDisp, RGB(0xC8, 0x80, 0x20), &l2, t, DT_LEFT | DT_VCENTER); }
}
static void jDraw(HDC d, int w, int h) {
  int i, s, gate, fj = jJunoFx(), have = kItem >= 0; char t[24]; RECT r;
  (void)w; (void)h; jFonts();
  makeView();
  /* the panel: dark charcoal, a metal band with the name and the stripes */
  { RECT sh = jPanel; OffsetRect(&sh, 0, 3); fillR(d, &sh, RGB(0x60, 0x60, 0x5C)); }
  vgrad(d, &jPanel, RGB(0x2E, 0x2E, 0x30), RGB(0x18, 0x18, 0x1A)); FrameRect(d, &jPanel, (HBRUSH)GetStockObject(BLACK_BRUSH));
  vgrad(d, &jBand, RGB(0x50, 0x50, 0x54), RGB(0x34, 0x34, 0x38));
  { RECT e = jBand; e.bottom = e.top + 1; fillR(d, &e, RGB(0x80, 0x80, 0x84)); }
  r = jBand; r.left += 14; jText(d, jfLogo, RGB(0xF4, 0xF4, 0xF0), &r, "ROSETTA", DT_LEFT | DT_VCENTER);
  { SIZE z; SelectObject(d, jfLogo); GetTextExtentPoint32A(d, "ROSETTA", 7, &z);
    r = jBand; r.left += 14 + z.cx + 14; jText(d, jfSub, RGB(0xC8, 0xC8, 0xC4), &r, "POLYPHONIC SYNTHESIZER  -  JUNO PAGE", DT_LEFT | DT_VCENTER);
    { static const COLORREF ST[5] = {RGB(0xE0, 0x3A, 0x2A), RGB(0xF0, 0x7A, 0x1E), RGB(0xF2, 0xB8, 0x1C), RGB(0x4C, 0xA8, 0x54), RGB(0x2E, 0x7C, 0xD8)};
      int x0 = jBand.right - 14 - 5 * 34; for (s = 0; s < 5; s++) { RECT q; SetRect(&q, x0 + s * 34, jBand.top + 12, x0 + s * 34 + 28, jBand.bottom - 12); fillR(d, &q, ST[s]); } } }
  jScreen(d, have);
  gate = have && jGate(&view);
  for (s = 0; s < 6; s++) jSection(d, &jSec[s], JSEC[s].t, JSEC[s].c);
  for (i = 0; i < 15; i++) {
    RECT tr = jTrack[i], cap, lab; int lo = jLo(i), hi = jHi(i), on = have || JS[i].cc >= 0, v = on ? jVal(&view, i) : lo, y, k, sec = 0;
    for (s = 0; s < 5; s++) if (i >= JSEC[s].first && i < JSEC[s].first + JSEC[s].n) sec = s;
    if (jDrag == i && JS[i].key >= 0 && (wSet[JS[i].key] || wFly[JS[i].key])) v = wV[JS[i].key];
    SetRect(&lab, tr.left - 34, tr.top - 34, tr.right + 34, tr.top - 18); jText(d, jfLab, RGB(0xF0, 0xF0, 0xEA), &lab, JS[i].lab, DT_CENTER | DT_VCENTER);
    for (k = 0; k <= 10; k++) { RECT m; int yy = tr.bottom - (tr.bottom - tr.top) * k / 10;
      SetRect(&m, tr.left - 12, yy, tr.left - 6, yy + 1); fillR(d, &m, RGB(0xB0, 0xB0, 0xAC));
      if (k % 2 == 0) { RECT nb; sprintf(t, "%d", k); SetRect(&nb, tr.left - 30, yy - 6, tr.left - 14, yy + 6); jText(d, jfNum, RGB(0xA0, 0xA0, 0x9C), &nb, t, DT_RIGHT | DT_VCENTER); } }
    { RECT slot = tr; InflateRect(&slot, 1, 4); fillR(d, &slot, RGB(0x02, 0x02, 0x02)); { RECT e = slot; e.left = e.right - 1; fillR(d, &e, RGB(0x50, 0x50, 0x50)); } }
    y = tr.bottom - (int)((long)(v - lo) * (tr.bottom - tr.top) / (hi - lo));
    SetRect(&cap, tr.left - 14, y - 11, tr.right + 14, y + 11);
    { RECT sh = cap; OffsetRect(&sh, 1, 3); fillR(d, &sh, RGB(0x04, 0x04, 0x04)); }
    vgrad(d, &cap, on ? RGB(0x4A, 0x4A, 0x4C) : RGB(0x34, 0x34, 0x36), on ? RGB(0x14, 0x14, 0x16) : RGB(0x20, 0x20, 0x20));
    FrameRect(d, &cap, (HBRUSH)GetStockObject(BLACK_BRUSH));
    { RECT ln = cap; ln.top = y - 1; ln.bottom = y + 2; ln.left += 3; ln.right -= 3; fillR(d, &ln, on ? JSEC[sec].c : RGB(0x60, 0x60, 0x60)); }
    sprintf(t, lo < 0 && v > 0 ? "+%d" : "%d", v); SetRect(&lab, tr.left - 34, tr.bottom + 10, tr.right + 34, tr.bottom + 24);
    jText(d, jfNum, jDrag == i ? RGB(0xFF, 0xC8, 0x3C) : RGB(0x90, 0x90, 0x8C), &lab, on ? t : "-", DT_CENTER | DT_VCENTER);
  }
  { RECT u = jSec[1]; u.top = jWave[0].top - 26; u.bottom = u.top + 12; jText(d, jfSub, RGB(0xC8, 0xC8, 0xC4), &u, "WAVE", DT_CENTER | DT_VCENTER);
    u.top = jRange[0].top - 26; u.bottom = u.top + 12; jText(d, jfSub, RGB(0xC8, 0xC8, 0xC4), &u, "RANGE", DT_CENTER | DT_VCENTER); }
  for (i = 0; i < 6; i++) { int pi = jProgIdx(JWAVE[i]); jBtn(d, &jWave[i], JWLAB[i], pi >= 0 && pi == kItem, pi < 0, RGB(0xF0, 0x8A, 0x24)); }
  for (i = 0; i < 3; i++) jBtn(d, &jRange[i], i == 0 ? "16'" : i == 1 ? "8'" : "4'", octave == 3 + i, 0, RGB(0xE8, 0xE2, 0xD0));
  jBtn(d, &jVca[0], "ENV", have && !gate, !have, RGB(0x4C, 0xB0, 0x5C)); jBtn(d, &jVca[1], "GATE", gate, !have, RGB(0x4C, 0xB0, 0x5C));
  for (i = 0; i < 4; i++) jBtn(d, &jCho[i], JCHO[i], fxCount > 0 && (i == 0 ? fxCur == 0 : fxCur == fj && fj > 0 && jCho0 == i), fxCount <= 0 || (i && fj < 0), i ? RGB(0x9B, 0x4D, 0xFF) : RGB(0xE8, 0xE2, 0xD0));
  jBtn(d, &jMake, "MAKE JUNO", 0, !have, RGB(0xE0, 0x3A, 0x2A));
  { RECT n = jSec[5]; n.top = jCho[3].bottom + 24; n.bottom = jMake.top - 14; n.left += 8; n.right -= 8; SelectObject(d, jfNum); SetTextColor(d, RGB(0x98, 0x98, 0x94));
    DrawTextA(d, fxCount <= 0 ? "asking the S2000 for its effects..." : fj < 0 ? "this S2000 has no JUNO effect (Rosetta 0.27+)" :
              "Rosetta's JUNO effect: one BBD-style line, L = +wet, R = -wet", -1, &n, DT_CENTER | DT_WORDBREAK); }
}
static void jSetSlider(int i, int v) {
  int lo = jLo(i), hi = jHi(i); v = v < lo ? lo : v > hi ? hi : v;
  jLast = i; jLastT = GetTickCount();
  if (JS[i].key >= 0) { if (kItem < 0) return; setWant(JS[i].key, v);
    if (JS[i].key2 >= 0) { makeView(); if (!jGate(&view)) setWant(JS[i].key2, v); }
    if (JS[i].cc >= 0) { int c = v * 127 / (hi > 0 ? hi : 1); if (jCC[JS[i].cc] != c) { jCC[JS[i].cc] = c; m3(0xB0 | chan, JS[i].cc, c); } } }
  else if (jCC[JS[i].cc] != v) { jCC[JS[i].cc] = v; m3(0xB0 | chan, JS[i].cc, v); }
}
static void jAt(int i, int y) { RECT tr = jTrack[i]; int lo = jLo(i), hi = jHi(i); long n = tr.bottom - y;
  jSetSlider(i, lo + (int)((n * (hi - lo) + (tr.bottom - tr.top) / 2) / (tr.bottom - tr.top))); }
static void jChorus(int m) {
  int fj = jJunoFx();
  if (fxCount <= 0) return;
  if (!m) { fxPick(0); return; }
  if (fj < 0) return;
  jCho0 = m; fxPick(fj);
  { static const int TIME[4] = {0, 54, 71, 25}, RATE[4] = {0, 29, 51, 127};   /* TIME 25-200 %: 100, 125, 60; RATE 10-400 %: 100 (0.5 Hz), 166, 400 */
    m3(0xB0 | chan, 103, 103); m3(0xB0 | chan, 104, TIME[m]); m3(0xB0 | chan, 106, RATE[m]); }
}
static void jMakeJuno(void) {                                   /* a Juno-ish start on the program that is picked */
  static const int K[][2] = {{0, 58}, {1, 7}, {2, 12}, {3, 22}, {8, 0}, {9, 55}, {10, 45}, {11, 30}, {4, 0}, {5, 55}, {6, 45}, {7, 30},
                             {12, 38}, {13, 0}, {14, 0}, {16, 85}};
  int i; if (kItem < 0) return;
  for (i = 0; i < (int)(sizeof K / sizeof K[0]); i++) setWant(K[i][0], K[i][1]);
  jCC[20] = 8; m3(0xB0 | chan, 20, 8); jCC[22] = 24; m3(0xB0 | chan, 22, 24); jCC[23] = 0; m3(0xB0 | chan, 23, 0); jCC[24] = 49; m3(0xB0 | chan, 24, 49);
  jChorus(1);
  setStatus("MAKE JUNO: filter, one envelope for filter and loudness, a little drift and detune, chorus I. Nothing is saved to disk.");
}
static int jDown(POINT pt, int right) {
  int i;
  for (i = 0; i < 15; i++) { RECT r = jTrack[i]; r.left -= 14; r.right += 14; r.top -= 8; r.bottom += 8;
    if (PtInRect(&r, pt)) { if (right) return 1; jDrag = i; jAt(i, pt.y); return 1; } }
  for (i = 0; i < 6; i++) if (PtInRect(&jWave[i], pt)) { int pi = jProgIdx(JWAVE[i]); if (pi < 0) { setStatus("That RS program isn't in the S2000's memory (Rosetta loads them at boot)."); return 1; }
      SendMessageA(cbProg, CB_SETCURSEL, pi, 0); kOpen = pi; SetEvent(qWake);
      m3(0xC0 | chan, progNo[pi] & 127, progNo[pi] & 127);        /* 3 bytes a message over SCSI: the third plays as the same program change again */
      return 1; }
  for (i = 0; i < 3; i++) if (PtInRect(&jRange[i], pt)) { allOff(); octave = 3 + i; return 1; }
  if (kItem >= 0 && PtInRect(&jVca[0], pt)) { makeView(); for (i = 0; i < 4; i++) setWant(4 + i, valOf(&view, 8 + i)); return 1; }
  if (kItem >= 0 && PtInRect(&jVca[1], pt)) { setWant(4, 0); setWant(5, 0); setWant(6, 99); setWant(7, 3); return 1; }
  for (i = 0; i < 4; i++) if (PtInRect(&jCho[i], pt)) { jChorus(i); return 1; }
  if (PtInRect(&jMake, pt)) { jMakeJuno(); return 1; }
  return 0;
}
static int jMove(POINT pt) { if (jDrag < 0) return 0; jAt(jDrag, pt.y); return 1; }
static void jUp(void) { jDrag = -1; }
static int jWheel(POINT pt, int s) {
  int i;
  for (i = 0; i < 15; i++) { RECT r = jTrack[i]; r.left -= 14; r.right += 14; r.top -= 8; r.bottom += 8;
    if (PtInRect(&r, pt)) { makeView(); jSetSlider(i, ((JS[i].key >= 0 && kItem < 0) ? 0 : jVal(&view, i)) + s); return 1; } }
  return 0;
}
