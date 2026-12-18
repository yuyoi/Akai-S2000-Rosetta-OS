"""Is the FX send (dest F) signed like the direct one? Noise loop on voice 25, dry L/R = 0, FX = ECHO: wet level per send byte."""
import sys, time
sys.path.insert(0, __import__("os").path.join(__import__("os").path.dirname(__file__), ".."))
from labcore import *  # noqa
check_build()
lab.select(4); time.sleep(0.3)          # ECHO
noise_load()
try:
    for s in (0x00, 0x10, 0x40, 0x7F, 0x80, 0x81, 0xC0, 0xF0, 0xFF):
        noise(True); W(25, 7, 0x82, 0); W(25, 7, 0x84, (s << 8) | 0x0F)
        time.sleep(0.6); r = take(1.2); noise(False); time.sleep(1.2)
        print(f"send {s:02X} ({s if s < 128 else s - 256:+4d}): wet L {db(r[:, 0]):6.1f}  R {db(r[:, 1]):6.1f} dB", flush=True)
finally:
    noise(False); lab.select(0); fn11()
