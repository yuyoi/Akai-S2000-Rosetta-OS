"""A reg 0 write parks the voice (flag 100h until key-on). So: write + re-key, envelope untouched = a retrigger?"""
import sys, time, threading
sys.path.insert(0, __import__("os").path.join(__import__("os").path.dirname(__import__("os").path.abspath(__file__)), ".."))
from labcore import *  # noqa
check_build()
V = 25
pos = lambda: (R(V, 0, 0x86), R(V, 0, 0x84), R(V, 0, 0x82))
def rekey():
    k = R(V, 8, 0x88); W(V, 8, 0x88, (k & 0x7F) | 0x100)
noise(True, 2000); time.sleep(0.2); W(V, 7, 0x82, 0x2020)
W(V, 0, 0x86, 0x010F); W(V, 0, 0x84, 0xE040); W(V, 0, 0x82, 0); rekey()
print("jump+rekey ->", [f"{x:04x}" for x in pos()], "env now", hex(R(V, 3, 0x84)))
time.sleep(0.05); print("   later    ", [f"{x:04x}" for x in pos()])
res = {}
th = threading.Thread(target=lambda: res.setdefault("r", take(2.0))); th.start()
time.sleep(0.4)
t0 = time.perf_counter(); n = 0
while time.perf_counter() - t0 < 1.2:
    W(V, 0, 0x86, 0x010F); W(V, 0, 0x84, 0xE000); W(V, 0, 0x82, 0); rekey(); n += 1
th.join(); noise(False)
r = res["r"][:, 0]; fr = SR // 50
print("retriggers:", n, "| 20 ms levels:", [int(round(db(r[i:i + fr]))) for i in range(0, len(r) - fr, fr)])
