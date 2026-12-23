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
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scsi_win.h"
#include "font5x8.h"

#define VERSION "0.1"
#define WM_FRESH (WM_APP + 1)

/* ---------- what the worker and the window share ---------- */
static CRITICAL_SECTION cs;
static struct { char text[32]; uint8_t cg[64], cur; int seen; } glass;
static Link link; static volatile int linked = 0; static volatile int osVer = 0; static volatile char osLetter = 0;
static char status[200] = "Looking for the S2000...";
static HWND win; static char relayHost[64];

enum { EV_MIDI = 1, EV_KEY, EV_WHEEL };
typedef struct { uint8_t t, a, b, c; } Ev;
static Ev q[512]; static volatile LONG qHead, qTail;
static HANDLE qWake;

static void push(uint8_t t, uint8_t a, uint8_t b, uint8_t c) {
  EnterCriticalSection(&cs);
  if (((qHead + 1) & 511) != qTail) { q[qHead].t = t; q[qHead].a = a; q[qHead].b = b; q[qHead].c = c; qHead = (qHead + 1) & 511; }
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

static int readGlass(void) {
  static uint8_t gen; static int first = 1; uint8_t in[36], cg[64]; int i, own;
  if (!page(0, in)) return 0;
  if (in[0] != 'R') { if (osVer != -1) { osVer = -1; setStatus("The S2000 answers, but it doesn't run Rosetta 0.36 or newer: keys and wheel only"); } return 1; }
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

static DWORD WINAPI worker(LPVOID unused) {
  DWORD last = 0; int bad = 0; (void)unused;
  for (;;) {
    Ev e;
    if (!linked) {
      int ok = relayHost[0] ? scsi_relay(&link, relayHost) : scsi_find(&link, logLine);
      if (ok) { uint8_t s[36]; char m[200];
        uint8_t z[36]; osVer = 0; if (page(0, z) && z[0] == 'R' && page(3, s)) { osVer = s[4] | s[5] << 8; osLetter = (char)s[6]; }
        if (readGlass()) {
          linked = 1;
          if (osVer > 0) sprintf(m, "S2000 %s, Rosetta %x.%02x%c", link.what, osVer >> 8, osVer & 0xFF, osLetter == 'C' ? 'C' : ' ');
          else sprintf(m, "S2000 %s", link.what);
          setStatus(m);
        } else { setStatus(relayHost[0] ? "The colour panel doesn't reach the S2000" : "No S2000 found: is it on, and on the SCSI cable?"); Sleep(3000); }
      } else { setStatus("No S2000 found: is it on, on the SCSI cable, and on a different ID from the PC's card?"); Sleep(3000); }
      continue;
    }
    WaitForSingleObject(qWake, 30);
    while (pop(&e)) {
      if (e.t == EV_MIDI) {
        uint8_t c[3] = {e.a, e.b, e.c}, o[5] = {0, 0, 0, 0, 0}; Ev n; int tries;
        if (peekEv(&n) && n.t == EV_MIDI && late(&n) == late(&e)) { pop(&n); o[0] = n.a; o[1] = n.b; o[2] = n.c; }
        for (tries = 0; used > 42 && tries < 20; tries++) { readGlass(); Sleep(2); }   /* a full mailbox drops without a word */
        for (tries = 0; tries < 6 && !remote(0x13, c, o); tries++) Sleep(1);
        used += 6;
      } else if (e.t == EV_KEY) {
        const uint8_t none[3] = {0, 0, 0}; uint8_t o[5] = {(uint8_t)((e.b ? 0x40 : 0xC0) | e.a), 0, 0, 0, 0};
        remote(0, none, o);
      } else if (e.t == EV_WHEEL) {
        const uint8_t none[3] = {0, 0, 0}; int n = (int8_t)e.a; Ev m;
        while (peekEv(&m) && m.t == EV_WHEEL && abs(n) < 60) { pop(&m); n += (int8_t)m.a; }
        { uint8_t o[5] = {0, 0, (uint8_t)(int8_t)n, 0, 0}; remote(0, none, o); }
      }
    }
    if (GetTickCount() - last >= 30) {
      last = GetTickCount();
      if (readGlass()) bad = 0;
      else if (++bad >= 10) { linked = 0; bad = 0; setStatus("Lost the S2000: looking again..."); }
    }
  }
  return 0;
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
static uint8_t heldNote[128];
static int mouseNote = -1, mouseBtn = -1, wheelDrag = 0, wheelY = 0, wheelAngle = 0;
static const COLORREF BG = RGB(0x14, 0x15, 0x16), PANEL = RGB(0xC9, 0xCC, 0xD0), INK = RGB(0x11, 0x11, 0x11),
                      LCDBG = RGB(0x0B, 0x09, 0x06), AMBER = RGB(0xFF, 0xB5, 0x47), DIM = RGB(0x2A, 0x20, 0x12), RED = RGB(0xE0, 0x30, 0x40);
static HFONT fSmall, fBig;

static void note(int n, int on) {
  if (n < 0 || n > 127) return;
  if (on && heldNote[n]) return;
  if (!on && !heldNote[n]) return;
  heldNote[n] = (uint8_t)on;
  push(EV_MIDI, (uint8_t)((on ? 0x90 : 0x80) | chan), (uint8_t)n, (uint8_t)(on ? vel : 0));
  InvalidateRect(win, &pianoR, FALSE);
}
static void allOff(void) { int n; for (n = 0; n < 128; n++) if (heldNote[n]) note(n, 0); }

static void layout(int w, int h) {
  int x, y, i, bw;
  lcdR.left = 24; lcdR.top = 20; lcdR.right = 24 + 16 * 42 + 24; lcdR.bottom = 20 + 2 * 60 + 30;
  wheelR.left = lcdR.right + 40; wheelR.top = 24; wheelR.right = wheelR.left + 140; wheelR.bottom = wheelR.top + 140;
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
}

static void fillR(HDC d, const RECT* r, COLORREF c) { HBRUSH b = CreateSolidBrush(c); FillRect(d, r, b); DeleteObject(b); }

static void drawLcd(HDC d) {
  int cell, y, x, dot = 6, gap = 1;
  char text[32]; uint8_t cg[64], cur; int seen;
  EnterCriticalSection(&cs); memcpy(text, glass.text, 32); memcpy(cg, glass.cg, 64); cur = glass.cur; seen = glass.seen; LeaveCriticalSection(&cs);
  fillR(d, &lcdR, LCDBG);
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
  fillR(d, &r, b->down ? RGB(0xF0, 0x93, 0x9F) : PANEL);
  FrameRect(d, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
  SetBkMode(d, TRANSPARENT); SetTextColor(d, red ? RED : INK); SelectObject(d, fSmall);
  if (b->name[0] == '\x1e') {                      /* the soft keys: a triangle */
    POINT p[3]; int cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2; HBRUSH k = CreateSolidBrush(INK), o;
    p[0].x = cx - 9; p[0].y = cy + 6; p[1].x = cx + 9; p[1].y = cy + 6; p[2].x = cx; p[2].y = cy - 7;
    o = (HBRUSH)SelectObject(d, k); SelectObject(d, GetStockObject(NULL_PEN)); Polygon(d, p, 3); SelectObject(d, o); DeleteObject(k);
  } else DrawTextA(d, b->name, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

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
  RECT r;
  for (i = 0; wi < PIANO_WHITES; i++) if (!isBlack(n + i)) {
    SetRect(&r, pianoR.left + wi * w, pianoR.top, pianoR.left + wi * w + w - 2, pianoR.bottom);
    fillR(d, &r, heldNote[n + i] ? RGB(0xF0, 0x93, 0x9F) : RGB(0xF4, 0xF4, 0xF2));
    if ((n + i) % 12 == 0) { char t[16]; sprintf(t, "C%d", (n + i) / 12 - 1); SetTextColor(d, RGB(0x60, 0x60, 0x60)); SetBkMode(d, TRANSPARENT);
      SelectObject(d, fSmall); r.top = r.bottom - 22; DrawTextA(d, t, -1, &r, DT_CENTER | DT_SINGLELINE); }
    wi++;
  }
  for (i = 0, wi = 0; wi < PIANO_WHITES; i++) {
    if (isBlack(n + i)) { SetRect(&r, pianoR.left + wi * w - w / 3, pianoR.top, pianoR.left + wi * w + w / 3, pianoR.top + h * 6 / 10);
      fillR(d, &r, heldNote[n + i] ? RED : RGB(0x1A, 0x1A, 0x1A)); }
    else wi++;
  }
}

static void drawWheel(HDC d) {
  int cx = (wheelR.left + wheelR.right) / 2, cy = (wheelR.top + wheelR.bottom) / 2, rr = (wheelR.right - wheelR.left) / 2 - 4, i;
  HBRUSH b = CreateSolidBrush(RGB(0x2B, 0x2D, 0x30)), o = (HBRUSH)SelectObject(d, b); HPEN p = CreatePen(PS_SOLID, 2, RGB(0x55, 0x58, 0x5C)), op = (HPEN)SelectObject(d, p);
  Ellipse(d, cx - rr, cy - rr, cx + rr, cy + rr);
  SelectObject(d, o); DeleteObject(b); SelectObject(d, op); DeleteObject(p);
  for (i = 0; i < 12; i++) {                       /* ridges that turn with it */
    double a = (wheelAngle * 6 + i * 30) * 3.14159265 / 180; RECT r; int x = cx + (int)(cos(a) * (rr - 10)), y = cy + (int)(sin(a) * (rr - 10));
    SetRect(&r, x - 3, y - 3, x + 3, y + 3); fillR(d, &r, i ? RGB(0x88, 0x8B, 0x90) : AMBER);
  }
  { RECT t = wheelR; t.left -= 30; t.right += 30; t.top = wheelR.bottom + 2; t.bottom = t.top + 16; SetTextColor(d, RGB(0x9A, 0xA0, 0xA5)); SetBkMode(d, TRANSPARENT); SelectObject(d, fSmall);
    DrawTextA(d, "DATA: mouse wheel or arrows", -1, &t, DT_CENTER | DT_SINGLELINE); }
}

static void paint(HDC out, int w, int h) {
  HDC d = CreateCompatibleDC(out); HBITMAP bm = CreateCompatibleBitmap(out, w, h), ob = (HBITMAP)SelectObject(d, bm); int i; RECT r; char s[220], t[40];
  SetRect(&r, 0, 0, w, h); fillR(d, &r, BG);
  drawLcd(d);
  for (i = 0; i < NB; i++) drawBtn(d, &btns[i]);
  drawWheel(d);
  fillR(d, &chR, PANEL); fillR(d, &octR, PANEL); SetTextColor(d, INK); SelectObject(d, fSmall);
  sprintf(t, "CH %d", chan + 1); DrawTextA(d, t, -1, &chR, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  sprintf(t, "OCT C%d  < >", octave - 1); DrawTextA(d, t, -1, &octR, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  drawPiano(d);
  EnterCriticalSection(&cs); strcpy(s, status); LeaveCriticalSection(&cs);
  SetRect(&r, 24, h - 30, w - 24, h - 6); SetTextColor(d, linked ? RGB(0x6C, 0xD0, 0x8A) : RGB(0xFF, 0xB5, 0x47)); SetBkMode(d, TRANSPARENT);
  DrawTextA(d, s, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  BitBlt(out, 0, 0, w, h, d, 0, 0, SRCCOPY);
  SelectObject(d, ob); DeleteObject(bm); DeleteDC(d);
}

/* computer keys -> notes, like a tracker: Z..M + S D G H J = lower octave, Q..U + 2 3 5 6 7 = the one above */
static int keyNote(WPARAM k) {
  static const char lo[] = "ZSXDCVGBHNJM", hi[] = "Q2W3ER5T6Y7UI9O0P";
  const char* p;
  if ((p = strchr(lo, (int)k)) && k) return pianoLow() + (int)(p - lo);
  if ((p = strchr(hi, (int)k)) && k) return pianoLow() + 12 + (int)(p - hi);
  return -1;
}

static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
  static int W = 1000, H = 640;
  switch (m) {
    case WM_SIZE: W = LOWORD(lp); H = HIWORD(lp); layout(W, H); InvalidateRect(h, NULL, FALSE); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: { PAINTSTRUCT ps; HDC d = BeginPaint(h, &ps); paint(d, W, H); EndPaint(h, &ps); return 0; }
    case WM_FRESH: InvalidateRect(h, NULL, FALSE); return 0;
    case WM_TIMER: InvalidateRect(h, &lcdR, FALSE); return 0;      /* the blinking cursor */
    case WM_LBUTTONDOWN: {
      int x = (short)LOWORD(lp), y = (short)HIWORD(lp), i; POINT pt; pt.x = x; pt.y = y; SetCapture(h);
      for (i = 0; i < NB; i++) if (PtInRect(&btns[i].r, pt)) { btns[i].down = 1; mouseBtn = i; push(EV_KEY, (uint8_t)btns[i].key, 1, 0); InvalidateRect(h, &btns[i].r, FALSE); return 0; }
      if (PtInRect(&wheelR, pt)) { wheelDrag = 1; wheelY = y; return 0; }
      if (PtInRect(&chR, pt)) { allOff(); chan = (chan + 1) & 15; InvalidateRect(h, NULL, FALSE); return 0; }
      if (PtInRect(&octR, pt)) { allOff(); octave = octave >= 7 ? 1 : octave + 1; InvalidateRect(h, NULL, FALSE); return 0; }
      if ((mouseNote = noteAt(x, y)) >= 0) note(mouseNote, 1);
      return 0;
    }
    case WM_RBUTTONDOWN: {
      POINT pt; pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp);
      if (PtInRect(&chR, pt)) { allOff(); chan = (chan + 15) & 15; InvalidateRect(h, NULL, FALSE); }
      if (PtInRect(&octR, pt)) { allOff(); octave = octave <= 1 ? 7 : octave - 1; InvalidateRect(h, NULL, FALSE); }
      return 0;
    }
    case WM_MOUSEMOVE:
      if (wheelDrag) { int y = (short)HIWORD(lp), steps = (wheelY - y) / 6; if (steps) { wheelY -= steps * 6; push(EV_WHEEL, (uint8_t)(int8_t)steps, 0, 0); wheelAngle -= steps; InvalidateRect(h, &wheelR, FALSE); } }
      else if (mouseNote >= 0) { int n = noteAt((short)LOWORD(lp), (short)HIWORD(lp)); if (n != mouseNote) { note(mouseNote, 0); mouseNote = n; if (n >= 0) note(n, 1); } }
      return 0;
    case WM_LBUTTONUP: case WM_CAPTURECHANGED:
      if (mouseBtn >= 0) { btns[mouseBtn].down = 0; push(EV_KEY, (uint8_t)btns[mouseBtn].key, 0, 0); InvalidateRect(h, &btns[mouseBtn].r, FALSE); mouseBtn = -1; }
      if (mouseNote >= 0) { note(mouseNote, 0); mouseNote = -1; }
      wheelDrag = 0; if (m == WM_LBUTTONUP) ReleaseCapture();
      return 0;
    case WM_MOUSEWHEEL: { int s = (short)HIWORD(wp) / WHEEL_DELTA; if (s) { push(EV_WHEEL, (uint8_t)(int8_t)s, 0, 0); wheelAngle -= s; InvalidateRect(h, &wheelR, FALSE); } return 0; }
    case WM_KEYDOWN:
      if (wp == VK_UP || wp == VK_DOWN) { int s = wp == VK_UP ? 1 : -1; push(EV_WHEEL, (uint8_t)(int8_t)s, 0, 0); wheelAngle -= s; InvalidateRect(h, &wheelR, FALSE); return 0; }
      if (wp == VK_OEM_COMMA || wp == VK_LEFT) { allOff(); if (octave > 1) octave--; InvalidateRect(h, NULL, FALSE); return 0; }
      if (wp == VK_OEM_PERIOD || wp == VK_RIGHT) { allOff(); if (octave < 7) octave++; InvalidateRect(h, NULL, FALSE); return 0; }
      if (!(lp & 0x40000000)) { int n = keyNote(wp); if (n >= 0) note(n, 1); }
      return 0;
    case WM_KEYUP: { int n = keyNote(wp); if (n >= 0) note(n, 0); return 0; }
    case WM_KILLFOCUS: allOff(); return 0;
    case WM_DESTROY: allOff(); Sleep(150); PostQuitMessage(0); return 0;
  }
  return DefWindowProcA(h, m, wp, lp);
}

int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show) {
  WNDCLASSA wc; MSG msg; RECT r; (void)prev;
  InitializeCriticalSection(&cs); qWake = CreateEventA(NULL, FALSE, FALSE, NULL);
  if (cmd && strstr(cmd, "--relay ")) { const char* p = strstr(cmd, "--relay ") + 8; int i = 0; while (*p && *p != ' ' && i < 63) relayHost[i++] = *p++; relayHost[i] = 0; }
  timeBeginPeriod(1);
  fSmall = CreateFontA(-13, 0, 0, 0, FW_BOLD, 0, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Tahoma");
  fBig = CreateFontA(-20, 0, 0, 0, FW_BOLD, 1, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Georgia");
  memset(&wc, 0, sizeof wc);
  wc.lpfnWndProc = proc; wc.hInstance = inst; wc.hCursor = LoadCursor(NULL, IDC_ARROW); wc.lpszClassName = "RosettaPC";
  wc.hIcon = LoadIcon(inst, MAKEINTRESOURCE(1));
  RegisterClassA(&wc);
  SetRect(&r, 0, 0, 1000, 640); AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
  win = CreateWindowA("RosettaPC", "Rosetta PC " VERSION " - Akai S2000 over SCSI", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                      r.right - r.left, r.bottom - r.top, NULL, NULL, inst, NULL);
  ShowWindow(win, show); UpdateWindow(win);
  SetTimer(win, 1, 200, NULL);
  CreateThread(NULL, 0, worker, NULL, 0, NULL);
  while (GetMessageA(&msg, NULL, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageA(&msg); }
  timeEndPeriod(1);
  return 0;
}
