# Akai S2000 Rosetta OS: lab notebook (OS 2.0 on the NEC V53, L7A1045 voice chip, delay engine)

> Working notes, kept as written. Paths like `gotek/`, `build/`, `img/` and `rec/` are the author's local
> folders (disk images, builds, recordings) and are not in the repo.

Rosetta OS for the Akai S2000 (same name as the GP-16 Rosetta OS). Patch-the-stock-OS approach on the Akai S2000 OS 2.0. Boot from the Gotek (HFE). Nothing here touches ROM or flash.

## Files
- `gotek/S2K_OS20_STOCK.hfe`: stock OS 2.0 boot disk. This is the control.
- `gotek/S2K_BABY_001.hfe`: baby v0.01, which changes 2 strings and nothing else.
- `build/os20_stock.bin`: raw 256 KB OS file, for disassembly.
- `build/s2kos2.img`: raw 1.6 MB Akai HD disk image.
- `img/`: sources. `s2kos2.td0` comes from wiw.org/~meta/s2k.php. `online/osimage` is that site's independent raw image. `DSKA0000.hfe` is the blank HFE template.

## Tools (run with `python -I`)
- `tools/td0.py in.td0 out.img`: Teledisk to raw image. Handles normal "TD" images only.
- `tools/hfe.py info|read|write`: HFE v1 to and from raw image. `write` overlays the data fields onto the template bitstream and checks CRCs on read-back.
- `tools/mkbaby.py disk.img template.hfe build/NAME`: applies `PATCHES` (each one asserts the stock bytes first) and outputs .bin, .img and .hfe.

## Verified
- Your TD0 is byte-identical to the online one (sha1 cbb2fea1...).
- The OS file in the TD0 is byte-identical to the one in the independent `osimage` raw image.
- OS file sha1 is 6d9c7e94...; disk image sha1 is b33ef14c...
- An HFE round-trip comes back byte-identical with 0 CRC errors.

## Disk format (Akai S3000-type HD floppy)
- 80 cylinders, 2 heads, 10 sectors of 1024 bytes, MFM at 500 kbps. Cylinders 1+ are skewed and start at sector 6. gap3 is 128.
- Block 0 holds 64 legacy directory entries (24 bytes each). The FAT is at 0x600 (2 bytes per block: 0x4000 = reserved, 0xC000 = end of file).
- The volume label is at 0x1280 in the Akai charset (`0-9 space A-Z # + - .`). The S3000 directory (512 entries) starts at 0x1400.
- Directory entry layout: name[12], 4 reserved bytes, type, size (3 bytes, little-endian), start block (2 bytes), OS version (2 bytes).
- The OS entry is "OS", type 0x63, size 0x40000, start block 17, contiguous through block 272.

## OS 2.0 layout (load at linear 0, NEC V53 real mode)
- 0x000 is the interrupt vector table. INT0 and the default handler are at 2345:170B/17AA. The word at 0x1C-0x1F is `00 11 11 00` (version 0x1100, matching the directory entry).
- 0x050 is the entry point: `jmp 53`, then cli, ds=es=ss=0, sp=0x300, copy [1E]→[1D], set INT0, then `ljmp 0FE4:0002` (linear 0xFE42).
- LCD strings are ASCII terminated by 0xFF. 16-character line chunks are visible in the messages.
- 0x2D5C: "Searching for   AKAI SCSI disk" (boot SCSI scan).
- 0x2F9CE: "VERSION 2.00", shown on the SAVE page when type = System.
- 0x6B08: SCSI INQUIRY data, "AKAI EMI" / "S2000 SAMPLER   " / "2.00". Leave alone.
- 0x7263+: flash-ROM messages ("No Flash ROM fitted", "Flash jumpers wrong"). The OS supports an optional flash ROM.
- 0x3E036: leftover Turbo Assembler 4.0 / `load.asm` object junk in slack space. This is free space candidate #1.
- 0x304F onward and the end of the file: about 159 `_NAME` symbols (`_SHEAD _PRMEM _MODEL_NO _SETDOS _ESMODE ...`). This looks like a parameter/remote table rather than a linker map. Not decoded yet.
- No plain 8- or 16-bit checksum (sum16 = 0xD64A). Whether the boot loader verifies the OS is unknown. Baby 001 tests that.

## Hardware results (2026-10-13)
- DSKA0000 (stock), DSKA0001 (baby 0.01) and DSKA0002 (baby 0.02) all boot from the FlashFloppy Gotek, indexed mode.
- 0.02 shows **BABY OS 0.02** as the default program name on the main screen. **There is no OS checksum**, so code patches load as-is.
- The default program header (Akai charset name) has 3 copies, at 0x1629, 0xA0D3 and 0x1EE88.

## Original test plan (baby 001)
1. Boot `S2K_OS20_STOCK.hfe` first to prove the HFE path works.
2. Boot `S2K_BABY_001.hfe`. You should see "BABY OS v0.01" during the SCSI scan, and "BABY OS 0.01" on SAVE → type System (don't press GO).
3. If 2 fails and 1 works, the loader checks the OS. In that case, find the check and fix up the sum.

## Code map (RE so far)
- Boot sequence: `0FE4:0002` jumps to `1F50:0000` (init: clears RAM at 3B05:0, among other things), then `ljmp 0FE4:0007` at 0x1F547.
- `0FE4:0007` is `call 0073` (one-shot init). The **main loop** is `0FE4:000A`–`0071`: it waits for the tick from `2345:0A47` to advance by 10, then calls about 15 tasks.
- Far-call target segments: 2345 is the kernel (747 calls). The others are 1F50, 2BD5, 0FE4, 2D00 and 2CA7. Data uses DS=0.
- **LCD** (HD44780-style): port 0x62 = command/busy (bit 7 busy), port 0x60 = data. `0FE4:0D90` reads 16 characters back from the display.
- **Popup message**: `mov bx,STR; push cs; call 0FE4:0D6B`. It then calls `2345:10F1`, which saves the screen to 2D95:57B0 (linear 0x33100), copies 33 bytes to 0x8FE0, and draws via `2345:1078`. Strings are 2×16 characters terminated by 0xFF.
- The SCSI-search message (0x2D5C) only shows when `[0x75B7]==1`.
- The image doubles as RAM: 0x33100 (screen save) and 0x3B050 (cleared at init) are used at runtime. **Don't** treat high slack as free space without proof.
- 0x1EEC0–0x1F0xx are Akai default program/keygroup/sample templates, not free space.
- **Safe free space:** 0FE4:F6B2–F6BF, 14 bytes of alignment pad (the 0.03 hook uses 13).

## Builds
- 0.01: text only (SAVE System page, SCSI message).
- 0.02: plus the default program name, which shows on the main screen. **Confirmed on hw.**
- 0.03: first code hook (**confirmed on hw**).
- 0.04: **boot dragon** (port of the GP-16 Rosetta OS dragon). The hook `0FE4:0002 ljmp 1F50:0000` becomes `ljmp 3E20:0000`. The routine is `src/s2k_dragon.asm` (550 B, NASM from gp16/tools) and runs **before init**. It lives in the leftover load.asm object junk (0x3E01B–0x3FFFF, no refs) with a private stack. It draws the banner, eats line 1 then line 2 with a dot trail, restores CGRAM chars 1–3, and continues to 1F50:0000 with the exact entry state. `tools/emu_dragon.py` (unicorn plus a fake HD44780) PASSES. Tune the speed with DLY_OUTER/HOLD_STEPS in the asm. **Confirmed on hw: about 1.5 s total, one delay step is about 29 ms.**
- The OS's own "load OS" path (2BD5:0000) copies a fresh image from 0x50000 and then jumps to 0:0050, so the pre-init hook always sees intact code.
- Permanent free space for later features: the user OK'd taking the factory demo songs and setups (as was done on the GP-16). None found as such. **Permanent free space = 0x3E01B–0x3FFFF** (leftover object junk): no refs, no segment reaches it, the structures below are fixed size (voice table 2D95:9F80 = 32 × 0x1BC ends 0x3B050, MIDI tx ring 3B05:0000–0x10F), and the emulator never writes it. The dragon uses 0x3E200–0x3EA00 at boot; the menu code is at 0x3F000.
- 0.05: Rosetta naming plus the dragon at 4× (DLY_OUTER 4 / HOLD 9, about 4.6 s; the user picked it).
- 0.06: **menu-flow pack**. LOAD and SAVE skip "DISK or FLASHROM" when no flash ROM is fitted (dword 2316:0024 == 0). The mode-entry page-0 write at 0FE4:03B1 becomes `lcall 3F00:0000` (src/rosetta_menu.asm). Data-key auto-repeat: first repeat 1000 → 300 ticks, interval 200 → 80, floor 40 → 10 (ticks: the 2.04 ms here was wrong, MEASURED on hw 2026-10-14 = 0.511 ms, 1957 Hz: TCU ch0 4087 at 8 MHz). The boot popup is off (it waited for a key; BOOT_POPUP=1 restores it). Emulator: LOAD → DISK LOAD in one press; SAVE → DISK SAVE; with flash simulated, the stock question returns; other modes unchanged.
- 0.07: **hidden reverb experiment**. EFFECTS (mode 6) with no EB16 ([0x84E0] = 0): the stock code forces page 0x0C "EB16 not present"; its `mov [762B],6` at 0FE4:03CB becomes `lcall 3F00:0003`. That toggles the L7A1045 delay engine with the unreferenced preset 1 (2D95:3460) or preset 0 (off) via the OS loader 2345:8180 (ES = 0), and relabels page 0x0C in RAM: " ROSETTA REVERB" / "ON (EFX toggles)" / "OFF(...)". All three reg7 word1 writers (2345:50EE note-on and 2345:5480 periodic vol/pan via +6; 2345:41A8 live update via +9) OR in send 0x80 / dest 0xF while it's on. The emulator confirms the 31 reg A functions are programmed on/off and every reg7 word1 = 0x800F when on, 0 when off. The menu pack still passes. The delay buffer is sample-RAM words 0x0000–0xFFFF, reserved by the OS (allocation starts at 0x10100; init 2345:1907 sets [0x753D]=0x0001:0100 and [0x7679]=0x10000), so samples should be safe. **CONFIRMED ON HW 2026-10-13 (on 0.08): the reverb works; the user says it "sounds like a couple of delays" (preset 1 is mostly a multi-tap echo, with little feedback).**
- 0.08: **PLAY always plays**. With no program active, notes (PLAY and MIDI) audition the current sample: the note-on dispatcher's "0 active programs → exit" (0FE4:CA0C `jmp CAA4`) jumps to the sample-page audition branch (C9D4) instead. The emulator shows the main-page PLAY start the same voice (0x10416, SINE) and give the same voice/release behaviour as the stock sample-page audition. The sample is whatever the sample page last selected ([7637] = 0xFF means the temp keygroup at 8FE8).
- 0.09: **SysEx lab backdoor** (F0 7D 53 cmd nibbles F7): OUTW/OUTB/POKE/PEEK/PING/FXPROG/INW, replies over MIDI out. PC side: tools/s2kfx.py (OCTA-CAPTURE ports only: the Focusrite belongs to the GP-16 session). HW: PING works.
- 0.10: **8 FX presets on the delay engine** (OFF, ROOM, HALL, PLATE, ECHO, PINGPONG, CHORUS, FLANGER), EFFECTS steps through them. Bank = tools/fxbank.py + src/fx/*.json (reverbs designed offline with tools/fxdesign.py). Chorus/flanger: LFO slots updated once per tick (0.511 ms on hw) from the main-loop wait (0FE4:000D `lcall 2345:0A47` -> MENU_SEG:0015); each slot drives an even/odd tap pair with crossfaded gains = fractional delay without clicks. HW: "we got fx" (reverbs "metallic digital but cool", HALL "echoy").
- 0.11: **EFFECTS page with controls** (src/rosetta_fx.asm). Page 0x0C shows `>HALL    >WET 50` / `>T100 >F100 >R100` (type, wet 0-99 = voice send level, TIME 25-200 % of all delays, FEEDBACK % of the feedback gains capped per preset so the loop sum stays < 0.97, LFO RATE 10-400 %). Soft keys 0x40/0x41 (r2c1/r5c1) move the cursor, 0x44/0x46 (r1c0/r5c0) = -1, 0x45/0x47 (r0c0/r4c0) = +1, the data wheel ([73A5], grabbed with xchg in the main-loop wait) and the inc/dec pair ([73AC]) change the value. The key hook sits on the dispatcher's event read (0FE4:0264 `mov al,[73D4]; test al,0C0h` -> MENU_SEG:0018) and consumes soft keys only on page 0x0C. The text goes to the page's RAM copy (2D95:1402/1415) and straight to the HD44780. First EFFECTS press shows the page, the next ones step the type (page0_hook remembers whether the FX page was up). Emulator: cursor/values/limits/types all pass; chorus/flanger LFO unchanged from 0.10.
- Stock key quirk (not ours): 2345:07CD skips the matrix scan for 50 ticks (25 ms) after a key change, compared on the byte tick counter that wraps every 131 ms (the tick is 0.511 ms): a press that falls in that window comes 25 ms late, and a very short one can be eaten.
- PLAY = key r6c0. Stock PLAY only auditions on the sample/sampling pages (mode 4/5) and otherwise plays the selected program.
- Stick rule (the user's request): a single image only, DSKA0000 = the build under test.
- Mode codes: main 0, EFFECTS 6, SAVE 9, LOAD 0x0A. [0x84E0] = EB16 present. [0x762B] = mode, [0x762C] = page. Key → mode table at DS:05FD (0FE4:0396). Page lookup is 2345:0512 (BL = mode, BH = page). The page renderer is 2345:1040.
- Emulator gap: the FDC model raises no interrupt, so FLOPPY freezes the UI in emulation (stock does the same). The init call is redirected to the pad stub, which shows a "BABY OS v0.03 / code hook works" popup and then enters the main loop.

## Hardware map (from RE + emulation, 2026-10-13)
| I/O | Device |
|---|---|
| 0x00–0x1C | Fujitsu MB89352 SCSI controller (registers on even addresses) |
| 0x20 / 0x22 | NEC uPD72065 floppy controller: MSR/aux commands (0x36 = reset) and data. [0x8068] = 5 or 10 sectors (DD/HD) |
| 0x40 | misc inputs (bits 0x3C), read in the tick ISR. Probably the data wheel and switches |
| 0x50 / 0x52 | front-panel key matrix: 0x52 = row select (8 rows), 0x50 = 2 column bits |
| 0x54 | indicator latch (0xFF on note-on, 0x7F on note-off: MIDI LED?) |
| 0x60 / 0x62 | LCD HD44780 16×2: data / command+busy |
| 0x80–0x8C | **L7A1045 voice chip, exactly MAME's layout**: 0x80 = select (`reg<<8` + voice), 0x82/0x84/0x86 = data words 0/1/2 (bits 15–0/31–16/47–32), **0x88 = key on (bit 8)**, 0x8C = atomic zero. Also the DMA target (ch3) for sample transfers |
| 0xA0 / 0xA2 | companion DSP (coefficients/output stage?): A2 = select, A0 = data. Status select 0x180, bit 0 = busy |
| 0xC0 / 0xC2 | output latches (0xC0 shadowed in [0x7349]) |
| 0xE0–0xE4 | ? (written in pairs with a `ror 4` nibble; maybe the EB16/DFL interface) |
| 0xC000+ | V53 internal (OPHA = 0xC0): DMAU C000, ICU C010, SCU (MIDI) C020, TCU C030 |

- ICU: ICW2 = 8, auto-EOI, final mask 0xFC. **IR0 = int 8 = 0FE4:0C66** (SCU: MIDI rx, plus a tx ring at 3B05:0000). **IR1 = int 9 = 0FE4:0B92** (tick: `inc [0x73DA]`).
- MIDI: the ISR fills a 256 B ring at 0x0300 (write pointer [0x73A0], read pointer [0x73A2]). The main loop at 0FE4:6040 reads it and passes bytes to the parser 0FE4:6076. Complete messages go to `lcall 2B9D:00AF`, then the channel handler 2B9D:011D (AH = status, AL = channel, DL = note, DH = velocity). **The note-on is `2B9D:016C call 0354`, a single 3-byte hook point for faux FX.**
- Keys: 2345:079A scans 8 rows into 0x73BC. The keymap is 4 × 16 at 2D95:0030 (layer = [0x7381]&3). Auto-repeat is set by `[0x73B0]=1000` (initial delay) and `[0x73B4]=200` (repeat), at 2345:07F5/0802.
- Front-panel matrix (emulator): r1c1 = EXIT/PLAY (home), r2c1 = left soft key, r5c1 = right soft key, r0c0/r4c0 = page+, r0c1 = page−, r2c0 = LOAD, r6c1 = SAVE, r3c0 = EFFECTS, r3c1 = TUNE/global (OUTPUT LEVEL), r4c1 = MULTI, r7c1 = RECORD. r1c0, r5c0, r6c0 and r7c0 have no visible effect on the main page (cursor/data?). The full two-level tree is in build/ui_tree.txt.
- Page text: `8A col row` + text, terminated by `FF`.

## Emulator (tools/s2k_emu.py + tools/s2k_ui.py)
Unicorn boots the real OS to the main screen in about 50 s. The fake devices are: LCD, key matrix, uPD765/72065 (empty drive), 8259 ICU with the tick injected from the block hook, instant DMA, and an idle sound chip. MIDI goes in through `midi_in()` (rx ring). `s2k_ui.py keymap|tree|notes|seq` snapshots after boot and presses keys.
**Unicorn gotcha:** in 16-bit mode `emu_start(begin)` takes a LINEAR address (it sets IP = begin − CS·16). Resume with `(CS<<4)+IP`.
Not yet working: voices don't start on note-on in emulation (TEST PROGRAM's sample doesn't exist, or the voice start goes via DMA or IRQ). That's the next dig for faux FX.

## L7A1045 notes (MAME l7a1045_l6028_dsp_a.cpp, 2025+ register docs)
Per-voice registers: 0 start, 1 end + rate (4.12 fixed point vs 44.1k), 2 loop, 3/4 volume envelope (start/target/rate), 5/6 lowpass cutoff + resonance + cutoff envelope, 7 L/R volume + routing (**dest 0xF = send to delay effect**) + send level, A = delay buffer (64K samples, 3 stages, feedback). **The chip has a built-in delay engine**, which could give Rosetta FX without an EB16. The S2000 board's select encoding differs from MAME's MPC3000 one (selects seen: 0x00C8, 0x00F6, 0x0180–0x0182, 0x02xx) and is still to be decoded.

## Sound engine (emulator trace of a real note-on, 2026-10-13)
- Programs: [0x74F4] = count, segment table at DS:B0D0, header byte +0x0F = program number. [0x758A] = selected program (boots as 35, i.e. "36"). [0x74FA]/[0x74FB] = active-program list. MIDI PC 0 selects TEST PROGRAM, and then notes play.
- Note-on path: 2B9D:0354 → 0FE4:C93F (mode switch) → CA00 (active programs) → voice alloc 0FE4:CC33 (32 voices) → 2345:43C6..4BC2 voice start.
- The programs that play (single mode, 2345:156B): [74FB] = the table slot (DS:B0D0 + 2n) of the FIRST program with the selected number, [74FA] = how many have it. The note-on (0FE4:CA00) walks that many slots IN A ROW from there, checking only channel (+10h, FFh = omni) and, if more than one, key range (+13h/+14h): two programs with one number play together only when they sit next to each other in the table. 0.52 hooks CA00 (`dr_ch10`): channel 10 with no program that takes it → RS DRUMS.
- Voice 31 at note-on: reg0 start 0x10416 (flags 01, RAM); reg1 rate 0x1000 (= 44.1 kHz); reg2 relative loop; reg3 env start 0 (atomic); reg4 env target 0x2DD0 / rate 0x082C; reg5 cutoff 0x3FFF; reg6 target 0x7FF; reg7 L 0x7D, R 0x7E, word1 (send/e/dest) = [voice+0x84] = 0; reg8/9 zeroed; then key on (0x88 ← 0x100).
- 0xE0–0xE4 is a second per-voice bank with the same select format (DFL second filter?).

## The chip's delay engine (register A) in the stock OS
- 2345:6302 zeroes register A, functions 0–31. 2345:3294 reads function 0's buffer position (20 bits). 2345:8180 loads a 192 B preset (32 × {int8 level, u8 routing, u16 length, u16 x}) from 2D95:SI into the DS:6D00 shadow and programs it: word0 = level × 0x28F | routing, word1 = −(length−1).
- Preset 0 @2D95:33A0 = off (restored at 0FE4:D4B5). **Preset 2 @2D95:3520 = the DAT backup** (4 taps of 64000 samples, loaded by 0FE4:53EB, which then syncs on the buffer position; its callers 0FE4:5473 and 56B0 are Memory backup / Hard disk backup TRANSMITTING, not sampling).
- **Preset 1 @2D95:3460 is never referenced: it looks like a REVERB** (7 negative-level diffusion taps plus taps at 200…5789+ samples, rising then falling). A candidate hidden effect.
- To hear it, voices must send to the engine: reg7 word1 = send level (bits 15–8) | e (7–4) | dest 0xF. The stock OS writes [voice+0x84] (0 here). Unknowns: the delay buffer's base address in sample RAM (could overwrite the first sample) and the "e" bits.

## Delay engine model (from the OS preset loader + the hardware result)
- Each register A function is one **tap**: it reads the 64K-sample buffer at (write position − length) × gain and sends it to dd.
- word0 = signed 16-bit gain with dd in bits 1–0. The preset byte `lvl` × 0x28F gives ±50 ≈ full scale; 0x80 is special-cased to 0x4000.
- dd: 0 = left out, 1 = right out, 3 = **feedback into the buffer input** (the preset stores 2 and the loader turns it into 3).
- word1 = −(length−1). The buffer input is the voices' sends (reg7 word1 v, d = 0xF) plus the feedback taps. Keep the sum of |feedback gains| < 1 for stability.
- Preset 1 (stock, unused): feedback taps at lengths 0–3 (no real tail), then output taps at 200…5789+ samples. That's why it sounds like "a couple of delays".

## Delay engine, MEASURED (2026-10-13, SysEx lab + OCTA capture, tools/irmeasure.py)
- NOISE BURST fired over MIDI with FX off (reference) and with a preset; per-channel deconvolution gives the tap pattern.
- **One 65536-sample line at 44.1 kHz (~1.49 s), 30 taps** = reg A functions 1-10 and 12-31 (fn11 is an ordinary function too; the stock presets just park it at length 65535).
- Tap delay = length word -> `2 - delay` (i.e. stored length + 1 samples). All 20 output taps of stock preset 1 land within 1 sample of the table.
- Routes: 1 -> OCTA in1 (L), 0 -> in2 (R), 3 -> feedback into the line. Feedback level 20 (0.4) repeats drop ~8 dB each: gain is linear Q15, level 50 ~ unity.
- Exact Q15 gains matter: the int8 table rounding halved the hall decay; Rosetta writes gain words directly (out 0x80 = 0x0A00|fn, 0x82 = gain|route, 0x80 again, 0x84 = 2-delay).
- Current audition sample = [0x7639] (index into the sample list); the lab can poke it.
- No ISR writes the voice chip (s2k_ui.py isrcheck: 0 writes in 1200 ticks with notes), so main-loop tap writes are safe.
- One line = no series allpasses: reverbs are multi-tap feedback loops (dense = short + ringy, long = echoey). Ideas: modulate a few feedback taps (Lexicon-style), trade output taps for more feedback taps.

## Live input (0.24, measured on hw over the SysEx lab, 2026-10-14)
- The input only runs on the SAMPLE page (mode 4). The ADC's DMA (**ch2**) fills an 8 KB autoinit ring at `0:90D0`
  (`2345:1FD9`). `2345:3078` puts the chip in **input mode**: the chip's DMA (**ch3**) reads the same ring 5 samples
  behind ch2 (mode 59h, count FFFh), then voices 0 and 10h write it into 128-sample rings at sample RAM 10000h and
  10080h (templates `2D95:37E4` / `3810`), and voices 15h / 17h play them back as the **monitor** (templates
  `2D95:3894` / `38C0`, L/R from `2345:26C5` = [7557] MONITOR + [7500] stereo). Then `out 88h, 150h | stereo << 3`,
  wait for 88h bit 7, key on. `0FE4:53BF` = the OS's input start (`C841` all voices off + `out 88h, 0`, `3D04`,
  `3078`); `0FE4:5390` = stop.
- **Input FX** = the monitor voices' reg 7 word 1 (send << 8 | 0Fh): the input goes into the delay engine. In mono,
  17h loops a 128-sample ring nobody writes (a steady ~344 Hz tone): send it only in stereo.
- **Live reverse**: ch3 pointed at our own 8 KB ring (4000:E000, linear 4E000h, page byte C006 = 04h) with the chip
  in stereo input mode; the CPU fills L = input, R = reversed chunks from a 40 KB history. Our writes must lead ch3:
  main-loop passes on the SAMPLE page come 2.5-5 ms apart (gaps to ~10 ms with feedback), so the lead is 512
  frames (11.6 ms).
- The OS's sample-RAM DMA (`2345:1AA0` / `1AC8` / `1B66`) borrows **voice 0 + ch3**: on the SAMPLE page it knocks
  the input writer out of its ring (the monitor goes silent; leaving and re-entering the page fixes it). The lab
  refuses DMA commands in mode 4.
- The REC meter's draw is one far call at `0FE4:3827` (`lcall 2345:0B0B`); the meter page is mode 4 page 5.
- DMAU: channel select `C001` reads back (save/restore it), current address `C004`, count `C002`, mode `C00A`.
  The chip's select port `80h` reads back too.
- CPU: this V53 manages ~11 clocks an instruction with both DMAs streaming. A per-sample loop over 44.1k samples/s
  took ~80 % (main-loop passes 400/s -> 83/s); block copies with string moves brought live reverse to ~40 %.
  A multiply per sample is too much: octave shifts use adds and shifts only.

## L7A1045 registers, as used (MAME names, hw-checked 2026-10-14)
- 0 start (word 2 = 100h | A23-20, word 1 = A19-4, word 0 = A3-0 << 12), 1 end + rate, 2 loop (word 0 = length,
  **signed**: 8000h+ plays junk), 3 **current volume** (word 1), 4 volume target (word 1) + step (word 0, 8.8 a
  sample; bit 15 = going down), 5 current cutoff (word 1 = target / 2), 6 cutoff target (word 1, 7FF0h = open,
  low 4 bits = resonance) + step, 7 L/R (word 0, L in the high byte) and send << 8 | dest (word 1).
- **A 0 written to reg 3 keys the voice off** (MAME: "MPC3000 writes 0 to offset 0 to silence"). Rosetta 0.24 did
  that on the running reverse voice and the wet stayed dead until the input restarted.
- Volume step 7FFFh never climbed on hw; Rosetta caps steps at 1388h (the OS's own for the monitor voice).

## Loops need the wave on both sides (hw 2026-10-15)
- The chip's interpolator reads **past the loop end** (6-9 samples) and, after the jump back, **before the loop
  start**. A single-cycle loop with other data around it in sample RAM clicks once per loop (ROSETTA ROM's
  "crackle", up to 1.3 x the wave's level on multi-cycle loops). Data in RAM was bit-exact; pitch exact.
- Measured with a sine at the root (rate 1.0): with the wave continued 64 samples after the loop and 32 before it,
  the per-loop glitch went from 0.6 to 0.003 x amplitude (-34 dB residual = the noise floor). ROSETTA ROM now
  stores PRE 32 | loop | GUARD 64, one periodic wave, loop start = 32.

## Filter: hidden-mode hunt (hw lab 2026-10-15, 0.25, noise loop on voice 25, scratch filtlab.py)
- **No hidden filter modes found.** The voice filter is one fixed resonant low-pass. Measured vs open (noise,
  1/3-octave bands): cutoff 0x500 res 0 = flat to 4 kHz, -5 dB 8k, -11 12k, -14 16k; res 15 = +18 dB peak at 4 kHz;
  cutoff 0x380 = -13 / -20 / -23 dB at 8 / 12 / 16 kHz.
- **E0-E4 bank** (fn 0-7, words E2 / E4, every value tried incl. the OS's 8000h / 20h): no audible change on a
  running voice (within +-1 dB). Not filter shape; maybe latched at key-on only, untested.
- **reg 6 word 1 bit 15** or **reg 6 word 3 (8Ch) = 8000h**: silence (-60 dB).
- **reg 6 word 2 (86h, reads 000Fh; reg 5 word 2 too)**: the filter's internal state, not a mode. Any write other
  than 000Fh breaks it: +40 dB of low rumble (red-noise tilt, near full scale) that **stays** until a write of
  0010h+ (silence) then 000Fh resets it. Unusable as an effect (uncontrolled, sticks). Never write it.
- So filter "flavours" in Rosetta = movement only (cutoff / res curves, key track, env shapes, glide); real
  character needs analog filters on the 8 outs (hw/ib208_clone).

## Send bus hunt (hw lab 2026-12-18, 0.31, tools/lab/buslab.py, Focusrite in 1-2)
Noise loop on voice 25, its dry L/R (reg7 word0) = 0, one tap fn1 gain 0.4 -> L at 100 ms; levels in dB RMS.
- **reg7 word1 dest nibble**: bit 3 = send on (dest 0-7 = silence). Bits 1-0 pick where the send goes:
  0 = straight to L out (-31.8, louder than the wet -39.8 = the bare send level), 1 = straight to R, 2 = also R
  (maybe a separate output the board mixes into R, or an individual out for the IB-208P: untested), 3 = the delay engine.
  Bit 2 changes nothing heard (8 = C, 9 = D, A = E, B = F). So a voice has a second, independently levelled path to L or R.
- **e bits (7-4)**: all 16 values identical (+-0.1 dB). Nothing audible on the send.
- **Tap route 2**: silent alone; a tap behind it (fn2, 200 ms) hears the same with or without it, so route 2 does not feed
  the line audibly. Same "2" mystery as the dest: a possible individual-out path.
- **Tap word 86h (the preset "x" field)**: 9 values, no change. Reads back 0.
- **fn11 = the line length** (word = 2 - length; stock 65535 -> 0x0003). Word 0 or FFFF = a 2-3 sample line: the wet is gone.
  Never zero fn11 with the taps. A shorter line = a shorter maximum delay (untried: small rooms, resonators).
- **Verdict: one FX input.** No second send bus via e, dest, route 2 or x. Per-key-group FX on/off works (dest 3 vs off);
  different FX per key group needs voice-side tricks. Open lead: the "2" paths on a machine with an IB-208P (or the clone).
- **Follow-up, the direct send (tools/lab/lrlab.py, same day)**:
  - **The send level is a SIGNED byte**: 80h = loudest (-25.8 dB, phase inverted), C0h = -64 (-31.8), 40h = +64 (-31.9),
    20h -37.9, 10h -43.9 (6 dB per halving), FFh = -1 (-67.9). Cross-correlation confirms C0h is inverted. So every
    "send 0x80" Rosetta and the OS write is the maximum **inverted** send (inaudible on the reverb alone).
  - **Post filter and post volume**: a dark cutoff (0x380) gives the send the same spectrum as the dry; a volume
    target of 1000h drops both by ~12 dB. The send is a second copy of the finished voice: own level, own polarity.
  - **dest 2 is its own path**: it lands on R **exactly 1 sample later** than dest 1 / the dry (cross-correlation;
    dest 1 and dest 0 are sample-aligned with the dry). Dry R + dest 2 makes a 1-sample comb: x[n] - x[n-1] with an
    inverted send (a high-pass tilt, measured +6 dB at 16 kHz vs a cancel at 250 Hz) or x[n] + x[n-1] (a gentle low-pass).
    A different output stage summed into R, probably; on an IB-208P it may be an individual out (untested).
  - Tricks this opens: per-voice phase flip (dry L + inverted send L = cancel / hollow), dry L + inverted send R = wide
    out-of-phase stereo, and a free per-voice tone tilt on R via dest 2.
- **A voice as a tape player on the line (tools/lab/readlab.py + zoom/ring runs, same day)**: a voice started at sample-RAM
  word 0 at rate 1000h reads the delay line cleanly (correlation 0.97 against the source, -48 dB with LR 0040h).
  - Loop 0x4000 x1 (multiplier F000h = -1.0): clean audio, but the delay jumps +16384 every 0.37 s (the ring is 65536).
    Loop 0x7FFF: a loud click (+13 dB) at every wrap. **fn11 does not shrink the ring**: any fn11 other than stock gave dropouts.
  - **The loop multiplier (reg 2 word 1, signed 4.12) solves it**: end = 0x10000, loop 0x4000 x4 (C000h) or 0x2000 x8
    (8000h) = the reader jumps back exactly 65536. A rock-steady fixed delay for 2.5 s, no clicks, no dropouts (source
    loop 2000 samples so a jump could not hide). **A voice = a full delay tap with its own filter, pan, signed level and
    send** (the chip taps have only gain + L/R/feedback). The delay = where the write head is when the reader keys on
    (2345:3294 gives the write position, as the reverse effect uses).
  - Opens: filtered feedback (dub delay: the reader's send dest 3 back into the line through its low-pass), pitch-shifted
    readers (shimmer, one glitch per lap), and a **crossover**: a low-passed reader + an inverted low-passed copy of a full
    reader = low and high bands of the wet with their own delay/pan = different FX for bass and treble instruments.
  - **Dub delay, measured (tools/lab/dubdemo.py)**: chip taps off, the reader (cutoff 0480h) sends back into the line at
    +50h (0.63): echoes -59.5 / -70 / -79 dB (about -10 dB a repeat on noise), the first already -39 dB highs vs lows.
    The echo time is random per key-on (420-1150 ms seen): firmware must key the reader at write position - delay.
  - **Shimmer (tools/lab/shimlab.py)**: reader rate 2000h = 881.7 Hz from a 441 Hz source (97% of the power on it),
    1800h = 661.3 Hz (98%). No dropouts at the lap; the residue is the phase jump once per 65536 / (rate - 1) samples.
    By ear (the user, Ode to Joy on the test tone): the shimmer pass was "epic", the dub ones "bloopy". The reader at
    lvl 3F80h / LR 40h was ~26 dB under the dry (unheard); LR 7Fh + lvl 7F00h = -14 dB (FF00h no louder).
  - **The readers fail on the SAMPLE page**: there (chip in input mode) a reader at word 0 plays silence: test tone
    sent at 66h, nothing at 2x on the reader side. The chip's own taps still echo the input. So the input
    shimmer is the CPU's job instead: 0.33 live reverse DIR FWD (tools/lrsim.py checks it).
  - Entering SAMPLE resets every voice (the reader too: LR 0, volume 0). FX "on" by poking LO_fxon alone did not
    start the delay engine; a preset select (lab.select = stepping with EFFECTS) did.

## KEY FX + the signed FX send (hw lab 2026-12-18, 0.33, tools/lab/hunt/vnote.py + wetlab.py)
- **The voice's MIDI key = voice struct +0Bh** (2D95:9F80 + v x 1BCh): notes 60 / 67 held, both on voice 31, +0B held
  the note (and nothing else that changed did). The send84 hook (2345:50EE note-on, 2345:5480 periodic) runs with SI on
  the voice, DS = 2D95, so a per-key table is one lookup. The note-on site returns to 2345:50F3, the periodic one to
  5485: send84 tells a fresh note from a refresh by its return IP.
- The +F0h far pointer read 0000:7CAA on the held voice (not a keygroup segment): left alone.
- **The FX send (dest Fh) is a signed byte too**, by magnitude: noise loop on voice 25, dry L/R = 0, ECHO:
  00 -65.6 dB, 10 -52.8, 40 -41.0, 7F -35.0, 80 -35.0, 81 -35.0, C0 -41.0, F0 -52.8, FF -64.1 (L; R 1.5 dB up).
  So Rosetta's WET (WET x 255 / 99) peaked at WET 50 (80h) and faded to nothing at 99 (FFh), and the REV FB
  (FB x 5 / 2) peaked at 50 and came back down inverted. Fixed in 0.34: WET 0-99 -> 0 .. 80h (negative side,
  like the stock send), FB 0-99 -> 0-7Fh, CC 28 x 2 capped at 7Eh.
- **The FX send works with the dry at 0** (L/R reg = 0, wet still -35 dB): a "wet only" key is possible if the pan
  / level writes get a hook too (not done).
- 0.34 KEY FX: send84 calls the hi code (+21, src/rosetta_kfx.asm) with the key; table 0 = the page's WET, 1 = DRY
  (the voice's stock word), 2-100 = own send 1-99. Emulator (tmp kfx034.py): KEY field follows notes (C3, C#3, D3,
  C0, G8), DRY -> 0000, own 50 -> C00F, WET 99 -> 800F, WET 50 -> C00F.
- **0.34 on hw (12-18)**: RS PLUCK, ECHO, key 60 plucked, onset found in the audio: dry -13.2 dB every time; echo
  tail WET -25.2, DRY -89.8 (none), own 30 -35.7 (-10.5 dB = 20 log 30/99), own 99 -25.1. klast = 60 after the note
  (+0Bh = the key holds on hw). Lab trap: take() opens late (~0.3 s), so start it well before the note.

## Random register hunt (hw lab 2026-12-18, 0.33, tools/lab/hunt/, 441 Hz loop on voice 25)
- **reg 0 reads back the live playhead**: word 1 = A19-4 walks the loop (E000-E07C here), word 0 = A3-0 << 12 +
  fraction, word 2 = 000Fh (the start flag 100h is gone once playing). Firmware can see where any voice is.
- **Writing reg 0 mid-note parks the voice**: it reads 010Fh / the new address and stays there, silent, until a
  key-on. Write + key-on (reg 8 port 88h) resumes from the new spot with the envelope untouched (reg 3 stays
  ~1F80h) = a retrigger / stutter without re-running the note start. Over MIDI the lab gets ~2 jumps a second, too
  slow to judge the click: a firmware test.
- **reg 8 / 9 = internal state, not features**: words 0 / 1 change on every read like sample values (interpolator /
  filter history), word 2 reads 000Fh (as reg 5 / 6 word 2). Writing word 2 = junk: loud low rumble (+10 dB,
  30-80 Hz, 8-9 dB wobble on reg 9) or silence; vstart's 8Ch zeroing at the next note clears it. Words 0 / 1:
  no effect. Never write word 2.
- **E0 bank latched at key-on: no effect** either (banks 0 / 3 / 5 / 6 / 7 E2 / E4 = 20h / 8000h / FFFFh, banks 1 / 2 / 4
  other values, each followed by a key-on): level, pitch and purity unchanged within 0.5 dB.

## Boot EPROM + the V53 memory mapper (hw lab 2026-12-18): HANDLE WITH CARE
- The ROM's start code (also in the OS file at 2000:2C70): RETXA 10h (normal mode), page registers FF00h + 2n
  (word outs) = n for n 0-31 and 60h + n - 32 for 32-63, then copies logical C000-F000:0000 (the ROM in normal
  mode, 256 KB) to 0-3FFFF, sets [8690] = 1, [8691] = (FF80h bit 0) << 4, PGR 48-63 = 70h-7Fh, BRKXA 13h, jmp 0:0.
- Running OS: FF80h reads A301h (bit 0 = extended addressing on). The page registers read back 0003h (all 64):
  write-only, so the current map can't be read.
- **Writing FF50h (word, 30h) hung the unit at once** (loud junk out of L at -1 dB, volume knob dead = CPU gone);
  a full power cycle restored it, 0.33 verified. The word-per-page layout is a guess from the start code: get the
  V53 manual's PGR layout and try it in the emulator before any hardware write. The ROM is still undumped.
- **Correction 2026-12-19: the line below is the S3200XL. The S2000 has IC12 = AM27C256-150 (32 KB, 28 pins, "S2000 V1.02", parts list p.13; pin 1 = A15).** The board also has the S3000XL's 27C040 spot (IC17, p.56, jumpers JW8 / JW9).
- Schematic (service manual p.52): IC7 AM27C040 "4MBIT SYSTEM ROM", 8-bit (D0-7, BS8/16 = BROM), A0-18, /CE =
  BROM from PLD IC12 (A0 / A19 / A20, BCYST, R/W, M/IO, UBE); the board decodes A0-A20 only (2 MB). At reset the
  ROM answers at physical 080000-0FFFFF. RAM 2 x 512 KB (IC3 / IC8). rec/memuse_hi.txt: the OS writes logical
  60000-920FF and A0000-F6FFF (first writer of A0000 = the disk code 1F50), so A0000 was in use.
- **Second hang, same way**: entry 19 (FF26h, logical 4C000 = Rosetta scratch the OS never writes) = 3Fh froze the
  unit on that first write too. So the real V53 here is not MAME's plain word table at FF00h (reads 0003h,
  writes hang). **Never write FFxxh ports on the S2000.** The ROM gets read in a programmer (socketed 27C040, T48).

## Floppy write, the rocker (0.25, emulator-checked 2026-10-14)
- **Raw sector write** = the raw read `1F50:00BB` (CL cyl, DH head, DL sector 1-based, CH 3 = 1 KB, BX bytes,
  ES:BP buffer, AL 0 = OK) with two immediates flipped for the call: `1F50:0158` DMA mode 4 → 8 (memory to the
  FDC) and `1F50:0176` FDC block 6628 → 6631. The OS's own sector write (0FE4:A185) uses the same pair: `mov bh,8`
  + `lcall 1F50:01C8` (DMA ch1 setup), `mov si,6631` + `lcall 2BD5:0C2E` (send the FDC command).
- FDC command blocks in RAM: 6628 = `04 07 01 09 46` (READ DATA, MFM), 6631 = `04 07 01 09 45` (WRITE DATA). Both
  share the tail at 662D (N, EOT, GPL, DTL); the raw read sets EOT 63h and ends each sector by the DMA count (TC).
- Rosetta's knob block = the last 1 KB of the hi code, so it sits inside the OS file's FAT chain (the OS never
  allocates it) and the loader reads it with the code. The emulator's FDC model now does WRITE DATA too.
- **An editor's rocker** = `[73A4]`, filled from the remote panel's message at 1BD3E (`add [73A4],al`
  beside the wheel's `add [73A5],ah`). Half push = ±1, full push = ±5. Stock (0FE4:0478): ±1 = cursor step
  (`2345:0258`), ±5 = a jump (0FE4:05E2; lists move 5 entries, 1F50:05CE). Rosetta takes it on its own pages so
  the stock page underneath doesn't move its cursor. The S2000's own ring comes in somewhere else: see "Multi, the EB16 and the ring" (0.54).

## Programs in RAM (0.26, mapped in the emulator by nudging the stock EDIT pages and diffing)
- Table at 0:B0D0: [74F4] program segments, then the sample segments (0 ends it). Header 192 B: +3 name, +0F program
  number (same number = layered), +2A keygroups, +01 the first keygroup's segment; each keygroup's +01 = the next.
  The selected number is [758A]. A boot floppy's programs + samples load with the OS.
- Keygroup (192 B, S1000 layout first): +7 filter freq, +8 key track, +12..15 ENV1 A D S R, ENV2 R1 +20 / R2 +9D /
  R3 +21 / R4 +23, L1 +9C / L2 +9E / L3 +22 / L4 +9F, +95 resonance, +97/98/99 FILTER MOD 1/2/3 amounts. Zones at
  +22, 24 B each: name, vel lo/hi, cents, semi, level, filter, pan, loop; +22 = the sample's segment.
- Program header +56 = FILTER MOD 3 source (0 none, 9 Env1, 10 Env2, ...). An S1000 program loads with no source
  and ENV2 L1 = L2 = 0 (flat): Rosetta routes the ROSETTA ROM programs' filter env itself (sy_fixrs).

## The filter of a sounding note, and the slide (0.39, read from the OS + emulator, not heard yet)
- Voice struct: +0A = MIDI channel (0-15). Cutoff (log 0-FFF) is worked out again every ~15 ms by `2345:59A5` = [F8] + MOD 1 [18C] + MOD 2 [192] + MOD 3
  [198] (each `2345:5388` / 4: amount x a far pointer to the source), and the chip glides there. Resonance = [21], or'ed in at 4FBC (note-on) and 5746.
- ENV2 = `2345:5E72`: stage [10D] 1-3 on the way to [9B] [9C] [9A], 4 = there, 5 released to [9D]; level [138], rate [152] x [84B0] (12Ch) x 44 x ticks; out
  [12A] (velocity in it). `2345:5FA3` is ENV3 with the same layout ([10E], [AC].., out [12C]): not the filter.
- Program header +48 = Mono Legato, +6E portamento rate, +6F type, +70 on. Overlapping notes with Mono Legato on keep the voice and ENV2 runs on. Portamento
  also glides between separate notes.
- **A higher rate is SLOWER** (read and measured 2027-01-01): 2345:42AD makes 103 - rate (times the interval / 4 when +6F isn't 0), 2345:53CE moves the
  pitch by ticks x that / 4 in 1/256 semitones. An octave takes 61 ms at rate 0, 68 at 10, 100 at 40, 0.22 s at 75, 0.48 s at 90, 1.57 s at 99.
- **CC 65 (portamento on / off) is dead code in the stock OS**: 2B9D:02D6 sets bit 7 of the channel's flags [7BD7 + ch], and the note-on (2345:42A4 / 42F8)
  glides when it is set, but nothing jumps to 02D6. Rosetta 0.39 does.
- Emulator: without tools/lab/livechip.py every note ends after ~0.15 s (the OS reads the voice's position and level back from the chip).
- tools/hotswap.py on hardware (2026-12-20): 0.37C -> 0.38C in a running S2000, 22 KB in 14 s, no restart, effect back on.

## Opportunities (for Rosetta)
- Menu flow: skip LOAD/SAVE "DISK or FLASHROM" when there's no flash (it already detects "No Flash ROM fitted"), and skip "FLOPPY or HDSK" when there's no SCSI disk. That makes LOAD one press instead of three. Faster key auto-repeat. EFFECTS is a dead key without an EB16, so make it the Rosetta FX page.
- Faux FX: hook the note-on at 2B9D:016C (doubling, detune, harmony, echo repeats scheduled from the tick). Per-voice pitch, level, pan and filter LFOs. Unlock the chip's delay engine.

## Next
- Ghidra (x86 real mode 16-bit, base 0000:0000) or the capstone helpers. Follow 0FE4:0002 to the main loop, then the key/encoder dispatch, then the page/menu tables.
- Decide the first real feature (MIDI/perf, or live-FX mode). Free space is the 0x3E036 slack.

## Boot chip IC12 and starting without the LCD (2026-12-19)

- IC12 = 32 KB, runs from F800:0000, copies itself to RAM at 0 and continues at 000D:01F4. LCD code at 0x20E-0x2C3: 9 endless busy polls. It loads the OS file to 5000:0000 (all of its whole 64 KB pieces, not only 256 KB as we thought until 0.54), then a stub at 8000:FF00 copies it to 0 and jumps to 0:0050. No checksum check was found.
- Emulator (`tools/rom_emu.py`): stock chip + LCD boots to the home page; stock chip without the LCD hangs at 0x27A with 0 floppy reads, as on hardware.
- `tools/bootrom.py` patches a dump of your own chip; 0.35 does the same for the OS's 66 polls. Patched chip + 0.35 without the LCD reaches the home page. Confirmed on hardware 2026-12-19: LCD unplugged, the Gotek ends at T:14 (blocks 280-286, the end of the hi code) and PLAY sounds.
- The OS reads the LCD back in 3 places (0x10BEB, 0x10C0B, 0x23FAA), only to restore what a popup or meter covered, so a missing LCD does no harm there.

## The stock OS's SCSI remote, and the panel on it (0.36)

The stock OS is a SCSI target (ID 6 from the factory, "processor" type) with a remote protocol at 0FE4:BB5B-BFxx. Checked on hw 2026-12-19
with an ESP32-S3 as initiator (ID 7, no ATN, no messages out); a call takes 1.5-2 ms.

- `12 00 00 00 24 00` INQUIRY: "AKAI EMI S2000 SAMPLER   2.00". `03` sense, 4 bytes.
- `09 00 01 00 00 00` = MIDI over SCSI on ([7576]), `09 00 00` off. While it is on, the MIDI IN plug is dead (0FE4:0CC8) and outgoing MIDI that
  goes through 0FE4:0C2A (far: 0FE4:0C3B) lands in the SCSI ring 0400 / [81C2].. instead of the UART ring.
- `0C 00 n n n 00` + data = MIDI in. `0D` = 3-byte count of waiting MIDI out, `0E 00 n n n 00` = fetch it.
- `20 m a b c d` + 5 data bytes = front panel. Byte 0 = 40h | key = press, C0h | key = release (key = row * 4 + column, matrix 73C4, active low; it stays
  down until released). Byte 1 adds to [73A4]/[73A6], byte 2 to [73A5]/[73A7] (data wheel). m = 2: also jump to mode/page a b c d ([762B]).
  Tested on hw: LOAD 8, EXIT 5, SAVE 25, EFFECTS 12, GLOBAL 13; even a 0 ms tap counts.

0.36 adds src/rosetta_panel.asm (3E48:0000, between the dragon and the menu code):
- every LCD write (41 command + 22 data sites in the OS, ours, the dragon) also goes into a copy, so the text is there without an LCD. The 3 LCD reads
  come from the copy too.
- INQUIRY with CDB byte 1 = 12h: byte 2 = 0 text + cursor + change counter, 1 / 2 custom characters, 3 mode / page / version.
- `20 13 ..` = two MIDI messages into a mailbox, played from the main-loop tick when MIDI IN is between two messages: keyboard and pads work together.
- Rosetta's SysEx replies use 0FE4:0C3B, so PING / PEEK answer over SCSI too.
- tools/panel_emu.py tests all of it, with and without an LCD.

## SysEx over Wi-Fi, and the hi code that survived a power off (2026-12-20)

- The stock MIDI-over-SCSI commands (09h / 0Ch / 0Dh / 0Eh) carry Rosetta's lab SysEx both ways through the panel's `/akai` page: PING in 77 ms on
  hw, no MIDI cable (`tools/wifilab.py`). Keep 0Ch pieces under the 256-byte ring. While it is on, the MIDI IN plug is dead (not in 0.37, see the last part).
- **The loader kept the last build's hi code after a quick power off / on**: CPU RAM holds its data for a while, and the check only looked at the
  header ('RSHI' + version). 0.36C was found running 0.36's hi code on hw (14165 of 14336 bytes the same, the rest variables). 0.37 always reads
  the floppy (`tools/warmboot.py` shows both in the emulator). Not proven: half-faded RAM passing the same check as a cause of odd boot crashes.
- **Moving taps, idea under test**: a sample can fall between the two gain writes of a pair (about 15 % of the passes; fits every row of
  docs/crackle_hunt.md). 0.37 can write both gains of a pair a fixed time after the chip's sample clock (reg A fn 0 moves once per sample); CC 31 sets the
  time, 0 = the old way. `tools/lab/synclive.py` patches the same into a running 0.36C over Wi-Fi. Emulator-tested only.

## Akai's own sound-editing SysEx (2026-12-20)

`F0 47 ch op 48 ... F7`, numbers as two 7-bit bytes (low first), data as nibbles (low first). Stock OS code (0FE4:6B1B, table 2D95:03B0, 3 bytes per op).
- 00 status, 02 program names, 04 sample names, 06 / 08 / 0A whole program / keygroup / sample header. 27 / 29 / 2B = a piece: item(2) keygroup offset(2) count(2).
- 28 / 2A write a piece (same head, then the data): answer `16 .. 00` = done, `01` = no such program / keygroup. Only the bytes named change. **No range check.**
- Offsets = the headers in RAM (above). Program header also: +18 pan, +19 loudness, +1A velocity, +21 / 22 / 23 LFO1 rate / depth / delay, +24 mod wheel, +42 tune semis.
- Op 15 sets the exclusive channel: don't send it by accident.
- Asked for a program number past the end, it answers with its **last** program. Read how many there are first ([74F4]), or compare the name.
- **In the code** (2027-01-01): 0FE4:6040 takes the bytes, 60F5 calls the handler in [7DE6]. 6B1B looks the op up ([7DEB]), its parameters go to
  7E11 on, and with the last one 6B81 jumps to the op's own code ([7E2C]). The data of a write goes to A0D0 and 6ED8 makes the same jump
  again. 27 / 29 / 2B = 7C0E / 7C1A / 7C32 (they add 1 to [7DEB] for the answer), 28 / 2A / 2C = 7B35 / 7B3E / 7B69.
- **Every one of these commands moves what the S2000 itself is editing**: the lookups 2345:34F6 / 3526 / 3586 put the program [7374] [7635], the
  keygroup [7376] [7674] or the sample [7378] [7639] there, and a read doesn't even redraw the page. With RS SAW on the DELETE page, a phone
  page that read RS SUPERSAW, and then GO: RS SUPERSAW was gone. EDIT opened the program somebody had just read, and the wheel
  changed that one. Stock does it too. 0.54: `sx_run` puts all six back after ops 27h and up and 06h / 08h / 0Ah (they add and delete nothing).
  Read the op before Akai's code runs: afterwards [7DEB] is the answer's number, or FFh (the end of the message). After an op that deletes, the
  old pointers must not come back, their headers may be gone.
- Over SCSI the reply ring is 256 bytes and the S2000 waits ~10 ms for a reader, then drops: keep an answer under 200 bytes and fetch it at once.
- Tested: reads and writes in the emulator (tools/lab/akaisx.py), status and piece reads on hardware over Wi-Fi (~80 ms each). Writes on hardware: not yet.
- Phone page `/knobs` (panel: knobs.h, sx.h): 20 sliders, all keygroups or one, undo. test/knobs_emu.py + test/knobs_test.js run the real page against the
  emulated S2000. sx.h itself has not run on the panel yet.

## MIDI IN stays alive during SysEx over SCSI (0.37, emulator-checked 2026-12-20, NOT on hardware yet)
- Stock: the plug's interrupt (0FE4:0CC8) throws bytes away while [7576] = 1, and 09h (0FE4:BC27) also leaves the parser wherever it was. So any
  SysEx visit could eat notes or leave one hanging.
- 0.37 (`src/rosetta_panel.asm`, `keep` +12 and `switch` +15): the interrupt keeps up to 200 bytes (64 ms of a full cable). "On" first finishes what
  is in the ring (0300-03FF), then remembers the parser's state (7BD3-7BD7); "off" puts the state back and the kept bytes into the ring.
  Not handled: "off" while [7DF2] = 1 (an answer nobody fetched): the kept bytes are dropped, as stock does.
- The panel (`sx.h`) switches off and on again between messages every 15 ms, so a long batch does not fill the buffer.
- Tests: `tools/lab/midiin_check.py` (SysEx after every byte of a phrase, 0-11 bytes during it): 0 of 125 wrong, 0.36C 115 of 125.
  `tools/lab/midiin_race.py` (a byte forced in at every instruction of the switch): 93 possible places, 0 wrong.

## The effect on the phone (0.37, emulator-checked 2026-12-20, NOT on hardware yet)
- INQUIRY `12 12 04 N 24 00` = the effect's settings and the name of effect N, 36 bytes (layout: `src/rosetta_fxpage.asm`). First byte 0 = the hi code
  is not in yet; 0.36C answers with the text page ('R').
- Setting: MIDI CC 102-108 and 20-29 through the pads' mailbox, so MIDI IN and SysEx are not touched. CC 102 for effect t of n = ceil(t * 128 / n).
- Phone: `/knobs`, Effect side (knobs.h), panel `GET /fx?n=N|all` (sx.h). Tested with test/knobs_test.js against the emulated S2000: all 22 effects, 16 controls.

## Why notes stutter while you browse programs (found 2026-12-20, emulator; 0.37 fix NOT on hardware yet)
- Every program change calls 2345:7B3E. With both EB16 effect blocks off ([8535] / [8536] = 0) it goes to 2345:7CD2: port 88h = 80h, port C0h bits 3-5 =
  100b, voices 15h / 17h / 0 / 10h reset, then `mov cx,0 / nop / loop $`: 65536 empty counts. MIDI bytes pile up meanwhile.
- It does that also when that loop was off already. 0.37 (`src/rosetta_nowait.asm`, two hooks from the hi code): the wait only the first time, or when
  [7349] (port C0h's copy) was not at "off" before. Worst wait for a note: 80194 -> 10581 instructions (`tools/lab/browsecheck.py`).
- Listen for on hardware: a tick when a new note lands on voice 0, 10h, 15h or 17h right after a click (stock had let those fade first).
- The hi code has 38 bytes left below kn_blk: strip the crash reporter (rosetta_trap.asm) or move kn_blk before adding more.

## Guest effects (0.47C)
- An effect is only a list of taps (tools/fxbank.py). Two slots of 146 B at the end of the effect list are filled from outside: hi header +4B = where (word), +4D = how many slots, +4E = bytes each.
  There: the 5-letter names for HOME, then the effects (name 8, feedback limit, still taps, moving pairs, then the taps). Write over the SysEx lab (F0 7D 53 03), counts last, then pick it with CC 102.
  The phone's /knobs page has 14 to send; a slot that plays is never written. They are gone after a power-off. Hw 2026-12-20: all 14 arrive and play, 0.19-0.26 s each.
- **A chord from one delay line:** three resonators on one line share one feedback sum and fight. Instead the loop is the period all the notes share (4:5:6 = major), and n taps per loop on the
  output let only every n-th overtone out: C, E, G at 6.2 x, everything between at 0.1 x (calculated, tools/lab/fxaudition.py).
  Hw: a low C (saw) comes out as C 0, E -9, G -10 dB, the notes between -24 or less. It rings only what is in the sound: one high C has no E in it. So drums, noise, low notes.
- Six new built-in ones: CHORD, ENSEMBLE, GATED, SLAPBACK, RHYTHM, RADIO. Room came from the old lab commands and REV HALL using the hall's taps. About 180 B free.
- CC 102 spreads 0-127 over the number of effects, so with 30 instead of 22 each effect sits at another value.

## Resample groundwork (emulator, 2026-12-21)
- On the REC page (mode 4 page 5) a MIDI note-on does not play: 2B9D:012A `test [7A86],1` is set there, so the note is
  latched as the record trigger (`or [7A86],2`, `mov [7BE8],dl`, `retf` at 2B9D:013A) and never reaches the voices.
  The retf is followed directly by the normal path (013B), so a NOP there = latch AND play.
- Entering the input (0FE4:53BF) calls C841 = all voices off. During a take the OS sits in the record loop
  (2345:2781 / 27F8 DMA wait), so the main loop, and with it MIDI note handling and the pan glide, doesn't run.
- So resampling (S2000 out -> its own input) needs: notes kept/played during the take (MIDI pumped from rec_wait),
  voices 0, 10h, 15h, 17h kept away from MIDI notes (input writers + monitor), and the trigger latch bypassed.
- 0FE4:53EB loads delay preset 2 and 53D4 waits one full line period, but no take calls it: it is the DAT backup's. So the
  Rosetta effect stays on while recording.

## FILTER on the delay line (hw lab 2026-12-22, 0.49C, tools/lab/filtbus.py through the panel, model tools/fxfilter.py)
Idea from the M-DC1 lane: feedback taps 1-2 samples long make the line itself a 2-pole resonant low-pass,
H = 1 / (1 - a1 z^-1 - a2 z^-2), a1 split over two taps (one tap stops below 1.0).
- **Feedback taps run one sample shorter than set**: set 1 = nothing heard (0 dB everywhere), set 2 = a real
  1-sample loop (one tap 0.5: within 0.1-0.5 dB of 1/(1 - 0.5 z^-1), three runs), set 3 = 2 samples. So the filter
  is taps set to 2, 2 and 3. (fxbank's "delay >= 2" was right for feedback.)
- **It works**: GUEST 1 with those taps at 4.7 kHz, resonance 0.5: measured response within 0.2-0.3 dB of the
  model, peak 4640 Hz (model ~4700). 2.3 kHz res 0.8 and 1.1 kHz res 0.5: 1.0-2.7 dB (reference near the floor).
- **The catch is level**: an all-pole low-pass has gain 1 / (1 - a1 - a2) at the bottom: +15 dB at 4.7 kHz,
  ~+48 dB at 1.1 kHz, +68 / +81 dB at 533 / 257 Hz with resonance 0.8. The line clips (hard) above that, so the
  send has to come down by the same amount. Send byte 1-7Fh = 42 dB of range; a normal note at WET 99 already
  needs ~15-20 dB less. Below ~1.5 kHz the lab needed MIDI volume (CC 7) down too, and the dry is still there:
  the S2000 rewrites a voice's dry L/R all the time (a write over the lab mailbox reads back unchanged).
- **Noise** (model, the 16-bit store rounding, not the quiet input): 32 dB under the signal at 257 Hz, 38-42 at
  533, 47 at 1.1 k, 54 at 2.3 k. After a note only a DC offset / a hum ~7 dB over the floor stays.
- To make it an effect: (1) dry off for the voices that feed it (program stereo level 0, or an OS hook after the
  ~15 ms level writes), (2) send per pass = base x (1 - a1 - a2) so the loudness holds when the cutoff moves, with a
  fixed voice level drop for the bottom 25 dB the send can't reach, (3) cutoff / resonance / env from CC 74/71/12/75
  every 2 ms tick, a2 written before a1 when closing (stays stable between the writes). Under ~300 Hz it clips: drive.
- Lab over Wi-Fi: tools/lab/labcore.py PANEL=address sends the lab SysEx through the panel's POST /sx (pokes batched,
  peeks answer in the same reply). The panel waits for an answer to every message but a poke, so select = CC 102.

## CRUSH: bit crusher + decimator on the CPU (0.50 work, hw 12-22)
- Route (src/rosetta_crush.asm): the delay line records the voices' send (as REVERSE). The hi tick copies every 256 new
  samples out (OS DMA 2345:1AA0), masks low bits (BITS) and holds samples (sample-and-hold, 8-bit phase: the
  decimator), copies them to a 16K-word ring at FE0000 (1AC8). Voice 29 loops the ring at rate 1000h, cr_lat = 1088
  samples behind the line. No drift: hw ran with 0 late slices in every take.
- Presets (rev_tab byte 0 = 2): LO-FI 12 bit 26 kHz, 8 BIT 8 bit 16 kHz, CRUSH 5 bit, DECIM 16 bit 5.5 kHz. TIME scales
  the rate, RATE the bits, WET is the drive (the line peaks ~-5 dBFS for a hot saw at WET 99).
- Measured in one recording (tools/lab/crushcal.py): 27.7 ms after the clean note (+-1.6), level 0.0 dB with the ring
  voice at envelope level 7FFFh (3200h = -8.4 dB, 741Ah = -1.2 dB). The copy is inverted (the line is): no matter, fully wet.
- Main-loop gaps on hw (maxgap, with lab traffic): up to 29 ticks = 15 ms. That sets cr_lat (gap + a slice).
- DRY OFF: the OS writes a voice's dry L/R (reg 7 word 0) only at 2345:5385, inside 536C-5387, right before the send
  (send84). Zeroing it afterwards from kfx_send left one or two samples of dry out at every voice update (~2 ms):
  needles on the output (hw: 1000+ steep steps in 1.4 s, gone with the hook). The hook now: 2345:5377 `ja` -> 5380,
  5380 = `pop bx / lcall dry_out / ret`; both ways of the stock gate meet there with ZF = 1 for "no dry"
  (0:8539+[si+86] bit 0, the stereo-mix-off table; [si+86] = 2 for normal voices, so the stock gate never mutes them).
- The divide-error vector: the OS sets 2345:170B at boot. The 12-18 crash reporter is gone (hi code space); int0_os
  puts the OS's own back (a hot swap from 0.34-0.49 builds left it pointing into the hi code).
- Hi code space: 8 bytes left before kn_blk's 1 KB block at 4400h. The next effect needs room (live reverse history
  starts at 4800h).

## KEY REC: stock parts for "sample to key" (emulator, 2026-12-25)
- **The record page's MIDI trigger is stock.** 2B9D:011D (note-on): if [7A86] bit 0 (set by the record page's
  monitor, 0FE4:37E2) -> [7A86] |= 2 and [7BE8] = the note. On the meter page 0FE4:382F copies [7BE8] to [750D] and
  [87A2] = the next sample's ORIGINAL PITCH (a key sets it). In the armed loop (0FE4:3A98): [7502] = start type,
  0 = THRES ([7A87] level + [7503] >= 40h), 1 = MIDI: 0FE4:3ADE `test [7A86],2` -> start at 3AFD.
- **COPY keygroup** = near 0FE4:31EA, dh = 26h (27h = DEL): 2345:16BB = es = the program header of [7635] (FTAB
  index); walks [7674] keygroups; finds a free 192-byte block in the pool (segments 6000h + 0Ch*n, 3EEh of them,
  byte 0 = 0 = free); copies the current keygroup there and links it IN FRONT of it. CF = 1 = no room. The caller
  (0FE4:184D) then stores the count in header +2Ah (max 99) and [7640] = count - 1.
- **New program** = 0FE4:324B (TEST PROGRAM): 192 B header template 0:1626 + 192 B keygroup template 0:16E6 into
  the staging 0:A0D0 / A190, zone 1 name "SINE" (0:1866) at +22h, header +1 = A190h, then near 0FE4:3035 (si =
  staging: checks free blocks (2345:151A, message 18BEh if full), allocates (2345:1506), copies, 0FE4:22F3 links
  every zone to its sample BY NAME, 2345:1E50). Header: +0Fh program number (0-based), +10h MIDI channel, +2Ah
  keygroups. Keygroup: +3 / +4 span low / high note, zones at +22h + 24*n (name[12], +16h sample segment, FFFFh = none).
- 2345:16C5 = es = keygroup [7674]; 2345:16DB = es = sample header [7639]; 0FE4:22F3 = relink zones by name.
- The 2-column x 8-row front panel matrix has 15 switches: KR7 x KC1 is free (service manual p63; OS keymap
  2D95:0030 has 00 there = r7c0 in the emulator). A footswitch jack can go there.

## Booting from SCSI, and the 64 KB inside the OS file (0.54, emulator, 2026-12-31)
From the boot chip's code, and from running the original chip in tools/rom_emu.py against tools/scsi_emu.py (a disk + the MB89352).
- **Order of the boot chip:** floppy, flash ROM, then SCSI and the floppy in turn. SCSI = ID 5 only, 512 or 1024 byte blocks, first
  partition, first volume, the first folder entry of type 63h with 0Ah in byte 15. No checksum.
- **It loads the whole file**, size >> 16 pieces of 64 KB to 5000:0000 up, then a stub at 8000:FF00 copies the first 256 KB to 0 and
  jumps to 0:0050. So the fifth piece of a 320 KB file is left at **9000:0000**. The OS uses 9000:0000-2001 soon after its
  start; the boot dragon runs before that and moves the hi code to 4000:0000. It checks the first word ("RS") and the last word
  before the knobs block (HI_MARK, another one per version), and wipes the first, so a quick power off / on can't show an old one.
- **The last 256 bytes of the first 256 KB (3FF00-3FFFF) never arrive.** The copy stub sits on top of them, so after a power-on that corner holds
  the stub, not the file. rosetta_menu.asm ends its code before it (offset 1500h) and keeps only buffers there that are written before they are
  read. A build of 2027-01-01 with code there worked in s2k_emu.py and came up wrong with the real boot chip's code. mkbaby.py now refuses
  it, and s2k_emu.py fills the corner with A5h.
- 9000:0000-FFFF is real RAM (hardware, 1 unit, read over SysEx: steady power-up patterns, no mirror of 1000, 5000 or D000).
- The file on the floppy has to be a full 320 KB for it (the chip rounds down): mkbaby.py pads it.
- What went wrong before 0.54, each seen in the emulator with the words on the screen (`ROSETTA+ FAILED / EXTRAS ARE OFF`):
  0.28 has no SCSI path at all (0.31 brought it). A disk tool copies the floppy's OS file as 280 KB, and the loader read 64 KB
  at 256 KB = past the end. With an ordinary floppy in the drive the loader took that one's blocks and gave up. An OS saved
  while HDISK ID = 4 looks for its own file on ID 4: **[75E8] = the disk ID is saved inside the OS**.
- **The OS's own start-up load** (0FE4:83BC, [75B7] = device: 0 floppy, 1 hard disk, 2 flash) loads sounds from floppy and flash, but
  from a hard disk it only looks for a newer OS (0FE4:84C0-84F1).
- **Hard disk layout:** 8 KB clusters, at most 7680 (60 MB) per partition; volumes at 0CAh (16 bytes each), FAT at 70Ah (4000h system, 8000h
  end of a folder, C000h end of a file), sum of the header at 0C6h, partition table at 4400h, "TAGS" at 4600h. A volume of type 3 has a
  2-cluster folder (510 entries), type 1 has one (126). tools/mkhd.py writes the same bytes as the S2000's own FORMAT.
- FORMAT measures the disk by reading back the DMA address (port C004h) after each transfer.
- **SAV and the FDC (0.54):** the raw call 1F50:00BB doesn't care which floppy is in, so SAV reads block 273 first (RSHI + this
  version). Its errors come back as FE / FF, the values the SAV field uses for "..." and idle: that's why it never said ERR.

## Bugs found while writing the testing guide (0.54, emulator, 2027-01-01)
- **Silent after power-on:** the OS's start-up load fills the memory but picks nothing. The picked number [758A] stays 35 (HOME says 36),
  HOME names the edited program [7635], and the list of programs that play ([74FB] first, [74FA] how many) is empty. pa_poll now
  picks the number of the program HOME shows, as long as nobody picked one, nothing plays and it isn't Multi.
  A load with CLEAR puts [758A] back on 35 too, and a renumbered (EDIT, `Pnum`) or deleted program leaves [758A] on its old number: the
  same empty list, so the bare sample on every page but EDIT, which plays [7635] itself. So any page but HOME forgets that somebody picked,
  and EDIT waits until it is left (the number passes other programs' on its way). On HOME an empty number stays: the ring counts through them.
- **EDIT SINGLE, `Edit monitor`** (PAGE+ twice from the program's first page): SINGLE = only the edited program sounds, ALL = the whole list
  of programs that play. The table B0D0 is kept sorted by number, so programs with one number always sit next to each other.
- **ARM deletes a sample:** 0FE4:3907 calls 38B6, which deletes the sample with the next take's name [87A3]. Stock shows that name on the
  page in front of ARM. We hid the page in 0.16, and every sample the wheel stops on puts its own name there. arm_name: only the
  last take is replaced, any other name that is taken gives "REC nnn".
- **A system saved with a moving effect on** had its LFO slots switched on and the delay lines' places filled in: the next boot hung in the
  dragon. s2k_dragon.asm clears fxon and the run variables (`fxclr`, 8 in a row) before anything runs.
- **The key scan reports a press up to 25 ms late** (the 50 ticks above): an ABORT that ended a take came in again after it and armed the
  next one. rs_abort leaves a mark (eatrec + 10h) and rec_key eats that one press. Only that one: KEY REC arms itself right after a take.
- **Live reverse:** a chunk of N needs N x (1 + END % x the octave's speed) of history (18944 samples at 44, 22 or 11 kHz). Too long now = half the length.
- **SAV and SAVE KEYS** ran once per wheel event, and a click can be two events. `ks_new`: once, until the cursor moves or the page opens again.
- **Room:** the menu code has 8 B left (before 3FF00, see above), the hi code 2 below kn_blk (4000:4800, 1 KB, saved by SAV), both counted in 0.54C. Free in kn_blk: +1E8h..1FFh, +39Fh, +3E0h..3FFh;
  a buffer there must be set before use, since an old stick's block is copied into a new version.
- **Hot swap:** the new code waits at 4000:5000 (segment 4500h, the live reverse's memory, 44 KB); builds before 0.49 keep 4A00h.

## Samples over SCSI in blocks, the OS's own way for an editor (2027-01-01, emulator: Rosetta 0.54C and Akai's OS 2.0; ✅ reading on hardware: 1 unit, 0.53C, through the colour panel)
Rosetta PC's "Receive from sampler" uses it (pc_app/src/isorecv.h). tools/lab/akaibus.py runs the OS's real SCSI handler and sample memory in the emulator.
- `09 00 01 01 00 00` = MIDI over SCSI on, with blocks ([8213] = 1). `09 00 01 00 00 00` = on, without.
- The request goes in with 0Ch, 18 bytes (Akai's RSPACK): `F0 47 00 0C 48`, sample number (2 x 7 bit, low first), first word (4 x 7 bit), how
  many words (4 x 7 bit), `01 00 F7`. A number that isn't there gives Akai's `16`. The sample's length is not checked.
- Then `0D 00 00 00 00 80` = 3 bytes, high first: how many bytes still wait. `0E 00 hh mm ll 80` = the next block of raw 16-bit words, low byte first,
  an even count (4096 and 2048 tried). The count has 24 bits: ask for 8 M words at most in one go.
- 09h off and on between two blocks doesn't disturb it, so notes go on. A new request takes the place of the old one. The screen says SENDING SYS EX /
  ABORT until the last byte was fetched: a request for one word, fetched, brings the page back.
- A 4096-byte block takes about 68 ticks (35 ms) in the emulator. On the real S2000 a 2048-byte block takes 15 to 26 ms, 80 bytes 6 ms (measured on the SCSI wires, the
  panel's ESP32 calling). Through the panel the Wi-Fi costs more than that: 8 to 13 KB a second in the app. With a SCSI card nobody has timed it yet.
- The whole memory of the real one (10 programs, 36 samples, 472,002 bytes) came out right: the sound the same as on its boot disk, headers and programs the same as in an
  emulated S2000 that started from that disk. SENDING SYS EX came and went as in the emulator, after a STOP too.
- Emulator trap: the OS's loader asks the floppy for the next 1 KB and only then stores the last one, from the same buffer (0:90D0). The floppy in `tools/s2k_emu.py` answers at
  once, so the sound of a loaded sample sits 1 KB too early there. `akaibus.py` starts with a slower one: then all 36 boot sounds are as on the real S2000. Other tests that
  use s2k_emu.py alone still have it: don't check loaded sounds with those.
- The other direction is there too, not used yet: the 0Dh message (ASPACK), then `0C 00 hh mm ll 80` carries the block into a sample that exists.
- **Without blocks** the same request starts a dump in Sample Dump packets (`F0 7E 00 02 pk`, 40 words in 120 bytes, checksum). After each one the OS
  waits for 7F / 7E / 7C / 7D = ACK / again / wait / cancel (0FE4:68E5: 400 ticks, 4000 after a header, 65535 after a "wait"), then it goes on by itself.
- **No new request while such a dump waits.** The wait loop reads MIDI itself (68F9 calls 6040), so the new one runs inside the old one. A cancel ends
  only the inner one. The outer one goes on with the other's variables ([7E04]-[7E10], [7E2A]), up to 65535 ticks (33 s) for one answer, and while
  09h is off that loop doesn't look at SCSI (BAE4): it looks like a hang. So: cancel, wait until it is quiet, then ask.
- **[8213] counts when a request runs, not when it was sent.** One that had to wait while 09h went off comes as a packet dump, to nobody. A cancel sent
  right behind it ends it. Only one cancel counts for each time the ring is read, so put no second request in front of it. With nothing running a
  cancel does nothing.
- **The OS takes a request in the middle of its own long work.** Time stretch (0FE4:4B8E-4C40) looks at SCSI after each step (4C05 calls BB37), and its memory
  routines call 0FE4:01C5 = 6040 (messages) plus the voices, unless [811B] or [8060] bit 0 is set. Tried on both: the block and the stretched sample both come
  out right, word for word. Only the screen goes back to the page while the stretch is still running.
- While a part waits, SENDING SYS EX is modal: no key works but ABORT. So nobody can start anything else on the S2000 between two blocks, only between two requests.
  What ends it (tried on OS 2.0): the last byte fetched, ABORT, or a packet dump that comes after it. What doesn't: a cancel, 09h off, a request for 0 words
  (then nothing waits, but the page stays). After ABORT and after a packet dump the old count still stands in 0Dh: it means nothing by itself.
- A trap in Akai's own OS: when a question is open (`Delete 1 sample?` ABORT / GO) and a sample is sent or received over MIDI or SCSI, the page behind it is drawn
  again when that is over (DEL / NAME), but the keys still answer the question: NAME deletes, without asking. On OS 2.0 it takes the sample that was just sent
  or received. Messages that only read or change bytes leave the question on the screen. Every question in the OS has ABORT and GO (or CONT) in its second line,
  so Rosetta PC looks at the screen before each sample and waits until it is answered (`upAsks`). Without Rosetta nothing can see the screen.
- **It moved the sample the S2000 itself is editing** ([7639]) to the one that was asked for, and the page was drawn with that one: after a backup, DEL or
  the wheel on an edit page hit the last sample that had gone out. Stock does it. 0.54 rewrites those 41 bytes in place (0FE4:7104): the number
  is there only for the lookup. Putting it back after the command (as `sx_run` does for the others) is too late: a packet dump draws the page
  before the command is over, so the page showed one name and DEL took another.
- Sample header byte 134 (86h): the OS puts a 1 there when a sample replaces one of the same name. Found nothing that reads it.
- While 09h is off and a dump goes to the MIDI OUT plug, a SCSI command waits up to 400 ticks for its turn.
- When 09h goes off in the middle of an answer, the rest goes out of the MIDI OUT plug: ring 3B05:0000, [100h] = how many, [102h] = where; 2345:0A76
  waits while it is full. An emulator must empty it (one byte in 0.32 ms), else that loop never ends.
- **A sample that comes in as a Sample Dump gets a length rounded up to 16 words.** The words of the original stay as they were.
- Addresses in the headers belong to one S2000 only: bytes 1-2 of a program's header and of each keygroup, 38h / 39h, 50h / 51h, 68h / 69h, 80h / 81h
  of a keygroup, 16h-19h of a sample.

## Multi, the EB16 and the ring (0.54, emulator, 2027-01-01)
- **Single or multi play is one byte, [7A2A]** (1 = multi), and only 0FE4:03D9 changes it (al = the new state; it also rebuilds the list of
  programs that play). Stock calls it on the SINGLE key (0), the MULTI key (1) and GO on GLOBAL's `SMF Song play` (1, 0FE4:D6B6).
- **[84E0] = 1: an EB16 is fitted.** `prog_entry` then leaves the MULTI key to Akai's pages, in every build. 0.50C took the "1" away from the MULTI
  key in the normal build without looking at [84E0], so with an EB16 the pages were Akai's but every channel played the one program on HOME.
  `mode_hook` (0FE4:039D, both keys) now asks: SINGLE = only back on HOME itself, MULTI = on with an EB16 or in the sampler build, otherwise untouched.
- **EDIT from MULTI** is mode 3 and edits the program of the part picked last (after power-on that's part 6, empty). Its sounds and the other
  parts' keep playing. Keygroup pages start on KG 1, one flick of the ring to the left = ALL.
- **Deleting on a disk:** `FL DELETE` has GO on the right, the question after it has GO on the **left**. A right press there stops without a word.
- **The ring round the big knob** (Akai: SELECT wheel) is on port 40h: bit 5 low = pushed, bit 2 = which way. Int 9 makes ±1 of it in **[73AC]**, at once,
  again after 1 s and then every 0.5 s. It has one step, no half and full. Stock (0FE4:0468, 04D0) moves to the next keygroup, part or letter of a name.
  The data wheel is bits 6 and 7 of the same port. There is a second ring routine, 2345:07DF, but its only caller hands it a 0.
  Rosetta took [73AC] for a value step until 0.54, and our tests only ever pushed [73A4], an editor's rocker. Test it with the port.
- **A name's letter cursor** only listens to [73AC]. An editor can't reach that: its rocker is [73A4], which the name page ignores.
- **Limits of our emulator:** the voice chip's play position isn't there, so a held note ends at once (patch 2345:5E01 `ja` to `jmp` and it lasts as
  long as the key). And a floppy that is swapped after the first read isn't noticed: start from the one you want.
