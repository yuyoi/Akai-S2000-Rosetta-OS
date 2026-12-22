"""CRUSH on hardware (0.50, src/rosetta_crush.asm): the same riff with no effect, then through each CRUSH preset, recorded off the
Focusrite. Prints how late and how loud each is next to the clean one, how far from it (the crush noise), and the lab's late-slice count.
CRUSH with RATE 400 % (16 bits, every sample) must be the clean riff, only later.
  PANEL=address py -3.10 crushlab.py [OUTDIR]       (wavs: OUTDIR/crush_NAME.wav)
Afterwards: effect back to what it was (TIME / RATE reset with it)."""
import os, sys, threading, time, wave
import numpy as np
from labcore import *  # noqa
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fxbank
import websockets.sync.client as wsc

OUTDIR = sys.argv[1] if len(sys.argv) > 1 else None
ws = wsc.connect(f"ws://{os.environ['PANEL']}:81/", open_timeout=5)
def _drain():
    try:
        while True: ws.recv()
    except Exception: pass
threading.Thread(target=_drain, daemon=True).start()
midi = lambda *b: ws.send(bytes(b))
names = [p[0] for p in fxbank.bank()]; NFX = len(names) + fxbank.NGUEST
def pick(n):
    midi(0xB0, 102, -(-n * 128 // NFX)); time.sleep(0.6)
    return peek(MENU_SEG, lsym("fxon"), 1)[0] == n
dev = next(i for i, d in enumerate(sd.query_devices()) if "Focusrite" in d["name"] and d["max_input_channels"] >= 2)
RIFF = [(36, .25), (48, .25), (43, .25), (46, .25), (36, .5), (55, .25), (53, .25)]
def take():
    r = sd.rec(int(SR * 2.6), samplerate=SR, channels=2, device=dev, dtype="float32"); time.sleep(0.2)
    for n, b in RIFF:
        midi(0x90, n, 110); time.sleep(b * 0.8); midi(0x80, n, 0); time.sleep(b * 0.2)
    sd.wait()
    return r.mean(1)
def lag(a, b):
    """samples b is behind a (cross-correlation of the envelopes, then of the signals near it)"""
    n = 1 << int(np.ceil(np.log2(len(a) * 2)))
    c = np.fft.irfft(np.fft.rfft(b, n) * np.conj(np.fft.rfft(a, n)), n)
    c = np.concatenate([c[-4000:], c[:4000]]); return int(np.argmax(np.abs(c))) - 4000
def save(name, x):
    if not OUTDIR: return
    with wave.open(os.path.join(OUTDIR, f"crush_{name.replace(' ', '').replace('-', '')}.wav"), "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes((np.clip(x, -1, 1) * 32767).astype("<i2").tobytes())

check_build()
old = peek(MENU_SEG, lsym("fxon"), 1)[0]
print("INT 0 ->", "%04X:%04X" % struct.unpack("<HH", peek(0, 0, 4))[::-1], "(the OS's own: 2345:170B)")
late = hsym("cr_late")
try:
    assert pick(names.index("OFF") if "OFF" in names else 0)
    ref = take(); save("clean", ref)
    print(f"clean          rms {db(ref):6.1f} dB  peak {20 * np.log10(np.abs(ref).max() + 1e-9):5.1f} dB")
    tests = [("CRUSH", 127, "CRUSH at RATE 400 % (16 bit, full rate)")] + [(n, None, n) for n in ("LO-FI", "8 BIT", "CRUSH", "DECIM")]
    for name, rate, label in tests:
        assert pick(names.index(name)), name
        if rate is not None: midi(0xB0, 106, rate); time.sleep(0.3)
        lab.poke(HI, late, b"\0\0"); time.sleep(0.3)
        x = take(); save(label.split(" at")[0] + ("16" if rate else ""), x)
        L = lag(ref, x); y = np.roll(x, -L)
        g = np.dot(y, ref) / np.dot(ref, ref)
        err = db(y - g * ref) - db(g * ref)
        print(f"{label:40} late {L / SR * 1000:5.1f} ms  level {20 * np.log10(abs(g) + 1e-9):+5.1f} dB  (sign {'+' if g > 0 else '-'})  "
              f"off the clean by {err:6.1f} dB  late slices {struct.unpack('<H', peek(HI, late, 2))[0]}")
finally:
    for n, _ in RIFF: midi(0x80, n, 0)
    pick(old)
    print("effect back:", peek(MENU_SEG, lsym("fxon"), 1)[0], "| dry back:", "yes" if peek(HI, hsym("dry_off"), 1)[0] == 0 else "NO")
