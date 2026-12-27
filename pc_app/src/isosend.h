/* Rosetta PC: sending what ISOS ticked, in the worker thread (the only one that talks SCSI).
   A sample = MIDI Sample Dump: header F0 7E 00 01 (makes sample number N = the next free one), then 127-byte packets of 40
   16-bit words, each answered ACK (F0 7E 00 7F nn) before the next. Then Akai's 2Ch "sample part" writes put the disc's name,
   root key, tune, start/end and loops into the new header (bytes 22..29 = its place in memory and its length: never written).
   A program = 07h whole header + 09h per keygroup (S3000 layout, 192 bytes each: the disc's S1000 150 + zeros; the S2000
   fills in its own links). Long messages go in 96-byte pieces: the S2000's MIDI-in ring is 256 bytes.
   All of it is plain MIDI over SCSI (09h on, 0Ch in, 0Dh/0Eh out), the way the KNOBS page talks.
   Emulator (tools/lab/akaipush.py, akaiprog.py): it makes the sample, ACKs every packet, decodes the data byte-exact, takes the
   name and root; 07h makes a new program and 09h its keygroup on the pushed sample. NOT run on a real S2000 yet: the speed
   over SCSI and the sound in its memory (the emulator has no sample memory) are untested. */

typedef struct { int img, vol, file; } UpItem;
static UpItem upList[512]; static int upN = 0;
static volatile LONG upGo = 0;
static void isoSendStart(void) {
  AVol* v = curVol(); int i;
  if (!linked) { setStatus("No S2000 yet: SEND needs it on the SCSI cable."); return; }
  if (relayHost[0] && !rawRelay) { setStatus("SEND works on a SCSI card only, not through the relay."); return; }
  upN = 0;
  if (selImg >= 0 && img[selImg].wav) { if (tick[0]) { upList[0].img = selImg; upList[0].vol = -1; upList[0].file = -1; upN = 1; } }
  else if (v) {                                             /* samples first: the programs name them */
    for (i = 0; i < v->nf && upN < 512; i++) if (tick[i] && isSample(v->f[i].type)) { upList[upN].img = selImg; upList[upN].vol = selVol; upList[upN].file = i; upN++; }
    for (i = 0; i < v->nf && upN < 512; i++) if (tick[i] && isProg(v->f[i].type)) { upList[upN].img = selImg; upList[upN].vol = selVol; upList[upN].file = i; upN++; }
  }
  if (!upN) { setStatus("Tick a program or a sample first."); return; }
  isoMsg[0] = 0; isoStop = 0; isoBusy = 1; InterlockedExchange(&upGo, 1); SetEvent(qWake);
}

/* ---- MIDI over SCSI, one message at a time, its answer read back ---- */
/* what came back and wasn't read yet: one fetch can hold two answers (an SDS WAIT and its ACK come together) */
static uint8_t aq[8192]; static int aqn = 0;
static DWORD upOnAt;
static int upOn(void) { aqn = 0; if (!sxTurn(1)) return 0; upOnAt = timeGetTime(); return 1; }
static void upBreathe(void) { if (timeGetTime() - upOnAt >= 15) { sxTurn(0); sxTurn(1); upOnAt = timeGetTime(); } }   /* MIDI IN breathes */
static int upWrite(const uint8_t* m, int n) {
  int i, g;
  for (i = 0; i < n; i += 96) { int k = n - i > 96 ? 96 : n - i; if (!sxCmd(0x0C, 0, (uint32_t)k, m + i, NULL, 0, &g, 25)) return 0; if (i + k < n) Sleep(3); }
  return 1;
}
static int upAnswer(int ms, int* at) {                     /* the next whole message: its length (0 = none in ms), copied to sxBack + 0 */
  DWORD t = timeGetTime();
  for (;;) {
    int i, m = -1, have = 0, ends = 0;
    for (i = 0; i < aqn; i++) { if (aq[i] == 0xF0) m = i; if (aq[i] == 0xF7 && m >= 0) { int len = i + 1 - m; memcpy(sxBack, aq + m, (size_t)len); memmove(aq, aq + i + 1, (size_t)(aqn - i - 1)); aqn -= i + 1; *at = 0; return len; } }
    if (m < 0) aqn = 0;                                   /* nothing that starts a message: let it go */
    if (timeGetTime() - t >= (DWORD)ms) return 0;
    if (!sxFetch(&have, &ends)) return 0;
    if (have) { if (aqn + have > (int)sizeof aq) aqn = 0; memcpy(aq + aqn, sxBack, (size_t)have); aqn += have; } else Sleep(1);
  }
}
static void upDrain(void) { int have, ends, k; aqn = 0; for (k = 0; k < 40; k++) { have = ends = 0; if (!sxFetch(&have, &ends)) break; Sleep(2); } }
static const char* upSay(const uint8_t* m, int n) {      /* a message whose answer is Akai's 16h reply */
  int at, len;
  upBreathe();
  if (!upWrite(m, n)) return "Lost the S2000 halfway";
  len = upAnswer(800, &at); if (!len) return "The S2000 didn't answer";
  if (sxBack[at + 3] == 0x16 && sxBack[at + 5]) return "The S2000 said no";
  return NULL;
}
static void upNib(Out* o, const uint8_t* b, int n) { int i; for (i = 0; i < n; i++) { ob(o, b[i] & 15); ob(o, b[i] >> 4); } }
static const char* upPart(int op, int item, int kg, int at, const uint8_t* b, int n) {     /* 2Ch / 28h / 2Ah, 64 bytes a message */
  static Out o; const char* why; int k;
  for (k = 0; k < n; k += 64) { int c = n - k > 64 ? 64 : n - k; o.n = o.msgs = 0; mPut(&o, op, item, kg, at + k, b + k, c); if ((why = upSay(o.b, o.n))) return why; }
  return NULL;
}
/* how many samples (04h) / programs (02h) the S2000 has: the count leads the answer; the long list after it is let go */
static int upCount(int op) {
  uint8_t m[6] = {0xF0, 0x47, 0, (uint8_t)op, 0x48, 0xF7}; int at, len, n;
  upBreathe(); if (!upWrite(m, 6)) return -1;
  len = upAnswer(1000, &at); if (len < 7) return -1;
  n = sxBack[at + 5] | sxBack[at + 6] << 7; upDrain(); return n;
}

/* ---- one sample ---- */
static int upDone = 0, upTotal = 0; static DWORD upT0;
static void upProgress(const char* nm, int i) {
  char s[200]; double sec = (timeGetTime() - upT0) / 1000.0;
  sprintf(s, "Sending %s (%d of %d)", nm, i + 1, upN);
  if (upDone && sec > 2 && upTotal) sprintf(s + strlen(s), ": %.0f%%, about %.0f s left", 100.0 * upDone / upTotal, (upTotal - upDone) / (upDone / sec));
  setStatus(s); PostMessage(win, WM_FRESH, 0, 0);
}
static const char* upSds(int num, const int16_t* pcm, int n, int rate, const char* nm, int item) {
  uint8_t m[127]; int i, at, len, k, pk = 0, tries; long period = (long)(1000000000.0 / rate + .5); DWORD t0, shown = timeGetTime();
  uint8_t h[21] = {0xF0, 0x7E, 0, 0x01, (uint8_t)(num & 127), (uint8_t)(num >> 7), 16, (uint8_t)(period & 127), (uint8_t)(period >> 7 & 127), (uint8_t)(period >> 14 & 127),
                   (uint8_t)(n & 127), (uint8_t)(n >> 7 & 127), (uint8_t)(n >> 14 & 127), 0, 0, 0, (uint8_t)((n - 1) & 127), (uint8_t)((n - 1) >> 7 & 127), (uint8_t)((n - 1) >> 14 & 127), 0x7F, 0xF7};
  upBreathe();
  if (!upWrite(h, 21)) return "Lost the S2000 halfway";
  for (t0 = timeGetTime();;) {                             /* WAIT (7C) = hold on, ACK (7F) = go */
    len = upAnswer(2000, &at); if (!len) return "The S2000 didn't take the sample (memory full?)";
    if (sxBack[at + 3] == 0x7F) break;
    if (sxBack[at + 3] == 0x7D || sxBack[at + 3] == 0x7E) return "The S2000 turned the sample down (memory full?)";
    if (timeGetTime() - t0 > 8000) return "The S2000 didn't take the sample";
  }
  for (i = 0; i < n; i += 40, pk++) {
    int ck = 0;
    if (isoStop) return "Stopped";
    m[0] = 0xF0; m[1] = 0x7E; m[2] = 0; m[3] = 0x02; m[4] = (uint8_t)(pk & 127);
    for (k = 0; k < 40; k++) { unsigned u = (unsigned)((i + k < n ? pcm[i + k] : 0) + 32768) & 0xFFFF; m[5 + 3 * k] = (uint8_t)(u >> 9 & 127); m[6 + 3 * k] = (uint8_t)(u >> 2 & 127); m[7 + 3 * k] = (uint8_t)((u & 3) << 5); }
    for (k = 1; k < 125; k++) ck ^= m[k];
    m[125] = (uint8_t)(ck & 127); m[126] = 0xF7;
    for (tries = 0;; tries++) {
      if (tries >= 4) return "The S2000 stopped answering the packets";
      upBreathe();
      if (!upWrite(m, 127)) return "Lost the S2000 halfway";
      len = upAnswer(500, &at);
      if (len && sxBack[at + 3] == 0x7F) break;           /* ACK; NAK (7E) or nothing = again */
      if (len && sxBack[at + 3] == 0x7D) return "The S2000 cancelled the sample";
    }
    upDone += n - i < 40 ? n - i : 40;
    if (timeGetTime() - shown > 500) { shown = timeGetTime(); upProgress(nm, item); }
  }
  return NULL;
}
static void upName(const char* name, uint8_t* to) {
  int i, end = 0;
  for (i = 0; i < 12; i++) { char c; const char* p; if (!name[i]) end = 1; c = end ? ' ' : (char)toupper((unsigned char)name[i]); p = strchr(AKC, c); to[i] = (uint8_t)(p && c ? p - AKC : 10); }
}
static int16_t* wavRead(const char* path, int* n, int* rate) {     /* 16-bit PCM WAV; stereo is mixed to one sample */
  FILE* f = fopen(path, "rb"); uint8_t hd[12], ck[8]; int ch = 0, bits = 0, k; int16_t* out = NULL; long sz;
  if (!f) return NULL;
  if (fread(hd, 1, 12, f) != 12 || memcmp(hd, "RIFF", 4) || memcmp(hd + 8, "WAVE", 4)) { fclose(f); return NULL; }
  while (fread(ck, 1, 8, f) == 8) {
    sz = ck[4] | ck[5] << 8 | ck[6] << 16 | (long)ck[7] << 24;
    if (!memcmp(ck, "fmt ", 4)) { uint8_t fm[16]; if (sz < 16 || fread(fm, 1, 16, f) != 16) break; ch = fm[2]; *rate = fm[4] | fm[5] << 8 | fm[6] << 16; bits = fm[14]; fseek(f, sz - 16 + (sz & 1), SEEK_CUR); }
    else if (!memcmp(ck, "data", 4) && ch && bits == 16) {
      int frames = (int)(sz / (2 * ch)); int16_t* raw = (int16_t*)malloc((size_t)sz + 2);
      if (!raw || fread(raw, 1, (size_t)sz, f) != (size_t)sz) { free(raw); break; }
      out = (int16_t*)malloc(sizeof(int16_t) * (size_t)(frames ? frames : 1));
      for (k = 0; k < frames; k++) { int s = 0, c; for (c = 0; c < ch; c++) s += raw[k * ch + c]; out[k] = (int16_t)(s / ch); }
      free(raw); *n = frames; break;
    } else fseek(f, sz + (sz & 1), SEEK_CUR);
  }
  fclose(f); return out;
}
static const char* upSample(UpItem* it, int item) {
  int num = upCount(4), len = 0, n = 0, rate = 44100, hl; const char* why; uint8_t* d;
  if (num < 0) return "The S2000 didn't say how many samples it has";
  if (it->vol < 0) {                                       /* a WAV */
    char nm[13]; const char* b = strrchr(img[it->img].path, '\\'); int i; uint8_t hn[12]; int16_t* pcm;
    pcm = wavRead(img[it->img].path, &n, &rate); if (!pcm) return "Only 16-bit PCM WAV files";
    why = upSds(num, pcm, n, rate, img[it->img].label, item); free(pcm); if (why) return why;
    b = b ? b + 1 : img[it->img].path;
    for (i = 0; i < 12 && b[i] && b[i] != '.'; i++) nm[i] = b[i] == '_' ? ' ' : b[i];
    nm[i] = 0; upName(nm, hn); return upPart(0x2C, num, 0, 3, hn, 12);
  }
  d = aiRead(&img[it->img], it->vol, it->file, &len); if (!d) return "Couldn't read it off the disc";
  hl = img[it->img].v[it->vol].f[it->file].type == 0xF3 ? 192 : 150;
  if (len < hl + 2 || d[0] != 3) { free(d); return "Not a sample I know"; }
  n = d[26] | d[27] << 8 | d[28] << 16 | d[29] << 24; if (n > (len - hl) / 2) n = (len - hl) / 2;
  rate = d[0x8A] | d[0x8B] << 8; if (rate < 4000 || rate > 96000) rate = d[1] ? 44100 : 22050;
  why = upSds(num, (const int16_t*)(d + hl), n, rate, img[it->img].v[it->vol].f[it->file].name, item);
  /* the disc's own fields over the new header: root, name; loops + mode + tune; start, end, the 8 loops; rate */
  { static const int R[5][2] = {{2, 1}, {3, 12}, {16, 6}, {30, 104}, {0x8A, 2}}; int k;
    for (k = 0; k < 5 && !why; k++) why = upPart(0x2C, num, 0, R[k][0], d + R[k][0], R[k][1]); }
  free(d); return why;
}

/* ---- one program ---- */
static const char* upProgram(UpItem* it) {
  static uint8_t ph[192], kg[192]; static Out o; uint8_t* d; int len, num, k, nk, hl; const char* why = NULL;
  d = aiRead(&img[it->img], it->vol, it->file, &len); if (!d) return "Couldn't read it off the disc";
  hl = img[it->img].v[it->vol].f[it->file].type == 0xF0 ? 192 : 150;
  if (len < hl || d[0] != 1) { free(d); return "Not a program I know"; }
  num = upCount(2); if (num < 0) { free(d); return "The S2000 didn't say how many programs it has"; }
  for (nk = 0; hl + (nk + 1) * hl <= len && d[hl + nk * hl] == 2 && nk < 99; nk++) ;
  if (!nk) { free(d); return "That program has no keygroups"; }
  memset(ph, 0, sizeof ph); memcpy(ph, d, (size_t)hl); ph[42] = (uint8_t)nk;
  o.n = o.msgs = 0; mHead(&o, 0x07); ob(&o, num & 127); ob(&o, num >> 7); upNib(&o, ph, 192); ob(&o, 0xF7);
  if ((why = upSay(o.b, o.n))) { free(d); return why; }
  for (k = 0; k < nk && !why; k++) {
    memset(kg, 0, sizeof kg); memcpy(kg, d + hl + hl * k, (size_t)hl);
    o.n = o.msgs = 0; mHead(&o, 0x09); ob(&o, num & 127); ob(&o, num >> 7); ob(&o, k); upNib(&o, kg, 192); ob(&o, 0xF7);
    why = upSay(o.b, o.n);
  }
  free(d); return why;
}

static void isoWork(void) {
  int i, sent = 0; const char* why = NULL; char s[220];
  if (!InterlockedExchange(&upGo, 0)) return;
  upDone = upTotal = 0;
  for (i = 0; i < upN; i++) {
    UpItem* it = &upList[i];
    if (it->vol < 0) { int n = 0, r; int16_t* p = wavRead(img[it->img].path, &n, &r); free(p); upTotal += n; }
    else { AFile* f = &img[it->img].v[it->vol].f[it->file]; if (isSample(f->type)) upTotal += (f->size - (f->type == 0xF3 ? 192 : 150)) / 2; }
  }
  upT0 = timeGetTime();
  if (!upOn()) why = "The S2000 doesn't answer";
  for (i = 0; i < upN && !why; i++) {
    UpItem* it = &upList[i]; int prog = it->vol >= 0 && isProg(img[it->img].v[it->vol].f[it->file].type);
    upProgress(it->vol < 0 ? img[it->img].label : img[it->img].v[it->vol].f[it->file].name, i);
    why = prog ? upProgram(it) : upSample(it, i);
    if (!why) sent++;
  }
  sxTurn(0);
  if (why) sprintf(s, "%s. %d of %d arrived.", why, sent, upN);
  else sprintf(s, "All %d arrived in %.0f s. They are in the S2000's memory only: SAVE there keeps them.", sent, (timeGetTime() - upT0) / 1000.0);
  strncpy(isoMsg, s, sizeof isoMsg - 1); isoMsg[sizeof isoMsg - 1] = 0; setStatus(s); isoBusy = 0; PostMessage(win, WM_FRESH, 0, 0);
}
