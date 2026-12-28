/* Rosetta PC: ISOS. Akai CD images (S1000 / S3000 discs: .iso .img .bin .nrg .tao) in the "isos" folder next to the .exe, or
   dropped on the window. Pick a disc, a volume, tick programs and samples, SEND: the app reads them out of the image and plays
   them into the S2000 over the SCSI cable (MIDI Sample Dump for the sound, Akai SysEx for names, loops and programs).
   WAV files dropped on the window come in the same way. Nothing on the S2000's disk changes: SAVE there keeps what came.
   The disc layout is the one U110 Studio reads (Desktop/U110_Card_Studio/src/akai.py). Included once, after pages4.h. */

/* ---------------- an Akai image ---------------- */
#define A_CLUSTER 0x2000
#define A_PSTEP 0x3C00000LL
typedef struct { char name[13]; int type, size, start; } AFile;
typedef struct { char name[13]; int part, start, nf; AFile f[126]; } AVol;
typedef struct { long long base; int nc; uint16_t* fat; } APart;
typedef struct { HANDLE fh; char path[MAX_PATH], label[64]; int wav, np, nv; APart p[16]; AVol* v; } AImg;
static const char AKC[] = "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.";
static void akName(const uint8_t* b, char* to) { int i; for (i = 0; i < 12; i++) to[i] = b[i] < 41 ? AKC[b[i]] : '?'; to[12] = 0; for (i = 11; i >= 0 && to[i] == ' '; i--) to[i] = 0; }
static int rdAt(HANDLE f, long long at, void* to, int n) { LARGE_INTEGER p; DWORD got = 0; p.QuadPart = at; return SetFilePointerEx(f, p, NULL, FILE_BEGIN) && ReadFile(f, to, (DWORD)n, &got, NULL) && (int)got == n; }
static void aiClose(AImg* m) { int i; if (m->fh && m->fh != INVALID_HANDLE_VALUE) CloseHandle(m->fh); for (i = 0; i < m->np; i++) free(m->p[i].fat); free(m->v); m->fh = NULL; m->np = m->nv = 0; m->v = NULL; }
static const char* aiOpen(AImg* m) {
  static const uint8_t SIG[8] = {5, 0x0d, 0x0a, 0x1a, 0x0f, 0x27, 0x14, 0x34}; static uint8_t head[0x8000]; uint8_t* first; long long org = 0, size; LARGE_INTEGER sz; int i, k;
  m->fh = CreateFileA(m->path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
  if (m->fh == INVALID_HANDLE_VALUE) { m->fh = NULL; return "Can't open that file."; }
  GetFileSizeEx(m->fh, &sz); size = sz.QuadPart;
  first = (uint8_t*)malloc(0x100000); if (!first) return "Out of memory";
  memset(first, 0, 0x100000); rdAt(m->fh, 0, first, size < 0x100000 ? (int)size : 0x100000);
  if (memcmp(first + 4, SIG, 8)) {                        /* a .nrg rip has a lead-in: find the first partition on a 2 KB step */
    for (i = 4, org = -1; i + 12 <= 0x100000; i += 2048) if (!memcmp(first + i + 4, SIG, 8)) { org = i; break; }
    if (org < 0) { free(first); return "No Akai partition in it: not an S1000 / S3000 disc."; }
  }
  free(first);
  for (i = 0; i < 16 && org + i * A_PSTEP < size; i++) {
    APart* p = &m->p[i]; int nc;
    if (!rdAt(m->fh, org + i * A_PSTEP, head, 0x8000)) break;
    nc = head[0] | head[1] << 8; if (nc <= 4 || nc > 0x1E00) break;
    p->base = org + i * A_PSTEP; p->nc = nc; p->fat = (uint16_t*)malloc(2 * (size_t)nc);
    for (k = 0; k < nc; k++) p->fat[k] = (uint16_t)(head[0x70A + 2 * k] | head[0x70B + 2 * k] << 8);
    m->np = i + 1;
    for (k = 0; k < 100; k++) {
      const uint8_t* e = head + 0xCA + 16 * k; int typ = e[12] | e[13] << 8, st = e[14] | e[15] << 8, z = 0, j;
      for (j = 0; j < 12; j++) z |= e[j];
      if (typ && st >= 3 && st < nc && z) {
        AVol* v; uint8_t d[126 * 24];
        m->v = (AVol*)realloc(m->v, sizeof(AVol) * (size_t)(m->nv + 1)); v = &m->v[m->nv]; memset(v, 0, sizeof *v);
        akName(e, v->name); v->part = i; v->start = st;
        if (!rdAt(m->fh, p->base + (long long)st * A_CLUSTER, d, sizeof d)) continue;
        for (j = 0; j < 126; j++) {
          const uint8_t* f = d + 24 * j; int fs = f[17] | f[18] << 8 | f[19] << 16, fc = f[20] | f[21] << 8, q, zz = 0;
          for (q = 0; q < 12; q++) zz |= f[q];
          if (!zz || !fs || fc < 4 || fc >= nc) continue;
          akName(f, v->f[v->nf].name); v->f[v->nf].type = f[16]; v->f[v->nf].size = fs; v->f[v->nf].start = fc; v->nf++;
        }
        m->nv++;
      }
    }
  }
  if (!m->nv) { aiClose(m); return "No volumes on that disc."; }
  return NULL;
}
static uint8_t* aiRead(AImg* m, int vol, int fi, int* len) {         /* a file out of the image, following its FAT chain */
  AVol* v = &m->v[vol]; APart* p = &m->p[v->part]; AFile* f = &v->f[fi]; int need = (f->size + A_CLUSTER - 1) / A_CLUSTER, c = f->start, k = 0;
  uint8_t* b = (uint8_t*)malloc((size_t)need * A_CLUSTER); if (!b) return NULL;
  while (c && c < p->nc && k < need) {
    if (!rdAt(m->fh, p->base + (long long)c * A_CLUSTER, b + (size_t)k * A_CLUSTER, A_CLUSTER)) break;
    k++; c = p->fat[c]; if (c == 0xC000 || c == 0x4000) break;
  }
  if (k < need) { free(b); return NULL; }
  *len = f->size; return b;
}
static int isSample(int t) { return t == 0x73 || t == 0xF3; }
static int isProg(int t) { return t == 0x70 || t == 0xF0; }

/* ---------------- the page ---------------- */
static void showPage(int p);
#define MAXIMG 64
static AImg img[MAXIMG]; static int nImg = 0, selImg = -1, selVol = -1, isoTop[3], isoScanned = 0;
static uint8_t tick[126];                                     /* the volume on show: 1 = send it */
static RECT isoCol[3], isoSendR, isoFolderR, isoAllR;
static volatile int isoBusy = 0, isoStop = 0; static char isoMsg[200] = "";
static const char* isoExt(const char* n) { const char* e = strrchr(n, '.'); return e ? e : ""; }
static int isoKnown(const char* n) { const char* e = isoExt(n); return !_stricmp(e, ".iso") || !_stricmp(e, ".img") || !_stricmp(e, ".bin") || !_stricmp(e, ".nrg") || !_stricmp(e, ".tao") || !_stricmp(e, ".wav"); }
static void isoAdd(const char* path) {
  int i; const char* b = strrchr(path, '\\');
  for (i = 0; i < nImg; i++) if (!_stricmp(img[i].path, path)) { selImg = i; return; }
  if (nImg >= MAXIMG) return;
  memset(&img[nImg], 0, sizeof img[nImg]); strncpy(img[nImg].path, path, MAX_PATH - 1);
  strncpy(img[nImg].label, b ? b + 1 : path, 63); img[nImg].wav = !_stricmp(isoExt(path), ".wav");
  selImg = nImg++;
}
static void isoScan(void) {
  char dir[MAX_PATH], pat[MAX_PATH], full[MAX_PATH]; WIN32_FIND_DATAA fd; HANDLE h; FILE* l;
  exeDir(dir, sizeof dir, "isos"); strcat(dir, "\\");
  sprintf(pat, "%s*", dir);
  if ((h = FindFirstFileA(pat, &fd)) != INVALID_HANDLE_VALUE) {
    do if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && isoKnown(fd.cFileName)) { sprintf(full, "%s%s", dir, fd.cFileName); isoAdd(full); }
    while (FindNextFileA(h, &fd)); FindClose(h); }
  sprintf(full, "%sdropped.txt", dir);                     /* discs dropped on the window before: remembered by path, not copied */
  if ((l = fopen(full, "r"))) { char line[MAX_PATH]; while (fgets(line, sizeof line, l)) { line[strcspn(line, "\r\n")] = 0; if (line[0] && GetFileAttributesA(line) != INVALID_FILE_ATTRIBUTES) isoAdd(line); } fclose(l); }
  selImg = -1; isoScanned = 1;
}
static void isoShow(void) {
  if (!isoScanned) isoScan();
  setStatus(nImg ? "Pick a disc, then a volume, tick what you want and SEND. Drop more discs or WAVs on the window." :
                   "Put Akai discs (.iso .img .bin .nrg) in the isos folder next to this program, or drop them on the window.");
}
static void isoPickImg(int i) {
  AImg* m = &img[i]; const char* why = NULL;
  selImg = i; selVol = -1; isoTop[1] = isoTop[2] = 0; memset(tick, 0, sizeof tick);
  if (m->wav) { selVol = 0; return; }
  if (!m->fh) why = aiOpen(m);
  if (why) { strncpy(isoMsg, why, sizeof isoMsg - 1); setStatus(why); selImg = -1; return; }
  isoMsg[0] = 0;
  if (m->nv == 1) selVol = 0;
}
static void isoDrop(HDROP d) {
  char p[MAX_PATH], dir[MAX_PATH]; UINT n = DragQueryFileA(d, 0xFFFFFFFF, NULL, 0), i; FILE* l; int added = 0, last = -1;
  if (pageNo != 10) showPage(10);
  exeDir(dir, sizeof dir, "isos"); strcat(dir, "\\dropped.txt");
  for (i = 0; i < n; i++) {
    DragQueryFileA(d, i, p, sizeof p);
    if (!isoKnown(p)) continue;
    { int had = nImg; isoAdd(p); last = selImg; if (nImg > had && !img[nImg - 1].wav && (l = fopen(dir, "a"))) { fprintf(l, "%s\n", p); fclose(l); } added++; }
  }
  DragFinish(d);
  if (!added) { setStatus("Drop Akai discs (.iso .img .bin .nrg .tao) or WAV files."); return; }
  isoPickImg(last);
}
static void isoLayout(int w, int h) {
  int top = 44 + 14, bot = h - 32 - 50, c1 = 260, c2 = 220;
  SetRect(&isoCol[0], 24, top + 22, 24 + c1, bot);
  SetRect(&isoCol[1], 24 + c1 + 12, top + 22, 24 + c1 + 12 + c2, bot);
  SetRect(&isoCol[2], 24 + c1 + c2 + 24, top + 22, w - 24, bot);
  SetRect(&isoFolderR, 24, bot + 10, 24 + 160, bot + 40);
  SetRect(&isoAllR, isoCol[2].left, bot + 10, isoCol[2].left + 120, bot + 40);
  SetRect(&isoSendR, w - 24 - 260, bot + 10, w - 24, bot + 40);
}
#define ROWH 22
static int volRows(void) { return selImg >= 0 && !img[selImg].wav ? img[selImg].nv : 0; }
static AVol* curVol(void) { return selImg >= 0 && !img[selImg].wav && selVol >= 0 && selVol < img[selImg].nv ? &img[selImg].v[selVol] : NULL; }
static void isoSums(int* np, int* ns, double* mb) {
  AVol* v = curVol(); int i; *np = *ns = 0; *mb = 0;
  if (selImg >= 0 && img[selImg].wav) { *ns = tick[0]; return; }
  if (!v) return;
  for (i = 0; i < v->nf; i++) if (tick[i]) { if (isProg(v->f[i].type)) (*np)++; else if (isSample(v->f[i].type)) { (*ns)++; *mb += v->f[i].size / 1048576.0; } }
}
static void isoTickProgSamples(AVol* v, int pi);
static void isoDraw(HDC d) {
  int c, i, y; char t[96]; RECT r;
  static const char* HD[3] = {"DISCS", "VOLUMES", "PROGRAMS AND SAMPLES"};
  for (c = 0; c < 3; c++) {
    r = isoCol[c]; r.top -= 22; r.bottom = r.top + 20; SelectObject(d, fUiB); SetTextColor(d, RGB(0x00, 0x46, 0xD5)); SetBkMode(d, TRANSPARENT);
    DrawTextA(d, HD[c], -1, &r, DT_LEFT | DT_BOTTOM | DT_SINGLELINE);
    r = isoCol[c]; fillR(d, &r, RGB(0xFF, 0xFF, 0xFF)); FrameRect(d, &r, (HBRUSH)GetStockObject(GRAY_BRUSH));
  }
  SelectObject(d, fUi);
  for (i = isoTop[0], y = isoCol[0].top + 2; i < nImg && y + ROWH <= isoCol[0].bottom; i++, y += ROWH) {
    SetRect(&r, isoCol[0].left + 2, y, isoCol[0].right - 2, y + ROWH);
    if (i == selImg) fillR(d, &r, RGB(0x31, 0x6A, 0xC5));
    SetTextColor(d, i == selImg ? RGB(255, 255, 255) : RGB(0, 0, 0)); r.left += 6;
    DrawTextA(d, img[i].label, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  }
  if (!nImg) { SetRect(&r, isoCol[0].left + 8, isoCol[0].top + 8, isoCol[0].right - 8, isoCol[0].top + 120); SetTextColor(d, RGB(0x80, 0x80, 0x80));
    DrawTextA(d, "Put Akai discs in the isos folder, or drop them here.", -1, &r, DT_LEFT | DT_WORDBREAK); }
  if (selImg >= 0 && img[selImg].wav) {
    SetRect(&r, isoCol[1].left + 8, isoCol[1].top + 6, isoCol[1].right - 8, isoCol[1].top + 60); SetTextColor(d, RGB(0x50, 0x50, 0x50));
    DrawTextA(d, "A WAV file: one sample.", -1, &r, DT_LEFT | DT_WORDBREAK);
    SetRect(&r, isoCol[2].left + 2, isoCol[2].top + 2, isoCol[2].right - 2, isoCol[2].top + 2 + ROWH);
    xpBtn(d, &(RECT){r.left + 4, r.top + 3, r.left + 20, r.top + 19}, tick[0] ? "x" : "", 0);
    SetTextColor(d, RGB(0, 0, 0)); r.left += 28; DrawTextA(d, img[selImg].label, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  }
  for (i = isoTop[1], y = isoCol[1].top + 2; i < volRows() && y + ROWH <= isoCol[1].bottom; i++, y += ROWH) {
    AVol* v = &img[selImg].v[i];
    SetRect(&r, isoCol[1].left + 2, y, isoCol[1].right - 2, y + ROWH);
    if (i == selVol) fillR(d, &r, RGB(0x31, 0x6A, 0xC5));
    SetTextColor(d, i == selVol ? RGB(255, 255, 255) : RGB(0, 0, 0)); r.left += 6;
    sprintf(t, "%c  %s", 'A' + v->part, v->name[0] ? v->name : "(no name)"); DrawTextA(d, t, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  }
  { AVol* v = curVol(); int row = 0;
    if (v) for (i = 0; i < v->nf; i++) {
      int pr = isProg(v->f[i].type), sm = isSample(v->f[i].type); RECT bx;
      if (!pr && !sm) continue;
      if (row++ < isoTop[2]) continue;
      y = isoCol[2].top + 2 + (row - 1 - isoTop[2]) * ROWH; if (y + ROWH > isoCol[2].bottom) break;
      SetRect(&r, isoCol[2].left + 2, y, isoCol[2].right - 2, y + ROWH);
      SetRect(&bx, r.left + 4, y + 3, r.left + 20, y + 19); xpBtn(d, &bx, tick[i] ? "x" : "", tick[i] ? 2 : 0);
      SetTextColor(d, pr ? RGB(0x00, 0x46, 0xD5) : RGB(0, 0, 0)); r.left += 28;
      if (pr) sprintf(t, "PROGRAM  %s", v->f[i].name); else sprintf(t, "%s   %.1f s", v->f[i].name, (v->f[i].size - (v->f[i].type == 0xF3 ? 192 : 150)) / 2 / 44100.0);
      DrawTextA(d, t, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    } }
  xpBtn(d, &isoFolderR, "Open the isos folder", 0);
  if (isoMsg[0]) { SetRect(&r, isoFolderR.right + 16, isoFolderR.top, isoAllR.left - 16, isoFolderR.bottom); SetTextColor(d, RGB(0xB0, 0x30, 0x00)); SelectObject(d, fUiB);
    DrawTextA(d, isoMsg, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS); }
  if (curVol()) xpBtn(d, &isoAllR, "Tick all", 0);
  { int np, ns; double mb; isoSums(&np, &ns, &mb);
    if (isoBusy) strcpy(t, "STOP");
    else if (np || ns) sprintf(t, "SEND %d program%s, %d sample%s (%.1f MB)", np, np == 1 ? "" : "s", ns, ns == 1 ? "" : "s", mb);
    else strcpy(t, "SEND (tick something)");
    xpBtn(d, &isoSendR, t, isoBusy ? 2 : 0); }
}
static int isoRowAt(int c, POINT pt) { if (!PtInRect(&isoCol[c], pt)) return -1; return (pt.y - isoCol[c].top - 2) / ROWH; }
static void isoTickProgSamples(AVol* v, int pi) {            /* a program brings the samples its keygroups name, if they are in this volume */
  /* Every 12-byte run of Akai letters in the program is checked against the volume's sample names, so it works the same
     for S1000 programs (150-byte keygroups) and S3000 ones (192-byte header and keygroups), whatever the zone layout. */
  int len, k, i, j; uint8_t* b = aiRead(&img[selImg], selVol, pi, &len); char nm[13];
  if (!b) return;
  for (k = 0; k + 12 <= len; k++) {
    for (i = 0; i < 12 && b[k + i] < 41; i++) ;
    if (i < 12 || b[k] == 10) continue;                     /* not all Akai letters, or starts with a space */
    akName(b + k, nm); if (!nm[0]) continue;
    for (j = 0; j < v->nf; j++) if (isSample(v->f[j].type) && !strcmp(v->f[j].name, nm)) tick[j] = 1;
  }
  free(b);
}
static void isoSendStart(void);
static void isoDown(POINT pt, int right, int dbl) {
  int r; (void)right; (void)dbl;
  if (PtInRect(&isoSendR, pt)) { if (isoBusy) isoStop = 1; else isoSendStart(); return; }
  if (isoBusy) { setStatus("Sending: wait, or press STOP."); return; }
  if (PtInRect(&isoFolderR, pt)) { char dir[MAX_PATH]; exeDir(dir, sizeof dir, "isos"); ShellExecuteA(win, "open", dir, NULL, NULL, SW_SHOWNORMAL); isoScanned = 0; return; }
  if (PtInRect(&isoAllR, pt) && curVol()) { AVol* v = curVol(); int i, any = 0; for (i = 0; i < v->nf; i++) any |= !tick[i] && (isProg(v->f[i].type) || isSample(v->f[i].type));
    for (i = 0; i < v->nf; i++) { tick[i] = (uint8_t)(any && (isProg(v->f[i].type) || isSample(v->f[i].type))); }
    return; }
  if ((r = isoRowAt(0, pt)) >= 0) { r += isoTop[0]; if (r < nImg) isoPickImg(r); return; }
  if ((r = isoRowAt(1, pt)) >= 0) { r += isoTop[1]; if (r < volRows()) { selVol = r; isoTop[2] = 0; memset(tick, 0, sizeof tick); } return; }
  if ((r = isoRowAt(2, pt)) >= 0) {
    AVol* v = curVol(); int i, row = 0; r += isoTop[2];
    if (selImg >= 0 && img[selImg].wav) { if (r == 0) tick[0] ^= 1; return; }
    if (!v) return;
    for (i = 0; i < v->nf; i++) { if (!isProg(v->f[i].type) && !isSample(v->f[i].type)) continue; if (row++ == r) break; }
    if (i < v->nf) { tick[i] ^= 1; if (tick[i] && isProg(v->f[i].type)) isoTickProgSamples(v, i); }
  }
}
static void isoWheel(int s) {
  POINT pt; int c; GetCursorPos(&pt); ScreenToClient(win, &pt);
  for (c = 0; c < 3; c++) if (PtInRect(&isoCol[c], pt)) { isoTop[c] -= s * 3; if (isoTop[c] < 0) isoTop[c] = 0; }
}

/* ---------------- sending (the worker thread) ---------------- */
#include "isosend.h"
