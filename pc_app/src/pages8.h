/* Rosetta PC: the RACK page (Looney + OG, ReBirth style). The 303 and the drums in one rack on ONE clock: PLAY starts both on
   step 1, one TEMPO, one SWING (the drums' own), so they never drift apart.
   SYNC: MASTER = the rack's own clock (CLOCK OUT can send it, 24 ppqn + start / stop, to a MIDI out: other gear follows).
         SLAVE  = follow a MIDI in: a DAW (loopMIDI etc.) or a drum machine. 24 ppqn clock, START, STOP, CONTINUE and song position;
                  the rack keeps the host's place even while it is stopped, so PLAY joins in time.
   The pattern data is the 303 and DRUMS pages' own: edit here or there. Included once by rosetta_pc.c after pages7.h. */

static void showPage(int p);
static int rUseB = 1, rUseD = 1;                    /* which units PLAY starts (each unit's ON button) */
static int rSync = -1, rOut = -1;                   /* -1 = MASTER / no clock out, else a MIDI device number */
static int rInAt = -1, rOutAt = -1;                 /* the port the last click tried: the next click goes on from there, also when it did not open */
static HMIDIIN rIn; static HMIDIOUT volatile rOutH;
static volatile LONG xTicks = 0, xAt = 0, xStart = 0, xCont = 0, xStop = 0, xSpp = -1, xTickUs = 0;
static LONG xSeen = 0; static int hostRun = 0;
static int rOn = 0, rPend = -1; static uint32_t rTk = 0; static double rNext; static int64_t rPendT, rDur;
static volatile int rStepNow = -1;

static void CALLBACK rInProc(HMIDIIN h, UINT msg, DWORD_PTR inst, DWORD_PTR p1, DWORD_PTR p2) {
  static int64_t last = 0; int st = (int)(p1 & 0xFF); (void)h; (void)inst; (void)p2;
  if (msg != MIM_DATA) return;
  if (st == 0xF8) {
    int64_t t = usNow();
    if (last) { int64_t dt = t - last; if (dt > 4000 && dt < 130000) { LONG o = xTickUs; InterlockedExchange(&xTickUs, o ? (LONG)((o * 7 + dt) / 8) : (LONG)dt); } }
    last = t; InterlockedIncrement(&xTicks);
  }
  else if (st == 0xFA) { InterlockedExchange(&xAt, xTicks); InterlockedExchange(&xStart, 1); }
  else if (st == 0xFB) InterlockedExchange(&xCont, 1);
  else if (st == 0xFC) InterlockedExchange(&xStop, 1);
  else if (st == 0xF2) InterlockedExchange(&xSpp, (LONG)(((p1 >> 8) & 0x7F) | (((p1 >> 16) & 0x7F) << 7)));   /* in 16ths */
}
static void rClk(int b) { HMIDIOUT o = rOutH; if (o) midiOutShortMsg(o, (DWORD)b); }
static void rFire(uint32_t s, int64_t at, int64_t dur) {
  if (bRun) { if (!bOn) bBegin(at); bStep(s, at, dur); }
  if (dRun) { if (!dOn) dBegin(at); dStep(s, at, dur); }
#ifdef RACKTEST
  if (mlog) { fprintf(mlog, "%lld S %u\n", (long long)at, s); fflush(mlog); }
#endif
  rStepNow = (int)(s % 16); if (pageNo == 13) PostMessage(win, WM_FRESH, 0, 0);
}
static void rTickAt(int64_t at, int64_t dur) {     /* one MIDI clock tick (24 a beat): every 6th starts a 16th, the odd ones swung */
  if (rTk % 6 == 0) { uint32_t s = rTk / 6; rPend = (int)(s & 0x7FFFFFFF); rDur = dur; rPendT = at + ((s & 1) ? dur * (int64_t)(dSw * 2 - 100) / 100 : 0); }
  rTk++;
}
static void rackTick(int64_t t) {
  int64_t dur;
  if (rSync >= 0) {
    LONG n, sp;
    if (InterlockedExchange(&xStop, 0)) { hostRun = 0; if (rRun) { rRun = 0; bRun = 0; dRun = 0; } }
    if (InterlockedExchange(&xStart, 0)) { xSeen = xAt; rTk = 0; rPend = -1; hostRun = 1; bRun = rUseB; dRun = rUseD; rRun = 1; }
    if (InterlockedExchange(&xCont, 0)) { hostRun = 1; bRun = rUseB; dRun = rUseD; rRun = 1; }
    if ((sp = InterlockedExchange(&xSpp, -1)) >= 0) { rTk = (uint32_t)sp * 6; rPend = -1; }
    n = xTicks; dur = xTickUs ? (int64_t)xTickUs * 6 : 125000;
    while (xSeen != n) { xSeen++; if (hostRun || rRun) rTickAt(t, dur); }
    if (!rRun) { if (rOn) { rOn = 0; rStepNow = -1; PostMessage(win, WM_FRESH, 0, 0); } rPend = -1; return; }
    rOn = 1;
  } else {
    if (!rRun) { if (rOn) { rOn = 0; rPend = -1; rStepNow = -1; rClk(0xFC); PostMessage(win, WM_FRESH, 0, 0); } return; }
    if (!rOn) { rOn = 1; rTk = 0; rPend = -1; rNext = (double)(t + 3000); rClk(0xFA); }
    dur = (int64_t)(15000000.0 / dBpm);
    if ((double)t - rNext > 200000) rNext = (double)t;            /* the PC slept: no burst of old steps */
    while ((double)t >= rNext) { rClk(0xF8); rTickAt((int64_t)rNext, dur); rNext += dur / 6.0; }
  }
  if (rPend >= 0 && t >= rPendT) { int s = rPend; rPend = -1; rFire((uint32_t)s, rPendT, rDur); }
}
static void rPlay(void) {
  if (rRun) { rRun = 0; bRun = 0; dRun = 0; return; }
  bRun = rUseB; dRun = rUseD; rRun = 1;
}
static double rBpmNow(void) { return rSync < 0 ? dBpm : xTickUs ? 60000000.0 / (xTickUs * 24.0) : 0; }

/* MIDI ports: click = the next one, right-click = the one before. A port another program holds won't open (most drivers). */
static void rInName(int dev, char* out) { MIDIINCAPSA c; if (midiInGetDevCapsA((UINT)dev, &c, sizeof c) == MMSYSERR_NOERROR) { memcpy(out, c.szPname, 31); out[31] = 0; } else strcpy(out, "?"); }
static void rOutName(int dev, char* out) { MIDIOUTCAPSA c; if (midiOutGetDevCapsA((UINT)dev, &c, sizeof c) == MMSYSERR_NOERROR) { memcpy(out, c.szPname, 31); out[31] = 0; } else strcpy(out, "?"); }
#ifdef RACKTEST
static void fakeSend(int b, int d1, int d2) { rInProc(0, MIM_DATA, 0, (DWORD_PTR)(b | d1 << 8 | d2 << 16), 0); if (mlog) { fprintf(mlog, "%lld H %02x %d\n", (long long)usNow(), b, d1 | d2 << 7); fflush(mlog); } }
static void fakeTicks(double bpm, double secs) { double per = 60000000.0 / (bpm * 24); int64_t t0 = usNow(), n = (int64_t)(secs * 1000000 / per), i;
  for (i = 0; i < n; i++) { while (usNow() < t0 + (int64_t)(i * per)) Sleep(0); rInProc(0, MIM_DATA, 0, 0xF8, 0); } }
static DWORD WINAPI fakeHost(LPVOID u) { (void)u; Sleep(1000); fakeTicks(130, 1); fakeSend(0xFA, 0, 0); fakeTicks(130, 4); fakeSend(0xFC, 0, 0); Sleep(800);
  fakeSend(0xF2, 4, 0); fakeSend(0xFB, 0, 0); fakeTicks(130, 2); fakeSend(0xFC, 0, 0); return 0; }
#endif
static int rNextPort(int* at, int n, int right) { int d = *at > n ? n : *at; return *at = right ? (d < 0 ? n - 1 : d - 1) : (d + 1 >= n ? -1 : d + 1); }
static void rPickIn(int right) {
#ifdef RACKTEST
  if (getenv("RACKTEST_FAKE")) { (void)right; rSync = 0; xSeen = xTicks; CreateThread(NULL, 0, fakeHost, NULL, 0, NULL); return; }
#endif
  {
  int n = (int)midiInGetNumDevs(), dev; char nm[32], m[160];
  rRun = 0; bRun = 0; dRun = 0; Sleep(5);
  if (rIn) { midiInStop(rIn); midiInReset(rIn); midiInClose(rIn); rIn = 0; }
  rSync = -1; hostRun = 0; InterlockedExchange(&xTickUs, 0);
  if (!n) { setStatus("No MIDI in on this PC: SLAVE needs one (loopMIDI makes a virtual port for a DAW)."); return; }
  dev = rNextPort(&rInAt, n, right);
  if (dev < 0) { setStatus("MASTER: the rack keeps its own time."); return; }
  rInName(dev, nm);
  if (midiInOpen(&rIn, (UINT)dev, (DWORD_PTR)rInProc, 0, CALLBACK_FUNCTION) != MMSYSERR_NOERROR) { rIn = 0; sprintf(m, "Couldn't open %s (another program may have it). Click again for the next port.", nm); setStatus(m); rSync = -1; return; }
  xSeen = xTicks; rTk = 0; midiInStart(rIn); rSync = dev;
  sprintf(m, "SLAVE to %s: the rack plays when it gets START and follows its clock. PLAY here joins in time.", nm); setStatus(m);
  }
}
static void rPickOut(int right) {
  int n = (int)midiOutGetNumDevs(), dev; char nm[32], m[160]; HMIDIOUT o = rOutH;
  rOutH = 0; if (o) { Sleep(3); midiOutReset(o); midiOutClose(o); }
  rOut = -1;
  if (!n) { setStatus("No MIDI out on this PC."); return; }
  dev = rNextPort(&rOutAt, n, right);
  if (dev < 0) { setStatus("CLOCK OUT off."); return; }
  rOutName(dev, nm);
  if (midiOutOpen(&o, (UINT)dev, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) { sprintf(m, "Couldn't open %s (another program may have it). Click again for the next port.", nm); setStatus(m); return; }
  rOut = dev; rOutH = o; sprintf(m, "CLOCK OUT to %s: 24 ppqn, START and STOP with PLAY.", nm); setStatus(m);
}

/* ---- SAVE RACK / LOAD RACK: one text file with the whole rack (all 4 303 patterns, its knobs, the drum grid, tempo, swing).
   The app also keeps rack\last.rrack next to the exe: written 10 s after a change and when it closes, read when it starts. ---- */
static void rkStepTxt(const BS* s, char* t) {
  char p[4] = ""; const int n = s->on == 1; if (n || s->p) sprintf(p, "%d", s->p);      /* a tie or a rest keeps the note and the lights under it. Older versions find a tie's slide right behind the ~ and skip the rest */
  sprintf(t, "%s%s%s%s%s%s", n ? "" : s->on ? "~" : "-", !n && s->s ? "s" : "", p, s->o > 0 ? "u" : s->o < 0 ? "d" : "", s->a ? "a" : "", n && s->s ? "s" : "");
}
static int rkSaveTo(const char* file) {
  FILE* o = fopen(file, "w"); int k, i; char t[16];
  if (!o) return 0;
  fprintf(o, "ROSETTA RACK 1\nTEMPO %.1f\nSWING %.1f\nBON %d\nBCH %d\nBPAT %d\nBLEN %d\nBKNOBS", dBpm, dSw, rUseB, bCh, bPat, bLen);
  for (k = 0; k < 8; k++) fprintf(o, " %.3f", bk[k]);
  for (k = 0; k < 4; k++) { fprintf(o, "\nPAT %d", k); for (i = 0; i < 16; i++) { rkStepTxt(&bp[k][i], t); fprintf(o, " %s", t); } }
  fprintf(o, "\nDON %d\nDCH %d\nDLEVEL %.3f\nDMUTE", rUseD, dCh, dLvl);
  for (k = 0; k < 8; k++) fprintf(o, " %d", dMute[k] ? 1 : 0);
  for (k = 0; k < 8; k++) { fprintf(o, "\nDROW %d", k); for (i = 0; i < 16; i++) fprintf(o, " %d", dv[k][i]); }
  fprintf(o, "\n"); return fclose(o) == 0;
}
static int rkLoadFrom(const char* file) {           /* -1 = not a rack file, else how many lines it used */
  FILE* in = fopen(file, "r"); char line[256], key[16]; int n = 0, k, i, v, off; double x;
  if (!in) return -1;
  if (!fgets(line, sizeof line, in) || strncmp(line, "ROSETTA RACK", 12)) { fclose(in); return -1; }
  while (fgets(line, sizeof line, in)) {
    if (sscanf(line, "%15s %n", key, &off) < 1) continue;
    if (!strcmp(key, "TEMPO") && sscanf(line + off, "%lf", &x) == 1) { dBpm = x < 40 ? 40 : x > 300 ? 300 : x; n++; }
    else if (!strcmp(key, "SWING") && sscanf(line + off, "%lf", &x) == 1) { dSw = x < 50 ? 50 : x > 75 ? 75 : x; n++; }
    else if (!strcmp(key, "BON") && sscanf(line + off, "%d", &v) == 1) { rUseB = v != 0; n++; }
    else if (!strcmp(key, "BCH") && sscanf(line + off, "%d", &v) == 1) { bCh = v & 15; n++; }
    else if (!strcmp(key, "BPAT") && sscanf(line + off, "%d", &v) == 1) { bPat = v & 3; n++; }
    else if (!strcmp(key, "BLEN") && sscanf(line + off, "%d", &v) == 1) { bLen = clampi(v, 1, 16); n++; }
    else if (!strcmp(key, "BKNOBS")) { char* p = line + off; for (k = 0; k < 8; k++) { char* e; x = strtod(p, &e); if (e == p) break; bk[k] = x < 0 ? 0 : x > 1 ? 1 : x; p = e; } n++; }
    else if (!strcmp(key, "PAT") && sscanf(line + off, "%d %n", &k, &i) == 1 && k >= 0 && k < 4) { bRead(k, line + off + i); n++; }
    else if (!strcmp(key, "DON") && sscanf(line + off, "%d", &v) == 1) { rUseD = v != 0; n++; }
    else if (!strcmp(key, "DCH") && sscanf(line + off, "%d", &v) == 1) { dCh = v & 15; n++; }
    else if (!strcmp(key, "DLEVEL") && sscanf(line + off, "%lf", &x) == 1) { dLvl = x < 0 ? 0 : x > 1 ? 1 : x; n++; }
    else if (!strcmp(key, "DMUTE")) { char* p = line + off; for (k = 0; k < 8; k++) { char* e; v = (int)strtol(p, &e, 10); if (e == p) break; dMute[k] = v != 0; p = e; } n++; }
    else if (!strcmp(key, "DROW") && sscanf(line + off, "%d %n", &k, &i) == 1 && k >= 0 && k < 8) {
      char* p = line + off + i; int j; for (j = 0; j < 16; j++) { char* e; v = (int)strtol(p, &e, 10); if (e == p) break; dv[k][j] = v == 15 || v == 12 || v == 7 ? v : v > 0 ? 12 : 0; p = e; } for (; j < 16; j++) dv[k][j] = 0; n++; }
  }
  fclose(in); return n;
}
static void rkAutoPath(char* to, int room) { exeDir(to, room, "rack"); strncat(to, "\\last.rrack", (size_t)room - strlen(to) - 1); }
static unsigned rkKept;                             /* rkSum of the rack in the file */
static unsigned rkSum(void) {                       /* a number that changes with anything rkSaveTo writes */
  const struct { const void* p; int n; } R[] = {{&dBpm, sizeof dBpm}, {&dSw, sizeof dSw}, {&dLvl, sizeof dLvl}, {&rUseB, sizeof rUseB}, {&rUseD, sizeof rUseD}, {&bCh, sizeof bCh}, {&dCh, sizeof dCh},
    {&bPat, sizeof bPat}, {&bLen, sizeof bLen}, {bk, sizeof bk}, {bp, sizeof bp}, {dMute, sizeof dMute}, {dv, sizeof dv}};
  unsigned h = 0; int i, k; for (i = 0; i < (int)(sizeof R / sizeof R[0]); i++) for (k = 0; k < R[i].n; k++) h = (h ^ ((const uint8_t*)R[i].p)[k]) * 16777619u + 1;
  return h;
}
static void rkAutoLoad(void) { char f[MAX_PATH]; rkAutoPath(f, sizeof f); rkLoadFrom(f); rkKept = rkSum(); }
static int rkAutoSave(void) {                       /* into a new file that then takes the old one's place: a crash in the middle loses nothing */
  char f[MAX_PATH], t[MAX_PATH + 8]; unsigned s = rkSum(); rkAutoPath(f, sizeof f); sprintf(t, "%s.new", f);
  if ((!rkSaveTo(t) || !MoveFileExA(t, f, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) && !rkSaveTo(f)) return 0;
  rkKept = s; return 1;
}
static void rkAutoTick(void) {                      /* 5 times a second: 10 s after the last change the rack goes to the file */
  static unsigned last; static DWORD at; unsigned s = rkSum();
  if (s != last) { last = s; at = GetTickCount(); }
  else if (s != rkKept && GetTickCount() - at >= 10000 && !rkAutoSave()) at = GetTickCount();
}
static void rkSave(HWND h) {
  char dir[MAX_PATH], file[MAX_PATH] = "my_rack"; OPENFILENAMEA f;
  exeDir(dir, sizeof dir, "rack");
  memset(&f, 0, sizeof f); f.lStructSize = sizeof f; f.hwndOwner = h; f.lpstrFilter = "Rosetta rack (*.rrack)\0*.rrack\0"; f.lpstrFile = file;
  f.nMaxFile = sizeof file; f.lpstrInitialDir = dir; f.lpstrDefExt = "rrack"; f.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
  if (!GetSaveFileNameA(&f)) return;
  setStatus(rkSaveTo(file) ? "Rack saved: all 4 303 patterns, its knobs, the drums, tempo and swing. LOAD RACK brings it back." : "Couldn't write that file.");
}
static void rkLoad(HWND h) {
  char dir[MAX_PATH], file[MAX_PATH] = ""; OPENFILENAMEA f; int n;
  exeDir(dir, sizeof dir, "rack");
  memset(&f, 0, sizeof f); f.lStructSize = sizeof f; f.hwndOwner = h; f.lpstrFilter = "Rosetta rack (*.rrack)\0*.rrack\0"; f.lpstrFile = file;
  f.nMaxFile = sizeof file; f.lpstrInitialDir = dir; f.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
  if (!GetOpenFileNameA(&f)) return;
  n = rkLoadFrom(file); if (n > 0 && rRun) { bRun = rUseB; dRun = rUseD; }          /* what runs follows the new ON / OFF buttons */
  setStatus(n < 0 ? "That isn't a Rosetta rack file." : n ? "Rack loaded. If it was playing, it plays on with the new patterns." : "Nothing in that rack file.");
}

/* ---- the page ---- */
static RECT rkSaveB, rkLoadB;
static RECT rkT, rkB, rkD, rkPlay, rkLcd, rkSyncR, rkOutR, rkBOn, rkBPat[4], rkBCh, rkBEd, rkBCell[16], rkBAcc[16], rkBSl[16];
static RECT rkDOn, rkDDemo, rkDClr, rkDCh, rkDLvl, rkDEd, rkDName[8], rkDCell[8][16], rkHelp;
static POINT rkTP[2], rkBK[7]; static int rkDrag = -1, rkY;
static const int RKB[7] = {0, 1, 2, 3, 4, 5, 7};    /* the 303 knobs shown: all but its own TEMPO (the rack has one) */
static void rkLayout(int w, int h) {
  int j, r, cw, rh, top, sv = w - 44 - 96 < 920 ? w - 44 - 96 : 920, sy = sv - 12 < 900 ? sv - 12 : 900;       /* SAVE RACK, LOAD RACK need 96 */
#ifdef RACKTEST
  if (!mlog && getenv("RACKTEST_LOG")) { mlog = fopen(getenv("RACKTEST_LOG"), "w"); if (getenv("RACKTEST_SWING")) dSw = atof(getenv("RACKTEST_SWING")); }
#endif
  SetRect(&rkT, 24, 52, w - 24, 136);
  SetRect(&rkPlay, 40, 66, 160, 122);
  rkTP[0].x = 215; rkTP[1].x = 300; rkTP[0].y = rkTP[1].y = 96;
  SetRect(&rkLcd, 350, 62, 580, 126);
  SetRect(&rkSyncR, 600, 62, sy, 90); SetRect(&rkOutR, 600, 98, sy, 126);
  SetRect(&rkSaveB, sv, 62, w - 44, 90); SetRect(&rkLoadB, sv, 98, w - 44, 126);
  SetRect(&rkB, 24, 146, w - 24, 372);
  SetRect(&rkBOn, 300, 154, 370, 180);
  for (j = 0; j < 4; j++) SetRect(&rkBPat[j], 380 + j * 44, 154, 420 + j * 44, 180);
  SetRect(&rkBCh, 562, 154, 632, 180); SetRect(&rkBEd, w - 36 - 140, 154, w - 36, 180);
  for (j = 0; j < 7; j++) { rkBK[j].x = 72 + j * 86; rkBK[j].y = 232; }
  SetRect(&rkHelp, 680, 200, w - 40, 262);
  cw = (w - 36 - 40) / 16;
  for (j = 0; j < 16; j++) {
    int x = 40 + j * cw;
    SetRect(&rkBCell[j], x + 2, 282, x + cw - 2, 330);
    SetRect(&rkBAcc[j], x + 2, 334, x + cw / 2 - 1, 360); SetRect(&rkBSl[j], x + cw / 2 + 1, 334, x + cw - 2, 360);
  }
  SetRect(&rkD, 24, 382, w - 24, h - 38);
  SetRect(&rkDOn, 300, 390, 370, 416); SetRect(&rkDDemo, 380, 390, 480, 416); SetRect(&rkDClr, 488, 390, 568, 416);
  SetRect(&rkDCh, 576, 390, 646, 416); SetRect(&rkDLvl, 654, 390, 774, 416); SetRect(&rkDEd, w - 36 - 140, 390, w - 36, 416);
  top = 424; rh = (rkD.bottom - 8 - top) / 8; if (rh > 40) rh = 40; cw = (w - 36 - 160) / 16;
  for (r = 0; r < 8; r++) {
    int y = top + r * rh;
    SetRect(&rkDName[r], 40, y + 2, 150, y + rh - 2);
    for (j = 0; j < 16; j++) SetRect(&rkDCell[r][j], 160 + j * cw + 2, y + 2, 160 + (j + 1) * cw - 2, y + rh - 2);
  }
}
static void rkFace(HDC d, const RECT* r, COLORREF top, COLORREF bot) {     /* a rack unit: face, rails' screws */
  RECT q = *r; vgrad(d, &q, top, bot); FrameRect(d, &q, (HBRUSH)GetStockObject(BLACK_BRUSH));
  ring(d, r->left + 9, r->top + 9, 4, RGB(0x50, 0x50, 0x50), RGB(0xA8, 0xA8, 0xA0), 1); ring(d, r->right - 10, r->top + 9, 4, RGB(0x50, 0x50, 0x50), RGB(0xA8, 0xA8, 0xA0), 1);
  ring(d, r->left + 9, r->bottom - 10, 4, RGB(0x50, 0x50, 0x50), RGB(0xA8, 0xA8, 0xA0), 1); ring(d, r->right - 10, r->bottom - 10, 4, RGB(0x50, 0x50, 0x50), RGB(0xA8, 0xA8, 0xA0), 1);
}
static void rkText(HDC d, const RECT* r, const char* t, COLORREF c, HFONT f, UINT fl) { RECT q = *r; SelectObject(d, f); SetTextColor(d, c); SetBkMode(d, TRANSPARENT); DrawTextA(d, t, -1, &q, fl); }
static void rkDraw(HDC d) {
  int j, r, run = rRun; char t[64], nm[32]; RECT q; double bpm = rBpmNow();
  COLORREF lt = RGB(0xE8, 0xE8, 0xE0), dim = RGB(0x9A, 0x9A, 0x94);
  SetRect(&q, 0, 44, 4000, 4000); fillR(d, &q, RGB(0x26, 0x27, 0x2B));
  /* transport */
  rkFace(d, &rkT, RGB(0x2E, 0x2E, 0x33), RGB(0x1A, 0x1A, 0x1D));
  xpBtn(d, &rkPlay, run ? "STOP" : "PLAY", run ? 2 : 0);
  for (j = 0; j < 2; j++) {
    textAt(d, rkTP[j].x, rkTP[j].y - 38, j ? "SWING" : "TEMPO", lt, fUiB);
    xpKnob(d, rkTP[j].x, rkTP[j].y, 20, j ? (dSw - 50) / 25 : (dBpm - 40) / 260, rkDrag == j);
    if (j) sprintf(t, "%d%%", (int)(dSw + .5)); else if (rSync >= 0) strcpy(t, "from MIDI"); else sprintf(t, "%.1f", dBpm);
    textAt(d, rkTP[j].x, rkTP[j].y + 24, t, dim, fUi);
  }
  q = rkLcd; fillR(d, &q, RGB(0x08, 0x16, 0x0C)); DrawEdge(d, &q, EDGE_SUNKEN, BF_RECT);
  if (bpm > 0) sprintf(t, "%.1f BPM", bpm); else strcpy(t, "--- BPM");
  q = rkLcd; q.bottom = q.top + 38; rkText(d, &q, t, RGB(0x58, 0xFF, 0x7A), fBig, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  { uint32_t k = rTk; if (rStepNow >= 0 || (rSync >= 0 && hostRun)) sprintf(t, "BAR %u  BEAT %u  STEP %u", k / 96 + 1, (k / 24) % 4 + 1, (k / 6) % 16 + 1); else strcpy(t, rSync >= 0 ? "waiting for START" : "stopped"); }
  q = rkLcd; q.top += 36; rkText(d, &q, t, RGB(0x3C, 0xC0, 0x5A), fUi, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  if (rSync >= 0) { rInName(rSync, nm); sprintf(t, "SLAVE to %s", nm); } else strcpy(t, "MASTER: own clock");
  xpBtn(d, &rkSyncR, t, rSync >= 0 ? 2 : 0);
  if (rSync >= 0) strcpy(t, "CLOCK OUT: the MIDI in leads"); else if (rOut >= 0) { rOutName(rOut, nm); sprintf(t, "CLOCK OUT: %s", nm); } else strcpy(t, "CLOCK OUT: off");
  xpBtn(d, &rkOutR, t, rOut >= 0 && rSync < 0 ? 2 : 0);
  xpBtn(d, &rkSaveB, "SAVE RACK", 0); xpBtn(d, &rkLoadB, "LOAD RACK", 0);
  /* the 303 */
  rkFace(d, &rkB, RGB(0xDA, 0xDA, 0xD2), RGB(0xB4, 0xB4, 0xAA));
  q = rkB; q.left += 22; q.top += 8; q.bottom = q.top + 26; rkText(d, &q, "RS-303  BASS LINE", RGB(0xC0, 0x40, 0x10), fBig, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  xpBtn(d, &rkBOn, rUseB ? "ON" : "OFF", rUseB ? 2 : 0);
  for (j = 0; j < 4; j++) { sprintf(t, "%c", 'A' + j); xpBtn(d, &rkBPat[j], t, bPat == j ? 2 : 0); }
  sprintf(t, "CH %d", bCh + 1); xpBtn(d, &rkBCh, t, 0); xpBtn(d, &rkBEd, "EDIT ON 303 >", 0);
  for (j = 0; j < 7; j++) {
    int k = RKB[j];
    textAt(d, rkBK[j].x, rkBK[j].y - 38, BKN[k], RGB(0, 0, 0), fUiB);
    xpKnob(d, rkBK[j].x, rkBK[j].y, 20, bk[k], bDragK == k);
    if (k == 0) sprintf(t, bTune() > 0 ? "+%d" : "%d", bTune()); else if (k == 7) sprintf(t, "%d%%", (int)(bk[7] * 100 + .5)); else sprintf(t, "%d", (int)(bk[k] * 100 + .5));
    textAt(d, rkBK[j].x, rkBK[j].y + 24, t, RGB(0x30, 0x30, 0x30), fUi);
  }
  rkText(d, &rkHelp, "Click a step: note / tie (~) / rest. Drag it up or down or turn the wheel for the pitch. Right-click = rest. A = accent, S = slide.", RGB(0x50, 0x50, 0x50), fUi, DT_LEFT | DT_WORDBREAK);
  for (j = 0; j < 16; j++) {
    const BS* s = &bp[bPat][j]; RECT c = rkBCell[j]; int lit = bRun && bStepNow == j;
    ring(d, (c.left + c.right) / 2, c.top - 7, 4, RGB(0x50, 0x50, 0x50), lit ? RGB(0xFF, 0x2D, 0x46) : RGB(0x6A, 0x30, 0x34), 1);
    if (j >= bLen) { rrect(d, &c, RGB(0xC8, 0xC8, 0xC0), RGB(0xA8, 0xA8, 0xA0), 6); rrect(d, &rkBAcc[j], RGB(0xC8, 0xC8, 0xC0), RGB(0xA8, 0xA8, 0xA0), 4); rrect(d, &rkBSl[j], RGB(0xC8, 0xC8, 0xC0), RGB(0xA8, 0xA8, 0xA0), 4); continue; }
    if (s->on == 1) { RECT bar = c; xpBtn(d, &c, NULL, lit ? 2 : 0); bar.left += 4; bar.right -= 4; bar.bottom -= 3; bar.top = bar.bottom - 4 - 18 * s->p / 12; fillR(d, &bar, s->a ? RGB(0xF8, 0xB3, 0x30) : RGB(0x7F, 0xA8, 0xE0));
      sprintf(t, "%s%s", NN[s->p], s->o > 0 ? "+" : s->o < 0 ? "-" : ""); textAt(d, (c.left + c.right) / 2, c.top + 5, t, RGB(0, 0, 0), fUiB); }
    else xpBtn(d, &c, s->on == 2 ? "~" : "-", lit ? 2 : s->on == 2 ? 1 : 0);
    xpBtn(d, &rkBAcc[j], "A", s->a ? 2 : 0); xpBtn(d, &rkBSl[j], "S", s->s ? 2 : 0);
  }
  /* the drums */
  rkFace(d, &rkD, RGB(0x3C, 0x3C, 0x42), RGB(0x26, 0x26, 0x2B));
  q = rkD; q.left += 22; q.top += 8; q.bottom = q.top + 26; rkText(d, &q, "RS DRUMS  RHYTHM", RGB(0xFF, 0x9B, 0x3C), fBig, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  xpBtn(d, &rkDOn, rUseD ? "ON" : "OFF", rUseD ? 2 : 0); xpBtn(d, &rkDDemo, "DEMO BEAT", 0); xpBtn(d, &rkDClr, "CLEAR", 0);
  sprintf(t, "CH %d", dCh + 1); xpBtn(d, &rkDCh, t, 0); sprintf(t, "LEVEL %d%%", (int)(dLvl * 100 + .5)); xpBtn(d, &rkDLvl, t, rkDrag == 2 ? 1 : 0);
  xpBtn(d, &rkDEd, "EDIT ON DRUMS >", 0);
  for (r = 0; r < 8; r++) {
    sprintf(t, dMute[r] ? "%s (off)" : "%s", KITN[r]); xpBtn(d, &rkDName[r], t, dMute[r] ? 1 : 0);
    if (!dMute[r]) ring(d, rkDName[r].left + 9, (rkDName[r].top + rkDName[r].bottom) / 2, 4, RGB(0x30, 0x30, 0x30), KITC[r], 1);
    for (j = 0; j < 16; j++) {
      int v = dv[r][j], now_ = dRun && dStepNow == j; RECT c = rkDCell[r][j];
      COLORREF f = v == 15 ? mix(KITC[r], RGB(0xFF, 0xFF, 0xFF), 1, 3) : v >= 12 ? KITC[r] : v ? mix(KITC[r], RGB(0x26, 0x26, 0x2B), 1, 2) : (j / 4) & 1 ? RGB(0x4C, 0x4C, 0x55) : RGB(0x5C, 0x5C, 0x66);
      rrect(d, &c, f, now_ ? RGB(0xFF, 0xC8, 0x3C) : RGB(0x1A, 0x1A, 0x1D), 5);
    }
  }
}
static int rkHitStep(POINT pt) { int j; for (j = 0; j < bLen; j++) if (PtInRect(&rkBCell[j], pt)) return j; return -1; }
static int rkDown(POINT pt, int right) {
  int j, r;
  for (j = 0; j < 2; j++) if (!right && nearP(pt, rkTP[j], 26)) { if (j == 0 && rSync >= 0) { setStatus("SLAVE: the tempo comes from the MIDI in."); return 1; } rkDrag = j; rkY = pt.y; return 1; }
  if (PtInRect(&rkPlay, pt)) { rPlay(); setStatus(rRun ? (rSync >= 0 ? "Playing on the MIDI in's clock." : "The 303 (CH box) and the drums (CH 10 = RS DRUMS on Rosetta 0.52C+) play together.") : "Stopped."); return 1; }
  if (PtInRect(&rkSyncR, pt)) { rPickIn(right); return 1; }
  if (PtInRect(&rkSaveB, pt)) { ReleaseCapture(); rkSave(win); return 1; }
  if (PtInRect(&rkLoadB, pt)) { ReleaseCapture(); rkLoad(win); return 1; }
  if (PtInRect(&rkOutR, pt)) { if (rSync >= 0) setStatus("CLOCK OUT is for MASTER: in SLAVE the MIDI in leads."); else rPickOut(right); return 1; }
  /* the 303 */
  if (PtInRect(&rkBOn, pt)) { rUseB = !rUseB; if (rRun) bRun = rUseB; return 1; }
  for (j = 0; j < 4; j++) if (PtInRect(&rkBPat[j], pt)) { bPat = j; return 1; }
  if (PtInRect(&rkBCh, pt)) { bCh = (bCh + (right ? 15 : 1)) & 15; setStatus(bCh ? "Only a program set to this MIDI channel (or OMNI) plays the 303. The RS programs listen on CH 1." : "CH 1: the RS programs play here."); return 1; }
  if (PtInRect(&rkBEd, pt)) { showPage(5); return 1; }
  for (j = 0; j < 7; j++) if (!right && nearP(pt, rkBK[j], 26)) { bDragK = RKB[j]; bDragY = pt.y; return 1; }
  if ((j = rkHitStep(pt)) >= 0) { BS* s = &bp[bPat][j]; if (right) { s->on = 0; return 1; } bDragN = j; bDragY = pt.y; bFrom = s->p; bMoved = 0; return 1; }
  for (j = 0; j < bLen; j++) {
    if (PtInRect(&rkBAcc[j], pt)) { bp[bPat][j].a ^= 1; return 1; }
    if (PtInRect(&rkBSl[j], pt)) { bp[bPat][j].s ^= 1; return 1; }
  }
  /* the drums */
  if (PtInRect(&rkDOn, pt)) { rUseD = !rUseD; if (rRun) dRun = rUseD; return 1; }
  if (PtInRect(&rkDDemo, pt)) { dDemo(); return 1; }
  if (PtInRect(&rkDClr, pt)) { memset(dv, 0, sizeof dv); return 1; }
  if (PtInRect(&rkDCh, pt)) { dCh = (dCh + (right ? 15 : 1)) & 15; return 1; }
  if (!right && PtInRect(&rkDLvl, pt)) { rkDrag = 2; rkY = pt.y; setStatus("Drag up or down (or the wheel) for the drums' level."); return 1; }
  if (PtInRect(&rkDEd, pt)) { showPage(6); return 1; }
  for (r = 0; r < 8; r++) {
    if (PtInRect(&rkDName[r], pt)) { if (right) { m3(0x90 | dCh, KITNO[r], 110); m3(0x80 | dCh, KITNO[r], 0); } else dMute[r] ^= 1; return 1; }
    for (j = 0; j < 16; j++) if (PtInRect(&rkDCell[r][j], pt)) { int* v = &dv[r][j];
      if (right) *v = *v == 0 || *v == 12 ? 15 : *v == 15 ? 7 : 12; else *v = *v ? 0 : 12; return 1; }
  }
  return 0;
}
static int rkMove(POINT pt) {
  if (rkDrag == 0) knobDrag(&dBpm, rkY - pt.y, 40, 300, .5);
  if (rkDrag == 1) knobDrag(&dSw, rkY - pt.y, 50, 75, .2);
  if (rkDrag == 2) knobDrag(&dLvl, rkY - pt.y, 0, 1, 1.0 / 170);
  if (rkDrag >= 0) { rkY = pt.y; return 1; }
  if (bDragK >= 0 || bDragN >= 0) { bMove(pt); return 1; }
  return 0;
}
static void rkUp(void) { rkDrag = -1; bUp(); }
static int rkWheel(POINT pt, int s) {
  int j;
  if (nearP(pt, rkTP[0], 26) && rSync < 0) { knobDrag(&dBpm, s, 40, 300, 1); return 1; }
  if (nearP(pt, rkTP[1], 26)) { knobDrag(&dSw, s, 50, 75, 1); return 1; }
  if (PtInRect(&rkDLvl, pt)) { knobDrag(&dLvl, s, 0, 1, .05); return 1; }
  for (j = 0; j < 7; j++) if (nearP(pt, rkBK[j], 26)) { knobDrag(&bk[RKB[j]], s, 0, 1, .02); return 1; }
  if ((j = rkHitStep(pt)) >= 0) { BS* b = &bp[bPat][j]; b->p = clampi(b->p + s, 0, 12); b->on = 1; return 1; }
  return 0;
}
