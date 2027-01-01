/* Rosetta PC: the S2000's front panel on a PC, over the SCSI wires only (the same way MESA talks to it).
   The 16x2 screen live, every panel key, the DATA wheel, and a keyboard that plays it. Windows XP .. 11, one .exe.

   Needs Rosetta OS 0.36 or newer on the S2000 for the screen and the notes (src/rosetta_panel.asm);
   the keys and the wheel work on the stock OS 2.0 too.

   rosetta_pc.exe                  look for the S2000 on every SCSI card (Windows' own pass-through, then ASPI)
   rosetta_pc.exe --relay ADDRESS  through a colour panel's test page instead (development, no SCSI card) */
#define _WIN32_WINNT 0x0501
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>
#include <commdlg.h>
#include <shellapi.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scsi_pc.h"
#include "font5x8.h"

#define VERSION "0.66"
#define WM_FRESH (WM_APP + 1)

/* ---------- what the worker and the window share ---------- */
static CRITICAL_SECTION cs;
static struct { char text[32]; uint8_t cg[64], cur; int seen; } glass;
static Link link; static volatile int linked = 0; static volatile int osVer = 0; static volatile char osLetter = 0;
static char status[200] = "Looking for the S2000...";
static HWND win; static char relayHost[64]; static int rawRelay = 0;   /* --rawrelay: SysEx as raw SCSI commands through the relay (tools/lab/fakepanel.py) */

enum { EV_MIDI = 1, EV_KEY, EV_WHEEL };
typedef struct { uint8_t t, a, b, c; } Ev;
static Ev q[512]; static volatile LONG qHead, qTail, qLost = 0;
static volatile int bad = 0; static volatile DWORD badAt = 0;        /* how many looks at the S2000 in a row had no answer, and since when */
static volatile int leaving = 0;                          /* 1 = the window closes: the worker ends what it does, 2 = it has */
static HANDLE qWake;

/* The queue is full: the S2000 has been busy for seconds. The oldest note on makes room, else the oldest knob value (a newer one
   follows), else a message that comes again later. The last note off of a note always stays, so nothing rings on. */
static int qRoom(void) {
  int pass, i, j, ok;
  for (pass = 0; pass < 3; pass++) for (i = qTail; i != qHead; i = (i + 1) & 511) {
    Ev e = q[i]; int k = e.t == EV_MIDI ? e.a >> 4 : 0;
    if (pass == 0) ok = k == 9 && e.c;
    else if (pass == 1) ok = e.t == EV_WHEEL || k == 14 || (k == 11 && e.b < 120 && e.b != 65);     /* 65 = the 303's slide, 121 / 123 = reset, notes off */
    else for (ok = 0, j = (i + 1) & 511; k && !ok && j != qHead; j = (j + 1) & 511) ok = !memcmp(&q[j], &e, sizeof e);
    if (!ok) continue;
    if (pass == 0) InterlockedIncrement(&qLost);                                                       /* midiPump says it */
    for (; i != qTail; i = j) { j = (i - 1) & 511; q[i] = q[j]; }
    qTail = (qTail + 1) & 511; return 1;
  }
  return 0;
}
static void push(uint8_t t, uint8_t a, uint8_t b, uint8_t c) {                  /* no S2000 linked: nothing waits for it */
  EnterCriticalSection(&cs);
  if (bad && GetTickCount() - badAt > 250 && t == EV_MIDI && a >> 4 == 9 && c) InterlockedIncrement(&qLost);      /* a beat that waits for seconds would come as one burst */
  else if (linked && (((qHead + 1) & 511) != qTail || qRoom())) { q[qHead].t = t; q[qHead].a = a; q[qHead].b = b; q[qHead].c = c; qHead = (qHead + 1) & 511; }
  LeaveCriticalSection(&cs);
  SetEvent(qWake);
}
static int pop(Ev* e) {
  int ok = 0;
  EnterCriticalSection(&cs);
  if (qTail != qHead) { *e = q[qTail]; qTail = (qTail + 1) & 511; ok = 1; }
  LeaveCriticalSection(&cs);
  return ok;
}
static int peekEv(Ev* e) { int ok; EnterCriticalSection(&cs); ok = qTail != qHead; if (ok) *e = q[qTail]; LeaveCriticalSection(&cs); return ok; }

static void setStatus(const char* s) {
  EnterCriticalSection(&cs); strncpy(status, s, sizeof status - 1); status[sizeof status - 1] = 0; LeaveCriticalSection(&cs);
  if (win) PostMessage(win, WM_FRESH, 0, 0);
}
static void logLine(const char* s) { setStatus(s); }
static volatile DWORD isoTold = 0;                            /* when somebody was told something: the progress of SEND and Receive leaves that on the status line for 8 seconds */
static void mkTell(const char* s) { isoTold = timeGetTime(); setStatus(s); }

/* ---------- the S2000's side (src/rosetta_panel.asm) ---------- */
static int page(uint8_t p, uint8_t in[36]) {          /* INQUIRY with CDB byte 1 = 12h: Rosetta's pages */
  uint8_t cdb[6] = {0x12, 0x12, p, 0, 36, 0}; int got = 0;
  return scsi_cmd(&link, cdb, 6, NULL, 0, in, 36, &got) == 0 && got >= 36;
}
static int remote(uint8_t c1, const uint8_t c[3], const uint8_t out[5]) {   /* Akai's remote command 20h, 5 data bytes */
  uint8_t cdb[6] = {0x20, c1, c[0], c[1], c[2], 0};
  return scsi_cmd(&link, cdb, 6, out, 5, NULL, 0, NULL) == 0;
}
static uint8_t used = 0;                                  /* bytes in the Akai's MIDI mailbox (48 fit) */
static const char NOROS[] = "The S2000 answers, but it doesn't run Rosetta 0.36 or newer: keys and wheel only";

static int readGlass(void) {
  static uint8_t gen; static int first = 1; uint8_t in[36], cg[64]; int i, own;
  if (!page(0, in)) return 0;
  if (in[0] != 'R') { if (osVer != -1) { osVer = -1; setStatus(NOROS); } return 1; }
  if (osVer == -1) { linked = 0; return 1; }              /* Rosetta has started on it since: the worker meets it again */
  used = in[35];
  if (!first && in[1] == gen) return 1;
  own = first; for (i = 3; i < 35; i++) own |= in[i] < 16;
  if (own) { uint8_t p[36]; int k; for (k = 0; k < 2; k++) { if (!page((uint8_t)(1 + k), p)) return 0; memcpy(cg + 32 * k, p, 32); } }
  gen = in[1]; first = 0;
  EnterCriticalSection(&cs);
  memcpy(glass.text, in + 3, 32); glass.cur = in[2]; if (own) memcpy(glass.cg, cg, 64); glass.seen = 1;
  LeaveCriticalSection(&cs);
  PostMessage(win, WM_FRESH, 0, 0);
  return 1;
}

static int late(const Ev* e) { return e->a < 0x90 || e->a >= 0xA0 || !e->c; }   /* anything but a note-on */
static unsigned played = 0;                               /* the MIDI channels our notes went to, a bit each */
/* everything that waits goes to the S2000 now. Only the worker thread may call this; its long jobs (SEND, RESAMPLE) do, between two
   SCSI commands, so what plays keeps playing */
static void midiPump(void) {
  static int refused = 0; Ev e; LONG gone; DWORD t0 = timeGetTime();
  if (refused && !readGlass()) return;                    /* it took nothing the last time and doesn't even answer a look: what waits stays in the queue */
  refused = 0; gone = InterlockedExchange(&qLost, 0);
  if (gone) { char m[160]; sprintf(m, "The S2000 was busy for too long: %ld note(s) had to be left out.", gone); setStatus(m); }
  while (timeGetTime() - t0 < 1000 && pop(&e)) {          /* never longer: SEND wants to start, STOP wants to stop it */
    if (e.t == EV_MIDI && osVer == -1) { if (!late(&e)) setStatus(NOROS); continue; }      /* no Rosetta, no mailbox: the stock OS would turn its data wheel by our notes */
    if (e.t == EV_MIDI) {
      uint8_t c[3] = {e.a, e.b, e.c}, o[5] = {0, 0, 0, 0, 0}; Ev n; int tries, no = 0;
      EnterCriticalSection(&cs);                                                    /* look and take in one go: qRoom may move what waits */
      if (peekEv(&n) && n.t == EV_MIDI && late(&n) == late(&e)) { pop(&n); o[0] = n.a; o[1] = n.b; o[2] = n.c; }
      LeaveCriticalSection(&cs);
      if (!late(&e)) played |= 1u << (c[0] & 15) | (o[0] ? 1u << (o[0] & 15) : 0);
      for (tries = 0; used > 42 && tries < 150 && no < 4; tries++) { no = readGlass() ? 0 : no + 1; Sleep(2); }  /* a full mailbox drops without a word: wait for room (no = no answer: is it off?) */
      if (used > 42 && !no) { static int drops = 0; char m[160]; sprintf(m, "The S2000's MIDI box stayed full: %d message(s) may be lost (fewer tracks or a slower tempo helps)", ++drops); setStatus(m); }
      for (tries = 0; tries < 6 && !remote(0x13, c, o); tries++) Sleep(1);
      if (tries == 6) {
        static int lost = 0; char m[160]; lost += o[0] ? 2 : 1; refused = 1;
        sprintf(m, "The S2000 didn't take %d MIDI message(s): a note may be missing or ring on.", lost); setStatus(m); SetEvent(qWake); return;
      }
      used += 6; bad = 0;                                    /* it takes notes: it is there */
    } else if (e.t == EV_KEY) {
      const uint8_t none[3] = {0, 0, 0}; uint8_t o[5] = {(uint8_t)((e.b ? 0x40 : 0xC0) | e.a), 0, 0, 0, 0};
      remote(0, none, o);
    } else if (e.t == EV_WHEEL) {
      const uint8_t none[3] = {0, 0, 0}; int n = (int8_t)e.a; Ev m;
      EnterCriticalSection(&cs); while (peekEv(&m) && m.t == EV_WHEEL && abs(n) < 60) { pop(&m); n += (int8_t)m.a; } LeaveCriticalSection(&cs);
      { uint8_t o[5] = {0, 0, (uint8_t)(int8_t)n, 0, 0}; remote(0, none, o); }
    }
  }
  if (peekEv(&e)) SetEvent(qWake);
}
static void pumpSleep(DWORD ms) {                         /* the worker waits, what plays goes on */
  DWORD t = GetTickCount(), d;
  for (;;) { midiPump(); d = GetTickCount() - t; if (d >= ms) return; WaitForSingleObject(qWake, ms - d); }
}
/* An S2000 is found (1) or lost (0): nothing old may come out of the queue. If only the cable was away, notes of ours still ring in it:
   they stop. linkNo tells the players that it may have been off: their knobs and long notes are gone. */
static volatile int linkNo = 0;
static void linkNow(int on) {
  int c; EnterCriticalSection(&cs); qTail = qHead; qLost = 0; linked = on;
  if (on) { for (c = 0; c < 16; c++) if (played >> c & 1) push(EV_MIDI, (uint8_t)(0xB0 | c), 123, 0); linkNo++; }
  LeaveCriticalSection(&cs);
}

/* ---------- SysEx over SCSI, as the colour panel does it (s2000_panel/sx.h): the stock OS's MIDI over SCSI,
   09h on/off, 0Ch in, 0Dh count, 0Eh fetch. The Akai waits ~10 ms for its answer to be fetched, so it all
   happens here; through a relay it goes to the panel's own /sx, which does it next to the cable. ---------- */
#define SX_OUT 16384
static uint8_t sxBack[SX_OUT];
static int sxRaw(const uint8_t* cdb, const uint8_t* out, int nOut, uint8_t* to, int room, int* got, int tries) {
  int k = 0; DWORD t = timeGetTime();
  while (k < tries && (k++ < 3 || timeGetTime() - t < 1000)) {        /* busy: it says no at once. Switched off: every try takes 0.25 s, so not all of them */
    int g = 0, r = scsi_cmd(&link, cdb, 6, out, nOut, out ? NULL : to, out ? 0 : room, &g);
    if (got) *got = g;
    if (r == 0) return 1;
    if (out && r > 0) return 0;                           /* it may have them already: never twice */
    Sleep(2);
  }
  return 0;
}
static int sxCmd(uint8_t op, uint8_t a, uint32_t n, const uint8_t* out, uint8_t* to, int room, int* got, int tries) {
  uint8_t cdb[6] = {op, 0, (uint8_t)(op == 9 ? a : n >> 16), (uint8_t)(n >> 8), (uint8_t)n, 0};
  return sxRaw(cdb, out, out ? (int)n : 0, to, room, got, tries);
}
/* While it is on the S2000's MIDI IN plug is dead. sxOver: it may still be on, the S2000 was busy when it had to go off, or the app was
   stopped in the middle the last time: the worker switches it off */
static int sxOver = 1; static uint32_t sxBlocks = 0;      /* 100h: samples that are asked for come in blocks (isorecv.h) */
static int sxTurn(int on) { int ok = sxCmd(9, (uint8_t)on, on ? sxBlocks : 0, NULL, NULL, 0, NULL, on ? 25 : 60); sxOver = on || !ok; return ok; }
static int sxFetch(int* have, int* ends) {
  uint8_t c[3]; int g, n, i;
  if (!sxCmd(0x0D, 0, 0, NULL, c, 3, &g, 25) || g != 3) return 0;
  n = c[0] << 16 | c[1] << 8 | c[2]; if (n > 192) n = 192; if (n > SX_OUT - *have) n = SX_OUT - *have;
  if (!n) return 1;
  if (!sxCmd(0x0E, 0, (uint32_t)n, NULL, sxBack + *have, n, &g, 25) || g != n) return 0;
  for (i = 0; i < n; i++) *ends += sxBack[*have + i] == 0xF7;
  *have += n; return 1;
}
static const char* sxNative(const uint8_t* in, int n, int* have) {          /* one message, its answer, then the next */
  const char* why = NULL; int ends = 0, want = 0, i = 0, quiet = 0; DWORD on;
  *have = 0;
  if (!sxTurn(1)) { sxTurn(0); return "The S2000 doesn't answer"; }
  on = timeGetTime();
  while (!why && i < n && !leaving) {
    int e = i; int g; DWORD heard;
    if (!quiet) midiPump();
    if (!quiet && timeGetTime() - on >= 15) { if (!sxTurn(0) || !sxTurn(1)) { why = "Lost it halfway"; break; } on = timeGetTime(); }   /* MIDI IN breathes */
    while (e < n && in[e] != 0xF7) e++;
    if (e == n || in[i] != 0xF0 || e + 1 - i > 200) { why = "Not a whole SysEx message"; break; }
    if (!sxCmd(0x0C, 0, (uint32_t)(e + 1 - i), in + i, NULL, 0, &g, 25)) { why = "Lost it halfway"; break; }
    quiet = in[i + 1] == 0x7D && in[i + 2] == 0x53 && in[i + 3] == 3;
    i = e + 1; if (quiet) continue; want++;
    for (heard = timeGetTime(); ends < want;) {
      int had = *have;
      if (!sxFetch(have, &ends)) { why = "Lost it halfway"; break; }
      if (*have != had) heard = timeGetTime(); else if (ends < want && timeGetTime() - heard > 400) { why = "No answer to a message"; break; } else if (timeGetTime() - heard > 50) midiPump();      /* no answer on its way: what plays goes on */
    }
  }
  sxTurn(0); return why;
}
static const char* sxRelay(const uint8_t* in, int n, int* have) {           /* the panel's /sx, 24 messages a time */
  static char req[24000], ans[40000], err[200]; int i = 0;
  *have = 0;
  while (i < n && !leaving) {
    int e = i, msgs = 0, k, got = 0, len; char* p; SOCKET s; struct hostent* he; struct sockaddr_in a;
    midiPump();
    while (e < n && msgs < 24) { while (e < n && in[e] != 0xF7) e++; if (e < n) e++; msgs++; }
    p = req + 800; for (k = i; k < e; k++) p += sprintf(p, "%02x", in[k]);
    len = (int)(p - (req + 800));
    k = sprintf(req, "POST /sx HTTP/1.0\r\nHost: %s\r\nContent-Type: text/plain\r\nContent-Length: %d\r\nConnection: close\r\n\r\n", relayHost, len);
    memmove(req + k, req + 800, (size_t)len); len += k;
    he = gethostbyname(relayHost); if (!he) return "The colour panel isn't there";
    s = socket(AF_INET, SOCK_STREAM, 0); memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons(80); memcpy(&a.sin_addr, he->h_addr_list[0], 4);
    { DWORD to = 15000; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to); }
    if (connect(s, (struct sockaddr*)&a, sizeof a) || send(s, req, len, 0) != len) { closesocket(s); return "The colour panel doesn't answer"; }
    while (got < (int)sizeof ans - 1 && (k = recv(s, ans + got, (int)sizeof ans - 1 - got, 0)) > 0) got += k;
    closesocket(s); ans[got] = 0;
    p = strstr(ans, "\r\n\r\n"); if (!p) return "The colour panel's answer was cut short"; p += 4;
    if (atoi(ans + 9) != 200) { strncpy(err, p, sizeof err - 1); err[sizeof err - 1] = 0; return err; }
    for (; p[0] && p[1] && *have < SX_OUT; p += 2) { char h[3] = {p[0], p[1], 0}; sxBack[(*have)++] = (uint8_t)strtol(h, NULL, 16); }
    i = e;
  }
  return NULL;
}

/* ---------- KNOBS: the colour panel's knobs page (s2000_panel/knobs.h), the Sound tab ---------- */
typedef struct { uint8_t b[16384]; int n, msgs; } Out;
static void ob(Out* o, int v) { if (o->n < (int)sizeof o->b) o->b[o->n++] = (uint8_t)v; }
static void mHead(Out* o, int op) { ob(o, 0xF0); ob(o, 0x47); ob(o, 0); ob(o, op); ob(o, 0x48); o->msgs++; }
static void mPart(Out* o, int op, int item, int kg, int at, int n) {        /* 27h / 29h: read a piece of a program / keygroup */
  mHead(o, op); ob(o, item & 127); ob(o, item >> 7); ob(o, kg); ob(o, at & 127); ob(o, at >> 7); ob(o, n & 127); ob(o, n >> 7); ob(o, 0xF7);
}
static void mPut(Out* o, int op, int item, int kg, int at, const uint8_t* b, int n) {   /* 28h / 2Ah: write one */
  int i; mHead(o, op); ob(o, item & 127); ob(o, item >> 7); ob(o, kg); ob(o, at & 127); ob(o, at >> 7); ob(o, n & 127); ob(o, n >> 7);
  for (i = 0; i < n; i++) { ob(o, b[i] & 15); ob(o, b[i] >> 4); } ob(o, 0xF7);
}
typedef struct { int at[1024], len[1024], n; } Ans;
/* does x answer y? An S2000 that was busy (a disk load) answers after we gave up waiting: that one must not pass for the next one's answer */
static int fits(const uint8_t* y, const uint8_t* x) {
  if (y[1] == 0x7D) return x[1] == 0x7D && x[3] == (y[3] | 0x40) && (y[3] != 4 || !memcmp(x + 4, y + 4, 8));       /* the lab's: 04 names the address */
  if (x[3] == 0x16) return y[3] == 0x28 || y[3] == 0x2A || x[5];                 /* done, or an error */
  return x[3] == y[3] + 1 && (y[3] == 2 || y[3] == 4 || !memcmp(x + 5, y + 5, 7));      /* 2, 4: the names. A piece names its program, keygroup and place */
}
static const char* ask(const Out* o, Ans* a) {
  int have = 0, i, k = 0, m = -1; const char* why = relayHost[0] && !rawRelay ? sxRelay(o->b, o->n, &have) : sxNative(o->b, o->n, &have);
  if (why) return why;
  a->n = 0;
  for (i = 0; i < have; i++) { if (sxBack[i] == 0xF0) m = i; if (sxBack[i] == 0xF7 && m >= 0 && a->n < 1024) { a->at[a->n] = m; a->len[a->n++] = i + 1 - m; m = -1; } }
  if (a->n != o->msgs) return "An answer is missing";
  for (i = 0; i < a->n; i++) { const uint8_t *x = sxBack + a->at[i], *y;
    do { y = o->b + k; while (o->b[k++] != 0xF7) {} } while (y[1] == 0x7D && y[3] == 3);          /* a lab poke has no answer */
    if (!fits(y, x)) { a->n = 0; return "An answer is missing"; }
    if (x[3] == 0x16 && x[5]) return "The S2000 said no. Was the program deleted?"; }
  return NULL;
}
static int piece(const Ans* a, int k, int n, uint8_t* to) {
  const uint8_t* d = sxBack + a->at[k] + 12; int i;
  if (a->len[k] - 13 != 2 * n) return 0;
  for (i = 0; i < n; i++) to[i] = (uint8_t)(d[2 * i] | d[2 * i + 1] << 4);
  return 1;
}
/* group, label, k = keygroup byte / h = program byte, offset, lowest, highest, 1 = the filter's envelope */
typedef struct { const char* grp; const char* lab; char where; int off, lo, hi, fe; } Field;
static const Field F[] = {
  {"FILTER", "Cutoff", 'k', 7, 0, 99, 0}, {"FILTER", "Resonance", 'k', 0x95, 0, 15, 0}, {"FILTER", "Key track", 'k', 8, -24, 24, 0}, {"FILTER", "Env amount", 'k', 0x99, -50, 50, 1},
  {"VOLUME ENVELOPE", "Attack", 'k', 12, 0, 99, 0}, {"VOLUME ENVELOPE", "Decay", 'k', 13, 0, 99, 0}, {"VOLUME ENVELOPE", "Sustain", 'k', 14, 0, 99, 0}, {"VOLUME ENVELOPE", "Release", 'k', 15, 0, 99, 0},
  {"FILTER ENVELOPE", "Attack", 'k', 20, 0, 99, 0}, {"FILTER ENVELOPE", "Decay", 'k', 21, 0, 99, 0}, {"FILTER ENVELOPE", "Sustain", 'k', 22, 0, 99, 0}, {"FILTER ENVELOPE", "Release", 'k', 23, 0, 99, 0},
  {"VIBRATO", "Rate", 'h', 33, 0, 99, 0}, {"VIBRATO", "Depth", 'h', 34, 0, 99, 0}, {"VIBRATO", "Delay", 'h', 35, 0, 99, 0}, {"VIBRATO", "Mod wheel", 'h', 36, 0, 99, 0},
  {"OUTPUT", "Loudness", 'h', 25, 0, 99, 0}, {"OUTPUT", "Velocity", 'h', 26, -50, 50, 0}, {"OUTPUT", "Pan", 'h', 24, -50, 50, 0}, {"OUTPUT", "Tune", 'h', 66, -50, 50, 0}};
#define NF (int)(sizeof F / sizeof F[0])
static const int KR[2][2] = {{7, 17}, {0x95, 11}};
/* h = the program's bytes, k = each keygroup's. w = the keygroups' numbers without their ends: two at 40 and 90 stay 50 apart, also when the
   knob goes up to 99 and back (every 28 bytes of KR, see WAT) */
typedef struct { uint8_t h[256]; uint8_t k[100][256]; short w[100][28]; int nk; } Snd;
#define WAT(at) ((at) < 0x95 ? (at) - 7 : (at) - 0x95 + 17)
/* all under cs: the sound as it was when it was picked (Undo all), as the S2000 has it, as the window wants it, and what was sent last */
static Snd was, now, goal, sent;
static volatile LONG kWish = 0, kDone = 0;                /* kWish counts the window's changes; kDone = the last one that the S2000 has */
static const char* kSay = NULL;                           /* what the status line says when it has it (under cs) */
static char progName[128][16]; static int progNo[128], nProg = 0, kItem = -1, kgSel = -1, knobsOn = 0;
static char newName[128][16]; static int newNo[128], nNew = 0; static volatile LONG kNew = 0;     /* kNew: this list is another one, the window puts it in place (newList) */
static volatile LONG kNeedStart = 0, kOpen = -1; static volatile DWORD kListAt = 0;      /* read the list (again); open this program; when the list was read last */
static int kWait(void) { int i = kOpen; return i >= 0 && i != kItem; }               /* another program is on its way: the page still shows the old one */
#define WM_PROGS (WM_APP + 2)
#define WM_KGS (WM_APP + 3)
#define WM_RECV (WM_APP + 4)
static int sgn(int v, const Field* f) { return f->lo < 0 && v > 127 ? v - 256 : v; }
static int lim(int v, const Field* f) { return v < f->lo ? f->lo : v > f->hi ? f->hi : v; }
static int valOf(const Snd* s, int i) { const Field* f = &F[i]; return sgn(f->where == 'h' ? s->h[f->off] : s->k[kgSel < 0 ? 0 : kgSel][f->off], f); }

static volatile int slItem = -1; static uint8_t slOwn[3], slId[14];     /* the program that has the 303's SLIDE bytes now, its own, and its name, number and channel (slideWork, pages4.h) */
static void akName(const uint8_t* b, char* to);            /* pages5.h */
static const char NOSX[] = "The S2000 is there, but SysEx gets no answer. On the S2000, GLOBAL has a page called MIDI Sysex Chan: set it to 1.";
/* the list of programs. The same as before: nothing happens. Another one: the window takes it over */
static const char* kStart(void) {
  static Out o; static Ans a; const char* why; int i, n;
  memset(&o, 0, sizeof o); mHead(&o, 2); ob(&o, 0xF7);
  if ((why = ask(&o, &a))) return strstr(why, "No answer") ? NOSX : why;
  { const uint8_t* m = sxBack + a.at[0]; n = m[5] | m[6] << 7; if (n > 128) n = 128;
    if (a.len[0] < 8 + 12 * n) return "The answer was cut short";
    for (i = 0; i < n; i++) akName(m + 7 + 12 * i, newName[i]); }
  memset(&o, 0, sizeof o); for (i = 0; i < n; i++) mPart(&o, 0x27, i, 0, 15, 1);
  if (n && (why = ask(&o, &a))) return why;
  for (i = 0; i < n; i++) { uint8_t v; if (!piece(&a, i, 1, &v)) return "The answer was cut short"; newNo[i] = v + 1; }
  nNew = n;
  if (n != nProg || memcmp(newName, progName, (size_t)n * sizeof newName[0]) || memcmp(newNo, progNo, (size_t)n * sizeof newNo[0])) { kNew = 1; PostMessage(win, WM_PROGS, 0, 0); }
  return n ? NULL : "No programs in memory yet. Load a sound first.";
}
static void wStart(Snd* s) {                              /* the keygroups' numbers start from what the bytes say */
  int k, j, at;
  for (k = 0; k < s->nk; k++) for (j = 0; j < 2; j++) for (at = KR[j][0]; at < KR[j][0] + KR[j][1]; at++) {
    int v = s->k[k][at]; s->w[k][WAT(at)] = (short)((at == 8 || (at >= 0x96 && at <= 0x9B)) && v > 127 ? v - 256 : v); }
}
static const char MOVED[] = "The programs in the S2000 have changed.";
static DWORD kSure = 0;                                   /* when we last saw that kItem is still the program that we think */
static const char* kRead(int item, int check) {
  static Out o; static Ans a; static Snd s; const char* why; int i, j, k, x, same; char nm[16];
  memset(&o, 0, sizeof o); memset(&s, 0, sizeof s);
  mPart(&o, 0x27, item, 0, 3, 13); mPart(&o, 0x27, item, 0, 0x18, 75);         /* its name and number, program bytes 18h..62h */
  if ((why = ask(&o, &a))) return why;
  if (!piece(&a, 0, 13, s.h + 3) || !piece(&a, 1, 75, s.h + 0x18)) return "The answer was cut short";
  akName(s.h + 3, nm); if (check && (strcmp(nm, progName[item]) || s.h[15] + 1 != progNo[item])) return MOVED;
  s.nk = s.h[42] > 99 ? 99 : s.h[42];
  if (!s.nk) return "This program has no keygroups.";
  memset(&o, 0, sizeof o);
  for (k = 0; k < s.nk; k++) for (j = 0; j < 2; j++) mPart(&o, 0x29, item, k, KR[j][0], KR[j][1]);
  if ((why = ask(&o, &a))) return why;
  for (k = 0, x = 0; k < s.nk; k++) for (j = 0; j < 2; j++, x++) if (!piece(&a, x, KR[j][1], s.k[k] + KR[j][0])) return "The answer was cut short";
  if (slItem >= 0 && !memcmp(s.h + 3, slId, 13)) s.h[0x48] = slOwn[0];          /* the 303 only borrows it: Undo must never put that back */
  wStart(&s); kSure = GetTickCount();
  EnterCriticalSection(&cs);
  same = item == kItem && s.nk == now.nk && !memcmp(s.h + 3, now.h + 3, 13);
  if (same) {                                                                   /* read again after a message that went wrong: what still waits stays wanted, the rest is as the S2000 has it */
    for (i = 0x18; i < 0x18 + 75; i++) if (goal.h[i] == now.h[i] && sent.h[i] == now.h[i]) goal.h[i] = s.h[i];
    for (k = 0; k < s.nk; k++) for (j = 0; j < 2; j++) for (i = KR[j][0]; i < KR[j][0] + KR[j][1]; i++)
      if (goal.k[k][i] == now.k[k][i] && sent.k[k][i] == now.k[k][i] && goal.k[k][i] != s.k[k][i]) { goal.k[k][i] = s.k[k][i]; goal.w[k][WAT(i)] = s.w[k][WAT(i)]; }
    now = s; InterlockedIncrement(&kWish);
  } else { was = now = goal = sent = s; kItem = item; kDone = kWish; }
  LeaveCriticalSection(&cs);
  PostMessage(win, same ? WM_FRESH : WM_KGS, 0, 0);
  return NULL;
}
static void setH(Out* o, Snd* s, int item, int at, int v) { uint8_t b = (uint8_t)v; if (s->h[at] != b) { s->h[at] = b; mPut(o, 0x28, item, 0, at, &b, 1); } }
static void setK(Out* o, Snd* s, int item, int kg, int at, int v) { uint8_t b = (uint8_t)v; if (s->k[kg][at] != b) { s->k[kg][at] = b; mPut(o, 0x2A, item, kg, at, &b, 1); } }
static void kStep(Out* o, Snd* s, int item, int at, int v, int lo, int hi, int kg);
static void change(Out* o, Snd* s, int item, int i, int v, int kg) {
  const Field* f = &F[i]; int first = kg < 0 ? 0 : kg, last = kg < 0 ? s->nk - 1 : kg, k;
  if (f->where == 'h') { setH(o, s, item, f->off, v & 255); return; }
  if (f->fe && v != s->w[first][WAT(f->off)]) {                                  /* the filter listens to envelope 2 */
    setH(o, s, item, 0x56, 10);
    for (k = first; k <= last; k++) if (!s->k[k][0x9C] && !s->k[k][0x9E]) { setK(o, s, item, k, 0x9C, 99); setK(o, s, item, k, 0x9E, 99); }
  }
  kStep(o, s, item, f->off, v, f->lo, f->hi, kg);
}
/* the messages that make s the same as g: 300 at most (Out holds them), the rest the next time */
#define DMAX 300
static void differRun(Out* o, uint8_t* now_, const uint8_t* to, int lo, int n, int op, int item, int kg) {
  int at = lo, e;
  while (at < lo + n && o->msgs < DMAX) {
    if (now_[at] == to[at]) { at++; continue; }
    for (e = at; e < lo + n && now_[e] != to[e]; e++) {}
    memcpy(now_ + at, to + at, (size_t)(e - at)); mPut(o, op, item, kg, at, to + at, e - at); at = e;
  }
}
static void differ(Out* o, Snd* s, const Snd* g, int item) {
  int j, k;
  differRun(o, s->h, g->h, 0x18, 75, 0x28, item, 0);
  for (k = 0; k < s->nk; k++) for (j = 0; j < 2; j++) differRun(o, s->k[k], g->k[k], KR[j][0], KR[j][1], 0x2A, item, k);
}
static int pageNo, soundPage(void);
static const char* pageText(int p) {                      /* what a page says when it opens; the ones with a program list say it again when the sound is read */
  return p == 0 ? "The S2000's own front panel: click its keys, turn DATA with the mouse wheel, play with the computer's keys (Z S X D C ... and Q 2 W 3 E ...)." :
         p == 1 ? "Pick a program at the top: the S2000 picks it too. Drag a slider or turn the mouse wheel over it; you hear it on the next note." :
         p == 2 ? "Drag from an output to an input. Click a plugged input to pull its cable. Save patch keeps it in a file." :
         p == 4 ? "Pick a program at the top. Click a source for the next one (right-click = the one before), drag the slider for how much." :
         p == 11 ? "Pick a program at the top, or a WAVE. Drag the sliders; you hear a change on the next note." : "";
}
static int kTurned = 0;                                  /* something was turned here since the S2000 came (back) */
static void kTell(const char* s) { if (soundPage()) setStatus(s); }        /* what the reading of a sound says: only while such a page is open, the other pages keep their own text */
static void kListNow(void) { kListAt = GetTickCount() - 3001; kNeedStart = 1; }
/* What the window wants and the S2000 doesn't have yet. A message that went wrong: the program is read again and the change goes out once more;
   the third time in a row the page goes back to what the S2000 has */
static void kSend(void) {
  static const char HEAR[] = "You hear a change on the next note. Nothing is saved to disk.";
  static Out o, p; static Ans a; static Snd s; static int miss = 0; const char *why = NULL, *say; LONG n = kWish; uint8_t id[13];
  EnterCriticalSection(&cs); s = now; sent = goal; say = kSay; kSay = NULL; LeaveCriticalSection(&cs);
  o.n = o.msgs = 0; differ(&o, &s, &sent, kItem);
  if (!o.msgs) { kDone = n; if (miss && !say) say = HEAR; miss = 0; if (say) setStatus(say); return; }          /* miss: it had arrived, only its answer was lost */
  if (GetTickCount() - kSure > 2000) {                                           /* a program that was deleted or loaded on the S2000 moves the others: never write into the wrong one */
    p.n = p.msgs = 0; mPart(&p, 0x27, kItem, 0, 3, 13);
    if (!(why = ask(&p, &a)) && (!piece(&a, 0, 13, id) || memcmp(id, s.h + 3, 13))) why = MOVED;
  }
  if (!why && !(why = ask(&o, &a))) {
    miss = 0; kSure = GetTickCount();
    EnterCriticalSection(&cs); now = s; LeaveCriticalSection(&cs);
    if (o.msgs < DMAX) kDone = n; else SetEvent(qWake);
    setStatus(say ? say : HEAR); return;
  }
  setStatus(why); if (why == MOVED || strstr(why, "said no")) kListNow();
  if (++miss == 3) { miss = 0; EnterCriticalSection(&cs); goal = sent = now; wStart(&goal); kDone = kWish; LeaveCriticalSection(&cs); }
  InterlockedCompareExchange(&kOpen, kItem, -1);
}
static void changeKey(Out* o, Snd* s, int item, int key, int v, int kg);
static void knobsWork(void) {
  static int link_ = 0, told = -1; static DWORD missAt = 0; const char* why; int item, first = !nProg;
  if (link_ != linkNo) { link_ = linkNo; kNeedStart = 1; InterlockedCompareExchange(&kOpen, kItem, -1); }            /* maybe it was off: its programs are fresh then */
  if (kNeedStart && GetTickCount() - kListAt > 3000) {                           /* only the first time it tells about it */
    if (first) kTell("Asking the S2000 for its programs...");
    why = kStart(); kListAt = GetTickCount(); if (!why) kNeedStart = 0;
    if (first) { char m[240]; if (why) { sprintf(m, "%s%s Trying again.", why, strchr(".?!", why[strlen(why) - 1]) ? "" : "."); kTell(m); } }
  }
  if (kNew || !nProg) return;
  if (kItem >= 0 && kWish != kDone && kOpen != kItem) { kSend(); if (kWish != kDone) return; }
  if ((item = kOpen) < 0 || (item == kItem && GetTickCount() - missAt < 1000)) return;
  first = item != kItem; if (first) kTell("Reading the sound...");
  if ((why = kRead(item, told != item)) == MOVED) { told = item; kListNow(); return; }          /* kOpen waits: the window moves it to its new place */
  told = -1;
  if (why && !first && !strstr(why, "said no")) { missAt = GetTickCount(); kTell(why); return; }      /* the one on the page: again, until the page shows what the S2000 has */
  InterlockedCompareExchange(&kOpen, -1, item);
  if (why) { kTell(why); if (strstr(why, "said no")) kListNow(); if (first) PostMessage(win, WM_KGS, 1, 0); }
  else if (first) kTell(pageText(pageNo));
}

static volatile int scopeOn = 0, isoBusy, rcBusy; static void voxWork(void); static void fxWork(void); static void isoWork(void); static void recvWork(void); static void rsWork(void); static void slideWork(void);
static DWORD WINAPI worker(LPVOID unused) {
  DWORD last = 0; (void)unused;
  while (!leaving) {
    if (!linked) {
      int ok = relayHost[0] ? scsi_relay(&link, relayHost) : scsi_find(&link, logLine);
      if (ok) { uint8_t s[36]; char m[200];
        osVer = 0;
        if (readGlass()) {                                   /* no Rosetta on it: osVer is -1 then, and the status line says so */
          if (osVer != -1 && page(3, s)) { osVer = s[4] | s[5] << 8; osLetter = (char)s[6]; }
          linkNow(1);
          if (osVer > 0) sprintf(m, "S2000 %s, Rosetta %x.%02x%c", link.what, osVer >> 8, osVer & 0xFF, osLetter == 'C' ? 'C' : ' ');
          else sprintf(m, "S2000 %s", link.what);
          if (osVer != -1) setStatus(m);
        } else { setStatus(relayHost[0] ? "The colour panel doesn't reach the S2000" : "No S2000 found: is it on, and on the SCSI cable?"); Sleep(3000); }
      } else { setStatus("No S2000 found: is it on, on the SCSI cable, and on a different ID from the PC's card?"); Sleep(3000); }
      continue;
    }
    WaitForSingleObject(qWake, 30);
    if (!bad) {                                              /* no answer to the last look: only look, else what plays keeps us from noticing that it is gone */
      midiPump();
      if (knobsOn) knobsWork();
      { int b = isoBusy; fxWork(); isoWork(); recvWork(); rsWork(); slideWork(); if (b && !isoBusy) kNeedStart = 1; }        /* a SEND may have brought programs */
      voxWork();
    }
    if (GetTickCount() - last >= 30) {
      last = GetTickCount();
      if (readGlass()) { bad = 0; if (sxOver && sxCmd(9, 0, 0, NULL, NULL, 0, NULL, 1)) sxOver = 0; }
      else { if (!bad) badAt = last; if (++bad > 2 && GetTickCount() - badAt > 2500) { linkNow(0); bad = 0; setStatus("Lost the S2000: looking again..."); } }      /* busy, it says no at once: that is not lost yet */
    }
  }
  leaving = 2; return 0;
}

/* ---------- the window ---------- */
typedef struct { const char* name; int key; RECT r; int down; } Btn;
static Btn btns[] = {
  {"\x1e", 9}, {"\x1e", 21},
  {"< PAGE", 4}, {"PAGE >", 0}, {"< GROUP", 20}, {"GROUP >", 16},
  {"EDIT", 1}, {"EXIT", 5},
  {"LOAD", 8}, {"SAVE", 25}, {"MULTI", 17}, {"EFFECTS", 12}, {"GLOBAL", 13}, {"REC", 29}, {"PLAY", 24},
};
#define NB (int)(sizeof btns / sizeof btns[0])
static RECT lcdR, wheelR, pianoR, chR, octR;
static int chan = 0, octave = 4, vel = 100;
static uint8_t heldNote[128], arpMark[128];                     /* arpMark: notes the JUPITER arpeggiator plays */
static int mouseNote = -1, mouseBtn = -1, wheelDrag = 0, wheelY = 0, wheelAngle = 0;
static const COLORREF BG = RGB(0xEC, 0xE9, 0xD8), INK = RGB(0x11, 0x11, 0x11),
                      LCDBG = RGB(0x0B, 0x09, 0x06), AMBER = RGB(0xFF, 0xB5, 0x47), DIM = RGB(0x2A, 0x20, 0x12), RED = RGB(0xE0, 0x30, 0x40);
static HFONT fSmall, fBig, fUi, fUiB;

static void note(int n, int on) {
  if (n < 0 || n > 127) return;
  if (on && heldNote[n]) return;
  if (!on && !heldNote[n]) return;
  heldNote[n] = (uint8_t)on;
  push(EV_MIDI, (uint8_t)((on ? 0x90 : 0x80) | chan), (uint8_t)n, (uint8_t)(on ? vel : 0));
  InvalidateRect(win, &pianoR, FALSE);
}
static void keysOff(void) { int n; for (n = 0; n < 128; n++) if (heldNote[n]) note(n, 0); }
static void arpKeysOff(void);
static void allOff(void) { keysOff(); arpKeysOff(); }                /* the arpeggio's keys too (pages6.h) */
static int aHold = 0;                                               /* ANALOG's HOLD (OG): a key rings until it is pressed again */
static void aNote(int n, int on) { if (!aHold) { note(n, on); return; } if (on) note(n, !heldNote[n]); }

/* ---------- Windows XP look (Luna): face, blue-edged rounded buttons, group boxes ---------- */
static void fillR(HDC d, const RECT* r, COLORREF c) { HBRUSH b = CreateSolidBrush(c); FillRect(d, r, b); DeleteObject(b); }
static COLORREF mix(COLORREF a, COLORREF b, int k, int n) { return RGB(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * k / n, GetGValue(a) + (GetGValue(b) - GetGValue(a)) * k / n, GetBValue(a) + (GetBValue(b) - GetBValue(a)) * k / n); }
static void vgrad(HDC d, const RECT* r, COLORREF top, COLORREF bot) { int y, n = r->bottom - r->top; RECT l = *r; for (y = 0; y < n; y++) { l.top = r->top + y; l.bottom = l.top + 1; fillR(d, &l, mix(top, bot, y, n > 1 ? n - 1 : 1)); } }
static void rrect(HDC d, const RECT* r, COLORREF fill, COLORREF line, int rad) {
  HPEN p = CreatePen(PS_SOLID, 1, line), op = (HPEN)SelectObject(d, p); HBRUSH b = CreateSolidBrush(fill), ob = (HBRUSH)SelectObject(d, b);
  RoundRect(d, r->left, r->top, r->right, r->bottom, rad, rad); SelectObject(d, op); SelectObject(d, ob); DeleteObject(p); DeleteObject(b);
}
static void xpBtn(HDC d, const RECT* r, const char* t, int state) {            /* 0 up, 1 pressed, 2 lit (on) */
  RECT in = *r; HPEN p, op; HBRUSH ob;
  InflateRect(&in, -2, -2);
  if (state == 1) vgrad(d, &in, RGB(0xE5, 0xE4, 0xDD), RGB(0xE2, 0xE2, 0xDA));
  else if (state == 2) vgrad(d, &in, RGB(0xFF, 0xF0, 0xCF), RGB(0xF8, 0xB3, 0x30));
  else vgrad(d, &in, RGB(0xFF, 0xFF, 0xFF), RGB(0xE3, 0xE2, 0xDA));
  p = CreatePen(PS_SOLID, 1, RGB(0x00, 0x3C, 0x74)); op = (HPEN)SelectObject(d, p); ob = (HBRUSH)SelectObject(d, GetStockObject(NULL_BRUSH));
  RoundRect(d, r->left, r->top, r->right, r->bottom, 6, 6); SelectObject(d, op); SelectObject(d, ob); DeleteObject(p);
  if (t) { SetBkMode(d, TRANSPARENT); SetTextColor(d, RGB(0, 0, 0)); SelectObject(d, fUi); DrawTextA(d, t, -1, (RECT*)r, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
}
static void xpGroup(HDC d, const RECT* r, const char* t) {
  RECT b = *r, tr; SIZE z; b.top += 7;
  rrect(d, &b, RGB(0xF4, 0xF3, 0xEE), RGB(0xD0, 0xD0, 0xBF), 6);
  SelectObject(d, fUiB); GetTextExtentPoint32A(d, t, (int)strlen(t), &z);
  SetRect(&tr, r->left + 8, r->top, r->left + 14 + z.cx, r->top + 15); fillR(d, &tr, BG);
  SetBkMode(d, TRANSPARENT); SetTextColor(d, RGB(0x00, 0x46, 0xD5)); tr.left += 3; DrawTextA(d, t, -1, &tr, DT_LEFT | DT_SINGLELINE);
}
static DWORD pickAt = 0;                                  /* when a program was last picked here: the LCD may still show the old one */
#include "pages2.h"

static int pageNo = 0;                                  /* 0 = the panel, 1 = KNOBS, 2 = ANALOG, 3 = SPACE, 4 = MODS, 5 = 303, 6 = DRUMS, 7 = SCOPE, 8 = PADS, 9 = XY, 10 = ISOS */
#define NTAB 14
static RECT tabR[NTAB], undoR, kHead[NF], kLab[NF], kSlot[NF], kVal[NF];
static HWND cbProg, cbKg; static int kDrag = -1;
static const char* TABS[NTAB] = {"PANEL", "KNOBS", "ANALOG", "SPACE", "MODS", "303", "DRUMS", "SCOPE", "PADS", "XY PAD", "ISOS", "JUNO", "MAKE ISO", "RACK"};
static const int TABAT[NTAB] = {0, 3, 4, 6, 7, 9, 10, 11, 1, 2, 12, 5, 13, 8};   /* where each page's tab sits: PANEL, PADS, XY PAD, KNOBS, ANALOG, JUNO, SPACE, MODS, RACK, 303 ... */
static int tabW = 88;
#include "pages3.h"
#include "pages4.h"
#include "pages5.h"
#include "pages6.h"
#include "pages7.h"
#include "pages8.h"
static int soundPage(void) { return pageNo == 1 || pageNo == 2 || pageNo == 4 || pageNo == 11; }        /* KNOBS, ANALOG, MODS, JUNO: the ones with the program list */
/* The S2000's own screen picks a program (its play page shows the name, then the number at the right end): the list
   follows, so ANALOG, KNOBS, MODS and JUNO always edit what plays. Not for 2 s after a pick here. */
static int folNo = -1, folBad = 0; static char folNm[13];       /* what it showed the last time. A pick made here stays when the S2000 doesn't take it */
static void lcdFollow(void) {
  static int link_ = 0, fresh = 0; char t[17], nm[13], pn[13]; int e, b, num = 0, i, k, hit = -1, seen, sel;
  if (link_ != linkNo) { link_ = linkNo; folNo = -1; fresh = 1; kTurned = 0; }
  if (!cbProg || GetTickCount() - pickAt < 2000) return;
  sel = (int)SendMessageA(cbProg, CB_GETCURSEL, 0, 0);
  EnterCriticalSection(&cs); memcpy(t, glass.text, 16); seen = glass.seen; LeaveCriticalSection(&cs); t[16] = 0;
  if (!seen) return;
  for (e = 15; e >= 0 && t[e] == ' '; e--) ;
  for (b = e; b >= 0 && t[b] >= '0' && t[b] <= '9'; b--) ;
  if (b == e || e - b > 3 || b < 12) return;                     /* no number at the right end: not the play page */
  for (i = b + 1; i <= e; i++) num = num * 10 + t[i] - '0';
  memcpy(nm, t, 12); nm[12] = 0; for (i = 11; i >= 0 && nm[i] == ' '; i--) nm[i] = 0;
  if (!nm[0] || (num == folNo && !strcmp(nm, folNm) && (kItem >= 0 || kOpen >= 0))) return;     /* nothing open here: what it shows is as good as anything */
  EnterCriticalSection(&cs);
  for (i = 0; i < nProg; i++) { if (progNo[i] != num) continue; memcpy(pn, progName[i], 12); pn[12] = 0; for (k = 11; k >= 0 && (pn[k] == ' ' || !pn[k]); k--) pn[k] = 0; if (!strcmp(pn, nm) && (hit < 0 || i == kItem || i == sel)) hit = i; }     /* two with this name and number: stay on the one that is open */
  LeaveCriticalSection(&cs);
  if (hit < 0) {                                                 /* not in the list: read it again, once for each name (MULTI shows others too) */
    static char asked[13]; static int askedNo;
    if (!soundPage() || strspn(nm, "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.") != strlen(nm) || (num == askedNo && !strcmp(nm, asked))) return;
    strcpy(asked, nm); askedNo = num; kNeedStart = 1; SetEvent(qWake); return;
  }
  k = fresh && kTurned; fresh = 0; folNo = num; strcpy(folNm, nm);
  if (hit == kItem || hit == sel) return;
  if (k && kItem >= 0) { pickAt = GetTickCount(); m3(0xC0 | chan, (progNo[kItem] - 1) & 127, (progNo[kItem] - 1) & 127); return; }     /* it came back with its own program, but something was turned here first: it gets this one */
  uEnd(); SendMessageA(cbProg, CB_SETCURSEL, hit, 0); kOpen = hit; SetEvent(qWake);
}
/* The list of programs is another one now (the worker read it). What was picked and its Undo steps move along, by name and number: the second
   RS SAW stays the second one. A program that is gone: nothing is picked */
static void newList(void) {
  static uint8_t vca[128]; int to[128], i, j, k, first = !nProg, had = kItem; char t[40];
  memcpy(vca, jVcaOf, sizeof vca); memset(jVcaOf, 0, sizeof jVcaOf);
  EnterCriticalSection(&cs);
  for (i = 0; i < nProg; i++) {
    for (j = k = 0; j < i; j++) k += progNo[j] == progNo[i] && !strcmp(progName[j], progName[i]);
    for (to[i] = -1, j = 0; j < nNew && to[i] < 0; j++) if (newNo[j] == progNo[i] && !strcmp(newName[j], progName[i]) && !k--) to[i] = j;
    if (to[i] >= 0) jVcaOf[to[i]] = vca[i];
  }
  for (i = 0; i < uN; i++) if (uStk[i].item >= 0) uStk[i].item = to[uStk[i].item];
  if (uOpen && uItem >= 0) uItem = to[uItem];                                  /* a drag that goes on stays one step */
  kItem = kItem < 0 ? -1 : to[kItem]; kOpen = first && nNew ? 0 : kOpen < 0 ? -1 : to[kOpen];
  memcpy(progName, newName, sizeof progName); memcpy(progNo, newNo, sizeof progNo); nProg = nNew;
  LeaveCriticalSection(&cs);
  SendMessageA(cbProg, CB_RESETCONTENT, 0, 0);
  for (i = 0; i < nProg; i++) { snprintf(t, sizeof t, "%d  %.12s", progNo[i], progName[i]); SendMessageA(cbProg, CB_ADDSTRING, 0, (LPARAM)t); }
  SendMessageA(cbProg, CB_SETCURSEL, (WPARAM)(kOpen >= 0 ? kOpen : kItem), 0);
  if (had >= 0 && kItem < 0) { SendMessageA(cbKg, CB_RESETCONTENT, 0, 0); EnableWindow(cbKg, FALSE); if (kOpen < 0) setStatus("The program that was open here isn't in the S2000 any more. Pick another one."); }
  InvalidateRect(win, NULL, FALSE);
}

/* every page fits into 1008 x 661: the inside of the smallest window (WM_GETMINMAXINFO), also on a 1024 x 768 screen */
#define MINW 1024
#define MINH 700
static void layout(int w, int h) {
  int x, y, i, bw, top = 44;
  tabW = (w - 24 - 100) / NTAB; if (tabW > 88) tabW = 88; if (tabW < 60) tabW = 60;
  for (i = 0; i < NTAB; i++) SetRect(&tabR[i], 12 + TABAT[i] * tabW, 10, 12 + TABAT[i] * tabW + tabW - (tabW < 70 ? 2 : 4), 44);
  if (soundPage()) {                                                                /* the two lists: ANALOG's five buttons are to the right of them */
    int room = w - 592, kw = clampi(room - 340, 150, 230), pw = clampi(room - kw, 200, 340);
    if (cbProg) { MoveWindow(cbProg, 24, top + 10, pw, 400, TRUE); MoveWindow(cbKg, 24 + pw + 12, top + 10, kw, 400, TRUE); }
    SetRect(&undoR, w - 24 - 130, top + 8, w - 24, top + 36);
  }
  if (pageNo == 2) { SetRect(&pianoR, 24, h - 112, w - 24, h - 38); aLayout(w, h); SetRect(&aLoadR, undoR.left - 8 - 110, top + 8, undoR.left - 8, top + 36); SetRect(&aSaveR, aLoadR.left - 8 - 110, top + 8, aLoadR.left - 8, top + 36); SetRect(&aUndo1R, aSaveR.left - 8 - 70, top + 8, aSaveR.left - 8, top + 36); SetRect(&aHoldR, aUndo1R.left - 8 - 70, top + 8, aUndo1R.left - 8, top + 36); return; }
  SetRect(&rsR, 0, 0, 0, 0);
  if (pageNo == 11) { SetRect(&pianoR, 24, h - 146, w - 24, h - 38); jLayout(w, h); return; }
  if (pageNo == 8) { SetRect(&pianoR, 0, 0, 0, 0); pdLayout(w, h); SetRect(&rsR, pdChR.right + 16, pdChR.top, pdChR.right + 16 + 150, pdChR.bottom); return; }
  if (pageNo == 9) { SetRect(&pianoR, 0, 0, 0, 0); xyLayout(w, h); return; }
  if (pageNo == 10) { SetRect(&pianoR, 0, 0, 0, 0); isoLayout(w, h); return; }
  if (pageNo == 12) { SetRect(&pianoR, 0, 0, 0, 0); mkLayout(w, h); return; }
  if (pageNo == 3) { spLayout(w, h); return; }
  if (pageNo >= 4) { SetRect(&pianoR, 0, 0, 0, 0); p3Layout(w, h); return; }
  if (pageNo == 1) {
    int areaT = top + 50, areaB, colW = (w - 48 - 48) / 3, rowH;
    SetRect(&pianoR, 24, h - 150, w - 24, h - 40); areaB = pianoR.top - 14;
    rowH = (areaB - areaT - 2 * 26) / 8; if (rowH > 38) rowH = 38;
    for (i = 0; i < NF; i++) {
      int col = i / 8, g = (i % 8) / 4, r = i % 4, x0 = 24 + col * (colW + 24), y0 = areaT + g * (26 + 4 * rowH) + 26 + r * rowH;
      SetRect(&kHead[i], x0, y0 - 24, x0 + colW, y0 - 4);
      SetRect(&kLab[i], x0, y0, x0 + 100, y0 + rowH);
      SetRect(&kSlot[i], x0 + 108, y0, x0 + colW - 62, y0 + rowH);
      SetRect(&kVal[i], x0 + colW - 52, y0 + rowH / 2 - 12, x0 + colW, y0 + rowH / 2 + 12);
    }
    return;
  }
  lcdR.left = 24; lcdR.top = 20 + top; lcdR.right = 24 + 16 * 42 + 24; lcdR.bottom = lcdR.top + 2 * 60 + 30;
  wheelR.left = lcdR.right + 40; wheelR.top = 24 + top; wheelR.right = wheelR.left + 140; wheelR.bottom = wheelR.top + 140;
  /* soft keys under the screen's two ends */
  SetRect(&btns[0].r, lcdR.left + 8, lcdR.bottom + 8, lcdR.left + 88, lcdR.bottom + 38);
  SetRect(&btns[1].r, lcdR.right - 88, lcdR.bottom + 8, lcdR.right - 8, lcdR.bottom + 38);
  y = lcdR.bottom + 52; bw = 92; x = lcdR.left;
  for (i = 2; i < 8; i++) { SetRect(&btns[i].r, x, y, x + bw, y + 34); x += bw + 8; }
  y += 44; x = lcdR.left;
  for (i = 8; i < NB; i++) { SetRect(&btns[i].r, x, y, x + bw - 6, y + 34); x += bw + 2; }
  SetRect(&chR, wheelR.left - 30, wheelR.bottom + 24, wheelR.left + 40, wheelR.bottom + 54);
  SetRect(&octR, wheelR.left + 48, wheelR.bottom + 24, wheelR.right + 30, wheelR.bottom + 54);
  SetRect(&pianoR, 24, y + 52, w - 24, h - 40);
  SetRect(&rsR, wheelR.left - 30, octR.bottom + 14, wheelR.left - 30 + 150, octR.bottom + 44);
}

static void drawLcd(HDC d) {
  int cell, y, x, dot = 6, gap = 1;
  char text[32]; uint8_t cg[64], cur; int seen;
  EnterCriticalSection(&cs); memcpy(text, glass.text, 32); memcpy(cg, glass.cg, 64); cur = glass.cur; seen = glass.seen; LeaveCriticalSection(&cs);
  fillR(d, &lcdR, LCDBG);
  if (osVer < 0) { RECT r = lcdR; InflateRect(&r, -40, -46); SetTextColor(d, AMBER); SetBkMode(d, TRANSPARENT); SelectObject(d, fBig);
    DrawTextA(d, "This S2000 doesn't run Rosetta 0.36 or newer, so its screen can't be shown here. Its keys and the wheel work.", -1, &r, DT_CENTER | DT_WORDBREAK); return; }
  for (cell = 0; cell < 32; cell++) {
    uint8_t c = seen ? (uint8_t)text[cell] : ' ', rows[8];
    int ox = lcdR.left + 12 + (cell & 15) * (5 * (dot + gap) + 7), oy = lcdR.top + 15 + (cell >> 4) * (8 * (dot + gap) + 10);
    memcpy(rows, c < 16 ? &cg[(c & 7) * 8] : ROM5X8[c], 8);
    if ((cur & 0x80) && (cur & 15) == (cell & 15) && ((cur >> 4 & 1) == (cell >> 4))) {
      if ((cur & 0x40) && (GetTickCount() / 400 & 1)) memset(rows, 31, 8); else rows[7] = 31;
    }
    for (y = 0; y < 8; y++) for (x = 0; x < 5; x++) {
      RECT r; SetRect(&r, ox + x * (dot + gap), oy + y * (dot + gap), ox + x * (dot + gap) + dot, oy + y * (dot + gap) + dot);
      fillR(d, &r, rows[y] & (16 >> x) ? AMBER : DIM);
    }
  }
}

static void drawBtn(HDC d, Btn* b) {
  RECT r = b->r; int red = b->key == 29;
  xpBtn(d, &r, NULL, b->down);
  SetBkMode(d, TRANSPARENT); SetTextColor(d, red ? RED : INK); SelectObject(d, fUiB);
  if (b->name[0] == '\x1e') {                      /* the soft keys: a triangle */
    POINT p[3]; int cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2; HBRUSH k = CreateSolidBrush(INK), o;
    p[0].x = cx - 9; p[0].y = cy + 6; p[1].x = cx + 9; p[1].y = cy + 6; p[2].x = cx; p[2].y = cy - 7;
    o = (HBRUSH)SelectObject(d, k); SelectObject(d, GetStockObject(NULL_PEN)); Polygon(d, p, 3); SelectObject(d, o); DeleteObject(k);
  } else DrawTextA(d, b->name, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

/* C3 = 60, as the S2000 says it (PADS and MAKE ISO too) */
static int isBlack(int n) { int k = n % 12; return k == 1 || k == 3 || k == 6 || k == 8 || k == 10; }
static int pianoLow(void) { return octave * 12; }
#define PIANO_WHITES 21                                /* three octaves */
static int pianoHit(int px, int py) {
  int w = (pianoR.right - pianoR.left) / PIANO_WHITES, h = pianoR.bottom - pianoR.top, i, n = pianoLow(), wi = 0;
  if (px < pianoR.left || px >= pianoR.left + w * PIANO_WHITES || py < pianoR.top || py >= pianoR.bottom) return -1;
  if (py < pianoR.top + h * 6 / 10)                     /* black keys first: they sit on top */
    for (i = 0, wi = 0; wi < PIANO_WHITES; i++) {
      int k = n + i;
      if (isBlack(k)) { int x = pianoR.left + wi * w - w / 3; if (px >= x && px < x + w * 2 / 3) return k; }
      else wi++;
    }
  return -2;
}
static int pianoWhite(int px) {
  int w = (pianoR.right - pianoR.left) / PIANO_WHITES, wi = (px - pianoR.left) / w, i, n = pianoLow(), c = 0;
  for (i = 0;; i++) if (!isBlack(n + i)) { if (c == wi) return n + i; c++; }
}
static int noteAt(int px, int py) { int k = pianoHit(px, py); return k == -2 ? pianoWhite(px) : k; }

static void drawPiano(HDC d) {
  int w = (pianoR.right - pianoR.left) / PIANO_WHITES, h = pianoR.bottom - pianoR.top, i, n = pianoLow(), wi = 0;
  RECT r = pianoR;
  if (r.right <= r.left) return;
  InflateRect(&r, 1, 1); FrameRect(d, &r, (HBRUSH)GetStockObject(GRAY_BRUSH));
  for (i = 0; wi < PIANO_WHITES; i++) if (!isBlack(n + i)) {
    SetRect(&r, pianoR.left + wi * w, pianoR.top, pianoR.left + wi * w + w - 2, pianoR.bottom);
    fillR(d, &r, heldNote[n + i] ? RGB(0xF0, 0x93, 0x9F) : arpMark[n + i] ? RGB(0xF8, 0xC0, 0x80) : RGB(0xF4, 0xF4, 0xF2));
    if ((n + i) % 12 == 0) { char t[16]; sprintf(t, "C%d", (n + i) / 12 - 2); SetTextColor(d, RGB(0x60, 0x60, 0x60)); SetBkMode(d, TRANSPARENT);
      SelectObject(d, fSmall); r.top = r.bottom - 22; DrawTextA(d, t, -1, &r, DT_CENTER | DT_SINGLELINE); }
    wi++;
  }
  for (i = 0, wi = 0; wi < PIANO_WHITES; i++) {
    if (isBlack(n + i)) { SetRect(&r, pianoR.left + wi * w - w / 3, pianoR.top, pianoR.left + wi * w + w / 3, pianoR.top + h * 6 / 10);
      fillR(d, &r, heldNote[n + i] ? RED : arpMark[n + i] ? RGB(0xD0, 0x70, 0x20) : RGB(0x1A, 0x1A, 0x1A)); }
    else wi++;
  }
}

static void drawWheel(HDC d) {
  int cx = (wheelR.left + wheelR.right) / 2, cy = (wheelR.top + wheelR.bottom) / 2, rr = (wheelR.right - wheelR.left) / 2 - 4, i;
  HBRUSH b = CreateSolidBrush(RGB(0x5A, 0x5D, 0x62)), o = (HBRUSH)SelectObject(d, b); HPEN p = CreatePen(PS_SOLID, 2, RGB(0x55, 0x58, 0x5C)), op = (HPEN)SelectObject(d, p);
  Ellipse(d, cx - rr, cy - rr, cx + rr, cy + rr);
  SelectObject(d, o); DeleteObject(b); SelectObject(d, op); DeleteObject(p);
  for (i = 0; i < 12; i++) {                       /* ridges that turn with it */
    double a = (wheelAngle * 6 + i * 30) * 3.14159265 / 180; RECT r; int x = cx + (int)(cos(a) * (rr - 10)), y = cy + (int)(sin(a) * (rr - 10));
    SetRect(&r, x - 3, y - 3, x + 3, y + 3); fillR(d, &r, i ? RGB(0x88, 0x8B, 0x90) : AMBER);
  }
  { RECT t = wheelR; t.left -= 30; t.right += 30; t.top = wheelR.bottom + 2; t.bottom = t.top + 16; SetTextColor(d, RGB(0x50, 0x50, 0x50)); SetBkMode(d, TRANSPARENT); SelectObject(d, fUi);
    DrawTextA(d, "DATA: mouse wheel or arrows", -1, &t, DT_CENTER | DT_SINGLELINE); }
}

static void drawTabs(HDC d, int w) {
  RECT r; int i; SetRect(&r, 0, 0, w, 44); fillR(d, &r, BG);
  SetRect(&r, 0, 43, w, 44); fillR(d, &r, RGB(0x91, 0x9B, 0x9C));
  for (i = 0; i < NTAB; i++) {
    RECT t = tabR[i]; int on = pageNo == i;
    if (!on) t.top += 3;
    vgrad(d, &t, RGB(0xFF, 0xFF, 0xFF), on ? RGB(0xFC, 0xFC, 0xFE) : RGB(0xEC, 0xEB, 0xE6));
    FrameRect(d, &t, (HBRUSH)GetStockObject(GRAY_BRUSH));
    if (on) { RECT l = t; l.bottom = l.top + 3; fillR(d, &l, RGB(0xFF, 0xC8, 0x3C)); l = t; l.top = l.bottom - 1; l.left++; l.right--; l.bottom++; fillR(d, &l, RGB(0xFC, 0xFC, 0xFE)); }
    { SIZE z; SelectObject(d, fUiB); GetTextExtentPoint32A(d, TABS[i], (int)strlen(TABS[i]), &z); if (!on || z.cx > t.right - t.left - 4) SelectObject(d, fUi); }
    SetBkMode(d, TRANSPARENT); SetTextColor(d, RGB(0, 0, 0));
    DrawTextA(d, TABS[i], -1, &t, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  }
  SetRect(&r, 12 + NTAB * tabW + 8, 8, w - 24, 40); SelectObject(d, fBig); SetTextColor(d, RGB(0x00, 0x46, 0xD5));
  DrawTextA(d, "Rosetta", -1, &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}

static void drawKnobs(HDC d, int w, int h) {
  static Snd n, o; int i, nk; RECT r; char t[16];
  EnterCriticalSection(&cs); n = goal; o = was; nk = kItem >= 0; LeaveCriticalSection(&cs);
  (void)r; (void)w; (void)h;
  xpBtn(d, &undoR, "Undo all", 0);
  SelectObject(d, fUi); SetBkMode(d, TRANSPARENT); SetTextColor(d, INK);
  for (i = 0; i < NF; i++) {
    int v = nk ? valOf(&n, i) : 0, x, cy; const Field* f = &F[i]; RECT s;
    if (i % 4 == 0) { RECT u = kHead[i]; u.top -= 2; u.bottom = u.top + 4 * (kLab[i].bottom - kLab[i].top) + 22; u.left -= 8; u.right += 8; xpGroup(d, &u, f->grp); SelectObject(d, fUi); }
    SetTextColor(d, INK); DrawTextA(d, f->lab, -1, &kLab[i], DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    cy = (kSlot[i].top + kSlot[i].bottom) / 2;
    SetRect(&s, kSlot[i].left, cy - 2, kSlot[i].right, cy + 2); fillR(d, &s, RGB(0xFF, 0xFF, 0xFF)); DrawEdge(d, &s, EDGE_SUNKEN, BF_RECT);
    x = kSlot[i].left + (int)((long)(v - f->lo) * (kSlot[i].right - kSlot[i].left) / (f->hi - f->lo));
    SetRect(&s, x - 5, cy - 10, x + 6, cy + 11);
    if (nk) xpBtn(d, &s, NULL, kDrag == i ? 2 : 0); else rrect(d, &s, RGB(0xD8, 0xD8, 0xD0), RGB(0xA0, 0xA0, 0xA0), 4);
    fillR(d, &kVal[i], RGB(0xFF, 0xFF, 0xFF)); { RECT e = kVal[i]; DrawEdge(d, &e, EDGE_SUNKEN, BF_RECT); }
    if (nk) { sprintf(t, f->lo < 0 && v > 0 ? "+%d" : "%d", v); SetTextColor(d, v != valOf(&o, i) ? RGB(0xD0, 0x10, 0x10) : INK);
      DrawTextA(d, t, -1, &kVal[i], DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
  }
}

static void paint(HDC out, int w, int h) {
  HDC d = CreateCompatibleDC(out); HBITMAP bm = CreateCompatibleBitmap(out, w, h), ob = (HBITMAP)SelectObject(d, bm); int i; RECT r; char s[220], t[40];
  SetRect(&r, 0, 0, w, h); fillR(d, &r, BG);
  if (pageNo == 1) drawKnobs(d, w, h);
  else if (pageNo == 2) { xpBtn(d, &undoR, "Undo all", 0); xpBtn(d, &aUndo1R, "Undo", 0); xpBtn(d, &aHoldR, "HOLD", aHold ? 2 : 0); xpBtn(d, &aSaveR, "Save patch", 0); xpBtn(d, &aLoadR, "Load patch", 0); aDraw(d, w, h); }
  else if (pageNo == 8) { pdDraw(d); rsDraw(d); }
  else if (pageNo == 9) xyDraw(d);
  else if (pageNo == 10) isoDraw(d);
  else if (pageNo == 11) { xpBtn(d, &undoR, "Undo all", 0); jDraw(d, w, h); }
  else if (pageNo == 12) mkDraw(d);
  else if (pageNo == 3) spDraw(d, w, h);
  else if (((pageNo >= 4 && pageNo <= 7) || pageNo == 13)) p3Draw(d);
  else {
    drawLcd(d);
    for (i = 0; i < NB; i++) drawBtn(d, &btns[i]);
    drawWheel(d);
    sprintf(t, "CH %d", chan + 1); xpBtn(d, &chR, t, 0);
    sprintf(t, "OCT C%d  < >", octave - 2); xpBtn(d, &octR, t, 0);
    rsDraw(d);
  }
  drawTabs(d, w);
  if (pageNo <= 2 || pageNo == 11) drawPiano(d);
  EnterCriticalSection(&cs); strcpy(s, status); LeaveCriticalSection(&cs);
  SetRect(&r, 24, h - 30, w - 24, h - 6); SetTextColor(d, linked ? RGB(0x00, 0x30, 0x60) : RGB(0xB0, 0x50, 0x00)); SetBkMode(d, TRANSPARENT); SelectObject(d, fUi);
  { RECT sb; SetRect(&sb, 0, h - 32, w, h); fillR(d, &sb, BG); sb.bottom = sb.top + 1; fillR(d, &sb, RGB(0x91, 0x9B, 0x9C)); }
  DrawTextA(d, s, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  BitBlt(out, 0, 0, w, h, d, 0, 0, SRCCOPY);
  SelectObject(d, ob); DeleteObject(bm); DeleteDC(d);
}

static void kSet(int i, int x) {
  const Field* f = &F[i]; int wdt = kSlot[i].right - kSlot[i].left;
  setWant(i, lim(f->lo + (int)(((long)(x - kSlot[i].left) * (f->hi - f->lo) + wdt / 2) / wdt), f));
}
/* Undo all, on every page that has it: the sound as it was picked, and the steps of Undo are gone */
static void uAll(void) {
  uEnd(); uN = uL = 0; if (kItem < 0 || kWait()) return;
  EnterCriticalSection(&cs); goal = was; kSay = "Back to how it was."; LeaveCriticalSection(&cs);
  jGuess(); InterlockedIncrement(&kWish); SetEvent(qWake);
}
static int kHit(POINT pt) { int i; for (i = 0; i < NF; i++) { RECT r = kSlot[i]; r.left -= 10; r.right += 10; if (PtInRect(&r, pt)) return i; } return -1; }
static void showPage(int p) {
  RECT r; pageNo = p; GetClientRect(win, &r); layout(r.right, r.bottom);
  if (p != 3) spStop();
  if (p != 8) padsAllOff();
  fxWant = p == 9 || p == 11; if (p == 9 || p == 11) fxAsked = 0;
  if (!p && linked && osVer == -1) setStatus(NOROS); else if (*pageText(p) && (p || linked)) setStatus(pageText(p));
  if (p == 8) setStatus("Higher on a pad = louder. Keys: Z X C V, A S D F, Q W E R, 1 2 3 4 (Shift = full).");
  if (p == 9) setStatus("Drag in the square. Click the names under it to pick what it moves; the effect button = CC 102.");
  if (p == 10) isoShow();
  if (p == 12) { if (!isoScanned) isoScan(); setStatus(nMk ? "MAKE ISO writes the Akai CD image." : "Drop WAV files on the window, or Add WAVs..."); }
  ShowWindow(cbProg, soundPage() ? SW_SHOW : SW_HIDE); ShowWindow(cbKg, soundPage() ? SW_SHOW : SW_HIDE);
  scopeOn = p == 7;
  if (p == 7) setStatus("The S2000's 32 voices, read over SCSI: play something.");
  if (p == 5) setStatus("Click a NOTE to cycle note / tie / rest, drag it up or down for the pitch. Right-click = rest.");
  if (p == 6) setStatus("Click the steps. The beat keeps going when you change page.");
  if (p == 13) setStatus("RACK: PLAY starts the 303 and the drums together on one clock. SYNC: follow a MIDI clock (SLAVE) or send yours (CLOCK OUT). SAVE RACK keeps it all in a file.");
  if (p == 3) setStatus("Pick an animal or a thing, then click the circle. PLAY starts them.");
  if (soundPage()) { knobsOn = 1; if (!nProg || GetTickCount() - kListAt > 5000) kNeedStart = 1; SetEvent(qWake); }       /* programs may have come or gone since */
  InvalidateRect(win, NULL, FALSE); SetFocus(win);
}

/* computer keys -> notes, like a tracker: Z..M + S D G H J = lower octave, Q..U + 2 3 5 6 7 = the one above */
static int keyNote(WPARAM k) {
  static const char lo[] = "ZSXDCVGBHNJM", hi[] = "Q2W3ER5T6Y7UI9O0P";
  const char* p;
  if ((p = strchr(lo, (int)k)) && k) return pianoLow() + (int)(p - lo);
  if ((p = strchr(hi, (int)k)) && k) return pianoLow() + 12 + (int)(p - hi);
  return -1;
}

/* a key of the screen's or the computer's keyboard, as the open page plays it: down, up and sliding to the next one all come here */
static void keyPlay(int n, int on) { if (pageNo == 11) jNote(n, on); else if (pageNo == 2) aNote(n, on); else note(n, on); }

/* The window closes, or Windows logs off: the rack goes to its file and everything that plays lets go: note-offs, CC 121, the 303's SLIDE bytes */
static void closing(void) {
  int i; if (leaving) return;
  rkAutoSave(); isoStop = rcStop = 1; jArp = 0; allOff(); padsAllOff(); spStop(); rRun = 0; bRun = 0; dRun = 0; slMiss = 0;
  for (i = 0; i < 30 || (nSpq && i < 60) || (i < 200 && linked && (qTail != qHead || slItem >= 0)); i++) Sleep(10);       /* SPACE's longest note ends after 0.42 s; 2 s at most for what still waits */
  leaving = 1; SetEvent(qWake);
  for (; i < 250 && linked && leaving < 2; i++) Sleep(10);      /* a SysEx exchange must not break off: the S2000's MIDI IN would stay dead */
}

static void wheel(HWND h, POINT pt, int s) {             /* s clicks of the mouse wheel over this place */
  int i, got = 0;
  if (!s) return;
  if (pageNo == 1) { if ((i = kHit(pt)) >= 0) { setWant(i, lim(curVal(i) + s, &F[i])); got = 1; } }
  else if (pageNo == 2) got = aWheel(pt, s);
  else if (pageNo == 10) { isoWheel(s); got = 1; }
  else if (pageNo == 11) got = jWheel(pt, s);
  else if (pageNo == 12) got = mkWheel(pt, s);
  else if ((pageNo >= 4 && pageNo <= 7) || pageNo == 13) got = p3Wheel(pt, s);
  else if (pageNo == 0) { push(EV_WHEEL, (uint8_t)(int8_t)s, 0, 0); wheelAngle -= s; InvalidateRect(h, &wheelR, FALSE); }
  if (got) InvalidateRect(h, NULL, FALSE);
}

static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
  static int W = 1000, H = 640;
  switch (m) {
    case WM_SIZE: W = LOWORD(lp); H = HIWORD(lp); layout(W, H); InvalidateRect(h, NULL, FALSE); return 0;
    case WM_GETMINMAXINFO: {
      MINMAXINFO* mm = (MINMAXINFO*)lp; MONITORINFO mo; RECT* a = &mo.rcWork; mo.cbSize = sizeof mo; mm->ptMinTrackSize.x = MINW; mm->ptMinTrackSize.y = MINH;
      if (GetMonitorInfoA(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mo)) {                     /* a smaller screen: as big as it is */
        if (a->right - a->left < MINW) mm->ptMinTrackSize.x = a->right - a->left;
        if (a->bottom - a->top < MINH) mm->ptMinTrackSize.y = a->bottom - a->top; }
      return 0;
    }
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: { PAINTSTRUCT ps; HDC d = BeginPaint(h, &ps); paint(d, W, H); EndPaint(h, &ps); return 0; }
    case WM_FRESH: lcdFollow(); InvalidateRect(h, NULL, FALSE); return 0;
    case WM_TIMER: if (wp == 2) { if (pageNo == 3 || pageNo == 7) InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 0) InvalidateRect(h, &lcdR, FALSE);                /* the blinking cursor */
      if (rsOn && (pageNo == 0 || pageNo == 8)) InvalidateRect(h, &rsR, FALSE);
      lcdFollow(); rkAutoTick(); return 0;
    case WM_PROGS: newList(); lcdFollow(); kNew = 0; SetEvent(qWake); return 0;      /* the S2000's own program first, then the worker goes on */
    case WM_KGS: {                                                      /* another program is open now (wp = 1: it could not be read, so the one before stays) */
      int k, n; char t[40]; SendMessageA(cbProg, CB_SETCURSEL, (WPARAM)(kOpen >= 0 ? kOpen : kItem), 0);
      if (wp) { pickAt = GetTickCount(); if (++folBad < 4) folNo = -1; return 0; }
      folBad = 0;
      SendMessageA(cbKg, CB_RESETCONTENT, 0, 0);
      EnterCriticalSection(&cs); n = now.nk; LeaveCriticalSection(&cs);
      sprintf(t, n > 1 ? "All %d keygroups" : "1 keygroup", n); SendMessageA(cbKg, CB_ADDSTRING, 0, (LPARAM)t);
      for (k = 0; n > 1 && k < n; k++) { sprintf(t, "Only keygroup %d", k + 1); SendMessageA(cbKg, CB_ADDSTRING, 0, (LPARAM)t); }
      SendMessageA(cbKg, CB_SETCURSEL, 0, 0); kgSel = -1; if (kItem >= 0 && !jVcaOf[kItem]) jGuess(); EnableWindow(cbKg, n > 1); InvalidateRect(h, NULL, FALSE); return 0;
    }
    case WM_RECV: rcTaken((int)wp); InvalidateRect(h, NULL, FALSE); return 0;      /* what was received is here */
    case WM_COMMAND:
      if (HIWORD(wp) == CBN_SELCHANGE && (HWND)lp == cbProg) { int pi = (int)SendMessageA(cbProg, CB_GETCURSEL, 0, 0); uEnd(); kOpen = pi; SetEvent(qWake); SetFocus(h);
        if (pi >= 0 && pi < nProg) { pickAt = GetTickCount(); m3(0xC0 | chan, (progNo[pi] - 1) & 127, (progNo[pi] - 1) & 127); } }   /* the S2000 plays what is picked (OG); MIDI program n = number n + 1 */
      if (HIWORD(wp) == CBN_SELCHANGE && (HWND)lp == cbKg) { kgSel = (int)SendMessageA(cbKg, CB_GETCURSEL, 0, 0) - 1; InvalidateRect(h, NULL, FALSE); SetFocus(h); }
      if (HIWORD(wp) == CBN_CLOSEUP) SetFocus(h);
      return 0;
    case WM_LBUTTONDOWN: {
      int x = (short)LOWORD(lp), y = (short)HIWORD(lp), i; POINT pt; pt.x = x; pt.y = y; SetCapture(h); uEnd();
      for (i = 0; i < NTAB; i++) if (PtInRect(&tabR[i], pt)) { if (pageNo != i) { allOff(); showPage(i); } return 0; }
      if ((pageNo == 0 || pageNo == 8) && rsDown(pt)) { InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 8) { pdDown(pt, 0); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 9) { xyDown(pt, 0); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 10) { isoDown(pt, 0, 0); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 12) { mkDown(pt, 0, h); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 11) {
        if (PtInRect(&undoR, pt)) { uAll(); InvalidateRect(h, NULL, FALSE); return 0; }
        if (jDown(pt, 0)) { InvalidateRect(h, NULL, FALSE); return 0; }
        if ((mouseNote = noteAt(x, y)) >= 0) jNote(mouseNote, 1);
        return 0;
      }
      if (pageNo == 1) {
        if (PtInRect(&undoR, pt)) { uAll(); InvalidateRect(h, NULL, FALSE); return 0; }
        if (kItem >= 0 && (kDrag = kHit(pt)) >= 0) { kSet(kDrag, x); InvalidateRect(h, NULL, FALSE); return 0; }
        if ((mouseNote = noteAt(x, y)) >= 0) note(mouseNote, 1);
        return 0;
      }
      if (pageNo == 2) {
        if (PtInRect(&undoR, pt)) { uAll(); InvalidateRect(h, NULL, FALSE); return 0; }
        if (PtInRect(&aUndo1R, pt)) { setStatus(undoLast()); InvalidateRect(h, NULL, FALSE); return 0; }
        if (PtInRect(&aHoldR, pt)) { aHold = !aHold; if (!aHold) allOff(); setStatus(aHold ? "HOLD: a key rings until you press it again." : "HOLD off."); InvalidateRect(h, NULL, FALSE); return 0; }
        if (PtInRect(&aSaveR, pt)) { ReleaseCapture(); aSave(h); InvalidateRect(h, NULL, FALSE); return 0; }
        if (PtInRect(&aLoadR, pt)) { ReleaseCapture(); aLoad(h); InvalidateRect(h, NULL, FALSE); return 0; }
        if (aDown(pt)) { InvalidateRect(h, NULL, FALSE); return 0; }
        if ((mouseNote = noteAt(x, y)) >= 0) { aNote(mouseNote, 1); if (aHold) mouseNote = -1; InvalidateRect(h, NULL, FALSE); }
        return 0;
      }
      if (pageNo == 3) { spDown(pt, 0); InvalidateRect(h, NULL, FALSE); return 0; }
      if (((pageNo >= 4 && pageNo <= 7) || pageNo == 13)) { if (pageNo == 4 && PtInRect(&undoR, pt)) { uAll(); InvalidateRect(h, NULL, FALSE); return 0; } p3Down(pt, 0); InvalidateRect(h, NULL, FALSE); return 0; }
      for (i = 0; i < NB; i++) if (PtInRect(&btns[i].r, pt)) { btns[i].down = 1; mouseBtn = i; push(EV_KEY, (uint8_t)btns[i].key, 1, 0); InvalidateRect(h, &btns[i].r, FALSE); return 0; }
      if (PtInRect(&wheelR, pt)) { wheelDrag = 1; wheelY = y; return 0; }
      if (PtInRect(&chR, pt)) { allOff(); chan = (chan + 1) & 15; InvalidateRect(h, NULL, FALSE); return 0; }
      if (PtInRect(&octR, pt)) { allOff(); octave = octave >= 7 ? 1 : octave + 1; InvalidateRect(h, NULL, FALSE); return 0; }
      if ((mouseNote = noteAt(x, y)) >= 0) note(mouseNote, 1);
      return 0;
    }
    case WM_RBUTTONDOWN: {
      POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp); uEnd();
      if (pageNo == 3) { spDown(pt, 1); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 8) { pdDown(pt, 1); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 9) { xyDown(pt, 1); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 10) { isoDown(pt, 1, 0); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 11) { jDown(pt, 1); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 12) { mkDown(pt, 1, h); InvalidateRect(h, NULL, FALSE); return 0; }
      if (((pageNo >= 4 && pageNo <= 7) || pageNo == 13)) { p3Down(pt, 1); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo != 0) return 0;                                         /* CH and OCT are on PANEL only */
      if (PtInRect(&chR, pt)) { allOff(); chan = (chan + 15) & 15; InvalidateRect(h, NULL, FALSE); }
      if (PtInRect(&octR, pt)) { allOff(); octave = octave <= 1 ? 7 : octave - 1; InvalidateRect(h, NULL, FALSE); }
      return 0;
    }
    case WM_MOUSEMOVE:
      if (kDrag >= 0) { kSet(kDrag, (short)LOWORD(lp)); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 2 && (aDragKey >= 0 || cDrag)) { POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp); aMove(pt); InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo == 9) { POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp); if (xyMove(pt)) { InvalidateRect(h, NULL, FALSE); return 0; } }
      if (pageNo == 11) { POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp); if (jMove(pt)) { InvalidateRect(h, NULL, FALSE); return 0; } }
      if (((pageNo >= 4 && pageNo <= 7) || pageNo == 13)) { POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp); if (p3Move(pt)) { InvalidateRect(h, NULL, FALSE); return 0; } }
      if (pageNo == 3 && spDrag >= 0) { POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp); spMove(pt); InvalidateRect(h, NULL, FALSE); return 0; }
      if (wheelDrag) { int y = (short)HIWORD(lp), steps = (wheelY - y) / 6; if (steps) { wheelY -= steps * 6; push(EV_WHEEL, (uint8_t)(int8_t)steps, 0, 0); wheelAngle -= steps; InvalidateRect(h, &wheelR, FALSE); } }
      else if (mouseNote >= 0) { int n = noteAt((short)LOWORD(lp), (short)HIWORD(lp)); if (n != mouseNote) { keyPlay(mouseNote, 0); mouseNote = n; if (n >= 0) keyPlay(n, 1); } }
      return 0;
    case WM_LBUTTONUP: case WM_CAPTURECHANGED:
      if (mouseBtn >= 0) { btns[mouseBtn].down = 0; push(EV_KEY, (uint8_t)btns[mouseBtn].key, 0, 0); InvalidateRect(h, &btns[mouseBtn].r, FALSE); mouseBtn = -1; }
      if (mouseNote >= 0) { keyPlay(mouseNote, 0); mouseNote = -1; }
      if (m == WM_LBUTTONUP && pageNo == 2) { POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp); aUp(pt); InvalidateRect(h, NULL, FALSE); }
      if (m == WM_CAPTURECHANGED) { aDragKey = -1; cDrag = 0; }
      spUp(); if (((pageNo >= 4 && pageNo <= 7) || pageNo == 13)) { p3Up(); InvalidateRect(h, NULL, FALSE); }
      if (pageNo == 8) { pdUp(); InvalidateRect(h, NULL, FALSE); }
      if (pageNo == 9) { xyUp(); InvalidateRect(h, NULL, FALSE); }
      if (pageNo == 11) { jUp(); InvalidateRect(h, NULL, FALSE); }
      wheelDrag = 0; if (kDrag >= 0) { kDrag = -1; InvalidateRect(h, NULL, FALSE); } uEnd(); if (m == WM_LBUTTONUP) ReleaseCapture();
      return 0;
    case WM_MOUSEWHEEL: { static int rest = 0; int s = (short)HIWORD(wp); POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp); ScreenToClient(h, &pt);
      if ((s < 0) != (rest < 0)) rest = 0;                               /* a touchpad or a fine wheel sends less than one click at a time: add it up */
      rest += s; s = rest / WHEEL_DELTA; rest -= s * WHEEL_DELTA; uWheel = 1;
      wheel(h, pt, s); uWheel = 0; return 0; }
    case WM_KEYDOWN:
      if (pageNo == 8) { if (!(lp & 0x40000000) && pdKey(wp, 1, GetKeyState(VK_SHIFT) < 0)) InvalidateRect(h, NULL, FALSE); return 0; }
      if (pageNo >= 9 && pageNo != 11) return 0;
      if (pageNo == 0 && (wp == VK_UP || wp == VK_DOWN)) { int s = wp == VK_UP ? 1 : -1; push(EV_WHEEL, (uint8_t)(int8_t)s, 0, 0); wheelAngle -= s; InvalidateRect(h, &wheelR, FALSE); return 0; }
      if (wp == VK_OEM_COMMA || wp == VK_LEFT) { allOff(); if (octave > 1) octave--; InvalidateRect(h, NULL, FALSE); return 0; }
      if (wp == VK_OEM_PERIOD || wp == VK_RIGHT) { allOff(); if (octave < 7) octave++; InvalidateRect(h, NULL, FALSE); return 0; }
      if (!(lp & 0x40000000)) { int n = keyNote(wp); if (n >= 0) { keyPlay(n, 1); if (pageNo == 2) InvalidateRect(h, NULL, FALSE); } }
      return 0;
    case WM_KEYUP: { int n; if (pageNo == 8) { if (pdKey(wp, 0, 0)) InvalidateRect(h, NULL, FALSE); return 0; } n = keyNote(wp); if (n >= 0) keyPlay(n, 0); return 0; }
    case WM_DROPFILES: if (pageNo == 12) mkDrop((HDROP)wp); else isoDrop((HDROP)wp); InvalidateRect(h, NULL, FALSE); return 0;
    case WM_KILLFOCUS: allOff(); padsAllOff(); return 0;
    case WM_ACTIVATEAPP: if (wp) isoFocus(); return 0;   /* back from another program: ISOS reads its folder again */
    case WM_ENDSESSION: if (wp) closing(); return 0;                  /* Windows logs off or shuts down: no WM_DESTROY then */
    case WM_DESTROY: closing(); PostQuitMessage(0); return 0;
  }
  return DefWindowProcA(h, m, wp, lp);
}

int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show) {
  WNDCLASSA wc; MSG msg; RECT r, a; int x = CW_USEDEFAULT, y = CW_USEDEFAULT; (void)prev;
  InitializeCriticalSection(&cs); InitializeCriticalSection(&spCs); srand(GetTickCount()); qWake = CreateEventA(NULL, FALSE, FALSE, NULL);
  if (cmd && strstr(cmd, "--makeiso")) return mkCli(__argc - 1, __argv + 1);
  if (cmd && strstr(cmd, "--rawrelay")) rawRelay = 1;
  if (cmd && strstr(cmd, "--relay ")) { const char* p = strstr(cmd, "--relay ") + 8; int i = 0; while (*p && *p != ' ' && i < 63) relayHost[i++] = *p++; relayHost[i] = 0; }
  timeBeginPeriod(1);
  fSmall = CreateFontA(-13, 0, 0, 0, FW_BOLD, 0, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Tahoma");
  fBig = CreateFontA(-22, 0, 0, 0, FW_BOLD, 1, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Trebuchet MS");
  fUi = CreateFontA(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Tahoma");
  fUiB = CreateFontA(-12, 0, 0, 0, FW_BOLD, 0, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Tahoma");
  memset(&wc, 0, sizeof wc);
  wc.lpfnWndProc = proc; wc.hInstance = inst; wc.hCursor = LoadCursor(NULL, IDC_ARROW); wc.lpszClassName = "RosettaPC";
  wc.hIcon = LoadIcon(inst, MAKEINTRESOURCE(1));
  RegisterClassA(&wc);
  { WSADATA wd; WSAStartup(MAKEWORD(2, 0), &wd); }
  SetRect(&r, 0, 0, 1180, 760); AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE); OffsetRect(&r, -r.left, -r.top);
  if (SystemParametersInfoA(SPI_GETWORKAREA, 0, &a, 0) && (r.right > a.right - a.left || r.bottom > a.bottom - a.top)) {      /* a small screen: as much as it has, above the task bar */
    if (r.right > a.right - a.left) r.right = a.right - a.left;
    if (r.bottom > a.bottom - a.top) r.bottom = a.bottom - a.top;
    x = a.left + (a.right - a.left - r.right) / 2; y = a.top;
  }
  win = CreateWindowA("RosettaPC", "Rosetta PC " VERSION " - Akai S2000 over SCSI", WS_OVERLAPPEDWINDOW, x, y,
                      r.right - r.left, r.bottom - r.top, NULL, NULL, inst, NULL);
  { RECT q; if (x == (int)CW_USEDEFAULT && SystemParametersInfoA(SPI_GETWORKAREA, 0, &a, 0) && GetWindowRect(win, &q) && q.left < a.right && (q.right > a.right || q.bottom > a.bottom)) {      /* Windows may put it partly outside */
      int nx = q.right > a.right ? a.right - (q.right - q.left) : q.left, ny = q.bottom > a.bottom ? a.bottom - (q.bottom - q.top) : q.top;
      SetWindowPos(win, NULL, nx < a.left ? a.left : nx, ny < a.top ? a.top : ny, 0, 0, SWP_NOSIZE | SWP_NOZORDER); } }
  cbProg = CreateWindowA("COMBOBOX", "", WS_CHILD | WS_VSCROLL | CBS_DROPDOWNLIST, 24, 52, 340, 400, win, (HMENU)101, inst, NULL);
  cbKg = CreateWindowA("COMBOBOX", "", WS_CHILD | WS_VSCROLL | CBS_DROPDOWNLIST, 376, 52, 230, 400, win, (HMENU)102, inst, NULL);
  SendMessageA(cbProg, WM_SETFONT, (WPARAM)fUi, TRUE); SendMessageA(cbKg, WM_SETFONT, (WPARAM)fUi, TRUE);
  if (cmd && strstr(cmd, "--isopage")) { int i, k = 0; const char* f[64]; for (i = 1; i < __argc && k < 64; i++) if (!_stricmp(isoExt(__argv[i]), ".wav")) f[k++] = __argv[i]; showPage(12); if (k) mkAddFiles(f, k); }
  if (cmd && strstr(cmd, "--jupiter")) jJup = 1;
  if (cmd && (strstr(cmd, "--juno") || strstr(cmd, "--jupiter"))) showPage(11);
  if (cmd && strstr(cmd, "--knobs")) showPage(1);
  if (cmd && strstr(cmd, "--analog")) showPage(2);
  if (cmd && strstr(cmd, "--space")) showPage(3);
  if (cmd && strstr(cmd, "--mods")) showPage(4);
  if (cmd && strstr(cmd, "--303")) showPage(5);
  if (cmd && strstr(cmd, "--drums")) showPage(6);
  if (cmd && strstr(cmd, "--scope")) showPage(7);
  if (cmd && strstr(cmd, "--pads")) showPage(8);
  if (cmd && strstr(cmd, "--xy")) showPage(9);
  if (cmd && strstr(cmd, "--isos")) showPage(10);
  if (cmd && strstr(cmd, "--rack")) showPage(13);
  DragAcceptFiles(win, TRUE);
  ShowWindow(win, show); UpdateWindow(win);
  SetTimer(win, 1, 200, NULL); SetTimer(win, 2, 50, NULL);
  CreateThread(NULL, 0, spaceThread, NULL, 0, NULL); p3Init(); rkAutoLoad();
  CreateThread(NULL, 0, worker, NULL, 0, NULL);
  while (GetMessageA(&msg, NULL, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageA(&msg); }
  timeEndPeriod(1);
  return 0;
}
