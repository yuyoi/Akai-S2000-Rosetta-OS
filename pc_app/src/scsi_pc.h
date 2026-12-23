/* Rosetta PC: the SCSI wires to the S2000 from Windows XP .. 11 (scsi_win.c) or Linux (scsi_linux.c).
   Three ways in, the same calls for the rest of the app:
     SPTI  - Windows' own pass-through (XP and newer, needs an administrator account)
     ASPI  - wnaspi32.dll (Adaptec's ASPI, what MESA-era sampler PCs have installed; 32-bit only)
     RELAY - a Rosetta colour panel's /akai test page over the network (development: no SCSI card needed) */
#ifndef SCSI_PC_H
#define SCSI_PC_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

enum { TR_NONE, TR_SPTI, TR_ASPI, TR_RELAY };

typedef struct {
  int kind;
  int port, path, target;     /* SPTI: \\.\ScsiN:, bus; ASPI: host adapter in port; target = the S2000's ID */
  char host[64];              /* RELAY: the panel's address */
  char what[96];              /* for the status line */
} Link;

/* 0 = done, the S2000 said "good"; *got = bytes that came back */
int scsi_cmd(Link* l, const uint8_t* cdb, int cdblen, const uint8_t* out, int outlen, uint8_t* in, int inlen, int* got);

/* Looks for an Akai on every way in. Fills l, returns 1 when found. log gets one line per thing tried. */
int scsi_find(Link* l, void (*log)(const char*));

/* RELAY only, set by the command line */
int scsi_relay(Link* l, const char* host);

void scsi_close(Link* l);
#ifdef __cplusplus
}
#endif
#endif
