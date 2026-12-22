"""CRUSH level + delay on hardware (0.50): one recording, notes clean (effect OFF) then the same notes through CRUSH at RATE 400 %
(16 bits, every sample = only the level and the delay differ), so the Wi-Fi's timing evens out over many notes and the two halves share
one clock. LVL=0x3200 (hex, the ring voice's envelope level; poked into cr_tpl for the run) picks the level to try.
  PANEL=address [LVL=hex] py -3.10 crushcal.py
Afterwards: the level as built, effect back."""
import os, sys, threading, time
import numpy as np
from labcore import *  # noqa
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fxbank
import websockets.sync.client as wsc

ws = wsc.connect(f"ws://{os.environ['PANEL']}:81/", open_timeout=5)
def _drain():
    try:
        while True: ws.recv()
    except Exception: pass
threading.Thread(target=_drain, daemon=True).start()
midi = lambda *b: ws.send(bytes(b))
names = [p[0] for p in fxbank.bank()]; NFX = len(names) + fxbank.NGUEST
pick = lambda n: midi(0xB0, 102, -(-n * 128 // NFX))
dev = next(i for i, d in enumerate(sd.query_devices()) if "Focusrite" in d["name"] and d["max_input_channels"] >= 2)
LVLAT = hsym("cr_tpl") + 9
built = peek(HI, LVLAT, 2)
lvl = int(os.environ.get("LVL", "0"), 16)
check_build()
old = peek(MENU_SEG, lsym("fxon"), 1)[0]
N, GAP = 10, 0.3
sends = []
try:
    if lvl: lab.poke(HI, LVLAT, struct.pack("<H", lvl))
    pick(0); time.sleep(0.5)
    rec = sd.rec(int(SR * (2 * N * GAP + 3.5)), samplerate=SR, channels=2, device=dev, dtype="float32"); t0 = time.perf_counter(); time.sleep(0.3)
    for part in (0, 1):
        if part:
            pick(names.index("CRUSH")); time.sleep(0.4); midi(0xB0, 106, 127); time.sleep(0.8)
        for k in range(N):
            sends.append((part, time.perf_counter() - t0)); midi(0x90, 48, 110); time.sleep(0.12); midi(0x80, 48, 0); time.sleep(GAP - 0.12)
    sd.wait()
finally:
    midi(0x80, 48, 0); pick(old); time.sleep(0.4); lab.poke(HI, LVLAT, built)
x = rec.mean(1); env = np.convolve(np.abs(x), np.ones(32) / 32, "same")
thr = 0.1 * env.max()
lat, lev = {0: [], 1: []}, {0: [], 1: []}
for part, t in sends:
    i = int(t * SR); j = i + int(0.25 * SR)
    on = np.argmax(env[i:j] > thr)
    if env[i + on] <= thr: continue
    lat[part].append(on / SR * 1000); lev[part].append(db(x[i + on:i + on + int(0.1 * SR)]))
for p in (0, 1):
    print(f"{'clean' if p == 0 else 'CRUSH 16 bit':13} notes {len(lat[p]):2}  onset after the send {np.mean(lat[p]):6.1f} ms (+-{np.std(lat[p]):4.1f})  level {np.mean(lev[p]):6.1f} dB")
print(f"CRUSH is {np.mean(lat[1]) - np.mean(lat[0]):.1f} ms later and {np.mean(lev[1]) - np.mean(lev[0]):+.1f} dB, ring voice level {lvl or struct.unpack('<H', built)[0]:#06x}")
print("effect back:", peek(MENU_SEG, lsym("fxon"), 1)[0], "| level as built:", peek(HI, LVLAT, 2) == built)
