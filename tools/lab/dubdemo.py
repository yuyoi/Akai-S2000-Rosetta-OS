"""Dub delay demo on the S2000 (no new firmware): a voice plays the echo tape through its low-pass filter and sends
its output back into the tape, so every repeat comes back darker. The chip's own taps are switched off.
  py -3.10 dubdemo.py start [FB] [CUT]   FB = feedback send byte 1-7F (default 50h = 0.63), CUT = cutoff word (480h)
  py -3.10 dubdemo.py stop               reader off, FX back to OFF
After start: play the S2000 (any program) and the echoes come back darker each time. A power cycle undoes it all.
start measures the echo time with a noise burst first (re-keys the reader until it's 200-700 ms)."""
import sys, time
import numpy as np
from labcore import *  # noqa

RD = 27
cmd = sys.argv[1] if len(sys.argv) > 1 else "start"
check_build()


def stop():
    vfade(RD)
    time.sleep(0.2)
    reserve(RD, False)
    lab.select(0)
    fn11()
    print("dub demo off: reader faded, FX OFF")


def echoes(r):
    fr = SR // 100
    env = lambda x: np.array([db(x[i:i + fr]) for i in range(0, len(x) - fr, fr)])
    eL, eR = env(r[:, 0]), env(r[:, 1])
    on = int(np.argmax(eL > eL.min() + 25))
    floor = np.median(eR[:on]) if on > 5 else eR.min()
    hot = eR > floor + 12
    segs, i = [], 0
    while i < len(hot):
        if hot[i]:
            j = i
            while j < len(hot) and hot[j]:
                j += 1
            seg = r[i * fr:j * fr, 1]
            f = np.fft.rfftfreq(len(seg), 1 / SR)
            p = np.abs(np.fft.rfft(seg)) ** 2
            hi = 10 * np.log10(p[f > 4000].mean() / (p[(f > 200) & (f < 1000)].mean() + 1e-20) + 1e-20)
            segs.append(((i - on) * 10, round(float(eR[i:j].max()), 1), round(float(hi), 1)))
            i = j
        else:
            i += 1
    return segs


if cmd == "stop":
    stop()
    raise SystemExit
fb = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x50
cut = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x0480
assert 1 <= fb <= 0x7F, "FB 1-7F (80h+ is negative: inverted feedback)"
lab.select(1)                                   # a preset, so played notes send into the tape (WET)
lab.poke(MENU_SEG, lsym("nmods"), b"\x00")      # stop its LFO from rewriting taps
taps_off()
fn11()
reserve(RD, True)
noise_load()
try:
    for tries in range(8):
        ring_reader(RD, lr=0x0040, send=(fb << 8) | 0x0F, cut=cut)   # echoes on R only while measuring
        time.sleep(0.3)
        import threading
        res = {}
        th = threading.Thread(target=lambda: res.setdefault("r", take(4.0)))
        th.start()
        time.sleep(0.3)
        noise(True)
        W(25, 7, 0x82, 0x6000)                  # burst dry on L only
        time.sleep(0.08)
        noise(False)
        th.join()
        segs = [x for x in echoes(res["r"]) if x[1] > -75]       # the strong echoes, not the floor flicker
        per = segs[1][0] - segs[0][0] if len(segs) > 1 else 0
        print(f"try {tries + 1}: echo time {per} ms; echoes (ms, peak dB, highs vs lows dB):", segs)
        if 250 <= per <= 800:
            break
        vfade(RD)
        time.sleep(0.3)
    W(RD, 7, 0x82, 0x4040)                      # echoes on both sides for listening
    print(f"dub delay running: echo every ~{per} ms, feedback {fb:#x}, cutoff {cut:#x}."
          " Play the S2000. Stop: py -3.10 dubdemo.py stop")
except BaseException:
    stop()
    raise
