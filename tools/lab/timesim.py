"""TIME turned on a still tap (ECHO, DUB): the dip of 0.37-0.39 against crossfading onto a spare tap. Simulated: 4-note saw chord, a slider step
every 25 ms. Holes = how far the wet level falls below its usual (10 ms windows); steps = what the staircase adds above 2 kHz."""
import os, numpy as np
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "clicksim.py")).read(); exec(src[:src.index('print("%-66s')])
TICK = .000511; K = int(T / TICK); at = np.minimum(np.ceil(np.arange(K) * TICK * SR).astype(int), N)
def want(k, every=49, step=228, n=60): return 16537 + step * min(max(0, (k - 2400) // every), n)
def render(g, d):
    """g, d: [tick][tap] -> the sum"""
    y = np.zeros(N); n = np.arange(N); i = np.searchsorted(at, n, side="right") - 1
    for j in range(g.shape[1]): l = d[i, j]; y += g[i, j] * np.where(n - l >= 0, x[np.maximum(n - l, 0)], 0)
    return y
def dip(steps):
    g = np.zeros((K, 1)); d = np.zeros((K, 1), int); G, D = steps, want(0)
    for k in range(K):
        w = want(k)
        if D != w:
            G -= 1
            if G <= 0: G = 0; D = w
        elif G < steps: G += 1
        g[k, 0] = G / steps; d[k, 0] = D
    return g, d
def xf(steps, curve=lambda a: a):
    g = np.zeros((K, 2)); d = np.zeros((K, 2), int); cur, p = 0, steps; D = [want(0)] * 2
    for k in range(K):
        w = want(k)
        if p == steps and D[cur] != w: cur ^= 1; D[cur] = w; p = 0
        if p < steps: p += 1
        g[k, cur] = curve(p / steps); g[k, cur ^ 1] = curve(1 - p / steps); d[k] = D
    return g, d
smooth = lambda a: a * a * (3 - 2 * a)
def look(nm, g, d):
    y = render(g, d); still = render(np.ones((K, 1)), np.full((K, 1), want(0))); a, b = int(1.3 * SR), int(2.7 * SR); w = 441
    e = lambda z: np.sqrt(np.convolve(z[a:b] ** 2, np.ones(w) / w, "valid")[::w]); r = np.median(e(still)); lv = 20 * np.log10(np.maximum(e(y), 1e-9) / r)
    i = np.searchsorted(at, np.arange(N), side="right") - 1                                # the same moves with the gains drawn smoothly = no staircase
    f = (np.arange(N) - at[i]) / (TICK * SR); ys = np.zeros(N); n = np.arange(N)
    for j in range(g.shape[1]):
        g0 = g[np.maximum(i - 1, 0), j]; gg = np.where(d[i, j] == d[np.maximum(i - 1, 0), j], g0 + (g[i, j] - g0) * np.minimum(f, 1), g[i, j]); ys += gg * np.where(n - d[i, j] >= 0, x[np.maximum(n - d[i, j], 0)], 0)
    q = (y - ys)[a:b]; E = np.abs(np.fft.rfft(q * np.hanning(len(q)))) ** 2; R = np.abs(np.fft.rfft(still[a:b] * np.hanning(len(q)))) ** 2; fr = np.fft.rfftfreq(len(q), 1 / SR)
    print(f"{nm:44} lowest {lv.min():6.1f} dB, average {lv.mean():5.1f} dB | staircase above 2 kHz {10 * np.log10(E[fr > 2000].sum() / R.sum()):6.1f} dB")
look("now: down and up, 32 steps each", *dip(32)); look("down and up, 64 steps each", *dip(64))
for s in (32, 64, 128): look(f"crossfade, {s} steps ({s * .511:.0f} ms)", *xf(s))
look("crossfade, 64 steps, rounded", *xf(64, smooth)); look("crossfade, 128 steps, rounded", *xf(128, smooth))
