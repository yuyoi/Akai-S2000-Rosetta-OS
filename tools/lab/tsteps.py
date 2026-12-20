"""A held sine on the real S2000, TIME stepped every 400 ms: what is heard above the tone at each step? PANEL=address
  py -3 -I tools/lab/tsteps.py [effect numbers]"""
import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from listen import *
from scipy.signal import butter, sosfiltfilt
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")); import fxbank; NFX = len(fxbank.bank()) + fxbank.NGUEST   # (the build in tools/)
pick = lambda n: -(-n * 128 // NFX)
OUT = os.environ.get("OUT", "")
def parse(h): b = bytes.fromhex(h); return b[28 - 5:36].split(b"\0")[0]
def resid(r):
    """what the tone before the steps does not predict"""
    from scipy.linalg import solve_toeplitz; from scipy.signal import lfilter
    o = []
    for c in (0, 1):
        x = r[:, c]; y = x[int(1.5 * SR):int(3.9 * SR)]; p = 80; a = np.array([np.dot(y[:len(y) - k], y[k:]) for k in range(p + 1)]); a[0] *= 1 + 1e-7
        o.append(lfilter(np.r_[1, -solve_toeplitz(a[:p], a[1:])], 1, x))
    return np.array(o).T
def run(n, note=57, vol=40, wet=127, steps=10, cc=104, start=64, prog=4, every=.4, save=None):
    midi(0xC0, prog); midi(0xB0, 7, vol); midi(0xB0, 102, pick(n)); time.sleep(.6); midi(0xB0, 101 + 2, wet); midi(0xB0, 104, 64); midi(0xB0, 106, 50 if 0 else 29); time.sleep(1.2)
    ev = [(.2, (0x90, note, 100))] + [(4 + every * k, (0xB0, cc, start + 1 + k)) for k in range(steps)] + [(4.3 + every * steps, (0x80, note, 0))]
    r, t = rec(4.5 + every * steps, ev); name = bytes.fromhex(fx())[20:30]
    h = resid(r); e = np.sqrt(np.convolve((h ** 2).sum(1), np.ones(88) / 88, "same"))
    lv = np.sqrt((r[int(2.5 * SR):int(3.8 * SR)] ** 2).sum(1).mean()); dB = lambda x: 20 * np.log10(x / lv + 1e-9)
    idle = e[int(2.0 * SR):int(3.9 * SR)]; per = [e[int((a - .02) * SR):int((a + every - .03) * SR)] for a in t[1:-1]]
    print(f"effect {n:2} {name} level {20*np.log10(lv):6.1f} | unpredicted: T alone, typical {dB(np.median(idle)):6.1f}, worst {dB(idle.max()):6.1f} | each step worst {[round(float(dB(p.max()))) for p in per]} at ms {[int(p.argmax() / 44.1 - 20) for p in per]}")
    if save: np.savez_compressed(save, r=r, t=t)
    return r, t
if __name__ == "__main__":
    print("was:", fx())
    for n in [int(a) for a in sys.argv[1:]] or [0, 4, 5, 10, 8, 12, 15, 16, 20]: run(n, save=f"{OUT}/t{n}.npz" if OUT else None)
    midi(0xB0, 7, 127)
