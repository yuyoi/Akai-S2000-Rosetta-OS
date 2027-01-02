/* Rosetta PC: MAKE ISO. WAV files in, an Akai CD image out (S1000 format: the S2000, S1000, S3000 and the ISOS page read it).
   The writer is a C port of the Akai CD ISO Maker (akai_tool/akaitool/image.py + mapping.py), whose images rebuild real discs
   byte for byte through its own reader. Two things are Rosetta's own: a program's number (11 and up, its own sounds have 1 to
   10), and the keys of samples without a note (mkKeys). Included once by rosetta_pc.c after pages6.h.
   Limits, all of them the format's: one volume of up to 126 files (programs + samples) in one 60 MB partition. */

#define MK_MAX 125
#define MK_CLU 0x2000
#define MK_PART 0x1E00                                         /* clusters in a partition: 60 MB */
#define MK_LONG 0x7FFF00                                       /* words in one sample, at most: a file's size has 3 bytes on the disc */
#define MK_FAT 0x70A
#define MK_VOL 0xCA
typedef struct { char name[13]; int16_t* pcm; int n, root, key, loopS, loopE, pair, rate; char src[64]; uint8_t own, hdr[150]; } MkSmp;   /* key: where MULTISAMPLE puts it (the root, or a free key); pair: 0 mono, 1 = L (next is R); own: it came from the S2000 and keeps its header (hdr) */
static MkSmp mk[MK_MAX]; static int nMk = 0, mkMode = 0, mkTop = 0;                                       /* 0 MULTISAMPLE, 1 DRUM KIT, 2 ONE EACH */
static RECT mkList, mkAddR, mkRecvR, mkClrR, mkModeR[3], mkMakeR, mkInfoR;
static const char* MKMODE[3] = {"MULTISAMPLE", "DRUM KIT", "ONE EACH"};
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static void akPut(uint8_t* to, const char* s) {                /* 12 Akai letters, spaces after */
  int i, k; for (i = 0; i < 12; i++) { char c = s[i] ? (char)toupper((unsigned char)s[i]) : ' '; const char* p = c ? strchr(AKC, c) : NULL; if (!s[i]) { for (k = i; k < 12; k++) to[k] = 10; return; } to[i] = (uint8_t)(p ? p - AKC : 10); }
}
static void mkClean(char* to, const char* s, int n) {          /* any name -> Akai letters, one space between words */
  int i = 0; const char* p;
  for (p = s; *p && i < n; p++) { char c = (char)toupper((unsigned char)*p); if (c == '_') c = ' '; if (!strchr(AKC, c) || !c) c = ' '; if (c == ' ' && (!i || to[i - 1] == ' ')) continue; to[i++] = c; }
  while (i && to[i - 1] == ' ') i--;
  to[i] = 0; if (!i) strcpy(to, "SAMPLE");
}
static int mkNote(const char* base) {                          /* "PIANO C3", "bass_a#2", "060" -> 60 (C3 = 60, as the S2000 shows); -1 none */
  int i, L = (int)strlen(base);
  for (i = L - 1; i >= 0; i--) {
    const char* p = base + i; int n, sh = 0, o, neg = 0; char c = (char)toupper((unsigned char)p[0]);
    if (i && isalnum((unsigned char)base[i - 1])) continue;
    if (c >= 'A' && c <= 'G') {
      static const int SEMI[7] = {9, 11, 0, 2, 4, 5, 7}; n = SEMI[c - 'A']; p++;
      if (*p == '#') { sh = 1; p++; } else if (*p == 'b' && isdigit((unsigned char)p[1])) { sh = -1; p++; }
      if (*p == '-') { neg = 1; p++; }
      if (!isdigit((unsigned char)*p) || isalnum((unsigned char)p[1])) continue;
      o = (*p - '0') * (neg ? -1 : 1); n = (o + 2) * 12 + n + sh; if (n >= 0 && n <= 127) return n;
    } else if (isdigit((unsigned char)c)) { int v = atoi(p); const char* q = p; while (isdigit((unsigned char)*q)) q++; if (!isalnum((unsigned char)*q) && q - p >= 2 && v <= 127) return v; }
  }
  return -1;
}
/* resample to 44.1 kHz: windowed sinc, 16 taps a side (Blackman), cut off at the lower Nyquist */
static float* mkResample(const float* x, int n, int from, int* outN) {
  double step = (double)from / 44100, fc = from > 44100 ? 44100.0 / from : 1.0; int m = (int)((double)n / step), i, k; float* y = (float*)malloc(sizeof(float) * (m ? m : 1));
  for (i = 0; i < m; i++) { double t = i * step, s = 0, ws = 0; int c = (int)t;
    for (k = c - 15; k <= c + 16; k++) { double d = t - k, a = d * fc, sn, w; if (k < 0 || k >= n) continue;
      sn = fabs(a) < 1e-9 ? 1 : sin(M_PI * a) / (M_PI * a); w = fabs(d) >= 16 ? 0 : 0.42 + 0.5 * cos(M_PI * d / 16) + 0.08 * cos(2 * M_PI * d / 16); s += x[k] * sn * w; ws += sn * w; }
    y[i] = (float)(ws > 1e-9 ? s / ws * fc / fc : 0); }
  *outN = m; return y;
}
static int16_t* mkI16(const float* x, int n) { int16_t* o = (int16_t*)malloc(2 * (n ? n : 1)); int i; for (i = 0; i < n; i++) { double v = x[i] * 32767.0; o[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : (v < 0 ? v - .5 : v + .5)); } return o; }
/* a WAV: 8/16/24/32-bit or float, mono or stereo (-> an L / R pair), its smpl chunk's root and first loop */
static const char MKFULL[] = "There is no room for more samples.";
static const char* mkLoad(const char* path) {
  FILE* f = fopen(path, "rb"); uint8_t hd[12], ck[8], *data = NULL; int ch = 0, bits = 0, fmt = 0, rate = 0, root = -1, ls = -1, le = -1, n, c, i; uint32_t dsz = 0;
  char base[MAX_PATH], nm[13]; const char* b; float* lr[2] = {NULL, NULL};
  if (!f) return "Can't open it.";
  if (fread(hd, 1, 12, f) != 12 || memcmp(hd, "RIFF", 4) || memcmp(hd + 8, "WAVE", 4)) { fclose(f); return "Not a WAV file."; }
  while (fread(ck, 1, 8, f) == 8) {
    uint32_t sz = ck[4] | ck[5] << 8 | ck[6] << 16 | (uint32_t)ck[7] << 24;
    if (!memcmp(ck, "fmt ", 4)) { uint8_t fm[40] = {0}; fread(fm, 1, sz < 40 ? sz : 40, f); if (sz > 40) fseek(f, sz - 40, SEEK_CUR);
      fmt = fm[0] | fm[1] << 8; ch = fm[2]; rate = fm[4] | fm[5] << 8 | fm[6] << 16; bits = fm[14]; if (fmt == 0xFFFE && sz >= 26) fmt = fm[24] | fm[25] << 8; }
    else if (!memcmp(ck, "data", 4) && !data) { data = (uint8_t*)malloc(sz ? sz : 1); dsz = (uint32_t)fread(data, 1, sz, f); }
    else if (!memcmp(ck, "smpl", 4)) { uint8_t s[60] = {0}; uint32_t r = sz < 60 ? sz : 60; fread(s, 1, r, f); if (sz > r) fseek(f, sz - r, SEEK_CUR);
      root = s[12]; if (sz >= 60 && (s[28] | s[29] << 8)) { ls = s[44] | s[45] << 8 | s[46] << 16 | s[47] << 24; le = (s[48] | s[49] << 8 | s[50] << 16 | s[51] << 24) + 1; } }
    else fseek(f, sz, SEEK_CUR);
    if (sz & 1) fseek(f, 1, SEEK_CUR);
  }
  fclose(f);
  if (!data || !ch || !rate) { free(data); return "No sound in it."; }
  if (!((fmt == 1 && (bits == 8 || bits == 16 || bits == 24 || bits == 32)) || (fmt == 3 && bits == 32))) { free(data); return "Unknown WAV kind (8/16/24/32-bit PCM or 32-bit float only)."; }
  if (nMk + (ch > 1 ? 2 : 1) > MK_MAX) { free(data); return MKFULL; }
  n = (int)(dsz / (ch * (bits / 8)));
  if ((double)n * 44100 / rate > MK_LONG) { free(data); return "Longer than 3 minutes 10: too long for one file on an Akai disc."; }
  for (c = 0; c < 2 && c < ch; c++) lr[c] = (float*)malloc(sizeof(float) * (n ? n : 1));
  for (i = 0; i < n; i++) for (c = 0; c < ch && c < 2; c++) { const uint8_t* p = data + (i * ch + c) * (bits / 8); float v;
    if (bits == 8) v = (p[0] - 128) / 128.f; else if (bits == 16) v = (int16_t)(p[0] | p[1] << 8) / 32768.f;
    else if (bits == 24) v = (int32_t)((uint32_t)p[0] << 8 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 24) / 2147483648.f;
    else if (fmt == 3) { float q; memcpy(&q, p, 4); v = q; } else v = (int32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24) / 2147483648.f;
    lr[c][i] = v; }
  free(data);
  if (rate != 44100) { int m = n; for (c = 0; c < 2 && lr[c]; c++) { float* y = mkResample(lr[c], n, rate, &m); free(lr[c]); lr[c] = y; }
    if (ls >= 0) { ls = (int)((double)ls * 44100 / rate); le = (int)((double)le * 44100 / rate); } n = m; }
  if (n < 2) { free(lr[0]); free(lr[1]); return "Too short."; }
  if (le > n) le = n;
  if (ls >= le - 2) ls = le = -1;
  b = strrchr(path, '\\'); strncpy(base, b ? b + 1 : path, sizeof base - 1); base[sizeof base - 1] = 0; { char* e = strrchr(base, '.'); if (e) *e = 0; }
  if (root <= 0 || root > 127) { root = mkNote(base); if (root < 24) root = -1; }    /* 0 = the file doesn't say. The S2000's keys start at 24: "SNARE 07" has a number, not a note */
  for (c = 0; c < (ch > 1 ? 2 : 1); c++) {
    MkSmp* s = &mk[nMk++]; memset(s, 0, sizeof *s);
    mkClean(nm, base, ch > 1 ? 10 : 12); if (ch > 1) strcat(nm, c ? " R" : " L");
    strcpy(s->name, nm); s->pcm = mkI16(lr[c], n); s->n = n; s->rate = 44100; s->root = root < 0 ? 60 : root; s->key = root; s->loopS = ls; s->loopE = le; s->pair = ch > 1 && !c; strncpy(s->src, b ? b + 1 : path, 63);
  }
  free(lr[0]); free(lr[1]);
  return NULL;
}
static void mkUnique(void) {                                   /* two samples may not share a name */
  int i, k, t; for (i = 1; i < nMk; i++) for (t = 2, k = 0; k < i; k++) if (!strcmp(mk[i].name, mk[k].name)) { char nm[16]; int L; sprintf(nm, " %d", t++); L = (int)strlen(nm);
      mk[i].name[12 - L < (int)strlen(mk[i].name) ? 12 - L : (int)strlen(mk[i].name)] = 0; strcat(mk[i].name, nm); k = -1; }
}
/* MULTISAMPLE: samples without a note (key -1) get a key each, C3 (60) and up, then below it, so each one plays as it was recorded.
   A program has 99 keygroups at most: after that two share a key, one soft, one loud */
static void mkKeys(void) {
  int z[128] = {0}, keys = 0, i, j, k, most;
  for (i = 0; i < nMk; i++) if (mk[i].key >= 0) keys += !z[mk[i].key]++;
  for (i = 0; i < nMk; i++) if (mk[i].key < 0) {
    for (most = 0; most <= 3 - mk[i].pair && mk[i].key < 0; most++)
      for (j = 0; j < 104 && mk[i].key < 0; j++) { k = j < 68 ? 60 + j : 127 - j; if (z[k] == most && (most || keys < 99)) mk[i].key = k; }
    if (mk[i].key < 0) mk[i].key = 60;
    k = mk[i].key; keys += !z[k]; z[k] += 1 + mk[i].pair; if (mk[i].pair) mk[++i].key = k;
  }
}
static void mkClear(void) { int i; for (i = 0; i < nMk; i++) free(mk[i].pcm); nMk = 0; mkTop = 0; }
static void mkDel(int i) { int k; if (i < 0 || i >= nMk) return; free(mk[i].pcm); for (k = i; k < nMk - 1; k++) mk[k] = mk[k + 1]; nMk--; }

/* ---- the writer (image.py) ---- */
typedef struct { int lo, hi, xf, nz, z[4], pan[4], lv[4], hv[4], pb, rel; } MkKg;
typedef struct { char name[13]; int nk; MkKg* k; } MkProg;
static void put16(uint8_t* p, int v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void put32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }
static int mkVoices(int* first, int max) { int i, n = 0; for (i = 0; i < nMk && n < max; i++) { first[n++] = i; if (mk[i].pair && i + 1 < nMk) i++; } return n; }
static void mkZones(MkKg* k, int v, int lv, int hv) {          /* one voice: a sample, or an L / R pair panned apart */
  int two = mk[v].pair && v + 1 < nMk, j;
  for (j = 0; j < (two ? 2 : 1) && k->nz < 4; j++) { k->z[k->nz] = v + j; k->pan[k->nz] = two ? (j ? 50 : -50) : 0; k->lv[k->nz] = lv; k->hv[k->nz] = hv; k->nz++; }
}
static void mkStem(char* nm) { int L = (int)strlen(nm) - 2; while (L > 0 && nm[L - 1] == ' ') L--; if (L > 0) nm[L] = 0; }      /* an L / R pair's name without its last two letters */
static void mkAlone(MkProg* pr, int n) {                       /* ONE EACH: STR -L and -R make a program STR, and so does a mono STR: the later one gets a number */
  int i, k, t, L; char b[13], no[16];
  for (i = 1; i < n; i++) for (strcpy(b, pr[i].name), t = 2, k = 0; k < i; k++) if (!strcmp(pr[i].name, pr[k].name)) {
    L = sprintf(no, " %d", t++); strcpy(pr[i].name, b); if ((int)strlen(b) > 12 - L) pr[i].name[12 - L] = 0; strcat(pr[i].name, no); k = -1; }
}
static int mkPlan(MkProg* pr, int* np) {                       /* the programs for the mode; -> how many keygroups in all */
  int vf[MK_MAX], nv = mkVoices(vf, MK_MAX), i, j; *np = 0;
  if (!nv) return 0;
  if (mkMode == 2) { for (i = 0; i < nv; i++) { MkProg* p = &pr[(*np)++]; char nm[16]; strcpy(nm, mk[vf[i]].name); if (mk[vf[i]].pair) mkStem(nm);
      strcpy(p->name, nm); p->nk = 1; p->k = (MkKg*)calloc(1, sizeof(MkKg)); p->k[0].lo = 24; p->k[0].hi = 127; mkZones(&p->k[0], vf[i], 0, 127); p->k[0].rel = mk[vf[i]].loopS >= 0 ? 45 : 30; }
    mkAlone(pr, *np); return nv; }
  { MkProg* p = &pr[(*np)++]; strncpy(p->name, mk[vf[0]].name, 12); p->name[12] = 0; if (mk[vf[0]].pair) mkStem(p->name);
    p->k = (MkKg*)calloc(nv, sizeof(MkKg)); p->nk = 0;
    if (mkMode == 1) { for (i = 0; i < nv && 36 + i <= 127; i++) { MkKg* k = &p->k[p->nk++]; k->lo = k->hi = 36 + i; k->pb = 4; k->rel = 30; mkZones(k, vf[i], 0, 127); } return p->nk; }
    { int roots[MK_MAX], nr = 0, r;                              /* MULTISAMPLE: by KEY, split halfway; one KEY, several voices = velocity layers */
      for (i = 0; i < nv; i++) { for (j = 0; j < nr && roots[j] != mk[vf[i]].key; j++); if (j == nr) roots[nr++] = mk[vf[i]].key; }
      for (i = 0; i < nr; i++) for (j = i + 1; j < nr; j++) if (roots[j] < roots[i]) { int t = roots[i]; roots[i] = roots[j]; roots[j] = t; }
      if (nr > 99) nr = 99;
      for (r = 0; r < nr; r++) { MkKg* k = &p->k[p->nk++]; int g[MK_MAX], ng = 0, q, nz = 0;
        k->lo = r ? (roots[r - 1] + roots[r]) / 2 + 1 : 24; k->hi = r < nr - 1 ? (roots[r] + roots[r + 1]) / 2 : 127;
        for (i = 0; i < nv; i++) if (mk[vf[i]].key == roots[r] && nz + 1 + mk[vf[i]].pair <= 4) { g[ng++] = vf[i]; nz += 1 + mk[vf[i]].pair; }   /* a keygroup has room for 4 */
        for (q = 0; q < ng; q++) mkZones(k, g[q], (128 * q + ng / 2) / ng, (128 * (q + 1) + ng / 2) / ng - 1);
        k->xf = ng > 1; k->rel = mk[g[0]].loopS >= 0 ? 45 : 30; } }
    return p->nk; }
}
static int mkOn[MK_MAX][2];                                    /* the lowest and highest key each sample plays on, [1] = -1: none */
static int mkPlays(void) {                                     /* -> how many samples play on no key */
  MkProg pr[MK_MAX]; int np, p, kk, z, i, none = 0;
  for (i = 0; i < nMk; i++) { mkOn[i][0] = 999; mkOn[i][1] = -1; }
  mkPlan(pr, &np);
  for (p = 0; p < np; p++) { for (kk = 0; kk < pr[p].nk; kk++) if (pr[p].k[kk].hi >= 24) for (z = 0; z < pr[p].k[kk].nz; z++) { int s = pr[p].k[kk].z[z];
        if (pr[p].k[kk].lo < mkOn[s][0]) mkOn[s][0] = pr[p].k[kk].lo;
        if (pr[p].k[kk].hi > mkOn[s][1]) mkOn[s][1] = pr[p].k[kk].hi; } free(pr[p].k); }
  for (i = 0; i < nMk; i++) none += mkOn[i][1] < 0;
  return none;
}
static const char* mkWhy(int none) {
  static char t[160]; sprintf(t, "%d sample%s on no key: ", none, none == 1 ? " plays" : "s play");
  return strcat(t, mkMode == 1 ? "a DRUM KIT has 92 keys, C1 (36) to G8." : "only 4 fit on one KEY (a stereo file is two). Turn the wheel over KEY to move them.");
}
static void mkSay(const char* s) {                             /* the status text: s, then what doesn't play */
  int none = mkPlays(); char m[500]; sprintf(m, "%s%s", s, none ? mkWhy(none) : s[0] ? "" : "Every sample plays."); if (nMk || s[0]) mkTell(m);
}
static uint8_t* mkProgBytes(const MkProg* p, int no, int* len) {
  int hl = 150, i, j; uint8_t* o = (uint8_t*)calloc(1, hl + 150 * p->nk), *h = o;
  h[0] = 1; put16(h + 1, hl); akPut(h + 3, p->name); h[15] = (uint8_t)(no & 127); h[0x11] = 31; h[0x12] = 1; h[0x13] = 24; h[0x14] = 127; h[0x16] = 0xFF; h[0x17] = 99;
  h[0x19] = 80; h[0x1A] = 20; h[0x1D] = 3; h[0x21] = 50; h[0x24] = 30; h[0x27] = 2; h[0x2A] = (uint8_t)p->nk; h[0x38] = 1; h[0x3E] = h[0x3F] = h[0x40] = 10; h[0x46] = 50;
  for (i = 0; i < p->nk; i++) { uint8_t* k = o + hl + 150 * i; const MkKg* g = &p->k[i];
    k[0] = 2; put16(k + 1, i + 1 < p->nk ? hl + (i + 1) * 150 : 0); k[3] = (uint8_t)g->lo; k[4] = (uint8_t)g->hi; k[7] = 99;
    k[12] = 0; k[13] = 99; k[14] = 99; k[15] = (uint8_t)g->rel; k[20] = 0; k[21] = 99; k[22] = 99; k[23] = 99; k[0x1E] = (uint8_t)g->xf; k[0x1F] = 4; k[0x20] = k[0x21] = 0xFF;
    for (j = 0; j < 4; j++) { uint8_t* z = k + 34 + 24 * j; memset(z, 10, 12); z[20] = z[21] = z[22] = z[23] = 0xFF;
      if (j < g->nz) { akPut(z, mk[g->z[j]].name); z[12] = (uint8_t)g->lv[j]; z[13] = (uint8_t)g->hv[j]; z[18] = (uint8_t)(g->pan[j] & 255); z[19] = (uint8_t)g->pb; } } }     /* 84h-87h stay 0: all four layers follow the keys */
  *len = hl + 150 * p->nk; return o;
}
static uint8_t* mkSmpBytes(const MkSmp* s, uint32_t addr, int drum, int key, int* len) {       /* key = its root in the mode it is for */
  int n = s->n, i, loop = !drum && s->loopS >= 0; uint8_t* o = (uint8_t*)calloc(1, 150 + 2 * n), *h = o;
  h[0] = 3; h[1] = 1; h[2] = (uint8_t)key; akPut(h + 3, s->name); h[15] = 0x80; h[16] = 1; h[19] = drum ? 3 : loop ? 0 : 2;
  put32(h + 22, addr); put32(h + 26, n); put32(h + 30, 0); put32(h + 34, n);
  for (i = 0; i < 8; i++) { uint8_t* l = h + 38 + 12 * i; int at = n, ln = n < 4896 ? n : 4896, tm = 9999;
    if (!i && loop) { at = s->loopE; ln = s->loopE - s->loopS; }
    put32(l, at); put16(l + 4, 0); put32(l + 6, ln); put16(l + 10, tm); }
  h[0x88] = h[0x89] = 0xFF; put16(h + 0x8A, 44100);
  if (s->own) { memcpy(h, s->hdr, 150); h[2] = (uint8_t)key; akPut(h + 3, s->name); put32(h + 22, addr); put32(h + 26, n); if (drum) h[19] = 3; }      /* its tune, loops, start, end and rate stay */
  for (i = 0; i < n; i++) put16(o + 150 + 2 * i, s->pcm[i]);
  *len = 150 + 2 * n; return o;
}
static long long mkSize(int* files, int* clusters) {           /* what MAKE would write */
  MkProg pr[MK_MAX]; int np, i, c = 4; mkPlan(pr, &np);
  for (i = 0; i < np; i++) { c += (150 + 150 * pr[i].nk + MK_CLU - 1) / MK_CLU; free(pr[i].k); }
  for (i = 0; i < nMk; i++) c += (150 + 2 * mk[i].n + MK_CLU - 1) / MK_CLU;
  *files = np + nMk; *clusters = c; return (long long)c * MK_CLU;
}
static const char* mkWrite(const char* path, const char* vol) {
  MkProg pr[MK_MAX]; int np, nf, used, i, k, f = 0, clu, keyOf[MK_MAX]; uint16_t* fat; uint8_t* head, dir[MK_CLU]; FILE* o; uint32_t addr = 0x100; static char why[160];
  mkUnique();
  mkSize(&nf, &clu);
  if (!nMk) return "Add samples first.";
  if (nf > 126) { sprintf(why, "%d files: one volume holds 126 (programs + samples). Leave some out.", nf); return why; }
  if (clu > MK_PART) { sprintf(why, "%.1f MB: one partition holds 60 MB. Leave some out.", clu * (double)MK_CLU / 1048576); return why; }
  for (i = 0; i < nMk; i++) if (mk[i].n > MK_LONG) { sprintf(why, "%s is over 16 MB: too long for one file on an Akai disc. Leave it out.", mk[i].name); return why; }
  mkPlan(pr, &np);
  { int p, kk, z; for (i = 0; i < nMk; i++) keyOf[i] = mkMode == 0 ? mk[i].key : mk[i].root;          /* a drum sample's root = its key (mapping.drumkit) */
    for (p = 0; p < np; p++) for (kk = 0; kk < pr[p].nk; kk++) for (z = 0; z < pr[p].k[kk].nz; z++) if (mkMode == 1) keyOf[pr[p].k[kk].z[z]] = pr[p].k[kk].lo; }
  if (!(o = fopen(path, "wb"))) { for (i = 0; i < np; i++) free(pr[i].k); return "Can't write the file there."; }
  fat = (uint16_t*)calloc(clu, 2); head = (uint8_t*)calloc(3, MK_CLU); memset(dir, 0, sizeof dir);
  for (i = 0; i < 4; i++) fat[i] = 0x4000;                     /* 0-2 header + FAT, 3 the volume's directory */
  used = 4;
  for (k = 0; k < np + nMk; k++) {
    int len, n, c; uint8_t* b; uint8_t* d = dir + 24 * f++;
    if (k < np) { b = mkProgBytes(&pr[k], 10 + (mkMode == 2 ? k : 0), &len); akPut(d, pr[k].name); d[16] = 0x70; }     /* from number 11 up: Rosetta's own sounds have 1 to 10, and the S2000 plays all programs of one number together */
    else { const MkSmp* s = &mk[k - np]; b = mkSmpBytes(s, addr, mkMode == 1, keyOf[k - np], &len); addr += ((uint32_t)s->n * 2 + 0x1FF) & ~0x1FFu; akPut(d, s->name); d[16] = 0x73; }
    memset(d + 12, 0x20, 4); d[17] = (uint8_t)len; d[18] = (uint8_t)(len >> 8); d[19] = (uint8_t)(len >> 16); put16(d + 20, used); put16(d + 22, 0x041E);
    n = (len + MK_CLU - 1) / MK_CLU;
    for (c = 0; c < n; c++) fat[used + c] = (uint16_t)(c + 1 < n ? used + c + 1 : 0xC000);
    fseek(o, (long)used * MK_CLU, SEEK_SET); fwrite(b, 1, len, o); free(b); used += n;
  }
  { uint8_t* h = head; int v = 0; put16(h, clu); for (i = 4; i < 0xC6; i += 2) { v = (v + 0x0D05) & 0xFFFF; put16(h + i, v); } put16(h + 0xC6, (0xB9D5 + clu) & 0xFFFF); h[0xC8] = 0x2F; h[0xC9] = 0;
    akPut(h + MK_VOL, vol); put16(h + MK_VOL + 12, 1); put16(h + MK_VOL + 14, 3);
    for (i = 0; i < clu; i++) put16(h + MK_FAT + 2 * i, fat[i]); }
  fseek(o, 3L * MK_CLU, SEEK_SET); fwrite(dir, 1, MK_CLU, o);
  fseek(o, 0, SEEK_SET); fwrite(head, 1, 3 * MK_CLU, o);
  fseek(o, 0, SEEK_END); if (ftell(o) < (long)clu * MK_CLU) { uint8_t z = 0; fseek(o, (long)clu * MK_CLU - 1, SEEK_SET); fwrite(&z, 1, 1, o); }   /* the image ends where its last file's cluster ends */
  i = ferror(o); i |= fclose(o); free(fat); free(head); for (k = 0; k < np; k++) free(pr[k].k);
  if (i) { remove(path); return "Windows couldn't write the whole file: is the disk full?"; }
  return NULL;
}

/* ---- the page ---- */
/* where to? The volume is called what the file is called. 0 = not now */
static int mkAsk(HWND h, const char* first, char path[MAX_PATH], char vol[16]) {
  char dir[MAX_PATH], base[MAX_PATH], *e; const char* b; OPENFILENAMEA of;
  exeDir(dir, sizeof dir, "isos"); CreateDirectoryA(dir, NULL); sprintf(path, "%s.iso", first);
  memset(&of, 0, sizeof of); of.lStructSize = sizeof of; of.hwndOwner = h; of.lpstrFilter = "Akai CD image (.iso)\0*.iso\0"; of.lpstrFile = path; of.nMaxFile = MAX_PATH;
  of.lpstrInitialDir = dir; of.lpstrDefExt = "iso"; of.lpstrTitle = "The volume is called what the file is called"; of.Flags = OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
  if (!GetSaveFileNameA(&of)) return 0;
  if (isoBusy && isoFrom >= 0 && !_stricmp(img[isoFrom].path, path)) { mkTell("SEND is reading that disc now: wait until it is done, or press STOP on ISOS."); return 0; }
  b = strrchr(path, '\\'); strcpy(base, b ? b + 1 : path); e = strrchr(base, '.'); if (e) *e = 0;
  mkClean(vol, base, 12); return 1;
}
#include "isorecv.h"
#include "pages7r.h"
static void mkLayout(int w, int h) {
  int top = 44 + 14, x = 24, i;
  SetRect(&mkAddR, x, top, x + 96, top + 30); SetRect(&mkRecvR, x + 102, top, x + 240, top + 30); SetRect(&mkClrR, x + 246, top, x + 306, top + 30);
  for (i = 0; i < 3; i++) SetRect(&mkModeR[i], x + 324 + i * 122, top, x + 324 + i * 122 + 116, top + 30);
  SetRect(&mkMakeR, w - 24 - 200, top, w - 24, top + 30);
  SetRect(&mkList, 24, top + 84, w - 24, h - 32 - 46);
  SetRect(&mkInfoR, 24, mkList.bottom + 8, w - 24, mkList.bottom + 36);
  rcLayout(w, h);
}
static void mkKeyName(char* t, int n) { static const char* NN[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; sprintf(t, "%s%d", NN[n % 12], n / 12 - 2); }
static void mkDraw(HDC d) {
  int i, y, files, clu, none; char t[300]; RECT r; long long sz = mkSize(&files, &clu);
  static const char* HD[6] = {"SAMPLE (AKAI NAME)", "FROM", "KEY", "LENGTH", "LOOP", "PLAYS ON"};
  static const int CX[6] = {0, 170, 470, 540, 640, 720};
  if (rcOn) { rcDraw(d); return; }
  xpBtn(d, &mkAddR, "Add WAVs...", 0); xpBtn(d, &mkRecvR, "Receive from sampler", 0); xpBtn(d, &mkClrR, "Clear", 0);
  for (i = 0; i < 3; i++) xpBtn(d, &mkModeR[i], MKMODE[i], mkMode == i ? 2 : 0);
  xpBtn(d, &mkMakeR, nMk ? "MAKE ISO..." : "Add samples first", nMk ? 0 : 1);
  SelectObject(d, fUi); SetBkMode(d, TRANSPARENT); SetTextColor(d, RGB(0x50, 0x50, 0x50));
  SetRect(&r, 24, mkAddR.bottom + 4, mkMakeR.left - 12, mkAddR.bottom + 26);
  DrawTextA(d, mkMode == 0 ? "One program: each sample on its own keys around its KEY (wheel over KEY to change it); same KEY = velocity layers, 4 at most." :
               mkMode == 1 ? "One program: a sample on each key from C1 (36) up, played to the end." : "A program for each sample, over the whole keyboard.",
            -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  r = mkList; fillR(d, &r, RGB(0xFF, 0xFF, 0xFF)); FrameRect(d, &r, (HBRUSH)GetStockObject(GRAY_BRUSH));
  SelectObject(d, fUiB); SetTextColor(d, RGB(0x00, 0x46, 0xD5));
  for (i = 0; i < 6; i++) { RECT c; SetRect(&c, mkList.left + 8 + CX[i], mkList.top - 22, mkList.left + 8 + CX[i] + 260, mkList.top - 2); DrawTextA(d, HD[i], -1, &c, DT_LEFT | DT_BOTTOM | DT_SINGLELINE); }
  SelectObject(d, fUi);
  if (!nMk) { SetRect(&r, mkList.left + 12, mkList.top + 12, mkList.right - 12, mkList.top + 110); SetTextColor(d, RGB(0x80, 0x80, 0x80));
    DrawTextA(d, "Drop WAV files on the window (or Add WAVs...). Any rate (made 44.1 kHz), 8 to 32-bit, mono or stereo (a stereo file becomes an L and an R sample). "
                 "A note in the name (PIANO C3, BASS A#1) or the file's own root note sets KEY, others get a key each from C3 up; its loop comes along too.\r\n\r\n"
                 "Receive from sampler: pick what is in the S2000's memory, and make a disc of it as it is, or put its samples in this list.", -1, &r, DT_LEFT | DT_WORDBREAK); }
  { none = mkPlays();
    for (i = mkTop, y = mkList.top + 2; i < nMk && y + ROWH <= mkList.bottom; i++, y += ROWH) {
      RECT c; char a[16], b[16]; SetRect(&r, mkList.left + 2, y, mkList.right - 2, y + ROWH); if (i & 1) fillR(d, &r, RGB(0xF4, 0xF6, 0xFA));
      SetTextColor(d, RGB(0, 0, 0));
      SetRect(&c, mkList.left + 8, y, mkList.left + 8 + 160, y + ROWH); DrawTextA(d, mk[i].name, -1, &c, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
      SetTextColor(d, RGB(0x60, 0x60, 0x60)); SetRect(&c, mkList.left + 8 + CX[1], y, mkList.left + 8 + CX[2] - 10, y + ROWH); DrawTextA(d, mk[i].src, -1, &c, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
      SetTextColor(d, mkMode == 0 ? RGB(0, 0, 0) : RGB(0xA0, 0xA0, 0xA0)); mkKeyName(a, mkMode == 0 ? mk[i].key : mk[i].root); SetRect(&c, mkList.left + 8 + CX[2], y, mkList.left + 8 + CX[3], y + ROWH); DrawTextA(d, a, -1, &c, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
      SetTextColor(d, RGB(0, 0, 0)); sprintf(t, "%.2f s", mk[i].n / (double)mk[i].rate); SetRect(&c, mkList.left + 8 + CX[3], y, mkList.left + 8 + CX[4], y + ROWH); DrawTextA(d, t, -1, &c, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
      SetRect(&c, mkList.left + 8 + CX[4], y, mkList.left + 8 + CX[5], y + ROWH); DrawTextA(d, mkMode == 1 ? "-" : mk[i].loopS >= 0 ? "yes" : "no", -1, &c, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
      if (mkOn[i][1] >= 0) { mkKeyName(a, mkOn[i][0]); mkKeyName(b, mkOn[i][1]); if (mkOn[i][0] == mkOn[i][1]) sprintf(t, "%s (%d)", a, mkOn[i][0]); else sprintf(t, "%s .. %s", a, b); } else { strcpy(t, "no key"); SetTextColor(d, RGB(0xC0, 0x20, 0x10)); }
      SetRect(&c, mkList.left + 8 + CX[5], y, mkList.right - 8, y + ROWH); DrawTextA(d, t, -1, &c, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    } }
  sprintf(t, "%d samples, %d files of the 126 a volume holds, %.1f MB of the 60 MB a partition holds.  %s", nMk, files, sz / 1048576.0, none ? mkWhy(none) : "Right-click a row to take it out.");
  SetTextColor(d, files > 126 || clu > MK_PART || none ? RGB(0xC0, 0x20, 0x10) : RGB(0x30, 0x30, 0x30)); DrawTextA(d, t, -1, &mkInfoR, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}
static void mkAddFiles(const char** p, int n) {
  int i, bad = 0, left = 0; const char *why = NULL, *w; char m[300] = "";
  rcOn = 0;
  for (i = 0; i < n; i++) { w = nMk < MK_MAX ? mkLoad(p[i]) : MKFULL; if (w == MKFULL) left++; else if (w) { bad++; why = w; } }
  mkUnique(); mkKeys();
  if (left) sprintf(m, "%d of %d files left out: %d samples is the most (a stereo file is two). ", left, n, MK_MAX);
  if (bad) sprintf(m + strlen(m), "%d file(s) left out: %s ", bad, why);
  mkSay(m[0] ? m : "Pick how they play (MULTISAMPLE / DRUM KIT / ONE EACH), then MAKE ISO. ");
}
static void mkDrop(HDROP d) {
  UINT n = DragQueryFileA(d, 0xFFFFFFFF, NULL, 0), i; int k = 0; char (*b)[MAX_PATH] = (char (*)[MAX_PATH])malloc((size_t)(n + 1) * MAX_PATH); const char** p = (const char**)malloc((size_t)(n + 1) * sizeof *p);
  for (i = 0; b && p && i < n; i++) { DragQueryFileA(d, i, b[k], MAX_PATH); if (!_stricmp(isoExt(b[k]), ".wav")) { p[k] = b[k]; k++; } }
  DragFinish(d);
  if (k) mkAddFiles(p, k); else mkTell("MAKE ISO takes WAV files.");
  free(b); free(p);
}
static void mkAdd(HWND h) {
  static char buf[32768]; char cd[MAX_PATH] = "", (*b)[MAX_PATH]; OPENFILENAMEA of; const char *q, **p; int n, k, ok;
  memset(&of, 0, sizeof of); buf[0] = 0;
  of.lStructSize = sizeof of; of.hwndOwner = h; of.lpstrFilter = "WAV files\0*.wav\0"; of.lpstrFile = buf; of.nMaxFile = sizeof buf - 1;
  of.Flags = OFN_ALLOWMULTISELECT | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
  GetCurrentDirectoryA(sizeof cd, cd); ok = GetOpenFileNameA(&of); SetCurrentDirectoryA(cd);       /* an open window for files keeps its folder: a stick couldn't be pulled out */
  if (!ok) { if (CommDlgExtendedError() == FNERR_BUFFERTOOSMALL) mkTell("Too many files at once for that window: pick fewer, or drop them on this one."); return; }
  for (n = 0, q = buf + strlen(buf) + 1; *q; q += strlen(q) + 1) n++;                                  /* the folder, then the names; one file: its whole path */
  if (!n) { q = buf; mkAddFiles(&q, 1); return; }
  b = (char (*)[MAX_PATH])malloc((size_t)n * MAX_PATH); p = (const char**)malloc((size_t)n * sizeof *p);
  for (k = 0, q = buf + strlen(buf) + 1; b && p && *q; k++, q += strlen(q) + 1) { snprintf(b[k], MAX_PATH, "%s\\%s", buf, q); p[k] = b[k]; }
  if (k) mkAddFiles(p, k);
  free(b); free(p);
}
static void mkMake(HWND h) {
  char path[MAX_PATH], vol[16], nm[13], m[MAX_PATH + 300]; const char* why; const char* b; int i, none;
  if (!nMk) { mkTell("Add samples first: drop WAV files on the window, click Add WAVs... or Receive from sampler."); return; }
  if (rcBusy > RC_LIST) { mkTell("The S2000's samples are coming in: wait until that is done, or press STOP on Receive from sampler."); return; }      /* they may be on their way into this list, or into a file of that name */
  strcpy(nm, mk[0].name); if (mk[0].pair) mkStem(nm);
  if (!mkAsk(h, nm, path, vol)) return;
  b = strrchr(path, '\\');
  if ((why = mkWrite(path, vol))) { mkTell(why); return; }
  if ((i = isoAdd(path)) >= 0) { isoStay(i); isoPickImg(i); }     /* read again: it is a new disc now */
  none = mkPlays(); sprintf(m, "Made %s (volume %s). %s", b ? b + 1 : path, vol, none ? mkWhy(none) : i < 0 ? "The list on ISOS is full, so it isn't there: right-click a dropped disc to take it off." :
    "It's on the ISOS page now: SEND puts it in the S2000. Or burn it as a data CD (mode 1, as it is)."); mkTell(m);
}
static int mkRow(POINT pt) { if (!PtInRect(&mkList, pt)) return -1; { int i = mkTop + (pt.y - mkList.top - 2) / ROWH; return i < nMk ? i : -1; } }
static int mkDown(POINT pt, int right, HWND h) {
  int i;
  if (!right && rcTwice(pt)) return 1;
  if (rcOn) { rcDown(pt, right, h); return 1; }
  if (!right && PtInRect(&mkRecvR, pt)) { rcOpen(); return 1; }
  if (!right && PtInRect(&mkAddR, pt)) { ReleaseCapture(); mkAdd(h); return 1; }
  if (!right && PtInRect(&mkClrR, pt)) { mkClear(); return 1; }
  for (i = 0; i < 3; i++) if (PtInRect(&mkModeR[i], pt)) { mkMode = i; mkSay(""); return 1; }
  if (!right && PtInRect(&mkMakeR, pt)) { ReleaseCapture(); mkMake(h); return 1; }
  if (right && (i = mkRow(pt)) >= 0) { int two = mk[i].pair || (i && mk[i - 1].pair); int f = i && mk[i - 1].pair ? i - 1 : i; mkDel(f); if (two) mkDel(f); return 1; }
  return 0;
}
static int mkWheel(POINT pt, int s) {
  int i = mkRow(pt);
  if (rcOn) return rcWheel(pt, s);
  if (i >= 0 && mkMode == 0 && pt.x >= mkList.left + 8 + 470 && pt.x < mkList.left + 8 + 540) { int f = i && mk[i - 1].pair ? i - 1 : i, v = mk[f].key + s;
    v = v < 0 ? 0 : v > 127 ? 127 : v; mk[f].root = mk[f].key = v; if (mk[f].pair) mk[f + 1].root = mk[f + 1].key = v; mkSay(""); return 1; }
  if (PtInRect(&mkList, pt)) { int rows = (mkList.bottom - mkList.top - 4) / ROWH; mkTop -= s * 3; if (mkTop > nMk - rows) mkTop = nMk - rows; if (mkTop < 0) mkTop = 0; return 1; }
  return 0;
}

/* for checking it against the Akai CD ISO Maker: rosetta_pc --makeiso OUT.iso VOLUME MODE(0-2) a.wav b.wav ... (no window) */
static int mkCli(int argc, char** argv) {
  int i; const char* why;
  if (argc < 5) return 2;
  mkMode = atoi(argv[3]);
  for (i = 4; i < argc; i++) if ((why = mkLoad(argv[i]))) { FILE* e = fopen("makeiso_error.txt", "w"); if (e) { fprintf(e, "%s: %s\n", argv[i], why); fclose(e); } return 1; }
  mkUnique(); mkKeys();
  { char vol[16]; mkClean(vol, argv[2], 12); why = mkWrite(argv[1], vol); }
  if (why) { FILE* e = fopen("makeiso_error.txt", "w"); if (e) { fprintf(e, "%s\n", why); fclose(e); } return 1; }
  return 0;
}
