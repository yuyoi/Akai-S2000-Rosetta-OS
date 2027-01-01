/* Rosetta PC: the ANALOG and SPACE pages, as the colour panel has them (s2000_panel/analog.h, space.h), drawn by the app.
   Included once by rosetta_pc.c, after its KNOBS page: it uses that page's SysEx, sound and change queue. */

/* ================================ ANALOG ================================ */
/* knobs: h = program byte, k = keygroup byte; lowest, highest (below 0 = a signed byte) */
typedef struct { const char* lab; char where; int off, lo, hi; } AKn;
static const AKn AP[24] = {
  {"TUNE", 'h', 0x42, -50, 50}, {"CUTOFF", 'k', 7, 0, 99}, {"RESO", 'k', 0x95, 0, 15}, {"KEY TRK", 'k', 8, -24, 24},
  {"LEVEL", 'h', 0x19, 0, 99}, {"VELO", 'h', 0x1A, -50, 50}, {"PAN", 'h', 0x18, -50, 50},
  {"A", 'k', 12, 0, 99}, {"D", 'k', 13, 0, 99}, {"S", 'k', 14, 0, 99}, {"R", 'k', 15, 0, 99},
  {"A", 'k', 20, 0, 99}, {"D", 'k', 21, 0, 99}, {"S", 'k', 22, 0, 99}, {"R", 'k', 23, 0, 99},
  {"WAVE", 'h', 0x61, 0, 3}, {"RATE", 'h', 0x21, 0, 99}, {"DEPTH", 'h', 0x22, 0, 99}, {"DELAY", 'h', 0x23, 0, 99}, {"WHEEL", 'h', 0x24, 0, 99},
  {"WAVE", 'h', 0x62, 0, 3}, {"RATE", 'h', 0x1D, 0, 99}, {"DEPTH", 'h', 0x1E, 0, 99}, {"DELAY", 'h', 0x1F, 0, 99}};
/* the 14 inputs = the S2000's routes: label, source byte (-1 = always LFO 1), amount in the program (h) or each keygroup (k) */
typedef struct { const char* lab; int src; char where; int amt; } AIn;
static const AIn AI[14] = {
  {"VIB", -1, 'k', 0x96}, {"PITCH", 0x57, 'k', 0x9A}, {"CV 1", 0x54, 'k', 0x97}, {"CV 2", 0x55, 'k', 0x98}, {"CV 3", 0x56, 'k', 0x99},
  {"AM 1", 0x4F, 'h', 0x5C}, {"AM 2", 0x50, 'h', 0x5D}, {"AM 3", 0x58, 'k', 0x9B}, {"PAN 1", 0x4C, 'h', 0x59}, {"PAN 2", 0x4D, 'h', 0x5A}, {"PAN 3", 0x4E, 'h', 0x5B},
  {"RATE", 0x51, 'h', 0x5E}, {"DEPTH", 0x52, 'h', 0x5F}, {"DELAY", 0x53, 'h', 0x60}};
/* the outputs = the S2000's sources, by its own numbers */
static const char* OUTN[15] = {"", "WHEEL", "BEND", "AFTER", "EXT", "VELO", "KEY", "LFO 1", "LFO 2", "ENV 1", "ENV 2", "-WHEEL", "-BEND", "-EXT", "ENV 3"};
static const COLORREF OCOL[15] = {0, RGB(0x1f, 0xb3, 0xc4), RGB(0xe0, 0x68, 0x2a), RGB(0x6b, 0x7d, 0x21), RGB(0x8a, 0x5a, 0x3c), RGB(0x9b, 0x4f, 0xd6),
  RGB(0xd9, 0x46, 0x8f), RGB(0xe8, 0x32, 0x3c), RGB(0xf2, 0xa4, 0x1c), RGB(0x2f, 0x7d, 0xe1), RGB(0x27, 0xa6, 0x5a), RGB(0x3c, 0x4b, 0xb8),
  RGB(0xc4, 0x3a, 0x2f), RGB(0x55, 0x5a, 0x60), RGB(0x2a, 0xa1, 0x98)};
static const char* WAVES[4] = {"TRI", "SAW", "SQR", "RND"};

static int s8(int v) { return v > 127 ? v - 256 : v; }
static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static int fk(void) { return kgSel < 0 ? 0 : kgSel; }
static int apv(const Snd* s, int j) { const AKn* p = &AP[j]; int v = p->where == 'h' ? s->h[p->off] : s->k[fk()][p->off]; return p->lo < 0 ? s8(v) : v; }
static int aSrcOf(const Snd* s, int i) { return AI[i].src < 0 ? 7 : s->h[AI[i].src]; }
static int aAmtOf(const Snd* s, int i) { return s8(AI[i].where == 'h' ? s->h[AI[i].amt] : s->k[fk()][AI[i].amt]); }
static int aPlugged(const Snd* s, int i) { return AI[i].src < 0 ? aAmtOf(s, i) != 0 : s->h[AI[i].src] != 0; }

/* a knob moves every chosen keygroup by the same step, so a kit keeps its differences: w counts on past the ends, the S2000 gets what fits */
static void kStep(Out* o, Snd* s, int item, int at, int v, int lo, int hi, int kg) {
  int first = kg < 0 ? 0 : kg, last = kg < 0 ? s->nk - 1 : kg, i = WAT(at), d = v - s->w[first][i], k;
  for (k = first; k <= last; k++) { s->w[k][i] = (short)(s->w[k][i] + d); setK(o, s, item, k, at, clampi(s->w[k][i], lo, hi) & 255); }
}
static void changeKey(Out* o, Snd* s, int item, int key, int v, int kg) {
  if (key < NF) { change(o, s, item, key, v, kg); return; }
  if (key < 44) { const AKn* p = &AP[key - 20]; if (p->where == 'h') setH(o, s, item, p->off, clampi(v, p->lo, p->hi) & 255); else kStep(o, s, item, p->off, v, p->lo, p->hi, kg); return; }
  if (key < 58) { const AIn* a = &AI[key - 44]; if (a->where == 'h') setH(o, s, item, a->amt, clampi(v, -50, 50) & 255); else kStep(o, s, item, a->amt, v, -50, 50, kg); return; }
  { const AIn* a = &AI[key - 58]; int k; if (a->src < 0) return;
    setH(o, s, item, a->src, v);
    if (v == 10) for (k = 0; k < s->nk; k++)             /* ENV 2 out of an S1000 load is flat: give it its peak, where it is */
      if (!s->k[k][0x9C] && !s->k[k][0x9E]) { setK(o, s, item, k, 0x9C, 99); setK(o, s, item, k, 0x9E, 99); }
  }
}
/* what the page shows: the sound as the window wants it, also what is still on its way */
static Snd view; static Out vtmp;
static void makeView(void) { EnterCriticalSection(&cs); view = goal; LeaveCriticalSection(&cs); }
static int curVal(int k) { makeView(); return k < 20 ? valOf(&view, k) : k < 44 ? apv(&view, k - 20) : k < 58 ? aAmtOf(&view, k - 44) : aSrcOf(&view, k - 58); }
/* UNDO (OG): what one drag, one click or one go of the wheel changes is one step: the bytes that were there before, in every keygroup it
   touched (and which VCA button JUNO had). Per program: a pick elsewhere drops the rest. */
#define UNDO_N 400
#define UBYTES 24000
static struct { int n, item, nk; uint8_t vca; } uStk[UNDO_N]; static int uN = 0, uL = 0;
static struct { uint8_t kg, at, b; short w; } uLog[UBYTES];       /* the steps' bytes, one step after the other; kg 255 = the program's own byte */
static Snd uWas; static int uOpen = 0, uItem = -1, uWheel = 0, uKey = -1; static DWORD uAt = 0; static uint8_t uVca;      /* the step that is being made: how it was before */
static uint8_t jVcaOf[128];                                       /* JUNO's VCA button of each program: 0 = not known yet, 1 = ENV, 2 = GATE */
static void uByte(int kg, int at, int b, int w) { uLog[uL].kg = (uint8_t)kg; uLog[uL].at = (uint8_t)at; uLog[uL].b = (uint8_t)b; uLog[uL++].w = (short)w; }
static void uEnd(void) {                                          /* the step is done: keep what it changed */
  int k, j, at, n, i;
  if (!uOpen) return;
  uOpen = 0; if (kItem < 0 || uItem != kItem || uWas.nk != goal.nk) return;
  while (uN && (uN == UNDO_N || uL > UBYTES - 75 - 28 * uWas.nk)) {       /* full: the oldest step goes */
    n = uStk[0].n; uL -= n; memmove(uLog, uLog + n, sizeof uLog[0] * (size_t)uL); uN--; memmove(uStk, uStk + 1, sizeof uStk[0] * (size_t)uN);
  }
  EnterCriticalSection(&cs); n = uL;
  for (at = 0x18; at < 0x18 + 75; at++) if (uWas.h[at] != goal.h[at]) uByte(255, at, uWas.h[at], 0);
  for (k = 0; k < uWas.nk; k++) for (j = 0; j < 2; j++) for (at = KR[j][0]; at < KR[j][0] + KR[j][1]; at++) {
    i = WAT(at); if (uWas.k[k][at] != goal.k[k][at] || uWas.w[k][i] != goal.w[k][i]) uByte(k, at, uWas.k[k][at], uWas.w[k][i]); }
  LeaveCriticalSection(&cs);
  if (uL == n) return;
  uStk[uN].n = uL - n; uStk[uN].item = uItem; uStk[uN].nk = uWas.nk; uStk[uN++].vca = uVca;
}
/* every change on KNOBS, ANALOG, MODS and JUNO comes through here. The mouse button going down or up ends a step, the wheel's ends with the next knob or a pause */
static void setWant(int key, int v) {
  if (kItem < 0 || kWait() || (key < 58 && v == curVal(key))) return;
  if (uWheel == 1) { if (key != uKey || GetTickCount() - uAt > 800) uEnd(); uKey = key; uWheel = 2; }
  if (uWheel) uAt = GetTickCount();
  EnterCriticalSection(&cs);
  if (!uOpen) { uWas = goal; uItem = kItem; uVca = jVcaOf[kItem]; uOpen = 1; }
  vtmp.n = vtmp.msgs = 0; changeKey(&vtmp, &goal, 0, key, v, kgSel);
  LeaveCriticalSection(&cs); kTurned = 1;
  InterlockedIncrement(&kWish); SetEvent(qWake);
}
static const char* undoLast(void) {                               /* -> what the status line says */
  static char say[80]; int lo = 255, hi = -1, n;
  uEnd();
  if (kWait()) return "Reading the sound: try again in a moment.";
  while (uN && (kItem < 0 || uStk[uN - 1].item != kItem || uStk[uN - 1].nk != goal.nk)) uL -= uStk[--uN].n;
  if (!uN) return "Nothing to undo on this program.";
  EnterCriticalSection(&cs);
  for (n = uStk[--uN].n; n; n--) { int kg = uLog[--uL].kg, at = uLog[uL].at;
    if (kg == 255) { goal.h[at] = uLog[uL].b; continue; }
    goal.k[kg][at] = uLog[uL].b; goal.w[kg][WAT(at)] = uLog[uL].w; if (kg < lo) lo = kg; if (kg > hi) hi = kg; }
  strcpy(say, "Undone: the last change."); if (lo == hi && lo != fk()) sprintf(say, "Undone: the last change, in keygroup %d.", lo + 1);      /* the page shows another one */
  kSay = say; LeaveCriticalSection(&cs);
  jVcaOf[kItem] = uStk[uN].vca;
  InterlockedIncrement(&kWish); SetEvent(qWake); return say;
}

typedef struct { const char* t; const char* sub; int nk, k[5], ni, in[3], no, out[10]; int w; } AMod;
static const AMod AMD[9] = {
  {"VCO", "PITCH", 1, {0}, 2, {0, 1}, 0, {0}, 80}, {"VCF", "FILTER", 3, {1, 2, 3}, 3, {2, 3, 4}, 0, {0}, 150},
  {"VCA", "VOLUME", 2, {4, 5}, 3, {5, 6, 7}, 0, {0}, 125}, {"PAN", "STEREO", 1, {6}, 3, {8, 9, 10}, 0, {0}, 105},
  {"ENV 1", "VOLUME", 4, {7, 8, 9, 10}, 0, {0}, 1, {9}, 95}, {"ENV 2", "FILTER", 4, {11, 12, 13, 14}, 0, {0}, 1, {10}, 95},
  {"LFO 1", "VIBRATO", 5, {15, 16, 17, 18, 19}, 3, {11, 12, 13}, 1, {7}, 160}, {"LFO 2", "", 4, {20, 21, 22, 23}, 0, {0}, 1, {8}, 125},
  {"CONTROL", "", 0, {0}, 0, {0}, 10, {5, 6, 1, 2, 3, 4, 11, 12, 13, 14}, 190}};
static RECT aModR[9]; static POINT aKnP[24], aInP[14], aAmtP[14], aOutP[15]; static int aKr[24], aPlate = 52;
static int aDragKey = -1, aDragY = 0; static double aAcc = 0;
static int cDrag = 0, cSrc = 0, cFrom = -1, cAmt = 0, cMoved = 0; static POINT cAt, cStart;

static void aLayout(int w, int h) {
  int areaT = 44 + 46, areaB = pianoR.top - 10, rowH = (areaB - areaT - 8) / 2, m, x, row;
  for (row = 0; row < 2; row++) {
    int a = row ? 4 : 0, b = row ? 9 : 4, sum = 0, avail = w - 48 - (b - a - 1) * 8, y = areaT + row * (rowH + 8);
    for (m = a; m < b; m++) sum += AMD[m].w;
    for (m = a, x = 24; m < b; m++) {
      int mw = avail * AMD[m].w / sum, j, n; const AMod* d = &AMD[m]; RECT* r = &aModR[m];
      SetRect(r, x, y, x + mw, y + rowH); x += mw + 8;
      for (j = 0; j < d->nk; j++) { aKr[d->k[j]] = clampi(mw / (2 * d->nk) - 10, 11, 19); aKnP[d->k[j]].x = r->left + (2 * j + 1) * mw / (2 * d->nk); aKnP[d->k[j]].y = r->top + 26 + rowH * 20 / 100; }
      if (m == 8) { aPlate = clampi(mw / 5 - 4, 30, 52); for (j = 0; j < 10; j++) { aOutP[d->out[j]].x = r->left + (2 * (j % 5) + 1) * mw / 10; aOutP[d->out[j]].y = r->top + 40 + (j / 5) * (rowH - 70) * 6 / 10 + 10; } continue; }
      n = d->ni + d->no;
      for (j = 0; j < d->ni; j++) { POINT* p = &aInP[d->in[j]]; p->x = r->left + (2 * j + 1) * mw / (2 * n); p->y = r->top + rowH * 58 / 100; aAmtP[d->in[j]].x = p->x; aAmtP[d->in[j]].y = p->y + 40; }
      for (j = 0; j < d->no; j++) { POINT* p = &aOutP[d->out[j]]; p->x = r->left + (2 * (d->ni + j) + 1) * mw / (2 * n); p->y = r->top + rowH * 58 / 100; }
    }
  }
  (void)h;
}
static void ring(HDC d, int cx, int cy, int r, COLORREF line, COLORREF fill, int pw) {
  HPEN p = CreatePen(PS_SOLID, pw, line), op = (HPEN)SelectObject(d, p); HBRUSH b = CreateSolidBrush(fill), obr = (HBRUSH)SelectObject(d, b);
  Ellipse(d, cx - r, cy - r, cx + r + 1, cy + r + 1); SelectObject(d, op); SelectObject(d, obr); DeleteObject(p); DeleteObject(b);
}
static void lineC(HDC d, int x1, int y1, int x2, int y2, COLORREF c, int pw) { HPEN p = CreatePen(PS_SOLID, pw, c), op = (HPEN)SelectObject(d, p); MoveToEx(d, x1, y1, NULL); LineTo(d, x2, y2); SelectObject(d, op); DeleteObject(p); }
static void textAt(HDC d, int cx, int y, const char* t, COLORREF c, HFONT f) { RECT r; SetRect(&r, cx - 60, y, cx + 60, y + 14); SetTextColor(d, c); SelectObject(d, f); SetBkMode(d, TRANSPARENT); DrawTextA(d, t, -1, &r, DT_CENTER | DT_TOP | DT_SINGLELINE); }
static void textOn(HDC d, int cx, int y, const char* t, COLORREF c, HFONT f) {
  RECT r; SIZE z; SelectObject(d, f); GetTextExtentPoint32A(d, t, (int)strlen(t), &z);
  SetRect(&r, cx - z.cx / 2 - 2, y, cx + z.cx / 2 + 3, y + z.cy); fillR(d, &r, RGB(0xF4, 0xF3, 0xEE)); textAt(d, cx, y, t, c, f);
}
static void xpKnob(HDC d, int cx, int cy, int r, double f, int hot) {
  int i; double a;
  for (i = 0; i <= 10; i++) { a = (i * 28 - 140) * 3.14159265 / 180; lineC(d, cx + (int)(sin(a) * (r + 3)), cy - (int)(cos(a) * (r + 3)), cx + (int)(sin(a) * (r + (i % 5 ? 6 : 8))), cy - (int)(cos(a) * (r + (i % 5 ? 6 : 8))), RGB(0x80, 0x80, 0x80), 1); }
  ring(d, cx, cy, r, hot ? RGB(0xE5, 0x97, 0x00) : RGB(0x7F, 0x9D, 0xB9), RGB(0xF4, 0xF3, 0xEE), hot ? 2 : 1);
  ring(d, cx, cy, r * 6 / 10, RGB(0xC9, 0xC7, 0xBA), RGB(0xFF, 0xFF, 0xFF), 1);
  a = (f * 280 - 140) * 3.14159265 / 180;
  lineC(d, cx + (int)(sin(a) * r * 0.25), cy - (int)(cos(a) * r * 0.25), cx + (int)(sin(a) * (r - 3)), cy - (int)(cos(a) * (r - 3)), RGB(0x00, 0x3C, 0x74), 3);
}
static void jack(HDC d, int cx, int cy) { ring(d, cx, cy, 11, RGB(0x55, 0x55, 0x55), RGB(0xD4, 0xD0, 0xC8), 1); ring(d, cx, cy, 5, RGB(0, 0, 0), RGB(0x10, 0x10, 0x10), 1); }
/* a cable hangs from the output to the input, with slack that grows with the distance across */
static void cable(HDC d, POINT a, POINT b, COLORREF c, int faint, int hgt) {
  POINT p[4]; int y = (a.y > b.y ? a.y : b.y) + 20 + abs(b.x - a.x) * 3 / 20; HPEN pe, op;
  if (y > hgt) y = hgt;
  p[0] = a; p[1].x = a.x + (b.x - a.x) / 3; p[1].y = y; p[2].x = b.x - (b.x - a.x) / 3; p[2].y = y; p[3] = b;
  if (!faint) { pe = CreatePen(PS_SOLID, 8, RGB(0x40, 0x40, 0x40)); op = (HPEN)SelectObject(d, pe); PolyBezier(d, p, 4); SelectObject(d, op); DeleteObject(pe); }
  pe = CreatePen(PS_SOLID, faint ? 2 : 5, c); op = (HPEN)SelectObject(d, pe); PolyBezier(d, p, 4); SelectObject(d, op); DeleteObject(pe);
  ring(d, a.x, a.y, 7, RGB(0x20, 0x20, 0x20), c, 1); ring(d, b.x, b.y, 7, RGB(0x20, 0x20, 0x20), c, 1);
}
static void aDraw(HDC d, int w, int h) {
  int m, j, ok; char t[16];
  makeView(); ok = kItem >= 0;
  for (m = 0; m < 9; m++) {
    const AMod* md = &AMD[m]; RECT r = aModR[m];
    xpGroup(d, &r, md->t);
    if (md->sub[0]) { RECT s = r; s.top += 1; s.right -= 8; s.bottom = s.top + 14; SelectObject(d, fUi); SetTextColor(d, RGB(0x80, 0x80, 0x80)); DrawTextA(d, md->sub, -1, &s, DT_RIGHT | DT_SINGLELINE); }
    if (m == 8 || md->no) {                               /* outputs sit on a dark plate */
      for (j = 0; j < md->no; j++) { POINT p = aOutP[md->out[j]]; RECT pl; SetRect(&pl, p.x - aPlate / 2, p.y - 15, p.x + aPlate / 2, p.y + 30);
        rrect(d, &pl, RGB(0x3A, 0x3A, 0x3A), RGB(0x55, 0x55, 0x58), 6); jack(d, p.x, p.y); textAt(d, p.x, p.y + 14, OUTN[md->out[j]], RGB(0xFF, 0xFF, 0xFF), fUi); }
    }
    for (j = 0; j < md->ni; j++) { int i = md->in[j]; POINT p = aInP[i]; jack(d, p.x, p.y); textAt(d, p.x, p.y + 13, AI[i].lab, RGB(0, 0, 0), fUiB); }
  }
  if (ok) for (j = 0; j < 14; j++) {
    if (cDrag && cFrom == j) continue;
    if (!aPlugged(&view, j)) continue;
    { int s = aSrcOf(&view, j); if (s >= 1 && s <= 14) cable(d, aOutP[s], aInP[j], OCOL[s], !aAmtOf(&view, j), pianoR.top + 6); }
  }
  /* knobs after the cables (Looney 12-27: "patch cables get in the way"): a cable runs under a knob, never over it or its number */
  for (m = 0; m < 9; m++) {
    const AMod* md = &AMD[m];
    for (j = 0; j < md->ni; j++) { int i = md->in[j]; textOn(d, aInP[i].x, aInP[i].y + 13, AI[i].lab, RGB(0, 0, 0), fUiB); }
    for (j = 0; j < md->nk; j++) {
      int k = md->k[j], v = ok ? apv(&view, k) : AP[k].lo, hot = aDragKey == 20 + k; POINT p = aKnP[k];
      textOn(d, p.x, p.y - aKr[k] - 22, AP[k].lab, RGB(0, 0, 0), fUiB);
      xpKnob(d, p.x, p.y, aKr[k], (double)(v - AP[k].lo) / (AP[k].hi - AP[k].lo), hot);
      if (ok) { if (AP[k].hi == 3 && AP[k].lo == 0) strcpy(t, WAVES[v & 3]); else sprintf(t, AP[k].lo < 0 && v > 0 ? "+%d" : "%d", v);
        textOn(d, p.x, p.y + aKr[k] + 6, t, v != apv(&was, k) ? RGB(0xD0, 0x10, 0x10) : RGB(0x30, 0x30, 0x30), fUi); }
    }
    for (j = 0; j < md->ni; j++) {
      int i = md->in[j], v = ok ? aAmtOf(&view, i) : 0; POINT q = aAmtP[i];
      xpKnob(d, q.x, q.y, 10, (v + 50) / 100.0, aDragKey == 44 + i);
      sprintf(t, v > 0 ? "+%d" : "%d", v); textOn(d, q.x, q.y + 13, ok ? t : "AMT", RGB(0x30, 0x30, 0x30), fUi);
    }
  }
  if (cDrag && cMoved) cable(d, aOutP[cSrc], cAt, OCOL[cSrc], 0, pianoR.top + 6);
  (void)w; (void)h;
}
static int nearP(POINT a, POINT b, int r) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) <= r * r; }
static int aInAt(POINT pt) { int i; for (i = 0; i < 14; i++) if (nearP(pt, aInP[i], 15)) return i; return -1; }
static void aPatch(int i, int s, int given, int a) {        /* given: the cable comes from another input and brings its amount a */
  if (AI[i].src < 0 && s != 7) { setStatus("VIB only takes LFO 1."); return; }
  makeView();
  if (AI[i].src >= 0) setWant(58 + i, s);
  if (given || !aAmtOf(&view, i)) setWant(44 + i, given ? a : 25);
  setStatus("You hear it on the next note. Nothing is saved to disk.");
}
static void aUnplug(int i) { if (AI[i].src < 0) setWant(44 + i, 0); else setWant(58 + i, 0); }
static int aKeyVal(int key) { makeView(); return key < 44 ? apv(&view, key - 20) : aAmtOf(&view, key - 44); }
static void aKeyLim(int key, int* lo, int* hi) { if (key < 44) { *lo = AP[key - 20].lo; *hi = AP[key - 20].hi; } else { *lo = -50; *hi = 50; } }
static int aKeyAt(POINT pt) {
  int i; for (i = 0; i < 24; i++) if (nearP(pt, aKnP[i], aKr[i] + 5)) return 20 + i;
  for (i = 0; i < 14; i++) if (nearP(pt, aAmtP[i], 13)) return 44 + i;
  return -1;
}
static int aDown(POINT pt) {                              /* 1 = it was ours */
  int k, i;
  if (kItem < 0) return 0;
  if ((k = aKeyAt(pt)) >= 0) { aDragKey = k; aDragY = pt.y; aAcc = 0; return 1; }
  makeView();
  if ((i = aInAt(pt)) >= 0) { if (aPlugged(&view, i)) { cDrag = 1; cSrc = aSrcOf(&view, i); cFrom = i; cAmt = aAmtOf(&view, i); cMoved = 0; cAt = cStart = pt; } return 1; }
  for (i = 1; i <= 14; i++) if (nearP(pt, aOutP[i], 15)) { cDrag = 1; cSrc = i; cFrom = -1; cMoved = 0; cAt = cStart = pt; return 1; }
  return 0;
}
static void aMove(POINT pt) {
  if (aDragKey >= 0) { int lo, hi, n; aKeyLim(aDragKey, &lo, &hi); aAcc += (double)(aDragY - pt.y) * (hi - lo) / 170; aDragY = pt.y; n = (int)aAcc;
    if (n) { aAcc -= n; setWant(aDragKey, clampi(aKeyVal(aDragKey) + n, lo, hi)); } }
  if (cDrag) { cAt = pt; if (!nearP(pt, cStart, 8)) cMoved = 1; }
}
static void aUp(POINT pt) {
  aDragKey = -1;
  if (cDrag) {
    int j = aInAt(pt); cDrag = 0;
    if (!cMoved) { if (cFrom >= 0) aUnplug(cFrom); return; }
    if (cFrom >= 0) { if (j == cFrom) return; if (j >= 0 && (AI[j].src >= 0 || cSrc == 7)) { aUnplug(cFrom); aPatch(j, cSrc, 1, cAmt); } else aUnplug(cFrom); }
    else if (j >= 0) aPatch(j, cSrc, 0, 0);
  }
}
static int aWheel(POINT pt, int s) { int k = aKeyAt(pt), lo, hi; if (k < 0 || kItem < 0) return 0; aKeyLim(k, &lo, &hi); setWant(k, clampi(aKeyVal(k) + s, lo, hi)); return 1; }

/* ================================ SPACE ================================ */
/* You in the middle, animals around you. Each call is a note, and right before it CC 10 (pan) on that channel: the stock S2000
   sets a voice's left/right at its note-on. Distance = velocity. The things that move hold their notes, glide the live pan, get
   quieter with CC 7 and bend as they pass (Doppler). The simple version of the panel's /space: no places, no scenes. */
typedef struct { const char* name; int mover, note; double vel; int every, notes[4], nn, dur; COLORREF col; } Kind;
static const Kind KD[8] = {
  {"CRICKET", 0, 100, .7, 1100, {0}, 0, 0, RGB(0x2e, 0xa0, 0x43)}, {"FROG", 0, 45, .9, 2600, {0}, 0, 0, RGB(0x6b, 0x9e, 0x1f)},
  {"OWL", 0, 67, .8, 7000, {0}, 0, 0, RGB(0x8a, 0x5a, 0x3c)}, {"BIRD", 0, 91, .75, 3400, {0}, 0, 0, RGB(0x1f, 0x8f, 0xd6)},
  {"DRIP", 0, 86, .75, 1500, {0}, 0, 0, RGB(0x2b, 0xb3, 0xc4)},
  {"CAR", 1, 0, .85, 0, {36, 43}, 2, 4, RGB(0xd0, 0x30, 0x30)}, {"TRAIN", 1, 0, .9, 0, {31, 38, 43}, 3, 9, RGB(0x50, 0x50, 0x58)},
  {"PLANE", 1, 0, .8, 0, {40, 47, 52, 59}, 4, 10, RGB(0x9b, 0x4f, 0xd6)}};
typedef struct { int kind; double x, y, next, t0, pth[3][3], ld, lt, dop; int on, sp, sv, sb, held[4]; } Thing;
#define NTH 24
static Thing TH[NTH]; static int nTh = 0, playing = 0, pickKind = -1, spDrag = -1, moverCh = 1;
static CRITICAL_SECTION spCs;
typedef struct { double t; uint8_t a, b, c; } SpEv;
static SpEv spq[1024]; static int nSpq = 0, spVoices = 0, spPan = -1;      /* spPan: the channel whose pan the animals moved */
static unsigned spUsed = 0;                               /* the channels that the movers used, a bit each, and the animals' (<< 16) */
static RECT spCircle, spBtn[8], spPlay, spQuiet, spMch; static int spCx, spCy, spR;
static double rnd(void) { return rand() / (RAND_MAX + 1.0); }
static void spAt(double t, uint8_t a, uint8_t b, uint8_t c) { if (nSpq < 1024) { spq[nSpq].t = t; spq[nSpq].a = a; spq[nSpq].b = b; spq[nSpq].c = c; nSpq++; } }
static void flyPath(Thing* a, double now_) {             /* through where it stands, at a random angle, 1.6 out to 1.6 out, then a pause */
  double th = rnd() * 3.14159265, ux = cos(th), uy = sin(th), pu = a->x * ux + a->y * uy, q = sqrt(pu * pu - (a->x * a->x + a->y * a->y) + 2.56),
         t1 = -pu - q, t2 = -pu + q, dur = KD[a->kind].dur * 1000.0;
  a->pth[0][0] = 0; a->pth[0][1] = a->x + t1 * ux; a->pth[0][2] = a->y + t1 * uy;
  a->pth[1][0] = dur; a->pth[1][1] = a->x + t2 * ux; a->pth[1][2] = a->y + t2 * uy;
  a->pth[2][0] = dur * 1.6 + 1500; a->pth[2][1] = a->pth[1][1]; a->pth[2][2] = a->pth[1][2];
  a->t0 = now_;
}
static void thingAt(const Thing* a, double t, double* x, double* y) {
  double L, u, k; int i;
  if (!KD[a->kind].mover) { *x = a->x; *y = a->y; return; }
  L = a->pth[2][0]; u = fmod(t - a->t0, L); if (u < 0) u += L;
  i = u < a->pth[1][0] ? 1 : 2;
  k = a->pth[i][0] > a->pth[i - 1][0] ? (u - a->pth[i - 1][0]) / (a->pth[i][0] - a->pth[i - 1][0]) : 0;
  *x = a->pth[i - 1][1] + (a->pth[i][1] - a->pth[i - 1][1]) * k; *y = a->pth[i - 1][2] + (a->pth[i][2] - a->pth[i - 1][2]) * k;
}
static void call(Thing* a, double now_) {                 /* one call: notes [ms from now, step, velocity 0-1, length ms] */
  double n[24][4]; int c = 0, i, ch = chan & 15; const Kind* k = &KD[a->kind]; double d, pan, x = a->x, y = a->y;
  switch (a->kind) {
    case 0: { int m = 3 + (int)(rnd() * 3); for (i = 0; i < m; i++) { n[c][0] = i * 55; n[c][1] = 0; n[c][2] = 1 - i * .08; n[c][3] = 28; c++; } break; }
    case 1: for (i = 0; i < 4; i++) { n[c][0] = i * 42; n[c][1] = 0; n[c][2] = .9; n[c][3] = 22; c++; }
            if (rnd() < .5) for (i = 0; i < 3; i++) { n[c][0] = 380 + i * 42; n[c][1] = -2; n[c][2] = .8; n[c][3] = 22; c++; }
            break;
    case 2: n[0][0] = 0; n[0][1] = 0; n[0][2] = .9; n[0][3] = 420; n[1][0] = 900; n[1][1] = -1; n[1][2] = .7; n[1][3] = 170; n[2][0] = 1150; n[2][1] = -1; n[2][2] = .75; n[2][3] = 260; c = 3; break;
    case 3: { static const int sc[7] = {0, 2, 4, 7, 9, 12, 14}; int m = 3 + (int)(rnd() * 6); double t = 0;
              for (i = 0; i < m; i++) { double dd = 45 + rnd() * 50; n[c][0] = t; n[c][1] = sc[(int)(rnd() * 7)]; n[c][2] = .7 + rnd() * .3; n[c][3] = dd * .8; c++; t += dd; } break; }
    default: n[0][0] = 0; n[0][1] = (int)(rnd() * 12) - 6; n[0][2] = .6 + rnd() * .4; n[0][3] = 40; c = 1; break;
  }
  d = sqrt(x * x + y * y); if (d > 1) d = 1;
  pan = 64 + 63 * x; if (pan < 0) pan = 0; if (pan > 127) pan = 127;
  for (i = 0; i < c; i++) {
    int vel = (int)(120 * n[i][2] * k->vel * (1 - .5 * d) * (y > 0 ? 1 - .2 * y : 1)), note = k->note + (int)n[i][1];
    vel = clampi(vel, 1, 127); note = clampi(note, 0, 127);
    spAt(now_ + n[i][0], (uint8_t)(0xB0 | ch), 10, (uint8_t)pan); spAt(now_ + n[i][0], (uint8_t)(0x90 | ch), (uint8_t)note, (uint8_t)vel);
    spAt(now_ + n[i][0] + n[i][3], (uint8_t)(0x80 | ch), (uint8_t)note, 0);
  }
}
static void moverOff(Thing* a) {
  int ch = moverCh & 15, i; const Kind* k = &KD[a->kind];
  for (i = 0; i < k->nn; i++) push(EV_MIDI, (uint8_t)(0x80 | ch), (uint8_t)a->held[i], 0);
  push(EV_MIDI, (uint8_t)(0xB0 | ch), 10, 64); push(EV_MIDI, (uint8_t)(0xB0 | ch), 7, 127); push(EV_MIDI, (uint8_t)(0xE0 | ch), 0, 64);
  a->on = 0; a->ld = -1;
}
static void moverTick(Thing* a, double now_) {
  const Kind* k = &KD[a->kind]; int ch = moverCh & 15, pan, vol, bend, i; double x, y, d, dt, v;
  thingAt(a, now_, &x, &y); d = sqrt(x * x + y * y);
  if (!playing || d > 1.5) { if (a->on) moverOff(a); a->ld = -1; return; }
  dt = a->lt > 0 ? (now_ - a->lt) / 1000 : 0; v = dt > 0 && a->ld >= 0 ? (d - a->ld) / dt * 60 : 0; a->ld = d; a->lt = now_;
  v = v > 300 ? 300 : v < -300 ? -300 : v;
  a->dop = a->dop * .6 + .4 * 12 * log(343 / (343 + v)) / log(2.0);
  pan = clampi((int)(64 + 63 * (d > 1 ? x / d : x)), 0, 127);
  vol = (int)(d <= 1 ? 127 * (1 - .55 * d) * (y > 0 ? 1 - .15 * y : 1) : 127 * .45 * (1 - (d - 1) / .5)); vol = clampi(vol, 0, 127);
  bend = clampi(8192 + (int)(a->dop / 2 * 8191), 0, 16383);
  if (!a->on) {
    push(EV_MIDI, (uint8_t)(0xB0 | ch), 10, (uint8_t)pan); push(EV_MIDI, (uint8_t)(0xB0 | ch), 7, (uint8_t)vol); push(EV_MIDI, (uint8_t)(0xE0 | ch), (uint8_t)(bend & 127), (uint8_t)(bend >> 7));
    a->sp = pan; a->sv = vol; a->sb = bend;
    for (i = 0; i < k->nn; i++) { a->held[i] = k->notes[i]; push(EV_MIDI, (uint8_t)(0x90 | ch), (uint8_t)k->notes[i], (uint8_t)clampi((int)(120 * k->vel), 1, 127)); }
    a->on = 1; spUsed |= 1u << ch; return;
  }
  if (abs(pan - a->sp) >= 1) { push(EV_MIDI, (uint8_t)(0xB0 | ch), 10, (uint8_t)pan); a->sp = pan; }
  if (abs(vol - a->sv) >= 2) { push(EV_MIDI, (uint8_t)(0xB0 | ch), 7, (uint8_t)vol); a->sv = vol; }
  if (abs(bend - a->sb) >= 40) { push(EV_MIDI, (uint8_t)(0xE0 | ch), (uint8_t)(bend & 127), (uint8_t)(bend >> 7)); a->sb = bend; }
}
static DWORD WINAPI spaceThread(LPVOID u) {
  double lastMove = 0; int link_ = 0; (void)u;
  for (;;) {
    double now_; int i;
    Sleep(3); now_ = timeGetTime();
    EnterCriticalSection(&spCs);
    if (link_ != linkNo) { link_ = linkNo; for (i = 0; i < nTh; i++) TH[i].on = 0;         /* the S2000 was away: what moves starts its notes again. Stopped meanwhile: it may have missed that */
      for (i = 0; i < 16 && !playing; i++) {
        if (spUsed >> i & 0x10001) push(EV_MIDI, (uint8_t)(0xB0 | i), 10, 64);
        if (spUsed >> i & 1) { push(EV_MIDI, (uint8_t)(0xB0 | i), 7, 127); push(EV_MIDI, (uint8_t)(0xE0 | i), 0, 64); } }
      if (!playing) spUsed = 0; }
    if (playing) for (i = 0; i < nTh; i++) { Thing* a = &TH[i]; if (KD[a->kind].mover) continue;
      if (now_ >= a->next) { if (spVoices < 24) call(a, now_); a->next = now_ + KD[a->kind].every * (.6 + .8 * rnd()); } }
    if (now_ - lastMove >= 30) { lastMove = now_; for (i = 0; i < nTh; i++) if (KD[TH[i].kind].mover) moverTick(&TH[i], now_); }
    for (;;) { SpEv e; int b = -1;                         /* one after the other by their times: on a busy PC this thread comes late, and a note's end before its start would leave it ringing */
      for (i = 0; i < nSpq; i++) if (spq[i].t <= now_ && (b < 0 || spq[i].t < spq[b].t)) b = i;
      if (b < 0) break;
      e = spq[b]; memmove(spq + b, spq + b + 1, sizeof e * (size_t)(--nSpq - b));
      if ((e.a & 0xF0) == 0x90) spVoices++; else if ((e.a & 0xF0) == 0x80 && spVoices > 0) spVoices--; else if ((e.a & 0xF0) == 0xB0) { spPan = e.a & 15; spUsed |= 0x10000u << spPan; }
      push(EV_MIDI, e.a, e.b, e.c);
    }
    LeaveCriticalSection(&spCs);
  }
  return 0;
}
static void spStop(void) {                                /* the calls on their way go quiet, their note-offs still come */
  int i, was_ = playing; EnterCriticalSection(&spCs); playing = 0;
  for (i = 0; i < nSpq;) if ((spq[i].a & 0xF0) != 0x80) spq[i] = spq[--nSpq]; else i++;
  for (i = 0; i < nTh; i++) if (TH[i].on) moverOff(&TH[i]);
  if (spPan >= 0) { push(EV_MIDI, (uint8_t)(0xB0 | spPan), 10, 64); spPan = -1; }
  LeaveCriticalSection(&spCs);
  if (was_) setStatus("SPACE stopped.");
}
static void spLayout(int w, int h) {
  int i, bx, by, bw = 110;
  spR = (h - 44 - 70) / 2; if (spR > (w - 330) / 2) spR = (w - 330) / 2;
  spCx = 36 + spR; spCy = 44 + 18 + spR; SetRect(&spCircle, spCx - spR, spCy - spR, spCx + spR, spCy + spR);
  bx = spCx + spR + 40; by = 64;
  for (i = 0; i < 8; i++) { int x = bx + (i % 2) * (bw + 8), y = by + (i / 2) * 38 + (i >= 5 ? 0 : 0); if (i >= 5) { x = bx + ((i - 5) % 2) * (bw + 8); y = by + 3 * 38 + 34 + ((i - 5) / 2) * 38; } SetRect(&spBtn[i], x, y, x + bw, y + 30); }
  SetRect(&spMch, bx, by + 3 * 38 + 34 + 2 * 38 + 8, bx + 2 * bw + 8, by + 3 * 38 + 34 + 2 * 38 + 38);
  SetRect(&spPlay, bx, h - 100, bx + bw, h - 64); SetRect(&spQuiet, bx + bw + 8, h - 100, bx + 2 * bw + 8, h - 64);
  SetRect(&pianoR, 0, 0, 0, 0);
}
static void spDraw(HDC d, int w, int h) {
  int i; char t[96]; double now_ = timeGetTime(); RECT r;
  ring(d, spCx, spCy, spR, RGB(0x91, 0x9B, 0x9C), RGB(0xF6, 0xF8, 0xF2), 1);
  ring(d, spCx, spCy, spR * 2 / 3, RGB(0xD8, 0xDC, 0xD0), RGB(0xF6, 0xF8, 0xF2), 1);
  ring(d, spCx, spCy, spR / 3, RGB(0xD8, 0xDC, 0xD0), RGB(0xF6, 0xF8, 0xF2), 1);
  textAt(d, spCx, spCy - spR + 8, "FRONT", RGB(0x80, 0x80, 0x80), fUiB); textAt(d, spCx, spCy + spR - 22, "BEHIND", RGB(0x80, 0x80, 0x80), fUiB);
  textAt(d, spCx - spR + 30, spCy - 7, "LEFT", RGB(0x80, 0x80, 0x80), fUiB); textAt(d, spCx + spR - 30, spCy - 7, "RIGHT", RGB(0x80, 0x80, 0x80), fUiB);
  ring(d, spCx, spCy, 8, RGB(0x00, 0x3C, 0x74), RGB(0x3A, 0x6E, 0xA5), 1); textAt(d, spCx, spCy + 10, "YOU", RGB(0x00, 0x3C, 0x74), fUiB);
  EnterCriticalSection(&spCs);
  for (i = 0; i < nTh; i++) { double x, y; int px, py; thingAt(&TH[i], now_, &x, &y); if (x * x + y * y > 1.6) continue;
    px = spCx + (int)(x * spR); py = spCy + (int)(y * spR);
    ring(d, px, py, KD[TH[i].kind].mover ? 11 : 9, RGB(0x20, 0x20, 0x20), KD[TH[i].kind].col, spDrag == i ? 3 : 1);
    textAt(d, px, py + 12, KD[TH[i].kind].name, RGB(0x20, 0x20, 0x20), fUi); }
  LeaveCriticalSection(&spCs);
  SelectObject(d, fUiB); SetTextColor(d, RGB(0x00, 0x46, 0xD5)); SetBkMode(d, TRANSPARENT);
  SetRect(&r, spBtn[0].left, spBtn[0].top - 20, w, spBtn[0].top - 4); DrawTextA(d, "ANIMALS (they call)", -1, &r, DT_LEFT | DT_SINGLELINE);
  SetRect(&r, spBtn[5].left, spBtn[5].top - 20, w, spBtn[5].top - 4); DrawTextA(d, "THINGS THAT MOVE (fly by)", -1, &r, DT_LEFT | DT_SINGLELINE);
  for (i = 0; i < 8; i++) xpBtn(d, &spBtn[i], KD[i].name, pickKind == i ? 2 : 0);
  sprintf(t, "Movers on MIDI channel %d", moverCh + 1); xpBtn(d, &spMch, t, 0);
  xpBtn(d, &spPlay, playing ? "STOP" : "PLAY", playing ? 2 : 0); xpBtn(d, &spQuiet, "ALL QUIET", 0);
  SetRect(&r, spPlay.left, spPlay.top - 64, w - 24, spPlay.top - 6); SelectObject(d, fUi); SetTextColor(d, RGB(0x40, 0x40, 0x40));
  sprintf(t, "Animals play on channel %d (the CH box on PANEL).", chan + 1);
  DrawTextA(d, t, -1, &r, DT_LEFT | DT_WORDBREAK);
  (void)h;
}
static int spThingAt(POINT pt) { int i; double now_ = timeGetTime(); for (i = nTh - 1; i >= 0; i--) { double x, y; POINT p; thingAt(&TH[i], now_, &x, &y); p.x = spCx + (int)(x * spR); p.y = spCy + (int)(y * spR); if (nearP(pt, p, 14)) return i; } return -1; }
static void spPut(Thing* a, POINT pt) { double x = (double)(pt.x - spCx) / spR, y = (double)(pt.y - spCy) / spR, dd = sqrt(x * x + y * y); if (dd > 1) { x /= dd; y /= dd; } a->x = x; a->y = y; }
static void spDown(POINT pt, int right) {
  int i;
  for (i = 0; i < 8; i++) if (PtInRect(&spBtn[i], pt)) { pickKind = pickKind == i ? -1 : i; setStatus(pickKind < 0 ? "Pick an animal or a thing, then click the circle." : "Now click the circle to put it there. Right-click one to take it away."); return; }
  if (PtInRect(&spPlay, pt)) { if (playing) spStop(); else { EnterCriticalSection(&spCs); playing = 1; LeaveCriticalSection(&spCs); setStatus(nTh ? "Playing." : "Playing. Put something in the circle."); } return; }
  if (PtInRect(&spQuiet, pt)) { spStop(); EnterCriticalSection(&spCs); nTh = 0; LeaveCriticalSection(&spCs); setStatus("All quiet."); return; }
  if (PtInRect(&spMch, pt)) { spStop(); moverCh = (moverCh + (right ? 15 : 1)) & 15; return; }
  if (!nearP(pt, (POINT){spCx, spCy}, spR + 10)) return;
  EnterCriticalSection(&spCs);
  i = spThingAt(pt);
  if (i >= 0 && right) { if (TH[i].on) moverOff(&TH[i]); TH[i] = TH[--nTh]; }
  else if (i >= 0) { spDrag = i; if (KD[TH[i].kind].mover) { double x, y; thingAt(&TH[i], timeGetTime(), &x, &y); TH[i].x = x; TH[i].y = y; } }
  else if (!right && pickKind >= 0 && nTh < NTH) { Thing* a = &TH[nTh++]; memset(a, 0, sizeof *a); a->kind = pickKind; spPut(a, pt); a->ld = -1; a->next = 0; if (KD[a->kind].mover) flyPath(a, timeGetTime()); }
  LeaveCriticalSection(&spCs);
}
static void spMove(POINT pt) { if (spDrag < 0) return; EnterCriticalSection(&spCs); if (spDrag < nTh) { spPut(&TH[spDrag], pt); if (KD[TH[spDrag].kind].mover) flyPath(&TH[spDrag], timeGetTime()); } LeaveCriticalSection(&spCs); }
static void spUp(void) { spDrag = -1; }
