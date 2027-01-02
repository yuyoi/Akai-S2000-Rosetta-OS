/* Rosetta PC: sending what ISOS ticked, in the worker thread (the only one that talks SCSI).
   A sample = MIDI Sample Dump: header F0 7E 00 01, then 127-byte packets of 40 16-bit words, each answered ACK (F0 7E 00 7F nn)
   before the next. The S2000 calls it "MIDI nn" (nn = the dump's number) and lists it where its first free block is, so it is
   looked up by that name. Then its header is read (0Ah), gets the disc's name, root key, tune, start/end and loops, and goes
   back (0Bh; bytes 22..29 = its place in memory and its length stay): this also ties the programs in memory to it.
   A program = 07h whole header + 09h per keygroup (S3000 layout, 192 bytes each: the disc's S1000 150 + zeros; the S2000
   fills in its own links). The S2000 lists programs by number, so the new one is looked up too, by its name and number.
   A sample or program that was there with the same name is replaced. Long messages go in 96-byte pieces: the S2000's MIDI-in
   ring is 256 bytes. All of it is plain MIDI over SCSI (09h on, 0Ch in, 0Dh/0Eh out), the way the KNOBS page talks; what
   plays meanwhile goes out between two messages.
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
  if (rcBusy) { mkTell("The S2000's samples are coming in: wait until that is done, or press STOP on MAKE ISO."); return; }
  if (rsOn) { setStatus("RESAMPLE is recording: stop it first."); return; }
  upN = 0;
  if (selImg >= 0 && img[selImg].wav) { if (tick[0]) { upList[0].img = selImg; upList[0].vol = -1; upList[0].file = -1; upN = 1; } }
  else if (v) {                                             /* samples first: the programs name them */
    for (i = 0; i < v->nf && upN < 512; i++) if (tick[i] && isSample(v->f[i].type)) { upList[upN].img = selImg; upList[upN].vol = selVol; upList[upN].file = i; upN++; }
    for (i = 0; i < v->nf && upN < 512; i++) if (tick[i] && isProg(v->f[i].type)) { upList[upN].img = selImg; upList[upN].vol = selVol; upList[upN].file = i; upN++; }
  }
  if (!upN) { setStatus("Tick a program or a sample first."); return; }
  isoMsg[0] = 0; isoStop = 0; isoFrom = selImg; isoBusy = 1; InterlockedExchange(&upGo, 1); SetEvent(qWake);
}

/* ---- MIDI over SCSI, one message at a time, its answer read back ---- */
/* what came back and wasn't read yet: one fetch can hold two answers (an SDS WAIT and its ACK come together) */
static uint8_t aq[8192]; static int aqn = 0;
static DWORD upOnAt;
static int upOn(void) { aqn = 0; if (!sxTurn(1)) return 0; upOnAt = timeGetTime(); return 1; }
/* The notes that wait go out. The S2000 empties its mailbox only when it is done with a message: what finds no room in it waits here
   and not in midiPump, the answer has to be fetched. Without Rosetta it has no mailbox and can't play them: they are let go, only
   PANEL's keys and wheel go out */
static void upPump(void) {
  Ev e;
  if (osVer == -1) {
    while (pop(&e)) if (e.t != EV_MIDI) {
      static const uint8_t none[3] = {0, 0, 0}; uint8_t o[5] = {0, 0, 0, 0, 0};
      if (e.t == EV_KEY) o[0] = (uint8_t)((e.b ? 0x40 : 0xC0) | e.a); else o[2] = e.a;
      remote(0, none, o);
    }
    return;
  }
  if (used > 30) readGlass();
  if (used <= 30) midiPump();
}
static void upBreathe(void) {                              /* between two messages: notes, PANEL's screen follows, MIDI IN breathes */
  static DWORD seen; upPump(); if (timeGetTime() - seen >= 100) { seen = timeGetTime(); readGlass(); }
  if (timeGetTime() - upOnAt >= (relayHost[0] && !rawRelay ? 150u : 15u)) { sxTurn(0); sxTurn(1); upOnAt = timeGetTime(); }
}
/* A question stands on its screen (Delete 1 sample? ABORT / GO). A sample that comes or goes makes the S2000 draw the page behind it again, but its
   keys still answer the question: the one under NAME deletes. Akai's own OS does that too, with any editor. So it gets answered first. Only
   Rosetta shows us the screen */
static void upAsks(volatile int* stop, DWORD* t0) {
  char q[17], s[120]; int t, n; DWORD from = timeGetTime();
  for (t = 0; !*stop && !leaving && readGlass() && osVer != -1; t++) {
    memcpy(q, glass.text + 16, 16); q[16] = 0; if (!strstr(q, "ABORT") || (!strstr(q, "GO") && !strstr(q, "CONT"))) break;
    memcpy(q, glass.text, 16); for (n = 16; n && q[n - 1] == ' '; n--) ; q[n] = 0;
    sprintf(s, "The S2000 asks \"%s\". Answer that on it first, then this goes on.", q); if (t % 20 == 0) setStatus(s);
    upBreathe(); Sleep(50);
  }
  if (t) *t0 += timeGetTime() - from;
}
static int upWrite(const uint8_t* m, int n) {
  int i, g;
  for (i = 0; i < n; i += 96) { int k = n - i > 96 ? 96 : n - i; if (!sxCmd(0x0C, 0, (uint32_t)k, m + i, NULL, 0, &g, 25)) return 0; if (i + k < n) Sleep(3); }
  return 1;
}
static int upAnswer(int ms, int* at) {                     /* the next whole message: its length (0 = none in ms), copied to sxBack + 0 */
  DWORD t = timeGetTime(), got = t;
  for (;;) {
    int i, m = -1, have = 0, ends = 0;
    for (i = 0; i < aqn; i++) { if (aq[i] == 0xF0) m = i; if (aq[i] == 0xF7 && m >= 0) { int len = i + 1 - m; memcpy(sxBack, aq + m, (size_t)len); memmove(aq, aq + i + 1, (size_t)(aqn - i - 1)); aqn -= i + 1; *at = 0; return len; } }
    if (m < 0) aqn = 0;                                   /* nothing that starts a message: let it go */
    if (timeGetTime() - (aqn ? got : t) >= (DWORD)ms) return 0;     /* half an answer: the time counts from its last bytes, a long list takes a while on a slow PC */
    if (!sxFetch(&have, &ends)) return 0;
    if (have) { if (aqn + have > (int)sizeof aq) { aqn = 0; return 0; } memcpy(aq + aqn, sxBack, (size_t)have); aqn += have; got = timeGetTime(); }
    else { if (!aqn && timeGetTime() - t >= 5) upPump(); Sleep(1); }     /* it is still busy with the message: notes don't wait for that */
  }
}
static void upDrain(void) { int have, ends, k; aqn = 0; for (k = 0; k < 40; k++) { have = ends = 0; if (!sxFetch(&have, &ends)) break; Sleep(2); } }
static const char UPNONE[] = "The S2000 didn't answer", UPLOST[] = "Lost the S2000 halfway", UPFULL[] = "The S2000 turned the sample down (memory full?)";
/* the answer that is waited for, its length: Akai's (47h: this code, or 16h = yes / no) or the sample dump's (7Eh). One that comes too late for an earlier message is let go */
static int upWait(int ms, int maker, int code) {
  int at, len; while ((len = upAnswer(ms, &at)) && (sxBack[1] != maker || (code && sxBack[3] != code && sxBack[3] != 0x16))) ;
  return len;
}
/* a question; its answer (code + 1, it repeats what was asked for) is in sxBack, whole: want = its length, 0 = a list, as long as
   it says. A long answer that isn't fetched at once comes cut short: then it is asked again */
static int upAsk(const uint8_t* m, int n, int want) {
  int len, tries;
  for (tries = 0; tries < 4; tries++) {
    upBreathe(); if (!upWrite(m, n)) return 0;
    len = upWait(1000, 0x47, m[3] + 1);
    if (len && sxBack[3] == m[3] + 1 && len == (want ? want : 8 + 12 * (sxBack[5] | sxBack[6] << 7)) && !memcmp(sxBack + 5, m + 5, (size_t)n - 6)) return 1;
    upDrain();
  }
  return 0;
}
/* a message that Akai's 16h answers. again = how often it goes once more when no answer comes (only what does no harm twice).
   With many samples and programs in memory the S2000 needs seconds for some: it ties all of them together again */
static const char* upSay(const uint8_t* m, int n, int again) {
  int len;
  do { upBreathe(); if (!upWrite(m, n)) return UPLOST; len = upWait(10000, 0x47, 0x16); } while (!len && !isoStop && again--);
  return !len ? UPNONE : sxBack[5] ? "The S2000 said no" : NULL;
}
static void upNib(Out* o, const uint8_t* b, int n) { int i; for (i = 0; i < n; i++) { ob(o, b[i] & 15); ob(o, b[i] >> 4); } }
static Out upO;
static const char* upWhole(int op, int item, int kg, const uint8_t* b) {     /* 07h a program's header, 09h a keygroup (kg), 0Bh a sample's header: 192 bytes */
  upO.n = upO.msgs = 0; mHead(&upO, op); ob(&upO, item & 127); ob(&upO, item >> 7); if (op == 9) ob(&upO, kg); upNib(&upO, b, 192); ob(&upO, 0xF7);
  return upSay(upO.b, upO.n, op == 7 ? 0 : 2);              /* 07h never twice: see upProgram */
}
/* the names of its programs (02h) or samples (04h) in the order the S2000 has them now -> how many, -1 = no answer */
static uint8_t upNm[512][12];
static int upNames(int op) {
  uint8_t m[6] = {0xF0, 0x47, 0, (uint8_t)op, 0x48, 0xF7}; int n; if (!upAsk(m, 6, 0)) return -1;
  n = sxBack[5] | sxBack[6] << 7; if (n > 512) n = 512;
  memcpy(upNm, sxBack + 7, 12 * (size_t)n); return n;
}
static int upFind(int n, const uint8_t* nm, int but) { int i; for (i = 0; i < n; i++) if (i != but && !memcmp(upNm[i], nm, 12)) return i; return -1; }
static int upNum(int i) { upO.n = upO.msgs = 0; mPart(&upO, 0x27, i, 0, 15, 1); return upAsk(upO.b, upO.n, 15) ? sxBack[12] | sxBack[13] << 4 : -1; }     /* the number of the program in place i, 0 = number 1; -1 = no answer */
/* the same for the names just read into upNm. Each is asked once a SEND: with 60 programs the asking would take a minute */
static uint8_t knNm[512][12], knNo[512]; static int knN = 0;
static void upKnow(const uint8_t* nm, int no) { int k; for (k = 0; k < knN && memcmp(knNm[k], nm, 12); k++) ; if (k < 512) { memcpy(knNm[k], nm, 12); knNo[k] = (uint8_t)no; if (k == knN) knN++; } }
static int upNumOf(int i) { int k; for (k = 0; k < knN; k++) if (!memcmp(knNm[k], upNm[i], 12)) return knNo[k]; if ((k = upNum(i)) >= 0) upKnow(upNm[i], k); return k; }
static const char* upDel(int i) { uint8_t m[8] = {0xF0, 0x47, 0, 0x14, 0x48, (uint8_t)(i & 127), (uint8_t)(i >> 7), 0xF7}; return upSay(m, 8, 0); }          /* the sample in place i goes */

/* ---- one sample ---- */
static int upDone = 0, upTotal = 0, upSame = 0; static DWORD upT0;     /* upSame: one with that name was there before */
static void upProgress(const char* nm, int i) {
  char s[200]; double sec = (timeGetTime() - upT0) / 1000.0;
  sprintf(s, "Sending %s (%d of %d)", nm, i + 1, upN);
  if (upDone && sec > 2 && upTotal) sprintf(s + strlen(s), ": %.0f%%, about %.0f s left", 100.0 * upDone / upTotal, (upTotal - upDone) / (upDone / sec));
  if (timeGetTime() - isoTold > 8000) setStatus(s);
  PostMessage(win, WM_FRESH, 0, 0);
}
/* last = where the dump's header says the loop ends. A disc's sample: 0, it brings its own loops, and only then the first word sits
   where the S2000's header says (else up to 15 words later). A WAV: its last word; the S2000 sets start and loop to fit */
static const char* upSds(int num, const int16_t* pcm, int n, int rate, int last, const char* nm, int item) {
  uint8_t m[127]; int i, len, k, pk = 0, tries; long period = (long)(1000000000.0 / rate + .5); DWORD t0, shown = timeGetTime();
  uint8_t h[21] = {0xF0, 0x7E, 0, 0x01, (uint8_t)(num & 127), (uint8_t)(num >> 7), 16, (uint8_t)(period & 127), (uint8_t)(period >> 7 & 127), (uint8_t)(period >> 14 & 127),
                   (uint8_t)(n & 127), (uint8_t)(n >> 7 & 127), (uint8_t)(n >> 14 & 127), 0, 0, 0, (uint8_t)(last & 127), (uint8_t)(last >> 7 & 127), (uint8_t)(last >> 14 & 127), 0x7F, 0xF7};
  if (n > 0x1FFFFF) return "Longer than 47 seconds: too long for SEND, LOAD it from a disc instead";     /* the dump's header has 21 bits for it */
  upBreathe();
  if (!upWrite(h, 21)) return UPLOST;
  for (t0 = timeGetTime(), k = 3000;;) {                    /* WAIT (7C) = hold on, it may be making room: up to a minute; ACK (7F) = go */
    len = upWait(500, 0x7E, 0);
    if (len && sxBack[3] == 0x7F) break;
    if (len && sxBack[3] != 0x7C) return UPFULL;
    if (len) k = 60000; else if (isoStop) return "Stopped"; else if (timeGetTime() - t0 > (DWORD)k) return "The S2000 didn't take the sample (memory full?)";
  }
  for (i = 0; i < n; i += 40, pk++) {
    int ck = 0;
    if (isoStop) return "Stopped";
    m[0] = 0xF0; m[1] = 0x7E; m[2] = 0; m[3] = 0x02; m[4] = (uint8_t)(pk & 127);
    for (k = 0; k < 40; k++) { unsigned u = (unsigned)((i + k < n ? pcm[i + k] : 0) + 32768) & 0xFFFF; m[5 + 3 * k] = (uint8_t)(u >> 9 & 127); m[6 + 3 * k] = (uint8_t)(u >> 2 & 127); m[7 + 3 * k] = (uint8_t)((u & 3) << 5); }
    for (k = 1; k < 125; k++) ck ^= m[k];
    m[125] = (uint8_t)(ck & 127); m[126] = 0xF7;
    for (tries = 0;; tries++) {
      if (tries >= 4 || (tries && isoStop)) return isoStop ? "Stopped" : "The S2000 stopped answering the packets";
      upBreathe();
      if (!upWrite(m, 127)) return UPLOST;
      /* after the last packet the S2000 finishes the sample: with a lot in its memory that takes seconds */
      do len = upWait(i + 40 >= n ? 10000 : 500, 0x7E, 0); while (len && (sxBack[3] == 0x7C || (sxBack[3] == 0x7F && sxBack[4] != (pk & 127))));     /* a WAIT, or the ACK of an older packet: its own comes */
      if (len && sxBack[3] == 0x7F) break;                 /* ACK; NAK (7E) or nothing = again */
      if (len && sxBack[3] == 0x7D) { if (tries && i + 40 >= n) break; return "The S2000 cancelled the sample"; }     /* the last packet again: it has them all */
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
/* every second word of it, after what would fold down was filtered out (63 taps, flat to 17 kHz at 96 kHz) */
static int16_t* wavHalf(int16_t* p, int* n) {
  const double PI = 3.14159265358979; double c[32], sum = 0; int i, k, m = *n / 2; int16_t* o = (int16_t*)malloc(sizeof *o * (size_t)(m ? m : 1));
  for (k = 0; k < 32; k++) { c[k] = (k ? sin(PI * .45 * k) / (PI * k) : .45) * (.42 + .5 * cos(PI * k / 32) + .08 * cos(2 * PI * k / 32)); sum += k ? 2 * c[k] : c[k]; }
  for (i = 0; o && i < m; i++) {
    double v = 0; for (k = -31; k < 32; k++) { int at = 2 * i + k; v += c[abs(k)] * p[at < 0 ? 0 : at >= *n ? *n - 1 : at]; }
    v = floor(v / sum + .5); o[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
  }
  free(p); *n = m; return o;
}
static int16_t* wavRead(const char* path, int* n, int* rate) {     /* 16-bit PCM WAV; stereo is mixed to one sample */
  FILE* f = fopen(path, "rb"); int16_t *out = NULL, *raw; int ch, k; size_t sz; if (!f) return NULL;
  if (wavHead(f, n, rate, &ch)) {
    sz = (size_t)*n * 2 * (size_t)ch; raw = (int16_t*)malloc(sz + 2);
    if (raw && fread(raw, 1, sz, f) == sz && (out = (int16_t*)malloc(sizeof(int16_t) * (size_t)(*n ? *n : 1))))
      for (k = 0; k < *n; k++) { int s = 0, c; for (c = 0; c < ch; c++) s += raw[k * ch + c]; out[k] = (int16_t)(s / ch); }
    free(raw);
  }
  fclose(f); while (out && *rate > WAVMAX) { out = wavHalf(out, n); *rate /= 2; }
  return out;
}
/* the words into a new sample; dn = what the S2000 calls it for now. No room beside an older sample with the name it gets (nm): then that one goes first */
static const char* upDump(const int16_t* pcm, int n, int rate, int last, const uint8_t* nm, uint8_t* dn, const char* label, int item) {
  int cnt, num, old, gone = 0; char t[16]; const char* why;
  for (;;) {
    if ((cnt = upNames(4)) < 0) return "The S2000 didn't say which samples it has";
    for (num = cnt;; num++) { sprintf(t, "MIDI%6d", num); upName(t, dn); if (upFind(cnt, dn, -1) < 0 && memcmp(dn, nm, 12)) break; }     /* a free one: a dump deletes the sample that has its name */
    old = upFind(cnt, nm, -1); if (!gone) upSame = old >= 0;
    if ((why = upSds(num, pcm, n, rate, last, label, item)) != UPFULL || gone || old < 0) return why;
    if ((why = upDel(old)) && why != UPNONE) return why;     /* no answer: the next try shows if it's gone */
    gone = 1;
  }
}
/* Its own name, and from a disc (d) the disc's fields over the S2000's: band, root, loops, mode, tune, start, end, rate. An older
   sample with that name goes now: programs find a sample by its name. The places are asked again after each step: they move */
static const char* upHead(const uint8_t* dn, const uint8_t* nm, const uint8_t* d, int hl) {
  uint8_t m[8] = {0xF0, 0x47, 0, 0x0A, 0x48, 0, 0, 0xF7}, h[192]; int cnt, at, old, k; const char* why;
  for (k = 0;; k++) {
    if ((cnt = upNames(4)) < 0) return "The S2000 didn't say which samples it has";
    if ((at = upFind(cnt, dn, -1)) < 0) return "The S2000 doesn't have the sample that was sent";
    if ((old = upFind(cnt, nm, at)) < 0) break;
    if ((why = upDel(old)) && (why != UPNONE || k > 3)) return why;     /* no answer: the next list says if it's gone */
  }
  m[5] = (uint8_t)(at & 127); m[6] = (uint8_t)(at >> 7);
  if (!upAsk(m, 8, 392)) return UPNONE;
  for (k = 0; k < 192; k++) h[k] = (uint8_t)(sxBack[7 + 2 * k] | sxBack[8 + 2 * k] << 4);
  if (memcmp(h + 3, dn, 12)) return "The S2000's samples moved: try again";     /* never into another sample */
  if (d) { memcpy(h + 1, d + 1, 21); memcpy(h + 30, d + 30, 104); memcpy(h + 0x8A, d + 0x8A, hl == 192 ? 3 : 2); }
  else h[19] = 2;                                          /* a WAV plays once: the dump made a loop over all of it */
  memcpy(h + 3, nm, 12); return upWhole(0x0B, at, 0, h);
}
static const char* upSample(UpItem* it, int item) {
  AImg* m = &img[it->img]; int len = 0, n = 0, rate = 44100, hl; const char* why; uint8_t *d, nm[12], dn[12]; AFile* f;
  if (it->vol < 0) {                                       /* a WAV */
    char t[13]; const char* b = strrchr(m->path, '\\'); int i; int16_t* pcm;
    pcm = wavRead(m->path, &n, &rate); if (!pcm) return "Only 16-bit PCM WAV files";
    b = b ? b + 1 : m->path;
    for (i = 0; i < 12 && b[i] && b[i] != '.'; i++) t[i] = b[i] == '_' ? ' ' : b[i];
    t[i] = 0; upName(t, nm);
    why = upDump(pcm, n, rate, n - 1, nm, dn, m->label, item); free(pcm); return why ? why : upHead(dn, nm, NULL, 0);
  }
  d = aiRead(m, it->vol, it->file, &len); if (!d) return "Couldn't read it off the disc";
  f = &m->v[it->vol].f[it->file]; hl = f->type == 0xF3 ? 192 : 150;
  if (len < hl + 2 || d[0] != 3) { free(d); return "Not a sample I know"; }
  n = d[26] | d[27] << 8 | d[28] << 16 | d[29] << 24; if (n > (len - hl) / 2) n = (len - hl) / 2;
  memcpy(nm, d + 3, 12);
  why = upDump((const int16_t*)(d + hl), n, aiRate(d), 0, nm, dn, f->name, item); if (!why) why = upHead(dn, nm, d, hl);
  free(d); return why;
}

/* ---- one program ---- */
static char upNew[64]; static int upNews = 0;               /* the programs that got another number: "KICK 11, ..." */
static int upOpen = 0;                                      /* the program that is open on KNOBS was among them */
static void upTell(const uint8_t* nm, int no) {
  char t[13]; akName(nm, t);
  if (strlen(upNew) < 28) sprintf(upNew + strlen(upNew), "%s%s %d", upNews ? ", " : "", t, no + 1); else if (upNew[strlen(upNew) - 1] != 'e') strcat(upNew, " and more");
  upNews++;
}
static const char* upKeygroup(const uint8_t* d, int hl, int at, int k) { uint8_t kg[192] = {0}; memcpy(kg, d + hl + hl * k, (size_t)hl); return upWhole(0x09, at, k, kg); }
static const char* upProgram(UpItem* it) {
  uint8_t ph[192] = {0}, *d, nm[12], busy[128] = {0}; AImg* m = &img[it->img]; int len, n, i, k, nk, hl, own, no, at, old = -1; const char* why = NULL;
  d = aiRead(m, it->vol, it->file, &len); if (!d) return "Couldn't read it off the disc";
  hl = m->v[it->vol].f[it->file].type == 0xF0 ? 192 : 150;
  if (len < hl || d[0] != 1) { free(d); return "Not a program I know"; }
  for (nk = 0; hl + (nk + 1) * hl <= len && d[hl + nk * hl] == 2 && nk < 99; nk++) ;
  if (!nk) { free(d); return "That program has no keygroups"; }
  /* its own number, unless a program with another name has it: the S2000 plays all programs of one number together. Then the next free one */
  memcpy(nm, d + 3, 12); own = d[15] & 127;
  for (n = upNames(2), i = 0; i < n; i++) { if (!memcmp(upNm[i], nm, 12)) old = i; else if ((k = upNumOf(i)) < 0) n = -1; else busy[k & 127] = 1; }
  if (n < 0) { free(d); return "The S2000 didn't say which programs it has"; }
  for (k = 0; k < 128 && busy[(own + k) & 127]; k++) ;
  no = (own + k) & 127;
  memcpy(ph, d, (size_t)hl); ph[42] = (uint8_t)nk; ph[15] = (uint8_t)no; upSame = old >= 0;
  { char t[16]; akName(nm, t); EnterCriticalSection(&cs); if (kItem >= 0 && !strcmp(t, progName[kItem])) upOpen = 1; LeaveCriticalSection(&cs); }
  /* 07h at a place behind any list = a new program; an old one with that name goes. If that one never got a keygroup (a SEND that
     broke off), the stock OS crashes when it deletes it ("Internal Error"): its zones point nowhere. Any 09h sets that right */
  if (upSame) why = upKeygroup(d, hl, old, 0);
  if (!why) why = upWhole(0x07, 254, 0, ph);
  if (why == UPNONE) why = NULL;                            /* no answer: the list says if it is there */
  if (!why) { n = upNames(2); for (at = 0; at < n && (memcmp(upNm[at], nm, 12) || upNum(at) != no); at++) ; if (at < n) upKnow(nm, no); else why = "The S2000 doesn't have the program that was sent"; }
  for (k = 0; k < nk && !why; k++) why = upKeygroup(d, hl, at, k);
  if (!why && no != own) upTell(nm, no);
  free(d); return why;
}

static void isoWork(void) {
  int i, sent = 0, old = 0, progs = 0; const char* why = NULL; char s[400];
  if (!InterlockedExchange(&upGo, 0)) return;
  upDone = upTotal = upNews = knN = upOpen = 0; upNew[0] = 0;
  for (i = 0; i < upN; i++) {
    UpItem* it = &upList[i];
    if (it->vol < 0) upTotal += wavSent(&img[it->img]);
    else { AFile* f = &img[it->img].v[it->vol].f[it->file]; if (isSample(f->type)) upTotal += (f->size - (f->type == 0xF3 ? 192 : 150)) / 2; }
  }
  upT0 = timeGetTime();
  if (!upOn()) why = "The S2000 doesn't answer";
  for (i = 0; i < upN && !why; i++) {
    UpItem* it = &upList[i]; int prog = it->vol >= 0 && isProg(img[it->img].v[it->vol].f[it->file].type);
    upAsks(&isoStop, &upT0); if (isoStop) { why = "Stopped"; break; }
    upProgress(it->vol < 0 ? img[it->img].label : img[it->img].v[it->vol].f[it->file].name, i);
    progs += prog; why = prog ? upProgram(it) : upSample(it, i);
    if (!why) { sent++; old += upSame; }
  }
  sxTurn(0);                                                /* lost it: the worker does this as soon as the S2000 is back (sxOver) */
  if (progs) {                                              /* the programs sit in other places now: KNOBS, ANALOG, MODS and JUNO read their list again before they write anything */
    if (upOpen) {                                           /* the open one is another sound now: read afresh, nothing to undo, and what waited for the old one is let go */
      EnterCriticalSection(&cs); if (kOpen < 0) kOpen = kItem; for (i = 0; i < uN; i++) if (uStk[i].item == kItem) uStk[i].item = -1; kItem = -1; kDone = kWish; LeaveCriticalSection(&cs);
    }
    kSure = GetTickCount() - 2001; kListNow();
  }
  if (why) sprintf(s, "%s. %d of %d arrived.", why, sent, upN);
  else sprintf(s, "All %d arrived in %.0f s", sent, (timeGetTime() - upT0) / 1000.0);
  if (!why && old) sprintf(s + strlen(s), old == 1 ? " (%d replaced an old one with the same name)" : " (%d replaced old ones with the same name)", old);
  if (!why) strcat(s, ".");
  if (upNews) sprintf(s + strlen(s), upNews == 1 ? " New number (its own was taken): %s." : " New numbers (their own were taken): %s.", upNew);
  if (!why) strcat(s, old || upNews ? " SAVE on the S2000 keeps them." : " They are in the S2000's memory only: SAVE there keeps them.");
  isoSay(s); isoBusy = 0; PostMessage(win, WM_FRESH, 0, 0);
}
