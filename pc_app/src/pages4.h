/* Rosetta PC: the PADS and XY PAD tabs of the colour panel's home page (s2000_panel/page.h), and SAVE / LOAD for the ANALOG
   page's patches. Drawn by the app. Included once by rosetta_pc.c after pages3.h. */

static void hueRgb(int hue, COLORREF* c) {                  /* hsl(hue, 85%, 55%), as the phone lights its pads */
  double h = ((hue % 360) + 360) % 360 / 60.0, s = .85, l = .55, q = l + s - l * s, p = 2 * l - q, rgb[3]; int k;
  for (k = 0; k < 3; k++) {
    double t = h / 6 + (1 - k) / 3.0; if (t < 0) t += 1; if (t > 1) t -= 1;
    rgb[k] = t < 1 / 6.0 ? p + (q - p) * 6 * t : t < .5 ? q : t < 2 / 3.0 ? p + (q - p) * (2 / 3.0 - t) * 6 : p;
  }
  *c = RGB((int)(rgb[0] * 255), (int)(rgb[1] * 255), (int)(rgb[2] * 255));
}
static const char* NOTEN[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

/* ================================ PADS ================================ */
/* 16 pads, banks A..D (C1 up, as an MPC), FULL LEVEL, 16 LEVELS (the last pad's note at 16 loudnesses), HOLD (a pad rings on
   after you let go, until the next hit with nothing held takes its place). Higher on the pad = louder. Keys Z X C V / A S D F /
   Q W E R / 1 2 3 4 are the four rows, bottom up; Shift = full. */
static RECT pdR[16], pdBankR[4], pdFullR, pdLevR, pdHoldR, pdChR;
static int pdBank = 0, pdFull = 0, pdLev = 0, pdLatch = 0, pdSrc = 36, pdMouse = -1;
typedef struct { int on, n, ch, up, hue; } PadHit;
static PadHit pdOn[16];
static const char PADKEYS[] = "ZXCVASDFQWER1234";
static int padNote(int i) { return pdLev ? pdSrc : 36 + pdBank * 16 + i; }
static void padOff(int i, int stop) {
  PadHit* p = &pdOn[i]; if (!p->on) return;
  if (pdLatch && !stop) { p->up = 1; return; }
  p->on = 0; m3(0x80 | p->ch, p->n, 0);
}
static void padFree(int sameN, int sameCh) { int i; for (i = 0; i < 16; i++) if (pdOn[i].on && pdOn[i].up && (sameN < 0 || (pdOn[i].n == sameN && pdOn[i].ch == sameCh))) padOff(i, 1); }
static void padHit(int i, int v) {
  int n = padNote(i), k, held = 0;
  padOff(i, 1);
  for (k = 0; k < 16; k++) if (pdOn[k].on && !pdOn[k].up) held = 1;
  if (held) padFree(n, chan); else padFree(-1, 0);
  if (pdLev) v = (i + 1) * 8 - 1; else { pdSrc = n; if (pdFull) v = 127; }
  pdOn[i].on = 1; pdOn[i].n = n; pdOn[i].ch = chan; pdOn[i].up = 0; pdOn[i].hue = 130 - v;
  m3(0x90 | chan, n, v);
}
static void padsAllOff(void) { int i; for (i = 0; i < 16; i++) padOff(i, 1); }
static void pdLayout(int w, int h) {
  int top = 44 + 14, x = 24, i, side, gx, gy, cell;
  for (i = 0; i < 4; i++) { SetRect(&pdBankR[i], x, top, x + 54, top + 30); x += 60; }
  x += 16; SetRect(&pdFullR, x, top, x + 110, top + 30); x += 118; SetRect(&pdLevR, x, top, x + 110, top + 30); x += 118;
  SetRect(&pdHoldR, x, top, x + 80, top + 30); x += 96; SetRect(&pdChR, x, top, x + 80, top + 30);
  side = h - (top + 44) - 44; if (side > w - 48) side = w - 48; cell = side / 4; side = cell * 4;
  gx = (w - side) / 2; gy = top + 44;
  for (i = 0; i < 16; i++) { int r = 3 - i / 4, c = i % 4; SetRect(&pdR[i], gx + c * cell + 5, gy + r * cell + 5, gx + (c + 1) * cell - 5, gy + (r + 1) * cell - 5); }
}
static void pdDraw(HDC d) {
  int i; char t[24];
  for (i = 0; i < 4; i++) { sprintf(t, "%c", 'A' + i); xpBtn(d, &pdBankR[i], t, pdBank == i ? 2 : 0); }
  xpBtn(d, &pdFullR, "FULL LEVEL", pdFull ? 2 : 0); xpBtn(d, &pdLevR, "16 LEVELS", pdLev ? 2 : 0); xpBtn(d, &pdHoldR, "HOLD", pdLatch ? 2 : 0);
  sprintf(t, "CH %d", chan + 1); xpBtn(d, &pdChR, t, 0);
  for (i = 0; i < 16; i++) {
    RECT r = pdR[i], a; COLORREF c = RGB(0x3A, 0x3A, 0x3A); int n = padNote(i);
    if (pdOn[i].on) hueRgb(pdOn[i].hue, &c);
    rrect(d, &r, c, pdOn[i].on ? RGB(0xFF, 0xFF, 0xFF) : RGB(0x22, 0x22, 0x22), 10);
    SetBkMode(d, TRANSPARENT); SetTextColor(d, pdOn[i].on ? RGB(0, 0, 0) : RGB(0xE0, 0xE0, 0xE0));
    a = r; a.left += 10; a.top += 8; SelectObject(d, fUiB); sprintf(t, "%c%02d", 'A' + pdBank, i + 1); DrawTextA(d, t, -1, &a, DT_LEFT | DT_TOP | DT_SINGLELINE);
    a = r; a.right -= 10; a.bottom -= 8; SelectObject(d, fUi);
    if (pdLev) sprintf(t, "%d", (i + 1) * 8 - 1); else sprintf(t, "%s%d", NOTEN[n % 12], n / 12 - 2);
    DrawTextA(d, t, -1, &a, DT_RIGHT | DT_BOTTOM | DT_SINGLELINE);
  }
}
static int pdDown(POINT pt, int right) {                 /* 1 = it was ours */
  int i;
  for (i = 0; i < 4; i++) if (PtInRect(&pdBankR[i], pt)) { pdBank = i; return 1; }
  if (PtInRect(&pdFullR, pt)) { pdFull ^= 1; return 1; }
  if (PtInRect(&pdLevR, pt)) { pdLev ^= 1; return 1; }
  if (PtInRect(&pdHoldR, pt)) { pdLatch ^= 1; if (!pdLatch) padFree(-1, 0); return 1; }
  if (PtInRect(&pdChR, pt)) { padsAllOff(); chan = (chan + (right ? 15 : 1)) & 15; return 1; }
  for (i = 0; i < 16; i++) if (PtInRect(&pdR[i], pt)) {
    double f; if (right) return 1;                                  /* the right button plays nothing: its way up would not stop it */
    f = (double)(pt.y - pdR[i].top) / (pdR[i].bottom - pdR[i].top); if (f < 0) f = 0; if (f > 1) f = 1;
    pdMouse = i; padHit(i, (int)(127 - 80 * f + .5)); return 1;
  }
  return 0;
}
static void pdUp(void) { if (pdMouse >= 0) { padOff(pdMouse, 0); pdMouse = -1; } }
static int pdKey(WPARAM k, int down, int shift) {          /* 1 = it was a pad key */
  const char* p = k ? strchr(PADKEYS, (int)k) : NULL; int i;
  if (!p) return 0;
  i = (int)(p - PADKEYS);
  if (down) padHit(i, shift ? 127 : 100); else padOff(i, 0);
  return 1;
}

/* ================================ XY PAD ================================ */
/* Two CCs at once: sideways and up. The effect above it = the S2000's effect for the program (CC 102, as on the phone). */
static const int XYCC[13] = {103, 104, 105, 106, 107, 20, 21, 22, 23, 24, 25, 1, 7};
static const char* XYN[13] = {"FX wet", "FX time", "FX feedback", "FX rate", "FX input", "Synth CC 20", "Synth CC 21", "Synth CC 22",
                              "Synth CC 23", "Synth CC 24", "Synth CC 25", "Mod wheel", "Volume"};
static RECT xyR, xyCxR, xyCyR, xyChR, xyFxR, xyFxOnR;
static int xyCx = 0, xyCy = 1, xyHeld = 0, xySx = -1, xySy = -1, xyVx = 64, xyVy = 64; static DWORD xyT;
static double xyPx = .5, xyPy = .5;
/* the effect list, read by the worker: INQUIRY page 4 (src/rosetta_fxpage.asm) */
static char fxName[64][12]; static volatile int fxCount = 0, fxCur = 0, fxLast = 1, fxWant = 0; static DWORD fxHot = 0, fxAsked = 0;
static void xyLayout(int w, int h) {
  int top = 44 + 14, side = h - top - 44 - 90;
  SetRect(&xyFxR, 24, top, 24 + 300, top + 30); SetRect(&xyFxOnR, 24 + 308, top, 24 + 378, top + 30);
  SetRect(&xyChR, 24 + 394, top, 24 + 474, top + 30);
  if (side > w - 48) side = w - 48;
  SetRect(&xyR, (w - side) / 2, top + 42, (w - side) / 2 + side, top + 42 + side);
  SetRect(&xyCxR, xyR.left, xyR.bottom + 12, xyR.left + side / 2 - 6, xyR.bottom + 42);
  SetRect(&xyCyR, xyR.left + side / 2 + 6, xyR.bottom + 12, xyR.right, xyR.bottom + 42);
}
static void xyDraw(HDC d) {
  char t[48]; RECT r = xyR; int i, x, y; HPEN p, op;
  if (fxCount > 0) { int c = fxCur; sprintf(t, "EFFECT: %s", c > 0 && c < fxCount ? fxName[c] : "No effect"); }
  else strcpy(t, "EFFECT: asking the S2000...");
  xpBtn(d, &xyFxR, t, 0); xpBtn(d, &xyFxOnR, fxCur > 0 ? "ON" : "OFF", fxCur > 0 ? 2 : 0);
  sprintf(t, "CH %d", chan + 1); xpBtn(d, &xyChR, t, 0);
  rrect(d, &r, RGB(0x36, 0x38, 0x3C), RGB(0x22, 0x22, 0x22), 8);
  p = CreatePen(PS_SOLID, 1, RGB(0x4A, 0x4C, 0x50)); op = (HPEN)SelectObject(d, p);
  for (i = 1; i < 4; i++) { x = r.left + (r.right - r.left) * i / 4; y = r.top + (r.bottom - r.top) * i / 4;
    MoveToEx(d, x, r.top + 2, NULL); LineTo(d, x, r.bottom - 2); MoveToEx(d, r.left + 2, y, NULL); LineTo(d, r.right - 2, y); }
  SelectObject(d, op); DeleteObject(p);
  x = r.left + (int)(xyPx * (r.right - r.left)); y = r.top + (int)(xyPy * (r.bottom - r.top));
  ring(d, x, y, 16, RGB(0xFF, 0xFF, 0xFF), xyHeld ? RGB(0xFF, 0xA7, 0x26) : RGB(0xC0, 0x80, 0x20), 2);
  SetBkMode(d, TRANSPARENT); SetTextColor(d, RGB(0xC8, 0xC8, 0xC8)); SelectObject(d, fUi);
  sprintf(t, "%s  %d  ->", XYN[xyCx], xyVx); { RECT a = r; a.left += 10; a.bottom -= 8; DrawTextA(d, t, -1, &a, DT_LEFT | DT_BOTTOM | DT_SINGLELINE); }
  sprintf(t, "^  %s  %d", XYN[xyCy], xyVy); { RECT a = r; a.left += 10; a.top += 8; DrawTextA(d, t, -1, &a, DT_LEFT | DT_TOP | DT_SINGLELINE); }
  sprintf(t, "Sideways: %s  (click = next)", XYN[xyCx]); xpBtn(d, &xyCxR, t, 0);
  sprintf(t, "Up and down: %s", XYN[xyCy]); xpBtn(d, &xyCyR, t, 0);
}
static void xySend(int force) {
  if (!force && GetTickCount() - xyT < 20) return;
  xyT = GetTickCount();
  if (xyVx != xySx) { xySx = xyVx; m3(0xB0 | chan, XYCC[xyCx], xyVx); }
  if (xyVy != xySy) { xySy = xyVy; m3(0xB0 | chan, XYCC[xyCy], xyVy); }
}
static void xyAt(POINT pt) {
  double x = (double)(pt.x - xyR.left) / (xyR.right - xyR.left), y = (double)(pt.y - xyR.top) / (xyR.bottom - xyR.top);
  x = x < 0 ? 0 : x > 1 ? 1 : x; y = y < 0 ? 0 : y > 1 ? 1 : y;
  xyPx = x; xyPy = y; xyVx = (int)(x * 127 + .5); xyVy = (int)((1 - y) * 127 + .5); xySend(0);
}
static void fxPick(int n) {
  if (fxCount <= 1) return;
  n = (n % fxCount + fxCount) % fxCount;
  fxHot = GetTickCount(); fxCur = n; if (n) fxLast = n;
  m3(0xB0 | chan, 102, (n * 128 + fxCount - 1) / fxCount);
}
static int xyDown(POINT pt, int right) {
  if (PtInRect(&xyR, pt)) { if (!right) { xyHeld = 1; xyAt(pt); } return 1; }
  if (PtInRect(&xyCxR, pt)) { xyCx = (xyCx + (right ? 12 : 1)) % 13; if (xyCx == xyCy) xyCx = (xyCx + (right ? 12 : 1)) % 13; xySx = -1; return 1; }
  if (PtInRect(&xyCyR, pt)) { xyCy = (xyCy + (right ? 12 : 1)) % 13; if (xyCy == xyCx) xyCy = (xyCy + (right ? 12 : 1)) % 13; xySy = -1; return 1; }
  if (PtInRect(&xyChR, pt)) { chan = (chan + (right ? 15 : 1)) & 15; xySx = xySy = -1; return 1; }
  if (PtInRect(&xyFxR, pt)) { fxPick(fxCur + (right ? -1 : 1)); return 1; }
  if (PtInRect(&xyFxOnR, pt)) { fxPick(fxCur ? 0 : (fxLast > 0 ? fxLast : 1)); return 1; }
  return 0;
}
static int xyMove(POINT pt) { if (!xyHeld) return 0; xyAt(pt); return 1; }
static void xyUp(void) { if (xyHeld) { xyHeld = 0; xySend(1); } }
/* worker side: the list once, then which one plays, every 1.5 s while the tab is open */
static int fxPage(int n, uint8_t b[36]) { uint8_t cdb[6] = {0x12, 0x12, 4, (uint8_t)n, 36, 0}; int got = 0, t;
  for (t = 0; t < 10; t++) { if (scsi_cmd(&link, cdb, 6, NULL, 0, b, 36, &got) == 0 && got == 36) return 1; Sleep(2); } return 0; }
static void fxWork(void) {
  uint8_t b[36]; int n, c, k;
  if (!fxWant || GetTickCount() - fxAsked < 1500) return;
  fxAsked = GetTickCount();
  if (relayHost[0] && !rawRelay) return;                                 /* the relay has its own /fx; not wired here */
  if (!fxPage(0, b) || b[0] != 'F') { fxCount = 0; return; }
  if (!fxCount) {
    n = b[2] > 64 ? 64 : b[2];
    for (k = 0; k < n; k++) { uint8_t e[36]; midiPump(); if (!fxPage(k, e) || e[0] != 'F') { fxCount = 0; return; }
      for (c = 0; c < 8; c++) fxName[k][c] = e[23 + c] >= 32 && e[23 + c] < 127 ? (char)e[23 + c] : ' ';
      fxName[k][8] = 0; for (c = 7; c >= 0 && fxName[k][c] == ' '; c--) fxName[k][c] = 0; }
    fxCount = n;
  }
  if (GetTickCount() - fxHot > 1500) { fxCur = b[1]; if (b[1]) fxLast = b[1]; }
  PostMessage(win, WM_FRESH, 0, 0);
}

/* ================================ ANALOG: SAVE / LOAD a patch ================================ */
/* A patch = every knob, cable and amount of the ANALOG page, as a text file in "patches" next to the .exe:
   one line "K VALUE" per page key (20..43 knobs, 44..57 amounts, 58..71 which output feeds each input). */
static RECT aSaveR, aLoadR, aUndo1R, aHoldR;
static void exeDir(char* to, int room, const char* sub) {
  char* p; GetModuleFileNameA(NULL, to, (DWORD)room); p = strrchr(to, '\\'); if (p) p[1] = 0; else to[0] = 0;
  if (sub) { strncat(to, sub, (size_t)room - strlen(to) - 1); CreateDirectoryA(to, NULL); }
}
static void aSave(HWND h) {
  char dir[MAX_PATH], file[MAX_PATH] = ""; OPENFILENAMEA f; FILE* o; int k;
  if (kItem < 0) { setStatus("Pick a program first."); return; }
  exeDir(dir, sizeof dir, "patches");
  EnterCriticalSection(&cs); if (kItem < nProg) { const char* n = progName[kItem]; int i = 0; while (n[i] && i < 40) { file[i] = n[i] == ' ' ? '_' : n[i]; i++; } file[i] = 0; } LeaveCriticalSection(&cs);
  memset(&f, 0, sizeof f); f.lStructSize = sizeof f; f.hwndOwner = h; f.lpstrFilter = "Rosetta patch (*.rpatch)\0*.rpatch\0"; f.lpstrFile = file;
  f.nMaxFile = sizeof file; f.lpstrInitialDir = dir; f.lpstrDefExt = "rpatch"; f.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
  if (!GetSaveFileNameA(&f)) return;
  if (!(o = fopen(file, "w"))) { setStatus("Couldn't write that file."); return; }
  makeView();
  fprintf(o, "ROSETTA ANALOG PATCH 1\n");
  for (k = 20; k < 44; k++) fprintf(o, "%d %d\n", k, apv(&view, k - 20));
  for (k = 44; k < 58; k++) fprintf(o, "%d %d\n", k, aAmtOf(&view, k - 44));
  for (k = 58; k < 72; k++) if (AI[k - 58].src >= 0) fprintf(o, "%d %d\n", k, aSrcOf(&view, k - 58));
  k = ferror(o); k |= fclose(o);
  setStatus(k ? "Windows couldn't write the whole file: is the disk full?" : "Patch saved. Load patch puts it on any program.");
}
static void aLoad(HWND h) {
  char dir[MAX_PATH], file[MAX_PATH] = "", line[64]; OPENFILENAMEA f; FILE* in; int k, v, n = 0; char nm[16];
  if (kItem < 0) { setStatus("Pick a program first."); return; }
  strcpy(nm, progName[kItem]);
  exeDir(dir, sizeof dir, "patches");
  memset(&f, 0, sizeof f); f.lStructSize = sizeof f; f.hwndOwner = h; f.lpstrFilter = "Rosetta patch (*.rpatch)\0*.rpatch\0"; f.lpstrFile = file;
  f.nMaxFile = sizeof file; f.lpstrInitialDir = dir; f.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
  if (!GetOpenFileNameA(&f)) return;
  if (kItem < 0 || kWait() || strcmp(nm, progName[kItem])) { setStatus("Another program was picked on the S2000 meanwhile. Load the patch again if it belongs on this one."); return; }
  if (!(in = fopen(file, "r"))) { setStatus("Couldn't read that file."); return; }
  if (!fgets(line, sizeof line, in) || strncmp(line, "ROSETTA ANALOG PATCH", 20)) { fclose(in); setStatus("That isn't a Rosetta patch."); return; }
  while (fgets(line, sizeof line, in)) if (sscanf(line, "%d %d", &k, &v) == 2) {
    if (k >= 20 && k < 44) { const AKn* p = &AP[k - 20]; setWant(k, clampi(v, p->lo, p->hi)); n++; }
    else if (k >= 44 && k < 58) { setWant(k, clampi(v, -50, 50)); n++; }
    else if (k >= 58 && k < 72 && AI[k - 58].src >= 0) { setWant(k, clampi(v, 0, 14)); n++; }
  }
  fclose(in);
  setStatus(n ? "Patch loaded onto this program. You hear it on the next note; SAVE on the S2000 keeps it." : "Nothing in that patch.");
}

/* ================================ RESAMPLE ================================ */
/* The phone's round button (s2000_panel/rs.h), on PANEL and PADS: Rosetta 0.49+ records what the S2000 plays (its FX line, mono,
   before the effect) into free sample memory and files it as "RESAMPLE nn" when you press again. Talks to its control block
   (the hi header's +5Eh points at it) with the lab SysEx F0 7D 53: 05 version, 04 peek, 03 poke. */
static RECT rsR; static volatile LONG rsCmd = 0; static volatile int rsOn = 0; static DWORD rsT0, rsPoll; static int rsBlk = 0;
static void nibs(Out* o, unsigned v, int n) { int k; for (k = n - 1; k >= 0; k--) ob(o, (int)(v >> (4 * k) & 15)); }
static int labData(int at, int len, uint8_t* to, int n) {      /* a 44h answer: nibble pairs, high first, after seg + offset */
  const uint8_t* m = sxBack + at; int k, cnt = (len - 5) / 2;
  if (len < 6 || m[1] != 0x7D || m[3] != 0x44 || cnt < 4 + n) return 0;
  for (k = 0; k < n; k++) to[k] = (uint8_t)(m[4 + 2 * (k + 4)] << 4 | m[5 + 2 * (k + 4)]);
  return 1;
}
static void labAsk(Out* o, unsigned seg, unsigned at, int n) { ob(o, 0xF0); ob(o, 0x7D); ob(o, 0x53); ob(o, 4); nibs(o, seg, 4); nibs(o, at, 4); nibs(o, (unsigned)n, 2); ob(o, 0xF7); o->msgs++; }
static int labPeek(unsigned at, int n, uint8_t* to) {
  static Out o; static Ans a;
  o.n = o.msgs = 0; labAsk(&o, 0x4000, at, n);
  if (ask(&o, &a)) return 0;
  return labData(a.at[0], a.len[0], to, n);
}
static int labPoke(unsigned at, const uint8_t* b, int n) {     /* a poke has no answer: a peek after it checks it */
  static Out o; static Ans a; uint8_t back[8]; int k;
  o.n = o.msgs = 0; ob(&o, 0xF0); ob(&o, 0x7D); ob(&o, 0x53); ob(&o, 3); nibs(&o, 0x4000, 4); nibs(&o, at, 4); nibs(&o, (unsigned)n, 2);
  for (k = 0; k < n; k++) nibs(&o, b[k], 2);
  ob(&o, 0xF7);
  ob(&o, 0xF0); ob(&o, 0x7D); ob(&o, 0x53); ob(&o, 4); nibs(&o, 0x4000, 4); nibs(&o, at, 4); nibs(&o, (unsigned)n, 2); ob(&o, 0xF7); o.msgs = 1;
  if (ask(&o, &a) || !labData(a.at[0], a.len[0], back, n)) return 0;
  return !memcmp(back, b, (size_t)n);
}
typedef struct { int st, why, idx, num; unsigned words; } RsState;
static int rsState(RsState* s) { uint8_t g[14]; if (!labPeek((unsigned)rsBlk, 14, g)) return 0; s->st = g[1]; s->why = g[3]; s->words = g[4] | g[5] << 8 | g[6] << 16 | (unsigned)g[7] << 24; s->idx = g[12]; s->num = g[13]; return 1; }
static const char* rsFind(void) {
  static Out o; static Ans a; uint8_t p[2]; const uint8_t* m; int w;
  o.n = o.msgs = 0; ob(&o, 0xF0); ob(&o, 0x7D); ob(&o, 0x53); ob(&o, 5); ob(&o, 0xF7); o.msgs = 1;
  if (ask(&o, &a)) return "The S2000 didn't answer";
  m = sxBack + a.at[0]; if (a.len[0] < 9 || m[3] != 0x45) return "The S2000 didn't answer";
  w = (m[4] << 4 | m[5]) << 8 | (m[6] << 4 | m[7]);
  if (w < 0x49) return "RESAMPLE needs Rosetta 0.49 or newer on the S2000.";
  if (!labPeek(0x5E, 2, p)) return "The S2000 didn't answer";
  rsBlk = p[0] | p[1] << 8; if (rsBlk < 0x100 || rsBlk > 0x4400) return "This Rosetta build has no on-board RESAMPLE.";
  return NULL;
}
static void rsWork(void) {
  LONG c = InterlockedExchange(&rsCmd, 0); RsState r; char s[200]; const char* why; int i; static const uint8_t one = 1, two = 2, sixty4 = 64, zero4[4] = {0, 0, 0, 0};
  if (relayHost[0] && !rawRelay && c) { setStatus("RESAMPLE works on a SCSI card only, not through the relay."); return; }
  if (c == 1) {
    if ((why = rsFind())) { setStatus(why); return; }
    if (!rsState(&r)) { setStatus("The S2000 didn't answer"); return; }
    if (r.st == 1) { rsOn = 1; rsT0 = GetTickCount(); setStatus("It is already recording: press again to stop."); return; }
    if (!labPoke((unsigned)rsBlk + 2, &sixty4, 1) || !labPoke((unsigned)rsBlk + 8, zero4, 4) || !labPoke((unsigned)rsBlk, &one, 1)) { setStatus("The S2000 didn't take it: try again."); return; }
    for (i = 0; i < 20; i++) { pumpSleep(120); if (rsState(&r) && (r.st == 1 || r.st == 4)) break; }
    if (r.st == 4) { static const char* W[4] = {"The S2000 could not start.", "Leave the S2000's REC page first.", "Switch REV off first.", "The S2000 has no room for another sample."}; setStatus(W[r.why >= 0 && r.why < 4 ? r.why : 0]); return; }
    if (r.st != 1) { setStatus("The S2000 did not start recording."); return; }
    rsOn = 1; rsT0 = rsPoll = GetTickCount(); setStatus("Recording what the S2000 plays (mono, before the effect). Play! Press RESAMPLE again to stop.");
  } else if (c == 2 && rsOn) {
    labPoke((unsigned)rsBlk, &two, 1);
    for (i = 0; i < 40; i++) { pumpSleep(150); if (rsState(&r) && r.st != 1) break; }
    rsOn = 0;
    if (r.st == 2) sprintf(s, "Done: RESAMPLE %02d, %.1f s, is sample %d in the S2000's memory. Your sounds stay as they were.", r.num - 1 ? r.num - 1 : 99, r.words / 44100.0, r.idx + 1);
    else if (r.st == 3) strcpy(s, r.why == 1 ? "The S2000 was busy (a disk load?) and fell behind: nothing was made." : r.why == 2 ? "The S2000 would not file the sample (too many samples?)." : "Too short (under 0.3 s): nothing was made.");
    else strcpy(s, "The S2000 did not answer: press again.");
    setStatus(s);
  } else if (rsOn && GetTickCount() - rsPoll > 3000) {
    rsPoll = GetTickCount();
    if (rsState(&r) && r.st != 1) { rsOn = 0; if (r.st == 2) { sprintf(s, "It filled the free memory: RESAMPLE %02d, %.1f s, is sample %d.", r.num - 1 ? r.num - 1 : 99, r.words / 44100.0, r.idx + 1); setStatus(s); } else setStatus("Recording stopped."); }
  }
  if (c) PostMessage(win, WM_FRESH, 0, 0);
}
static void rsDraw(HDC d) {
  char t[32]; RECT r = rsR;
  if (r.right <= r.left) return;
  if (rsOn) { DWORD s = (GetTickCount() - rsT0) / 1000; sprintf(t, "STOP %lu:%02lu", (unsigned long)(s / 60), (unsigned long)(s % 60)); }
  else strcpy(t, "RESAMPLE");
  rrect(d, &r, rsOn ? RGB(0xD2, 0x3B, 0x2E) : RGB(0xFF, 0xFF, 0xFF), RGB(0xD2, 0x3B, 0x2E), 6);
  ring(d, r.left + 16, (r.top + r.bottom) / 2, 5, rsOn ? RGB(0xFF, 0xFF, 0xFF) : RGB(0xD2, 0x3B, 0x2E), rsOn ? RGB(0xFF, 0xFF, 0xFF) : RGB(0xD2, 0x3B, 0x2E), 1);
  SetBkMode(d, TRANSPARENT); SetTextColor(d, rsOn ? RGB(0xFF, 0xFF, 0xFF) : RGB(0xD2, 0x3B, 0x2E)); SelectObject(d, fUiB); r.left += 26;
  DrawTextA(d, t, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}
static int rsDown(POINT pt) {
  if (!PtInRect(&rsR, pt)) return 0;
  if (!rsOn && (isoBusy || rcBusy)) { mkTell(isoBusy ? "SEND is running: wait until it is done." : "The S2000's samples are coming in: wait until that is done."); return 1; }
  InterlockedExchange(&rsCmd, rsOn ? 2 : 1); SetEvent(qWake); return 1; }
/* ================================ the 303's SLIDE ================================ */
/* The phone's 303 page gives its sound three program bytes (page_303.html, NEED): Mono Legato on (+48h), glide rate 40 (+6Eh, about 0.1 s an
   octave), the program's own glide off (+70h: CC 65 decides). Here the program that plays on the 303's channel gets them at PLAY. At STOP,
   at closing and when another program is picked it gets its own back, so the same sound still plays chords on the other pages.
   MULTI mode is left alone: its parts play copies of the programs. */
static const uint8_t SLAT[3] = {0x48, 0x6E, 0x70}, SLON[3] = {1, 40, 0};
static int slLook(int i, uint8_t id[14], uint8_t v[3]) {      /* program i: name, number, MIDI channel, and the three bytes. 0 = it says no, -1 = no answer. An i past the end gives the last program */
  static Out o; static Ans a; uint8_t g[3];
  o.n = o.msgs = a.n = 0; mPart(&o, 0x27, i, 0, 3, 14); mPart(&o, 0x27, i, 0, 0x48, 1); mPart(&o, 0x27, i, 0, 0x6E, 3);
  if (ask(&o, &a)) return a.n == o.msgs ? 0 : -1;
  if (!piece(&a, 0, 14, id) || !piece(&a, 1, 1, v) || !piece(&a, 2, 3, g)) return 0;
  v[1] = g[0]; v[2] = g[2]; return 1;
}
static int slPut(int i, const uint8_t from[3], const uint8_t to[3]) {
  static Out o; static Ans a; int k; o.n = o.msgs = 0;
  for (k = 0; k < 3; k++) if (from[k] != to[k]) mPut(&o, 0x28, i, 0, SLAT[k], to + k, 1);
  return !o.msgs || !ask(&o, &a);
}
static int slFind(uint8_t id[14], uint8_t v[3]) {           /* the program that plays the 303's channel, -1 = none, -2 = no answer */
  static Out o; static Ans a; uint8_t p[3], no, multi; int i, n, r;
  o.n = o.msgs = 0; labAsk(&o, 0, 0x74FA, 3); labAsk(&o, 0, 0x758A, 1); labAsk(&o, 0, 0x7A2A, 1);
  if (ask(&o, &a) || !labData(a.at[0], a.len[0], p, 3) || !labData(a.at[1], a.len[1], &no, 1) || !labData(a.at[2], a.len[2], &multi, 1)) return -2;
  if (multi) return -1;
  i = ((p[1] | p[2] << 8) - 0xB0D0) / 2;                    /* the OS's own look-up: how many have the picked number, and the first one's place in its list */
  for (n = p[0]; i >= 0 && n > 0 && i < 256; n--, i++) { if ((r = slLook(i, id, v)) < 0) return -2; if (r && id[12] == no && (id[13] == bCh || id[13] == 0xFF)) return i; }
  return -1;
}
static DWORD slMiss = 0;                                    /* when slBack got no answer */
static void slBack(void) {                                  /* its own bytes again, if it is still there and they are still ours */
  static Out o; static Ans a; uint8_t id[14], v[3], to[3], n; int i, k, t, r;
  for (t = 0; t < 3; t++, pumpSleep(50)) {
    r = slLook(i = slItem, id, v);
    if (!r || (r > 0 && memcmp(id, slId, 13))) {            /* a SEND may have moved it in the list, or it is gone. Count them: past the end the S2000 answers with its last program */
      o.n = o.msgs = 0; labAsk(&o, 0, 0x74F4, 1); if (ask(&o, &a) || !labData(a.at[0], a.len[0], &n, 1)) continue;
      for (r = 0, i = 0; i < n; i++) { r = slLook(i, id, v); if (r < 0 || (r && !memcmp(id, slId, 13))) break; }
      if (i >= n) r = 0;
    }
    if (!r) break;
    if (r < 0) continue;
    for (k = 0; k < 3; k++) to[k] = v[k] == SLON[k] ? slOwn[k] : v[k];
    if (slPut(i, v, to)) break;
  }
  if (t < 3) slItem = -1; else slMiss = GetTickCount();     /* no answer (a disk load?): it stays noted, slideWork tries again */
}
static void slideWork(void) {
  static int link_ = 0, ran = 0, looks = 0, miss = 0, away = 0; static char seen[17]; static DWORD at; char lcd[17]; uint8_t id[14], v[3]; int i = -1, run = bRun && osVer != -1;      /* without Rosetta no note gets there */
  if (link_ != linkNo) { link_ = linkNo; ran = 0; away = 1; }                                       /* maybe it was off: its programs are fresh then */
  if (run) {
    EnterCriticalSection(&cs); memcpy(lcd, glass.text, 16); LeaveCriticalSection(&cs); lcd[12] = 0; lcd[16] = (char)bCh;      /* [12] = the * of what comes in */
    if (!ran || memcmp(lcd, seen, 17)) { memcpy(seen, lcd, 17); looks = 2; miss = 0; }                       /* PLAY, or the S2000 shows something else: look, and once more when it is done with it */
    if (!looks || (ran && GetTickCount() - at < (miss > 1 ? 3000u : 500u))) return;
    ran = 1; looks--; at = GetTickCount(); i = slFind(id, v);
    if (i == -2) { looks = ++miss < 6 ? 2 : 0; return; }    /* no answer: again soon, then every 3 s for a while */
    miss = 0;
    if (!away && i >= 0 && i == slItem && !memcmp(id, slId, 13)) return;
  } else ran = 0;
  away = 0;
  if (slItem >= 0) {
    if (run || GetTickCount() - slMiss > 4000) slBack();
    if (slItem >= 0) { looks = 1; return; }
    if (i >= 0 && slLook(i, id, v) < 1) i = -1;
  }
  if (i >= 0) { memcpy(slOwn, v, 3); memcpy(slId, id, 14); slItem = i; if (!slPut(i, v, SLON)) { away = 1; looks = 2; } }      /* not taken: once more */
}
