/* Rosetta PC: SCSI from Linux. The kernel's generic SCSI driver (/dev/sg*, SG_IO): any card Linux knows, a sampler
   needs no driver of its own. Needs read+write on /dev/sgN (root, or the group that owns it: "disk" on most systems).
   And the same RELAY as on Windows, for development. */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <scsi/sg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include "scsi_pc.h"

static int sgFd = -1, sgNo = -1;

static int sgOpen(int n) {
  char p[32];
  if (sgNo == n && sgFd >= 0) return sgFd;
  if (sgFd >= 0) close(sgFd);
  snprintf(p, sizeof p, "/dev/sg%d", n);
  sgFd = open(p, O_RDWR | O_NONBLOCK); sgNo = sgFd >= 0 ? n : -1;
  return sgFd;
}

static int sgCmd(Link* l, const uint8_t* cdb, int cdblen, const uint8_t* out, int outlen, uint8_t* in, int inlen, int* got) {
  sg_io_hdr_t h; uint8_t sense[32]; uint8_t c[16]; int fd = sgOpen(l->port);
  if (fd < 0 || cdblen > 16) return -1;
  memcpy(c, cdb, cdblen); memset(&h, 0, sizeof h);
  h.interface_id = 'S'; h.cmd_len = (unsigned char)cdblen; h.cmdp = c; h.mx_sb_len = sizeof sense; h.sbp = sense; h.timeout = 3000;
  if (out) { h.dxfer_direction = outlen ? SG_DXFER_TO_DEV : SG_DXFER_NONE; h.dxferp = (void*)out; h.dxfer_len = (unsigned)outlen; }
  else { h.dxfer_direction = inlen ? SG_DXFER_FROM_DEV : SG_DXFER_NONE; h.dxferp = in; h.dxfer_len = (unsigned)inlen; }
  if (ioctl(fd, SG_IO, &h) < 0) return -2;
  if (got) *got = out ? 0 : inlen - h.resid;
  if (h.host_status || h.driver_status & 0x0F) return -2;   /* the card lost it: no answer, a reset, a timeout */
  return h.status ? 1 : 0;
}

/* ---------- RELAY ---------- */
static int unhexLine(const char* p, uint8_t* to, int room) {
  int n = 0, half = -1;
  for (; *p && *p != '\n'; p++) {
    int v = *p >= '0' && *p <= '9' ? *p - '0' : (*p | 32) >= 'a' && (*p | 32) <= 'f' ? (*p | 32) - 'a' + 10 : -1;
    if (v < 0) continue;
    if (half < 0) half = v; else { if (n < room) to[n] = (uint8_t)(half << 4 | v); n++; half = -1; }
  }
  return n;
}
static int relayCmd(Link* l, const uint8_t* cdb, int cdblen, const uint8_t* out, int outlen, uint8_t* in, int inlen, int* got) {
  static char req[2600], ans[8192]; struct addrinfo hint, *ai = NULL; int s, i, n = 0, k, st = -1; char* p; struct timeval t = {3, 0};
  p = req + sprintf(req, "GET /akai?id=%d&cdb=", l->target);
  for (i = 0; i < cdblen; i++) p += sprintf(p, "%02X", cdb[i]);
  if (out && outlen) { p += sprintf(p, "&out="); for (i = 0; i < outlen && i < 1024; i++) p += sprintf(p, "%02X", out[i]); }
  sprintf(p, " HTTP/1.0\r\nHost: %s\r\nConnection: close\r\n\r\n", l->host);
  memset(&hint, 0, sizeof hint); hint.ai_family = AF_INET; hint.ai_socktype = SOCK_STREAM;
  if (getaddrinfo(l->host, "80", &hint, &ai) || !ai) return -1;
  s = socket(AF_INET, SOCK_STREAM, 0); if (s < 0) { freeaddrinfo(ai); return -1; }
  setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t);
  if (connect(s, ai->ai_addr, ai->ai_addrlen) || send(s, req, strlen(req), MSG_NOSIGNAL) <= 0) { close(s); freeaddrinfo(ai); return -2; }
  freeaddrinfo(ai);
  while (n < (int)sizeof ans - 1 && (k = (int)recv(s, ans + n, sizeof ans - 1 - n, 0)) > 0) n += k;
  close(s); ans[n] = 0;
  p = strstr(ans, "\r\n\r\n"); if (!p) return -2; p += 4;
  if (strncmp(p, "ok\n", 3)) return -3;
  { char* q = strstr(p, "status "); if (q) st = atoi(q + 7); }
  { char* q = strstr(p, "bytes "); if (!q) return -3; q = strchr(q, '\n'); if (!q) return -3;
    k = unhexLine(q + 1, in ? in : (uint8_t*)req, in ? inlen : 0); if (got) *got = k; }
  return st ? 1 : 0;
}

int scsi_cmd(Link* l, const uint8_t* cdb, int cdblen, const uint8_t* out, int outlen, uint8_t* in, int inlen, int* got) {
  if (got) *got = 0;
  if (l->kind == TR_SPTI) return sgCmd(l, cdb, cdblen, out, outlen, in, inlen, got);
  if (l->kind == TR_RELAY) return relayCmd(l, cdb, cdblen, out, outlen, in, inlen, got);
  return -1;
}

int scsi_find(Link* l, void (*log)(const char*)) {
  static const uint8_t inq[6] = {0x12, 0, 0, 0, 36, 0}; uint8_t q[36]; char m[160]; int n, got, denied = 0, seen = 0;
  for (n = 0; n < 32; n++) {
    char p[32]; snprintf(p, sizeof p, "/dev/sg%d", n);
    if (access(p, F_OK)) continue;
    seen++;
    if (sgOpen(n) < 0) { if (errno == EACCES || errno == EPERM) denied++; continue; }
    l->kind = TR_SPTI; l->port = n; l->path = 0; l->target = 0;
    memset(q, 0, sizeof q); got = 0;
    if (!scsi_cmd(l, inq, 6, NULL, 0, q, 36, &got) && got >= 16 && !memcmp(q + 8, "AKAI", 4)) {
      snprintf(m, sizeof m, "found %.28s on %s", (const char*)q + 8, p); log(m);
      snprintf(l->what, sizeof l->what, "%s (Linux)", p); return 1;
    }
  }
  if (denied) { snprintf(m, sizeof m, "%d SCSI device(s) I may not open: run as root, or add yourself to their group (ls -l /dev/sg*)", denied); log(m); }
  else if (!seen) log("no /dev/sg* at all: load the sg driver (sudo modprobe sg)");
  l->kind = TR_NONE; strcpy(l->what, "no S2000 found");
  return 0;
}

int scsi_relay(Link* l, const char* host) {
  memset(l, 0, sizeof *l); l->kind = TR_RELAY; l->target = 6;
  strncpy(l->host, host, sizeof l->host - 1);
  snprintf(l->what, sizeof l->what, "through the colour panel at %s", host);
  return 1;
}

void scsi_close(Link* l) { if (sgFd >= 0) close(sgFd); sgFd = -1; sgNo = -1; l->kind = TR_NONE; }
