/* Wi-Fi OUT, step 1: the whole path on one PC, in real time.
     fake S2000  -> the P13 bit stream as the ESP32-S3's LCD_CAM would capture it (one byte per bit clock), 8 test tones
     "ESP"       -> wo.c decodes it, LISTEN reports, packets with a header that says what they carry
     fake Wi-Fi  -> drops and delays packets (--loss %, --jitter ms), then real UDP on 127.0.0.1
     receiver    -> jitter buffer (--latency ms), 8 WAVs, and a check that every sample that arrived is EXACTLY what was sent.
   Build: sh build.sh. Run: wosim [--fr 128] [--order std|even] [--pad zero|sign] [--secs 10] [--loss 1] [--jitter 8]
                                 [--latency 30] [--bits 24|16] [--glitch 0] [--wav DIR] */
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "wo.h"

static int FR = 128, PADSIGN = 0, SECS = 10, BITS = 24, LAT = 30, GLITCH = 0; static double LOSS = 1, JIT = 8;
static int E[4];                                   /* edge places in the sample period, 1..FR (A, B, C, D) */
static const double RATE = 44100;
static int N; static int32_t (*gen)[WO_OUTS], (*rx)[WO_OUTS]; static uint8_t* rxOk;   /* 1 on time, 2 late */
static volatile LONG done = 0;
static const char* WAVDIR = NULL;

static int64_t us(void) { static LARGE_INTEGER f; LARGE_INTEGER c; if (!f.QuadPart) QueryPerformanceFrequency(&f); QueryPerformanceCounter(&c); return (int64_t)(c.QuadPart * 1000000.0 / f.QuadPart); }
static uint32_t rs = 12345; static double rnd(void) { rs = rs * 1664525u + 1013904223u; return (rs >> 8) / 16777216.0; }

/* ---- the fake S2000: 8 tones. out 6 at full scale (LISTEN should say CLIP), out 7 starts at 3 s, out 8 silent ---- */
static void makeTones(void) {
  int i, k;
  for (i = 0; i < N; i++) for (k = 0; k < WO_OUTS; k++) {
    double a = k == 5 ? 131071 : 65535, f = 220 + 110 * k, v = a * sin(2 * M_PI * f * i / RATE);
    if (k == 7 || (k == 6 && i < 3 * RATE)) v = 0;
    gen[i][k] = (int32_t)lrint(v); if (gen[i][k] > 131071) gen[i][k] = 131071; if (gen[i][k] < -131072) gen[i][k] = -131072;
  }
}
static int32_t word(int f, int k, int lr) { int o = WO_DAC_OUT[k] + lr; return f < 0 || f >= N ? 0 : gen[f][o]; }   /* lr 0 = DL (odd out) */
static int64_t lastEdge(int64_t t, int k) { int64_t f = (t - E[k]) >= 0 ? (t - E[k]) / FR : -(((E[k] - t) + FR - 1) / FR); return f * FR + E[k]; }
static uint8_t p13(int64_t t) {                    /* the 4 lines at bit clock t */
  int k, best = -1; int64_t bd = 1 << 30, bf = 0; uint8_t x = 0;
  if (lastEdge(t, WO_A) < lastEdge(t, WO_B)) x |= 4;    /* I01 high since it rose */
  if (lastEdge(t, WO_C) < lastEdge(t, WO_D)) x |= 8;
  for (k = 0; k < 4; k++) { int64_t T = lastEdge(t, k) + FR, d = T - t; if (d < bd) { bd = d; best = k; bf = (T - E[k]) / FR; } }   /* the next edge after t */
  { int32_t wl = word((int)bf, best, 0), wr = word((int)bf, best, 1); int j = 18 - (int)bd;
    if (j >= 0) { x |= (uint8_t)(((uint32_t)wr >> (17 - j)) & 1); x |= (uint8_t)((((uint32_t)wl >> (17 - j)) & 1) << 1); }   /* LOUT -> DR, ROUT -> DL */
    else if (PADSIGN) { x |= (uint8_t)(wr < 0); x |= (uint8_t)((wl < 0) << 1); } }
  return x;
}

/* ---- the "ESP": decode, LISTEN, mask, packets, then the fake Wi-Fi ---- */
static int32_t dec[WO_FRAMES][WO_OUTS]; static int nDec = 0; static uint32_t decTotal = 0;
typedef struct { int64_t due; int len; uint8_t b[1400]; } Q; static Q q[256]; static int nq = 0;
static SOCKET tx; static struct sockaddr_in to; static uint32_t seq = 0, sent = 0, dropped = 0; static int64_t txBytes = 0;
static int lastSound[WO_OUTS] = {-1, -1, -1, -1, -1, -1, -1, -1}; static uint32_t badMark = 0; static WoDec D;
static void onFrame(void* u, const int32_t s[WO_OUTS]) {
  int k; (void)u;
  memcpy(dec[nDec], s, sizeof dec[0]);
  for (k = 0; k < WO_OUTS; k++) if (s[k] > 2 || s[k] < -2) lastSound[k] = (int)decTotal + nDec;
  if (++nDec == WO_FRAMES) {
    uint16_t mask = 0; int len; Q* p;
    for (k = 0; k < WO_OUTS; k++) if (lastSound[k] >= 0 && (int)(decTotal + WO_FRAMES) - lastSound[k] < (int)RATE) mask |= (uint16_t)(1 << k);   /* sound in the last second */
    if (nq < 256) { p = &q[nq]; len = wo_pack(p->b, seq++, decTotal, (uint32_t)RATE, BITS, mask, D.bad != badMark, (const int32_t (*)[WO_OUTS])dec, WO_FRAMES);
      badMark = D.bad; sent++;
      if (rnd() * 100 < LOSS) dropped++; else { p->len = len; p->due = us() + (int64_t)(rnd() * JIT * 1000); nq++; } }
    decTotal += WO_FRAMES; nDec = 0;
  }
}
static void flushQ(int64_t now) {
  int i = 0;
  while (i < nq) if (q[i].due <= now) { sendto(tx, (const char*)q[i].b, q[i].len, 0, (struct sockaddr*)&to, sizeof to); txBytes += q[i].len; q[i] = q[--nq]; } else i++;
}
static DWORD WINAPI espThread(LPVOID u) {
  static uint8_t buf[1 << 16]; int64_t t0 = us(), bit = 0, end = (int64_t)N * FR, lastListen = t0, bitsAtListen = 0; (void)u;
  wo_dec_init(&D);
  while (bit < end) {
    int64_t now = us(), want = (int64_t)((now - t0) * RATE / 1e6) * FR; if (want > end) want = end;
    while (bit < want) { int n = 0; while (n < (int)sizeof buf && bit < want) { buf[n] = p13(bit); if (GLITCH && rnd() < GLITCH / (RATE * FR)) buf[n] ^= 4; n++; bit++; } wo_dec_feed(&D, buf, n, onFrame, NULL); }
    flushQ(now);
    if (now - lastListen >= 2000000) { char t[1200]; double hz = (bit - bitsAtListen) * 1e6 / (now - lastListen); wo_listen(&D, hz, t, sizeof t); printf("[ESP %4.1f s] %s", (now - t0) / 1e6, t); fflush(stdout); memset(D.peak, 0, sizeof D.peak); lastListen = now; bitsAtListen = bit; }
    Sleep(1);
  }
  { int64_t s = us(); while (nq && us() - s < 500000) { flushQ(us()); Sleep(1); } }
  printf("[ESP] sent %u packets (%u lost on the fake Wi-Fi), %.2f Mbit/s on the air, %u frames decoded, %u bad, %u glitches thrown away\n", sent, dropped, txBytes * 8.0 / SECS / 1e6, D.frames, D.bad, D.glitches);
  InterlockedExchange(&done, 1); return 0;
}

/* ---- the PC receiver ---- */
static uint32_t maskSeq = 0, rxPk = 0, rxLate = 0, rxBadPk = 0, maxSeq = 0; static uint16_t rxMask = 0xFFFF;
static DWORD WINAPI rxThread(LPVOID u) {
  SOCKET s = *(SOCKET*)u; static uint8_t b[2048]; static int32_t fr[512][WO_OUTS]; int64_t play0 = 0; WoHdr h;
  for (;;) {
    int n = recv(s, (char*)b, sizeof b, 0), f, i; int64_t now = us();
    if (n <= 0) { if (done) break; continue; }
    if ((f = wo_unpack(b, n, &h, fr)) < 0) { rxBadPk++; continue; }
    rxPk++; if (h.seq > maxSeq) maxSeq = h.seq;
    if (!play0) play0 = now + LAT * 1000 - (int64_t)(h.first * 1e6 / h.rate);
    if (h.seq >= maskSeq) maskSeq = h.seq; else goto frames;
    if (h.mask != rxMask) { int k; printf("[PC] gets %u Hz %d-bit, %d outs:", h.rate, h.bits, h.nch); for (k = 0; k < WO_OUTS; k++) if (h.mask >> k & 1) printf(" %d", k + 1); printf("%s\n", h.flags & 1 ? "  (the ESP says: decode trouble)" : ""); rxMask = h.mask; }
  frames:
    for (i = 0; i < f; i++) { uint32_t at = h.first + (uint32_t)i; int late; if (at >= (uint32_t)N) continue;
      late = now > play0 + (int64_t)(at * 1e6 / h.rate); memcpy(rx[at], fr[i], sizeof fr[0]); rxOk[at] = late ? 2 : 1; }
    if (now > play0 + (int64_t)(h.first * 1e6 / h.rate)) rxLate++;
  }
  return 0;
}

static void wav(const char* path, int k) {
  FILE* o = fopen(path, "wb"); int i; uint32_t n = (uint32_t)N * 3, v;
  if (!o) return;
  fwrite("RIFF", 1, 4, o); v = 36 + n; fwrite(&v, 4, 1, o); fwrite("WAVEfmt ", 1, 8, o); v = 16; fwrite(&v, 4, 1, o);
  { uint16_t a = 1, c = 1, ba = 3, bp = 24; uint32_t sr = 44100, br = 44100 * 3; fwrite(&a, 2, 1, o); fwrite(&c, 2, 1, o); fwrite(&sr, 4, 1, o); fwrite(&br, 4, 1, o); fwrite(&ba, 2, 1, o); fwrite(&bp, 2, 1, o); }
  fwrite("data", 1, 4, o); fwrite(&n, 4, 1, o);
  for (i = 0; i < N; i++) { int32_t s = rxOk[i] == 1 ? rx[i][k] * 64 : 0; uint8_t t[3] = {(uint8_t)s, (uint8_t)(s >> 8), (uint8_t)(s >> 16)}; fwrite(t, 1, 3, o); }
  fclose(o);
}

int main(int argc, char** argv) {
  int i, k; WSADATA w; SOCKET rxs; struct sockaddr_in a; DWORD tmo = 50; HANDLE th[2]; const char* order = "std";
  for (i = 1; i + 1 < argc; i += 2) {
    if (!strcmp(argv[i], "--fr")) FR = atoi(argv[i + 1]); else if (!strcmp(argv[i], "--pad")) PADSIGN = !strcmp(argv[i + 1], "sign");
    else if (!strcmp(argv[i], "--secs")) SECS = atoi(argv[i + 1]); else if (!strcmp(argv[i], "--loss")) LOSS = atof(argv[i + 1]);
    else if (!strcmp(argv[i], "--jitter")) JIT = atof(argv[i + 1]); else if (!strcmp(argv[i], "--latency")) LAT = atoi(argv[i + 1]);
    else if (!strcmp(argv[i], "--bits")) BITS = atoi(argv[i + 1]); else if (!strcmp(argv[i], "--glitch")) GLITCH = atoi(argv[i + 1]);
    else if (!strcmp(argv[i], "--order")) order = argv[i + 1]; else if (!strcmp(argv[i], "--wav")) WAVDIR = argv[i + 1];
  }
  if (!strcmp(order, "even")) { E[WO_A] = FR / 8; E[WO_C] = 3 * FR / 8; E[WO_B] = 5 * FR / 8; E[WO_D] = 7 * FR / 8; }
  else { E[WO_A] = FR / 4; E[WO_C] = FR / 2; E[WO_B] = 3 * FR / 4; E[WO_D] = FR; }
  printf("=== fake S2000: %d bit clocks a sample (%.3f MHz), order %s, pad %s | fake Wi-Fi: %.1f%% loss, 0-%.0f ms jitter | PC buffer %d ms, %d-bit\n",
         FR, FR * RATE / 1e6, order, PADSIGN ? "sign" : "zero", LOSS, JIT, LAT, BITS);
  N = (int)(SECS * RATE);
  gen = calloc((size_t)N, sizeof *gen); rx = calloc((size_t)N, sizeof *rx); rxOk = calloc((size_t)N, 1);
  makeTones();
  timeBeginPeriod(1); WSAStartup(MAKEWORD(2, 2), &w);
  rxs = socket(AF_INET, SOCK_DGRAM, 0); memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons(WO_PORT); a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  if (bind(rxs, (struct sockaddr*)&a, sizeof a)) { printf("port %d busy\n", WO_PORT); return 1; }
  setsockopt(rxs, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tmo, sizeof tmo);
  { int big = 1 << 20; setsockopt(rxs, SOL_SOCKET, SO_RCVBUF, (const char*)&big, sizeof big); }
  tx = socket(AF_INET, SOCK_DGRAM, 0); to = a;
  th[1] = CreateThread(NULL, 0, rxThread, &rxs, 0, NULL); th[0] = CreateThread(NULL, 0, espThread, NULL, 0, NULL);
  WaitForMultipleObjects(2, th, TRUE, INFINITE);
  { long ok = 0, late = 0, miss = 0, wrong = 0, firstWrong = -1;
    for (i = 0; i < N - WO_FRAMES; i++) {
      if (!rxOk[i]) { miss++; continue; }
      if (rxOk[i] == 2) late++; else ok++;
      for (k = 0; k < WO_OUTS; k++) { int32_t want = BITS == 16 ? gen[i][k] / 4 * 4 : gen[i][k];
        if (rx[i][k] != want) { wrong++; if (firstWrong < 0) firstWrong = i; } }
    }
    printf("[PC] %u packets in, %u not ours. Frames: %ld on time, %ld late (after their play time), %ld never came (%.2f%%)\n", rxPk, rxBadPk, ok, late, miss, miss * 100.0 / N);
    printf("[CHECK] %s: %ld wrong samples in the frames that arrived", wrong ? "FAIL" : "PASS", wrong); if (wrong) printf(" (first at frame %ld)", firstWrong); printf("\n");
  }
  if (WAVDIR) { char p[512]; CreateDirectoryA(WAVDIR, NULL); for (k = 0; k < WO_OUTS; k++) { sprintf(p, "%s\\out_%d.wav", WAVDIR, k + 1); wav(p, k); } printf("[PC] 8 WAVs in %s (a dropout = silence)\n", WAVDIR); }
  return 0;
}
