/* Rosetta PC: ISOS. Akai CD images (S1000 / S3000 discs: .iso .img .bin .nrg .tao) in the "isos" folder next to the .exe, or
   dropped on the window. Pick a disc, a volume, tick programs and samples, SEND: the app reads them out of the image and plays
   them into the S2000 over the SCSI cable (MIDI Sample Dump for the sound, Akai SysEx for names, loops and programs).
   WAV files dropped on the window come in the same way. Nothing on the S2000's disk changes: SAVE there keeps what came.
   The disc layout is the one U110 Studio reads (Desktop/U110_Card_Studio/src/akai.py). Included once, after pages4.h. */

/* ---------------- an Akai image ---------------- */
#define A_CLUSTER 0x2000
#define A_PSTEP 0x3C00000LL
#define AMOST 510                                              /* files in a volume */
typedef struct { char name[13]; int type, size, start, rate; } AFile;      /* rate: a sample's own, read when its volume comes on show */
typedef struct { char name[13]; int part, start, nf, rated; AFile* f; } AVol;
typedef struct { long long base; int nc; uint16_t* fat; } APart;
typedef struct { FILETIME at; char path[MAX_PATH], label[64]; int wav, frames, rate, dropped, here, np, nv; APart p[16]; AVol* v; } AImg;   /* at: the file's time when it was read; dropped: it isn't in the isos folder */
static const char AKC[] = "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.";
static void akName(const uint8_t* b, char* to) { int i; for (i = 0; i < 12; i++) to[i] = b[i] < 41 ? AKC[b[i]] : '?'; to[12] = 0; for (i = 11; i >= 0 && to[i] == ' '; i--) to[i] = 0; }
static int rdAt(HANDLE f, long long at, void* to, int n) { LARGE_INTEGER p; DWORD got = 0; p.QuadPart = at; return SetFilePointerEx(f, p, NULL, FILE_BEGIN) && ReadFile(f, to, (DWORD)n, &got, NULL) && (int)got == n; }
static void aiClose(AImg* m) { int i; for (i = 0; i < m->np; i++) free(m->p[i].fat); for (i = 0; i < m->nv; i++) free(m->v[i].f); free(m->v); m->np = m->nv = 0; m->v = NULL; }
/* A disc's file is open only while it is read, so MAKE ISO or another program can write it again. again = it is read from the
   start now; else it must still be the file that was listed (NULL if it was written since). */
static HANDLE aiFile(AImg* m, int again) {
  FILETIME t = {0, 0}; HANDLE f = CreateFileA(m->path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
  if (f == INVALID_HANDLE_VALUE) return NULL;
  GetFileTime(f, NULL, NULL, &t); if (again) m->at = t; else if (CompareFileTime(&t, &m->at)) { CloseHandle(f); return NULL; }
  return f;
}
/* where the first Akai partition starts, -1 = there is none. A .nrg rip has a lead-in: then it is found on a 2 KB step */
static long long aiFirst(HANDLE fh) {
  static const uint8_t SIG[8] = {5, 0x0d, 0x0a, 0x1a, 0x0f, 0x27, 0x14, 0x34}; uint8_t b[12], *first; long long org = -1; int i;
  if (rdAt(fh, 0, b, 12) && !memcmp(b + 4, SIG, 8)) return 0;
  if (!(first = (uint8_t*)calloc(1, 0x100000))) return -1;
  rdAt(fh, 0, first, 0x100000);                           /* a shorter file: zeros after its end */
  for (i = 4; i + 12 <= 0x100000 && org < 0; i += 2048) if (!memcmp(first + i + 4, SIG, 8)) org = i;
  free(first); return org;
}
static const char NOAKAI[] = "No Akai partition in it: not an S1000 / S3000 disc.", NOOPEN[] = "Can't open that file.";
static const char* aiCheck(AImg* m) {                      /* can it be used? Only a look at its start: a long list of remembered discs takes no time */
  HANDLE f = aiFile(m, 1); long long org; if (!f) return NOOPEN;
  org = aiFirst(f); CloseHandle(f); return org < 0 ? NOAKAI : NULL;
}
static const char* aiLook(AImg* m, HANDLE fh) {
  static uint8_t head[0x8000]; long long org = aiFirst(fh), size; LARGE_INTEGER sz; int i, k;
  if (org < 0) return NOAKAI;
  GetFileSizeEx(fh, &sz); size = sz.QuadPart;
  for (i = 0; i < 16 && org + i * A_PSTEP < size; i++) {
    APart* p = &m->p[i]; int nc;
    if (!rdAt(fh, org + i * A_PSTEP, head, 0x8000)) break;
    nc = head[0] | head[1] << 8; if (nc <= 4 || nc > 0x1E00) break;
    p->base = org + i * A_PSTEP; p->nc = nc; p->fat = (uint16_t*)malloc(2 * (size_t)nc);
    for (k = 0; k < nc; k++) p->fat[k] = (uint16_t)(head[0x70A + 2 * k] | head[0x70B + 2 * k] << 8);
    m->np = i + 1;
    for (k = 0; k < 100; k++) {
      const uint8_t* e = head + 0xCA + 16 * k; int typ = e[12] | e[13] << 8, st = e[14] | e[15] << 8, z = 0, j;
      for (j = 0; j < 12; j++) z |= e[j];
      if (typ && st >= 3 && st < nc && z) {
        AVol* v; uint8_t d[AMOST * 24]; int two = p->fat[st], most = e[12] == 1 ? 126 : 341;      /* an S1000 volume (type 1; byte 13 is its load number) has 126 places in one cluster, an S3000 one 510 in two; some tools give it only the first: 341 */
        m->v = (AVol*)realloc(m->v, sizeof(AVol) * (size_t)(m->nv + 1)); v = &m->v[m->nv]; memset(v, 0, sizeof *v);
        akName(e, v->name); v->part = i; v->start = st;
        if (!rdAt(fh, p->base + (long long)st * A_CLUSTER, d, most * 24)) continue;
        if (e[12] != 1 && two >= 3 && two < nc && rdAt(fh, p->base + (long long)st * A_CLUSTER, d, A_CLUSTER) && rdAt(fh, p->base + (long long)two * A_CLUSTER, d + A_CLUSTER, (int)sizeof d - A_CLUSTER)) most = AMOST;
        if (!(v->f = (AFile*)calloc((size_t)most, sizeof(AFile)))) continue;
        for (j = 0; j < most; j++) {
          const uint8_t* f = d + 24 * j; int fs = f[17] | f[18] << 8 | f[19] << 16, fc = f[20] | f[21] << 8, q, zz = 0;
          for (q = 0; q < 12; q++) zz |= f[q];
          if (!zz || !fs || fc < 4 || fc >= nc) continue;
          akName(f, v->f[v->nf].name); v->f[v->nf].type = f[16]; v->f[v->nf].size = fs; v->f[v->nf].start = fc; v->nf++;
        }
        m->nv++;
      }
    }
  }
  return m->nv ? NULL : "No volumes on that disc.";
}
static const char* aiOpen(AImg* m) {
  HANDLE f; const char* why; aiClose(m); if (!(f = aiFile(m, 1))) return NOOPEN;
  why = aiLook(m, f); CloseHandle(f); if (why) aiClose(m); return why;
}
static uint8_t* aiRead(AImg* m, int vol, int fi, int* len) {         /* a file out of the image, following its FAT chain */
  AVol* v = &m->v[vol]; APart* p = &m->p[v->part]; AFile* f = &v->f[fi]; int need = (f->size + A_CLUSTER - 1) / A_CLUSTER, c = f->start, k = 0;
  HANDLE h = aiFile(m, 0); uint8_t* b; if (!h) return NULL;
  if (!(b = (uint8_t*)malloc((size_t)need * A_CLUSTER))) { CloseHandle(h); return NULL; }
  while (c && c < p->nc && k < need) {
    if (!rdAt(h, p->base + (long long)c * A_CLUSTER, b + (size_t)k * A_CLUSTER, A_CLUSTER)) break;
    k++; c = p->fat[c]; if (c == 0xC000 || c == 0x4000) break;
  }
  CloseHandle(h); if (k < need) { free(b); return NULL; }
  *len = f->size; return b;
}
static int isSample(int t) { return t == 0x73 || t == 0xF3; }
static int isProg(int t) { return t == 0x70 || t == 0xF0; }
static int aiRate(const uint8_t* h) { int r = h[0x8A] | h[0x8B] << 8; return (h[15] & 0x80) && r >= 4000 ? r : h[1] ? 44100 : 22050; }   /* a sample's rate by its header, as the S2000's own LOAD takes it */
static void aiRates(AImg* m, int vol) {
  AVol* v = &m->v[vol]; uint8_t h[192]; HANDLE f; int i; if (v->rated || !(f = aiFile(m, 0))) return;
  for (i = 0; i < v->nf; i++) if (isSample(v->f[i].type) && rdAt(f, m->p[v->part].base + (long long)v->f[i].start * A_CLUSTER, h, sizeof h)) v->f[i].rate = aiRate(h);
  CloseHandle(f); v->rated = 1;
}
/* a 16-bit PCM WAV: how many frames, its rate and channels; -> where its sound starts in the file (0 = not such a WAV) */
static long wavHead(FILE* f, int* frames, int* rate, int* ch) {
  uint8_t hd[12], ck[8], fm[16]; int bits = 0; long sz; *frames = *rate = *ch = 0;
  if (fread(hd, 1, 12, f) != 12 || memcmp(hd, "RIFF", 4) || memcmp(hd + 8, "WAVE", 4)) return 0;
  while (fread(ck, 1, 8, f) == 8) {
    sz = ck[4] | ck[5] << 8 | ck[6] << 16 | (long)ck[7] << 24; if (sz < 0) return 0;
    if (!memcmp(ck, "fmt ", 4)) { if (sz < 16 || fread(fm, 1, 16, f) != 16) return 0; *ch = fm[2]; *rate = fm[4] | fm[5] << 8 | fm[6] << 16; bits = fm[14]; fseek(f, sz - 16 + (sz & 1), SEEK_CUR); }
    else if (!memcmp(ck, "data", 4) && *ch && bits == 16) { *frames = (int)(sz / (2 * *ch)); return ftell(f); }
    else fseek(f, sz + (sz & 1), SEEK_CUR);
  }
  return 0;
}
#define WAVMAX 65535                                          /* a sample's header has 16 bits for the rate: a faster WAV goes over at half of it (wavHalf) */
static int wavSent(const AImg* m) { int n = m->frames, r = m->rate; for (; r > WAVMAX; r /= 2) n /= 2; return n; }      /* so many words */
static const char* wavLook(AImg* m) {
  HANDLE h = aiFile(m, 1); FILE* f; long at = 0; int ch; if (!h) return NOOPEN;
  CloseHandle(h); if ((f = fopen(m->path, "rb"))) { at = wavHead(f, &m->frames, &m->rate, &ch); fclose(f); }
  return at ? NULL : "SEND takes 16-bit WAV files only. MAKE ISO takes the other kinds too.";
}

/* ---------------- the page ---------------- */
static void showPage(int p);
#define MAXIMG 256
static AImg img[MAXIMG]; static int nImg = 0, selImg = -1, selVol = -1, isoTop[3], isoScanned = 0, isoMore = 0;     /* isoMore: in the isos folder, but the list is full */
static uint8_t tick[AMOST];                                     /* the volume on show: 1 = send it */
static RECT isoCol[3], isoSendR, isoFolderR, isoAllR;
static volatile int isoBusy = 0, isoStop = 0; static char isoMsg[200] = "";
static const char* isoExt(const char* n) { const char* e = strrchr(n, '.'); return e ? e : ""; }
static int isoKnown(const char* n) { const char* e = isoExt(n); return !_stricmp(e, ".iso") || !_stricmp(e, ".img") || !_stricmp(e, ".bin") || !_stricmp(e, ".nrg") || !_stricmp(e, ".tao") || !_stricmp(e, ".wav"); }
static int isoFrom = -1;                                      /* the disc SEND reads from */
static void isoPickImg(int i); static void isoClamp(void);
static void isoSay(const char* s) { strncpy(isoMsg, s, sizeof isoMsg - 1); isoMsg[sizeof isoMsg - 1] = 0; setStatus(isoMsg); }
static int isoAdd(const char* path) {                         /* -> its row (the one it has, if it is on the list already), -1 = the list is full */
  int i; const char* b = strrchr(path, '\\');
  for (i = 0; i < nImg; i++) if (!_stricmp(img[i].path, path)) return i;
  if (nImg >= MAXIMG) return -1;
  memset(&img[nImg], 0, sizeof img[nImg]); strncpy(img[nImg].path, path, MAX_PATH - 1);
  strncpy(img[nImg].label, b ? b + 1 : path, 63); img[nImg].wav = !_stricmp(isoExt(path), ".wav");
  return nImg++;
}
static void isoOut(int i) {                                   /* off the list on the page, nothing more */
  int k; aiClose(&img[i]); for (k = i; k < nImg - 1; k++) img[k] = img[k + 1];
  nImg--; if (selImg == i) { selImg = selVol = -1; memset(tick, 0, sizeof tick); } else if (selImg > i) selImg--;
}
/* dropped.txt: the discs that were dropped on the window, one path a line (not copied). on = remember this one, 0 = forget it. The
   lines of files that aren't there now (a stick that isn't plugged in) stay. The disc's own file is never touched. */
static void isoKeep(const char* path, int on) {
  char f[MAX_PATH], line[MAX_PATH + 2], *all = NULL; FILE* l; int had = 0;
  exeDir(f, sizeof f, "isos"); strcat(f, "\\dropped.txt");
  if ((l = fopen(f, "rb"))) {
    fseek(l, 0, SEEK_END); all = (char*)calloc(1, (size_t)ftell(l) + 3); rewind(l);
    while (all && fgets(line, sizeof line, l)) { line[strcspn(line, "\r\n")] = 0; if (!_stricmp(line, path)) had = 1; else if (line[0]) { strcat(all, line); strcat(all, "\n"); } }
    fclose(l); if (!all) return;
  }
  if (had != on && (l = fopen(f, "w"))) { fprintf(l, "%s", all ? all : ""); if (on) fprintf(l, "%s\n", path); fclose(l); }
  free(all);
}
static void isoStay(int i) {                                  /* a new one on the list: remembered, unless it lies in the isos folder itself (that is read anyway) */
  char d[MAX_PATH]; const char *p = img[i].path, *b = strrchr(p, '\\'); exeDir(d, sizeof d, "isos");
  if (b && (size_t)(b - p) == strlen(d) && !_strnicmp(p, d, strlen(d))) return;
  img[i].dropped = 1; if (!img[i].wav) isoKeep(p, 1);
}
static void isoScan(void) {                                   /* the isos folder, again each time ISOS comes to the front; dropped.txt once */
  char dir[MAX_PATH], pat[MAX_PATH], full[MAX_PATH], line[MAX_PATH + 2]; WIN32_FIND_DATAA fd; HANDLE h; FILE* l; int i;
  for (i = isoMore = 0; i < nImg; i++) img[i].here = img[i].dropped;
  exeDir(dir, sizeof dir, "isos"); strcat(dir, "\\");
  sprintf(pat, "%s*", dir);
  if ((h = FindFirstFileA(pat, &fd)) != INVALID_HANDLE_VALUE) {
    do if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && isoKnown(fd.cFileName)) { sprintf(full, "%s%s", dir, fd.cFileName); if ((i = isoAdd(full)) >= 0) { img[i].here = 1; img[i].dropped = 0; } else isoMore++; }
    while (FindNextFileA(h, &fd)); FindClose(h); }
  sprintf(full, "%sdropped.txt", dir);
  if (!isoScanned && (l = fopen(full, "r"))) {
    while (fgets(line, sizeof line, l)) {                     /* a file that isn't there, or has no Akai partition, isn't shown */
      int had = nImg; line[strcspn(line, "\r\n")] = 0;
      if (!line[0] || GetFileAttributesA(line) == INVALID_FILE_ATTRIBUTES || (i = isoAdd(line)) != had) continue;
      if (aiCheck(&img[i])) isoOut(i); else img[i].here = img[i].dropped = 1;
    }
    fclose(l); }
  isoScanned = 1; isoClamp();
  if (isoBusy) return;                                        /* SEND reads from this list: nothing moves now */
  for (i = nImg - 1; i >= 0; i--) if (!img[i].here) isoOut(i);     /* taken out of the folder since */
  if (isoMore && nImg < MAXIMG) { isoScan(); return; }        /* that made room for the ones that did not fit */
  if (selImg >= 0) { if ((h = aiFile(&img[selImg], 0))) CloseHandle(h); else isoPickImg(selImg); }     /* the disc on show was written again since */
  isoClamp();
}
static void isoFocus(void) { if (pageNo == 10) { isoScan(); InvalidateRect(win, NULL, FALSE); } }      /* the app's window came to the front */
static void isoShow(void) {
  char s[160]; isoScan();
  sprintf(s, "This list holds %d files: %d more are in the isos folder.", MAXIMG, isoMore);
  setStatus(isoMore ? s : nImg ? "Pick a disc, then a volume, tick what you want and SEND. Drop more discs or WAVs on the window." :
                   "Put Akai discs (.iso .img .bin .nrg .tao) in the isos folder next to this program, or drop them on the window.");
}
static void isoPickVol(int i) { selVol = i; isoTop[2] = 0; memset(tick, 0, sizeof tick); aiRates(&img[selImg], i); }
static void isoPickImg(int i) {                               /* read from its start each time: it may have been written again */
  AImg* m = &img[i]; const char* why = NULL; char s[200];
  selImg = i; selVol = -1; isoTop[1] = isoTop[2] = 0; memset(tick, 0, sizeof tick); isoMsg[0] = 0;
  if (!isoBusy || isoFrom != i) why = m->wav ? wavLook(m) : aiOpen(m);     /* not while SEND reads it */
  if (why) { sprintf(s, "%s: %s", m->label, why); isoSay(s); selImg = -1; return; }
  if (m->wav) selVol = 0; else if (m->nv == 1) isoPickVol(0);
}
static void isoDrop(HDROP d) {
  char p[MAX_PATH], bad[200] = ""; UINT n = DragQueryFileA(d, 0xFFFFFFFF, NULL, 0), i; int known = 0, last = -1;
  if (pageNo != 10) showPage(10);
  for (i = 0; i < n; i++) {
    int had = nImg, k; const char* why;
    DragQueryFileA(d, i, p, sizeof p);
    if (!isoKnown(p)) continue;
    known++; if ((k = isoAdd(p)) < 0) { sprintf(bad, "The list is full (%d). Right-click a dropped disc to take it off the list.", MAXIMG); break; }
    if (k == had) {                                           /* a new one stays, and is remembered, only if it can be used */
      if ((why = img[k].wav ? wavLook(&img[k]) : aiCheck(&img[k]))) { sprintf(bad, "%s: %s", img[k].label, why); isoOut(k); continue; }
      isoStay(k);
    }
    last = k;
  }
  DragFinish(d);
  if (!known) { setStatus("Drop Akai discs (.iso .img .bin .nrg .tao) or WAV files."); return; }
  if (last >= 0) isoPickImg(last);
  if (bad[0]) isoSay(bad);
}
static void isoLayout(int w, int h) {
  int top = 44 + 14, bot = h - 32 - 50, c1 = 260, c2 = 220;
  SetRect(&isoCol[0], 24, top + 22, 24 + c1, bot);
  SetRect(&isoCol[1], 24 + c1 + 12, top + 22, 24 + c1 + 12 + c2, bot);
  SetRect(&isoCol[2], 24 + c1 + c2 + 24, top + 22, w - 24, bot);
  SetRect(&isoFolderR, 24, bot + 10, 24 + 160, bot + 40);
  SetRect(&isoAllR, isoCol[2].left, bot + 10, isoCol[2].left + 120, bot + 40);
  SetRect(&isoSendR, w - 24 - 260, bot + 10, w - 24, bot + 40);
  isoClamp();
}
#define ROWH 22
static int volRows(void) { return selImg >= 0 && !img[selImg].wav ? img[selImg].nv : 0; }
static AVol* curVol(void) { return selImg >= 0 && !img[selImg].wav && selVol >= 0 && selVol < img[selImg].nv ? &img[selImg].v[selVol] : NULL; }
static int isoRows(int c) { return (isoCol[c].bottom - isoCol[c].top - 2) / ROWH; }                    /* the whole rows that fit */
static void isoClamp(void) {                                  /* each list stops at its last full page */
  int n[3] = {nImg, volRows(), 0}, c, i; AVol* v = curVol();
  if (v) for (i = 0; i < v->nf; i++) n[2] += isProg(v->f[i].type) || isSample(v->f[i].type);
  for (c = 0; c < 3; c++) { if (isoTop[c] > n[c] - isoRows(c)) isoTop[c] = n[c] - isoRows(c); if (isoTop[c] < 0) isoTop[c] = 0; }
}
static void isoSums(int* np, int* ns, double* mb) {
  AVol* v = curVol(); int i; *np = *ns = 0; *mb = 0;
  if (selImg >= 0 && img[selImg].wav) { *ns = tick[0]; if (tick[0]) *mb = wavSent(&img[selImg]) * 2 / 1048576.0; return; }     /* 16-bit mono is what goes out */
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
      if (pr) sprintf(t, "PROGRAM  %s", v->f[i].name); else sprintf(t, "%s   %.1f s", v->f[i].name, (v->f[i].size - (v->f[i].type == 0xF3 ? 192 : 150)) / 2 / (v->f[i].rate ? v->f[i].rate : 44100.0));
      DrawTextA(d, t, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    } }
  xpBtn(d, &isoFolderR, "Open the isos folder", 0);
  SetRect(&r, isoFolderR.right + 16, isoFolderR.top, isoAllR.left - 16, isoFolderR.bottom); SetTextColor(d, isoMsg[0] ? RGB(0xB0, 0x30, 0x00) : RGB(0x80, 0x80, 0x80)); SelectObject(d, isoMsg[0] ? fUiB : fUi);
  DrawTextA(d, isoMsg[0] ? isoMsg : "Right-click a dropped disc to take it off the list.", -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  if (curVol()) xpBtn(d, &isoAllR, "Tick all", 0);
  { int np, ns; double mb; isoSums(&np, &ns, &mb);
    if (isoBusy) strcpy(t, "STOP");
    else if (np || ns) sprintf(t, "SEND %d program%s, %d sample%s (%.1f MB)", np, np == 1 ? "" : "s", ns, ns == 1 ? "" : "s", mb);
    else strcpy(t, "SEND (tick something)");
    xpBtn(d, &isoSendR, t, isoBusy ? 2 : 0); }
}
static int isoRowAt(int c, POINT pt) { int r = (pt.y - isoCol[c].top - 2) / ROWH; return PtInRect(&isoCol[c], pt) && r < isoRows(c) ? r : -1; }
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
  int r; (void)dbl;
  if (PtInRect(&isoSendR, pt)) { if (isoBusy) isoStop = 1; else isoSendStart(); return; }
  if (isoBusy) { setStatus("Sending: wait, or press STOP."); return; }
  if (PtInRect(&isoFolderR, pt)) { char dir[MAX_PATH]; exeDir(dir, sizeof dir, "isos"); ShellExecuteA(win, "open", dir, NULL, NULL, SW_SHOWNORMAL); return; }     /* isoFocus() reads it again when the user comes back */
  if (right && (r = isoRowAt(0, pt)) >= 0) {
    char s[200]; r += isoTop[0]; if (r >= nImg) return;
    if (!img[r].dropped) sprintf(s, "%s is in the isos folder: take the file out of there, then it is off the list.", img[r].label);
    else { isoKeep(img[r].path, 0); sprintf(s, "%s is off the list. The file itself is still where it was.", img[r].label); isoOut(r); isoClamp(); isoMsg[0] = 0; }
    setStatus(s); return;
  }
  if (PtInRect(&isoAllR, pt) && curVol()) { AVol* v = curVol(); int i, any = 0; for (i = 0; i < v->nf; i++) any |= !tick[i] && (isProg(v->f[i].type) || isSample(v->f[i].type));
    for (i = 0; i < v->nf; i++) { tick[i] = (uint8_t)(any && (isProg(v->f[i].type) || isSample(v->f[i].type))); }
    return; }
  if ((r = isoRowAt(0, pt)) >= 0) { r += isoTop[0]; if (r < nImg) isoPickImg(r); return; }
  if ((r = isoRowAt(1, pt)) >= 0) { r += isoTop[1]; if (r < volRows()) isoPickVol(r); return; }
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
  for (c = 0; c < 3; c++) if (PtInRect(&isoCol[c], pt)) isoTop[c] -= s * 3;
  isoClamp();
}

/* ---------------- sending (the worker thread) ---------------- */
#include "isosend.h"
