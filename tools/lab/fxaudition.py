"""What the effects do to a sound, as a model on the PC: level against ECHO, the loop's decay, and the notes that ring.   py -3 -I tools/lab/fxaudition.py [NAME ..] [wav=FOLDER]"""
import os, sys; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")); import numpy as np, fxbank as B
SR = 44100; TICKS = B.TICK_HZ * 4            # (LFOs run on every tick: 4 x the designed speed, as on the hardware)
def render(static, mods, x, fb=1.):
    n = len(x); pad = 66000; line = np.zeros(n + pad); out = np.zeros((n, 2)); t = np.arange(n) / SR
    ds = [np.full(n, d, float) for *_, d in static] + [m["center"] + m["depth"] * np.sin(2 * np.pi * (m["inc"] * TICKS / 65536 * t + m["phase"] / 65536)) for m in mods]
    gs = [(g * (fb if r == B.FB else 1), r) for _, g, r, _ in static] + [(m["gain"] * (fb if m["route"] == B.FB else 1), m["route"]) for m in mods]
    i = 0; fbd = min([d.min() for d, (g, r) in zip(ds, gs) if r == B.FB] or [n]); step = max(1, min(2048, int(fbd) - 1))
    while i < n:
        j = min(n, i + step); k = np.arange(i, j); s = x[i:j].copy()
        for d, (g, r) in zip(ds, gs):
            p = pad + k - d[i:j]; a = np.floor(p).astype(int); f = p - a
            if r == B.FB: s += g * (line[a] * (1 - f) + line[np.minimum(a + 1, pad + i - 1 + (k - i) * 0)] * f) if step < 2 else g * (line[a] * (1 - f) + line[a + 1] * f)
        line[pad + i:pad + j] = s
        for d, (g, r) in zip(ds, gs):
            if r != B.FB: p = pad + k - d[i:j]; a = np.floor(p).astype(int); f = p - a; out[i:j, 0 if r == B.L else 1] += g * (line[a] * (1 - f) + line[a + 1] * f)
        i = j
    return out
def chord_in(sec=5.):
    """a saw chord, half a second, then nothing"""
    t = np.arange(int(sec * SR)) / SR; x = sum(2 * ((f * t) % 1) - 1 for f in (220, 277.2, 329.6)) / 3 * .3; e = np.clip((.5 - t) * 100, 0, 1) * np.clip(t * 200, 0, 1); return x * e
if __name__ == "__main__":
    want = [a for a in sys.argv[1:] if "=" not in a]; wav = next((a[4:] for a in sys.argv if a.startswith("wav=")), None); x = chord_in(); nz = np.zeros(5 * SR); nz[:40] = .3 * np.hanning(40); ref = None
    ref = np.sqrt((render(*next((s, m) for n, s, m, _ in B.bank() if n == "ECHO"), x)[:SR] ** 2).mean())
    bank = B.bank(); lib = next((a[4:] for a in sys.argv if a.startswith("lib=")), None)      # lib=FILE: the phone page's library (firmware/test/guest_test.js writes it)
    if lib:
        import json; RT = dict(L=B.L, R=B.R, B=B.FB)
        bank = [(e["n"], [(0, g, RT[r], round(44.1 * d)) for g, r, d in e["st"]], [dict(gain=g, route=RT[r], center=44.1 * c, depth=44.1 * d, inc=65536 * hz / B.TICK_HZ, phase=ph / 360 * 65536) for g, r, c, d, hz, ph in e["mv"]], None) for e in json.load(open(lib))]
    for nm, st, md, rv in bank:
        if nm == "OFF" or rv or want and nm not in want and nm != "ECHO": continue
        fb = min(1, B.fbmax(st, md) / 100); y = render(st, md, x, fb); lv = np.sqrt((y[:SR] ** 2).mean()); z = render(st, md, nz, fb); e = np.array([np.sqrt((z[int(a * SR):int((a + .05) * SR)] ** 2).mean()) for a in np.arange(0, 4.9, .05)]); e /= e.max()
        gone = next((k * .05 for k in range(len(e)) if (e[k:] < 10 ** (-30 / 20)).all()), 9)
        S = np.abs(np.fft.rfft(z[:4 * SR] * np.hanning(4 * SR)[:, None] , axis=0)).max(1); f = np.fft.rfftfreq(4 * SR, 1 / SR); pk = []; q = S * ((f > 60) & (f < 700))
        for _ in range(7): i = int(q.argmax()); pk.append((f[i], q[i])); q[max(0, i - 40):i + 40] = 0
        nt = [f"{'C C#D D#E F F#G G#A A#B '[(m := round(69 + 12 * np.log2(a / 440))) % 12 * 2:][:2].strip()}{m // 12 - 1}" for a, b in sorted(pk) if b > max(v for _, v in pk) * .25]
        print(f"{nm:9} {20 * np.log10(lv / ref):6.1f} dB against ECHO | peak {np.abs(y).max():.2f} | 30 dB down after {gone:4.2f} s | rings: {' '.join(nt)}", flush=True)
        if wav:
            import wave; o = np.clip((x[:, None] * .6 + y) * 32767, -32768, 32767).astype("<i2"); w = wave.open(f"{wav}/{nm}.wav", "wb"); w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR); w.writeframes(o.tobytes()); w.close()
