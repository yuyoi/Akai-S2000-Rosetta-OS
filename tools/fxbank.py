"""Rosetta FX bank -> build/hi_fx.inc (NASM), assembled into the hi code (src/rosetta_hi.asm, 0.22+); the
menu code (src/rosetta_fx.asm) reads it through `fxhdr`, which the hi code points at `hifx` when it loads.

Engine model (measured 2026-10-13, see README): one 65536-sample line @ 44.1 kHz, 30 taps on reg A
functions 1-10, 12-31. Tap = gain word (Q15, low 2 bits = route: 1 = L out, 0 = R out, 3 = feedback)
+ length word (2 - delay in samples). Static taps are written once; LFO slots drive a pair of taps
(even/odd delay) whose gains crossfade for fractional delays (chorus / flanger), updated every 2 ms tick.

Header hifx: dw preset_ptrs, fx_short, sintab (all as MENU_SEG offsets: + LOREL), db NPRESETS.
rev_tab: 4 bytes per preset (from the first one that has any, REV_FIRST) for the REVERSE engine (src/rosetta_rev.asm): db on, chunk slices (512 samples,
  scaled by the page's TIME %), use the page's FEEDBACK as reverse feedback, octave up.
Preset record: name[8], db fbmax (FEEDBACK % limit: loop sum stays < 0.97; 0 = no feedback), nstatic, nmod,
  nstatic x (db fn, dw gainword, dw lenword-delay)   [delay in samples, the asm turns it into 2 - delay]
  nmod    x (db fnE, fnO, route, dw gain, center, depth, inc, phase0)
"""
import json
import math
import os

SR = 44100
TICK_HZ = 2_000_000 / 4087          # TCU ch0 count 4087 @ 2 MHz
L, R, FB = 1, 0, 2
FNS = [f for f in range(1, 32) if f != 11]
HERE = os.path.dirname(os.path.abspath(__file__))
FXDIR = os.path.join(HERE, "..", "src", "fx")


def ms(x):
    return int(round(SR * x / 1000))


def gw(g, route):
    q = int(round(g * 32767))
    assert -32768 <= q <= 32767, g
    return ((q & 0xFFFC) | (3 if route == FB else route)) & 0xFFFF


def mod(fne, fno, route, gain, center_ms, depth_ms, rate_hz, phase_deg=0, off=0):
    c, d = ms(center_ms) + off, ms(depth_ms)
    assert c - d >= 2 and c + d + 1 < 65535, (center_ms, depth_ms)
    return dict(fne=fne, fno=fno, route=route, gain=gain, center=c, depth=d,
                inc=int(round(65536 * rate_hz / TICK_HZ)), phase=int(phase_deg / 360 * 65536) & 0xFFFF)


def from_json(name):
    """A reverb. 0.43: at most 27 taps, its weakest ones are left out (the others on that side make up for their energy): 30 and 31 are the spares that
    let the taps cross over when TIME moves (src/rosetta_tap.asm), and 10 must not move at all."""
    by = {r: [] for r in (L, R, FB)}
    for g, r, d in json.load(open(os.path.join(FXDIR, name + ".json"))):
        by[r].append((g, r, d))
    en = {r: sum(g * g for g, *_ in q) for r, q in by.items()}
    while sum(map(len, by.values())) > 27:
        q = max(by.values(), key=len)
        q.remove(min(q, key=lambda t: abs(t[0])))
    out = [(g * math.sqrt(en[r] / sum(x[0] ** 2 for x in q)), r, d) for r, q in by.items() for g, r, d in q]
    return [(fn, g, r, d) for fn, (g, r, d) in zip([f for f in FNS if f != 10], out)]


def bank():
    """(name, static taps [(fn, gain, route, delay)], mod slots[, reverse (slices, feedback default or None,
    octave)])."""
    T1, T2 = ms(375), ms(300)
    stock = [
        ("OFF", [], []),
        ("ROOM", from_json("room"), []),
        ("HALL", from_json("hall"), []),
        ("PLATE", from_json("plate"), []),
        ("ECHO", [(1, 0.6, L, T1), (2, 0.6, R, T1), (3, 0.4, FB, T1)], []),
        ("PINGPONG", [(1, 0.6, L, T2), (2, 0.6, R, 2 * T2), (3, 0.5, FB, 2 * T2)], []),
        ("CHORUS", [], [mod(1, 2, L, 0.55, 15, 2.5, 0.6, 0), mod(3, 4, R, 0.55, 17, 2.5, 0.6, 90),
                        mod(5, 6, L, 0.4, 22, 1.8, 0.43, 180), mod(7, 8, R, 0.4, 24, 1.8, 0.43, 270)]),
        ("FLANGER", [], [mod(1, 2, L, 0.75, 2.6, 2.2, 0.2, 0), mod(3, 4, R, 0.75, 2.6, 2.2, 0.2, 30),
                         mod(5, 6, FB, 0.55, 2.6, 2.2, 0.2, 0)]),
    ] + sp404()
    by = {pr[0]: pr for pr in stock}
    stock += [combo(n, by[a], by[b]) for n, a, b in COMBOS]   # effect slots (Looney Tuney's idea, 0.30)
    hall = from_json("hall")
    return [p + (None,) for p in stock] + [
        # reverse delays: each chunk of the delay line plays back flipped (TIME scales the chunk). One REVERSE
        # since 0.24 (the user: SHRT / LONG / ECHO / OCT / PING are its knobs now: length, FB, OCT, PING on the
        # MFX REV menu, src/rosetta_rvui.asm) + REV HALL
        ("REVERSE", [], [], (34, None, 0)),       # 0.39 s
        ("REV HALL", hall, [], (40, None, 0)),    # the hall's tail flipped: swells into the note
    ] + [p + (None,) for p in new047()] + [p + (None,) for p in drive()] + crush()


def dense(taps):
    """more than 6 still taps: (gain, route, delay) onto the numbers a reverb may have (not 10: noise; 30 and 31: the spares)"""
    assert len(taps) <= 27
    return [(fn, *t) for fn, t in zip([f for f in FNS if f != 10], taps)]


def chord(notes_l, notes_r, period, wet=0.5, ring=(0.23, 0.46, 0.23)):
    """A resonator that rings as a chord. One delay line has one feedback sum, so three RESOs on it would fight. Instead the loop is the period that all
    the notes share (4:5:6 = a major chord: the note two octaves below the root), which lets every harmonic of it ring, and the output picks the notes out:
    n taps, one every 1/n of the period, let only every n-th harmonic through. The three loop taps make the highs die first."""
    def out(notes, route):
        g = {}
        for n in notes:
            for k in range(1, n + 1):
                d = round(period * k / n)
                g[d] = g.get(d, 0) + wet / n
        return [(v, route, d) for d, v in sorted(g.items())]
    return dense(out(notes_l, L) + out(notes_r, R) + [(g, FB, period + k - 1) for k, g in enumerate(ring)])


def gated(n=26, length=230, seed=1984):
    """The 80s drum reverb: many echoes, all equally loud, then nothing. Delays spread evenly with some luck, signs mixed, left and right different."""
    import random
    rnd = random.Random(seed)
    out = []
    for r in (L, R):
        m = n // 2
        for k in range(m):
            d = 8 + (length - 8) * (k + rnd.uniform(0.1, 0.9)) / m
            out.append((0.27 * rnd.choice((1, 1, -1)), r, ms(d)))
    return dense(out)


def new047():
    """0.47. All of them are only numbers: no new code."""
    S, N = ms(90), ms(1000 / 130.81)
    return [
        ("CHORD", chord((4, 6), (4, 5), ms(4000 / 130.81)), []),     # C major at TIME 100, root = RESO's note
        # the string machine: slow and fast wobble, each line somewhere else in both
        ("ENSEMBLE", [], [mod(1, 2, L, 0.5, 9, 1.6, 0.55, 0), mod(3, 4, R, 0.5, 10.5, 1.6, 0.55, 120),
                          mod(5, 6, L, 0.45, 13, 0.25, 5.6, 240), mod(7, 8, R, 0.45, 14.5, 0.25, 5.6, 60)]),
        ("GATED", gated(), []),
        ("SLAPBACK", [(1, 0.6, L, ms(95)), (2, 0.6, R, ms(112)), (3, 0.18, FB, ms(95))], []),
        # 3 + 3 + 2 sixteenths, left, right, both; then the bar comes round again
        ("RHYTHM", [(1, 0.6, L, 3 * S), (2, 0.6, R, 6 * S), (3, 0.42, L, 8 * S), (4, 0.42, R, 8 * S), (5, 0.45, FB, 8 * S)], []),
        # RESO + JUNO (the user's favourite, untouched) pushed on: the wobble is inside the loop, so the pitch itself drifts like a badly tuned station
        ("RADIO", [(1, 0.4, L, N), (2, 0.4, R, N + 3), (3, 0.6, FB, N)],
         [mod(1, 2, L, 0.55, 3.5, 2.0, 0.8, 0), mod(3, 4, R, -0.55, 3.5, 2.0, 0.8, 0), mod(5, 6, FB, 0.33, 7.64, 0.12, 0.31, 0)]),
    ]


NGUEST, GUEST_LEN = 2, 11 + 27 * 5   # guest effects: the panel writes them (name, taps, as below), so there can be any number of them outside


def sp404():
    """SP-404 style (0.27). JUNO: the Juno-60 chorus trick, one BBD-like line, L = +wet, R = -wet (with the centred
    dry: L = dry + wet, R = dry - wet), 0.5 Hz, 1.7-5.3 ms. TAPE: echo with wow on every tap (the repeats wobble
    more each pass) and two feedback taps 2 samples apart (each repeat a bit darker). DUB: long dark echo, a
    3-tap [1 2 1] FIR in the loop (-5 dB at 10 kHz per repeat), R 12 ms later. RESO: a comb resonator, C3 at
    TIME 100 (TIME 25-200 = C5 down to C2), FEEDBACK = ring time."""
    P, N = ms(520), ms(1000 / 130.81)
    return [
        ("JUNO", [], [mod(1, 2, L, 0.7, 3.5, 1.8, 0.5, 0), mod(3, 4, R, -0.7, 3.5, 1.8, 0.5, 0)]),
        ("TAPE", [], [mod(1, 2, L, 0.6, 330, 0.6, 0.8, 0), mod(3, 4, R, 0.6, 345, 0.6, 0.8, 40),
                      mod(5, 6, FB, 0.25, 330, 0.6, 0.8, 0), mod(7, 8, FB, 0.25, 330, 0.6, 0.8, 0, off=2)]),
        ("DUB", [(1, 0.6, L, P), (2, 0.6, R, P + ms(12)),
                 (3, 0.15, FB, P), (4, 0.3, FB, P + 1), (5, 0.15, FB, P + 2)], []),
        ("RESO", [(1, 0.5, L, N), (2, 0.5, R, N), (3, 0.9, FB, N)], []),
    ]


def drive():
    """DRIVE (0.49, hw lab 12-21): the delay line hard-clips at full scale (flat tops, no wrap). A feedback tap 2 samples
    long is a boost into that clip (gain 1 / (1 - fb): FEEDBACK 0-100 % = 0 to +20 dB, most in the lows, so it stays warm),
    read back 2 samples later. The voices' own sound can't be taken out of the mix: so it is a PARALLEL drive, clean +
    clipped. WET = how hard the send hits the clip, FEEDBACK = gain, RATE = BLEND (the outputs' level, 10-400 %: no LFO
    here), TIME = tone (the boost's comb, 2-4 samples). The line holds the send inverted: the outputs flip it back.
    hw, one note: harmonics -46 dB (no boost) .. -18 dB (FB 0.9)."""
    return [("DRIVE", [(1, 0.9, FB, 2), (2, -0.08, L, 2), (3, -0.08, R, 2)], [])]


def crush():
    """CRUSH presets (0.50, src/rosetta_crush.asm): no taps; the line records the send, the CPU masks bits off and
    holds samples (decimator), a voice plays it back ~25 ms late, the voices' dry off. rev = ("crush", bits, rate step):
    step = new samples per 256 at 44.1 kHz (0 = every one). TIME scales the rate, RATE the bits."""
    hz = lambda f: int(round(256 * f / SR))
    return [("LO-FI", [], [], ("crush", 12, hz(26040))),    # 12 bits, 26 kHz: the classic drum sampler grit
            ("8 BIT", [], [], ("crush", 8, hz(16000))),
            ("CRUSH", [], [], ("crush", 5, 0)),             # bits only
            ("DECIM", [], [], ("crush", 16, hz(5500)))]     # rate only: aliasing, no bit noise


BLEND = "DRIVE"        # RATE scales its output taps (src/rosetta_tap.asm st_set: the menu code is full)


# Effect slots: two effects in one preset, on the one delay line (30 taps): echo-type + mod-type pairs fit, the
# reverbs use all 30 taps alone. Both halves share the line's input and feedback (parallel, not series), so the
# echo's repeats get the chorus too. Each half's outputs at 80 % so the pair isn't louder than one effect.
COMBOS = [("ECHO+CHO", "ECHO", "CHORUS"), ("PING+CHO", "PINGPONG", "CHORUS"), ("ECHO+FLG", "ECHO", "FLANGER"),
          ("DUB+JUNO", "DUB", "JUNO"), ("DUB+FLG", "DUB", "FLANGER"), ("PING+JNO", "PINGPONG", "JUNO"),
          ("RESO+JNO", "RESO", "JUNO"), ("TAPE+RES", "TAPE", "RESO")]


def combo(name, a, b, wet=0.8):
    """(name, static, mods) of presets a + b, their taps renumbered onto free functions"""
    fns = iter(FNS)                                       # (bank() gives the taps their real numbers)
    static = [(next(fns), g * (wet if r != FB else 1), r, d) for pr in (a, b) for fn, g, r, d in pr[1]]
    mods = []
    for pr in (a, b):
        for m in pr[2]:
            mm = dict(m, fne=next(fns), fno=next(fns))
            if mm["route"] != FB:
                mm["gain"] *= wet
            mods.append(mm)
    assert len(mods) <= 4 and len(static) + 2 * len(mods) <= len(FNS), name
    return (name, static, mods)


def fbmax(static, mods):
    """FEEDBACK % ceiling: total |feedback gain| <= 0.97 and no single gain past 0.999 (Q15)."""
    g = [abs(gn) for fn, gn, r, d in static if r == FB] + [abs(m["gain"]) for m in mods if m["route"] == FB]
    if not g:
        return 0
    return int(min(250, 97 / sum(g), 99.9 / max(g)))


def nasm(presets):
    presets = presets + [(f"GUEST {k + 1}", [], [], None) for k in range(NGUEST)]
    first = {}                 # taps that are there already (REV HALL has the hall's): nstatic bit 7, then where
    out = [f"NPRESETS equ {len(presets)}", f"DRIVE_FX equ {[p[0] for p in presets].index(BLEND)}", f"NGUEST equ {NGUEST}", f"GUEST_LEN equ {GUEST_LEN}",
           "hifx:   dw preset_ptrs + LOREL, fx_short + LOREL, qsin + LOREL",   # (unused since the menu moved its LFO to the hi code; qsin: hi_tables.inc)
           "        db NPRESETS",
           f"REV_FIRST equ {next(i for i, p in enumerate(presets) if p[3])}",       # rv_kind, src/rosetta_rev.asm
           "rev_tab:"]
    for name, static, mods, rev in presets[next(i for i, p in enumerate(presets) if p[3]):]:
        if rev and rev[0] == "crush":
            out.append(f"        db 2, {rev[1]}, {rev[2]}, 0   ; {name}")
        elif rev:
            out.append(f"        db 1, {rev[0]}, {1 if rev[1] else 0}, {rev[2]}   ; {name}")
        else:
            out.append(f"        db 0, 0, 0, 0             ; {name}")
    out.append("preset_ptrs:")
    out += [f"        dw fxp{i} + LOREL" for i in range(len(presets))]
    for i, (name, static, mods, rev) in enumerate(presets):
        if i >= len(presets) - NGUEST:
            continue
        assert len(name) <= 8, name
        if len(static) <= 6:       # src/rosetta_tap.asm: moving pairs on 1-8 (never 10: noise in the left output), still ones on 12, 14 .. and their partners on 13, 15 ..
            static = [(12 + 2 * k, *s[1:]) for k, s in enumerate(static)]; mods = [dict(m, fne=1 + 2 * k, fno=2 + 2 * k) for k, m in enumerate(mods)]
        used = [fn for fn, *_ in static] + [f for m in mods for f in (m["fne"], m["fno"])]
        assert len(used) == len(set(used)) and all(f in FNS for f in used), name
        assert len(mods) <= 4
        fbm = 99 if rev and rev[0] != "crush" else fbmax(static, mods)   # REVERSE, REV HALL: F = the REV menu's FB, the reversed chunks' repeats
        same = first.setdefault(repr(static), i) if len(static) > 6 else i
        if same != i:
            out.append(f"fxp{i}:   db '{name:<8}', {fbm}, {len(static) | 0x80}, 0\n        dw fxp{same} + 11 + LOREL")
            continue
        out.append(f"fxp{i}:   db '{name:<8}', {fbm}, {len(static)}, {len(mods)}")
        if len(static) > 6:        # a reverb: TIME moves its taps a few at a time from the top, so left, right and feedback take turns
            by = [[s for s in static if s[2] == r] for r in sorted({s[2] for s in static})]
            static = [s for _, s in sorted(((k + .5) / len(q), s) for q in by for k, s in enumerate(q))]
        for fn, g, r, d in static:
            assert 2 <= d <= 65535
            out.append(f"        db {fn}\n        dw {gw(g, r):#06x}, {d}")
        for m in mods:
            q = int(round(m["gain"] * 32767))
            out.append(f"        db {m['fne']}, {m['fno']}, {3 if m['route'] == FB else m['route']}")
            out.append(f"        dw {q & 0xFFFF:#06x}, {m['center']}, {m['depth']}, {m['inc']}, {m['phase']:#06x}")
    short = {"PINGPONG": "PING", "CHORUS": "CHORS", "FLANGER": "FLANG", "REVERSE": "REV", "REV SHRT": "RVSHT",
             "REV LONG": "RVLNG", "REV ECHO": "RVECH", "REV OCT": "RVOCT", "REV HALL": "RVHAL", "REV PING": "RVPNG",
             "ECHO+CHO": "E+CHO", "PING+CHO": "P+CHO", "ECHO+FLG": "E+FLG", "DUB+JUNO": "D+JNO",
             "DUB+FLG": "D+FLG", "PING+JNO": "P+JNO", "RESO+JNO": "R+JNO", "TAPE+RES": "T+RES", "ENSEMBLE": "ENSMB", "SLAPBACK": "SLAP", "RHYTHM": "RHYTM",
             "GUEST 1": "GST 1", "GUEST 2": "GST 2"}
    out.append("fx_short:                      ; 5-char names for HOME line 2")
    for name, *_ in presets:
        sn = short.get(name, name)[:5]
        if name == "GUEST 1":
            out.append("guest:                         ; the guests' 5-char names, then the effects themselves")
        out.append(f"        db '{sn.center(5)}'")
    for k in range(NGUEST):
        out.append(f"fxp{len(presets) - NGUEST + k}:   db '{presets[k - NGUEST][0]:<8}', 0, 0, 0\n        times {GUEST_LEN - 11} db 0")
    return "\n".join(out) + "\n"


def write_inc(build_dir):
    p = os.path.join(build_dir, "hi_fx.inc")
    open(p, "w").write(nasm(bank()))
    return p


if __name__ == "__main__":
    print(nasm(bank())[:2000])
