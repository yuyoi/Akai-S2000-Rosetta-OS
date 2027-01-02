/* Rosetta PC: "Receive from sampler" (MAKE ISO, Looney's idea): the programs and samples in the S2000's memory come to the PC, in the
   worker thread. The lists, headers and programs: Akai SysEx, in pieces of 96 bytes (27h / 29h / 2Bh), so an answer always fits into the
   S2000's 256-byte ring. The sound: the way the OS has for an editor on the SCSI cable. 09h with a 1 in byte 3 = blocks; 0Ch with
   RSPACK (F0 47 00 0C 48, sample, first word, how many, 1, 0, F7); then 0Dh and 0Eh with 80h in the last byte = how many bytes wait, the
   next block of raw 16-bit words. Notes go on between two blocks. After each sample the last 40 words with sound in them are asked for
   the old way too, a Sample Dump packet: a byte lost on the way would show there. Not the same twice, or three times no whole part = all the rest comes in packets.
   Out of it comes a disc in the S2000's own format (volume type 3: 510 files, 192-byte headers, as tools/mkhd.py writes it), or the
   samples go into MAKE ISO's list. Tested against the S2000's own code in the emulator (tools/lab/akaibus.py). Included by pages7.h. */

#define RC_MAX 512
typedef struct { uint8_t nm[12]; char name[13]; int n, rate, no, nk; uint8_t tick; volatile uint8_t want; } RcItem;   /* a sample: its words and rate; a program: number, keygroups, want = find the samples it plays and tick them */
typedef struct { uint8_t nm[12]; int type, len; uint8_t* d; } RcFile;
enum { RC_LIST = 1, RC_ISO, RC_PUT };
static RcItem rcL[2][RC_MAX]; static int rcN[2], rcTop[2];     /* what the page shows (under cs): 0 programs, 1 samples */
static uint8_t rcNm[2][RC_MAX][12];                            /* the names it was read with */
static RcFile rcF[RC_MAX * 2]; static int rcNF = 0;            /* what has come */
static volatile LONG rcJob = 0; static volatile int rcBusy = 0, rcStop = 0; static int rcOn = 0;     /* rcOn: MAKE ISO shows the S2000's lists */
static char rcPath[MAX_PATH], rcVol[16], rcNone[200];          /* rcNone: why the lists are empty */
static Out rcO; static Ans rcA;
static const char RCCUT[] = "The answer was cut short", RCSTOP[] = "Stopped", RCMOVED[] = "What is in the S2000 has changed", RCQUIT[] = "The S2000 stopped sending (was ABORT pressed there?)",
                  RCLONG[] = "A sample is over 16 MB: too long for one file on an Akai disc", RCBUSY[] = "The S2000 is busy with something else",
                  RCNO[] = "No blocks";                        /* never shown: what doesn't come in blocks comes in packets */

static int rcEnd(void) { return rcStop || leaving; }
static const char* rcDot(const char* s) { return strchr(".?!", s[strlen(s) - 1]) ? "" : "."; }
static int le32(const uint8_t* b) { return b[0] | b[1] << 8 | b[2] << 16 | (int)((uint32_t)b[3] << 24); }
static const char* rcAsk(void) {                                /* its "no" = there is nothing any more in that place */
  const char* why; int t; for (t = 0; (why = ask(&rcO, &rcA)) && t < 3 && !rcEnd(); t++) pumpSleep(40);
  return why && strstr(why, "said no") ? RCMOVED : why;
}

/* ---- the lists ---- */
/* "Cancel" for an S2000 in the middle of a packet dump. No new request may reach it there: the OS (0FE4:68E5) would answer that one inside
   the old dump, and the old one goes on afterwards, for up to half a minute at a time without a look at its SCSI plug: as if it hung. One
   that was left alone (the app was killed) sends a packet every 0.2 s: again after each, until it is quiet. When nothing runs, it does nothing */
static int rcPk;                                               /* 1 = such a dump may be running */
#define RCQUIET 300                                            /* ms without a packet: it is over */
static const uint8_t rcNo[6] = {0xF0, 0x7E, 0, 0x7D, 0, 0xF7};      /* Sample Dump: cancel */
static void rcCalm(int ms) {
  int k; sxBlocks = 0;
  if (upOn()) for (k = 0; k < 10 && upWrite(rcNo, 6) && upWait(ms, 0x7E, 2); k++) ;
  rcPk = 0;
}
static const char* rcNames(int k, uint8_t (*nm)[12], int* n) {
  const char* why; int t;
  for (t = 0; t < 3; t++) {
    rcO.n = rcO.msgs = 0; mHead(&rcO, k ? 4 : 2); ob(&rcO, 0xF7);
    if ((why = rcAsk())) { if (strstr(why, "No answer")) return NOSX; if (t > 1 || rcEnd()) return why; rcCalm(1200); continue; }
    { const uint8_t* m = sxBack + rcA.at[0]; *n = m[5] | m[6] << 7; if (rcA.len[0] >= 8 + 12 * *n) { if (*n > RC_MAX) *n = RC_MAX; memcpy(nm, m + 7, 12 * (size_t)*n); return NULL; } }
  }
  return RCCUT;
}
static const char* rcLook(int keep) {                          /* keep: what was ticked before stays so; what is new is ticked if all the others are */
  static RcItem l[2][RC_MAX]; int n[2], all[2] = {1, 1}, k, i, j, m; const char* why; char s[100];
  setStatus("Looking at what is in the S2000...");
  for (k = 0; k < 2; k++) if ((why = rcNames(k, rcNm[k], &n[k]))) return why;
  for (k = 0; k < 2 && keep; k++) for (i = 0; i < rcN[k]; i++) all[k] &= rcL[k][i].tick;
  memset(l, 0, sizeof l);
  for (k = 0; k < 2; k++) for (i = 0; i < n[k]; i += j) {
    rcO.n = rcO.msgs = 0;
    for (j = 0; j < 16 && i + j < n[k]; j++) if (k) { mPart(&rcO, 0x2B, i + j, 0, 1, 29); mPart(&rcO, 0x2B, i + j, 0, 0x8A, 2); } else mPart(&rcO, 0x27, i + j, 0, 15, 28);
    if ((why = rcAsk())) return why;
    for (m = 0; m < j; m++) {
      RcItem* r = &l[k][i + m]; uint8_t h[192] = {0}; memcpy(r->nm, rcNm[k][i + m], 12); akName(r->nm, r->name); r->tick = (uint8_t)all[k];
      if (k) { if (!piece(&rcA, 2 * m, 29, h + 1) || !piece(&rcA, 2 * m + 1, 2, h + 0x8A)) return RCCUT; r->n = le32(h + 26); r->rate = aiRate(h); }
      else { if (!piece(&rcA, m, 28, h + 15)) return RCCUT; r->no = h[15] + 1; r->nk = h[42]; }
    }
    if (rcEnd()) return RCSTOP;
    sprintf(s, "Looking at what is in the S2000: %d of %d", (k ? n[0] : 0) + i + j, n[0] + n[1]); setStatus(s);
  }
  EnterCriticalSection(&cs);
  if (keep) for (k = 0; k < 2; k++) for (i = 0; i < n[k]; i++) for (j = 0; j < rcN[k]; j++) if (!memcmp(rcL[k][j].nm, l[k][i].nm, 12)) { l[k][i].tick = rcL[k][j].tick; l[k][i].want = rcL[k][j].want; break; }
  memcpy(rcL, l, sizeof l); rcN[0] = n[0]; rcN[1] = n[1]; if (!keep) rcTop[0] = rcTop[1] = 0;
  LeaveCriticalSection(&cs);
  return NULL;
}
static const char* rcList(int keep) { const char* why; int t; for (t = 0; (why = rcLook(keep)) == RCMOVED && t < 3; t++) ; return why; }      /* once more if something changes meanwhile */
static const char* rcUses(int p) {                             /* ticks the samples that program p plays: four names in each keygroup, from byte 22h */
  static uint8_t hit[RC_MAX]; const RcItem* r = &rcL[0][p]; int nk = r->nk, k, j, z, i; uint8_t b[84]; char s[80]; const char* why;
  sprintf(s, "Looking which samples %s plays...", r->name); setStatus(s); memset(hit, 0, sizeof hit);
  for (k = 0; k < nk; k += j) {
    rcO.n = rcO.msgs = 0; mPart(&rcO, 0x27, p, 0, 3, 40); for (j = 0; j < 23 && k + j < nk; j++) mPart(&rcO, 0x29, p, k + j, 0x22, 84);
    if ((why = rcAsk())) return why;
    if (!piece(&rcA, 0, 40, b)) return RCCUT;
    if (memcmp(b, r->nm, 12) || b[12] + 1 != r->no || b[39] != nk) return RCMOVED;      /* another program is in that place now */
    for (z = 0; z < 4 * j; z++) if (piece(&rcA, 1 + z / 4, 84, b)) for (i = 0; i < rcN[1]; i++) if (!memcmp(rcL[1][i].nm, b + 24 * (z & 3), 12)) hit[i] = 1;
  }
  EnterCriticalSection(&cs); if (r->tick) for (i = 0; i < rcN[1]; i++) rcL[1][i].tick |= hit[i]; LeaveCriticalSection(&cs);      /* unless it was unticked meanwhile */
  return NULL;
}
static void rcTicked(void) {                                   /* programs were ticked: their samples too */
  int i, k, all, n = 0, t = 0; const char *why = NULL, *neu = ""; char nm[13] = "", s[200];
  for (i = 0; i < rcN[0] && !leaving; i++) if (rcL[0][i].want) {
    for (all = 1, k = 0; k < rcN[1]; k++) all &= rcL[1][k].tick;
    rcL[0][i].want = 0; if (all) continue;
    if (!(why = rcUses(i))) { n += rcL[0][i].tick; strcpy(nm, rcL[0][i].name); continue; }
    if (why != RCMOVED || ++t > 3) break;
    rcL[0][i].want = rcL[0][i].tick; neu = "What is in the S2000 has changed: this is how it is now. "; if ((why = rcList(1))) break;
    i = -1;
  }
  if (why) { for (i = 0; i < rcN[0]; i++) rcL[0][i].want = 0; setStatus("The S2000 didn't say which samples that program plays: tick them yourself."); return; }
  if (n == 1) sprintf(s, "%s%s and its samples are ticked.", neu, nm); else if (n) sprintf(s, "%s%d programs and their samples are ticked.", neu, n); else sprintf(s, "%sTick what you want.", neu);
  if (nm[0] || neu[0]) setStatus(s);
}
/* n whole pieces of 192 bytes: a program's header (27h), its keygroups from 0 (29h), a sample's header (2Bh) */
static const char* rcWhole(int op, int item, int n, uint8_t* to) {
  int k, j, m; const char* why;
  for (k = 0; k < n; k += j) {
    rcO.n = rcO.msgs = 0; for (j = 0; j < 16 && k + j < n; j++) { mPart(&rcO, op, item, k + j, 0, 96); mPart(&rcO, op, item, k + j, 96, 96); }
    if ((why = rcAsk())) return why;
    for (m = 0; m < 2 * j; m++) if (!piece(&rcA, m, 96, to + 192 * k + 96 * m)) return RCCUT;
    if (rcEnd()) return RCSTOP;
  }
  return NULL;
}

/* ---- the sound ---- */
static double rcDone, rcTotal; static DWORD rcT0; static int rcAt, rcOf, rcSlow, rcBlind; static const char* rcWhat = "";
static void rcTell(int now_) {
  static DWORD at; DWORD t = timeGetTime(); double sec = (t - rcT0) / 1000.0, left = rcDone < rcTotal ? rcTotal - rcDone : 0; char s[200];      /* the end of each is read twice, so it can be over */
  if (!now_ && t - at < 400) return;
  at = t; sprintf(s, "Receiving %s (%d of %d)", rcWhat, rcAt + 1, rcOf);
  if (rcDone > (rcSlow ? 2000 : 20000) && sec > 1) sprintf(s + strlen(s), ": %.0f%%, about %.0f s left", 100 - 100 * left / rcTotal, left / (rcDone / sec));
  if (rcSlow) strcat(s, " (in small packets: slow)");
  if (timeGetTime() - isoTold > 8000) setStatus(s);
}
static int rcSend(int item, int at, int n) {                   /* RSPACK: n words of that sample, from its word at */
  uint8_t m[18] = {0xF0, 0x47, 0, 0x0C, 0x48, (uint8_t)(item & 127), (uint8_t)(item >> 7)}; int k, g;
  for (k = 0; k < 4; k++) { m[7 + k] = (uint8_t)(at >> 7 * k & 127); m[11 + k] = (uint8_t)(n >> 7 * k & 127); }
  m[15] = 1; m[17] = 0xF7; return sxCmd(0x0C, 0, 18, m, NULL, 0, &g, 25);
}
static int rcLeft(void) { static const uint8_t c[6] = {0x0D, 0, 0, 0, 0, 0x80}; uint8_t b[3]; int g; return sxRaw(c, NULL, 0, b, 3, &g, 25) && g == 3 ? b[0] << 16 | b[1] << 8 | b[2] : -1; }      /* bytes of it that wait, -1 = no answer */
static int rcTake(uint8_t* to, int n) { uint8_t c[6] = {0x0E, 0, (uint8_t)(n >> 16), (uint8_t)(n >> 8), (uint8_t)n, 0x80}; int g; return sxRaw(c, NULL, 0, to, n, &g, 1) && g == n; }                  /* the next n: never twice */
static int rcReady(int want, int stop) {                       /* it takes the message in its own time: 2 s at most, or until STOP */
  DWORD t = timeGetTime(); int l; while ((l = rcLeft()) >= 0 && l != want && !(stop && rcEnd()) && timeGetTime() - t < (leaving ? 500u : 2000u)) Sleep(1); return l;
}
/* Has it read all that was sent? It reads in turn, so a question that is answered stands behind the rest. Silence = it does something
   of its own and looks at no message: that can take a while. NULL = all was read */
static const char* rcThrough(int item, int sec, int quit) {
  static int tag = 0; int t, k; tag = tag % 24 + 1; rcO.n = rcO.msgs = 0; mPart(&rcO, 0x2B, item, 0, 3, tag);      /* another length each time: no older answer can pass for it */
  for (t = 0; t < sec; t++) {
    if (t % 4 == 0 || !quit) for (k = 0; !upOn() || !upWrite(rcO.b, rcO.n); Sleep(50)) if ((quit && rcEnd()) || ++k > 2) return quit && rcEnd() ? RCSTOP : UPLOST;
    while (upWait(1000, 0x47, 0x2C)) { if (sxBack[3] == 0x16) return RCMOVED; if (!memcmp(sxBack + 5, rcO.b + 5, 7)) return NULL; }      /* Akai's "no": there is no such sample */
    if (quit && rcEnd()) return RCSTOP;
    if (quit && t) { readGlass(); setStatus("The S2000 is busy with something else. This goes on when it is done."); }
  }
  return RCBUSY;
}
/* Its screen says SENDING SYS EX, and takes no key but ABORT, until everything was fetched: after a STOP (or anything else) it gets one word
   to send, until that has come. A cancel, 0 words or 09h off don't end it. If it is busy, our last request waits in it and runs as a packet
   dump when we are gone: a cancel behind it ends that. Only one counts, so no word then */
static void rcHush(void) {
  uint8_t b[2]; int k, l; const char* why;
  if (rcPk) rcCalm(RCQUIET);
  for (k = 0; rcN[1] && k < (leaving ? 1 : 5); k++, Sleep(50)) {      /* leaving: the window waits for us, but not for long */
    if ((why = rcThrough(0, leaving ? 1 : 3, 0)) == RCBUSY) { sxBlocks = 0; upOn(); upWrite(rcNo, 6); return; }      /* no blocks: that counts when it runs, not now */
    if (why == RCMOVED) return;                                /* no sample is left in it */
    if (why || (l = rcLeft()) < 0) continue;
    if (!l) return;
    sxBlocks = 0x100; if (!upOn()) return;
    if (l != 2) { if (!rcSend(0, 0, 1)) continue; rcReady(2, 0); }
    rcTake(b, 2); if (leaving) return;
  }
}
/* What must not happen: bytes of an older request taken for the new one's. So before a new one the S2000 has read all the older ones, and
   what is left of them isn't as long as the new one: then "so many wait" can only mean the new one. It can run twice (its answer got
   lost, it was sent again): in the middle that shows in what is left at the end */
static const char* rcBlocks(int item, int n, uint8_t* to) {
  int blk = relayHost[0] && !rawRelay ? 2048 : 4096, part = 0x40000, at = 0, fails = 0; const char* why;        /* a colour panel hands on 2048 at most. part = words in one go: the S2000 counts the bytes in 24 bits */
  if (rcPk) rcCalm(RCQUIET);
  while (at < n) {
    int want = 2 * (n - at > part ? part : n - at), got = 0, k, l, no = 0; uint8_t b[2];
    sxBlocks = 0x100; if ((at || fails) && (why = rcThrough(item, 30, 1))) return why;      /* the first time the answer to the header's question was that */
    if (!upOn() || (l = rcLeft()) < 0) return UPLOST;
    if (l == want) { if (want > 2) want -= 2; else rcTake(b, 2); }
    if (!rcSend(item, at, want / 2)) { if (++fails > 5) return UPLOST; continue; }
    if ((l = rcReady(want, 1)) < 0) return UPLOST;
    if (rcEnd()) return RCSTOP;
    if (l != want) {
      while (upAnswer(20, &k)) {
        if (sxBack[1] == 0x47 && sxBack[3] == 0x16) return RCMOVED;
        if (sxBack[1] == 0x7E) { rcPk = 1; return RCNO; }      /* packets: it doesn't know blocks */
      }
      if (++fails > 5) return RCBUSY;
      continue;
    }
    while (got < want) {
      if (rcEnd()) return RCSTOP;
      k = want - got > blk ? blk : want - got;
      if (rcTake(to + 2 * (size_t)at + got, k)) { got += k; rcDone += k; no = 0; rcTell(0); upBreathe(); continue; }
      if (!upOn() || (l = rcLeft()) < 0) return UPLOST;
      if (l != want - got || ++no > 20) break;                 /* a block got lost, or it let go of it all: this part again. Else it was only busy */
      Sleep(2);
    }
    if (got == want && !rcLeft()) { at += want / 2; fails = 0; continue; }
    rcDone -= got; if (++fails > 5) return RCNO;
    if (part > 0x4000) part /= 4;                              /* so there is less to fetch twice */
    if (fails > 1 && blk > 512) blk /= 2;                      /* a card or cable that doesn't like big blocks */
  }
  return NULL;
}
/* The old way: 40 words in each Sample Dump packet, each one answered. When one gets lost on the way, the rest is asked for anew, from one
   packet before it: that one must be the same again. So no packet of an older dump gets in, whose number may fit by chance */
static const char* rcPackets(int item, int at, int n, uint8_t* to) {
  uint8_t a[6] = {0xF0, 0x7E, 0, 0x7F, 0, 0xF7}, w[80]; int i = 0, pk = 0, no = 0, runs = 0, again = 0, back = 0, len, k, ck, good; DWORD t;
  while (i < n) {
    if (rcEnd()) return RCSTOP;                                /* rcHush cancels it */
    if (!runs) {
      if (again++ > 5) return RCQUIT;
      if (rcPk) rcCalm(RCQUIET);
      sxBlocks = 0; if (!upOn()) return UPLOST;
      back = i ? 40 : 0; rcPk = 1; pk = 0; runs = rcSend(item, at + i - back, n - i + back); continue;      /* rcPk: it may have been taken even if it seems to have failed */
    }
    t = timeGetTime(); len = upWait(2000, 0x7E, 2);
    if (!len && timeGetTime() - t >= 1900) return RCQUIT;
    for (ck = 0, k = 1; k < 125 && len == 127; k++) ck ^= sxBack[k];
    good = len == 127 && (ck & 127) == sxBack[125];
    if (!len || (good && sxBack[4] != (pk & 127) && sxBack[4] != ((pk - 1) & 127))) { runs = 0; continue; }
    a[4] = sxBack[4]; a[3] = good ? 0x7F : 0x7E;               /* ACK, or NAK = that one again */
    if (!good) { if (++no > 20) return "The S2000's packets come over damaged"; }
    else if (a[4] == (pk & 127)) {                             /* else it is the one before again: only its answer got lost */
      for (k = 0; k < 40; k++) put16(w + 2 * k, (sxBack[5 + 3 * k] << 9 | sxBack[6 + 3 * k] << 2 | sxBack[7 + 3 * k] >> 5) - 32768);
      if (!back) { k = n - i < 40 ? n - i : 40; memcpy(to + 2 * (size_t)i, w, 2 * (size_t)k); i += k; again = 1; rcDone += 80; rcTell(0); }
      else if (memcmp(w, to + 2 * (size_t)(i - 40), 80)) { runs = 0; continue; }
      back = 0; pk++; no = 0;
    }
    runs = upWrite(a, 6);
  }
  rcPk = 0; return NULL;
}
static int rcCheck(int item, const uint8_t* d, int n) {        /* the last 40 words that aren't silence, as a packet: 1 = the same, 0 = not, -1 = it didn't come */
  uint8_t b[80]; double keep = rcDone; int k = n < 40 ? n : 40, e = n; const char* why;
  while (e > k && d[2 * (size_t)e - 1] == d[2 * (size_t)e - 3] && d[2 * (size_t)e - 2] == d[2 * (size_t)e - 4]) e--;
  why = rcPackets(item, e - k, k, b); rcDone = keep; rcBlind = why ? rcBlind + 1 : 0; return why ? -1 : !memcmp(b, d + 2 * (size_t)(e - k), 2 * (size_t)k);
}

/* ---- one file each ---- */
static const char* rcSample(int i, RcFile* f) {
  uint8_t h[192], b[27]; const char* why; int n, t; double was = rcDone;
  if ((why = rcWhole(0x2B, i, 1, h))) return why;
  n = le32(h + 26); if (memcmp(h + 3, rcL[1][i].nm, 12) || n < 0 || n > 1 << 24) return RCMOVED;
  f->len = 192 + 2 * n; if (!(f->d = (uint8_t*)malloc((size_t)f->len))) return "Windows has no memory left for it";
  memcpy(f->d, h, 192);
  for (t = 0; n; t++) {
    rcDone = was; if (rcSlow && t && !rcPk && (why = rcThrough(i, 30, 1))) return why;
    why = rcSlow ? rcPackets(i, 0, n, f->d + 192) : rcBlocks(i, n, f->d + 192);
    if (why == RCNO && !rcSlow) { rcSlow = 1; continue; }
    if (why) return why;
    if (rcSlow || rcBlind > 2 || rcCheck(i, f->d + 192, n)) break;       /* three times no packet: it isn't asked for any more */
    if (t) rcSlow = 1;
  }
  sxBlocks = 0; if (rcEnd()) return RCSTOP;
  rcO.n = rcO.msgs = 0; mPart(&rcO, 0x2B, i, 0, 3, 27); if ((why = rcAsk())) return why;      /* is it still that sample, in that place? */
  return piece(&rcA, 0, 27, b) && !memcmp(b, h + 3, 27) ? NULL : RCMOVED;
}
static const char* rcProgram(int i, RcFile* f) {
  uint8_t h[192], b[40]; const char* why; int k;
  if ((why = rcWhole(0x27, i, 1, h))) return why;
  if (memcmp(h + 3, rcL[0][i].nm, 12)) return RCMOVED;
  if (slItem >= 0 && !memcmp(h + 3, slId, 13)) for (k = 0; k < 3; k++) if (h[SLAT[k]] == SLON[k]) h[SLAT[k]] = slOwn[k];      /* the 303 only borrows them */
  f->len = 192 * (1 + h[42]); if (!(f->d = (uint8_t*)malloc((size_t)f->len))) return "Windows has no memory left for it";
  memcpy(f->d, h, 192); if ((why = rcWhole(0x29, i, h[42], f->d + 192))) return why;
  rcO.n = rcO.msgs = 0; mPart(&rcO, 0x27, i, 0, 3, 40); if ((why = rcAsk())) return why;      /* is it still that program, in that place? */
  return piece(&rcA, 0, 40, b) && !memcmp(b, h + 3, 40) ? NULL : RCMOVED;
}
static void rcFree(void) { while (rcNF) free(rcF[--rcNF].d); }
static int rcHas(int type, const uint8_t* nm, int from) {      /* the first file of that name, from there on */
  for (; from < rcNF; from++) if (rcF[from].type == type && !memcmp(rcF[from].nm, nm, 12)) return from;
  return -1;
}
static void rcNth(uint8_t* to, const char* nm, int t, const char* end) {       /* PIANO, 2 -> "PIANO 2     ", with an end "PIANO 2   -L" */
  char no[16], a[13]; int L = sprintf(no, " %d", t), room = 12 - (int)strlen(end), n = (int)strlen(nm);
  if (n > room - L) n = room - L;
  memset(a, ' ', 12); a[12] = 0; memcpy(a, nm, (size_t)n); memcpy(a + n, no, (size_t)L); memcpy(a + room, end, (size_t)(12 - room)); akPut(to, a);
}
/* Two of one kind with the same name: the later ones get a number that no other has. Programs find a sample by its name, so the first
   one keeps it. A stereo pair's -L and -R stay at the end, and both halves get the same number */
static void rcAlone(void) {
  int i, k, t; char nm[13]; const char *end, *other; uint8_t mate[12], neu[2][12];
  for (i = 1; i < rcNF; i++) if (rcHas(rcF[i].type, rcF[i].nm, 0) < i) {
    akName(rcF[i].nm, nm); memcpy(mate, rcF[i].nm, 12); end = other = "";
    if (strlen(nm) == 12 && (!strcmp(nm + 10, "-L") || !strcmp(nm + 10, "-R"))) {
      end = nm[11] == 'L' ? "-L" : "-R"; other = nm[11] == 'L' ? "-R" : "-L"; mate[11] = (uint8_t)(50 - mate[11]);      /* L is 22 in Akai letters, R 28 */
      for (k = 10; k && nm[k - 1] == ' '; k--) ;
      nm[k] = 0;
    }
    for (t = 2; ; t++) {
      rcNth(neu[0], nm, t, end); rcNth(neu[1], nm, t, other);
      if (rcHas(rcF[i].type, neu[0], 0) < 0 && rcHas(rcF[i].type, neu[1], 0) < 0) break;
    }
    memcpy(rcF[i].nm, neu[0], 12);
    if (*end && (k = rcHas(rcF[i].type, mate, 0)) >= 0 && (k = rcHas(rcF[i].type, mate, k + 1)) >= 0) memcpy(rcF[k].nm, neu[1], 12);      /* its other half, if that is a twin too */
  }
  for (i = 0; i < rcNF; i++) memcpy(rcF[i].d + 3, rcF[i].nm, 12);
}

/* ---- the disc, as the S2000 writes its own (tools/mkhd.py: byte for byte its FORMAT and SAVE) ---- */
/* under another name until it is whole: a STOP, or a full disk, leaves an older disc of that name as it was */
static const char* rcWrite(const char* path, const char* vol) {
  static char why[120]; char tmp[MAX_PATH + 8]; uint8_t *h, *d; int clu = 5, used = 5, i, k, c, n, bad, end = 0; uint32_t sum; FILE* o; const char* b = strrchr(path, '\\');
  if (rcNF > AMOST) { sprintf(why, "%d files: one disc volume holds %d. Tick less", rcNF, AMOST); return why; }
  for (i = 0; i < rcNF; i++) { clu += (rcF[i].len + MK_CLU - 1) / MK_CLU; if (rcF[i].len > 0xFFFFFF) return RCLONG; }
  if (clu > MK_PART) { sprintf(why, "%.1f MB: one disc holds 60 MB. Tick less", clu * (double)MK_CLU / 1048576); return why; }
  if (!(h = (uint8_t*)calloc(5, MK_CLU))) return "Windows has no memory left for it";
  sprintf(tmp, "%s.part", path); if (!(o = fopen(tmp, "wb"))) { free(h); return "Can't write the file there"; }
  sprintf(why, "Writing %.80s...", b ? b + 1 : path); setStatus(why);
  put16(h, clu); for (sum = (uint32_t)clu, i = 0; i < 98; i++) { put16(h + 2 + 2 * i, i * 0x0D05); sum += i * 0x0D05 & 0xFFFF; }
  put32(h + 0xC6, sum);
  for (i = 0; i < 100; i++) { char nm[16]; sprintf(nm, "VOLUME %03d", i + 1); akPut(h + MK_VOL + 16 * i, i ? nm : vol); }
  put16(h + MK_VOL + 12, 3); put16(h + MK_VOL + 14, 3);        /* an S3000 volume; its folder: clusters 3 and 4 */
  for (i = 0; i < 3; i++) put16(h + MK_FAT + 2 * i, 0x4000);
  put16(h + MK_FAT + 6, 4); put16(h + MK_FAT + 8, 0x8000); memcpy(h + 4 * MK_CLU + 0xFD6, "\x32\x09\x0C\xFF", 4);
  for (i = bad = 0; i < rcNF && !bad && !end; i++) {
    const RcFile* f = &rcF[i]; d = h + 3 * MK_CLU + 24 * i; n = (f->len + MK_CLU - 1) / MK_CLU;
    memcpy(d, f->nm, 12); d[14] = 6; d[15] = 0x0A; d[16] = (uint8_t)f->type; put16(d + 17, f->len); d[19] = (uint8_t)(f->len >> 16); put16(d + 20, used); put16(d + 22, 0x1100);
    for (c = 0; c < n; c++) put16(h + MK_FAT + 2 * (used + c), c + 1 < n ? used + c + 1 : 0xC000);
    fseek(o, (long)used * MK_CLU, SEEK_SET); used += n;
    for (k = 0; k < f->len && !bad && !(end = rcEnd()); k += c) { c = f->len - k > 0x40000 ? 0x40000 : f->len - k; bad = fwrite(f->d + k, 1, (size_t)c, o) != (size_t)c; }
  }
  if (!bad && !end && rcNF && rcF[rcNF - 1].len % MK_CLU) { fseek(o, (long)clu * MK_CLU - 1, SEEK_SET); fputc(0, o); }      /* to the end of the last cluster */
  fseek(o, 0, SEEK_SET); bad |= fwrite(h, 1, 5 * MK_CLU, o) != 5 * MK_CLU; bad |= ferror(o); bad |= fclose(o); free(h);
  if (bad || end) { remove(tmp); return end ? RCSTOP : "Windows couldn't write the whole file: is the disk full?"; }
  for (i = 0; !MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING); i++) { if (i > 20) { remove(tmp); return "Can't write the file there: another program has it open"; } Sleep(100); }      /* a virus scanner looks at new files for a moment */
  return NULL;
}

/* ---- the worker ---- */
static const char* rcGet(int job) {
  static uint8_t nm[RC_MAX][12]; int k, i, n; const char* why;
  for (k = 0; k < 2; k++) {                                    /* is it all still in the places where the list has it? */
    if ((why = rcNames(k, nm, &n))) return why;
    if (n != rcN[k] || memcmp(nm, rcNm[k], 12 * (size_t)n)) return RCMOVED;
  }
  rcDone = rcTotal = rcSlow = rcBlind = rcAt = rcOf = 0; rcT0 = timeGetTime();
  for (i = 0; i < rcN[1]; i++) if (rcL[1][i].tick) { rcTotal += 2.0 * rcL[1][i].n; rcOf++; }
  if (job == RC_ISO) for (i = 0; i < rcN[0]; i++) rcOf += rcL[0][i].tick && rcL[0][i].nk;
  for (k = job == RC_ISO ? 0 : 1; k < 2; k++) for (i = 0; i < rcN[k]; i++) if (rcL[k][i].tick && (k || rcL[k][i].nk)) {      /* a program without keygroups is a broken one: the S2000 itself can't even delete it */
    RcFile* f = &rcF[rcNF]; if (k) { upAsks(&rcStop, &rcT0); if (rcEnd()) return RCSTOP; }
    memset(f, 0, sizeof *f); rcWhat = rcL[k][i].name; rcTell(1);
    memcpy(f->nm, rcL[k][i].nm, 12); f->type = k ? 0xF3 : 0xF0; rcNF++;
    if ((why = k ? rcSample(i, f) : rcProgram(i, f))) return why;
    rcAt++;
  }
  return NULL;
}
static void recvWork(void) {
  LONG job = InterlockedExchange(&rcJob, 0); const char* why; char s[300];
  if (job != RC_LIST) rcTicked();
  if (!job) return;
  if (job == RC_LIST) {
    rcStop = 0;
    if (!(why = rcList(0))) sprintf(s, "%d programs and %d samples are in the S2000's memory. Tick what you want.", rcN[0], rcN[1]); else sprintf(s, "%s%s", why, rcDot(why));
    strcpy(rcNone, why ? s : "None.");
  } else {
    if ((why = rcGet(job))) rcHush(); else if (rcPk) rcCalm(RCQUIET);
    sxBlocks = 0; sxTurn(0);
    if (why && (why == NOSX || strstr(why, "No answer"))) why = RCBUSY;      /* it did answer, when the list was read */
    if (!why) { rcAlone(); if (job == RC_ISO) why = rcWrite(rcPath, rcVol); }
    if (!why) { PostMessage(win, WM_RECV, (WPARAM)job, 0); return; }        /* the window takes it from here (rcTaken) */
    if (why != RCMOVED) sprintf(s, "%s%s Nothing was made.", why, rcDot(why));
    else if (rcList(1)) sprintf(s, "%s, and the list here is still the old one. Go < Back and press Receive again.", why);
    else sprintf(s, "%s. This is how it is now: look at the ticks, then press again.", why);
    rcFree();
  }
  EnterCriticalSection(&cs); if (rcJob) SetEvent(qWake); else { setStatus(s); rcBusy = 0; } LeaveCriticalSection(&cs);      /* rcJob: the list is wanted once more (rcOpen) */
  PostMessage(win, WM_FRESH, 0, 0);
}
