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
typedef struct { const char* t; COLORREF c; int first, n, cols; } JSec;
static const JSec JSEC[6] = {{"LFO", RGB(0xE0, 0x4A, 0x3A), 0, 2, 2}, {"DCO", RGB(0xF0, 0x8A, 0x24), 2, 3, 3}, {"VCF", RGB(0xE8, 0xC2, 0x2A), 5, 5, 5},
                             {"VCA", RGB(0x4C, 0xB0, 0x5C), 10, 1, 1}, {"ENV", RGB(0x3A, 0x8C, 0xE0), 11, 4, 4}, {"CHORUS", RGB(0x9B, 0x4D, 0xFF), 15, 0, 2}};
/* JUPITER mode: the same program bytes and CCs laid out like a Jupiter: two envelopes of their own (ENV-1 = filter,
   ENV-2 = loudness), VCO-1 = the wave (an RS program), VCO-2 = Rosetta's DETUNE + RANGE, and an arpeggiator that runs here.
   CC 129 is not sent: it is the arpeggiator's rate, kept on this side. */
static const JSl JP[20] = {
  {"RATE", -1, -1, 129},
  {"RATE", 12, -1, 24}, {"DELAY", 14, -1, -1},
  {"LFO", 13, -1, -1}, {"DRIFT", -1, -1, 20},
  {"FINE", -1, -1, 22},
  {"FREQ", 0, -1, -1}, {"RES", 1, -1, -1}, {"ENV-1", 3, -1, -1}, {"LFO", -1, -1, 23}, {"KEY", 2, -1, -1},
  {"LEVEL", 16, -1, -1},
  {"A", 8, -1, -1}, {"D", 9, -1, -1}, {"S", 10, -1, -1}, {"R", 11, -1, -1},
  {"A", 4, -1, -1}, {"D", 5, -1, -1}, {"S", 6, -1, -1}, {"R", 7, -1, -1}};
static const JSec JPSEC[9] = {{"ARPEGGIO", RGB(0xD8, 0x35, 0x2A), 0, 1, 3}, {"LFO", RGB(0xD8, 0x35, 0x2A), 1, 2, 2}, {"VCO MOD", RGB(0xF0, 0x7A, 0x1E), 3, 2, 2},
                              {"VCO-1", RGB(0xF0, 0x7A, 0x1E), 5, 0, 2}, {"VCO-2", RGB(0xF2, 0xC4, 0x1C), 5, 1, 2}, {"VCF", RGB(0xF2, 0xC4, 0x1C), 6, 5, 5},
                              {"VCA", RGB(0xE8, 0xE6, 0xDC), 11, 1, 1}, {"ENV-1", RGB(0xE8, 0xE6, 0xDC), 12, 4, 4}, {"ENV-2", RGB(0xE8, 0xE6, 0xDC), 16, 4, 4}};
static int jJup = 0, jArp = 0, jArpRange = 1, jHold = 0;       /* jArp: 0 off, 1 UP, 2 DOWN, 3 U&D, 4 RANDOM */
static uint8_t arpSet[128];
#define jS (jJup ? JP : JS)
#define jSc (jJup ? JPSEC : JSEC)
#define jN (jJup ? 20 : 15)
#define jNS (jJup ? 9 : 6)
static const char* JPWAVE[6] = {"SAW", "SQUARE", "PULSE", "TRIANGLE", "SINE", "SUPER"};
static const char* JARP[4] = {"UP", "DOWN", "U&D", "RANDOM"};
static const char* JWAVE[6] = {"RS SAW", "RS SQUARE", "RS PULSE", "RS TRI", "RS SINE", "RS SUPERSAW"};
static const char* JWLAB[6] = {"SAW", "SQR", "PULSE", "TRI", "SINE", "SUPER"};
static const char* JCHO[4] = {"OFF", "I", "II", "I+II"};
static RECT jSec[9], jTrack[20], jWave[6], jRange[3], jVca[2], jCho[4], jMake, jMode[2], jArpB[4], jArpR[4], jHoldB;
static int jCC[136] = {[129] = 64}, jDrag = -1, jCho0 = 1;

static int jLo(int i) { return jS[i].key >= 0 ? F[jS[i].key].lo : 0; }
static int jHi(int i) { return jS[i].key >= 0 ? F[jS[i].key].hi : 127; }
static int jVal(const Snd* v, int i) { return jS[i].key >= 0 ? valOf(v, jS[i].key) : jCC[jS[i].cc]; }
static int jBpm(void) { return 40 + jCC[129] * 200 / 127; }      /* the arpeggiator: 40..240 a minute, 4 steps a beat */
/* ENV or GATE: the button is remembered for each program (jVcaOf, pages2.h). The first time it is guessed from the sound as it was read */
static int jFlat(const Snd* v) { return valOf(v, 4) == 0 && valOf(v, 6) == 99 && valOf(v, 7) <= 5; }       /* the loudness just follows the key */
static void jGuess(void) { jVcaOf[kItem] = jFlat(&was) && (valOf(&was, 8) || valOf(&was, 9) != 99 || valOf(&was, 10) != 99 || valOf(&was, 11) > 5) ? 2 : 1; }
static int jGate(void) { return jVcaOf[kItem] == 2 && jFlat(&view); }
static int jProgIdx(const char* nm) {
  int i, n = (int)strlen(nm);
  for (i = 0; i < nProg; i++) { const char* p = progName[i]; int k = n; if (strncmp(p, nm, n)) continue;
    while (p[k] == ' ') k++;
    if (!p[k]) return i; }
  return -1;
}
static int jJunoFx(void) { int k; for (k = 1; k < fxCount; k++) if (!strcmp(fxName[k], "JUNO")) return k; return -1; }

static RECT jPanel, jBand, jSeg, jDisp; static int jLast = -1, jTight = 0; static DWORD jLastT;        /* jTight: the slider labels in the smaller letters */
static void jLayout(int w, int h) {
  int top, bot = pianoR.top - 16, x = 30, i, s, sw, slim = w < 1160, gap = slim ? 6 : 12, cw, ncol = 0;
  (void)h; for (s = 0; s < jNS; s++) ncol += jSc[s].cols;
  SetRect(&jPanel, 16, 44 + 46, w - 16, pianoR.top - 6);
  SetRect(&jBand, jPanel.left + 6, jPanel.top + 6, jPanel.right - 6, jPanel.top + 50);
  i = (jBand.left + jBand.right) / 2 + 270; if (i > jBand.right - 322) i = jBand.right - 322;         /* the stripes and MAKE JUPITER have 140 left of JUNO | JUPITER */
  SetRect(&jDisp, i - 230, jBand.top + 6, i, jBand.bottom - 6);
  SetRect(&jSeg, jDisp.left - 80, jBand.top + 6, jDisp.left - 10, jBand.bottom - 6);
  for (i = 0; i < 2; i++) SetRect(&jMode[i], jBand.right - 14 - 168 + i * 80, jBand.top + 11, jBand.right - 14 - 168 + i * 80 + (i ? 88 : 72), jBand.bottom - 11);
  top = jBand.bottom + 10;
  cw = (w - 60 - gap * (jNS - 1)) / ncol; jTight = cw < 40;
  for (s = 0; s < jNS; s++) {
    int n = jSc[s].n; sw = jSc[s].cols * cw;
    SetRect(&jSec[s], x, top, x + sw, bot);
    for (i = 0; i < n; i++) { int cx = x + (n == 1 && jSc[s].cols == 2 ? sw / 2 : i * cw + cw / 2 + (cw < 42 ? 0 : jJup || slim ? 3 : 6)); SetRect(&jTrack[jSc[s].first + i], cx - 3, top + 64, cx + 3, bot - 42); }
    x += sw + gap;
  }
  if (jJup) {                                                   /* ARPEGGIO: RATE + 4 modes, RANGE 1-4, HOLD; VCO-1: 6 waves; VCO-2: FINE + RANGE */
    RECT a = jSec[0], v1 = jSec[3], v2 = jSec[4]; int bx = jTrack[0].right + 18, m = slim ? 3 : 8, bw = a.right - m - bx, st;
    SetRect(&jHoldB, bx, a.bottom - 40, bx + bw, a.bottom - 16); st = clampi((jHoldB.top - a.top - 78) / 8, 24, 32);      /* a low window: the 8 buttons sit closer */
    for (i = 0; i < 4; i++) SetRect(&jArpB[i], bx, a.top + 56 + i * st, bx + bw, a.top + 56 + i * st + 22);
    for (i = 0; i < 4; i++) SetRect(&jArpR[i], bx, a.top + 56 + 5 * st + i * (st - 2), bx + bw, a.top + 56 + 5 * st + i * (st - 2) + 20);
    jTrack[0].bottom = jHoldB.top - 44;
    for (i = 0; i < 6; i++) SetRect(&jWave[i], v1.left + m, v1.top + 48 + i * 36, v1.right - m, v1.top + 48 + i * 36 + 24);
    for (i = 0; i < 3; i++) SetRect(&jRange[i], v2.left + 8, v2.bottom - 112 + i * 32, v2.right - 8, v2.bottom - 112 + i * 32 + 22);
    jTrack[5].bottom = jRange[0].top - 50;
    return;
  }
  /* buttons, each with its LED above: DCO = WAVE (2 rows of 3) + RANGE, VCA = ENV / GATE, CHORUS = 4 + MAKE JUNO */
  { RECT d = jSec[1]; int m = slim ? 2 : 6, g = slim ? 1 : 3, bw = (d.right - d.left - 2 * m) / 3, y0 = d.bottom - 108;
    for (i = 0; i < 6; i++) SetRect(&jWave[i], d.left + m + (i % 3) * bw + g, y0 + (i / 3) * 32, d.left + m + (i % 3) * bw + bw - g, y0 + (i / 3) * 32 + 20);
    for (i = 0; i < 3; i++) SetRect(&jRange[i], d.left + m + i * bw + g, y0 + 78, d.left + m + i * bw + bw - g, y0 + 98); }
  { RECT d = jSec[3]; int m = slim ? 4 : 8; SetRect(&jVca[0], d.left + m, d.bottom - 64, d.right - m, d.bottom - 44); SetRect(&jVca[1], d.left + m, d.bottom - 32, d.right - m, d.bottom - 12); }
  { RECT d = jSec[5]; for (i = 0; i < 4; i++) SetRect(&jCho[i], d.left + 14, d.top + 50 + i * 36, d.right - 14, d.top + 50 + i * 36 + 22);
    SetRect(&jMake, d.left + 10, d.bottom - 40, d.right - 10, d.bottom - 14); }
  for (i = 2; i < 5; i++) jTrack[i].bottom = jWave[0].top - 54;
  jTrack[10].bottom = jVca[0].top - 44;
}
static HFONT jFont(int hgt, int wt, int it) { return CreateFontA(hgt, 0, 0, 0, wt, it, 0, 0, ANSI_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, "Arial"); }
static HFONT jfLogo, jfSub, jfLab, jfNum, jfBtn, jfDisp;
static int jSecOf(int i) { int s; for (s = 0; s < jNS; s++) if (jSc[s].n && i >= jSc[s].first && i < jSc[s].first + jSc[s].n) return s; return 0; }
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
  if (live) { makeView(); v = jVal(&view, jLast); if (jS[jLast].cc == 129) v = jBpm(); }
  else if (have) v = progNo[kItem];                             /* as the S2000 and the list above number it */
  if (v < 0 && live) { neg = 1; v = -v; }
  { char ds[8]; if (v < 0) strcpy(ds, "---"); else sprintf(ds, neg ? "-%2d" : "%3d", v % 1000);
    for (i = 0, x = b.left + 8; i < 3; i++, x += 20)
      jDigit(d, x, b.top + 6, 13, b.bottom - b.top - 12, ds[i] == '-' ? 10 : ds[i] == ' ' ? -1 : ds[i] - '0', RGB(0xFF, 0x26, 0x14), RGB(0x2C, 0x06, 0x04)); }
  fillR(d, &a, RGB(0x0C, 0x0A, 0x04)); FrameRect(d, &a, (HBRUSH)GetStockObject(BLACK_BRUSH));
  { RECT e = a; e.top = e.bottom - 1; fillR(d, &e, RGB(0x70, 0x70, 0x74)); }
  { RECT l1 = a, l2 = a; l1.left += 8; l2.left += 8; l1.bottom = (a.top + a.bottom) / 2; l2.top = l1.bottom;
    if (have) { sprintf(t, "%.12s", progName[kItem]); for (i = (int)strlen(t) - 1; i >= 0 && t[i] == ' '; i--) t[i] = 0; } else strcpy(t, "NO PROGRAM");
    jText(d, jfDisp, RGB(0xFF, 0xB0, 0x30), &l1, t, DT_LEFT | DT_VCENTER);
    if (live && jS[jLast].cc == 129) sprintf(t, "ARP %d BPM", jBpm());
    else if (live) { int lo = jLo(jLast); makeView(); { int vv = jVal(&view, jLast); sprintf(t, "%s %s %s%d", jSc[jSecOf(jLast)].t, jS[jLast].lab, lo < 0 && vv > 0 ? "+" : "", vv); } }
    else if (jJup && jArp) { int n, c = 0; for (n = 0; n < 128; n++) c += arpSet[n]; sprintf(t, "ARP %s x%d %d NOTE%s", JARP[jArp - 1], jArpRange, c, c == 1 ? "" : "S"); }
    else strcpy(t, kgSel < 0 ? "ALL KEYGROUPS" : "ONE KEYGROUP");
    jText(d, jfDisp, RGB(0xC8, 0x80, 0x20), &l2, t, DT_LEFT | DT_VCENTER); }
}
static void jDraw(HDC d, int w, int h) {
  int i, s, gate, fj = jJunoFx(), have = kItem >= 0; char t[24]; RECT r;
  (void)w; (void)h; jFonts();
  makeView();
  /* the panel: dark charcoal, a metal band with the name and the stripes (JUPITER: black, wood ends, a brushed silver band) */
  { RECT sh = jPanel; OffsetRect(&sh, 0, 3); fillR(d, &sh, RGB(0x60, 0x60, 0x5C)); }
  if (jJup) { RECT wl = jPanel, wr = jPanel; int k;
    vgrad(d, &jPanel, RGB(0x16, 0x16, 0x16), RGB(0x08, 0x08, 0x08));
    wl.right = wl.left + 10; wr.left = wr.right - 10;
    for (k = 0; k < 2; k++) { RECT* q = k ? &wr : &wl; int yy; vgrad(d, q, RGB(0x8A, 0x52, 0x2A), RGB(0x5A, 0x32, 0x16));
      for (yy = q->top + 7; yy < q->bottom; yy += 13) { RECT g = *q; g.top = yy; g.bottom = yy + 1; fillR(d, &g, RGB(0x4A, 0x28, 0x10)); } }
    FrameRect(d, &jPanel, (HBRUSH)GetStockObject(BLACK_BRUSH));
    vgrad(d, &jBand, RGB(0xC8, 0xC8, 0xC4), RGB(0x8C, 0x8C, 0x88));
    { int yy; for (yy = jBand.top + 2; yy < jBand.bottom; yy += 3) { RECT g = jBand; g.top = yy; g.bottom = yy + 1; fillR(d, &g, RGB(0xB4, 0xB4, 0xB0)); } }
    { RECT e = jBand; e.bottom = e.top + 1; fillR(d, &e, RGB(0xF0, 0xF0, 0xEC)); }
  } else {
    vgrad(d, &jPanel, RGB(0x2E, 0x2E, 0x30), RGB(0x18, 0x18, 0x1A)); FrameRect(d, &jPanel, (HBRUSH)GetStockObject(BLACK_BRUSH));
    vgrad(d, &jBand, RGB(0x50, 0x50, 0x54), RGB(0x34, 0x34, 0x38));
    { RECT e = jBand; e.bottom = e.top + 1; fillR(d, &e, RGB(0x80, 0x80, 0x84)); }
  }
  r = jBand; r.left += 14; jText(d, jfLogo, jJup ? RGB(0x14, 0x14, 0x14) : RGB(0xF4, 0xF4, 0xF0), &r, "ROSETTA", DT_LEFT | DT_VCENTER);
  { SIZE z; SelectObject(d, jfLogo); GetTextExtentPoint32A(d, "ROSETTA", 7, &z);
    r = jBand; r.left += 14 + z.cx + 14; { const char* sub = jJup ? "POLYPHONIC SYNTHESIZER  -  JUPITER MODE" : "POLYPHONIC SYNTHESIZER  -  JUNO PAGE";
      SelectObject(d, jfSub); GetTextExtentPoint32A(d, sub, (int)strlen(sub), &z); if (r.left + z.cx > jSeg.left - 8) sub = strchr(sub, '-') + 3;
      jText(d, jfSub, jJup ? RGB(0x30, 0x30, 0x30) : RGB(0xC8, 0xC8, 0xC4), &r, sub, DT_LEFT | DT_VCENTER); }
    if (!jJup) { static const COLORREF ST[5] = {RGB(0xE0, 0x3A, 0x2A), RGB(0xF0, 0x7A, 0x1E), RGB(0xF2, 0xB8, 0x1C), RGB(0x4C, 0xA8, 0x54), RGB(0x2E, 0x7C, 0xD8)};
      int x0 = jMode[0].left - 10 - 5 * 24; for (s = 0; s < 5; s++) { RECT q; SetRect(&q, x0 + s * 24, jBand.top + 12, x0 + s * 24 + 20, jBand.bottom - 12); fillR(d, &q, ST[s]); } }
    else { RECT mk; SetRect(&mk, jMode[0].left - 10 - 116, jMode[0].top, jMode[0].left - 10, jMode[0].bottom); jMake = mk; jBtn(d, &jMake, "MAKE JUPITER", 0, !have, RGB(0xD8, 0x35, 0x2A)); } }
  jBtn(d, &jMode[0], "JUNO", !jJup, 0, RGB(0xE8, 0xE2, 0xD0)); jBtn(d, &jMode[1], "JUPITER", jJup, 0, RGB(0xF0, 0x7A, 0x1E));
  jScreen(d, have);
  gate = have && jGate();
  for (s = 0; s < jNS; s++) jSection(d, &jSec[s], jSc[s].t, jJup ? RGB(0xD8, 0xD8, 0xD2) : jSc[s].c);
  for (i = 0; i < jN; i++) {
    RECT tr = jTrack[i], cap, lab; int lo = jLo(i), hi = jHi(i), on = have || jS[i].cc >= 0, v = on ? jVal(&view, i) : lo, y, k, sec = jSecOf(i);
    SetRect(&lab, tr.left - 34, tr.top - 34, tr.right + 34, tr.top - 18); jText(d, jTight ? jfSub : jfLab, RGB(0xF0, 0xF0, 0xEA), &lab, jS[i].lab, DT_CENTER | DT_VCENTER);
    for (k = 0; k <= 10; k++) { RECT m; int yy = tr.bottom - (tr.bottom - tr.top) * k / 10;
      SetRect(&m, tr.left - 12, yy, tr.left - 6, yy + 1); fillR(d, &m, RGB(0xB0, 0xB0, 0xAC));
      if (!jJup && k % 2 == 0) { RECT nb; sprintf(t, "%d", k); SetRect(&nb, tr.left - 30, yy - 6, tr.left - 14, yy + 6); jText(d, jfNum, RGB(0xA0, 0xA0, 0x9C), &nb, t, DT_RIGHT | DT_VCENTER); } }
    { RECT slot = tr; InflateRect(&slot, 1, 4); fillR(d, &slot, RGB(0x02, 0x02, 0x02)); { RECT e = slot; e.left = e.right - 1; fillR(d, &e, RGB(0x50, 0x50, 0x50)); } }
    y = tr.bottom - (int)((long)(v - lo) * (tr.bottom - tr.top) / (hi - lo));
    SetRect(&cap, tr.left - (jJup ? 12 : 14), y - (jJup ? 9 : 11), tr.right + (jJup ? 12 : 14), y + (jJup ? 9 : 11));
    { RECT sh = cap; OffsetRect(&sh, 1, 3); fillR(d, &sh, RGB(0x04, 0x04, 0x04)); }
    if (jJup) vgrad(d, &cap, on ? RGB(0xF0, 0xF0, 0xEC) : RGB(0x80, 0x80, 0x7C), on ? RGB(0xA8, 0xA8, 0xA4) : RGB(0x60, 0x60, 0x5C));
    else vgrad(d, &cap, on ? RGB(0x4A, 0x4A, 0x4C) : RGB(0x34, 0x34, 0x36), on ? RGB(0x14, 0x14, 0x16) : RGB(0x20, 0x20, 0x20));
    FrameRect(d, &cap, (HBRUSH)GetStockObject(BLACK_BRUSH));
    { RECT ln = cap; ln.top = y - 1; ln.bottom = y + 2; ln.left += 3; ln.right -= 3; fillR(d, &ln, jJup ? RGB(0x10, 0x10, 0x10) : on ? jSc[sec].c : RGB(0x60, 0x60, 0x60)); }
    sprintf(t, lo < 0 && v > 0 ? "+%d" : "%d", v); SetRect(&lab, tr.left - 34, tr.bottom + 10, tr.right + 34, tr.bottom + 24);
    if (jS[i].cc == 129) sprintf(t, "%d", jBpm());
    jText(d, jfNum, jDrag == i ? RGB(0xFF, 0xC8, 0x3C) : RGB(0x90, 0x90, 0x8C), &lab, on ? t : "-", DT_CENTER | DT_VCENTER);
  }
  if (jJup) {
    RECT u = jSec[0]; u.left = jArpB[0].left; u.right = jArpB[0].right;
    u.top = jArpB[0].top - 22; u.bottom = u.top + 12; jText(d, jfSub, RGB(0xC8, 0xC8, 0xC4), &u, "MODE", DT_CENTER | DT_VCENTER);
    u.top = jArpR[0].top - 22; u.bottom = u.top + 12; jText(d, jfSub, RGB(0xC8, 0xC8, 0xC4), &u, "RANGE", DT_CENTER | DT_VCENTER);
    for (i = 0; i < 4; i++) jBtn(d, &jArpB[i], JARP[i], jArp == i + 1, 0, RGB(0xD8, 0x35, 0x2A));
    for (i = 0; i < 4; i++) { sprintf(t, "%d", i + 1); jBtn(d, &jArpR[i], t, jArpRange == i + 1, 0, RGB(0xF0, 0x7A, 0x1E)); }
    jBtn(d, &jHoldB, "HOLD", jHold, 0, RGB(0xE8, 0xE6, 0xDC));
    u = jSec[3]; u.top = jWave[0].top - 22; u.bottom = u.top + 12; jText(d, jfSub, RGB(0xC8, 0xC8, 0xC4), &u, "WAVEFORM", DT_CENTER | DT_VCENTER);
    for (i = 0; i < 6; i++) { int pi = jProgIdx(JWAVE[i]); jBtn(d, &jWave[i], JPWAVE[i], pi >= 0 && pi == kItem, pi < 0, RGB(0xF0, 0x7A, 0x1E)); }
    u = jSec[4]; u.top = jRange[0].top - 22; u.bottom = u.top + 12; jText(d, jfSub, RGB(0xC8, 0xC8, 0xC4), &u, "RANGE", DT_CENTER | DT_VCENTER);
    for (i = 0; i < 3; i++) jBtn(d, &jRange[i], i == 0 ? "16'" : i == 1 ? "8'" : "4'", octave == 3 + i, 0, RGB(0xF2, 0xC4, 0x1C));
    return;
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
  if (jS[i].key >= 0) { if (kItem < 0) return; setWant(jS[i].key, v);
    if (jS[i].key2 >= 0) { makeView(); if (!jGate()) setWant(jS[i].key2, v); }
    if (jS[i].cc >= 0) { int c = v * 127 / (hi > 0 ? hi : 1); if (jCC[jS[i].cc] != c) { jCC[jS[i].cc] = c; m3(0xB0 | chan, jS[i].cc, c); } } }
  else if (jCC[jS[i].cc] != v) { jCC[jS[i].cc] = v; if (jS[i].cc < 128) m3(0xB0 | chan, jS[i].cc, v); }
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
  int i; if (kItem < 0 || kWait()) return;
  for (i = 0; i < (int)(sizeof K / sizeof K[0]); i++) setWant(K[i][0], K[i][1]);
  jVcaOf[kItem] = 1; jCC[20] = 8; m3(0xB0 | chan, 20, 8); jCC[22] = 24; m3(0xB0 | chan, 22, 24); jCC[23] = 0; m3(0xB0 | chan, 23, 0); jCC[24] = 49; m3(0xB0 | chan, 24, 49);
  jChorus(1);
  setStatus("MAKE JUNO: filter, one envelope for filter and loudness, a little drift and detune, chorus I. Nothing is saved to disk.");
}
static void jMakeJupiter(void) {                                /* a Jupiter-ish brass start: its own filter and loudness envelopes, wide FINE */
  static const int K[][2] = {{0, 48}, {1, 14}, {2, 12}, {3, 34}, {8, 4}, {9, 62}, {10, 38}, {11, 34}, {4, 2}, {5, 70}, {6, 80}, {7, 36},
                             {12, 45}, {13, 0}, {14, 0}, {16, 85}};
  int i; if (kItem < 0 || kWait()) return;
  for (i = 0; i < (int)(sizeof K / sizeof K[0]); i++) setWant(K[i][0], K[i][1]);
  jVcaOf[kItem] = 1; jCC[20] = 10; m3(0xB0 | chan, 20, 10); jCC[22] = 34; m3(0xB0 | chan, 22, 34); jCC[23] = 0; m3(0xB0 | chan, 23, 0); jCC[24] = 57; m3(0xB0 | chan, 24, 57);
  setStatus("MAKE JUPITER: filter envelope (ENV-1) and loudness envelope (ENV-2) of their own, wide FINE, a little drift. Nothing is saved to disk.");
}
/* the arpeggiator: its own thread, 4 steps a beat, gate half a step; plays the notes held (or latched by HOLD) over RANGE octaves */
static volatile int arpUp = 0;
static int arpCount(void) { int n, c = 0; for (n = 0; n < 128; n++) c += arpSet[n]; return c; }
static DWORD WINAPI arpThread(LPVOID u) {
  int cur = -1, idx = 0, dir = 1; DWORD next = timeGetTime(), offAt = 0; (void)u;
  for (;;) {
    DWORD t = timeGetTime(); int run = jJup && jArp && pageNo == 11 && arpCount() > 0;
    if (cur >= 0 && (!run || (long)(t - offAt) >= 0)) { push(EV_MIDI, (uint8_t)(0x80 | chan), (uint8_t)cur, 0); cur = -1; }
    if (!run) { idx = 0; dir = 1; next = t; Sleep(3); continue; }
    if ((long)(t - next) >= 0) {
      int list[128 * 4], m = 0, o, n, step = 60000 / (jBpm() * 4);
      for (o = 0; o < jArpRange; o++) for (n = 0; n < 128; n++) if (arpSet[n] && n + 12 * o <= 127) list[m++] = n + 12 * o;
      if (m) {
        if (jArp == 4) idx = rand() % m;
        else if (jArp == 2) { if (idx >= m) idx = 0; }
        else if (jArp == 3 && m > 1) { if (idx >= m) idx = m - 1; }
        else if (idx >= m) idx = 0;
        if (cur >= 0) push(EV_MIDI, (uint8_t)(0x80 | chan), (uint8_t)cur, 0);                /* on a busy PC this thread comes late: the note before is still on */
        cur = list[jArp == 2 ? m - 1 - idx : idx];
        push(EV_MIDI, (uint8_t)(0x90 | chan), (uint8_t)cur, (uint8_t)vel);
        offAt = t + step / 2;
        if (jArp == 3 && m > 1) { if (idx + dir < 0 || idx + dir >= m) dir = -dir; idx += dir; } else if (jArp != 4) idx++;
      }
      next += step; if ((long)(t - next) > step) next = t + step;
    }
    Sleep(1);
  }
  return 0;
}
static void jArpStart(void) { if (!arpUp) { arpUp = 1; CreateThread(NULL, 0, arpThread, NULL, 0, NULL); } }
static void jShowArp(void) { int n; for (n = 0; n < 128; n++) arpMark[n] = (uint8_t)(jJup && jArp && arpSet[n]); InvalidateRect(win, &pianoR, FALSE); }
static void arpKeysOff(void) { if (!jHold) { memset(arpSet, 0, sizeof arpSet); jShowArp(); } }      /* HOLD keeps its notes on purpose */
static void jNote(int n, int on) {                              /* the JUNO page's keys: straight out, or to the arpeggiator */
  if (n < 0 || n > 127) return;
  if (!(jJup && jArp)) { note(n, on); return; }
  if (jHold) { if (on) arpSet[n] = !arpSet[n]; }
  else arpSet[n] = (uint8_t)on;
  jShowArp();
}
static void jArpMode(int m) {
  int n; keysOff();                                             /* from UP to DOWN with a key held: the arpeggio goes on */
  if (m == jArp) m = 0;                                         /* a lit mode again = arpeggiator off */
  jArp = m; if (!m) for (n = 0; n < 128; n++) arpSet[n] = 0;
  if (m) jArpStart();
  jShowArp();
  setStatus(m ? (jHold ? "ARPEGGIO: click keys to latch them (HOLD); click again to let one go." : "ARPEGGIO: hold a key (mouse or computer keys); HOLD latches the notes you click.") : "ARPEGGIO off.");
}
static int jDown(POINT pt, int right) {
  int i;
  for (i = 0; i < 2; i++) if (PtInRect(&jMode[i], pt)) { if (jJup != i) { allOff(); jJup = i; if (!i) jArpMode(0); jDrag = -1; jLast = -1; { RECT c; GetClientRect(win, &c); jLayout(c.right, c.bottom); } } return 1; }
  if (jJup) {
    for (i = 0; i < 4; i++) if (PtInRect(&jArpB[i], pt)) { jArpMode(i + 1); return 1; }
    for (i = 0; i < 4; i++) if (PtInRect(&jArpR[i], pt)) { jArpRange = i + 1; return 1; }
    if (PtInRect(&jHoldB, pt)) { int n; jHold = !jHold; if (!jHold) { for (n = 0; n < 128; n++) arpSet[n] = 0; jShowArp(); } return 1; }
    if (PtInRect(&jMake, pt)) { jMakeJupiter(); return 1; }
  }
  for (i = 0; i < jN; i++) { RECT r = jTrack[i]; r.left -= 14; r.right += 14; r.top -= 8; r.bottom += 8;
    if (PtInRect(&r, pt)) { if (right) return 1; jDrag = i; jAt(i, pt.y); return 1; } }
  for (i = 0; i < 6; i++) if (PtInRect(&jWave[i], pt)) { int pi = jProgIdx(JWAVE[i]); if (pi < 0) { setStatus("That RS program isn't in the S2000's memory (Rosetta loads them at boot)."); return 1; }
      uEnd(); SendMessageA(cbProg, CB_SETCURSEL, pi, 0); kOpen = pi; SetEvent(qWake); pickAt = GetTickCount();
      m3(0xC0 | chan, (progNo[pi] - 1) & 127, (progNo[pi] - 1) & 127);   /* MIDI program n = the S2000's number n + 1; 3 bytes a message over SCSI: the third plays as the same program change again */
      return 1; }
  for (i = 0; i < 3; i++) if (PtInRect(&jRange[i], pt)) { allOff(); octave = 3 + i; return 1; }
  if (jJup) return 0;
  if (kItem >= 0 && PtInRect(&jVca[0], pt)) { makeView(); for (i = 0; i < 4; i++) setWant(4 + i, valOf(&view, 8 + i)); if (!kWait()) jVcaOf[kItem] = 1; return 1; }
  if (kItem >= 0 && PtInRect(&jVca[1], pt)) { setWant(4, 0); setWant(5, 0); setWant(6, 99); setWant(7, 3); if (!kWait()) jVcaOf[kItem] = 2; return 1; }
  if (jJup) return 0;
  for (i = 0; i < 4; i++) if (PtInRect(&jCho[i], pt)) { jChorus(i); return 1; }
  if (PtInRect(&jMake, pt)) { jMakeJuno(); return 1; }
  return 0;
}
static int jMove(POINT pt) { if (jDrag < 0) return 0; jAt(jDrag, pt.y); return 1; }
static void jUp(void) { jDrag = -1; }
static int jWheel(POINT pt, int s) {
  int i;
  for (i = 0; i < jN; i++) { RECT r = jTrack[i]; r.left -= 14; r.right += 14; r.top -= 8; r.bottom += 8;
    if (PtInRect(&r, pt)) { makeView(); jSetSlider(i, ((jS[i].key >= 0 && kItem < 0) ? 0 : jVal(&view, i)) + s); return 1; } }
  return 0;
}
