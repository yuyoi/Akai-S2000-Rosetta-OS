<p align="center"><a href="https://yuyoi.github.io/"><img src="https://yuyoi.github.io/img/rosetta-os-banner.png" width="100%" alt="Rosetta OS, new firmware for old gear: pixel art of the Hex Girl in a dragon hoodie"></a></p>

<p align="center"><a href="https://www.youtube.com/shorts/0pbVsIa3wyI"><img src="docs/img/akai-s2000-colour-screen-phone-panel.png" width="900" alt="Akai S2000 with Rosetta OS: a colour screen, an MPC-style pad page on the phone, and samples loaded over Wi-Fi"></a></p>

<p align="center">
<a href="https://www.youtube.com/shorts/0pbVsIa3wyI"><img src="https://img.shields.io/badge/YouTube-watch%20it%20run-FF0000?logo=youtube&logoColor=white" alt="Watch the Akai S2000 colour screen video on YouTube"></a>
<a href="https://discord.gg/R3CQkFdRtf"><img src="https://img.shields.io/badge/Discord-join%20the%20server-5865F2?logo=discord&logoColor=white" alt="Join the Discord"></a> <a href="https://www.facebook.com/profile.php?id=61598448387037"><img src="https://img.shields.io/badge/Facebook-follow%20Rosetta%20OS-0866FF?logo=facebook&logoColor=white" alt="Follow Rosetta OS on Facebook"></a>
<a href="https://yuyoi.github.io/Akai-S2000-Rosetta-OS/"><img src="https://img.shields.io/badge/Landing%20page-open-6b4be8" alt="Landing page"></a>
<a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-2e8b57" alt="MIT licence"></a>
</p>

# Akai S2000 Rosetta OS: the Akai S2000 mod (colour screen, MPC pads on your phone, Wi-Fi samples, effects without the EB16)

**Your Akai S2000 (S-2000) from the 90s gets a colour screen, an MPC on your phone, and sounds loaded over Wi-Fi.**
Plus reverb, echo and reverse delay with no EB16 effects board. Free and open source.

| | |
|---|---|
| 🎨 **Colour screen** | A 2.79" colour LCD in place of the old 16x2, with 8 themes, real menu lists, and a view with a wave that moves with the notes you play |
| 🥁 **MPC pads on your phone** | 16 pads, 4 banks, HOLD, FULL LEVEL and 16 LEVELS, an XY pad for the effects, the wheel and every key. It's a web page: no app to install |
| 🎚️ **Knobs on your phone** | Filter, envelopes, vibrato and output of any program, plus the settings of all the effects (32 built in, 14 more from the phone), as sliders. Save your sounds on the phone and put them on other programs (🧪 new in 0.37C) |
| 📡 **Samples over Wi-Fi** | Pick WAV / MP3 / M4A files on the phone, and they become a kit or a keyboard sound that the S2000 loads by itself |
| 💾 **A SCSI drive that isn't there** | The panel is a 4 MB SCSI disk that keeps your sounds without power. About 370 KB/s on a real S2000 |
| 💿 **Whole Akai sample CDs over Wi-Fi** | The ISO stays on your computer, and the panel shows it to the S2000 as a disk (🧪 tested from the PC only so far) |
| 🎛️ **Effects without the EB16** | HALL, ROOM, PLATE, ECHO, PINGPONG, DUB, RESO and live reverse, on the voice chip's own hidden delay engine |
| 🖥️ **Rosetta PC** | A Windows app for the S2000: 303, drums, a patchable synth, a Juno panel, sample discs and ISO making ([pc_app](pc_app/README.md), 🧪 work in progress) |

The hardware is **an ESP32-S3, the screen, an antenna and wires**. You solder it to the empty SCSI holes inside the sampler.
**[Parts list: what to buy](hw/colour_screen/PARTS.md)**, with or without an antenna socket.

> **🧪 Where it stands:** this is a working prototype in **one** S2000, so expect rough edges. What is proven and what isn't:
> [status table](#the-colour-screen--phone-panel--partially-tested). The 3D Hex Girl in the video is private and not in this repo.
>
> **No soldering?** The floppy / Gotek version for the stock screen is in
> **[Akai-S2000-Rosetta-OS-Legacy](https://github.com/yuyoi/Akai-S2000-Rosetta-OS-Legacy)**.

<p align="center"><a href="https://www.youtube.com/shorts/0pbVsIa3wyI"><img src="https://i.ytimg.com/vi/0pbVsIa3wyI/oar2.jpg" width="260" alt="Video: Akai S2000 with the Rosetta colour screen, Wi-Fi SCSI and the phone remote"></a><br><b><a href="https://www.youtube.com/shorts/0pbVsIa3wyI">▶ Watch it on a real S2000</a></b></p>

### The screen

<p align="center"><img src="docs/img/akai-s2000-colour-lcd-themes.gif" width="640" alt="The Akai S2000 home and effects screens in the 8 colour themes"><br><img src="docs/img/akai-s2000-colour-menu.png" width="640" alt="The S2000's EDIT PROGRAM menu as a colour list"></p>

### The phone

<p align="center"><img src="docs/img/akai-s2000-phone-mpc-pads.png" width="820" alt="Akai S2000 phone remote: MPC-style pads, the menu keys with the wheel, and the XY effects pad"></p>

<p align="center"><img src="docs/img/akai-s2000-phone-effect-knobs.png" width="300" alt="Akai S2000 effect knobs on the phone: chorus, wet, time, feedback, speed and reverse delay as sliders"></p>

<sub>The screen and phone pictures are made from the panel's own code. The video is the real thing.</sub>

### Build the panel

No circuit board, no level shifters, no extra chips: a pin header and **30 DuPont wires** from an ESP32-S3 to the screen and to empty holes on the S2000's own board. No MIDI cable either: the phone plays the S2000 over SCSI, so its MIDI IN stays free for your keyboard. Same colour = same wire:

<p align="center"><img src="docs/img/wiring/s2000-panel-wiring-screen-power.png" width="820" alt="Akai S2000 colour screen mod: the screen and power wired to an ESP32-S3"><br><img src="docs/img/wiring/s2000-panel-wiring-scsi-1.jpg" width="400" alt="SCSI ribbon 1 on the S2000's empty P11 holes"> <img src="docs/img/wiring/s2000-panel-wiring-scsi-2.jpg" width="400" alt="SCSI ribbon 2 on the S2000's empty P11 holes"></p>

1. Get the **[parts](hw/colour_screen/PARTS.md)**, then wire it: **[hw/colour_screen/WIRING.md](hw/colour_screen/WIRING.md)** (read the 5 V warning first).
2. Set `WIFI_PASS` in `config.h`, then run `build.ps1 -Port COMx` in `hw/colour_screen/firmware/s2000_panel` (Arduino CLI, ESP32-S3).
   Once before the first build: `arduino-cli core install esp32:esp32` and `arduino-cli lib install LovyanGFX WebSockets`. If you have
   Node.js too, it also wants `npm i -g typescript acorn`.
3. Build the S2000's boot disk ([Quick start](#quick-start-build-your-own-disk)) and boot it.
4. Join the Wi-Fi called **S2000** on your phone and open `http://192.168.4.1`.

## Rosetta OS itself

<p align="center"><img src="docs/mascot/roland_chan_boot.gif" width="560" alt="Rosetta OS boot animation: pixel-art mascot on an LCD"></p>

Tested on real hardware, and a work in progress: see [Status](#status-work-in-progress-).

**New tricks for the Akai S2000 sampler.** Rosetta OS is a patch kit for the stock **OS 2.0**: you build a boot
floppy image from **your own** S2000 OS disk and boot it from a Gotek (FlashFloppy). It unlocks the voice chip's
hidden **delay engine** as effects with their own EFFECTS page (no EB16 effects board needed), puts the **live
input** through them, including a **live reverse delay** set to your BPM, with its own menu, adds an MPC-style home
screen and menus, one-button sampling, and a **synth layer** (analog drift, detune, filter LFO on MIDI CCs). It also gives the S2000 **64 KB of room for new code**, loaded from the boot floppy after boot, so
there's space to build much more. Nothing touches ROM or flash: boot your stock disk and it's an S2000 again.

> **Made by JunkSmithWizard (JSW) together with Claude (Anthropic's AI).** Claude wrote the code and did the
> reverse engineering: NEC V53 disassembly, a whole-OS emulator, and the hidden delay engine measured over MIDI.
> JSW ran every build on a real S2000, built the measurement rig, and made the calls by ear.
> Same family as the [GP-16 Rosetta OS](https://github.com/yuyoi/super-Gp-16-Rosetta-OS), which the boot dragon comes from.
> Questions, hardware reports and ideas: **[Discord](https://discord.gg/R3CQkFdRtf)**. Want to help testing? The
> **[testing guide](https://yuyoi.github.io/Akai-S2000-Rosetta-OS/testing.html)** says what to press and what should happen, part by part.

## Demo

**[Listen: rosetta_fx_demo.mp3](docs/demo/rosetta_fx_demo.mp3)** (0:58, recorded from a real S2000 running Rosetta 0.10)

> **⚠ AUDIO WARNING: turn your volume down first.** The test sounds are harsh: noise bursts and a 1 kHz beep.

- **0:00: noise burst, 3 hits per effect (~5 s each):** OFF, ROOM, HALL, PLATE, ECHO, PINGPONG, CHORUS, FLANGER.
- **0:42: 1 kHz beep:** OFF, CHORUS, FLANGER.

## What it adds

| Feature | Status |
|---|---|
| **Rosetta FX**: ROOM, HALL, PLATE, ECHO, PINGPONG, CHORUS, FLANGER on the voice chip's own delay engine | ✅ on hardware (0.10); CHORUS / FLANGER crackled on held chords up to 0.36C; fixed, see [Walls](#walls-we-hit) |
| **SP-404 style FX** (0.27): **JUNO** (the Juno-60 chorus: one swept line, R = inverted wet), **TAPE** (echo with wow, each repeat darker), **DUB** (long dark echo, -5 dB at 10 kHz per repeat), **RESO** (comb resonator, C3 at T100, TIME = pitch, FB = ring) | ✅ on hardware. JUNO / TAPE crackled on held chords up to 0.36C; fixed, see [Walls](#walls-we-hit) |
| **Reverse delay** on played notes: REVERSE and REV HALL (the hall's tail flipped) | ✅ on hardware (0.22) |
| **EFFECTS page**: `>HALL     WET 50` / ` T100 F100 R100` (type, wet, time/size, feedback, LFO rate) | ✅ on hardware |
| **MFX = input FX**: EFFECTS on the sampling screen opens the same page for the live input (WET becomes IN) | ✅ on hardware (0.24) |
| **LIVE REVERSE** on the input, with its own menu: BPM + note division or length in ms, feedback, attack, release, chunk leveling, loop start/end inside the chunk, octave up/down, tone, ping-pong, dry level | ✅ on hardware (0.24) |
| **SAV**: the REV menu's knobs (plus FB and IN) saved to the boot floppy, back after a power cycle. FB is remembered per REV type | ✅ on hardware (0.25) |
| **COMP gate**: chunks quieter than -18 dB get less boost, none in silence, so hiss between notes is cut instead of pumped up | emulator ✅ (0.25) |
| **RS DRUMS** (program 10), the kit from the Hex Girl trailer: kick, snare, clap, closed + open hat, low + high tom, crash on the General MIDI drum keys the phone's DRUMS page plays (36, 38, 39, 42, 46, 41, 45, 49). Made in code (`tools/drumkit.py`), no one's samples; the WAVs are in [`sounds/rs_drums/`](sounds/rs_drums/) to take for anything. 353 KB on the boot floppy, `DRUMKIT=0` leaves it out | ✅ on hardware (1 unit) |
| **ROSETTA ROM**, a tiny synth rompler: 5 band-limited waves (saw, square, pulse, triangle, sine) in 5 key ranges + 9 synth programs (SAW, SQUARE, PULSE, TRI, SINE, SUPERSAW, BASS, PAD, PLUCK) on the boot floppy. The S2000 loads them with the OS: programs 1-9 at power-on, no disk needed. Each loop is stored with the wave on both sides of it (see [Walls](#walls-we-hit)) | ✅ on hardware (0.27: clean loops) |
| **SYNTH page** (MULTI): a mode menu (`< ANALOG   >  GO`; FAKE FM and WAVETBL aren't made yet), then 5 pages of knobs on the current program, every keygroup at once: WAVE (ROSETTA ROM programs), cutoff, resonance, key track, amp ADSR, filter env amount + attack / decay / sustain / release, drift, detune, filter LFO, MIDI channel. Works on any program | emulator ✅ (0.26) |
| **The ring** round the big knob on Rosetta pages: a flick = the next / previous knob or menu entry, held = it keeps going. 0.25 to 0.53C: it turned the value there, like the wheel | 🧪 emulator only (0.54C) |
| **HOME hub**: main screen line 2 = `LOAD  HALL EDIT`, F1 / F2 under the screen jump to LOAD and EDIT | ✅ on hardware |
| **Back one level**: SINGLE (the home key) steps back (page → top of the mode → HOME) instead of always jumping home | ✅ on hardware |
| **Area menus**: EDIT PROGRAM (8 groups), EDIT SAMPLE (6) and GLOBAL (4) open a menu, essentials first. PAGE stays inside the group, GROUP jumps to the next one | EDIT PROGRAM ✅ on hardware (0.13), the rest emulator ✅ |
| **Sampling screen**: REC opens on the input meter with `SETUP        ARM` (stock hides it behind GROUP); a finished take lands on the sample select page | ✅ on hardware (0.16) |
| **REC = start/stop**: armed, hold REC to record while held, or tap to start and tap again to stop | ✅ on hardware (0.21) |
| **+64 KB code space**: the boot ROM only starts 256 KB, so Rosetta keeps its extra code in CPU RAM the OS never uses (0x40000). Up to 0.53 it was read from the floppy right after boot; from 0.54 it is part of the OS file | ✅ on hardware (0.19); the 0.54 way 🧪 emulator only |
| **SYNTH on MIDI CC 20-25**: per-voice analog drift, detune spread, filter LFO with phase spread. All 0 = exactly stock | ✅ on hardware, measured over MIDI + audio (0.21) |
| **Hot reload**: send a new build of the extra code into a running S2000 over MIDI (no reboot, no floppy) | ✅ on hardware |
| **PLAY always plays**: when no program has the picked number (no `*` on HOME), PLAY and MIDI notes audition the current sample | ✅ on hardware |
| **LOAD / SAVE in one press**: skips "DISK or FLASHROM" when no flash ROM is fitted | ✅ on hardware |
| **Faster data-key repeat** | ✅ on hardware |
| **Boot dragon**: the GP-16 Rosetta animation on the LCD | ✅ on hardware |
| **FX lab**: poke/peek memory and the sound chip live from a PC over MIDI SysEx | ✅ on hardware |

## The hidden delay engine

The S2000's voice chip (L7A1045) has a delay engine built in: **one 65,536-sample line (~1.49 s at 44.1 kHz) and
30 taps**. Each tap has its own gain and a route: left out, right out, or back into the line (feedback). The stock
OS barely uses it: one preset for recording, plus a reverb-like preset that is never called.

We mapped it from a PC: Rosetta's SysEx backdoor writes taps, the PC fires a noise burst over MIDI and records
the outputs, and deconvolution shows every tap (`tools/irmeasure.py`). Delays land within 1 sample of the table.
Then:

- **Reverbs** are multi-tap feedback loops designed offline in a Python model of the engine (`tools/fxdesign.py`),
  with exact Q15 gains (the OS's own 8-bit levels halve the decay).
- **Chorus / flanger** sweep tap delays from an LFO every tick (0.51 ms). Two neighbouring taps crossfade for
  fractional delays, so the sweep is smooth with no clicks.
- **ECHO / PINGPONG** are plain taps plus feedback (375 ms echo, 300/600 ms ping-pong).

One delay line means no series allpasses, so the reverbs have a metallic, digital character. Cool, but there's
room to grow (modulated feedback taps are next).

**Reverse** needs more than taps: on notes, Rosetta copies chunks of the delay line out to sample RAM, flips
them, and plays them on spare voices. On the **live input** it goes further: the chip's own input DMA is pointed
at a ring buffer Rosetta fills, in stereo mode. The left channel is your input (the dry monitor). The right one is
the previous chunk of the input backwards, played on its own voice with its own envelope, volume, filter and send.

## Using it

Panel names: **F1 / F2** = the two buttons under the screen, **SINGLE** = the home key, **SAMPLE** = REC.

- **EFFECTS**: the first press opens the FX page; pressing it again picks the next effect.
  F1 / F2 move the `>`; the DATA wheel and the PAGE/GROUP keys change the value.
- **MFX (input FX)**: on the sampling screen (SAMPLE), press **EFFECTS**. Same page, but WET is **IN**: how much of
  the input goes into the effect. EFFECTS again = next type, SINGLE = back to the meter. You hear it live; the take
  still records dry. One delay engine, so the type, time and feedback are shared with the notes' FX page.
- **Live reverse**: pick **REVERSE** or **REV HALL** on the MFX page and turn IN up. The page becomes the REV menu:
  **PAGE ▲▼** = page, **F1 / F2** = knob, **wheel** or **GROUP ▲▼** = value. The **ring** round
  the wheel walks the knobs straight through all five pages (hold it and it keeps going).

| Page | Knobs |
|---|---|
| 1 | TYPE · **IN** (wet: 50 = as loud as the dry, 99 = full) · **DIV** (1/16, 1/8, dotted 1/8, 1/4, dotted 1/4), or **LEN** in ms when BPM is FREE · **BPM** (40-240, below 40 = FREE) |
| 2 | **FB** feedback (repeats come back reversed again) · **ATK** / **REL** (each chunk swells in / fades out) · **CMP** (chunk leveling: quiet chunks up, loud ones down, no clipping; below -18 dB it gates instead, so hiss isn't pumped up) |
| 3 | **STR** / **END** (a loop inside the reversed chunk, like a sample's loop points: stutters) · **OCT** (-1 / 0 / +1) · **TON** (dark to open) |
| 4 | **PNG** ping-pong (chunks alternate left / right) · **DRY** (the input's own level) · **SWL** (soft chunk edges) · **SAV** (turn the wheel once: `...` then `OK`; up to ~5 s while the floppy spins up) |
| 5 | **DIR** REV / FWD (FWD plays each chunk forwards: with OCT +1 an octave-up shimmer) |

  SAV writes one 1 KB block of the boot floppy (inside the OS file, so the OS's own SAVE never touches it); the
  knobs come back at the next boot. It only writes when you ask, and from 0.54 only onto Rosetta's own floppy (`ERR` on
  any other). `tools/stick.py` carries saved knobs over when a
  new build goes on the stick.

  Long chunks and octave up store the input at 22 or 11 kHz, so the reversed copy gets darker (the dry never
  does). The longest chunk is 0.68 s with OCT +1 (where it starts), 0.97 s with OCT 0 and 1.24 s with OCT -1. A longer note
  plays at half its length, still in time (0.54). While live reverse runs, the monitor is ~12 ms late (stock: ~3 ms).
- **ROSETTA ROM**: right after boot, turn the DATA wheel on the main screen to pick program 1-9 (RS SAW ... RS
  PLUCK) and play. SUPERSAW and PAD stack 3 detuned voices per note, BASS 2. The SYNTH CCs below (drift, detune,
  filter LFO) turn them into a moving analog-style synth.
- **SYNTH** (the MULTI key; with an EB16 fitted that key is Akai's own multi mode): `SYN <program>` / `< ANALOG   >  GO`. The wheel or ring
  picks the mode, F2 = GO. Then 5 pages like the REV menu (F1 / F2 or the ring = knob, wheel = value, PAGE = page,
  home = back to the mode menu, home again = HOME):

| Page | Knobs |
|---|---|
| 1 | **WAV** (saw, square, pulse, tri, sine: ROSETTA ROM programs) · **CUT** · **RES** · **KEY** (filter key track) |
| 2 | **ATK** · **DEC** · **SUS** · **REL** (amp envelope) |
| 3 | **FEN** (filter env amount; routes FILTER MOD 3 to ENV2) · **F.AT** · **F.DC** · **F.SU** |
| 4 | **F.RL** · **DRF** (drift) · **DET** (detune spread) · **LFO** (filter LFO) |
| 5 | **CHN** (the program's MIDI channel: OMN or 1-16) |

  Edits go to every keygroup of the selected program number; save the program with the stock SAVE to keep them.
- **HOME** (main screen): line 2 shows `LOAD  <effect>  EDIT`. Left button under the screen = LOAD,
  right button = EDIT program.
- **Menus**: EDIT (program), REC → EDIT (sample) and TUNE (global) open a menu like `EDIT PROGRAM 1/8` /
  `>SAMPLES+ZONES`. DATA wheel or PAGE picks a group, the right button goes in, the left button goes out.
  Inside a group, PAGE loops through that group's pages and GROUP jumps to the next group.
- **REC**: opens on the input meter. Right button = ARM: the take starts when the sound passes the threshold,
  or press GO (left button) or REC to start now. **REC = start/stop**: hold it and the take stops when you let
  go; tap it and the take runs until you tap again (the sample is cut to what was recorded, up to the
  SETUP length; stereo too since 0.51). Left button = SETUP (name, length, mono/stereo, pitch, threshold); home = back to
  the meter. After the take you land on the sample select page.
  ARM right after a take records it again **in its place**: to keep the take, give it a name of its own first.
- **Home key**: back one level (page → menu → HOME).
- **PLAY**: auditions the current sample when no program plays (no `*` on HOME).
- **Sample edit only plays the selected sample?** A stock quirk: before it drives you mad, press **EDIT** twice
  quickly and you jump back to multi mode (tip from Looney).
- **SYNTH** (any MIDI channel, all 0 = stock): the boot screen says `ROSETTA+ READY / SYNTH CC 20-25` when the
  extra code is in.

| CC | Does |
|---|---|
| 20 | **DRIFT**: each voice wanders in pitch like an old analog synth, up to ±20 cents |
| 21 | **DRIFT SPEED**: lazy (~2 s) to nervous (~0.25 s) |
| 22 | **DETUNE**: fixed per-voice detune spread, up to ±25 cents. Voices rotate, so every note is a bit different |
| 23 | **FILTER LFO**: how far the cutoff dips below where the program sets it, and comes back |
| 24 | **LFO RATE**: 0.03 to 10 Hz |
| 25 | **LFO SPREAD**: 0 = all voices together, 127 = every voice on its own phase (moving pads) |
| 26 | **REVERSE next to the picked effect** (any but OFF): its level, 0 = off |
| 27 | ... its length, 0.09 to 0.7 s |
| 28 | ... its feedback |
| 29 | ... an octave up: 64 and up = on |

- **FX on MIDI CC** (0.29, untested on hardware, any channel; requested by Hucky): the FX page follows, live.

| CC | Does |
|---|---|
| 102 | **TYPE**: 0-127 spread over the list's 35 places (OFF, 32 effects, 2 guests): value x 35 / 128, rounded down |
| 103 | **WET** 0-99 |
| 104 | **TIME** 25-200 % |
| 105 | **FB** 0 - the effect's own limit (REVERSE and REV HALL: the same FB as in the REV menu) |
| 106 | **RATE** 10-400 % |
| 107 | **IN**: the live input's send (sampling screen) 0-99 |
| 108 | **WILD**: 64 and up = on |

## Quick start (build your own disk)

You need: your own S2000 **OS 2.0** floppy as a Teledisk `.td0` or raw 1.6 MB image, **Python 3.10+** with numpy,
**[NASM](https://www.nasm.us/)** on PATH (or `$NASM`), a Gotek with **FlashFloppy**, and one **HFE template**
of an Akai HD floppy (e.g. your stock OS disk converted with the HxC Floppy Emulator software; every sector
is overwritten, only its track layout is used). For the sounds on the disk also
[AKAI-CD-ISO-MAKER](https://github.com/yuyoi/AKAI-CD-ISO-MAKER), cloned next to this repo (or `$AKAITOOL`).

```bash
mkdir build
python tools/td0.py s2kos2.td0 build/s2kos2.img
python -I tools/mkbaby.py build/s2kos2.img template.hfe build/S2K_ROSETTA
```

1. Copy `build/S2K_ROSETTA.hfe` to the Gotek's USB stick as `DSKA0000.hfe`, with `FF.CFG` set to `nav-mode = indexed`.
   Keep **one** image on the stick. To update a stick that has saved knobs on it, use
   `python -I tools/stick.py build/S2K_ROSETTA <drive>` instead: it keeps them.
2. Boot the S2000 from the Gotek. The dragon flies, then the HOME screen.
3. The disk also carries the ROSETTA ROM synth waves and programs (`tools/rompler.py`, 35 KB), the **RS DRUMS** kit
   (`tools/drumkit.py`, 353 KB) and a small **test kit** (CLICK, NOISE BURST, BEEP 1K). `ROMPLER=0`, `DRUMKIT=0` and
   `TESTKIT=0` leave them out. Only with all three at 0 it builds without AKAI-CD-ISO-MAKER.

Every patch checks the stock bytes first, so a wrong OS image fails loudly instead of building junk.

### Real floppy disk ✅ tested by the community

`build/S2K_ROSETTA.img` is a plain Akai HD floppy (1,638,400 bytes: 80 cylinders x 2 heads x 10 sectors of 1 KB),
and the extra code is read with the S2000's own floppy routine. **Confirmed on a real S2000 from a real floppy
(0.28) by OG SYSTEMS, with help from Looney Tune**, who released it as the "OG-s2000 v.028" floppy patch. Thanks!

What worked for them:
- **OmniFlop on Windows XP**, on a PC with a **native floppy controller** (USB floppy drives usually can't write
  this format). Format/Write (initialize) disk with the format **80/2/10x1024 akai s-series hd-disk 1600kb**.
- BIOS: **"Floppy 3 Mode Support" = Disabled**.
- Media matters: a **3M** disk worked, and 1 of 2 cheap disks did. Up to 0.53, a bad sector right after the OS file
  (cylinders 13-14), or a tool that only wrote the OS part, gives `ROSETTA+ FAILED / EXTRAS ARE OFF` at boot (the stock
  patches still work, but EFFECTS only has OFF). From 0.54 that part is inside the OS file, which fills cylinders 0-16: a bad
  sector there means it doesn't boot, so try another disk.
- A real floppy loads slowly: the OS and the dragon take a while (up to 0.53 "LOADING DISK..." too). A good boot then says
  `ROSETTA+ READY / SYNTH CC 20-25`.
- **SAV writes to the floppy**, so the write-protect slider has to be closed (writable) to save knobs.
  **⚠️ 0.25 - 0.53: put the Rosetta floppy back in before you turn SAV.** They write 1 KB onto whatever floppy is in the
  drive, so a sounds floppy loses a bit of a sample. From 0.54 it only writes onto its own floppy and says `ERR` otherwise.

Greaseweazle / KryoFlux should work too (they can write the `.hfe` directly) but haven't been reported yet.

### Personalities

`PERSONALITY=synth` (default): MULTI opens the SYNTH page, but on an S2000 with an EB16 it stays Akai's multi mode.
`PERSONALITY=sampler`: MULTI stays Akai's multi mode on every S2000 (for program / keygroup / MIDI channel setups),
banner `S2000 v0.xx SMP`. One stick per personality: swap the stick to swap the instrument (more personalities are
planned: docs/ideas.md).

```bash
PERSONALITY=sampler python -I tools/mkbaby.py build/s2kos2.img template.hfe build/S2K_ROSETTA_SMP
```

Put `DRUMKIT=0 TESTKIT=0` in front for a disk without the drums and the test sounds (1219 KB free instead of 791), and
`ROMPLER=0` too for one with no sounds at all (1263 KB free).

### Multi mode, key by key 🧪 emulator only

Akai's own multi mode, in the sampler build and on every S2000 with an EB16:

- **Parts:** MULTI, then PAGE once (`ASSIGN PROG`). The ring picks the part, the wheel its program. PAGE again = the part's MIDI channel and so on.
- **Name it:** MULTI, right button (NAME). The wheel picks the letter, the ring moves to the next one, right button (RENAME) keeps it.
- **A part's filter while the multi plays:** pick the part on `ASSIGN PROG`, press EDIT, then GROUP 9 times: `FILTER Freq Reso`. It starts on
  keygroup 1 (`KG 1`): flick the ring to the left and it says `ALL`. Now the wheel turns the whole sound's cutoff. The other parts keep
  playing. EDIT takes the part you picked last.
- **Save it:** SAVE, FLOPPY, then PAGE until `FL SAVE Multi`, right button (GO). At `Wipe disk first?` take SAVE, the right button: WIPE
  empties the whole disk, a boot disk's OS too. It saves the multi's programs with it, filter changes and all.

**Several programs at once without Akai's MULTI** (every build, Akai's single mode has always had it): programs with the **same number**
play together, each on its own MIDI channel.

- Pick the first program on HOME. EDIT, wheel to `PROGRAM`, right button. The wheel now picks which program you edit.
- PAGE ▲ once: `Pnum   MIDI chan`. Give the others the first one's number (left button = number, right button = channel, the wheel
  changes it) and each its own channel.
- **Hear them all while you edit one:** PAGE ▲ once more: `Edit monitor`, wheel to the left: `ALL`. On `SINGLE` you hear only the program
  you edit. Then back, and EDIT's other pages (filter, envelopes ...) work on that program while the rest keep playing.

**Delete files from a disk** (every build): SAVE, FLOPPY, then PAGE until `FL DELETE`. The wheel picks the file, right button (GO). At
`Del?` **GO is on the left**, the right button stops. It asks for the next file at once.

### Boot from SCSI: BlueSCSI, ZuluSCSI or a real drive 🧪 emulator only

No floppy, no Gotek, no extra parts: Rosetta and its sounds in one disk image. Asked for by **doktorhack** and
@conlannormington4659. Tested in the emulator with the S2000's own boot chip and a model of its SCSI chip, **not on a
real S2000 yet**: please report what yours does.

```bash
python -I tools/mkhd.py build/S2K_ROSETTA.img       # -> "HD50_512 ROSETTA nnnC.hda", 60 MB
```

1. Copy it to the root of the SD card and keep the name (BlueSCSI: `HD5` = SCSI ID 5, `0` = LUN, `512` = block size).
   The S2000 boots from **ID 5** only, so only one image on the card can have it.
2. Take the floppy out and switch the S2000 on. `DRIVE NOT READY!` on the way is normal; it ends with `ROSETTA+ READY`.
3. A hard disk's sounds don't load by themselves (stock behaviour): LOAD → HDSK → PAGE ▲ → GO → CLEAR.

- **You have an image with your sounds already?** `mkhd.py S2K_ROSETTA.img --into MINE.hda` writes a copy of it with
  Rosetta added, everything else untouched (an OS in volume 1 is replaced). `mkhd.py --check ANY.hda` says whether an image can boot, and why not.
- **Your sounds on a second image:** rename it to `HD4...` and pick it with GLOBAL → PAGE ▲ twice → DISK+SCSI → HDISK ID.
- **From the S2000 itself (0.53C or newer):** boot from the floppy once, then SAVE → HDSK → PAGE ▲ until **System** → GO →
  SAVE. The other button there, WIPE, erases the whole volume, the OS too.
- **SAV without a floppy:** turn SAV (it says `ERR`, that's fine: 0.54), then save the System as above. The knobs go along.

If it says `ROSETTA+ FAILED / EXTRAS ARE OFF`, it's one of these:
- the OS on the disk is **older than 0.31**: that one can't read its own extras from SCSI;
- **0.31 - 0.53, copied from the floppy with a disk tool:** the file comes out 280 KB long and has to be 320 KB;
- **0.31 - 0.53 with an ordinary floppy in the drive**, or an OS that was saved while HDISK ID wasn't 5.

The last two are fixed in 0.54, and `mkhd.py` makes a right one from any version since 0.31.

### 90s sample CDs from an SD card (ZuluSCSI / BlueSCSI)

The S2000 loads Akai sample CDs over SCSI, and a SCSI emulator on an SD card stands in for the CD-ROM drive
(shown in [this video](https://youtu.be/C1tYM40dhmA) with a ZuluSCSI RP2040 mini):
- Copy the CD **ISO images** (Akai S1000 / S3000 format CD rips; there are hundreds online) to the SD card, named
  as a CD-ROM on a free SCSI ID per your emulator's manual (both use a `CD` + ID prefix, e.g. `CD3.iso`). Keep
  clear of the S2000's own SCSI ID (GLOBAL → DISK+SCSI, LOCAL SCSI ID, 6 by default).
- On the S2000: LOAD, pick the SCSI ID, then the partition / volume, and load.
- Your own WAVs: [Akai CD ISO Maker](https://github.com/yuyoi/AKAI-CD-ISO-MAKER) builds S1000/S3000 CD images
  from WAV / SFZ / SF2. Mac + PiSCSI users: Hucky's [S2000 Bridge](https://michaelsanois.github.io/s2000-bridge/)
  slices on the Mac and sends programs straight into the S2000 (works with Rosetta's recording and FX).

## Build your own features (the extra 64 KB)

The menu code (`src/rosetta_menu.asm` and friends, 5.5 KB) is nearly full, so new features go in the **hi code** (nearly
full up to its knobs' block at 4000:4800; the live reverse's memory starts right after that, at 4000:4C00):

- From 0.54 the hi blob is the tail of the OS file: the boot chip leaves it at 9000:0000 and the boot dragon
  (`src/s2k_dragon.asm`) moves it to 4000:0000. `src/rosetta_load.asm` (480 B, in free space before the dragon) checks the
  `RSHI` magic, then calls the blob's tick on every main-loop tick. Only when the blob isn't there (LOAD, type System) it reads
  it from the disk through the OS's own raw read (`1F50:00BB`). Popups: LOADING / READY / FAILED.
- `src/rosetta_hi.asm` hooks the OS **at run time** from a patch table (segment, offset, stock bytes, new bytes);
  every stock byte is checked first, so nothing points at the hi code unless it really loaded. The OS calls fixed
  slots in the blob's header, so a new build can be sent in live: `py -3.10 tools/hiload.py` (SysEx, ~2 s).
- Hooks used so far: pitch (`2345:5611`, semitone × 256 before the exp table, so cents add linearly), filter
  target (`2345:59CD`, log 0-FFF, the chip glides to it every ~15 ms), MIDI CC (`2B9D:01AE`). The note-on
  path, voice table and chip registers are in `docs/FINDINGS.md`; ideas in `docs/ideas.md`.
- Timing: the OS tick `[73DA]` is **0.511 ms** on hardware (1957 Hz).
- The live input path, the DMA channels and the voice-chip registers as used (incl. two traps: a 0 written to the
  volume register keys the voice off, and big envelope steps never move) are in `docs/FINDINGS.md`.
- `tools/lrsim.py` runs the live-reverse engine's real machine code in unicorn against a simulated ADC ring and
  DMA pointers and checks every mode against numpy. It caught three bugs before they reached hardware.
- The emulator can run the whole thing: `s2k_ui.py` uses the build's `.img` as the floppy (`S2K_DISK`,
  `S2K_DISK_AT` to insert it after the OS's boot-time disk read so notes play).

## Also in the box

- `tools/s2kfx.py`: the PC side of the **FX lab** (SysEx `F0 7D 53 ...`): `ping`, `peek`, `poke`, `outw`, `sel`
  (pick an effect), `load` (tap tables), `note`, `rec`. `tools/irmeasure.py` and `tools/demo.py` measure and record.
  `tools/hiload.py` hot-loads the hi code. Set `MIDI_OUT`, `MIDI_IN` and `AUDIO_IN` at the top of `s2kfx.py` to your own
  interface first. They need `mido`, `python-rtmidi`, `sounddevice` and `soundfile`.
- `tools/s2k_emu.py` + `tools/s2k_ui.py`: a unicorn emulator that boots the real OS to the main screen and presses
  keys (`seq`, `fxcheck`, `pagewalk`, `isrcheck`, ...). Needs `unicorn` and `capstone`.
- `tools/x86dis.py`, `tools/sweep.py`: V53 disassembly helpers (code map, port map, xrefs).
- `tools/td0.py`, `tools/hfe.py`: Teledisk and HFE converters (HFE overlay with CRC check on read-back).
- `tools/stick.py`: writes a build to the Gotek stick (checks for `FF.CFG`), keeping the knobs saved on it.
- `docs/FINDINGS.md`: the lab notebook (hardware map, code map, sound engine, build history).
- `docs/menu_design.md`: the menu redesign plan. `docs/pagewalk.txt`, `docs/ui_tree.txt`: stock UI maps.

## Walls we hit

Notes for anyone hacking an S2000 / S3000-family sampler (L7A1045 voice chip, V53 CPU). Details in
[docs/FINDINGS.md](docs/FINDINGS.md).

- **The boot ROM starts only 256 KB of OS.** No room left for big features. Way round: a tiny loader in the OS
  reads more code from the boot floppy into CPU RAM the OS never uses (0x40000-0x4FFFF), after boot. From 0.54 it doesn't
  even have to: the boot ROM does *load* a longer file, it just leaves the rest at 0x90000, and the boot dragon picks it up
  there (doktorhack's push: "move the 64 KB inside the firmware"). The same way from floppy and from SCSI.
- **There's no FX chip without the EB16 board**, but the voice chip has a delay engine (one 1.49 s line, 30 taps)
  that the stock OS barely uses. We mapped it from a PC: SysEx backdoor + noise burst + deconvolution.
- **One delay line = no series allpasses.** The reverbs are multi-tap and sound metallic. Real smooth reverbs need
  a DSP board in the EB16 slot ([hw/smart_eb](hw/smart_eb/README.md)).
- **The filter is fixed: one resonant low-pass per voice, no hidden modes.** We poked every filter register on hw:
  the undocumented second bank (ports E0h-E4h) changes nothing, and reg 6 word 2 is the filter's internal state
  (writing it = loud stuck rumble). Filter "flavours" can only be movement (curves, envelopes); real character
  means analog filters on the 8 individual outs ([hw/ib208_clone](hw/ib208_clone/README.md)).
- **Loops need the wave on both sides.** The interpolator reads 6-9 samples past a loop end and a few before the
  loop start after the jump. A single-cycle loop with other data around it in sample RAM clicks every loop
  (our rompler "crackled"). Store some of the wave before and after the loop.
- **Moving delay taps crackle (fixed in 0.37C - 0.44C, by ear on hardware).** Chorus-type FX crossfade two taps between neighbouring delays. Same-value
  writes, small gain steps and 1-2 sample moves are clean one by one, yet the running LFO clicks on held chords.
  Writing a pair's lengths first and both gains back to back halved it. Hunt plan: [docs/crackle_hunt.md](docs/crackle_hunt.md).
- **The CPU is slow for audio.** A per-sample loop over 44.1 kHz eats ~80 % of the V53. Live reverse moves
  chunks with string instructions instead (~40 %) and has ~12 ms latency; no multiplies per sample.
- **Sample-RAM DMA disturbs the even voices** (it rewrites their start-address high bits). Rosetta plays its own
  voices on odd numbers.
- **Writing the floppy:** the OS has a raw sector read; flipping two immediates (DMA mode, FDC command) for one call
  turns it into a write. That's how SAV keeps knobs on the boot floppy.
- **Lab hygiene:** a SysEx poke into RAM must use addresses from the build that's running. A poke from an older
  build's symbol map hung the sampler once.

## Status: work in progress 🚧

It boots, and the FX, menus, sampling and synth layer work on a real S2000. Expect rough edges.

**⚠️ 0.29 - 0.31 are UNTESTED on hardware** (emulator only, hardware test pending; 0.30 booted fine on a real S2000 from a floppy). If you want proven, use 0.28.
- 0.29: FX on MIDI CC 102-107; TIME / FB / RATE edits no longer mute the taps (the steppy crackle).
- 0.30: **effect slots**: 8 combo effects (ECHO+CHO, PING+CHO, ECHO+FLG, DUB+JUNO, DUB+FLG, PING+JNO, RESO+JNO,
  TAPE+RES) in the EFFECTS cycle after RESO (idea: Looney Tune). Reverbs don't combine: they use all 30 taps.
  Combos with CHORUS / FLANGER / JUNO / TAPE carried the held-chord crackle up to 0.36C. Plus `PERSONALITY=sampler`
  (stock MULTI back) and the sample-CD-on-SCSI how-to.
- 0.31: **boot from a SCSI hard disk** (BlueSCSI / ZuluSCSI / real drive), no Gotek needed: see above.
- 0.32: **WILD** on the FX page (scroll right past RATE; MIDI CC 108, 64+ = on): TIME / FEEDBACK / RATE moves stutter and glitch again like 0.28 (Looney Tuney missed the wildness after the 0.29 smoothing). A `!` after RATE shows it is on. Untested on hardware.
- 0.33: **SHIMMER on the input**: the live reverse (SAMPLE page, EFFECTS, a REV type) gets a 5th page, **DIR REV / FWD**. FWD plays each chunk forwards instead of backwards; with OCT +1 that is an octave-up pitch shifter on your guitar, and FB sends it round again so the octaves climb (the chip's reverb of the REV type on top). LEN sets the grain (short = smoother). Saved with SAV; older saved knobs still load. Checked in tools/lrsim.py, untested on hardware.
- 0.34: **KEY FX**: every key gets its own effect amount. On the EFFECTS page, scroll past WILD to **KEY**: play a key, turn the wheel: **WET** (follows the page, every key starts here), **DRY** (no effect on that key) or its own level **1-99**. Kick dry, snare drenched, hats at 20: one program, one effect. Works on held notes too. One table for all programs. The next field, **SAVE KEYS** (turn the wheel), writes it to the floppy with the knobs, so it comes back at boot. Measured on hardware: DRY = no echo at all, the dry note untouched.
- 0.34 fix: **WET above 50 made the effect quieter** (the chip's send level is a signed byte: WET 99 was almost silent). WET now rises all the way: 99 = the stock S2000 send, 50 = 6 dB less. The FX page starts at WET 99 (sounds as before at boot). Same fix for the REV feedback (FB past 50 faded and flipped).

- 0.36C : after a **TIMESTRETCH / RESAMPLE** the new sample is the selected one when you leave those pages (stock goes back to the old one, so the result looked lost). The **SYNTH** page got a 5th page: **CHN**, the program's MIDI channel (OMN, 1-16). Both reported by Looney Tuney. Emulator only so far.
- 0.37C: **the crackle of the moving effects** (CHORUS, FLANGER, JUNO, TAPE and the combos): the taps now move every tick, in step with the chip's sample clock. ✅ By ear on a real S2000 (1 unit): a very mild crackle is left on loud sounds, maybe just overload ([how we found it](docs/crackle_hunt.md)). Also: **TIME / FEEDBACK** changes glide instead of jumping, and the old effect **fades out** when you pick another.
- 0.37C: **notes no longer stutter when you scroll through programs**. The stock OS counts to 65536 and does nothing else at every program change, while your notes wait. Now only when there is something to wait for. Emulator-tested.
- 0.37C: **a keyboard on MIDI IN keeps working while SysEx goes over SCSI** (the stock OS goes deaf), so you can play while you move the phone's knobs. Emulator-tested.
- 0.37C: after a quick power off / on, the S2000 could keep running the last build's extra code from RAM. It now always reads its own from the floppy.
- 0.38C - 0.41C: **turning TIME** glides the delay taps instead of making a hole at every step, and the taps move when the sound chip isn't reading them. ✅ on hardware.
- 0.39C: **303 knobs**: CC 74 / 71 / 12 / 75 (cutoff, resonance, envelope, decay) move notes that are already sounding, per channel, and CC 65 slides. With a **303 bass line page** on the phone (`/303`). 🧪 Tested in the emulator and measured; nobody has judged it by ear yet.
- 0.42C: **REVERSE** loops without a seam. ✅ By ear on hardware: no clicks.
- 0.43C: **the reverbs** cross over to new places when TIME moves, two taps at a time. ✅ ROOM by ear on hardware: no clicks.
- 0.44C: **WET** moves in steps 16 times finer, and the effects fade on and off. ✅ On hardware: switching went from -11 to -30 dB (loudest click against the tone). By ear most effects are clean; TAPE has a slight click left, CHORUS a slight one when TIME turns above 100.
- 0.45C: CHORUS and TAPE wobble no deeper above TIME 100, which is where CHORUS's clicks came from. Runs on a real S2000 as part of 0.46C; not judged by ear yet.
- 0.46C: **swapping effects** fades 4 to 8 times gentler. ✅ On hardware: the loudest swap went from -30 to -35 dB, ROOM to OFF is 13 dB quieter. Not judged by ear yet.
- 0.47C: **six new effects**: CHORD (rings a C major chord out of drums, noise and low notes; TIME tunes it), ENSEMBLE, GATED, SLAPBACK, RHYTHM, RADIO. ✅ On hardware; not judged by ear yet. With 30 places in the list instead of 22 (35 since 0.50C), CC 102 finds each one at another value.
- 0.47C: **guest effects**: the phone sends more of them into two free slots at the end of the list (`/knobs`, Effect, More effects): 14 so far, about a quarter of a second each. They are gone after a power-off. ✅ All 14 on hardware. How to make your own: [FINDINGS](docs/FINDINGS.md#guest-effects-047c).
- 0.48C: **switching effects** again: the send fades in finer steps. ✅ On hardware: the loudest click of six switches went from -30 dB (0.44C) to -40 dB.
- 0.49C: **RESAMPLE on board**, no cable: press, play, press again and the S2000 files what it played as a new sample "RESAMPLE nn" (mono, the sound before the effect; echoes' repeats are in it, reverb and chorus aren't). The button is on the phone's pads, XY, SPACE, KNOBS, 303, DRUM MACHINE, ANALOG, MOD MATRIX and JUNO pages. ✅ On hardware: a 4.2 s phrase came back as a sample with the same notes.
- 0.49C: **DRIVE**, a new effect: the effect line's own hard clip, with a boost in front. FEEDBACK = gain (0 to +20 dB), RATE = blend (the phone calls it Blend), WET = how hard the notes hit it, TIME = tone. On notes it is a parallel drive (clean + grit). On the **guitar** (the SAMPLE page) it is fully wet: picking DRIVE turns IN up and the clean monitor off. ✅ On hardware, and judged by ear on a guitar.
- 0.51C: **ABORT works on long takes** (thanks OG SYSTEMs): the stock OS only looks for the right soft key between the 16 steps of a take, so on a 54 s take a press in between was lost. Now it is seen on every pass of the record loop and the take ends at once. 🧪 emulator: a 20 s take aborts within 0.5 s (0.50C keeps recording).
- 0.51C: **REC stops stereo takes** early too (mono already could). 🧪 not tested anywhere yet: the emulator can't record in stereo.
- 0.52C: **drums on MIDI channel 10** (thanks OG SYSTEMs): notes on channel 10 always play **RS DRUMS**, next to whatever program is selected, so a bass line on channel 1 and drums on 10 play together (the PC's 303 + DRUMS pages, a drum machine, the phone). A picked program of your own on channel 10 or OMN wins. Picked itself, RS DRUMS answers on channel 1, and on every channel once a note has come in on channel 10. ✅ On hardware (1 unit): all 8 drums play on channel 10.
- 0.50C: **KEY REC**: on the sampling screen press ARM, hit a key on your MIDI keyboard and make a sound: the take lands on that key, in a new program of its own, "KEY REC nnn". Hit the next key and go again (14 keys = 14 samples). EXIT, then HOME when you're done. 🧪 emulator only so far.
- 0.50C: **Multi stays on** (thanks Looney Tuney): the home / back key is the stock SINGLE key, so every trip back to HOME switched Multi play off, and after EFFECTS and back a multi played one sample. Now only back on HOME itself leaves Multi, and HOME shows `MULTI` while it's on. The normal build's MULTI key (the SYNTH page) no longer switches Multi play on behind it, so Multi play is for the sampler build (`PERSONALITY=sampler`) and the song player. 🧪 emulator only so far. ⚠️ With an EB16 fitted this broke Akai's MULTI: fixed in 0.54C.
- 0.50C: **RS DRUMS**, program 10: the trailer's drum kit on the GM drum keys, for the DRUMS page. WAVs in `sounds/rs_drums/`.
- 0.50C: **LO-FI, 8 BIT, CRUSH, DECIM**: a bit crusher and a decimator, fully wet, about 28 ms late. TIME = the sample rate, RATE = the bits, WET = how hard the notes hit it. ✅ On hardware: as loud as the clean note, no late pieces.
- 0.50C: the boot screen says 0.50C (every 0.49 test build said 0.49C).
- 0.53C: **SAVE OS** (SAVE, type System) saves an OS that boots again. Before, the saved one crashed after the dragon. 🧪 emulator only.
- 0.54C: **one OS file for floppy and SCSI** (thanks doktorhack): the extra code is part of the OS file and comes in with it, so there is no `LOADING DISK...` any more, and a copy made with a disk tool boots too. 🧪 emulator only.
- 0.54C: **SAV only writes onto its own floppy**. Before, it wrote 1 KB onto any floppy that was in the drive, a sounds disk too, and said OK. With no floppy or a write-protected one it now says `ERR`. 🧪 emulator only.
- 0.54C, fixed (all 🧪 emulator only):
  - **The program you see on HOME is the one that plays** (thanks Looney Tuney): after power-on, after a load with CLEAR, and after you
    gave it another number or deleted it. Before, HOME stood on a number no program had (36, or the old one), and until you turned the
    wheel every key played one bare sample, everywhere but in EDIT. Akai's own OS does that too.
  - **SAVE, type System, with an effect on** made a disk that hangs at power-on when it was CHORUS or another moving one. Now it boots, with effects OFF.
  - **ARM** deleted a sample: the one you had looked at last on the sample pages. Now the take gets a new name ("REC nnn"), and only ARM right after a take replaces that take.
  - **ABORT** armed the next take again, about 1 press in 5.
  - **SAVE KEYS and SAV** wrote the floppy once per click of the wheel. Now once, until you move the cursor.
  - **DRIVE** on the sampling screen left IN at 99 for every other effect, and RATE at 99.
  - **Live reverse** fell out of time, and now and then played old sound, when a chunk was too long for its memory (slow tempo, OCT +1).
  - **F of REVERSE and REV HALL** is the REV menu's FB everywhere, up to 99. Before, turning T dropped it to 0.
  - **A DRY key** was silent with LO-FI, 8 BIT, CRUSH and DECIM.
  - **In stereo** a tap on REC had to be twice as quick as in mono, and KEY REC ended a take after half the silence.
  - HOME shows the effect's new name at once when it is picked over MIDI.
  - **With an EB16 fitted, MULTI plays as a multi again.** 0.50C to 0.53C opened Akai's MULTI pages there, but every channel played the
    one program on HOME. (The sampler build was fine.)
  - **The ring round the big knob** goes to the next knob on Rosetta's own pages. Before, it turned the value, like the wheel.
  - **DEL and EDIT on the S2000 hit another program** than the one on its screen when a phone page or Rosetta PC had just read that
    one. The wheel on an edit page did too, and samples the same way. Akai's own OS does this with any editor. Builds up to 0.53C still do:
    close the page before you DEL or EDIT on the S2000.
- Phone pages, fixed along with 0.54C (all 🧪 browser + emulated S2000 only):
  - **303**: SLIDE ran backwards, its top was the shortest slide. A riff on the S2000 plays on while you open another page, like the
    drums do; RUN on the 303 page stops it. Its knobs stay when another phone closes its page.
  - **SOUNDS**: a kit too big for the S2000's memory made the page wait 3 minutes. Now it says so at once. It also says when it is
    safe to switch off, and a power cut no longer leaves a broken kit in the list.
  - **KNOBS, ANALOG, JUNO, MOD MATRIX, 303**: when a program was deleted or loaded on the S2000 while the page was open, the
    next turn went into another program. Now the page finds the right one again, or says that it is gone.
  - **JUNO**: the ENV slider works on every program, and UNDO ALL also takes back the chorus, DRIFT, DETUNE and the LFO.
  - **MOD MATRIX**: ENV 2 into the filter works on programs from S1000 disks too. The page fits a narrow phone.
  - **SPACE**: GIVE BACK gives every sound its own number again, also when the list has changed, and names the ones that are
    gone. However you leave the page, the pads sound in the middle again, at full volume and in tune.
- **Rosetta PC 0.66**: new on MAKE ISO: **Receive from sampler** takes programs and samples out of the S2000's memory and makes an Akai
  disc of them (Looney Tuney's idea). And a SEND from ISOS could overwrite another program in memory, mostly RS DRUMS: that and many
  smaller things are fixed: [the list](pc_app/README.md). 🧪 emulated S2000 only, but Receive has read a real one too (1 unit).
- Tool: **`tools/mkhd.py`** makes a bootable disk image for BlueSCSI / ZuluSCSI, or puts Rosetta into yours. 🧪 emulator only.
- Tool: **`tools/hotswap.py`** puts a new build into a running S2000 over the panel's Wi-Fi in about a minute, no floppy. A power-off brings back the one on the disk. ✅ on hardware (1 unit), used for 0.38C to 0.49C. It only swaps Rosetta builds whose files you have. Press HOME once after it.

### The colour screen + phone panel: 🧪 partially tested

An ESP32-S3 and a 2.79" colour screen in place of the old LCD, wired to the empty internal SCSI holes. It shows the
S2000's text live and in colour, and serves a web page with pads, keys, the wheel and the menus for your phone.
One prototype exists. Firmware: `hw/colour_screen/firmware/s2000_panel`, wiring: [WIRING.md](hw/colour_screen/WIRING.md).

| Part | State |
|---|---|
| Rosetta **0.36** boots and runs on a real S2000 | ✅ on hardware, but only **2 clean cold boots** counted so far since the fix for a boot crash; it still carries the debug code for that |
| **0.54C** (what this repo builds now) | 🧪 one OS file for floppy and SCSI, and the fixes above, pass in the emulator; not run on a real S2000 yet |
| **0.53C** (commit `533ebd7`) | ✅ the newest one that runs on a real S2000 (1 unit, from a Gotek). Drums on channel 10 and the phone's MIDI tested there; SAVE OS, KEY REC, ABORT on long takes and Multi staying on only in the emulator, stereo STOP nowhere yet |
| **0.49C** (commit `61501a3`) | ✅ on a real S2000 (1 unit, put in over Wi-Fi; RESAMPLE and DRIVE tested there) |
| **0.44C** (commit `3755563`) | ✅ the same way, and judged by ear |
| **0.37C** | ✅ booted from the floppy on a real S2000 (1 unit, first boot 2026-12-20) |
| **Headless**: no colour screen, the S2000 keeps its own one and a single light shows how it goes ([HEADLESS.md](hw/colour_screen/HEADLESS.md)) | 🧪 compiles, the light's logic passes on a PC. Not run on an ESP32 yet |
| **Knobs on the phone** (`/knobs`): program sliders over Akai's own SysEx, effect sliders, saved sounds | 🧪 every slider tested against the emulated S2000. On a real S2000 so far: reading the sounds and effect settings over Wi-Fi |
| **ANALOG** (`/analog`): the program as a patchable synth in the 303 look: VCO, VCF, VCA, pan, two envelopes, two LFOs. Every knob is a setting of the program, every patch cable one of the 14 routes the S2000 has in each program | 🧪 every knob and cable tested against the emulated S2000 (real drags). On a real S2000 so far: reading |
| **Mod matrix** (`/mods`, Looney Tuney + OG SYSTEMs): those 14 routes as one grid (wheel, bend, aftertouch, velocity, key, LFOs, envelopes into pitch, filter, volume, pan, LFO 1), with quick starts | 🧪 tested against the emulated S2000. On a real S2000 so far: reading |
| **Scopes** (`/scope` + a SCOPE screen and screen saver on the panel, OG SYSTEMs + Looney Tuney): all voices on top, 16 / 8 / 2 / 1 MIDI channels below. Notes and loudness come from the S2000's voices, the wave shapes are drawn (no audio input) | 🧪 the S2000's voice table read over Wi-Fi on hardware; not yet watched with notes playing |
| Panel: live text, pads, buttons, wheel, menus, 8 colour themes, updates over Wi-Fi | ✅ on hardware (1 unit) |
| Starting with the old LCD unplugged | ✅ on hardware; needs a patched boot chip (`tools/bootrom.py`, from a dump of **your own** chip). Otherwise leave the LCD plugged in |
| Panel as a SCSI hard disk: 4 MB, kept without power | ✅ on hardware (1 unit): loads, and saves from the S2000 that read back bit for bit. New, tested on a PC only: a power cut while it is being kept leaves the old drive or the new one, never a mix (an empty one if almost the whole drive changed at once) |
| **Sounds from the phone** (`/sounds`): pick WAV / MP3 / M4A files, they become a kit or a keyboard sound, and the S2000 loads them by itself. 621 KB took 12 s | ✅ on hardware (1 unit) |
| **Faster SCSI**: about 530 KB/s while data moves, about 370 KB/s with the S2000's own pauses (was 277 / 205) | ✅ on hardware (1 unit) |
| **HOLD** on the pads: a pad rings on until the next hit | 🧪 on the panel (1 unit); its notes checked on a PC |
| **A whole Akai sample CD over Wi-Fi**: `python tools/cdserve.py <panel address> "My CD.iso"` on a computer, and the panel is that CD (read only) until you stop it. Then your own 4 MB drive is back | 🧪 tested from the PC only: 4 MB of a 517 MB CD read through the panel at 850-890 KB/s, every byte right. No S2000 has loaded from it yet |

- **The panel's Wi-Fi has no password** and its page takes firmware updates from anyone who joins. Set `WIFI_PASS` in
  `config.h` (8+ characters) before you build.
- It means soldering inside the sampler. P11 hole 26 carries about 5 V and must never touch an ESP pin.
- Want proven, with no soldering? Use 0.28, from the [Legacy repo](https://github.com/yuyoi/Akai-S2000-Rosetta-OS-Legacy).

**The moving FX** (CHORUS, FLANGER, JUNO, TAPE) crackled on held chords up to 0.36C ([Walls](#walls-we-hit)). That is fixed.
By ear on a real S2000 (0.44C) most effects are clean, also while you turn the knobs; what is left is a slight click in TAPE, and in CHORUS when TIME turns above 100.

**Planned:**
- SYNTH page modes: FAKE FM and WAVETABLE (move a voice's loop through a table); unison.
- A SAMPLE menu: LOOPER, MPC and KEYBOARD modes.
- Live reverse: follow MIDI clock, a lower-latency fill from the timer interrupt.
- Freeze / resonator / shimmer effects, tempo-synced echo, denser and modulated reverbs.
- Quick jobs (load → audition → assign in a couple of presses), stereo hold-to-record.
- 8 individual outs: an open IB-208P clone ([hw/ib208_clone](hw/ib208_clone/README.md)).
- 💡 **Wi-Fi OUT** (idea by JunksSmithWizard, not tested yet): an ESP32-S3 (or RP2040) on the IB-208P header sends the 8 individual outs into your DAW over Wi-Fi, no audio cables ([hw/wifi_out](hw/wifi_out/PLAN.md)).

Ideas, bug reports and test results are very welcome: open an issue or come to the
[Rosetta Discord](https://discord.gg/R3CQkFdRtf).

## Legal

Not affiliated with or endorsed by Akai Professional or inMusic. "Akai" and "S2000" are trademarks of their
owners. This repo contains **no Akai code or data**: you build from your own OS 2.0 disk, and the test-kit sounds
are synthesized. Build at your own risk; always keep your stock OS disk.

License: MIT (see `LICENSE`).

---

**Thanks for enjoying, and God bless you!** — JSW
