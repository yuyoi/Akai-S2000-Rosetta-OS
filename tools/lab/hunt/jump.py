"""reg 0 = the live playhead (read). Does a write mid-note jump it? 441 Hz loop at FE0000 (loop E000-E07C)."""
import sys, time, threading
sys.path.insert(0, __import__("os").path.join(__import__("os").path.dirname(__import__("os").path.abspath(__file__)), ".."))
from labcore import *  # noqa
check_build()
V = 25
pos = lambda: (R(V, 0, 0x86), R(V, 0, 0x84), R(V, 0, 0x82))
noise(True, 2000); time.sleep(0.2); W(V, 7, 0x82, 0x2020)
print("playing      ", [f"{x:04x}" for x in pos()])
# 1. jump inside the loop, flag 100h as reg 0 is written at start
W(V, 0, 0x86, 0x010F); W(V, 0, 0x84, 0xE040); W(V, 0, 0x82, 0)
print("after w2/w1/w0", [f"{x:04x}" for x in pos()], [f"{x:04x}" for x in pos()])
# 2. jump OUT of the loop region (FE1000 = silence/other RAM) - where does it go, does it come back to the loop?
W(V, 0, 0x86, 0x010F); W(V, 0, 0x84, 0xE100); W(V, 0, 0x82, 0)
for i in range(4):
    print("out jump      ", [f"{x:04x}" for x in pos()]); time.sleep(0.1)
# 3. audio: a stutter = jump back to the same spot every 60 ms for 1.5 s
res = {}
th = threading.Thread(target=lambda: res.setdefault("r", take(2.2))); th.start()
time.sleep(0.3)
t0 = time.perf_counter(); n = 0
while time.perf_counter() - t0 < 1.5:
    W(V, 0, 0x84, 0xE000); n += 1
th.join(); noise(False)
r = res["r"][:, 0]; fr = SR // 100
print("word1-only jumps:", n, "in 1.5 s; 10 ms levels:", [round(db(r[i:i + fr]), 0) for i in range(0, len(r) - fr, fr * 5)])
f = np.fft.rfftfreq(len(r), 1 / SR); p = np.abs(np.fft.rfft(r * np.hanning(len(r)))) ** 2
k = np.argmax(p); print("peak", round(f[k], 1), "Hz, purity", round(100 * p[k - 6:k + 7].sum() / p[f > 30].sum(), 1), "%")
