/* Wi-Fi OUT: the part that runs on the ESP32-S3 (and here in the PC test, unchanged).
   Input: the bytes the S3's LCD_CAM captures, one per S2000 bit clock (P13 pin 18):
     bit 0 = LOUT (pin 19), bit 1 = ROUT (pin 20), bit 2 = I01WCK (pin 22), bit 3 = I23WCK (pin 23).
   PCM69A (datasheet): 18-bit words, two's complement, MSB first, shifted in on the bit clock, taken by the DAC on the
   FALLING edge of its word clock. 4 DACs share the data lines: I01 falls = DAC A (outs 1-2), I01 rises (= the inverted
   clock falls) = DAC B (outs 3-4), I23 falls = DAC C (outs 5-6), I23 rises = DAC D (outs 7-8).
   On each DAC, DL (its left = odd out) <- ROUT and DR (its right = even out) <- LOUT (IB-208P wiring).
   Which edge is which out is a guess until LISTEN runs on the real S2000: change WO_DAC_OUT if it shows otherwise. */
#ifndef WO_H
#define WO_H
#include <stdint.h>

#define WO_OUTS 8
enum { WO_A, WO_B, WO_C, WO_D };                       /* the 4 latch edges: I01 fall, I01 rise, I23 fall, I23 rise */
static const int WO_DAC_OUT[4] = {0, 2, 4, 6};         /* first out (0-based) of each DAC's pair */

typedef struct {
  uint32_t shL, shR;            /* the last 32 bits of LOUT / ROUT */
  int prev, primed;             /* the word clocks' last state */
  uint32_t n;                   /* bit clocks seen */
  uint32_t at[4];               /* bit clock count at each edge's last latch */
  int seenA;
  int fr, frCh;                 /* bit clocks between two I01 falls (one sample period), how often it changed */
  int off[4];                   /* each edge's place after the I01 fall, in bit clocks */
  int got; int32_t cur[WO_OUTS];
  uint32_t frames, bad;         /* frames out, frames with a word missing or twice */
  int same, locked, missRun;    /* locked = the layout was the same for 16 sample periods: from then on an edge off its place is a glitch */
  uint32_t glitches;            /* edges thrown away because they were not where the clock said */
  int32_t peak[WO_OUTS];        /* LISTEN meters (abs, 18-bit), the caller clears them */
} WoDec;

typedef void (*WoFrameFn)(void* u, const int32_t s[WO_OUTS]);   /* 8 samples, 18-bit signed */

void wo_dec_init(WoDec* d);
void wo_dec_feed(WoDec* d, const uint8_t* b, int n, WoFrameFn fn, void* u);
/* LISTEN: what P13 carries, in plain words. bclk_hz = bit clocks a second as the S3 counts them (DMA bytes / time). */
int wo_listen(const WoDec* d, double bclk_hz, char* out, int room);

/* ---- the packet: every one says what it carries ---- */
#define WO_PORT 47800
#define WO_MAGIC "RWO1"
typedef struct {
  char magic[4];                /* "RWO1" */
  uint8_t ver, bits, nch, flags;/* 1, 24 or 16, channels in this packet, bit 0 = decode trouble right now */
  uint16_t mask, frames;        /* which outs have sound (bit 0 = out 1) and are in the packet; frames in it */
  uint32_t rate, seq, first;    /* sample rate, packet counter (gaps = lost), the first frame's number */
} WoHdr;                        /* 24 bytes, then frames x nch samples (only the outs in mask, out 1 first), little endian */
#define WO_FRAMES 48            /* 1.09 ms a packet: 24 + 48 x 8 x 3 = 1176 bytes, under one Wi-Fi frame */

int wo_pack(uint8_t* buf, uint32_t seq, uint32_t first, uint32_t rate, int bits, uint16_t mask, int flags,
            const int32_t (*s)[WO_OUTS], int frames);
int wo_unpack(const uint8_t* buf, int len, WoHdr* h, int32_t (*s)[WO_OUTS]);   /* frames, or -1 = not ours */
#endif
