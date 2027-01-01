# 303 page (started 2026-12-20, the user's idea)

A bass line machine for the phone, lying down: 16 steps, note / octave / accent / slide, saw or square, 16 patterns. `page_303.html` is one file;
open it in any browser to play it. The panel serves it at /303. Nobody has judged it by ear on a real S2000 yet.

- Look: Roland 1982 + the S2000. Brushed silver, black print, knobs with a scale, grey keys. The user's rule: TB, not TE (no flat white tiles).
- Colour = light. The two dot screens and the name take the S2000's 8 themes (same colours and order as page.h / theme.h). COLOUR steps through them and
  sends `theme N`, so the panel follows; a `theme N` from the panel changes this page. Lamps: octave down blue / up amber, accent pink, slide teal, pattern violet, run green.
- Notes are colour coded (OG SYSTEMs' wish): one colour per note, a tie keeps its note's colour, octave up or down does not change it. RAINBOW = 12 clearly different
  colours; the other themes go low to high inside their own colours; CLASSIC has one ink, so no code there.
- Tap a step: note, TIE, rest. A tie = the note before rings on, nothing new is hit. Drawn as one long box. A tie with nothing before it is silent.
- **S2000 OUT off** = made in the browser (oscillator, 2 low-pass filters), so a riff can be tried without the S2000.
- **S2000 OUT on** = over the pads' socket (port 81, the same 3 bytes as page.h, channel from the pads page). Needs Rosetta 0.39C for the knobs and the slide
  (that session's numbers, emulator only, nobody has heard it): CC 74 cutoff, 71 resonance, 12 env mod, 75 decay, 64 = what the program says. Sent on RUN and when turned.
  Normal note: CC 65 = 0, note on. Slide: CC 65 = 127, new note on, old note off. STOP or S2000 OUT off: CC 65 = 0, then CC 121.
  Leaving the page (PADS, DRUM MACHINE, closing it) or a dark screen doesn't stop the riff, like the drums: the panel keeps the time and the knobs stay as they are, so bass and
  drums play together from one phone. To stop it open the page again: RUN / STOP. With S2000 OUT off, leaving ends the phone's own sound.
  Accent = velocity 90-127 with the ACCENT knob, the rest 84. VOLUME only changes the phone's sound: on the S2000 the program decides.
- **WAVE with S2000 OUT on** = picks RS SAW or RS SQUARE on the S2000 (the Rosetta ROM from the stick), found by name; it sets its slide values (like SOUND) and sends a program change
  with the program's own MIDI number. Not there = the page says so.
- **SOUND** = the S2000's programs. A tap gives one what the slide needs, over /sx like the knobs page: Mono Legato on (header +48h = 1), portamento rate (+6Eh = 40, about 0.1 s an
  octave), its own portamento off (+70h = 0). It reads them back to check. A second tap puts the old values back (as long as the page is open). Only in the S2000's memory.
- Slide on a step = it glides into the NEXT one, with no new filter hit, like the original.
- **DEVILFISH** (OG SYSTEMs, 2026-12-22): a drawer that drops down over the knobs. DEVILFISH on / CLASSIC (the 303 as it was) / CLOSE, and 5 knobs; turning one switches it on.
  ACC DECAY = accents get their own decay (S2000: the panel's clock sends CC 75 just before each note, `bass.h` "N,V,H,D"). SLIDE = glide time (S2000: the RS program's
  portamento rate +6Eh; higher = slower, measured in the emulator: 0 = 0.06 s an octave, 40 = 0.1 s, 84 = 0.35 s; until 2027-01 the knob sent it the wrong way round). SOFT ATK = softer start on notes without accent
  (S2000: ENV1 attack, every note). TRACK = how much the cutoff follows the notes (S2000: filter key track 0-24, the middle 12 = 1:1 = what the RS programs have).
  DRIVE = overdrive, this phone only. Untouched, DEVILFISH = CLASSIC on the S2000. CLASSIC puts the RS program's own bytes back (while the page is open).
  The writes are checked against the real OS in the emulator; nobody has heard it yet.
- Phone upright or rotation locked: the page turns itself.
- Test: `python test_303.py` (headless Chrome, pretend S2000). Pictures: `python test_303.py shots FOLDER`.

Open:
- With S2000 OUT on the panel keeps the time (`bass.h`) and the page only edits the riff. With it off the phone does.
- Everything on the S2000 side waits for Rosetta 0.39C on the real one, and ears: the slide time, how the four knobs feel, if the accent opens the filter enough.
SOUND has only met a pretend S2000 here, and its messages the emulator in the S2000 session.
