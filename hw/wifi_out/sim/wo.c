/* Wi-Fi OUT: decode P13 + LISTEN + packets. Plain C, no OS calls: the same file builds for the ESP32-S3. See wo.h. */
#include "wo.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

void wo_dec_init(WoDec* d) { memset(d, 0, sizeof *d); }

static int32_t sx18(uint32_t v) { v &= 0x3FFFF; return (v & 0x20000) ? (int32_t)v - 0x40000 : (int32_t)v; }

static void latch(WoDec* d, int k, WoFrameFn fn, void* u) {
  int o = WO_DAC_OUT[k];
  int32_t l = sx18(d->shR), r = sx18(d->shL);                 /* DL <- ROUT, DR <- LOUT */
  if (k == WO_A) { if (d->got) d->bad++; d->got = 0; }        /* a frame always starts at the I01 fall, wherever the capture began */
  else if (!d->seenA) return;                                  /* before the first I01 fall: a part frame, skip it */
  if (d->got & (1 << k)) { d->bad++; d->got = 0; return; }    /* a word twice before the frame was full */
  d->cur[o] = l; d->cur[o + 1] = r; d->got |= 1 << k;
  if ((l < 0 ? -l : l) > d->peak[o]) d->peak[o] = l < 0 ? -l : l;
  if ((r < 0 ? -r : r) > d->peak[o + 1]) d->peak[o + 1] = r < 0 ? -r : r;
  if (k == WO_A) {
    if (d->seenA) { int f = (int)(d->n - d->at[WO_A]); if (f != d->fr) { if (d->fr) d->frCh++; d->fr = f; d->same = 0; } else if (!d->locked && ++d->same >= 16) d->locked = 1; }
    d->seenA = 1;
  } else if (d->seenA) d->off[k] = (int)(d->n - d->at[WO_A]);
  d->at[k] = d->n;
  if (d->got == 15) { d->got = 0; d->frames++; if (fn) fn(u, d->cur); }
}

void wo_dec_feed(WoDec* d, const uint8_t* b, int n, WoFrameFn fn, void* u) {
  int i;
  for (i = 0; i < n; i++) {
    int x = b[i], w = x & 12;
    if (d->primed) {                                           /* an edge at this bit clock: the word is the bits before it */
      int fell = d->prev & ~w, rose = ~d->prev & w, real[4], k;
      real[WO_A] = fell & 4; real[WO_B] = rose & 4; real[WO_C] = fell & 8; real[WO_D] = rose & 8;
      if (!d->locked) { for (k = 0; k < 4; k++) if (real[k]) latch(d, k, fn, u); }   /* learning: follow the word clocks */
      else {                                                   /* locked: a flywheel on the bit clock count, the word clocks only check it */
        int pos = (int)(d->n - d->at[WO_A]);
        for (k = 0; k < 4; k++) {
          int due = k == WO_A ? pos == d->fr : pos == d->off[k];
          if (due) { if (real[k]) d->missRun = 0; else if (++d->missRun > 64) { d->locked = 0; d->same = 0; d->fr = 0; d->got = 0; break; } latch(d, k, fn, u); }
          else if (real[k]) d->glitches++;
        }
      }
    }
    d->prev = w; d->primed = 1;
    d->shL = d->shL << 1 | (x & 1); d->shR = d->shR << 1 | (x >> 1 & 1); d->n++;
  }
}

int wo_listen(const WoDec* d, double hz, char* o, int room) {
  int k, n = 0; double fs = d->fr ? hz / d->fr : 0;
  static const char* EN[4] = {"I01 falls (DAC A)", "I01 rises (DAC B)", "I23 falls (DAC C)", "I23 rises (DAC D)"};
#define P(...) do { if (n < room) n += snprintf(o + n, (size_t)(room - n), __VA_ARGS__); } while (0)
  P("LISTEN  bit clock %.3f MHz, %d bit clocks a sample, sample rate %.1f Hz\n", hz / 1e6, d->fr, fs);
  for (k = 0; k < 4; k++) P("  %-18s at bit clock %3d -> outs %d-%d\n", EN[k], k == WO_A ? 0 : d->off[k], WO_DAC_OUT[k] + 1, WO_DAC_OUT[k] + 2);
  P("  outs:");
  for (k = 0; k < WO_OUTS; k++) { double db = d->peak[k] ? 20 * log10(d->peak[k] / 131071.0) : -120; P(" %d:%s", k + 1, d->peak[k] > 2 ? (d->peak[k] >= 130000 ? "CLIP" : "sound") : "silent"); if (d->peak[k] > 2) P("(%.0fdB)", db); }
  P("\n");
  if (!d->fr) P("  NO FRAMES: no word clock edges seen. Check pins 22/23, GND, and pin 16 (OPDETN) to GND.\n");
  else {
    if (hz < 1e6 || hz > 20e6) P("  WARNING: the bit clock is outside 1..20 MHz: pin 18 or the dividers?\n");
    if (fs < 20000 || fs > 50000) P("  WARNING: %.0f Hz is no sample rate the S2000 uses: a word clock pin is wrong?\n", fs);
    if (d->fr < 4 * 18) P("  WARNING: %d bit clocks a sample is too few for 4 words of 18 bits.\n", d->fr);
    if (d->frames && d->bad * 1000 > d->frames) P("  WARNING: %u of %u frames had a word missing or twice (noisy clock?).\n", d->bad, d->frames + d->bad);
    if (d->frCh > 2) P("  WARNING: the sample period changed %d times: the bit clock is not steady.\n", d->frCh);
    if (d->glitches) P("  NOTE: %u word clock glitches thrown away (edges off their place).\n", d->glitches);
    P("  decode: %s\n", d->locked ? "LOCKED on this layout" : "learning the layout...");
  }
#undef P
  return n;
}

int wo_pack(uint8_t* buf, uint32_t seq, uint32_t first, uint32_t rate, int bits, uint16_t mask, int flags,
            const int32_t (*s)[WO_OUTS], int frames) {
  WoHdr h; int f, c, n = 0; uint8_t* p = buf + sizeof h;
  memcpy(h.magic, WO_MAGIC, 4); h.ver = 1; h.bits = (uint8_t)bits; h.flags = (uint8_t)flags; h.mask = mask; h.frames = (uint16_t)frames;
  for (c = 0; c < WO_OUTS; c++) if (mask >> c & 1) n++;
  h.nch = (uint8_t)n; h.rate = rate; h.seq = seq; h.first = first;
  memcpy(buf, &h, sizeof h);
  for (f = 0; f < frames; f++) for (c = 0; c < WO_OUTS; c++) if (mask >> c & 1) {
    if (bits == 24) { int32_t v = s[f][c] * 64; *p++ = (uint8_t)v; *p++ = (uint8_t)(v >> 8); *p++ = (uint8_t)(v >> 16); }   /* 18 bits at the top of 24 */
    else { int32_t v = s[f][c] / 4; *p++ = (uint8_t)v; *p++ = (uint8_t)(v >> 8); }
  }
  return (int)(p - buf);
}

int wo_unpack(const uint8_t* buf, int len, WoHdr* h, int32_t (*s)[WO_OUTS]) {
  int f, c, bpS; const uint8_t* p = buf + sizeof *h;
  if (len < (int)sizeof *h) return -1;
  memcpy(h, buf, sizeof *h);
  if (memcmp(h->magic, WO_MAGIC, 4) || h->ver != 1 || (h->bits != 24 && h->bits != 16) || h->frames > 512) return -1;
  bpS = h->bits / 8;
  if (len != (int)sizeof *h + h->frames * h->nch * bpS) return -1;
  for (f = 0; f < h->frames; f++) for (c = 0; c < WO_OUTS; c++) {
    if (!(h->mask >> c & 1)) { s[f][c] = 0; continue; }
    if (bpS == 3) { int32_t v = (int32_t)((uint32_t)p[0] << 8 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 24) >> 8; s[f][c] = v / 64; p += 3; }
    else { int32_t v = (int16_t)(p[0] | p[1] << 8); s[f][c] = v * 4; p += 2; }
  }
  return h->frames;
}
