"""HW lab: shimmer = a ring-reader voice at rate > 1 (pitch up). Source: a 441 Hz sine loop on voice 25 (dry L,
into the line); reader voice 27 on R at rate 2000h (x2) and 1800h (x1.5). Checks the pitch, how pure it is, and the
glitch where the faster reader laps the write head (once per 65536 / (rate - 1) samples)."""
import sys, time
import numpy as np
from labcore import *  # noqa

check_build()
RD = 27
def run():
    lab.select(1); lab.poke(MENU_SEG, lsym("nmods"), b"\x00"); taps_off(); fn11(); reserve(RD, True)
    lab.poke(0x4C00, 0, (np.sin(2 * np.pi * 20 * np.arange(2048) / 2000) * 4000).astype("<i2").tobytes())
    mb(2, 0x00FE0000, 2048); noise(True, 2000)          # 20 cycles / 2000 samples = 441 Hz
    W(25, 7, 0x82, 0x6000); W(25, 7, 0x84, 0x400F)
    for rate, want in ((0x1000, 441.0), (0x2000, 882.0), (0x1800, 661.5)):
        ring_reader(RD, lr=0x0040, rate=rate); time.sleep(1.6)
        r = take(3.0)[:, 1]
        f = np.fft.rfftfreq(len(r), 1 / SR); p = np.abs(np.fft.rfft(r * np.hanning(len(r)))) ** 2
        pk = f[np.argmax(p)]; near = p[np.abs(f - want) < 5].sum() / p[f > 40].sum()
        fr = SR // 50; lv = [round(db(r[i:i + fr]), 1) for i in range(0, len(r) - fr, fr)]
        dips = [round(i / 50, 2) for i, x in enumerate(lv) if x < np.median(lv) - 3]
        print(f"rate {rate:#06x}: peak {pk:.1f} Hz (want {want}), {100 * near:.1f}% of the power at it, "
              f"level {np.median(lv)} dB, 20 ms frames 3 dB+ down at {dips} s", flush=True)
        vfade(RD); time.sleep(0.3)
try:
    run()
finally:
    vfade(RD); reserve(RD, False); W(25, 7, 0x84, 0); noise(False); lab.select(0); fn11(); print("off")
