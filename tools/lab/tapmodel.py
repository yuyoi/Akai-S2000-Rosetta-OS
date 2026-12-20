"""The effects' tap code (slot_slew, st_cross, the reverbs' st_run) and the chip's delay line as a model on the PC, to try a change to the glides before it is
assembled. Same test as tsteps.py: a held 220 Hz sine, TIME one step up every 400 ms from 4 s on. Printed: 5-19 kHz against the tone, like the recordings."""
import os, sys, math, numpy as np
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [os.path.dirname(H)]
import fxbank as B
SR = 44100; TK = 4087 / 8e6; BANK = {p[0]: p for p in B.bank()}
def T_at(t, t0=4., every=.4, start=64, steps=10): v = start + (0 if t < t0 else min(steps, int((t - t0) / every) + 1)); return 25 + v * 175 // 127
class Pair:                                                # one sounding place between two samples
    def __init__(s, g, r, d): s.g = s.tg = g; s.r = r; s.d = s.td = float(d); s.old = None
class P: pass
def run(name, T=T_at, sec=8.3, glide="now", fb=100, rev="dip", x=None, note=220., wow=1, spares=4, xt=64, farstep=1 / 32, far=2048):
    _, st, md, _ = BANK[name]; fbp = min(fb, B.fbmax(st, md)) / 100; n = int(sec * SR); t = np.arange(n) / SR
    if x is None: x = .3 * np.sin(2 * np.pi * note * t); x[:int(.2 * SR)] = 0; x[int(.2 * SR):int(.21 * SR)] *= np.linspace(0, 1, int(.21 * SR) - int(.2 * SR))
    line = np.zeros(n + 70000); O = 70000; out = np.zeros((n, 2)); sc = lambda d, T: int(d * T / 100)
    G = lambda g, r: g * fbp if r == B.FB else g
    S = [Pair(G(g, r), r, sc(d, T(0))) for _, g, r, d in st]; base = [d for *_, d in st]
    if len(st) > 6:
        by = [[k for k, s in enumerate(st) if s[2] == r] for r in sorted({s[2] for s in st})]; order = [k for _, k in sorted(((i + .5) / len(q), k) for q in by for i, k in enumerate(q))]
    M = []
    for m in md: q = Pair(G(m["gain"], m["route"]), m["route"], sc(m["center"], T(0))); q.m = m; q.ph = m["phase"]; M.append(q)
    K = int(sec / TK); moved = []
    def step(togo, kind):
        a = abs(togo)
        if kind == "still" and (a < 8): s = 1 / 32
        else: s = (min(int(a) >> 7, 6) + 1) / 8
        if glide != "now": s = glide(a, kind, s)
        return math.copysign(min(s, a), togo)
    for k in range(K):
        tt = k * TK; a, b = int(round(tt * SR)), min(n, int(round((tt + TK) * SR))); Tn = T(tt); taps = []
        for q in M:
            q.td = sc(q.m["center"], Tn)
            if abs(q.td - q.d) > far or getattr(q, "far", 0):
                q.far = 1; q.g = math.copysign(max(0, abs(q.g) - farstep), q.tg)
                if q.g == 0: q.d = q.td; q.far = 0
            else: q.d += step(q.td - q.d, "mov"); q.g += max(-farstep, min(farstep, q.tg - q.g))
            q.ph = (q.ph + q.m["inc"]) & 65535; d = q.d + wow * q.m["depth"] * math.sin(2 * math.pi * q.ph / 65536); i = int(d); f = math.floor((d - i) * 256) / 256; taps += [(q.g * (1 - f), q.r, i), (q.g * f, q.r, i + 1)]
        if len(S) <= 6:
            for q, d0 in zip(S, base): q.td = sc(d0, Tn); q.d += step(q.td - q.d, "still"); i = int(q.d); f = q.d - i; taps += [(q.g * (1 - f), q.r, i), (q.g * f, q.r, i + 1)]
        else:
            mv = 0
            for j in order:
                q = S[j]; q.td = sc(base[j], Tn)
                if rev == "dip":
                    go = q.d != q.td
                    if (go or q.g != q.tg) and mv < 6:
                        mv += 1; w = 0 if go else q.tg; q.g += max(-1 / 32, min(1 / 32, w - q.g))
                        if go and abs(q.g) < 1e-9: q.g = 0; q.d = q.td
                    taps.append((q.g, q.r, int(q.d)))
            if rev == "xf":                                # spares: `spares` crossfades at a time, in turn
                act = [q for q in S if q.old is not None]
                for q in act:
                    q.p += 1 / xt
                    if q.p >= 1: q.old = None
                free = spares - sum(q.old is not None for q in S); r0 = getattr(run, "rr", 0)
                for z in range(len(order)):
                    q = S[order[(r0 + z) % len(order)]]
                    if free <= 0: break
                    if q.old is None and q.d != q.td: q.old = q.d; q.d = q.td; q.p = 0; free -= 1; run.rr = (r0 + z + 1) % len(order)
                for q in S:
                    if q.old is None: taps.append((q.g, q.r, int(q.d)))
                    else: taps += [(q.g * q.p, q.r, int(q.d)), (q.g * (1 - q.p), q.r, int(q.old))]
            if rev == "glide":
                for q in S: q.d += step(q.td - q.d, "rev"); i = int(q.d); f = q.d - i; taps += [(q.g * (1 - f), q.r, i), (q.g * f, q.r, i + 1)]
        f = np.zeros(b - a)
        for g, r, i in taps:
            y = g * line[O + a - i:O + b - i]
            if r == B.FB: f += y
            else: out[a:b, 0 if r == B.L else 1] += y
        line[O + a:O + b] = x[a:b] + f
    return out
def sharp(y, lo=5000, hi=19000, at=((2.2, 3.9), (4., 8.2)), ref=None):
    o = []
    for a, b in at:
        z = y[int(a * SR):int(b * SR)]; X = np.fft.rfft(z * 1., axis=0); f = np.fft.rfftfreq(len(z), 1 / SR); h = np.fft.irfft(X * ((f > lo) & (f < hi))[:, None], len(z), axis=0); e = np.sqrt((h ** 2).sum(1)); lv = ref or np.sqrt((y[int(2.5 * SR):int(3.8 * SR)] ** 2).sum(1).mean()) * 2 ** .5
        e = e[400:-400]; o += [20 * np.log10(np.sqrt((e ** 2).mean()) / lv + 1e-9), 20 * np.log10(np.sort([e[i:i + 2205].max() for i in range(0, len(e) - 2205, 2205)])[-1] / lv + 1e-9)]
    return o
if __name__ == "__main__":
    print("5-19 kHz, dB: T still rms / peak, T turning rms / peak")
    for nm in sys.argv[1:] or ["ECHO", "TAPE", "RESO", "TAPE+RES", "PLATE", "HALL", "ROOM"]: print(f"{nm:9}", np.round(sharp(run(nm)), 1), flush=True)
