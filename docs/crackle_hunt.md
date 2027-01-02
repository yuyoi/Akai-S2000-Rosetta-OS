# Crackle hunt: moving delay taps (QUEUED, multi-session, after the SP-808 push)

User, 2026-10-15: "worth chasing", as a multi-session hunt. State at park time: build 0.27 (local commits up to
f0e78d0) is on the stick; RS PAD + JUNO crackles "in and out", stronger at times.

## Solved on the way (keep)
- **Rompler seam clicks** (FX OFF): the chip's interpolator reads 6-9 samples past a loop end and a few before the
  loop start after the jump. ROSETTA ROM now stores PRE 32 | loop | GUARD 64 (tools/rompler.py). Sine at root:
  glitch 0.6 -> 0.003 x amp. See FINDINGS "Loops need the wave on both sides".
- **Tap pair write order** (src/rosetta_fx.asm lfo_run): lengths first, then both gains back to back under cli.
  Cut the spike count about in half, not to zero.

## Still open: every LFO type clicks on held chords (CHORUS, FLANGER, JUNO, TAPE); static ones (ECHO) don't
Metric: LPC-residual kurtosis + >8 sd spikes on a held RS PAD chord 36+43 (tools/lab/padtest*.py). OFF / ECHO
kurt ~6-20; LFO types 200-1700. A simulated ideal chorus (even with 3.9 ms update steps) scores LOWER than dry,
so the spikes are real chip behaviour, not the meter.

| Test (hw, LFO frozen unless noted) | Clicks? |
|---|---|
| LFO frozen (nmods 0), any crossfade position (inc 0) | no |
| Same values rewritten every main-loop pass (depth 0) | no |
| One tap: gain step 1 LSB / 16 LSB / 2 % (SysEx rate, ~8/s) | no |
| One tap: gain step 50 % / to 0 | yes (normal: a big level step) |
| One tap: delay +-1 / +-2 samples at full gain | no |
| One tap: delay +-8 samples | some |
| Engine running, depth only +-4 samples at 0.5 Hz | **yes** (~30/s) |
| Clicks fall on the ~3.9 ms update grid, 1-2 sample blips | |

The model says a slow crossfade (tiny gain steps, a 2-sample move only at ~0 gain) is smooth, and the chip
disagrees. Nothing tested alone reproduces it at SysEx rate.

## Plan
1. Hot-load (tools/hiload.py) a hi-code lab routine that replays lfo_run's exact pair writes per main-loop pass with
   switches: gains only (fixed lengths) / lengths only / both; pair vs single tap; with / without cli.
2. Capture one click at sample resolution with a sine (not saws), find which write precedes it (log TICK +
   the chip's delay position, fn 0, around each write).
3. Suspects: the chip latches a length write late (e.g. at its own block boundary) while gains apply at once;
   a gain write hitting mid-sample; the even/odd role swap at a parity change; the sum of the pair's Q15 gains
   not being linear in the chip (log / float gain format would make the crossfade dip).
4. Fallbacks if the chip can't move taps cleanly: move only while the tap's gain is 0 (two pairs, ping-pong
   handover) or modulate gains only (fixed delays, amplitude crossfade between 3-4 static taps).

## Notes
- **Never poke lo/hi addresses from an old build**: the lab scripts read them from build/lo_syms.inc and
  rosetta_hi.map at run time (tools/lab/labsym.py). A stale `nmods` poke hung the S2000 once (2026-10-15).
- Test notes go out over the OCTA MIDI at normal level; warn the user first.

## 2026-12-20: two causes, in a simulation that gives the measured numbers (tools/lab/clicksim.py)
Dry / ECHO kurtosis 17-18 (hw 6-20), moving taps at 0.36 timing 150-890 (hw 200-1700).
1. **A sample falls between the two gain writes of a pair.** They are ~3.4 us apart, a sample is 22.7 us: ~15 % of the passes, ~38 a second at
   256 passes/s (hw: ~30/s). That sample has the new gain of one tap and the old gain of the other. One tap alone can't show it, which is why every
   single-tap test was clean. Fix: wait for the chip's sample clock, then write both (0.37, fx_phase / synclive.py): 150 -> 18 at +-4 samples.
2. **The steps are too coarse at real depths.** CHORUS / JUNO move ~1 sample per 3.9 ms pass, so the pair jumps while its gain isn't 0. With fix 1:
   887 -> 425; 2x finer steps 289; 8x finer (every 0.511 ms OS tick) 33. Needs the taps moved from the timer tick (save and restore the select
   port 80h, it reads back) or several small steps. Watch the CPU: rough guess a third of it for a 4-pair effect at 8x.
Port 8Ch ("atomic update" in MAME) only writes zeros in Akai's own code and in MAME: no use for gains.

## 2026-12-20, later: both fixes built (src/rosetta_tap.asm), emulator only, not heard yet
The wait loop makes 31 rounds of small jobs per pass; the taps now get a turn in each (0FE4:019C), so every 0.511 ms tick, with both gains
in one chip sample and the values between the 256 sine steps filled in. tools/lab/tapcheck.py: CHORUS's biggest step 2.70 -> 0.85 samples, JUNO
1.94 -> 0.51, all moving effects within 0.2 samples of a sine. Simulated kurtosis for JUNO 605 -> 96 (17 = clean), 39 at 0.5 Hz.
Measured on the hardware (idle, read only): one pass = 2.2 ms (460/s); OS tick = 1953/s. So TICK_HZ in tools/fxbank.py (489) is 4x too low and
every LFO has run 4x faster than designed (JUNO 2 Hz, not 0.5). Not changed: whether to slow them is a choice of sound.
CPU cost on hardware: not measured. A/B on a running 0.36C over Wi-Fi: tools/lab/taplive.py IP new | old (needs build/lo_syms_036C.inc).

## 2026-12-20, third round: turning TIME / FB (Looney Tuney's "steppy" crackle), emulator only
- Cause: every step put all the taps at a new delay at full volume. Now the still taps fade out (1/32 of full scale a tick), move, and fade
  back in, at most 8 at a time; moving pairs glide 1 sample a tick, or fade and jump when the way is over 1024 samples. A new effect fades in. WILD still stutters.
- tools/lab/timecheck.py: tap jump x volume 45-60 -> 0 on reverbs / echoes; all effects with still taps end exactly where 0.36C does.
- Moving pairs: the new lengths were written BEFORE the wait for the sample clock, so a sample could get new lengths with old gains. Now lengths
  and gains go out together (simulated JUNO 127 -> 95).
- Changing the effect TYPE: the old effect fades out (~15 ms) before the new one is set up (fxpend, tap_fade). 0.36C cut it off at up to 0.9 of full
  volume; now 0 in 52 switches, slow and fast (typecheck.py). Type + TIME in one MIDI burst end as one by one (burstcheck.py).
- tools/lab/tap036/ = a frozen copy for the live test on a running 0.36C (taplive.py); it has no TIME glide.

## Hardware result (0.37C, 2026-12-20, by ear on one S2000)
- JSW: proven, "very mild crackling at loud stuff". JSW's guess: plain delays would do the same.
- Later the same day: "still a little bit present when it moves".
- **Found (0.38): late steps.** While the OS is busy with notes a step comes 2-13 ticks late, and the LFO then caught up in ONE jump. Emulator, chords
  hammering (tools/lab/tapbusy.py): CHORUS 10.96 samples at once (calm: 0.84), FLANGER 3.01, JUNO 6.09, TAPE 3.41. Simulated: 5 % late steps bring JUNO
  from kurtosis 89 to 545. Now it never catches up, the LFO only runs a little slower for a moment: 0.85 / 0.26 / 0.51 / 0.27. Heard on hardware the same day
  (nocatchup.py on a running 0.37C): "literally almost unhearable on the flanger", a tiny bit left on JUNO, and when TIME or WET moves.
- A/B on a running 0.37C over Wi-Fi: tools/lab/nocatchup.py PANEL_ADDRESS on | off.
- Next if some is left: the speed. Simulated step noise at JUNO's designed 0.5 Hz (Speed 25 today) is 12 dB lower than at 2 Hz.
- **0.38C, WET and TIME glide** (tools/lab/glidecheck.py, emulator, a chord held). WET jumped the voices' send level to its new place: up to 124 of 128
  at once; now 1 of 128, 122 steps a second. TIME moved the taps a whole sample a tick: up to 4.48 samples at once; now 1/8 sample a tick, 1.00 at
  most (that is JUNO's own movement at double depth). WILD still jumps. Not heard yet.
- Heard on hardware (0.38C): WET and TIME "works great"; DUB a little left on WET; TIME "a little bit more noticeable on more of the effect".
- **0.40C, TIME on the still taps**: each slider step was a hole of 32 ms (out, move, in). Simulated (tools/lab/timesim.py) while dragging: 8.6 dB less echo
  on average. Effects with at most 6 still taps now crossfade onto spare taps in 65 ms. Emulator (tools/lab/timeturn.py), the lowest the gains of an output
  get while TIME turns: ECHO, PINGPONG, DUB, RESO and their combos 0-1 % -> 100 %. The reverbs have no spares: their taps now move with the outputs
  taking turns, 13-16 % -> 43-59 %. TAPE still dips when TIME is pulled more than 2048 samples (46 ms) ahead of it. Not heard yet.
- Heard on hardware (0.40C): "you're hearing the T steps", the dual effects click way more, REVERSE clicks too.
- **Measured on the real S2000 (line in, held sine, what the tone does not predict; tools/lab/tsteps.py, syncscan.py, slotmute.py, slotswap.py):**
  - **The chip takes the 32 taps in order of number inside each sample.** A moving pair written while it is at them: up to 27 dB more noise. Good moments
    for tap n: from n - 11 to n + 8 wait steps after the sample clock (33 steps = a sample). 0.37-0.40 wrote at step 0, right for taps 1-8 only.
  - **Tap 10 must not move**: noise in the LEFT output although it is routed right. ECHO+CHO and PING+CHO had a chorus pair on 10/12: -37 dB; on 12/13: -55 dB.
  - REVERSE: a click per chunk (-25 dB, up to -2 dB after TIME moved). Two buffers, and the next recording wrote over the end that was still fading out.
- **0.41C**: moving pairs on taps 1-8, each pair written at its own moment; TIME glides like a tape echo (1/8 - 7/8 sample a tick) on ECHO, PINGPONG, DUB, RESO
  and their combos, only further than 2048 samples is a crossfade; REVERSE has four buffers (emulator, TIME thrown about: 54 writes into a playing one -> 0).
  Left: reverbs dip to ~50 % while TIME turns, TAPE on far pulls.
- **0.41C on hardware, the same recordings (5-19 kHz against the tone, T still):** ECHO+CHO -39 -> -54 dB, PING+CHO -38 -> -52, DUB+FLG -52 -> -58, TAPE+RES -54 -> -56,
  the single effects unchanged (-52 to -58). REVERSE not better: one jump per chunk, -12 to -16 dB. Nobody has listened yet.
- **0.42C**: that jump = the voice going from the chunk's end to its start at full level (REVERSE starts with OCT +1, which plays a chunk twice), and once more in the
  late fade. Now the end is blended into a copy of the start and the loop lies inside the copy. Rendered from what the code writes (tools/lab/revsound.py):
  -14 dB in 0.41C, as recorded, -44 in 0.42C. Glides of under 8 samples go 1/32 sample a tick (RESO: -36 dB while T turns, in 0.40C too).
- **0.42C on hardware, same recordings, the loudest sharp sound (5-19 kHz against the tone) while T turns:** REVERSE -25 -> -49 dB; T still -33 -> -50. RESO unchanged (-36),
  loudest where its comb sits on the note, so probably the resonance lifting the tone's own overtones and not a click; not proven. Nobody has listened yet.
- **0.42C by ear:** RESO, ECHO+CHO, PING+CHO, ECHO+FLG, DUB+JUNO, DUB+FLG no clicks; ECHO and DUB barely audible; PING+JUNO slightly more. PLATE still bad (next). RESO+JUNO must stay as it is.
- By ear (0.42C): REVERSE no clicks. TAPE+RES clicks, PLATE bad.
- **0.43C** (tools/lab/tapmodel.py = the tap code and the delay line as a PC model; its numbers for 0.42C are close to the recordings, TAPE+RES -40 dB, recorded -38).
  Loudest sharp sound while TIME goes up in single steps, 0.42C -> 0.43C, model:
  - **Reverbs**: every TIME step faded each tap out, moved it and faded it in. Now 27 taps (30 / 29 before, the weakest are left out, the others make up for their
    energy) and two spares: two at a time cross over in 65 ms. PLATE -36 -> -57, ROOM -33 -> -56, HALL -25 -> -49. All settled 0.9 s after the last step.
    Emulator: 100 % of the gains sound while TIME turns (43-59 % before).
  - **TAPE, TAPE+RES**: the tape glide's steps ring in RESO. The glide speeds up later, far pulls fade 4 x slower: TAPE+RES -40 -> -44, dragged -36 -> -47.
    TAPE still goes silent on a far pull. Only delays of 2048 samples and up: RESO+JUNO gets the same lengths, gains and steps as before (tools/lab/samefx.py).
  Not on hardware yet.
- By ear (0.42C, all effects tried): ROOM clicks, REV HALL and WET click, and OFF (to be recorded: with OFF no tap sounds, so that cannot be the reverb).
- WET in the model (T still): its 1/128 steps, one every ~15 ms per voice, give -47 dB in ROOM, ECHO and DUB, -56 to -59 in HALL and PLATE; ROOM's TIME steps in 0.42C were -33.
  Finer steps alone win 1-4 dB, finer and every 4 ms about 12. Open: are the 4 unknown bits of the send word (reg 7 word 1, bits 4-7) the level's lower bits?
- **0.43C on hardware** (held sine, TIME in single steps, what the tone does not predict): ROOM -53, HALL -55, PLATE -54 at the worst step, REV HALL -47; TIME alone -59, -55, -60,
  -44: a step is about as quiet as no step (no such recording of 0.42C's reverbs to compare with). TAPE+RES dragged: worst -41 dB (5-19 kHz).
- **OFF is clean** (tools/lab/wettest.py): with OFF, any MIDI coming in changes the noise by 0.2 dB, WET or not. What clicks is **switching**: ECHO on -11 dB (at the first echo), JUNO on -16,
  JUNO off -15. The voices' sends jumped 0 <-> full.
- **The send level has 12 bits** (hw): reg 7 word 1 = level << 4 | destination, signed; the "unknown" bits 4-7 are its lower half (level -2 with 15/16 added: 5.5 dB quieter,
  with 8/16: 2.5 dB, as calculated). The word can be read back.
- **0.44C**: WET in 1/2048 steps, given to the playing voices every pass, not only in the OS's ~15 ms round; the send starts at 0 when an effect goes on and ends there when it
  goes off, 1/8 s. Emulator (tools/lab/sendglide.py), biggest step of 128: on / off 128 -> 1.5-2, WET 1 -> 0.13-0.19.
- Open, older: a key's own send (KEY FX) still jumps at on / off. (0.54: F of REVERSE and REV HALL = the REV menu's own FB everywhere; before, REV HALL showed FB 100 and dropped to 0 at the first TIME move.)
- **0.44C on hardware** (tools/lab/wettest.py, 5-19 kHz against the tone): effects switched on and off under a held note, loudest -11 -> -30 dB. WET moving, loudest: OFF -45, ROOM -46 (3 runs),
  HALL -46, PLATE -48, ECHO -48, RESO+JUNO -46 = the level of the tone alone (-45 to -51). TAPE+RES dragged -41 -> -43. Not heard yet.
- Beware: one recording had three clicks of -12 dB, 0.11 s apart. Both channels had jumped 39.4 samples of a 200.6 sample period = 441 samples missing: the PC lost 10 ms blocks.
- By ear (0.44C): ROOM none, most others none; TAPE a slight bit, CHORUS from TIME 100 up, only while TIME turns, "not really there too much".
- **0.45C**: TIME also scaled the wobble's depth, so above 100 each tick's step got bigger. CHORUS and TAPE (and their combos) keep the depth of TIME 100 from there up; JUNO, FLANGER and
  RESO+JUNO unchanged. Model, loudest while TIME turns: CHORUS at 149 -39 -> -43, at 183 -38 -> -43; TAPE 0.4-3.4 dB. Not on hardware yet.
- Next if it is still heard: moving the taps twice as often, 6 dB more in the model, sound unchanged, but the taps then take about twice the time from the main loop.
- **0.46C, swapping effects**: the taps faded in steps of 1/32 a tick, a reverb's (small, 27 of them) were gone in about 3 steps each, six at a time. Now 1/128, a reverb 1/256 and all at
  once; the new effect is there after 60-130 ms (23-55 before). Model (tools/lab/swapmodel.py; it gave -28 for ROOM where the S2000 measured -30), loudest: ROOM > OFF -28 -> -41, ROOM > PLATE
  -28 -> -41, PLATE > ECHO -33 -> -46, ECHO > JUNO -36 -> -47, TAPE > HALL -31 -> -41, RESO > CHORUS -38 -> -48. Busiest tick in the hi code 2119 -> 2091 instructions. Not on hardware yet.
- **0.46C on hardware** (wettest.py, loudest, against 0.44C): all swaps together -30.3 -> -35.5. One by one: ROOM > OFF 13.6 dB quieter (the model said 13), JUNO > OFF 3, OFF > JUNO 2;
  ECHO > OFF, OFF > ROOM and OFF > ECHO the same as before. So what is left there is not the taps: next suspect is the send level's fade (wet_slew), which runs at the same time.
  TIME turning: CHORUS -41.8 (still -43.1), TAPE -42.4 (still -47), TAPE+RES dragged -42.5. RESO+JUNO with WET moving -44.8 (still -45.1). No spike over -40 in those. Not heard yet.
- **0.48C on hardware**: the six switches of wettest.py, loudest -35.5 -> -40.1 (0.44C: -30.3). "ECHO > OFF" was not the switching off: from a steady ECHO it adds nothing (-45, as the tone alone). It was the
  echo of the switching ON half a second before: wet_slew ran once a main-loop pass and took up to 8 ticks at once, 1/32 of the way. While an effect goes on or off it now runs every tick, 1/128 at most.
  One by one 0.46C -> 0.48C: ECHO > OFF -7 dB, > JUNO -5, JUNO > OFF -2, ROOM and > ECHO the same (within 2 dB).
