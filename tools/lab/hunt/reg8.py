"""reg 8 / 9 = the playhead? Read them while the 441 Hz loop plays, then jump reg 8 inside the sine."""
import sys, time
sys.path.insert(0, __import__("os").path.join(__import__("os").path.dirname(__import__("os").path.abspath(__file__)), ".."))
from labcore import *  # noqa
check_build()
V = 25
noise(True, 2000); time.sleep(0.2)
W(V, 7, 0x82, 0x2020)                       # quieter: -12 dB
for i in range(6):
    t = time.perf_counter()
    r = [R(V, g, p) for g in (8, 9) for p in (0x82, 0x84, 0x86)]
    print(f"{t:9.3f}", " ".join(f"{x:04x}" for x in r), "| reg0", " ".join(f"{R(V,0,p):04x}" for p in (0x82, 0x84, 0x86)))
noise(False)
