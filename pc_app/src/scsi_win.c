/* Rosetta PC: SCSI from Windows. Plain Win32 + Winsock, nothing newer than Windows XP. */
#define _WIN32_WINNT 0x0501
#include <winsock2.h>
#include <windows.h>
#include <winioctl.h>
#include <ntddscsi.h>
#include <stdio.h>
#include <string.h>
#include "scsi_win.h"

static HANDLE sptiH = INVALID_HANDLE_VALUE;
static int sptiPort = -1;

/* ---------- SPTI ---------- */
typedef struct { SCSI_PASS_THROUGH sp; ULONG pad; UCHAR sense[32]; UCHAR data[4096]; } SptBuf;

static HANDLE sptiOpen(int port) {
  char n[32];
  if (sptiPort == port && sptiH != INVALID_HANDLE_VALUE) return sptiH;
  if (sptiH != INVALID_HANDLE_VALUE) CloseHandle(sptiH);
  sprintf(n, "\\\\.\\Scsi%d:", port);
  sptiH = CreateFileA(n, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
  sptiPort = sptiH == INVALID_HANDLE_VALUE ? -1 : port;
  return sptiH;
}

static int sptiCmd(Link* l, const uint8_t* cdb, int cdblen, const uint8_t* out, int outlen, uint8_t* in, int inlen, int* got) {
  static SptBuf b; DWORD r = 0; int n = out ? outlen : inlen;
  HANDLE h = sptiOpen(l->port);
  if (h == INVALID_HANDLE_VALUE || n > (int)sizeof b.data || cdblen > 16) return -1;
  memset(&b, 0, sizeof b.sp + sizeof b.pad + sizeof b.sense);
  b.sp.Length = sizeof b.sp;
  b.sp.PathId = (UCHAR)l->path; b.sp.TargetId = (UCHAR)l->target; b.sp.Lun = 0;
  b.sp.CdbLength = (UCHAR)cdblen; memcpy(b.sp.Cdb, cdb, cdblen);
  b.sp.SenseInfoLength = sizeof b.sense; b.sp.SenseInfoOffset = (ULONG)((char*)b.sense - (char*)&b);
  b.sp.DataIn = out ? SCSI_IOCTL_DATA_OUT : n ? SCSI_IOCTL_DATA_IN : SCSI_IOCTL_DATA_UNSPECIFIED;
  b.sp.DataTransferLength = n; b.sp.DataBufferOffset = (ULONG_PTR)((char*)b.data - (char*)&b);
  b.sp.TimeOutValue = 3;
  if (out && outlen) memcpy(b.data, out, outlen);
  if (!DeviceIoControl(h, IOCTL_SCSI_PASS_THROUGH, &b, sizeof b, &b, sizeof b, &r, NULL)) return -2;
  if (got) *got = out ? 0 : (int)b.sp.DataTransferLength;
  if (in && !out) memcpy(in, b.data, b.sp.DataTransferLength < (ULONG)inlen ? b.sp.DataTransferLength : (ULONG)inlen);
  return b.sp.ScsiStatus ? 1 : 0;
}

/* ---------- ASPI (wnaspi32.dll) ---------- */
#pragma pack(push, 1)
typedef struct {
  BYTE SRB_Cmd, SRB_Status, SRB_HaId, SRB_Flags; DWORD SRB_Hdr_Rsvd;
  BYTE SRB_Target, SRB_Lun; WORD SRB_Rsvd1; DWORD SRB_BufLen; BYTE* SRB_BufPointer;
  BYTE SRB_SenseLen, SRB_CDBLen, SRB_HaStat, SRB_TargStat; void* SRB_PostProc; BYTE SRB_Rsvd2[20];
  BYTE CDBByte[16]; BYTE SenseArea[14 + 2];
} SrbExec;
#pragma pack(pop)
#define SC_EXEC_SCSI_CMD 0x02
#define SRB_DIR_IN 0x08
#define SRB_DIR_OUT 0x10
#define SRB_EVENT_NOTIFY 0x40
#define SS_PENDING 0x00
#define SS_COMP 0x01
typedef DWORD (__cdecl* AspiInfoFn)(void);
typedef DWORD (__cdecl* AspiSendFn)(void*);
static HMODULE aspiDll; static AspiSendFn aspiSend; static AspiInfoFn aspiInfo;

static int aspiLoad(void) {
  if (aspiSend) return 1;
  if (!aspiDll) aspiDll = LoadLibraryA("wnaspi32.dll");
  if (!aspiDll) return 0;
  aspiInfo = (AspiInfoFn)GetProcAddress(aspiDll, "GetASPI32SupportInfo");
  aspiSend = (AspiSendFn)GetProcAddress(aspiDll, "SendASPI32Command");
  return aspiInfo && aspiSend;
}

static int aspiCmd(Link* l, const uint8_t* cdb, int cdblen, const uint8_t* out, int outlen, uint8_t* in, int inlen, int* got) {
  static BYTE buf[4096]; SrbExec s; HANDLE ev; int n = out ? outlen : inlen;
  if (!aspiLoad() || n > (int)sizeof buf || cdblen > 16) return -1;
  ev = CreateEventA(NULL, TRUE, FALSE, NULL);
  memset(&s, 0, sizeof s);
  s.SRB_Cmd = SC_EXEC_SCSI_CMD; s.SRB_HaId = (BYTE)l->port; s.SRB_Target = (BYTE)l->target;
  s.SRB_Flags = (BYTE)((out ? SRB_DIR_OUT : SRB_DIR_IN) | SRB_EVENT_NOTIFY);
  s.SRB_BufLen = n; s.SRB_BufPointer = buf; s.SRB_SenseLen = 14; s.SRB_CDBLen = (BYTE)cdblen; s.SRB_PostProc = ev;
  memcpy(s.CDBByte, cdb, cdblen);
  if (out && outlen) memcpy(buf, out, outlen);
  if (aspiSend(&s) == SS_PENDING) WaitForSingleObject(ev, 3000);
  CloseHandle(ev);
  if (s.SRB_Status == SS_PENDING) return -2;
  if (got) *got = out ? 0 : n;            /* ASPI doesn't say how much came: the Akai's answers are fixed size */
  if (in && !out) memcpy(in, buf, inlen);
  return s.SRB_Status == SS_COMP && !s.SRB_TargStat ? 0 : 1;
}

/* ---------- RELAY: a colour panel's /akai page ---------- */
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
  static char req[2600], ans[8192]; SOCKET s; struct sockaddr_in a; struct hostent* he; int i, n = 0, k; char* p;
  int st = -1;
  p = req + sprintf(req, "GET /akai?id=%d&cdb=", l->target);
  for (i = 0; i < cdblen; i++) p += sprintf(p, "%02X", cdb[i]);
  if (out && outlen) { p += sprintf(p, "&out="); for (i = 0; i < outlen && i < 1024; i++) p += sprintf(p, "%02X", out[i]); }
  sprintf(p, " HTTP/1.0\r\nHost: %s\r\nConnection: close\r\n\r\n", l->host);
  he = gethostbyname(l->host); if (!he) return -1;
  memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons(80); memcpy(&a.sin_addr, he->h_addr_list[0], 4);
  s = socket(AF_INET, SOCK_STREAM, 0); if (s == INVALID_SOCKET) return -1;
  { DWORD t = 3000; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&t, sizeof t); }
  if (connect(s, (struct sockaddr*)&a, sizeof a) || send(s, req, (int)strlen(req), 0) <= 0) { closesocket(s); return -2; }
  while (n < (int)sizeof ans - 1 && (k = recv(s, ans + n, sizeof ans - 1 - n, 0)) > 0) n += k;
  closesocket(s); ans[n] = 0;
  p = strstr(ans, "\r\n\r\n"); if (!p) return -2; p += 4;
  if (strncmp(p, "ok\n", 3)) return -3;
  { char* q = strstr(p, "status "); if (q) st = atoi(q + 7); }
  { char* q = strstr(p, "bytes "); if (!q) return -3; q = strchr(q, '\n'); if (!q) return -3;
    k = unhexLine(q + 1, in ? in : (uint8_t*)req, in ? inlen : 0); if (got) *got = k; }
  return st ? 1 : 0;
}

/* ---------- the same call for all ---------- */
int scsi_cmd(Link* l, const uint8_t* cdb, int cdblen, const uint8_t* out, int outlen, uint8_t* in, int inlen, int* got) {
  if (got) *got = 0;
  switch (l->kind) {
    case TR_SPTI: return sptiCmd(l, cdb, cdblen, out, outlen, in, inlen, got);
    case TR_ASPI: return aspiCmd(l, cdb, cdblen, out, outlen, in, inlen, got);
    case TR_RELAY: return relayCmd(l, cdb, cdblen, out, outlen, in, inlen, got);
  }
  return -1;
}

static int isAkai(const uint8_t* q, int n) {      /* INQUIRY: "AKAI EMI S2000 SAMPLER   2.00" */
  return n >= 16 && !memcmp(q + 8, "AKAI", 4);
}

static int tryTarget(Link* l, void (*log)(const char*)) {
  static const uint8_t inq[6] = {0x12, 0, 0, 0, 36, 0}; uint8_t q[36]; int got = 0; char m[160];
  memset(q, 0, sizeof q);
  if (scsi_cmd(l, inq, 6, NULL, 0, q, 36, &got) || !isAkai(q, got)) return 0;
  sprintf(m, "found %.28s", (const char*)q + 8); log(m);
  return 1;
}

int scsi_find(Link* l, void (*log)(const char*)) {
  char m[160]; int port, path, t;
  /* SPTI: every SCSI port Windows knows. First what it saw at boot, then a look at every ID (a device with no
     driver of its own, like a sampler, is often there but unclaimed). */
  for (port = 0; port < 16; port++) {
    static uint8_t info[8192]; DWORD r = 0; HANDLE h = sptiOpen(port); int buses = 1;
    if (h == INVALID_HANDLE_VALUE) continue;
    DeviceIoControl(h, IOCTL_SCSI_RESCAN_BUS, NULL, 0, NULL, 0, &r, NULL);
    if (DeviceIoControl(h, IOCTL_SCSI_GET_INQUIRY_DATA, NULL, 0, info, sizeof info, &r, NULL)) {
      PSCSI_ADAPTER_BUS_INFO bi = (PSCSI_ADAPTER_BUS_INFO)info; int b;
      buses = bi->NumberOfBuses ? bi->NumberOfBuses : 1;
      for (b = 0; b < bi->NumberOfBuses; b++) {
        ULONG off = bi->BusData[b].InquiryDataOffset;
        while (off && off < r) {
          PSCSI_INQUIRY_DATA d = (PSCSI_INQUIRY_DATA)(info + off);
          if (isAkai(d->InquiryData, (int)d->InquiryDataLength)) {
            l->kind = TR_SPTI; l->port = port; l->path = d->PathId; l->target = d->TargetId;
            if (tryTarget(l, log)) { sprintf(l->what, "SCSI port %d, bus %d, ID %d (Windows)", port, l->path, l->target); return 1; }
          }
          off = d->NextInquiryDataOffset;
        }
      }
    }
    sprintf(m, "SCSI port %d: looking at IDs 0-7", port); log(m);
    for (path = 0; path < buses && path < 4; path++)
      for (t = 0; t < 8; t++) {
        l->kind = TR_SPTI; l->port = port; l->path = path; l->target = t;
        if (tryTarget(l, log)) { sprintf(l->what, "SCSI port %d, bus %d, ID %d (Windows)", port, path, t); return 1; }
      }
  }
  /* ASPI */
  if (aspiLoad()) {
    DWORD i = aspiInfo(); int has = (i >> 8 & 0xFF) == SS_COMP ? (int)(i & 0xFF) : 0, ha;
    sprintf(m, "ASPI: %d host adapter(s)", has); log(m);
    for (ha = 0; ha < has; ha++)
      for (t = 0; t < 8; t++) {
        l->kind = TR_ASPI; l->port = ha; l->target = t;
        if (tryTarget(l, log)) { sprintf(l->what, "ASPI adapter %d, ID %d", ha, t); return 1; }
      }
  } else log("ASPI: not installed (wnaspi32.dll)");
  l->kind = TR_NONE; strcpy(l->what, "no S2000 found");
  return 0;
}

int scsi_relay(Link* l, const char* host) {
  static WSADATA w; static int up;
  if (!up) { WSAStartup(MAKEWORD(2, 0), &w); up = 1; }
  memset(l, 0, sizeof *l); l->kind = TR_RELAY; l->target = 6;
  strncpy(l->host, host, sizeof l->host - 1);
  sprintf(l->what, "through the colour panel at %s", host);
  return 1;
}

void scsi_close(Link* l) {
  if (sptiH != INVALID_HANDLE_VALUE) CloseHandle(sptiH);
  sptiH = INVALID_HANDLE_VALUE; sptiPort = -1; l->kind = TR_NONE;
}
