# Rosetta PC

Two programs, both over the SCSI cable only (the same channel MESA uses), no MIDI cable, no colour panel needed:

- **Rosetta Panel** (`rosetta_panel_32.exe`, Linux: `rosetta_panel`): every page of the colour panel, in the PC's own browser.
- **Rosetta PC** (`rosetta_pc_32.exe`): one window, no browser: the front panel and the colour panel's pages, drawn as a Windows XP app.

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

And the colour panel's pages, drawn by the app itself (tabs along the top), all over the same SCSI cable:

- **KNOBS**: filter, both envelopes, vibrato, loudness, velocity, pan, tune of a program, all keygroups or one. Undo all.
- **ANALOG**: the program as a modular synth: drag patch cables from the outputs (LFOs, envelopes, velocity, key, wheel,
  bend, aftertouch...) to the inputs (pitch, filter, volume, pan, LFO 1). Click a plugged input to pull its cable.
- **MODS**: the same 14 routes as one grid: a source button (click = next, right-click = the one before) and an amount.
- **SPACE**: animals call around you (pan before each note, farther = quieter); a car, train and plane fly by with live pan,
  volume and Doppler bend. A simpler version of the phone page: no places, scenes or recorded paths.
- **303**: a 16-step bass line (note, tie, rest, octave, accent, slide) with TUNE, CUTOFF, RESO, ENV MOD, DECAY, ACCENT, TEMPO;
  4 patterns, NEW RIFF. Slides and the knobs need Rosetta 0.39C+ and an RS program. While the 303 plays, the program it plays
  has the slide setting of the phone page (Mono Legato on, glide rate 40): one note at a time, and a slide goes on in the same
  voice. STOP, another program or closing the app gives the program its own setting back. Press STOP before you SAVE the
  program on the S2000, or the slide setting is saved with it.
- **DRUMS**: 8 tracks x 16 steps (kick on C1 = 36 ...), accent and soft steps, tempo, swing, mute. Starts on MIDI channel 10 (0.61): with Rosetta 0.52C+ the S2000 plays RS DRUMS there next to the selected program, so the 303 on channel 1 and the drums play together.
- **SCOPE**: the S2000's 32 voices read from its memory, all of them and per MIDI channel (Rosetta 0.49J+). Notes and
  loudness are real, the wave's shape is drawn.
- **PADS** (new in 0.6): the phone's 16 pads. Banks A..D from C1 up, FULL LEVEL, 16 LEVELS (the last pad's note at 16
  loudnesses), HOLD. Higher on a pad = louder. Keys Z X C V / A S D F / Q W E R / 1 2 3 4 are the four rows, Shift = full.
- **XY PAD** (new in 0.6): two CCs at once, sideways and up (FX wet, time, feedback, rate, input, synth CC 20..25, mod wheel,
  volume), and the program's effect above it (CC 102, the list read from the S2000).
- **RESAMPLE** (new in 0.6, on PANEL and PADS): Rosetta 0.49+ records what the S2000 plays into a new sample "RESAMPLE nn",
  press again to stop. The phone's round button.
- **ANALOG: Save patch / Load patch** (new in 0.6): every knob, cable and amount of the page as a `.rpatch` text file in the
  `patches` folder next to the program. Load puts it on whichever program is picked.
- **ISOS** (new in 0.6): Akai sample CDs (S1000 / S3000: `.iso .img .bin .nrg .tao`) in the `isos` folder next to the program,
  or dropped on the window (remembered, not copied; a right-click takes one off the list, the file stays). Pick a disc, a volume, tick programs and samples (a program ticks the
  samples it uses), SEND: only those go to the S2000, over the same SCSI cable. WAV files dropped on the window go the same
  way (16-bit, up to 47 seconds at 44.1 kHz; stereo is mixed to one sample; 88.2 kHz and faster goes over at half the rate or less; a WAV
  plays once: its own loop doesn't come along here, MAKE ISO keeps it). They land in the S2000's memory
  only: SAVE there keeps them. What has the same name there is replaced. A program keeps its number unless another
  program has it: then it gets the next free one, and the text at the bottom says which.
- **JUNO** (new in 0.62): the program as a Juno-style front panel: LFO (rate, delay), DCO (LFO, drift, detune; WAVE picks an RS
  program, RANGE 16' 8' 4'), VCF (freq, res, env, LFO, key), VCA (level; ENV or GATE), ENV (A D S R), CHORUS OFF / I / II /
  I+II (Rosetta's JUNO effect), MAKE JUNO for a starting sound, a red LED number and a display that show what moved.
  JUPITER (top right) lays the same program out like a Jupiter: ENV-1 for the filter and ENV-2 for loudness on their own,
  VCO-1 = the wave, VCO-2 = FINE (Rosetta's detune) + RANGE, MAKE JUPITER, and an ARPEGGIO (UP, DOWN, U&D, RANDOM, RANGE
  1-4, RATE 40-240 BPM, HOLD latches the keys you click) that plays the keys held on the page or the computer keys.
  Not on an S2000: the high-pass filter, oscillator sync and cross-mod. The phone has the same page at /juno.
- **MAKE ISO** (new in 0.62): WAV files in, an Akai CD image out (S1000 format), written the same way as the Akai CD ISO Maker,
  with two differences: programs get numbers from 11 up (Rosetta's own sounds have 1 to 10), and samples without a note get a
  key each. Drop WAVs on the window or Add WAVs: any rate (made 44.1 kHz), 8 to 32-bit or float, mono or stereo (an L
  and an R sample panned apart), the file's root note and loop come along, else a note in the name (PIANO C3) sets KEY, else
  it gets the next free key from C3 up. MULTISAMPLE (each sample on its keys around its KEY; up to 4 on the same KEY = velocity
  layers, a stereo file counts as two), DRUM KIT (C1 up, played to the end)
  or ONE EACH (a program per sample). MAKE ISO saves it in the isos folder and puts it on ISOS, ready to SEND or burn.
  One volume: 126 files and 60 MB at most, one sample 3 minutes 10 seconds (16 MB).
- **Receive from sampler** (new in 0.66, a button on MAKE ISO, asked for by Looney Tuney): the way back, S2000 to PC. It lists the
  programs and samples in the S2000's memory, Akai's own OS 2.0 too. Tick what you want; a program ticks its samples. MAKE ISO puts
  them on an Akai CD image as they are, with their loops, tune and keygroups (one S3000 volume: 510 files and 60 MB at most, one sample 16 MB). It
  lands on ISOS: SEND puts it back, or the S2000 LOADs it from a CD or a SCSI disk emulator. PUT SAMPLES IN THE LIST brings the samples
  into MAKE ISO's list instead (it holds 125), for a MULTISAMPLE, a DRUM KIT or ONE EACH. MULTIs and effects stay in the S2000. Nothing in
  the S2000 changes, and notes play on meanwhile. On Akai's own OS and on a Rosetta before 0.54 its edit pages stand on another
  program and sample afterwards: pick yours again before you edit or delete. ✅ on hardware (1 unit, 0.53C, through the colour panel): all 10 programs and 36 samples of
  its memory, 0.5 MB in 56 s, and STOP halfway. 🧪 through a real SCSI card nobody has tried it yet. The S2000 itself gives about 100 KB a second, so it
  should be up to ten times faster there.
- **SAVE RACK / LOAD RACK** (new in 0.65): one small text file (.rrack, in the rack folder next to the exe) keeps the whole rack: all 4 303 patterns, one set of 303 knobs, length and channel for all of them, the drum grid with its mutes, level and channel, tempo and swing. The app also saves the rack by itself, 10 seconds after a change and when it closes or Windows shuts down, and brings it back when it starts, so your patterns are still there next time, also after a crash. MAKE ISO: the button says "Add samples first" until there are samples.
- **RACK** (new in 0.64, asked for by Looney Tuney and OG SYSTEMs, ReBirth style): the 303 and the DRUMS in one rack on ONE clock. PLAY starts both on step 1, one TEMPO and one SWING for both, so they never drift apart; each unit has its own ON, channel, level and its steps right there (EDIT jumps to its own page). **SYNC**: MASTER = the rack's own clock, and CLOCK OUT sends it (24 ppqn, START / STOP) to a MIDI out so other gear follows; SLAVE = follow a MIDI in (a DAW through loopMIDI, a drum machine): START, STOP, CONTINUE and song position, and it keeps the host's place while stopped, so PLAY joins in time. Tested with a simulated MIDI clock (steps land on the 16ths, swing and song position right); not yet with a real DAW or drum machine.
- **Fixes in 0.63**: ticking a program on ISOS ticks its samples on S3000 discs too (only S1000 did). Picking a program in
  the list (ANALOG, KNOBS, MODS, JUNO) now also selects it on the S2000, and the list follows when the S2000's own screen
  picks another; JUNO's wave buttons picked the program one up. ANALOG: Undo (the last change; a cable or a loaded patch
  comes back as one step) and HOLD (a key rings until you press it again). 303 and DRUMS: a LEVEL knob. The S2000's MIDI box
  over SCSI holds 48 bytes: when it fills, the app now waits for room instead of dropping a message (likely why the drums and
  bass glitched more over time; not proven on a real S2000 yet).
- **Fixes in 0.66** (tested by real clicks against the emulated S2000, not on a real one yet):
  - SEND: a program could overwrite another one in memory, mostly RS DRUMS. Now each one is looked up before anything is
    written. Sent twice = replaced, not doubled. Too big for the memory, a cancel on the S2000 or a lost answer end with a text
    that says what is missing. Layers of a MULTISAMPLE all follow the keys.
    WAVs of 88.2, 96 and 192 kHz play at their own pitch (they were too low). It also works on an S2000 without Rosetta while
    the RACK plays (it got stuck). ISOS lists all 510 files a volume can hold (it was 126).
  - Closing the app waits until the last notes are out, and always switches MIDI over SCSI off again. Before, closing it while a
    page was reading or SEND was running could leave the S2000's MIDI IN dead until it was switched off and on.
  - Undo on ANALOG takes back the last change made on KNOBS, ANALOG, MODS or JUNO, in the keygroup where it was made: one
    drag, one click or one go of the mouse wheel = one step, a cable or a loaded patch too. Undo all clears the steps.
  - Keygroups with different values keep their difference when you turn a knob for all of them, also past the ends.
  - A cable from ENV 2 to the filter gives envelope 2 its full level only in keygroups where it is flat (programs from S1000
    disks). Before, one flat keygroup was enough to overwrite the levels of all of them.
  - The program list is read again by itself: after a SEND, a LOAD, a rename or a delete on the S2000, and when the S2000 is
    switched on. A change never goes into another program.
  - The beat goes on while KNOBS, ANALOG, MODS or JUNO read a program. With the S2000 switched off and on, the rack comes back
    in by itself, without a burst of old notes.
  - 303: the slide glides into the next note without a new attack. ACC and SLIDE lights, notes and octaves under rests and ties
    are kept in the rack file.
  - JUNO: ENV / GATE stays as you pressed it. Arpeggio: sliding over the keys, an arrow key, another window or closing the app
    leaves no note ringing.
  - The window fits a 1024 x 768 screen and can't be made too small. The keys have the same names as on the S2000 (note 60 = C3;
    they were one octave higher). Laptop touchpads and fine mouse wheels turn the knobs.

ISOS sends a sample as a MIDI Sample Dump (40 words a packet, each one ACKed), finds it in the S2000's list by the name it got
there, and writes its name, root, tune and loops with Akai SysEx. A program goes as Akai's whole-program message, is looked up in
the list (the S2000 sorts it by number) and gets its keygroups there. Notes you play meanwhile go out between two messages. Tested against the emulated S2000 end to end (the real
.exe through `tools/lab/fakepanel.py`); **not run on a real S2000 yet**, so the speed over a real SCSI card is unknown.
The emulator's whole run: 0.5 MB (one program, two 2.8 s samples) in 99 s.

Receive reads the lists, headers and programs with Akai SysEx, and the sound the way the OS has for an editor on the SCSI cable:
RSPACK, then raw blocks of 4 KB (2 KB through a colour panel). A block that got lost is asked for again, and the end of every sample
is read a second time as a Sample Dump packet and compared. If the blocks don't work, it goes on in small packets by itself (slow)
and says so. While the S2000 is busy with something of its own, Receive waits for it, 30 s at most. If the PC or the cable gives up in
the middle, the S2000 stays on SENDING SYS EX: press ABORT on it. If the S2000 is asking something (`Delete 1 sample?`), Receive and SEND wait
until you answer that on it. On Akai's own OS the app can't see the screen, so answer it before you start: after a sample came or went, the key
under NAME still means GO there, and deletes. Details: [docs/FINDINGS.md](../docs/FINDINGS.md), "Samples over SCSI in blocks".

The 303 and the drums keep time in the app and keep playing when you change page. Changes to a sound are not saved to disk:
SAVE on the S2000 keeps them. `--knobs`, `--analog`, `--juno`, `--jupiter`, `--mods`, `--space`,
`--303`, `--drums`, `--rack`, `--scope`, `--pads`, `--xy`, `--isos`, `--isopage` (MAKE ISO) open on that page.

One .exe, nothing to install. Windows XP (SP2/SP3) up to Windows 11.

## What you need

- **A SCSI card in the PC** that Windows sees (an Adaptec 2940 or similar PCI card is the usual one in a sampler PC), and
  the S2000 on its cable with a different SCSI ID from the card (the S2000 is 6 from the factory, cards are usually 7).
  USB-to-SCSI adapters: some only talk to disks and won't reach a sampler.
- **Rosetta OS 0.36 or newer** on the S2000 for the screen and the notes. On the stock OS 2.0 the keys and the wheel still work.
- Administrator rights for Windows' own SCSI pass-through: on XP an administrator account, on Windows 7 to 11 right-click the
  program and pick Run as administrator. On XP Adaptec's ASPI (`wnaspi32.dll`, what most MESA-era PCs already have) works without.
  The app tries both.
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
colour panel's `/akai` test page. With no S2000 at all: `py -3.11 -I tools/lab/fakepanel.py build/X.img` runs the emulated
S2000 behind a fake `/akai` page on 127.0.0.1, then `rosetta_pc_32.exe --relay 127.0.0.1 --rawrelay` (SysEx as raw SCSI
commands, the way a SCSI card does it). For Receive: `py -3.11 -I tools/lab/akaibus.py build/X.img --serve 127.0.0.7`, which runs the
OS's own SCSI handler with a sample memory behind it, then `--relay 127.0.0.7 --rawrelay`.

The 5x8 font comes from the Adafruit GFX Library's classic font (BSD license, notice in `src/font5x8.h`).
