/* Rosetta PC: MAKE ISO's second face, "Receive from sampler": what is in the S2000's memory, to tick. The ticked ones become a disc as
   they are, or their samples go into MAKE ISO's list. The worker does the work (isorecv.h). Included by pages7.h. */
static RECT rcBackR, rcListR[2], rcAllR[2], rcPutR, rcIsoR;
static void rcSize(double b, char* to) { if (b < 99000) sprintf(to, "%.0f KB", b / 1024); else sprintf(to, "%.1f MB", b / 1048576); }
static int rcRows(int c) { return (rcListR[c].bottom - rcListR[c].top - 2) / ROWH; }
static void rcClamp(void) { int c; for (c = 0; c < 2; c++) { if (rcTop[c] > rcN[c] - rcRows(c)) rcTop[c] = rcN[c] - rcRows(c); if (rcTop[c] < 0) rcTop[c] = 0; } }
static void rcLayout(int w, int h) {
  int top = 44 + 14, bot = h - 32 - 50, mid = 24 + (w - 48) * 2 / 5, c;
  SetRect(&rcBackR, 24, top, 24 + 96, top + 30);
  SetRect(&rcListR[0], 24, top + 62, mid - 6, bot); SetRect(&rcListR[1], mid + 6, top + 62, w - 24, bot);
  for (c = 0; c < 2; c++) SetRect(&rcAllR[c], rcListR[c].right - 100, rcListR[c].top - 24, rcListR[c].right, rcListR[c].top - 3);
  SetRect(&rcIsoR, w - 24 - 330, bot + 10, w - 24, bot + 40); SetRect(&rcPutR, rcIsoR.left - 8 - 240, bot + 10, rcIsoR.left - 8, bot + 40);
  rcClamp();
}
static void rcSums(int* n, double* b) {                        /* what is ticked, and its bytes */
  int c, i; n[0] = n[1] = 0; *b = 0; EnterCriticalSection(&cs);
  for (c = 0; c < 2; c++) for (i = 0; i < rcN[c]; i++) if (rcL[c][i].tick && (c || rcL[c][i].nk)) { n[c]++; *b += c ? 192 + 2.0 * rcL[c][i].n : 192 + 192 * rcL[c][i].nk; }
  LeaveCriticalSection(&cs);
}
static void rcDraw(HDC d) {
  static const char* HD[2] = {"PROGRAMS", "SAMPLES"}; int c, i, y, n[2]; double b; char t[160], z[20]; RECT r;
  rcClamp(); rcSums(n, &b); rcSize(b, z); xpBtn(d, &rcBackR, "< Back", 0); SetBkMode(d, TRANSPARENT);
  SetRect(&r, rcBackR.right + 14, rcBackR.top, rcListR[1].right, rcBackR.bottom); SelectObject(d, fUi); SetTextColor(d, RGB(0x50, 0x50, 0x50));
  DrawTextA(d, "What is in the S2000's memory. Tick what you want: a program brings its samples along. (MULTIs and effects stay in the S2000.)", -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  for (c = 0; c < 2; c++) {
    int off = 0, L = rcListR[c].left, R = rcListR[c].right; EnterCriticalSection(&cs); for (i = 0; i < rcN[c]; i++) off += !rcL[c][i].tick; LeaveCriticalSection(&cs);
    sprintf(t, rcN[c] ? "%s (%d of %d)" : "%s", HD[c], n[c], rcN[c]); SetRect(&r, L, rcListR[c].top - 24, R - 104, rcListR[c].top - 4); SelectObject(d, fUiB); SetTextColor(d, RGB(0x00, 0x46, 0xD5)); SetBkMode(d, TRANSPARENT);
    DrawTextA(d, t, -1, &r, DT_LEFT | DT_BOTTOM | DT_SINGLELINE);
    if (rcN[c]) xpBtn(d, &rcAllR[c], off ? "Tick all" : "Tick none", 0);
    r = rcListR[c]; fillR(d, &r, RGB(0xFF, 0xFF, 0xFF)); FrameRect(d, &r, (HBRUSH)GetStockObject(GRAY_BRUSH)); SelectObject(d, fUi);
    if (!rcN[c]) { SetRect(&r, L + 10, rcListR[c].top + 10, R - 10, rcListR[c].top + 60); SetTextColor(d, RGB(0x80, 0x80, 0x80)); DrawTextA(d, rcBusy == RC_LIST ? "Looking..." : c && strcmp(rcNone, "None.") ? "" : rcNone, -1, &r, DT_LEFT | DT_WORDBREAK); }
    for (i = rcTop[c], y = rcListR[c].top + 2; i < rcN[c] && y + ROWH <= rcListR[c].bottom; i++, y += ROWH) {
      RcItem it; EnterCriticalSection(&cs); it = rcL[c][i]; LeaveCriticalSection(&cs);
      xpBtn(d, &(RECT){L + 6, y + 3, L + 22, y + 19}, it.tick ? "x" : "", it.tick ? 2 : 0);
      SetRect(&r, L + 30, y, R - 10, y + ROWH); SelectObject(d, fUi); SetBkMode(d, TRANSPARENT);
      if (!c) { sprintf(t, "%d", it.no); r.right = r.left + 24; SetTextColor(d, RGB(0x80, 0x80, 0x80)); DrawTextA(d, t, -1, &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE); r.left = r.right + 10; r.right = R - 10; }
      SetTextColor(d, c ? RGB(0, 0, 0) : RGB(0x00, 0x46, 0xD5)); DrawTextA(d, it.name, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
      if (c) { sprintf(t, "%.2f s", it.n / (double)it.rate); r.right = L + 260; SetTextColor(d, RGB(0, 0, 0)); DrawTextA(d, t, -1, &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE); sprintf(t, "%.5g kHz", it.rate / 1000.0); r.right = L + 350; }
      else sprintf(t, it.nk == 1 ? "%d keygroup" : "%d keygroups", it.nk);
      SetTextColor(d, RGB(0x80, 0x80, 0x80)); DrawTextA(d, t, -1, &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }
    if (rcN[c] > rcRows(c)) {                                  /* there is more: where in the list this is (the wheel moves it) */
      int H = rcListR[c].bottom - rcListR[c].top - 2, a = H * rcTop[c] / rcN[c], e = H * (rcTop[c] + rcRows(c)) / rcN[c];
      fillR(d, &(RECT){R - 5, rcListR[c].top + 1 + a, R - 1, rcListR[c].top + 1 + e}, RGB(0xFB, 0xC7, 0x61));
    }
  }
  sprintf(t, n[1] ? "PUT %d SAMPLE%s IN THE LIST" : "PUT SAMPLES IN THE LIST", n[1], n[1] == 1 ? "" : "S"); xpBtn(d, &rcPutR, rcBusy == RC_PUT ? "STOP" : t, rcBusy == RC_PUT ? 2 : rcBusy || !n[1]);
  sprintf(t, n[0] + n[1] ? "MAKE ISO: %d program%s, %d sample%s (%s)" : "MAKE ISO (tick something)", n[0], n[0] == 1 ? "" : "s", n[1], n[1] == 1 ? "" : "s", z); xpBtn(d, &rcIsoR, rcBusy == RC_ISO ? "STOP" : t, rcBusy == RC_ISO ? 2 : rcBusy || !(n[0] + n[1]));
  if (n[0] + n[1] > AMOST) { sprintf(t, "%d files: one disc holds %d. Tick less.", n[0] + n[1], AMOST); SetRect(&r, 24, rcIsoR.top, rcPutR.left - 12, rcIsoR.bottom); SetTextColor(d, RGB(0xC0, 0x20, 0x10)); DrawTextA(d, t, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS); }
}
static int rcCan(void) {                                       /* may a job start? Says why not */
  if (!linked) mkTell("No S2000 yet: Receive needs it on the SCSI cable.");
  else if (isoBusy) mkTell("SEND is running: wait until it is done, or press STOP on ISOS.");
  else if (rsOn) mkTell("RESAMPLE is recording: stop it first.");
  else return !rcBusy;
  return 0;
}
static int rcMark;                                             /* what is picked on ISOS, when MAKE ISO began */
static int rcIsos(void) { int i, n = selImg * 1000 + selVol; for (i = 0; i < AMOST; i++) n = (int)((unsigned)n * 31u + tick[i]); return n; }
static void rcGo(int job) { rcMark = rcIsos(); rcStop = 0; isoTold = timeGetTime() - 8001; rcBusy = job; InterlockedExchange(&rcJob, job); SetEvent(qWake); }
static void rcOpen(void) {                                     /* read afresh each time */
  int b; EnterCriticalSection(&cs); if ((b = rcBusy) == RC_LIST && rcStop) rcJob = RC_LIST; LeaveCriticalSection(&cs);      /* here again before "Back" had stopped it: once more */
  if (b) { rcOn = 1; return; }
  if (!rcCan()) return;
  EnterCriticalSection(&cs); rcN[0] = rcN[1] = 0; LeaveCriticalSection(&cs); rcOn = 1; rcGo(RC_LIST);
}
static void rcHalt(void) { rcStop = 1; if (InterlockedExchange(&rcJob, 0)) { rcBusy = 0; setStatus("Stopped."); } }      /* the worker had not begun: the S2000 is away */
static DWORD rcFlip; static POINT rcFlipP;                     /* a click that put another button under the mouse: the second half of a double click must not press that one */
static int rcTwice(POINT pt) { return timeGetTime() - rcFlip < GetDoubleClickTime() && abs(pt.x - rcFlipP.x) < 6 && abs(pt.y - rcFlipP.y) < 6; }
static void rcDown(POINT pt, int right, HWND h) {
  int c, i, n[2], any; double b; char nm[13] = "", m[160];
  if (right) return;
  if (PtInRect(&rcBackR, pt)) { rcFlip = timeGetTime(); rcFlipP = pt; if (rcBusy == RC_LIST) rcHalt(); rcOn = 0; if (!rcBusy) mkSay(""); return; }
  if (rcBusy > RC_LIST) { if (PtInRect(rcBusy == RC_ISO ? &rcIsoR : &rcPutR, pt)) { rcFlip = timeGetTime(); rcFlipP = pt; rcHalt(); } else mkTell("The samples are coming in: wait, or press STOP."); return; }
  if (rcBusy) return;
  for (c = 0; c < 2; c++) {
    if (rcN[c] && PtInRect(&rcAllR[c], pt)) { EnterCriticalSection(&cs); for (i = any = 0; i < rcN[c]; i++) any |= !rcL[c][i].tick; for (i = 0; i < rcN[c]; i++) { rcL[c][i].tick = (uint8_t)any; rcL[c][i].want = (uint8_t)(!c && any); } LeaveCriticalSection(&cs); rcStop = 0; SetEvent(qWake); return; }
    if (PtInRect(&rcListR[c], pt) && (i = rcTop[c] + (pt.y - rcListR[c].top - 2) / ROWH) < rcN[c] && pt.y >= rcListR[c].top + 2 && (pt.y - rcListR[c].top - 2) / ROWH < rcRows(c)) {
      EnterCriticalSection(&cs); rcL[c][i].tick ^= 1; rcL[c][i].want = (uint8_t)(!c && rcL[c][i].tick); LeaveCriticalSection(&cs);
      rcStop = 0; if (!c) SetEvent(qWake);
      return;
    }
  }
  rcSums(n, &b);
  if (PtInRect(&rcPutR, pt)) {
    if (!n[1]) mkTell("Tick a sample first.");
    else if (nMk + n[1] > MK_MAX) { sprintf(m, nMk ? "That list holds %d samples and has %d: tick less, or go < Back and Clear it. MAKE ISO here takes them all." : "That list holds %d samples: tick less. MAKE ISO here takes them all.", MK_MAX, nMk); mkTell(m); }
    else if (rcCan()) { rcFlip = timeGetTime(); rcFlipP = pt; rcGo(RC_PUT); }
    return;
  }
  if (PtInRect(&rcIsoR, pt)) {
    if (!(n[0] + n[1])) { mkTell("Tick a program or a sample first."); return; }
    if (n[0] + n[1] > AMOST) { mkTell("That is more than one disc volume holds: tick less."); return; }
    for (i = 0; i < rcN[1]; i++) if (rcL[1][i].tick && rcL[1][i].n > MK_LONG) { sprintf(m, "%s is over 16 MB: too long for one file on an Akai disc. Untick it.", rcL[1][i].name); mkTell(m); return; }
    if (!rcCan()) return;
    for (c = 0; c < 2 && !nm[0]; c++) for (i = 0; i < rcN[c] && !nm[0]; i++) if (rcL[c][i].tick) strcpy(nm, rcL[c][i].name);
    ReleaseCapture(); if (mkAsk(h, nm[0] ? nm : "S2000", rcPath, rcVol) && rcCan()) rcGo(RC_ISO);      /* the window of Windows was open for a while: may it still? */
  }
}
static int rcWheel(POINT pt, int s) { int c; for (c = 0; c < 2; c++) if (PtInRect(&rcListR[c], pt)) { rcTop[c] -= s * 3; rcClamp(); return 1; } return 0; }

/* ---- what came goes into MAKE ISO's list: with its own header; -L and -R of the same length are one stereo sample ---- */
static void rcAdd(const RcFile* f, int pair) {
  MkSmp* s = &mk[nMk]; const uint8_t* h = f->d; int i, at, ln;
  memset(s, 0, sizeof *s); s->n = (f->len - 192) / 2; if (!(s->pcm = (int16_t*)malloc((size_t)f->len))) return;
  memcpy(s->pcm, h + 192, 2 * (size_t)s->n); akName(h + 3, s->name); if (!s->name[0]) strcpy(s->name, "SAMPLE");
  s->own = 1; memcpy(s->hdr, h, 150); s->rate = aiRate(h); s->root = s->key = h[2] & 127; s->pair = pair; strcpy(s->src, "the S2000");
  at = le32(h + 38); ln = le32(h + 44); s->loopS = s->loopE = -1; if (h[16] && h[19] < 2 && ln > 0 && at <= s->n && at >= ln) { s->loopE = at; s->loopS = at - ln; }
  if (s->root == 60) for (i = 0; i < nMk; i++) if (mk[i].key == 60 && !(pair == 2)) { s->key = -1; break; }      /* C3 is what a sample has when nobody set it: the second one gets a key of its own (mkKeys) */
  if (pair == 2) { s->pair = 0; s->root = mk[nMk - 1].root; s->key = mk[nMk - 1].key; }
  nMk++;
}
static int rcMate(int i, int r) {                              /* the -R of a -L (r = 1: the -L of a -R), -1 = there is none */
  int k; static const uint8_t LR[2][2] = {{39, 22}, {39, 28}};      /* "-L" and "-R" in Akai letters */
  if (memcmp(rcF[i].nm + 10, LR[r], 2)) return -1;
  for (k = 0; k < rcNF; k++) if (rcF[k].len == rcF[i].len && !memcmp(rcF[k].nm, rcF[i].nm, 10) && !memcmp(rcF[k].nm + 10, LR[!r], 2)) return k;
  return -1;
}
static void rcTaken(int job) {                                 /* the worker has it all (WM_RECV) */
  char m[MAX_PATH + 500], none[120] = "", z[20]; const char* slow = rcSlow ? " Slow, in small packets: the fast way didn't work." : ""; const char* b = strrchr(rcPath, '\\'); int i, j, k, p = 0, n = 0, left = 0, big = 0; double sec = (timeGetTime() - rcT0) / 1000.0; uint8_t* seen = (uint8_t*)calloc(RC_MAX * 2, 1);
  for (i = 0, k = 0; i < rcNF; i++) { k += rcF[i].len; if (rcF[i].type == 0xF0) p++; else { n++; big |= rcF[i].len > 192 + 2 * 0x1FFFFF; } }
  rcSize(k, z);
  if (job == RC_ISO) {
    if ((i = isoAdd(rcPath)) >= 0) { isoStay(i); if (selImg < 0 || selImg == i || (pageNo != 10 && rcIsos() == rcMark)) isoPickImg(i); }      /* somebody who ticked files there meanwhile keeps their disc */
    for (k = j = 0; j < rcN[0]; j++) k += rcL[0][j].tick && !rcL[0][j].nk;
    if (k) sprintf(none, " %d program%s without keygroups left out.", k, k == 1 ? "" : "s");
    sprintf(m, "Made %s (volume %s): %d program%s, %d sample%s, %s in %.0f s.%s%s", b ? b + 1 : rcPath, rcVol, p, p == 1 ? "" : "s", n, n == 1 ? "" : "s", z, sec < 1 ? 1 : sec, none, slow);
    if (i >= 0 && strlen(m) < (big ? 125 : 150)) strcat(m, big ? " It's on the ISOS page. Over 47 s is too long for SEND: LOAD it from a disc." : " It's on the ISOS page: SEND puts it back.");      /* the line holds 199 */
    mkTell(m);
  } else {
    for (i = 0; i < rcNF && seen; i++) if (!seen[i]) {
      if ((k = rcMate(i, 1)) >= 0 && !seen[k]) continue;       /* a -R before its -L: it comes with that one */
      k = rcMate(i, 0); seen[i] = 1; if (k >= 0 && seen[k]) k = -1;
      if (nMk + (k >= 0 ? 2 : 1) > MK_MAX) { left += k >= 0 ? 2 : 1; if (k >= 0) seen[k] = 1; continue; }
      rcAdd(&rcF[i], k >= 0); if (k >= 0) { seen[k] = 1; rcAdd(&rcF[k], 2); }
    }
    mkUnique(); mkKeys(); rcOn = 0;
    sprintf(m, "%d sample%s came over with %s loops, tune and rate.", n - left, n - left == 1 ? "" : "s", n - left == 1 ? "its" : "their");
    if (left) sprintf(m + strlen(m), " %d left out: the list holds %d.", left, MK_MAX);
    strcat(strcat(m, mkPlays() ? "" : slow), " "); mkSay(m);      /* the line holds 199: which samples don't play matters more */
  }
  free(seen); rcFree(); rcBusy = 0;
}
