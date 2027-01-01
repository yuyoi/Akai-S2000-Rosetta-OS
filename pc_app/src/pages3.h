/* Rosetta PC: the MODS, 303, DRUMS and SCOPE pages (s2000_panel/mods.h, page_303.h + bass.h, drums.h + seq.h, scope.h), drawn
   by the app. The 303 and the drums keep time HERE, in their own thread, the way the colour panel's clock does it: the same MIDI
   order (bass.h, seq.h), so Rosetta 0.39C+ slides and accents as with the phone. They keep playing when you change page.
   Included once by rosetta_pc.c after pages2.h. */

static int64_t usNow(void) {
  static LARGE_INTEGER f; LARGE_INTEGER c;
  if (!f.QuadPart) QueryPerformanceFrequency(&f);
  QueryPerformanceCounter(&c);
  return (int64_t)(c.QuadPart / f.QuadPart) * 1000000 + (int64_t)(c.QuadPart % f.QuadPart) * 1000000 / f.QuadPart;
}
#ifdef RACKTEST
static FILE* mlog;                                  /* test builds only: every MIDI message with its time */
static void m3(int a, int b, int c) { if (mlog) { fprintf(mlog, "%lld M %02x %02x %02x\n", (long long)usNow(), a, b, c); fflush(mlog); } push(EV_MIDI, (uint8_t)a, (uint8_t)b, (uint8_t)c); }
#else
static void m3(int a, int b, int c) { push(EV_MIDI, (uint8_t)a, (uint8_t)b, (uint8_t)c); }
#endif
static const char* NN[13] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B", "C'"};
static void knobDrag(double* v, int dy, double lo, double hi, double per) { *v += dy * per; if (*v < lo) *v = lo; if (*v > hi) *v = hi; }

/* ================================ MODS ================================ */
/* The S2000's 14 routes in one grid: a source and an amount into pitch, filter, volume, pan or LFO 1. */
static const int MG[5][4] = {{2, 0, 1}, {3, 2, 3, 4}, {3, 5, 6, 7}, {3, 8, 9, 10}, {3, 11, 12, 13}};
static const char* MGN[5] = {"PITCH", "FILTER", "VOLUME", "PAN", "LFO 1"};
static const char* MLAB[14] = {"Vibrato", "Pitch", "Filter 1", "Filter 2", "Filter 3", "Volume 1", "Volume 2", "Volume 3",
                               "Pan 1", "Pan 2", "Pan 3", "LFO 1 rate", "LFO 1 depth", "LFO 1 delay"};
static RECT mGrp[5], mLab[14], mSrc[14], mSlot[14], mVal[14]; static int mDrag = -1;
static void mLayout(int w, int h) {
  int colW = (w - 48 - 20) / 2, y[2], g, r, rowH = 36; (void)h;
  y[0] = y[1] = 44 + 56;
  for (g = 0; g < 5; g++) {
    int c = g < 3 ? 0 : 1, x0 = 24 + c * (colW + 20), n = MG[g][0], gy = y[c];
    SetRect(&mGrp[g], x0, gy, x0 + colW, gy + 26 + n * rowH + 6);
    for (r = 0; r < n; r++) {
      int i = MG[g][r + 1], ry = gy + 24 + r * rowH;
      SetRect(&mLab[i], x0 + 12, ry, x0 + 100, ry + 28);
      SetRect(&mSrc[i], x0 + 104, ry + 1, x0 + 224, ry + 27);
      SetRect(&mSlot[i], x0 + 240, ry, x0 + colW - 72, ry + 28);
      SetRect(&mVal[i], x0 + colW - 62, ry + 3, x0 + colW - 12, ry + 25);
    }
    y[c] = mGrp[g].bottom + 10;
  }
}
static void mDraw(HDC d) {
  int g, r, ok = kItem >= 0; char t[32];
  makeView();
  for (g = 0; g < 5; g++) {
    xpGroup(d, &mGrp[g], MGN[g]);
    for (r = 0; r < MG[g][0]; r++) {
      int i = MG[g][r + 1], s = ok ? aSrcOf(&view, i) : 0, v = ok ? aAmtOf(&view, i) : 0, cy = (mSlot[i].top + mSlot[i].bottom) / 2, x, live = ok && aPlugged(&view, i);
      RECT q;
      SelectObject(d, fUi); SetBkMode(d, TRANSPARENT); SetTextColor(d, INK); DrawTextA(d, MLAB[i], -1, &mLab[i], DT_LEFT | DT_VCENTER | DT_SINGLELINE);
      strcpy(t, !ok ? "" : AI[i].src < 0 ? "LFO 1 (fixed)" : s ? OUTN[s] : "off");
      xpBtn(d, &mSrc[i], t, 0);
      if (ok && s && live) ring(d, mSrc[i].left + 12, cy, 5, RGB(0x20, 0x20, 0x20), OCOL[s], 1);
      SetRect(&q, mSlot[i].left, cy - 2, mSlot[i].right, cy + 2); fillR(d, &q, RGB(0xFF, 0xFF, 0xFF)); DrawEdge(d, &q, EDGE_SUNKEN, BF_RECT);
      SetRect(&q, (mSlot[i].left + mSlot[i].right) / 2, cy + 5, (mSlot[i].left + mSlot[i].right) / 2 + 1, cy + 10); fillR(d, &q, RGB(0x80, 0x80, 0x80));
      x = mSlot[i].left + (v + 50) * (mSlot[i].right - mSlot[i].left) / 100;
      SetRect(&q, x - 5, cy - 10, x + 6, cy + 11);
      if (ok) xpBtn(d, &q, NULL, mDrag == i ? 2 : 0); else rrect(d, &q, RGB(0xD8, 0xD8, 0xD0), RGB(0xA0, 0xA0, 0xA0), 4);
      fillR(d, &mVal[i], RGB(0xFF, 0xFF, 0xFF)); q = mVal[i]; DrawEdge(d, &q, EDGE_SUNKEN, BF_RECT);
      if (ok) { int was_ = s8(AI[i].where == 'h' ? was.h[AI[i].amt] : was.k[fk()][AI[i].amt]);
        sprintf(t, v > 0 ? "+%d" : "%d", v); SetTextColor(d, v != was_ ? RGB(0xD0, 0x10, 0x10) : live ? INK : RGB(0x90, 0x90, 0x90));
        DrawTextA(d, t, -1, &mVal[i], DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
    }
  }
}
static void mSetX(int i, int x) { int v = -50 + (int)(((long)(x - mSlot[i].left) * 100 + (mSlot[i].right - mSlot[i].left) / 2) / (mSlot[i].right - mSlot[i].left)); setWant(44 + i, clampi(v, -50, 50)); }
static int mDown(POINT pt, int right) {
  int i;
  if (kItem < 0) return 0;
  for (i = 0; i < 14; i++) {
    if (PtInRect(&mSrc[i], pt)) {
      int s;
      if (AI[i].src < 0) { setStatus("Vibrato always comes from LFO 1: its amount is how much."); return 1; }
      makeView(); s = (aSrcOf(&view, i) + (right ? 14 : 1)) % 15;
      setWant(58 + i, s); if (s && !aAmtOf(&view, i)) setWant(44 + i, 25);
      setStatus(right ? "Right-click = the source before." : "Click = the next source, right-click = the one before.");
      return 1;
    }
    { RECT r = mSlot[i]; r.left -= 8; r.right += 8; if (!right && PtInRect(&r, pt)) { mDrag = i; mSetX(i, pt.x); return 1; } }
  }
  return 0;
}
static int mWheel(POINT pt, int s) { int i; for (i = 0; i < 14; i++) if (PtInRect(&mSlot[i], pt) && kItem >= 0) { makeView(); setWant(44 + i, clampi(aAmtOf(&view, i) + s, -50, 50)); return 1; } return 0; }

/* ================================ 303 ================================ */
/* 16 steps: a note (C..C' and an octave up or down), a tie (~, it rings on) or a rest; accent and slide per step.
   The knobs: CC 74 cutoff, 71 resonance, 12 env mod, 75 decay on the notes that sound (Rosetta 0.39C); TUNE moves the notes. */
typedef struct { int on, p, o, a, s; } BS;
static BS bp[4][16]; static int bPat = 0, bLen = 16, bCh = 0;
static double bk[8] = {.5, .38, .7, .55, .4, .6, .5, 1};   /* the 8th = LEVEL: scales the notes' velocity (OG) */
static const char* BKN[8] = {"TUNE", "CUTOFF", "RESO", "ENV MOD", "DECAY", "ACCENT", "TEMPO", "LEVEL"};
static int lvlVel(int v, double l) { v = (int)(v * l + .5); return v < 1 ? 1 : v > 127 ? 127 : v; }   /* 0 would be a note-off */
static volatile int bRun = 0, bStepNow = -1;
static const char* FIRST[4] = {"0a ~ 12s 0 - 3 0as 10d 0 - 0ua 0 7s 5 3a ~", "0 - 0u 0a - 0s 7 - 0a 10 - 0us 0 - 3a 1",
                               "0a ~ ~ 3 5 - 0ua - 7as 10 ~ - 0 3s 5 0ua", "5a - 5 5us 5 - 8a 5 3s 5 - 12 5a 1s 0 -"};
static void bRead(int k, const char* txt) {                 /* "note octave accent slide" a step, ~ = tie, - = rest */
  char b[160], *t; int i = 0; strncpy(b, txt, sizeof b - 1); b[sizeof b - 1] = 0;
  memset(bp[k], 0, sizeof bp[k]);
  for (t = strtok(b, " "); t && i < 16; t = strtok(NULL, " "), i++) {
    BS* s = &bp[k][i];
    int on = t[0] == '~' ? 2 : t[0] == '-' ? 0 : 1; char* e = t + (on != 1);      /* a tie or a rest may have its lights and note behind it: ~s7ua, -s */
    if (on == 1 && (*e < '0' || *e > '9')) continue;
    for (s->on = on; *e; ) {
      if (*e >= '0' && *e <= '9') { s->p = clampi((int)strtol(e, &e, 10), 0, 12); continue; }
      if (*e == 'u') s->o = 1; else if (*e == 'd') s->o = -1; else if (*e == 'a') s->a = 1; else if (*e == 's') s->s = 1;
      e++;
    }
  }
}
static int bBpm(void) { return (int)(60 + bk[6] * 130 + .5); }
static int bTune(void) { return (int)floor(bk[0] * 24 - 12 + .5); }
static int bNote(const BS* s) { return clampi(36 + s->p + 12 * s->o + bTune(), 0, 127); }

static int bHeld = -1, bOffN = -1, bOn = 0, bLastCh = 0, bSent[4]; static uint32_t bK; static int64_t bGrid, bOffT, bCcT;
static void bRestOn(int ch) { int j; if (bHeld >= 0) m3(0x80 | ch, bHeld, 0); bHeld = -1; m3(0xB0 | ch, 65, 0); m3(0xB0 | ch, 121, 0); m3(0xB0 | ch, 123, 0); for (j = 0; j < 4; j++) bSent[j] = -1; }   /* 123 = all notes off: a lost note-off can't hold a voice */
static volatile int rRun = 0;                     /* the RACK page's clock (pages8.h) drives the 303 and the drums while it runs */
static void bBegin(int64_t t) { int j; bOn = 1; bK = 0; bGrid = t + 3000; bLastCh = bCh; for (j = 0; j < 4; j++) bSent[j] = -1; bCcT = 0; }
static void bStep(uint32_t k, int64_t at, int64_t dur) {    /* one 16th: step k of the pattern, due at 'at' */
  {
    int ch = bCh, len = bLen, i, n = -1, h; BS s, nx;
    if (ch != bLastCh) { bRestOn(bLastCh); bOffN = -1; bLastCh = ch; }
    i = (int)(k % (uint32_t)len); s = bp[bPat][i]; nx = bp[bPat][(i + 1) % len]; h = s.s || (nx.on == 2 && len > 1);
    if (s.on == 2 && bHeld >= 0) n = h ? -1 : bHeld;                                   /* a tie: nothing new, it rings on */
    else if (s.on != 1) { if (bHeld >= 0) { m3(0x80 | ch, bHeld, 0); bHeld = -1; } }
    else { int note = bNote(&s), vel = lvlVel(s.a ? 90 + (int)(37 * bk[5] + .5) : 84, bk[7]), old = bHeld;
      if (old != note) { bHeld = note; m3(0xB0 | ch, 65, old < 0 ? 0 : 127); m3(0x90 | ch, note, vel); if (old >= 0) m3(0x80 | ch, old, 0); }
      n = h ? -1 : note; }
    if (n >= 0) { bOffN = n; bOffT = at + dur * 55 / 100; }
    bStepNow = i; if (pageNo == 5 || pageNo == 13) PostMessage(win, WM_FRESH, 0, 0);
  }
}
static void bassTick(int64_t t) {
  static const int CCN[4] = {74, 71, 12, 75}; static int link_ = 0;
  int j;
  if (link_ != linkNo) { link_ = linkNo; for (j = 0; j < 4; j++) bSent[j] = -1; if (!bRun && bCcT) bOn = 1; }              /* an S2000 that was off has forgotten the knobs; one that was only busy may have missed our STOP */
  if (!bRun) { if (bOn) { bRestOn(bLastCh); bOn = 0; bOffN = -1; bStepNow = -1; PostMessage(win, WM_FRESH, 0, 0); } return; }
  if (!bOn) bBegin(t);
  if (t - bCcT >= 25000) { bCcT = t; for (j = 0; j < 4; j++) { int v = (int)(bk[j + 1] * 127 + .5); if (v != bSent[j]) { bSent[j] = v; m3(0xB0 | bLastCh, CCN[j], v); } } }
  if (bOffN >= 0 && t >= bOffT) { if (bHeld == bOffN) { m3(0x80 | bLastCh, bHeld, 0); bHeld = -1; } bOffN = -1; }
  if (!rRun && t >= bGrid) {
    int64_t dur = 15000000LL / bBpm();
    if (t - bGrid > 200000) bGrid = t;                       /* the PC slept (or the rack had it): no burst of old steps */
    bStep(bK, bGrid, dur); bK++; bGrid += dur;
  }
}

/* ================================ DRUMS ================================ */
static const char* KITN[8] = {"KICK", "SNARE", "CLAP", "CLOSED HAT", "OPEN HAT", "LOW TOM", "HIGH TOM", "CRASH"};
static const int KITNO[8] = {36, 38, 39, 42, 46, 41, 45, 49};
static const COLORREF KITC[8] = {RGB(0xe8, 0x32, 0x3c), RGB(0xf2, 0x8c, 0x1c), RGB(0xe0, 0xb0, 0x10), RGB(0x27, 0xa6, 0x5a),
                                 RGB(0x1f, 0xb3, 0xc4), RGB(0x2f, 0x7d, 0xe1), RGB(0x6b, 0x4f, 0xd6), RGB(0xd9, 0x46, 0x8f)};
static int dv[8][16], dMute[8], dCh = 9;          /* channel 10: Rosetta 0.52+ plays RS DRUMS there next to the selected program (OG 12-27) */ static double dBpm = 120, dSw = 50, dLvl = 1;
static volatile int dRun = 0, dStepNow = -1;
static void dDemo(void) {
  int i; memset(dv, 0, sizeof dv);
  for (i = 0; i < 16; i += 4) dv[0][i] = 15;
  for (i = 0; i < 16; i += 2) dv[3][i] = (i & 2) ? 7 : 12;
  dv[0][10] = 7; dv[1][4] = dv[1][12] = 12; dv[2][12] = 7; dv[4][14] = 12;
}
static int dVel(int k) { return k <= 0 ? 0 : k == 15 ? 127 : k * 8 + 7; }
static int dOn = 0, nOff = 0; static uint32_t dK; static int64_t dGrid; static struct { int n, ch; int64_t t; } off[16];
static void dBegin(int64_t t) { dOn = 1; dK = 0; dGrid = t + 3000; }
static void dStep(uint32_t k, int64_t when, int64_t dur) {
  int i, j;
  { int ch = dCh; int64_t gate = dur / 2 < 80000 ? dur / 2 : 80000;
    for (i = 0; i < 8; i++) {
      int v = dVel(dv[i][k % 16]); if (!v || dMute[i]) continue; v = lvlVel(v, dLvl);
      for (j = 0; j < nOff; j++) if (off[j].n == KITNO[i] && off[j].ch == ch) { m3(0x80 | ch, KITNO[i], 0); off[j] = off[--nOff]; break; }   /* the same drum again: let go first */
      m3(0x90 | ch, KITNO[i], v);
      if (nOff < 16) { off[nOff].n = KITNO[i]; off[nOff].ch = ch; off[nOff].t = when + gate; nOff++; }
    } }
  dStepNow = (int)(k % 16); if (pageNo == 6 || pageNo == 13) PostMessage(win, WM_FRESH, 0, 0);
}
static void drumTick(int64_t t) {
  int i; int64_t dur, when;
  if (!dRun) { if (dOn) { for (i = 0; i < nOff; i++) m3(0x80 | off[i].ch, off[i].n, 0); nOff = 0; dOn = 0; dStepNow = -1; PostMessage(win, WM_FRESH, 0, 0); } return; }
  if (!dOn) dBegin(t);
  for (i = 0; i < nOff;) if (t >= off[i].t) { m3(0x80 | off[i].ch, off[i].n, 0); off[i] = off[--nOff]; } else i++;
  if (rRun) return;
  dur = (int64_t)(15000000.0 / dBpm);
  when = dGrid + ((dK & 1) ? dur * (int64_t)(dSw * 2 - 100) / 100 : 0);            /* swing 50 = straight, 66 = triplets */
  if (t < when) return;
  if (t - when > 200000) { dGrid = t; when = t; }
  dStep(dK, when, dur); dK++; dGrid += dur;
}
static void rackTick(int64_t t);
static DWORD WINAPI clockThread(LPVOID u) { (void)u; for (;;) { int64_t t = usNow(); bassTick(t); drumTick(t); rackTick(t); Sleep(1); } return 0; }

/* ---- 303 page ---- */
static RECT bKnG, bGridG, bPlay, bNew, bClr, bPatR[4], bChR, bLenR, bCell[4][16]; static POINT bKnP[8]; static int bColL;
static int bDragK = -1, bDragN = -1, bDragY = 0, bFrom = 0, bMoved = 0;
static void bLayout(int w, int h) {
  int j, r, x0, top = 44 + 12, cw, y, kw = clampi((w - 430) / 8, 64, 80); (void)h;            /* the 8 knobs leave 350 for the buttons */
  SetRect(&bKnG, 24, top, 24 + 8 * kw + 16, top + 128);
  for (j = 0; j < 8; j++) { bKnP[j].x = 24 + 8 + kw / 2 + j * kw; bKnP[j].y = top + 66; }
  x0 = bKnG.right + 16;
  SetRect(&bPlay, x0, top + 14, x0 + 110, top + 54); SetRect(&bNew, x0 + 120, top + 14, x0 + 230, top + 54); SetRect(&bClr, x0 + 240, top + 14, x0 + 350, top + 54);
  for (j = 0; j < 4; j++) SetRect(&bPatR[j], x0 + j * 58, top + 76, x0 + j * 58 + 52, top + 110);
  SetRect(&bChR, x0 + 240, top + 76, x0 + 292, top + 110); SetRect(&bLenR, x0 + 298, top + 76, x0 + 350, top + 110);
  SetRect(&bGridG, 24, bKnG.bottom + 12, w - 24, h - 44);
  bColL = 130; cw = (w - 36 - bColL) / 16;
  for (r = 0; r < 4; r++) for (j = 0; j < 16; j++) {
    y = r == 0 ? bGridG.top + 44 : bGridG.top + 44 + 150 + 12 + (r - 1) * 48;
    SetRect(&bCell[r][j], bColL + j * cw + 2, y, bColL + (j + 1) * cw - 2, r == 0 ? y + 150 : y + 40);
  }
}
static void bDraw(HDC d) {
  int j, r, run = bRun; char t[32]; RECT q; static const char* RN[4] = {"NOTE", "OCTAVE", "ACCENT", "SLIDE"};
  xpGroup(d, &bKnG, "BASS LINE");
  for (j = 0; j < 8; j++) {
    textAt(d, bKnP[j].x, bKnP[j].y - 46, BKN[j], RGB(0, 0, 0), fUiB);
    xpKnob(d, bKnP[j].x, bKnP[j].y, 24, bk[j], bDragK == j);
    if (j == 0) sprintf(t, bTune() > 0 ? "+%d" : "%d", bTune()); else if (j == 6) sprintf(t, "%d BPM", bBpm()); else if (j == 7) sprintf(t, "%d%%", (int)(bk[7] * 100 + .5)); else sprintf(t, "%d", (int)(bk[j] * 100 + .5));
    textAt(d, bKnP[j].x, bKnP[j].y + 32, t, RGB(0x30, 0x30, 0x30), fUi);
  }
  xpBtn(d, &bPlay, run ? "STOP" : "PLAY", run ? 2 : 0); xpBtn(d, &bNew, "NEW RIFF", 0); xpBtn(d, &bClr, "CLEAR", 0);
  for (j = 0; j < 4; j++) { sprintf(t, "%c", 'A' + j); xpBtn(d, &bPatR[j], t, bPat == j ? 2 : 0); }
  sprintf(t, "CH %d", bCh + 1); xpBtn(d, &bChR, t, 0); sprintf(t, "LEN %d", bLen); xpBtn(d, &bLenR, t, 0);
  xpGroup(d, &bGridG, "STEPS");
  for (r = 0; r < 4; r++) { SetRect(&q, 36, bCell[r][0].top, bColL - 8, bCell[r][0].bottom); SelectObject(d, fUiB); SetTextColor(d, INK); SetBkMode(d, TRANSPARENT); DrawTextA(d, RN[r], -1, &q, DT_LEFT | DT_VCENTER | DT_SINGLELINE); }
  for (j = 0; j < 16; j++) {
    const BS* s = &bp[bPat][j]; RECT c = bCell[0][j]; int lit = run && bStepNow == j;
    ring(d, (c.left + c.right) / 2, c.top - 14, 5, RGB(0x50, 0x50, 0x50), lit ? RGB(0xFF, 0x2D, 0x46) : RGB(0x5A, 0x20, 0x24), 1);
    sprintf(t, "%d", j + 1); textAt(d, (c.left + c.right) / 2, bGridG.top + 10, t, RGB(0x80, 0x80, 0x80), fUi);
    if (j >= bLen) { for (r = 0; r < 4; r++) rrect(d, &bCell[r][j], RGB(0xE0, 0xDE, 0xD2), RGB(0xC8, 0xC6, 0xB8), 6); continue; }
    if (s->on == 1) {
      RECT bar = c; xpBtn(d, &c, NULL, 0);
      bar.left += 4; bar.right -= 4; bar.bottom -= 4; bar.top = bar.bottom - (c.bottom - c.top - 30) * s->p / 12 - 6; fillR(d, &bar, s->a ? RGB(0xF8, 0xB3, 0x30) : RGB(0x7F, 0xA8, 0xE0));
      sprintf(t, "%s%s", NN[s->p], s->o > 0 ? "+" : s->o < 0 ? "-" : ""); textAt(d, (c.left + c.right) / 2, c.top + 6, t, RGB(0, 0, 0), fUiB);
    } else xpBtn(d, &c, s->on == 2 ? "~" : "-", s->on == 2 ? 1 : 0);
    xpBtn(d, &bCell[1][j], s->on != 1 ? "" : s->o > 0 ? "UP" : s->o < 0 ? "DOWN" : "", s->o && s->on == 1 ? 2 : 0);
    xpBtn(d, &bCell[2][j], s->a ? "ACC" : "", s->a ? 2 : 0);
    xpBtn(d, &bCell[3][j], s->s ? "SLIDE" : "", s->s ? 2 : 0);
  }
}
static void bNewRiff(void) {
  static const int sc[10] = {0, 0, 0, 0, 3, 5, 7, 10, 12, 1}; int i;
  for (i = 0; i < 16; i++) { BS* s = &bp[bPat][i]; double r = rnd();
    s->on = i == 0 || r < .7 ? 1 : rnd() < .35 ? 2 : 0; s->p = i ? sc[(int)(rnd() * 10)] : 0;
    r = rnd(); s->o = r < .2 ? 1 : r < .32 ? -1 : 0; s->a = rnd() < .28; s->s = rnd() < .25; }
}
static int bDown(POINT pt, int right) {
  int j, r;
  for (j = 0; j < 8; j++) if (!right && nearP(pt, bKnP[j], 28)) { bDragK = j; bDragY = pt.y; return 1; }
  if (PtInRect(&bPlay, pt)) { bRun = !bRun; setStatus(bRun ? "The 303 plays on the S2000 (CH box). Pick an RS sound there: slides need Rosetta 0.39C+." : "Stopped."); return 1; }
  if (PtInRect(&bNew, pt)) { bNewRiff(); return 1; }
  if (PtInRect(&bClr, pt)) { memset(bp[bPat], 0, sizeof bp[bPat]); return 1; }
  for (j = 0; j < 4; j++) if (PtInRect(&bPatR[j], pt)) { bPat = j; return 1; }
  if (PtInRect(&bChR, pt)) { char m[120]; bCh = (bCh + (right ? 15 : 1)) & 15; sprintf(m, bCh ? "CH %d: only a program set to MIDI channel %d (or OMNI) plays it. The RS programs listen on CH 1, CH 10 = RS DRUMS." : "CH 1: the RS programs play here.", bCh + 1, bCh + 1); setStatus(m); return 1; }
  if (PtInRect(&bLenR, pt)) { bLen = right ? (bLen > 1 ? bLen - 1 : 16) : (bLen < 16 ? bLen + 1 : 1); return 1; }
  for (r = 0; r < 4; r++) for (j = 0; j < bLen; j++) if (PtInRect(&bCell[r][j], pt)) {
    BS* s = &bp[bPat][j];
    if (r == 0) { if (right) { s->on = 0; return 1; } bDragN = j; bDragY = pt.y; bFrom = s->p; bMoved = 0; return 1; }
    if (r == 1) { s->o = right ? (s->o == 0 ? -1 : s->o == -1 ? 1 : 0) : (s->o == 0 ? 1 : s->o == 1 ? -1 : 0); if (s->on != 1) s->on = 1; }
    if (r == 2) s->a ^= 1;
    if (r == 3) s->s ^= 1;
    return 1;
  }
  return 0;
}
static void bMove(POINT pt) {
  if (bDragK >= 0) { knobDrag(&bk[bDragK], bDragY - pt.y, 0, 1, 1.0 / 170); bDragY = pt.y; }
  if (bDragN >= 0) { int m = bDragY - pt.y; BS* s = &bp[bPat][bDragN]; if (abs(m) > 6) bMoved = 1; if (bMoved) { s->p = clampi(bFrom + (m > 0 ? m + 4 : m - 4) / 9, 0, 12); s->on = 1; } }
}
static void bUp(void) { if (bDragN >= 0 && !bMoved) { BS* s = &bp[bPat][bDragN]; s->on = s->on == 0 ? 1 : s->on == 1 ? 2 : 0; } bDragN = -1; bDragK = -1; }
static int bWheel(POINT pt, int s) {
  int j; for (j = 0; j < 8; j++) if (nearP(pt, bKnP[j], 28)) { knobDrag(&bk[j], s, 0, 1, .02); return 1; }
  for (j = 0; j < bLen; j++) if (PtInRect(&bCell[0][j], pt)) { BS* b = &bp[bPat][j]; b->p = clampi(b->p + s, 0, 12); b->on = 1; return 1; }
  return 0;
}

/* ---- DRUMS page ---- */
static RECT dKnG, dGridG, dPlay, dClr, dDemoR, dChR, dName[8], dCell[8][16]; static POINT dKnP[3]; static int dDragK = -1, dDragY;
static void dLayout(int w, int h) {
  int top = 44 + 12, r, j, x0, cw, rh;
  SetRect(&dKnG, 24, top, 24 + 3 * 100 + 16, top + 128); dKnP[0].x = 24 + 8 + 50; dKnP[1].x = 24 + 8 + 150; dKnP[2].x = 24 + 8 + 250; dKnP[0].y = dKnP[1].y = dKnP[2].y = top + 66;
  x0 = dKnG.right + 16;
  SetRect(&dPlay, x0, top + 14, x0 + 110, top + 54); SetRect(&dClr, x0 + 120, top + 14, x0 + 230, top + 54); SetRect(&dDemoR, x0 + 240, top + 14, x0 + 350, top + 54);
  SetRect(&dChR, x0, top + 76, x0 + 110, top + 110);
  SetRect(&dGridG, 24, dKnG.bottom + 12, w - 24, h - 44);
  rh = (dGridG.bottom - dGridG.top - 40) / 8; if (rh > 52) rh = 52; cw = (w - 36 - 170) / 16;
  for (r = 0; r < 8; r++) {
    int y = dGridG.top + 30 + r * rh;
    SetRect(&dName[r], 36, y + 2, 160, y + rh - 4);
    for (j = 0; j < 16; j++) SetRect(&dCell[r][j], 170 + j * cw + 2 + (j / 4) * 0, y + 2, 170 + (j + 1) * cw - 2, y + rh - 4);
  }
}
static void dDraw(HDC d) {
  int r, j, run = dRun; char t[32];
  xpGroup(d, &dKnG, "DRUM MACHINE");
  textAt(d, dKnP[0].x, dKnP[0].y - 46, "TEMPO", RGB(0, 0, 0), fUiB); xpKnob(d, dKnP[0].x, dKnP[0].y, 24, (dBpm - 40) / 260, dDragK == 0);
  sprintf(t, "%.1f BPM", dBpm); textAt(d, dKnP[0].x, dKnP[0].y + 32, t, RGB(0x30, 0x30, 0x30), fUi);
  textAt(d, dKnP[1].x, dKnP[1].y - 46, "SWING", RGB(0, 0, 0), fUiB); xpKnob(d, dKnP[1].x, dKnP[1].y, 24, (dSw - 50) / 25, dDragK == 1);
  sprintf(t, "%d%%", (int)(dSw + .5)); textAt(d, dKnP[1].x, dKnP[1].y + 32, t, RGB(0x30, 0x30, 0x30), fUi);
  textAt(d, dKnP[2].x, dKnP[2].y - 46, "LEVEL", RGB(0, 0, 0), fUiB); xpKnob(d, dKnP[2].x, dKnP[2].y, 24, dLvl, dDragK == 2);
  sprintf(t, "%d%%", (int)(dLvl * 100 + .5)); textAt(d, dKnP[2].x, dKnP[2].y + 32, t, RGB(0x30, 0x30, 0x30), fUi);
  xpBtn(d, &dPlay, run ? "STOP" : "PLAY", run ? 2 : 0); xpBtn(d, &dClr, "CLEAR", 0); xpBtn(d, &dDemoR, "DEMO BEAT", 0);
  sprintf(t, "CH %d", dCh + 1); xpBtn(d, &dChR, t, 0);
  xpGroup(d, &dGridG, "PATTERN  (click = on/off, right-click = accent / soft, click a name = mute)");
  for (r = 0; r < 8; r++) {
    sprintf(t, dMute[r] ? "%s  (off)" : "%s", KITN[r]); xpBtn(d, &dName[r], t, dMute[r] ? 1 : 0);
    if (!dMute[r]) ring(d, dName[r].left + 10, (dName[r].top + dName[r].bottom) / 2, 4, RGB(0x30, 0x30, 0x30), KITC[r], 1);
    for (j = 0; j < 16; j++) {
      int v = dv[r][j]; RECT c = dCell[r][j]; COLORREF f = v == 15 ? mix(KITC[r], RGB(0, 0, 0), 1, 3) : v >= 12 ? KITC[r] : v ? mix(KITC[r], RGB(0xFF, 0xFF, 0xFF), 3, 5) : (j / 4) & 1 ? RGB(0xEE, 0xED, 0xE6) : RGB(0xFF, 0xFF, 0xFF);
      rrect(d, &c, f, run && dStepNow == j ? RGB(0xE5, 0x97, 0x00) : RGB(0x9A, 0xA8, 0xB8), 6);
      if (run && dStepNow == j) { InflateRect(&c, -1, -1); { HBRUSH o = (HBRUSH)SelectObject(d, GetStockObject(NULL_BRUSH)); HPEN p = CreatePen(PS_SOLID, 2, RGB(0xE5, 0x97, 0x00)), op = (HPEN)SelectObject(d, p); RoundRect(d, c.left, c.top, c.right, c.bottom, 6, 6); SelectObject(d, op); SelectObject(d, o); DeleteObject(p); } }
    }
  }
}
static int dDown(POINT pt, int right) {
  int r, j;
  for (j = 0; j < 3; j++) if (!right && nearP(pt, dKnP[j], 28)) { dDragK = j; dDragY = pt.y; return 1; }
  if (PtInRect(&dPlay, pt)) { dRun = !dRun; setStatus(dRun ? "The drums play on the S2000 (CH box): a kit with KICK on C1 (36), SNARE on D1 (38)..." : "Stopped."); return 1; }
  if (PtInRect(&dClr, pt)) { memset(dv, 0, sizeof dv); return 1; }
  if (PtInRect(&dDemoR, pt)) { dDemo(); return 1; }
  if (PtInRect(&dChR, pt)) { dCh = (dCh + (right ? 15 : 1)) & 15; return 1; }
  for (r = 0; r < 8; r++) {
    if (PtInRect(&dName[r], pt)) { if (right) { m3(0x90 | dCh, KITNO[r], 110); m3(0x80 | dCh, KITNO[r], 0); } else dMute[r] ^= 1; return 1; }
    for (j = 0; j < 16; j++) if (PtInRect(&dCell[r][j], pt)) { int* v = &dv[r][j];
      if (right) *v = *v == 0 || *v == 12 ? 15 : *v == 15 ? 7 : 12; else *v = *v ? 0 : 12; return 1; }
  }
  return 0;
}
static void dMove(POINT pt) { if (dDragK == 0) knobDrag(&dBpm, dDragY - pt.y, 40, 300, .5); if (dDragK == 1) knobDrag(&dSw, dDragY - pt.y, 50, 75, .2); if (dDragK == 2) knobDrag(&dLvl, dDragY - pt.y, 0, 1, 1.0 / 170); if (dDragK >= 0) dDragY = pt.y; }
static int dWheel(POINT pt, int s) { if (nearP(pt, dKnP[0], 28)) { knobDrag(&dBpm, s, 40, 300, 1); return 1; } if (nearP(pt, dKnP[1], 28)) { knobDrag(&dSw, s, 50, 75, 1); return 1; } if (nearP(pt, dKnP[2], 28)) { knobDrag(&dLvl, s, 0, 1, .02); return 1; } return 0; }

/* ================================ SCOPE ================================ */
/* The S2000's 32 voices (stage, loudness, channel, key) read from its memory over SCSI about 10 times a second, as the colour
   panel does it (akai.h readVox; Rosetta 0.49J+). Notes and loudness are real; the wave's shape is drawn: there is no audio in. */
static int vxs[32][4]; static volatile int vxOld = 0, vxGen = 0;
static int peek36(uint16_t off, uint8_t out[36]) {          /* an address byte under 5 is one of Rosetta's own pages: start 5 sooner */
  uint8_t s = (off & 0xFF) < 5 ? 5 : 0, in[36]; uint16_t a = (uint16_t)(off - s); uint8_t cdb[6] = {0x12, 0x12, (uint8_t)a, (uint8_t)(a >> 8), 36, 0}; int got = 0;
  if (scsi_cmd(&link, cdb, 6, NULL, 0, in, 36, &got) != 0 || got < 36) return 0;
  memcpy(out, in + s, (size_t)(36 - s)); return 1;
}
static void voxWork(void) {
  static int part = 0, got[32][4]; static DWORD last = 0; int v; uint8_t b[36];
  if (!scopeOn) { part = 0; return; }
  if (!part && GetTickCount() - last < 90) return;
  if (!part) last = GetTickCount();
  for (v = part * 8; v < part * 8 + 8; v++) {
    uint16_t at = (uint16_t)(0x9F80 + v * 0x1BC); midiPump();
    if (!peek36((uint16_t)(at + 0x10C), b)) { part = 0; return; }
    if (!v) { vxOld = b[0] == 'R'; if (vxOld) { part = 0; return; } }                 /* an older Rosetta answers its LCD page */
    got[v][0] = b[0]; got[v][1] = b[28] | b[29] << 8;
    if (got[v][0] && got[v][1]) { if (!peek36((uint16_t)(at + 0x0A), b)) { part = 0; return; } got[v][2] = b[0] & 15; got[v][3] = b[1] & 127; }
    else got[v][1] = 0;
  }
  if (++part < 4) return;
  part = 0; EnterCriticalSection(&cs); memcpy(vxs, got, sizeof got); vxGen++; LeaveCriticalSection(&cs);
}
static const COLORREF CHC[16] = {RGB(0x3d, 0xff, 0x5a), RGB(0xff, 0xb3, 0x47), RGB(0x47, 0xc8, 0xff), RGB(0xff, 0x5a, 0x8c), RGB(0xc0, 0x7a, 0xff), RGB(0xff, 0xf0, 0x5a),
  RGB(0x5a, 0xff, 0xe0), RGB(0xff, 0x80, 0x40), RGB(0x9a, 0xff, 0x40), RGB(0x80, 0x9a, 0xff), RGB(0xff, 0x60, 0xff), RGB(0x40, 0xff, 0xa0), RGB(0xff, 0xd0, 0xa0),
  RGB(0xa0, 0xe0, 0xff), RGB(0xe0, 0xa0, 0xff), RGB(0xd0, 0xd0, 0xd0)};
static RECT scBig, scCh[8];
static void scLayout(int w, int h) { int i, y = 44 + 12 + (h - 44 - 12 - 44) * 56 / 100, cw = (w - 48 + 8) / 4, ch = (h - 44 - y - 12) / 2;
  SetRect(&scBig, 24, 44 + 12, w - 24, y - 8);
  for (i = 0; i < 8; i++) SetRect(&scCh[i], 24 + (i % 4) * cw, y + (i / 4) * ch, 24 + (i % 4) * cw + cw - 8, y + (i / 4) * ch + ch - 8); }
static void scBox(HDC d, const RECT* r0, int ch, int v[32][4], double t, const char* title) {
  RECT r = *r0, q; int i, x, n = 0; HPEN p, op;
  fillR(d, &r, RGB(0x07, 0x0C, 0x09)); DrawEdge(d, &r, EDGE_SUNKEN, BF_RECT); InflateRect(&r, -2, -2);
  for (i = 1; i < 10; i++) { q = r; q.left = r.left + (r.right - r.left) * i / 10; q.right = q.left + 1; fillR(d, &q, RGB(0x12, 0x24, 0x18)); }
  for (i = 1; i < 6; i++) { q = r; q.top = r.top + (r.bottom - r.top) * i / 6; q.bottom = q.top + 1; fillR(d, &q, i == 3 ? RGB(0x1c, 0x3a, 0x26) : RGB(0x12, 0x24, 0x18)); }
  SaveDC(d); IntersectClipRect(d, r.left, r.top, r.right, r.bottom);
  for (i = 0; i < 32; i++) {
    double a, cyc, ph; int w = r.right - r.left, hh = r.bottom - r.top, cy = (r.top + r.bottom) / 2; POINT pts[256]; int np = 0;
    if (!v[i][1] || (ch >= 0 && v[i][2] != ch)) continue;
    n++; a = (v[i][1] > 4095 ? 1 : v[i][1] / 4095.0) * hh * .45; cyc = pow(2, (v[i][3] - 60) / 12.0) * 4; if (cyc < .5) cyc = .5; if (cyc > 60) cyc = 60; ph = t * 6 + i;
    for (x = 0; x <= 255; x++) { pts[np].x = r.left + x * w / 255; pts[np].y = cy - (int)(a * sin(2 * 3.14159265 * cyc * x / 255 + ph)); np++; }
    p = CreatePen(PS_SOLID, ch >= 0 ? 1 : 2, CHC[v[i][2] & 15]); op = (HPEN)SelectObject(d, p); Polyline(d, pts, np); SelectObject(d, op); DeleteObject(p);
  }
  RestoreDC(d, -1);
  { char tt[64]; sprintf(tt, "%s   %d %s", title, n, n == 1 ? "voice" : "voices"); q = r; q.left += 8; q.top += 4; SelectObject(d, fUiB); SetBkMode(d, TRANSPARENT);
    SetTextColor(d, ch >= 0 ? CHC[ch] : RGB(0x9f, 0xb8, 0xa6)); DrawTextA(d, tt, -1, &q, DT_LEFT | DT_TOP | DT_SINGLELINE); }
}
static void scDraw(HDC d) {
  static int v[32][4], box[8] = {0, 1, 2, 3, 4, 5, 6, 7}; static DWORD heard[16]; DWORD now_ = GetTickCount(); int i, j; double t = timeGetTime() / 1000.0;
  EnterCriticalSection(&cs); memcpy(v, vxs, sizeof v); LeaveCriticalSection(&cs);
  if (vxOld) { RECT q = scBig; fillR(d, &q, RGB(0x07, 0x0C, 0x09)); SetTextColor(d, RGB(0xff, 0x9b, 0x8a)); SelectObject(d, fUiB);
    DrawTextA(d, "The scopes need Rosetta 0.49J or newer on the S2000.", -1, &q, DT_CENTER | DT_VCENTER | DT_SINGLELINE); return; }
  scBox(d, &scBig, -1, v, t, "ALL 32 VOICES");
  for (i = 0; i < 32; i++) if (v[i][1]) heard[v[i][2] & 15] = now_;
  for (i = 0; i < 16; i++) if (heard[i] == now_) {                  /* a channel that sounds keeps its box, and 5 s longer; a new one gets the box that is quiet the longest */
    int b = 0; for (j = 0; j < 8 && box[j] != i; j++) if (now_ - heard[box[j]] >= now_ - heard[box[b]]) b = j;
    if (j == 8 && now_ - heard[box[b]] > 5000) box[b] = i;
  }
  for (j = 0; j < 8; j++) { char tt[16]; sprintf(tt, "CH %d", box[j] + 1); scBox(d, &scCh[j], box[j], v, t, tt); }
}

/* ================================ the four pages ================================ */
static void rkLayout(int w, int h); static void rkDraw(HDC d); static int rkDown(POINT pt, int right); static int rkMove(POINT pt); static void rkUp(void); static int rkWheel(POINT pt, int s);
static void p3Layout(int w, int h) { if (pageNo == 13) rkLayout(w, h); if (pageNo == 4) mLayout(w, h); if (pageNo == 5) bLayout(w, h); if (pageNo == 6) dLayout(w, h); if (pageNo == 7) scLayout(w, h); }
static void p3Draw(HDC d) { if (pageNo == 4) { xpBtn(d, &undoR, "Undo all", 0); mDraw(d); } if (pageNo == 5) bDraw(d); if (pageNo == 6) dDraw(d); if (pageNo == 7) scDraw(d); if (pageNo == 13) rkDraw(d); }
static int p3Down(POINT pt, int right) { return pageNo == 13 ? rkDown(pt, right) : pageNo == 4 ? mDown(pt, right) : pageNo == 5 ? bDown(pt, right) : pageNo == 6 ? dDown(pt, right) : 0; }
static int p3Move(POINT pt) {
  if (pageNo == 4 && mDrag >= 0) { mSetX(mDrag, pt.x); return 1; }
  if (pageNo == 5 && (bDragK >= 0 || bDragN >= 0)) { bMove(pt); return 1; }
  if (pageNo == 6 && dDragK >= 0) { dMove(pt); return 1; }
  if (pageNo == 13) return rkMove(pt);
  return 0;
}
static void p3Up(void) { mDrag = -1; if (pageNo == 13) rkUp(); else bUp(); dDragK = -1; }
static int p3Wheel(POINT pt, int s) { return pageNo == 13 ? rkWheel(pt, s) : pageNo == 4 ? mWheel(pt, s) : pageNo == 5 ? bWheel(pt, s) : pageNo == 6 ? dWheel(pt, s) : 0; }
static void p3Init(void) { int i; for (i = 0; i < 4; i++) bRead(i, FIRST[i]); dDemo(); CreateThread(NULL, 0, clockThread, NULL, 0, NULL); }
