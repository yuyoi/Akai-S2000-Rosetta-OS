"""HW lab: the voice's direct send (reg7 word1 dest 8-A = straight to L / R / "R2"), found by buslab.py.
Questions: does the send level scale cleanly, is the send before or after the voice filter, before or after the
voice volume, and are dest 1 and dest 2 the same path? Noise loop on voice 25 (lab cmd 8), FX off, no taps.
Needs 0.31 booted, S2000 MIDI <-> Focusrite, S2000 main L/R -> Focusrite in 1-2. Monitors low.
  py -3.10 lrlab.py        (BUSLAB_IN / BUSLAB_CH as for buslab.py; defaults: Focusrite MME 3, ch 0,1)
RAM / chip registers only: a power cycle undoes it."""
import json, os, re, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.dirname(HERE))
import numpy as np
import sounddevice as sd
import s2kfx

_ins, _outs = s2kfx.mido.get_input_names(), s2kfx.mido.get_output_names()
_pick = lambda names, key: next((n for n in names if key in n), None)
if _pick(_ins, "Focusrite USB MIDI"):
    s2kfx.MIDI_IN, s2kfx.MIDI_OUT = _pick(_ins, "Focusrite USB MIDI"), _pick(_outs, "Focusrite USB MIDI")
AUDIO = int(os.environ.get("BUSLAB_IN", 3))
CH = [int(c) for c in os.environ.get("BUSLAB_CH", "0,1").split(",")]
HI, V, SR = 0x4000, 25, 44100
hmap = open(os.path.join(ROOT, "build", "rosetta_hi.map")).read()
sym = lambda n: int(re.search(r"^\s*([0-9A-F]+)\s+[0-9A-F]+\s+" + n + r"\s*$", hmap, re.M).group(1), 16)
MBOX, MB_ADDR, MB_RES = sym("mbox"), sym("mb_addr"), sym("mb_res")
lab = s2kfx.Lab()
hb = open(os.path.join(ROOT, "build", "rosetta_hi.bin"), "rb").read()
assert b"".join(lab.peek(HI, k, 32) for k in (0, 32)) == hb[:64], "boot the matching build"


def peek(seg, off, n):
    for _ in range(5):
        try:
            r = lab.peek(seg, off, n)
            if len(r) == n:
                return r
        except SystemExit:
            pass
        time.sleep(0.1)
    raise SystemExit("peek failed")


def mb(cmd, addr, count):
    lab.poke(HI, MB_ADDR, struct.pack("<IH", addr, count))
    lab.poke(HI, MBOX, bytes([cmd]))
    for _ in range(60):
        if peek(HI, MBOX, 1)[0] == 0:
            return struct.unpack("<H", peek(HI, MB_RES, 2))[0]
        time.sleep(0.05)
    raise SystemExit("mailbox timeout")


vreg = lambda r, port, val: mb(6, (port << 16) | (r << 8) | V, val & 0xFFFF)
vread = lambda r, port: mb(7, (port << 16) | (r << 8) | V, 0)
BANDS = [250, 1000, 4000, 8000, 12000, 16000]


def take(secs=1.0):
    time.sleep(0.5)
    r = sd.rec(int(secs * SR), samplerate=SR, channels=max(CH) + 1, device=AUDIO, dtype="float32")
    sd.wait()
    r = r[:, CH]
    db = lambda x: round(20 * np.log10(np.sqrt(np.mean(x ** 2)) + 1e-9), 1)
    lv = [db(r[:, 0]), db(r[:, 1])]
    ch = int(np.argmax(lv))
    f = np.fft.rfftfreq(len(r), 1 / SR)
    p = np.abs(np.fft.rfft(r[:, ch] * np.hanning(len(r)))) ** 2
    bd = [round(10 * np.log10(p[(f > b / 1.26) & (f < b * 1.26)].mean() + 1e-20), 1) for b in BANDS]
    return lv, bd


out = {}


def test(name, setup):
    setup()
    lv, bd = take()
    out[name] = (lv, bd)
    print(f"{name:30s} L {lv[0]:6.1f} R {lv[1]:6.1f} | bands " + " ".join(f"{b:6.1f}" for b in bd), flush=True)
    return lv, bd


OPEN = 0x7FF0
try:
    lab.select(0)
    mb(6, (0x84 << 16) | (0x0A << 8) | 11, 3)     # fn11 = stock line length (never 0)
    rng = np.random.default_rng(1)
    lab.poke(0x4800, 0, (rng.uniform(-1, 1, 2048) * 4000).astype("<i2").tobytes())
    mb(2, 0x00FE0000, 2048)
    mb(8, 0x00FE0000, 2048)
    print("bands (dB) at", BANDS, "Hz, on the louder channel")
    vreg(7, 0x84, 0)
    test("dry L only (LR C000)", lambda: vreg(7, 0x82, 0xC000))
    vreg(7, 0x82, 0)
    for s in (0xFF, 0xC0, 0x80, 0x40, 0x20, 0x10):
        test(f"send {s:02X} dest 8 (L)", lambda s=s: vreg(7, 0x84, (s << 8) | 8))
    test("send C0 dest 9 (R)", lambda: vreg(7, 0x84, 0xC009))
    test("send C0 dest A (R2)", lambda: vreg(7, 0x84, 0xC00A))
    # filter dark: dry vs direct send
    vreg(5, 0x84, 0x0380 >> 1)
    vreg(6, 0x84, 0x0380)
    time.sleep(0.3)
    test("DARK dry L only", lambda: (vreg(7, 0x84, 0), vreg(7, 0x82, 0xC000)))
    vreg(7, 0x82, 0)
    test("DARK send C0 dest 8 (L)", lambda: vreg(7, 0x84, 0xC008))
    test("DARK send C0 dest 9 (R)", lambda: vreg(7, 0x84, 0xC009))
    test("DARK send C0 dest A (R2)", lambda: vreg(7, 0x84, 0xC00A))
    vreg(5, 0x84, OPEN >> 1)
    vreg(6, 0x84, OPEN)
    # volume down: is the send after the voice volume?
    vreg(4, 0x82, 0x9388)                       # step down (bit 15)
    vreg(4, 0x84, 0x1000)
    time.sleep(0.3)
    test("VOL 1000 send C0 dest 8 (L)", lambda: vreg(7, 0x84, 0xC008))
    test("VOL 1000 dry L only", lambda: (vreg(7, 0x84, 0), vreg(7, 0x82, 0xC000)))
    vreg(4, 0x82, 0x1388)
    vreg(4, 0x84, 0x3F80)
    time.sleep(0.3)
    # dest 1 vs dest 2: same path? both at once vs one: +6 dB = same signal summed coherently
    vreg(7, 0x82, 0)
    test("R: dry R 00C0 alone", lambda: (vreg(7, 0x84, 0), vreg(7, 0x82, 0x00C0)))
    test("R: dry R + send dest 9", lambda: vreg(7, 0x84, 0xC009))
    test("R: dry R + send dest A", lambda: vreg(7, 0x84, 0xC00A))
finally:
    vreg(7, 0x84, 0)
    vreg(7, 0x82, 0)
    vreg(5, 0x84, OPEN >> 1)
    vreg(6, 0x84, OPEN)
    vreg(4, 0x82, 0x1388)
    vreg(4, 0x84, 0x3F80)
    mb(8, 0, 0)
    lab.select(0)
    json.dump(out, open(os.path.join(HERE, "lrlab.json"), "w"), indent=1)
    print("tone off, voice 25 reset, results in tools/lab/lrlab.json")
