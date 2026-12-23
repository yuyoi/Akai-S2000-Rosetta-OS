# Rosetta PC

Two programs, both over the SCSI cable only (the same channel MESA uses), no MIDI cable, no colour panel needed:

- **Rosetta Panel** (`rosetta_panel_32.exe`, Linux: `rosetta_panel`): every page of the colour panel, in the PC's own browser.
- **Rosetta PC** (`rosetta_pc_32.exe`): a small window with just the front panel, for a PC with no usable browser.

## Rosetta Panel

The colour panel's own code (`hw/colour_screen/firmware/s2000_panel`), built for a PC: the same pages, the same SysEx,
the same sequencers. Start it and it finds the S2000 on the SCSI card and opens `http://localhost:2000` in the browser:

- home: the live screen, every key, the wheel, pads, resample
- KNOBS (filter, envelopes, effects), ANALOG (patch cables), MOD MATRIX, 303 bass line, drum machine, SPACE, scopes

Not on a PC: SOUNDS from the phone and the CD/drive pages. The colour panel does those by being the S2000's drive, and a
SCSI card can't be one.

- Windows XP SP2/SP3 .. 11: `rosetta_panel_32.exe`. Browsers that work on XP: Firefox 52 ESR, Chrome 49, Supermium.
- Linux: `rosetta_panel`, needs read+write on `/dev/sg*` (root, or the group that owns them) and the `sg` driver loaded.
- `--lan` lets other machines in (a tablet as the panel, through this PC: this PC's address, port 2000).
- `--no-browser` doesn't open one. `--relay PANEL_ADDRESS` works through a colour panel's `/akai` page (development).
- It is a console program: the window shows what it found, close it to stop.

Build: `sh bridge/build.sh` (MSYS2 on Windows, g++ on Linux).

## Rosetta PC

The S2000's front panel on a PC, over the SCSI cable only: the same channel MESA uses. No MIDI cable, no colour panel needed.

- the 16x2 screen, live, custom characters and cursor included
- every panel key (soft keys, PAGE, GROUP, EDIT, EXIT, LOAD, SAVE, MULTI, EFFECTS, GLOBAL, REC, PLAY)
- the DATA wheel: the mouse wheel, the up/down arrow keys, or drag the wheel
- a 3-octave keyboard to play it: click, or the computer keys (Z S X D C V G B H N J M, and Q 2 W 3 E R 5 T 6 Y 7 U I 9 O 0 P
  one octave up), MIDI channel and octave on the right (left/right arrows or the OCT box change the octave)

One .exe, nothing to install. Windows XP (SP2/SP3) up to Windows 11.

## What you need

- **A SCSI card in the PC** that Windows sees (an Adaptec 2940 or similar PCI card is the usual one in a sampler PC), and
  the S2000 on its cable with a different SCSI ID from the card (the S2000 is 6 from the factory, cards are usually 7).
  USB-to-SCSI adapters: some only talk to disks and won't reach a sampler.
- **Rosetta OS 0.36 or newer** on the S2000 for the screen and the notes. On the stock OS 2.0 the keys and the wheel still work.
- On XP: an administrator account (Windows' own SCSI pass-through), or Adaptec's ASPI installed (`wnaspi32.dll`, what most
  MESA-era PCs already have). The app tries both.
- Switch the S2000 on before the PC, or the card may not have seen it at boot (the app asks the card to look again, which
  helps on most cards).

## How it talks to the S2000

All of it is the Akai's own SCSI target, plus what Rosetta adds to it (src/rosetta_panel.asm):

| what | SCSI command |
|---|---|
| the screen | INQUIRY with CDB byte 1 = 12h: page 0 = text + cursor + change counter, 1/2 = custom characters, 3 = version |
| keys, wheel | Akai remote command 20h, 5 data bytes: 40h + key = down, C0h + key = up; byte 2 = wheel steps |
| notes | 20h with CDB byte 1 = 13h: two MIDI messages per call into Rosetta's mailbox (48 bytes), played between the MIDI IN plug's own messages |

## Build (Rosetta PC)

`./build.sh` (MSYS2). With the 32-bit compiler (`pacman -S mingw-w64-i686-gcc`) it makes `out/rosetta_pc_32.exe`, the one for XP
(and ASPI, which is 32-bit only); with the 64-bit one `out/rosetta_pc_64.exe` (Vista and newer, no ASPI).

For development without a SCSI card: `rosetta_pc_64.exe --relay PANEL_ADDRESS` sends the same SCSI commands through a Rosetta
colour panel's `/akai` test page.

The 5x8 font comes from the Adafruit GFX Library's classic font (BSD license, notice in `src/font5x8.h`).
