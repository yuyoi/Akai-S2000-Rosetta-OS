"""Which moving pair makes the noise? Each one muted, then given other taps, under a held sine on the real S2000 (RAM variables only; picking an effect resets them).
  PANEL=address py -3 -I tools/lab/slotmute.py EFFECT"""
import os, re, struct, sys; H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
from tsteps import *
from wifilab import Wifi
lab = Wifi(IP); S = int(re.search(r"LO_mslots\s+equ\s+(\S+)", open(os.path.join(H, "..", "..", "build", "lo_syms.inc")).read())[1], 0); Z = 20
n = int(sys.argv[1])
def fresh():
    midi(0xC0, 4); midi(0xB0, 7, 40); midi(0xB0, 102, pick(1 if n != 1 else 2)); time.sleep(.4); midi(0xB0, 102, pick(n)); time.sleep(.6); midi(0xB0, 103, 127); midi(0xB0, 31, 8); time.sleep(1.3)
def q(label):
    r, t = rec(3.6, [(.2, (0x90, 57, 100)), (3.4, (0x80, 57, 0))]); lv = r[int(2 * SR):int(3.2 * SR)].std(0); o = []
    for c in (0, 1):
        x = r[:, [c, c]]; import tsteps; e = tsteps.resid(np.vstack([np.zeros((int(.6 * SR), 2)), x]))[int(2.6 * SR):int(3.7 * SR), 0]; o.append(round(float(20 * np.log10(e.std() / lv[c])), 1))
    print(f"{label:34} noise L {o[0]:6} R {o[1]:6}", flush=True); time.sleep(.4)
def P(o, b):
    with lab: lab.poke(0x3EA0, S + o, bytes(b))
def G(o, k):
    with lab: return bytes(lab.peek(0x3EA0, S + o, k))
import atexit; atexit.register(lambda: (midi(0x80, 57, 0), midi(0xB0, 31, 0), midi(0xB0, 7, 127), time.sleep(.3)))
fresh(); m = [G(Z * k, Z) for k in range(4)]; print([(x[0], x[1], x[2], struct.unpack_from("<HHHHH", x, 3)) for x in m]); q("all on")
for k in range(4): P(Z * k + 13, (0, 0)); time.sleep(.3); q(f"pair {k + 1} (taps {m[k][0]}/{m[k][1]}) off"); P(Z * k + 13, m[k][13:15]); time.sleep(.3)
for k in range(4):
    for j in range(4): P(Z * j + 13, (0, 0)) if j != k else None
    time.sleep(.3); q(f"only pair {k + 1} (taps {m[k][0]}/{m[k][1]})")
    for j in range(4): P(Z * j + 13, m[j][13:15])
midi(0xB0, 31, 0); midi(0xB0, 7, 127)
