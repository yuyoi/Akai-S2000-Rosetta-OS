"""HW lab: a voice as a "tape player" on the delay line (the multi-FX crossover idea, 2026-12-18).
Voice 25 plays a noise loop: dry on L only, and +64 into the delay line (FX OFF = no taps). Voice 27 (odd, like the
reverse voices: DMA rewrites even voices' start bits) plays sample-RAM word 0.. as a loop at rate 1.0, dry on R only.
fn11 sets the line length (the ring). If the line is a ring at word 0 and the loop length = the ring, R is a fixed
delayed copy of L: constant lag, high correlation, no click at the wrap. Mismatch = the lag jumps once per loop.
Loop lengths are signed (max 7FFFh), so the ring is shortened to fit.
Needs 0.31 booted, S2000 MIDI <-> Focusrite, main L/R -> Focusrite in 1-2. Monitors low. RAM / registers only."""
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
HI, SR, SRC, RD = 0x4000, 44100, 25, 27
VOICES, VSZ = 0x9F80, 0x1BC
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


W = lambda v, r, port, val: mb(6, (port << 16) | (r << 8) | v, val & 0xFFFF)
R = lambda v, r, port: mb(7, (port << 16) | (r << 8) | v, 0)
fn11 = lambda ring: W(11, 0x0A, 0x84, 2 - ring)


def ebank(bank, v, e2=None, e4=None):          # second register bank: own select port E0 (OS writes it at key-on only)
    lab.outw(0xE0, (bank << 8) | v)
    if e2 is not None:
        lab.outw(0xE2, e2)
    if e4 is not None:
        lab.outw(0xE4, e4)


def reserve(v, on):
    a = VOICES + v * VSZ + 0x14D
    b = peek(0x2D95, a, 1)[0]
    lab.poke(0x2D95, a, bytes([(b | 1) if on else (b & 0xFE)]))


def vstart(v, hi, length, rate=0x1000, lr=0x0040, send=0, lvl=0x3F80):
    """rosetta_rev.asm vstart, register for register, over the atomic mailbox write."""
    W(v, 3, 0x8C, 0)
    W(v, 7, 0x82, lr)
    W(v, 7, 0x84, send)
    ebank(2, v, 0, 0)
    W(v, 5, 0x84, 0x3FFF)
    ebank(4, v, None, 0x20)
    W(v, 6, 0x82, 0)
    W(v, 6, 0x84, 0x7FF0)
    ebank(1, v, 0, 0x8000)
    W(v, 4, 0x84, lvl)
    W(v, 4, 0x82, lvl >> 2)
    W(v, 8, 0x8C, 0)
    W(v, 9, 0x8C, 0)
    W(v, 0, 0x86, (hi >> 4) | 0x100)
    W(v, 0, 0x84, (hi << 12) & 0xFFFF)
    W(v, 0, 0x82, 0)
    W(v, 2, 0x84, 0xF000)
    W(v, 2, 0x82, length)
    W(v, 1, 0x82, rate)
    W(v, 1, 0x86, hi >> 4)
    W(v, 1, 0x84, ((hi << 12) | (length >> 4)) & 0xFFFF)
    k = R(v, 8, 0x88)
    W(v, 8, 0x88, (k & 0x7F) | 0x100)        # key on


def vfade(v, lvl=0x3F80):
    W(v, 4, 0x84, 0)
    W(v, 4, 0x82, 0x8000 | (lvl >> 2))


def take(secs):
    r = sd.rec(int(secs * SR), samplerate=SR, channels=max(CH) + 1, device=AUDIO, dtype="float32")
    sd.wait()
    return r[:, CH]


def analyse(r, name):
    L, Rr = r[:, 0].astype(np.float64), r[:, 1].astype(np.float64)
    db = lambda x: 20 * np.log10(np.sqrt(np.mean(x ** 2)) + 1e-12)
    win, rows = SR // 4, []
    for w0 in range(0, len(L) - win, win):
        a, b = L[w0:w0 + win], Rr[w0:w0 + win]
        c = np.fft.irfft(np.fft.rfft(b, 2 * win) * np.conj(np.fft.rfft(a, 2 * win)))
        c = np.concatenate([c[-1024:], c[:1025]])               # lags -1024..+1024 (noise period 2048)
        k = int(np.argmax(np.abs(c)))
        rows.append((k - 1024, float(c[k] / (np.linalg.norm(a) * np.linalg.norm(b) + 1e-12))))
    lags = [x[0] for x in rows]
    lag = max(set(lags), key=lags.count)
    a = np.roll(L, lag)
    g = float(np.dot(Rr, a) / np.dot(a, a))
    e = Rr - g * a
    e[:2048] = 0
    pk = np.argsort(np.abs(e))[-8:]
    res = {"R_dB": round(db(Rr), 1), "lag": lag, "lags": lags, "corr": [round(x[1], 3) for x in rows],
           "resid_dB_vs_R": round(db(e) - db(Rr), 1), "resid_peaks_s": sorted(round(p / SR, 3) for p in pk),
           "resid_peak_vs_R_rms_dB": round(20 * np.log10(np.abs(e).max() / (np.sqrt(np.mean(Rr ** 2)) + 1e-12)), 1)}
    print(f"{name}: R {res['R_dB']} dB, lag {lag} (mod 2048), corr {min(res['corr'])}..{max(res['corr'])}, "
          f"residual {res['resid_dB_vs_R']} dB vs R, worst residual sample {res['resid_peak_vs_R_rms_dB']} dB vs R rms "
          f"at {res['resid_peaks_s']} s\n   lags per 0.25 s: {lags}", flush=True)
    return res


out = {}
try:
    lab.select(0)
    rng = np.random.default_rng(1)
    lab.poke(0x4C00, 0, (rng.uniform(-1, 1, 2048) * 4000).astype("<i2").tobytes())
    mb(2, 0x00FE0000, 2048)
    mb(8, 0x00FE0000, 2048)
    W(SRC, 7, 0x82, 0x4000)                    # dry L only
    W(SRC, 7, 0x84, 0x400F)                    # +64 into the line
    reserve(RD, True)
    for ring, loop in [(65535, 0x7FFF), (32767, 0x7FFF), (16384, 0x4000), (16383, 0x3FFF)]:
        fn11(ring)
        vstart(RD, 0x00, loop)
        time.sleep(1.8)                        # fill the ring, settle
        out[f"ring {ring} loop {loop}"] = analyse(take(3.0), f"ring {ring:5d} loop {loop:5d}")
        vfade(RD)
        time.sleep(0.3)
finally:
    vfade(RD)
    reserve(RD, False)
    W(SRC, 7, 0x84, 0)
    W(SRC, 7, 0x82, 0)
    mb(8, 0, 0)
    fn11(65535)
    lab.select(0)
    json.dump(out, open(os.path.join(HERE, "readlab.json"), "w"), indent=1)
    print("voices off, fn11 stock, results in tools/lab/readlab.json")
