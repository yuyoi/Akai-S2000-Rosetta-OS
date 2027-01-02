# Rosetta S2000: what's possible (2026-10-13 dig)

The S2000 is a 32-voice sample-playback synth chip (L7A1045) with a 16M-word address space, a hardware
delay engine, per-voice resonant filter + envelopes, 8 individual outs, and a V53 we fully control.
Stock uses a fraction of it.

## Hardware facts that matter
- **Chip** (MAME l7a1045_l6028_dsp_a.cpp): per voice: 24-bit start/end, **RAM or ROM address space** (bit `s`),
  pitch 4.12 fixed (up to 16x), loop as length or **absolute loop-start address** (can be rewritten live),
  volume envelope (start/target/rate), resonant lowpass (16-bit cutoff, 4-bit reso, cutoff envelope
  target/rate; MAME models it as a Chamberlin SVF), L/R level, routing to 8 individual outs or the stereo
  pair, send to the delay engine. 8-point windowed-sinc interpolation. Second filter chip DFL (L7A0906)
  at ports 0xE0-0xE4 (still unknown).
- **RAM**: 72-pin SIMMs, 2 / 6 / 18 / 32 MB.
- **Flash**: two rear FMX008 slots (8 MB each, Akai). A hobbyist (tOri, reversing.pl) cloned it and made a
  16 MB FMX016: "their S2000 had 32 MB of flash". Clones are sold. The OS already has LOAD/FORMAT FLASHROM.
- **8 outs**: chip routing exists (keygroup "OUT Indiv"); the user's own DAC board replaces the IB-208P.
- **SCSI2SD** fitted: effectively unlimited disk.
- **Hidden in the OS**: an SMF song player (GLOBAL pages 17-22), MIDI via SCSI, the delay engine (now Rosetta FX).

## Step 0: code space
The menu blob is full (5.6 KB at 0x3EA00). Anything big needs a loader: at boot, read extra sectors from the
Rosetta disk into free CPU RAM (map free RAM with `s2k_ui.py memuse`), or reclaim the factory demo
songs/setups (user OK'd).

### 0.18 hardware result (2026-10-13)
- The boot ROM loads a fixed 256 KB and ignores the bigger size field. The 4000:0000 peek showed power-up junk,
  not "ROSETTA HI", and the 3EA0 jump table read back fine. 0x40000-0x4FFFF is never written on hw: 64 KB free.
- **Plan: a runtime loader.** OS raw floppy read = far call `1F50:00BB`: CL = cyl, DH = head, DL = sector (1-based),
  CH = N (3 = 1 KB), BX = bytes, ES:BP = destination, AL = 0 on success. It stays on one track (split the read
  per track), sets its own error frame ([8063]), skips the Akai directory read ([8060] bit 0x40), and has a
  ~4.4 s motor spin-up on first access (0FE4:A63B `cmp al,9`; Gotek could use less). Block b = cyl b/20,
  head (b%20)/10, sector b%10+1.
- Loader home: free junk 0x3E01B-0x3E200 (480 B, before the dragon), e.g. LOAD_SEG 0x3E02. It's called from
  lfo_hook (`call LOAD_SEG:0`, 5 B, first tick loads; state 0/1/2/3), checks a magic at 4000:0000, then calls hi
  init/tick. Popup text must sit in segment 0 (copy it to 0:8FE0, then `call 0FE4:0D4E` = timed popup, DS = 0).
- The dragon area (0x3E200 + 550 B .. stack) is also free after boot: ~1.7 KB more lo space overall.
- FDC: IR3 = int 0x0B = 0000:80F2 (`or [8060],20h`), unmasked by 2345:09BF. DMA ch1 = C001/C004/C006/C002.
- Emulator: tools/s2k_emu.py takes a disk image (env S2K_DISK, s2k_ui uses the .img next to the .bin): read data via DMA ch1
  + IR3, sense interrupt with nothing pending = ready change (the OS reads 2 bytes). With a disk the OS reads the
  catalogue at boot. 0.19 (emulator PASS): the loader reads the hi code, READY popup, hi tick runs, menus OK.

## Fan requests (YouTube comments, pulled 2026-12-15)
- **FX on MIDI CC** (@hucky29): planned, CC 102-107 (type, wet, time, FB, rate, IN).
- **Format HD** not reachable (@hucky29): fixed in 0.28.
- **Boot from ZuluSCSI / BlueSCSI without a Gotek** (@conlannormington4659, doktorhack on Discord): SCSI boot. @theprogrammerrolandmc3039's
  route: load from the Gotek, SAVE the OS to the SCSI disk (ID 5, vol 1), boot from that. The hi code then needs
  its own SCSI load path (today: ROSETTA+ FAILED). **Built in 0.31** (emulator-tested): SAVE OS writes 320 KB,
  the loader reads the hi part back through 0FE4:850B (find OS file / read chunks), the dragon resets the hi
  loader + menu FX state at boot.
- **Multi mode is missed** (@theprogrammerrolandmc3039: program / keygroup / MIDI ch without MULTI is confusing).
  The SYNTH page took over MULTI: the personality disks solve it (a sampler disk keeps stock MULTI, and so does every build on an S2000 with an EB16).
  Idea: one more entry in the SYNTH page's list (`< MULTI >  GO`) that opens Akai's MULTI, so the normal build has both and no second disk is needed. Needs the user's word and a little room in the code.
- **Auto-chop** (same user built it himself): chop every sample at transients, one keygroup-mapped chop program
  per sample. For the MPC disk.
- **Wavetable mode** (@NTRSN-Official): LFO / envelope / velocity scan the start point; more assignable CCs.
- **8 individual outs** (@daniyyel1317): hw/ib208_clone.
- **How-to: 90s sample CD ISOs on a ZuluSCSI/BlueSCSI** (@hoodybeatz): a README section.

Discord (#general-offtopic, searched 2026-12-15):
- **Hucky = @hucky29**: built **S2000 Bridge 2.0** (https://michaelsanois.github.io/s2000-bridge/): slice on a Mac,
  SEND, the program lands in the S2000 over a Raspberry Pi + PiSCSI; Mac app + AU plugin, free; recording and
  onboard FX work with Rosetta. He also put the Rosetta FX into his own SCSI/SysEx editor, so **FX on MIDI CC /
  SysEx** helps him directly. Uses the S2000 like an MPC (chopping breaks across the keys), wants pitched programs
  next. Worth a README link + a FX SysEx/CC map he can use.
- **Looney Tuney** (OG SYSTEMS' tester): 2 S2000s, one with an **EB16** fitted: wants stock OS 2.0 + EB16 on one and
  Rosetta on the other, side by side. Has no modern PC, so building a disk was hard: ready-to-write disks matter
  (OG SYSTEMS floppies, or a from-scratch personality disk with no Akai code).
- Most people use the S2000 like an MPC (Hucky, the user): the **MPC personality disk** first.
- **Hucky changed Rosetta itself** ("did some development work on Rosetta OS to get it working with my S2000
  controller plugin", 10-28): ask what he changed; upstream it if it helps everyone (and keep his plugin working).
  His Bridge sends break slices one per key; pitched programs (one sample across the keyboard) are his next step.
- **BUG (Looney Tuney, 12-14): changing TIME gives a "steppy" crackle**, most audible on PLATE, barely on RESO.
  That's a separate bug from the LFO crackle: fx_apply rewrites every tap's delay at once on each TIME step (a jump in
  all the reflections). Fix idea: crossfade / ramp the taps to the new delays (or mute-move-unmute) over a few ticks.
- Looney Tuney: "you can push it into crazy town and it doesn't crash" (keep it that way).
- **Effect slots (Looney Tuney's idea, 12-15):** two FX at once. One delay line, 30 taps: two presets can share it
  if their taps fit (ECHO 3, PINGPONG 3, CHORUS 8 fns, FLANGER 3; ROOM/HALL/PLATE ~20-30). Echo + mod pairs fit;
  reverb + echo with a lighter reverb. Both share one input + feedback (parallel, not series). UI: SLOT A / SLOT B
  on the FX page, warn when a combo is over 30 taps.
- doktorhack (12-13): ROSETTA+ not loaded from BlueSCSI **and** from his real floppy: the real-floppy recipe
  (OmniFlop, Akai HD format) is in the README now.

Discord (#general-offtopic + the IB-208P thread, read 2026-12-13 to 12-20):

**Bugs (Looney Tuney, on 0.30; checked in the emulator 12-20 against the stock OS)**
- **A time-stretched + renamed sample seems missing from sample memory.** Not lost in any path tried (home, LOAD, SAVE, MULTI,
  REC, GLOBAL, FX): it is added at the END of the list, and the page stays on the original. Stock does the same. **Fixed in 0.36C** (emulator): the
  new sample is selected when you leave the page. Not proven that this is all he saw: ask him to turn the wheel to the end.
- **MIDI channel on a ROSETTA ROM program**: works under EDIT PROGRAM > PROGRAM > second page. The SYNTH page (MULTI) had no
  channel knob: **added in 0.36C** (5th page, CHN; emulator).
- **Stutter when browsing programs**: one wheel step blocks incoming notes for up to ~67 ticks (~35 ms; emulator, not cycle exact),
  stock 67, 0.30 69, 0.36 69. So it is Akai's own. **Fixed in 0.37** (emulator): an empty count to 65536, see FINDINGS.
- Button changes confuse people, mostly MULTI = SYNTH. Picking effects needs a clearer page.

**Small features**
- Keep the other programs playing while one is edited (Looney Tuney; the stock OS mutes them).
- Next recorded sample lands on the next free key by itself (Looney Tuney, the Yamaha way). Close to auto-chop.
- One-step undo for sample edits (Looney Tuney, like the E-mu clipboard slot).
- Stock waveforms gathered in one program on a high channel, so a boot disk opens on your own sounds (Looney Tuney does this on a disk).

**Colour screen**
- REC light, RAM bar that turns red when nearly full, MIDI page: 16 channel meters with the note name under each (Looney Tuney, OG SYSTEMs).
- Orange-red night theme, dimmer at night (OG SYSTEMs). The dancer follows the BPM; she blushes when the effect is wet.
- "Old screen" view stays (agreed).

**Phone page**
- Velocity by where you hit the pad (OG SYSTEMs): already in, top of the pad = hard, bottom = soft. Filter and FX sliders (Looney Tuney: a filter sweep from the phone).
- Put freshly loaded samples on keys from the phone (Looney Tuney). Record the phone's mic into a sample (OG SYSTEMs).
- Print an effect into the sample on the phone, then send it back: stack as many as you like (OG SYSTEMs). Costs the S2000 nothing.
- Recall the last state / presets. Vector pad. Skins that look like another machine (MPC, S-50, Cheetah MS6).
- S2000 Bridge without a Raspberry Pi: the panel as its SCSI link (Looney Tuney wants the Bridge on a phone).
- Sequencer: OG SYSTEMs wants one for trying sounds, Looney Tuney doesn't. Low.

**Hardware / install**
- SCSI boot without another chip (doktorhack, BlueSCSI): built in 0.31, never run on hardware. He has the gear to test it.
- The panel next to a real SCSI drive on the same bus (Looney Tuney: ZuluSCSI inside; OG SYSTEMs: PiSCSI): untested.
- Plug instead of solder, ESP holder with screw holes, printed frame, small carrier PCB, printable A4 manual with trouble-shooting.
- Rosetta with an EB16 fitted (Looney Tuney has one): untested.
- barbare: IB-208P clone in KiCad (analog part nearly locked, everything socketed), files promised; RAM adapter boards up to 16 Mword.
- S3000XL: later, after the S2000.

**Dropped:** a custom-size screen (minimum order in the hundreds or more, gains a thin stripe: a printed frame covers it). The "can't pick
a sample" report (user error, his own words).

## Personality disks (the user's idea, 2026-12-14)
"When you put everything into one firmware, it's kind of shite." The point is **focus, not code space**: one
firmware with everything gets cluttered, too many menus to dig through when you want one thing. Want to do that
one thing: swap the USB stick, and only its menus exist. The S2000 loads its OS from disk on every boot
anyway, so **one disk / USB stick = one instrument**: a SYNTH disk, an MPC-style sampler disk, an ASR-style
disk, an FM disk... Plug in the stick and the S2000 becomes that device. Each personality gets its own 64 KB of
hi code and its own menus; the shared base (loader, HOME, disk fixes) stays common. Build: one personality per
image (fits one image per Gotek stick). Later the same set could go into ROM / onto SCSI as a boot menu.
Also (user): disks make **risky** builds safe, so a personality can be **built from scratch** (no Akai OS at
all): a crash = pull the stick, boot the stock disk. The emulator + the mapped hardware (voice chip, delay
engine, floppy, LCD, keys, MIDI) make that realistic.

## Roadmap from the user (2026-10-15)
- **MULTI = SYNTH** (stock multi mode not used). A top menu with arrows into the synth modes:
  - **ANALOG** (0.26): one-screen editing of the current program's keygroups (wave on ROSETTA ROM programs,
    filter, resonance, key track, filter env, amp env, drift / detune / LFO), on any program.
  - **FAKE FM**: 2-op FM single cycles precomputed per modulation index (a frame table), the index knob picks
    the frame; later swept from the tick (loop start per voice) for real FM-like movement.
  - **WAVETABLE**: frame tables (morphs, formants, PWM) scanned by moving each voice's loop through the table (#6).
- **SAMPLE** gets the same kind of menu: **LOOPER** (#2 freeze + overdub), **MPC** (pads + auto-chop, #8 / #11),
  **KEYBOARD** (the stock sampling + map the take across the keys).
- **Rosetta in ROM** (user, 2026-10-26, photo of the main board): the socketed EPROM labelled "S2000 V1.5" (next
  to the V53, IC1) holds the built-in OS 1.5 and the floppy loader (the 256 KB limit). Replacing it = boot straight
  into Rosetta, no floppy / Gotek for the OS, maybe more code space. Steps: (1) dump it over MIDI with the lab's
  peek (the CPU sees it at the top of memory, no chip pulled) and find its size + mapping; (2) read the part number
  under the label (looks like 40-pin 16-bit, 27C400 / 27C4002 class; the board has a "27C400 ... VPP" jumper);
  (3) a build tool makes the ROM image from the user's own OS disk (never ship Akai code); (4) burn a spare 16-bit
  DIP-40 EPROM, keep V1.5 as the fallback. The user's SST39SF040 setup is 8-bit / 32-pin: it needs a 16-bit
  programmer or two 8-bit chips on an adapter.

## Ideas, coolest-per-effort first
| # | Idea | How | Effort |
|---|---|---|---|
| 1 | **Shimmer / pitch-shift / harmonizer FX** | two sawtooth-swept, crossfaded delay taps (the chorus LFO code already does crossfaded taps); route the shifted tap back into the line = shimmer. **12-18:** keys = a voice reading the delay line at 2x (lab, "epic" by ear); input = 0.33 live reverse DIR FWD + OCT +1 + FB | small |
| 2 | **Freeze / live looper** | feedback 1.0 + voice sends off = the 1.49 s line loops forever; a button punches in/out | small |
| 3 | **Resonator** (Rings-lite) | short feedback taps tuned to the last MIDI note(s): plucked/bowed strings from any sample | small |
| 4 | **Unison / detune / supersaw, round-robin, velocity layers** | note-on hook (2B9D:016C): stack detuned voices, rotate zones per hit | small-med |
| 5 | **Arp / chord memory / tempo-synced echo** | note-on hook + the 0.51 ms tick, MIDI clock in | med |
| 6 | **Wavetable / transwave synth** | rewrite each voice's loop start from the tick (LFO, envelope, mod wheel): Ensoniq-style wave scanning through a sample; CPU-generated single cycles (saw/PWM/formant, U-110 waves) | med |
| 7 | **Filter LFO / filter FM / reso sweeps** | per-voice cutoff from the tick on top of the hardware envelope | small |
| 8 | **Auto-chop** (MPC) | after a take, find transients, make N keygroups across the keys | med |
| 9 | **Rompler browser** | wheel through a big SCSI2SD library by category, background load, instant audition; volumes built by akai_tool from WAV/SFZ/SF2 (incl. the user's own Roland wave ROMs) | med |
| 10 | **Flash rompler** | 2 x FMX016 (DIY or bought) = 32 MB of samples that need no loading (chip ROM space) + 32 MB RAM for sampling | hw + med |
| 11 | **Pad / pattern mode** | 16 pads from a MIDI controller, note repeat, swing, the SMF player grown into a pattern sequencer | big |
| 12 | **Stereo hold-to-record** | finish 0.17's stop-on-release for stereo takes | small |
| 13 | **Playhead: stutter / beat repeat, scratch, position bar** (user OK 12-18) | hw lab 12-18: reg 0 reads any voice's live playhead; a reg 0 write parks the voice, key-on resumes there with the envelope untouched. Firmware: jump back on the beat = beat repeat on a held note, the wheel moves the playhead = scrub, an LCD bar shows where the sample is. Click on the jump untested (needs firmware speed) | small-med |
| 14 | **Colour screen** (his idea 12-18: "the best Akai in the world", dremel the panel) | ESP32-S3 + colour TFT behind a bigger cut-out + printed bezel. Step 1, no firmware: the S3 listens on the LCD connector (ports 60h data / 62h cmd, HD44780 16x2, 5 V: CD4050 to 3.3 V) and redraws the text big and in colour. The stock LCD stays wired (hidden inside): the OS reads it back (0FE4:0D90 reads 16 chars, busy flag), the S3 can't answer bus reads. Step 2, Rosetta: a side channel through the same port: CGRAM writes (invisible on the LCD) at ~25 KB/s (40 us a write) carry state, meters, waveform overviews (a 320-point wave = 640 B = ~25 ms); the S3 draws the UI. Can't: the V53 drawing pixels itself, full-res waves live. **16x2 stays first-class** (his call 12-18, "for everyone"): every Rosetta feature keeps working and shows on the stock 16x2, the colour screen only adds; the S3 has a **16x2 mode** (the stock text, big and crisp) as a switchable view, for owners and for developing against what everyone sees. Step 3, input (his 12-18, with Looney on Discord, who is ordering the parts): the S3 also takes **Wi-Fi panel** (a web page on a phone/PC: the screen mirrored + every panel key and the wheel), **USB keyboard + mouse** (S3 USB host: type sample/program names, arrows = cursor, wheel = data wheel) and a **phone as a Roland S-50 style stylus/tablet** (touch the wave to set loop points, drag envelopes). All three end the same way: the S3 sends Rosetta SysEx ("press PAGE", "wheel +3", "set loop at N") into MIDI IN through a merge in the S3 (the user's own MIDI passes through), and Rosetta injects them where the OS reads the panel. Injection point (found 12-18, not yet hooked): the key scan at file 0x23BF0 (= 2345:07A0, if the OS file loads at 0) walks the 8 rows (`out 52h` row FE, FD..), reads 2 column bits (`in al,dx` from 50h, `or al,FC`) and compares against the row buffer at [73BC..73C3]: one far-call hook on the `in` ANDs in the virtual presses. The data wheel and the rocker come in through port 40h in the tick ISR ([73A5] / [73A4]): virtual turns add there. Limit: one USB device on the S3 port without a hub (a combo keyboard+touchpad dongle works). More from him 12-18: a **USB-A port on the outside** (a panel-mount extension cable from the S3's OTG port; a DevKitC-1 only powers the device on that port with its USB-OTG pad bridged, or a 5 V feed to VBUS), a **vector pad on the phone** (an XY pad that crossfades 4 layered keygroups live, Rosetta writes the voice levels like KEY FX writes the sends), MPC-style pads on the phone (KEY FX is the start), and a **Hex Girl boot screen** on the colour screen (his art: the image stays out of git like the mock-ups) | hw + big |

## Synth layer (user, 2026-10-13: "we don't need many true voices, fake LA, fake analog, wavetable with a
## software backend so it's easy to sequence")
Principle: the PC does the heavy DSP offline (render waves, tables, multisamples), the S2000 plays them with
its 8-point sinc voices, and Rosetta moves the voice registers live from the 0.51 ms tick. 1 note = 1 voice
wherever possible.

| Idea | How (1 voice unless said) |
|---|---|
| **Fake LA** (D-50/D-110 style) | one sample = PCM attack spliced onto a single-cycle loop; chip filter env = TVF sweep. Attacks from the user's own D-110/U-110 dumps (personal use) |
| **Fake analog** | single-cycle saw/square/tri; random pitch drift + per-note detune from the tick; chip resonant LP + env; PWM = a scanned PWM table |
| **Wavetable** | table = N single cycles in a row; position = the voice's loop-start address, moved by LFO / env / velocity / mod wheel / CC (PPG-style steps) |
| **Wave sequencing** (Wavestation) | per note, step the start/loop through a list of waves over time |
| **Vector** (Prophet VS) | 4 voices per note, levels from a CC x/y |
| **Granular** | short loops with jittered start addresses, voices as grains |
| **Unison / supersaw** | 2-4 detuned voices, pan spread (costs voices: use for pads) |
| **Auto-sampler** (PC) | MIDI notes out to any synth (D-110, U-110, GP-16, softsynths), record via the OCTA, trim/loop, build Akai programs (akai_tool) -> SCSI2SD |
| **Wave lab** (PC) | draw/import/additive/FM-render single cycles and tables, send over SysEx or a disk image |
| **Easy to sequence** | every synth/FX param on a MIDI CC (NRPN for fine), program change = instant patch, MIDI clock sync for LFOs/arp/echo; PC editor over SysEx; Cubase bridge integration |
| **SYNTH tab** | a new area menu per program: OSC (wave/table/pos), FILTER (cutoff/reso/env/LFO), AMP, MOD (LFO/env -> pos/pitch/cutoff), UNISON, FX send |

### 0.20/0.21 on hw (2026-10-14)
- 0.19 loader CONFIRMED ("it loaded"). 0.20 SYNTH basics measured over MIDI + OCTA (BEEP 1K / NOISE BURST notes):
  DETUNE 127 = +19.3 c, 64 = +9.3 c on the audition voice (31); DRIFT 127/127 wanders -15..+13 c; all CCs 0 =
  exactly 1000.00 Hz, so untouched. 0.21 filter LFO (dips from the set cutoff, depth x16) sweeps NOISE highs from
  +13 dB down to -15 dB (64) / -24 dB (127). An open filter's top ~800 log steps are inaudible.
- **The OS tick [73DA] is 0.511 ms on hw (1957 Hz), not 2.04 ms.** Rescaled the hi timing. To check: rosetta_rec's
  eat window (120 ticks = 61 ms, meant as ~0.3 s), and the FX LFO and data-key repeat values were tuned by ear.
- tools/hiload.py hot-loads build/rosetta_hi.bin into a running S2000 over SysEx (no reboot): parks the loader tick,
  uploads, re-points the OS hooks (header slots +C/+F/+12), and the new blob's tick re-runs `apply`.

## SP-404 MKII FX on our engine (2026-10-15, list from memory)
Three paths: **TAPS** = the voice chip's delay line (1.49 s, 30 taps, gain/route/feedback, delays + gains moved
every 0.51 ms tick; zero latency). **CHUNK** = the live-reverse ring (CPU copies chunks to sample RAM, plays them
on voices with pitch / LP filter / envelope; ~12 ms latency; the CPU can touch every sample while copying:
clip, bit mask, sample-and-hold). **EB** = needs real per-sample DSP (smart EB board).

| SP-404 FX | Path | How |
|---|---|---|
| Sync Delay, Tape Echo, TimeCtrlDly, DJFX Delay, SX Delay, Ko-Da-Ma | TAPS | BPM taps + FB; tape = LFO wow on the tap |
| Reverb, SX Reverb | TAPS (have) | metallic until the EB |
| Chorus, JUNO Chorus, Flanger | TAPS (have chorus/flanger) | Juno = 2 taps, triangle LFO, opposite phase L/R |
| Tremolo / Pan, Slicer | TAPS | tap gain LFO / BPM gate pattern |
| Resonator, Hyper-Reso | TAPS | short tap + high FB = comb at a pitch; Hyper = pitch quantized to a scale |
| Ha-Dou, Zan-Zou, Cloud Delay | TAPS | modulated diffused taps (approximations) |
| DJFX Looper, Scatter, Stopper | CHUNK (half there: STR/END) | loop / shuffle / reverse slices of the ring |
| Downer, Back Spin | CHUNK | pitch envelope down on the chunk voice / reverse + pitch ramp |
| Chromatic PS, Harmony, Auto Pitch (crude) | CHUNK | crossfaded chunks at a new pitch: grainy, Auto Pitch needs pitch detect = weak |
| Lo-fi, Crusher | CHUNK | bit mask + sample-and-hold while copying |
| Overdrive, Distortion, WrmSaturator | CHUNK | gain + clip while copying (crude) |
| Wah, Filter+Drive, Super Filter (LP only) | CHUNK | the voice's resonant LP + LFO/env; no HP/BP |
| Compressor | CHUNK (have CMP) | per-chunk leveling, not a real comp |
| Cassette / 303 / 404 VinylSim | TAPS + CHUNK | wow on taps + a crackle/hiss sample voice + LP |
| Isolator, Equalizer, Phaser, Ring Mod, Vocoder, Gt Amp Sim | EB | need per-sample filters / multiplies |

### OG SP-404 (2005, 29 FX) extras the MKII table misses (user meant the OG; full OG list not found online,
### partly from memory)
| OG FX | Path | How |
|---|---|---|
| **Subsonic** | CHUNK peak + rompler | input peak over a threshold triggers an RS SINE voice (pitch + decay knobs): an 808-ish sub under the kick |
| **BPM Looper** | CHUNK | the DJFX Looper locked to BPM + DIV (live reverse already has both) |
| Center Cancel | CHUNK (maybe) | L-R while copying; only if both input channels reach the ring |
| Radio Tuning | TAPS + CHUNK, crude | hiss voice + LP + wobbling detune |
| Voice Transformer | EB | pitch + formant shift |

## Asked for 2026-12-21
- **Patch naming** from the phone (Akai SysEx, the program's name). Next after the home page.
- **A big screen** like the S-50's monitor out: first as a full-size page in any browser (TV, PC) over Wi-Fi. A real VGA plug is hard on the ESP32-S3 (no video DAC, 8-14 pins, memory).
- **Keyboard + mouse**: parked. Wi-Fi first (type on the phone or PC page); a Bluetooth LE keyboard straight to the panel maybe, if the memory fits (about 70 KB free). No OTG adapter.
- **Animal garden** (his idea 2026-12-21): a phone page with a circle, you in the middle; drag crickets, frogs, owls, birds around you. The panel plays each animal's calls as MIDI notes and moves its voice: left/right level (the chip has it per voice), loudness and reverb for distance, a few ms of delay between the sides for width. Ambient music out of it. Real surround later on the 8 individual outs (IB-208 clone). Sounds: made by us (crickets are easy to synthesise), no downloads.
- **SPACE grows** (his list 2026-12-21: "the best sound design tool ever"): room size, damping, acoustic damping, underwater, mountains, valleys, rooms; footsteps, chainsaw, dragon, whale, car, train, plane; a human for scale; surround.
  - Places = effect + its knobs from the page (CC 102-106): works now. Only one effect at a time for every sound: the cricket can't be dry while the whale is underwater.
  - Damping / far away / underwater = darker: the program's filter (Akai SysEx, as /knobs) or velocity to cutoff in the program, so far calls are darker by themselves.
  - Things that pass (car, train, plane, dragon) need a HELD note to move and bend (Doppler): the stock OS fixes pan at note-on. OS work: live pan (+ pitch) on held voices. Hi code has about 180 B free.
  - Sounds: made by us on the PC (engines, chainsaw, footsteps, whale glides, wings), or his own through SOUNDS FROM THIS PHONE. No downloads.
  - Real surround: the 8 individual outs (IB-208 clone).

## Asked for 2027-01-01
- **SCSI through a USB port** (his idea): a small RP2040 board (ZuluSCSI RP2040, BlueSCSI v2) between any laptop and the S2000, for Rosetta PC without a SCSI card. Nothing tried yet.
  - Both can already be a USB-to-SCSI bridge for disks: ZuluSCSI RP2040 since v2025.01.09, BlueSCSI v2 as its "USB Bridge" (board 2023.09a or newer).
  - They pass any command on, but throw away data that comes back (`init_msc_scsi_cb`). So notes and keys could get through as it is; all that
    needs an answer (KNOBS, SEND, Receive, the live screen) needs a small change in their firmware that hands the data back.
  - A bare Pico can't go on the 5 V SCSI bus, it needs a driver chip. Today the colour panel does the same job over Wi-Fi.
