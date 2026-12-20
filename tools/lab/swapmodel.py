"""Switching from one effect to another as a model on the PC (a held 220 Hz sine): the old one's taps fade out, when all are silent the new one's fade in.
5-19 kHz against the tone, loudest, and how long it takes.   py -3 -I tools/lab/swapmodel.py"""
import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tapmodel import *
def taps(nm):
    """-> [gain, route, delay, moving], in the order the code takes them"""
    _, st, md, _ = BANK[nm]; fb = min(100, B.fbmax(st, md)) / 100; G = lambda g, r: g * fb if r == B.FB else g; s = [[G(g, r), r, d, 0] for _, g, r, d in st]
    if len(s) > 6: by = [[q for q in s if q[1] == r] for r in (0, 1, 2)]; s = [x[2] for x in sorted(((i + .5) / len(b), j, q) for j, b in enumerate(by) if b for i, q in enumerate(b))]   # fxbank's mix
    return s + [[G(m["gain"], m["route"]), m["route"], m["center"], 1] for m in md]
def swap(a, b, out, inn, movers, sec=4., at=2.):
    """out / inn = gain step a tick (of 1), movers = how many of a reverb's taps at once"""
    n = int(sec * SR); t = np.arange(n) / SR; x = .3 * np.sin(2 * np.pi * 220 * t); x[:2205] *= np.linspace(0, 1, 2205); O = 70000; line = np.zeros(n + O); y = np.zeros((n, 2)); y += x[:, None] * .6
    cur = [q + [q[0]] for q in taps(a)]; new = [q + [0.] for q in taps(b)]; phase = 0; done = None                                     # ... + the gain now
    for k in range(int(sec / TK)):
        tt = k * TK; i, j = int(round(tt * SR)), min(n, int(round((tt + TK) * SR)))
        if tt >= at and phase == 0: phase = 1
        if phase:
            go = movers if len([q for q in cur if not q[3]]) > 6 else 99; busy = 0
            for q in cur:
                want = 0. if phase == 1 else q[0]; st = out if phase == 1 else inn
                if st == "0.46": st = 1 / 256 if len([z for z in cur if not z[3]]) > 6 else abs(q[0]) / 128 if phase == 2 and not q[3] else 1 / 128
                if q[4] != want:
                    busy = 1
                    if go > 0 or q[3]: go -= 1; q[4] += max(-st, min(st, want - q[4]))
            if not busy:
                if phase == 1: cur = new; phase = 2
                elif done is None: done = tt - at
        f = np.zeros(j - i)
        for g, r, d, m, gn in cur:
            if gn:
                v = gn * line[O + i - d:O + j - d]
                if r == B.FB: f += v
                else: y[i:j, 0 if r == B.L else 1] += v
        line[O + i:O + j] = x[i:j] + f
    e = y[int(1. * SR):]; X = np.fft.rfft(e, axis=0); fr = np.fft.rfftfreq(len(e), 1 / SR); h = np.sqrt((np.fft.irfft(X * ((fr > 5000) & (fr < 19000))[:, None], len(e), axis=0) ** 2).sum(1)); lv = .3 * .6 * 2 ** .5
    return 20 * np.log10(h[2000:-2000].max() / lv + 1e-9), (done or 0) * 1000
if __name__ == "__main__":
    P = [("ROOM", "OFF"), ("ROOM", "PLATE"), ("PLATE", "ECHO"), ("ECHO", "JUNO"), ("JUNO", "TAPE"), ("TAPE", "HALL"), ("RESO", "CHORUS"), ("OFF", "ROOM")]
    for nm, o, i, m in (("0.44: 1/32, 6 at a time", 1 / 32, 1 / 32, 6), ("0.46", "0.46", "0.46", 99)):
        r = [swap(a, b, o, i, m) for a, b in P]; print(f"{nm:26}", " ".join(f"{a}>{b} {d:.0f} dB {ms:.0f} ms |" for (a, b), (d, ms) in zip(P, r)), flush=True)
