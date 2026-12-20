"""When is it safe to write a moving tap? CC 31 (the wait after the chip's sample clock) swept under a held sine on the real S2000. PANEL=address
  py -3 -I tools/lab/syncscan.py [effect numbers]"""
import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tsteps import *
V = list(range(0, 78, 3)) + [127]
def scan(n, dur=.7):
    midi(0xC0, 4); midi(0xB0, 7, 40); midi(0xB0, 102, pick(n)); time.sleep(.6); midi(0xB0, 103, 127); midi(0xB0, 104, 55); midi(0xB0, 106, 29); midi(0xB0, 31, 0); time.sleep(1.5)
    r, t = rec(4.6 + dur * len(V), [(.2, (0x90, 57, 100))] + [(4 + dur * k, (0xB0, 31, v)) for k, v in enumerate(V)] + [(4.2 + dur * len(V), (0x80, 57, 0))]); midi(0xB0, 31, 0)
    lv = r[int(2.5 * SR):int(3.8 * SR)].std(); e = resid(r); o = []
    for k, v in enumerate(V): q = e[int((t[1 + k] + .12) * SR):int((t[1 + k] + dur - .03) * SR)]; o.append((v, round(float(20 * np.log10(q.std() / lv)), 1)))
    print(f"effect {n:2}:", " ".join(f"{v}:{d}" for v, d in o), "| best", min(o, key=lambda a: a[1])); return o
if __name__ == "__main__":
    for n in [int(a) for a in sys.argv[1:]] or [12, 6, 16, 19, 9, 8]: scan(n)
    midi(0xB0, 7, 127)
