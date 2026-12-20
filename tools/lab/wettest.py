"""A held sine on the real S2000; WET, TIME or TYPE moved: the loudest sharp sound (5-19 kHz against the tone) still and while it moves. PANEL=address, OUT=folder
  py -3 -I tools/lab/wettest.py wet|time|type EFFECT .."""
import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tsteps import *
def go(n, what, vol=40):
    midi(0xC0, 4); midi(0xB0, 7, vol); midi(0xB0, 102, pick(n)); time.sleep(.6); midi(0xB0, 103, 100); midi(0xB0, 104, 64); time.sleep(2.2)
    tri = [100 - k for k in range(60)] + [40 + k for k in range(60)]
    mv = {"wet": [(0xB0, 103, v) for v in tri], "time": [(0xB0, 104, 64 + (k if k < 30 else 60 - k)) for k in range(60) for _ in (0, 1)], "type": [(0xB0, 102, pick(t)) for t in (1, n, 4, n, 8, n)]}[what]
    gap = .025 if len(mv) > 10 else .5
    r, t = rec(4 + gap * len(mv) + .8, [(.2, (0x90, 57, 100))] + [(3 + gap * k, m) for k, m in enumerate(mv)] + [(3.6 + gap * len(mv), (0x80, 57, 0))])
    X = np.fft.rfft(r, axis=0); f = np.fft.rfftfreq(len(r), 1 / SR); h = np.fft.irfft(X * ((f > 5000) & (f < 19000))[:, None], len(r), axis=0); e = np.sqrt((h ** 2).sum(1)); lv = np.sqrt((r[int(1.5 * SR):int(2.9 * SR)] ** 2).sum(1).mean()) * 2 ** .5
    pk = lambda a, b: [20 * np.log10(e[i:i + 2205].max() / lv + 1e-9) for i in range(int(a * SR), int(b * SR) - 2205, 2205)]; s, m = pk(1.2, 2.9), pk(3, 3.4 + gap * len(mv))
    print(f"effect {n:2} {what:4} tone {20 * np.log10(lv):6.1f} dB | still: typical {np.median(s):6.1f} worst {max(s):6.1f} | moving: typical {np.median(m):6.1f} worst {max(m):6.1f} at {3 + .05 * int(np.argmax(m)):.2f} s", flush=True)
    if OUT: np.savez_compressed(f"{OUT}/{what}{n}.npz", r=r, t=t)
if __name__ == "__main__":
    for n in map(int, sys.argv[2:]): go(n, sys.argv[1])
