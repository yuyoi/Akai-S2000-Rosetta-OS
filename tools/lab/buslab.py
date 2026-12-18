"""HW lab: hunt a second send bus on the L7A1045 delay engine (separate FX per instrument).
Three undecoded fields could select which voices a tap hears:
  A. the "e" bits (7-4) of a voice's send word (reg 7 word 1 = send << 8 | e << 4 | dest),
  B. the dest nibble (only 0xF = "send to the delay engine" is known),
  C. tap route 2 (0 = left, 1 = right, 3 = feedback; the stock loader never writes 2),
  D. the tap's third word (port 86h, the unused "x" field of the stock presets),
  E. the tap's function number (fn 1-31: maybe a range listens to another bus).
Source: a noise loop on voice 25 (lab cmd 8) with its dry L/R muted, so the outputs carry ONLY the taps.
One tap at a time; levels per channel vs the baseline (e = 0, dest F, tap fn1 -> left).

Needs: Rosetta 0.31 booted (the build in build/ = the one on the S2000: checked), S2000 MIDI <-> OCTA both
ways, OCTA in 1-2 = S2000 main L/R, the main page showing (not SAMPLE), no unsaved samples (the noise goes
to sample RAM word FE0000, Rosetta's reverse scratch). Monitors LOW: unknown fields can be loud.
  py -3.10 buslab.py            run everything
  py -3.10 buslab.py --plan     print the test list, touch nothing
Writes buslab.json. Everything here is RAM / chip registers: a power cycle undoes it all."""
import json, os, re, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.dirname(HERE))

HI = 0x4000
V = 25                          # the hi code's test-tone voice
SR = 44100
NOISE_AT = 0x00FE0000
DELAY = 4410                    # 100 ms tap
GAIN = 0.4
SEND = 0xC0                     # send level byte
FLOOR_DB = -75.0

TAPS = [f for f in range(1, 32) if f != 11]    # fn11 is the line length, never a tap
E_VALS = list(range(16))
DEST_VALS = list(range(15))     # 0x0-0xE (0xF = the known engine send)
X_VALS = [0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0100, 0x1000, 0x8000, 0xFFFF]


def plan():
    print("baseline: send C0|e0|dest F, tap fn1 gain 0.4 -> L, 100 ms; floor: tap gain 0")
    print(f"A. e bits: {len(E_VALS)} values, dest F")
    print(f"B. dest: {len(DEST_VALS)} values, e 0 (watch L for wet, R for any dry routing)")
    print("C. tap route 2 alone; route 2 + fn2 -> L at 200 ms (does route 2 feed the line?)")
    print(f"D. tap word 86h x: {len(X_VALS)} values, with e 0 and with each e that went quiet in A")
    print("E. fn 1-10, 12-31 one at a time, with each e that went quiet in A")


if "--plan" in sys.argv:
    plan()
    raise SystemExit

import numpy as np
import sounddevice as sd
import s2kfx

# lab hygiene: addresses from the build that's running
hmap = open(os.path.join(ROOT, "build", "rosetta_hi.map")).read()
sym = lambda n: int(re.search(r"^\s*([0-9A-F]+)\s+[0-9A-F]+\s+" + n + r"\s*$", hmap, re.M).group(1), 16)
MBOX, MB_ADDR, MB_COUNT, MB_RES = sym("mbox"), sym("mb_addr"), sym("mb_count"), sym("mb_res")

# ports: Focusrite if present (Windows renames the OCTA ports "3- MIDI ..."), else s2kfx's defaults
_ins, _outs = s2kfx.mido.get_input_names(), s2kfx.mido.get_output_names()
_pick = lambda names, key: next((n for n in names if key in n), None)
if _pick(_ins, "Focusrite USB MIDI"):
    s2kfx.MIDI_IN, s2kfx.MIDI_OUT = _pick(_ins, "Focusrite USB MIDI"), _pick(_outs, "Focusrite USB MIDI")
AUDIO = int(os.environ.get("BUSLAB_IN", s2kfx.AUDIO_IN))
CH = [int(c) for c in os.environ.get("BUSLAB_CH", "0,1").split(",")]
lab = s2kfx.Lab()
print("version", hex(lab.ping()))
hb = open(os.path.join(ROOT, "build", "rosetta_hi.bin"), "rb").read()
assert b"".join(lab.peek(HI, k, 32) for k in (0, 32)) == hb[:64], "hi code on the S2000 != build/rosetta_hi.bin: boot the matching build"
print("hi header matches build/rosetta_hi.bin")


def peek(seg, off, n, tries=5):                 # the Focusrite MIDI drops a reply now and then: retry
    for _ in range(tries):
        try:
            r = lab.peek(seg, off, n)
            if len(r) == n:
                return r
        except SystemExit:
            pass
        time.sleep(0.1)
    raise SystemExit(f"peek {seg:04X}:{off:04X} failed {tries}x")


def mb(cmd, addr, count, to=3.0):
    lab.poke(HI, MB_ADDR, struct.pack("<IH", addr, count))
    lab.poke(HI, MBOX, bytes([cmd]))
    end = time.time() + to
    while time.time() < end:
        if peek(HI, MBOX, 1)[0] == 0:
            return struct.unpack("<H", peek(HI, MB_RES, 2))[0]
        time.sleep(0.05)
    raise SystemExit(f"mailbox cmd {cmd} timed out")


def vreg(r, port, val):                         # voice 25 register write, atomic (cmd 6)
    mb(6, (port << 16) | (r << 8) | V, val & 0xFFFF)


def vread(r, port):
    return mb(7, (port << 16) | (r << 8) | V, 0)


def send(word):
    vreg(7, 0x84, word)
    got = vread(7, 0x84)
    if got != word & 0xFFFF:
        print(f"   ! send word wrote {word:04X}, reads back {got:04X}")
    return got


def areg(fn, port, val):                        # reg A (tap) fn write, atomic (cmd 6: select + write, cli)
    mb(6, (port << 16) | (0x0A << 8) | fn, val & 0xFFFF)


def tap(fn, gain, route, delay):                # raw: route bits as given (2 stays 2)
    gw = (int(round(gain * 32767)) & 0xFFFC) | (route & 3)
    areg(fn, 0x82, gw)
    areg(fn, 0x84, 2 - delay)


def tapx(fn, x):
    areg(fn, 0x86, x)


def tap_off(fn):
    tap(fn, 0.0, 0, 2)


def take(secs=1.0):
    time.sleep(0.4)
    r = sd.rec(int(secs * SR), samplerate=SR, channels=max(CH) + 1, device=AUDIO, dtype="float32")
    sd.wait()
    r = r[:, CH]
    db = lambda x: 20 * np.log10(np.sqrt(np.mean(x ** 2)) + 1e-9)
    return round(db(r[:, 0]), 1), round(db(r[:, 1]), 1)


out = {}


def test(name, setup, undo=None):
    setup()
    L, R = take()
    if undo:
        undo()
    out[name] = (L, R)
    print(f"{name:34s} L {L:6.1f}  R {R:6.1f}", flush=True)
    return L, R


BASE_SEND = (SEND << 8) | 0x0F
try:
    # FX off (Rosetta mutes all taps), noise loop on voice 25, its dry muted
    lab.select(0)
    areg(11, 0x84, 3)                           # fn11 = the line length (stock 65535 -> word 3); 0 kills the wet
    rng = np.random.default_rng(1)
    lab.poke(0x4800, 0, (rng.uniform(-1, 1, 2048) * 4000).astype("<i2").tobytes())
    mb(2, NOISE_AT, 2048)
    mb(8, NOISE_AT, 2048)
    vreg(7, 0x82, 0)                            # dry L/R = 0
    send(BASE_SEND)
    print("voice 25 reg7: L/R", hex(vread(7, 0x82)), "send", hex(vread(7, 0x84)))

    fl = test("floor (tap gain 0)", lambda: tap_off(1))
    base = test("BASE e0 dest F, fn1 -> L", lambda: tap(1, GAIN, 0, DELAY))
    if base[0] < fl[0] + 15:
        raise SystemExit("no wet on L at baseline: check FX OFF / cabling before reading anything into the rest")
    quiet = lambda L: L < base[0] - 20             # the tap stopped hearing the voice

    # A. e bits
    kill_e = []
    for e in E_VALS:
        L, R = test(f"A e={e:X} dest F", lambda e=e: send((SEND << 8) | (e << 4) | 0xF))
        if quiet(L):
            kill_e.append(e)
    send(BASE_SEND)

    # B. dest nibble
    for d in DEST_VALS:
        test(f"B dest={d:X} e0", lambda d=d: send((SEND << 8) | d))
    send(BASE_SEND)

    # C. route 2
    test("C fn1 route 2 alone", lambda: tap(1, GAIN, 2, DELAY), lambda: tap(1, GAIN, 0, DELAY))
    test("C fn1 route 2 + fn2 -> L 200ms", lambda: (tap(1, GAIN, 2, DELAY), tap(2, GAIN, 0, 2 * DELAY)),
         lambda: (tap(1, GAIN, 0, DELAY), tap_off(2)))
    test("C fn2 -> L 200ms alone (ref)", lambda: (tap_off(1), tap(2, GAIN, 0, 2 * DELAY)),
         lambda: (tap_off(2), tap(1, GAIN, 0, DELAY)))

    # D. tap word 86h
    x0 = mb(7, (0x86 << 16) | (0x0A << 8) | 1, 0)
    print("fn1 word 86h reads", hex(x0))
    for e in [0] + kill_e:
        for x in X_VALS:
            test(f"D e={e:X} fn1 x={x:04X}", lambda e=e, x=x: (send((SEND << 8) | (e << 4) | 0xF), tapx(1, x)),
                 lambda: (tapx(1, x0), send(BASE_SEND)))

    # E. which fn hears an e that fn1 doesn't
    for e in kill_e:
        send((SEND << 8) | (e << 4) | 0xF)
        tap_off(1)
        for fn in TAPS:
            test(f"E e={e:X} fn{fn} -> L", lambda fn=fn: tap(fn, GAIN, 0, DELAY), lambda fn=fn: tap_off(fn))
        send(BASE_SEND)
        tap(1, GAIN, 0, DELAY)

    print("\nquiet e values (fn1 stopped hearing):", [hex(e) for e in kill_e] or "none")
finally:
    for fn in TAPS:
        tap_off(fn)
    areg(11, 0x84, 3)
    send(0)
    mb(8, 0, 0)
    lab.select(0)
    json.dump(out, open(os.path.join(HERE, "buslab.json"), "w"), indent=1)
    print("tone off, taps zeroed, results in tools/lab/buslab.json")
