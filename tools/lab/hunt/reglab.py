"""Random hunt: chip regs 8 / 9 (the OS only zeroes them) and the E0 bank latched at key-on (untested since 0.25).
441 Hz sine loop on voice 25 (the hi test tone); each probe = fresh tone, write, (re-key), record 0.8 s."""
import sys, time, threading, json
sys.path.insert(0, __import__("os").path.join(__import__("os").path.dirname(__import__("os").path.abspath(__file__)), ".."))
from labcore import *  # noqa
check_build()
V = 25
lab.poke(0x4C00, 0, (np.sin(2 * np.pi * 20 * np.arange(2048) / 2000) * 6000).astype("<i2").tobytes())
mb(2, 0x00FE0000, 2048)

def rekey():
    k = R(V, 8, 0x88); W(V, 8, 0x88, (k & 0x7F) | 0x100)

def meas():
    r = take(0.8)
    x = r[int(0.15 * SR):, 0]
    f = np.fft.rfftfreq(len(x), 1 / SR); p = np.abs(np.fft.rfft(x * np.hanning(len(x)))) ** 2
    k = int(np.argmax(p[f > 30])) + int(np.sum(f <= 30))
    pur = p[max(0, k - 6):k + 7].sum() / (p[f > 30].sum() + 1e-30)
    fr = SR // 50
    env = [db(x[i:i + fr]) for i in range(0, len(x) - fr, fr)]
    return dict(db=round(db(x), 1), f0=round(float(f[k]), 1), pure=round(100 * float(pur), 1),
                wob=round(float(np.std(env)), 2), dbR=round(db(r[int(0.15 * SR):, 1]), 1))

def probe(name, fn, key=False):
    noise(False); time.sleep(0.05); noise(True, 2000); time.sleep(0.15)
    fn()
    if key:
        rekey()
    time.sleep(0.1)
    m = meas(); m["name"] = name
    print(json.dumps(m), flush=True)
    return m

out = []
try:
    out.append(probe("baseline", lambda: None))
    out.append(probe("baseline rekey", lambda: None, True))
    for reg in (8, 9):
        for port in (0x82, 0x84, 0x86):
            for val in (0x0001, 0x0100, 0x1000, 0x7FFF, 0x8000):
                out.append(probe(f"reg{reg} {port:x}={val:04x}", lambda r=reg, p=port, v=val: W(V, r, p, v)))
    for bank in (0, 3, 5, 6, 7):
        for word in ("e2", "e4"):
            for val in (0x0020, 0x8000, 0xFFFF):
                out.append(probe(f"E bank{bank} {word}={val:04x} +key",
                                 lambda b=bank, w=word, v=val: ebank(b, V, **{w: v}), True))
    for bank, word, vals in ((1, "e4", (0, 0x4000, 0xC000)), (1, "e2", (0x4000, 0x8000)),
                             (2, "e2", (0x4000, 0x8000)), (2, "e4", (0x4000, 0x8000)),
                             (4, "e4", (0, 0x10, 0x40, 0x80))):
        for val in vals:
            out.append(probe(f"E bank{bank} {word}={val:04x} +key",
                             lambda b=bank, w=word, v=val: ebank(b, V, **{w: v}), True))
finally:
    noise(False)
    json.dump(out, open("reglab.json", "w"))
    print("tone off")
