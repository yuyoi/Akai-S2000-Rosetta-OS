"""Demo (the user 12-22: "play Ode to Joy and tweak the filter while you do it"): the FILTER idea (docs/FINDINGS.md, 12-22)
as GUEST 1, Beethoven's tune on channel 1 (whatever program is there), cutoff + resonance moved while it plays.
The dry can't be muted yet: the notes go in quiet (CC 7 = 2) and the filter's own gain brings them back, so the dry
sits ~35 dB under. WET follows the filter's gain so the loudness holds. Records the Focusrite to OUT (a wav).
  PANEL=address py -3.10 odefilter.py OUT.wav
Afterwards: effect back, WET 99, CC 7 127, all notes off."""
import os, struct, sys, threading, time, wave
import numpy as np
from labcore import *  # noqa
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fxfilter as F, fxbank
import websockets.sync.client as wsc

CH = 0
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "ode.wav")
ws = wsc.connect(f"ws://{os.environ['PANEL']}:81/", open_timeout=5)
def _drain():
    try:
        while True: ws.recv()
    except Exception: pass
threading.Thread(target=_drain, daemon=True).start()
lock = threading.Lock()
def midi(*b):
    with lock: ws.send(bytes(b))

NFX = len(fxbank.bank()) + fxbank.NGUEST
hb = peek(HI, 0x4B, 3); GAT, NG = hb[0] | hb[1] << 8, hb[2]; GLEN = peek(HI, 0x4E, 1)[0]; REC = GAT + 5 * NG
gw = lambda g, route: (int(round(g * 32767)) & 0xFFFC) | route
OUTS = [(20, gw(.99, 1), 3), (21, gw(.99, 0), 3), (22, gw(.99, 1), 3), (23, gw(.99, 0), 3)]    # x2 a side


def stable(t1, t2, g2):
    return np.abs(np.roots([1, -(t1 + t2) / 32768, -g2 / 32768])).max() < 0.9995


state = [0, 0, 0]                       # the three feedback gain words now on the chip (fn 1, 2, 3)
def set_filter(cut, res):
    g1, g2, fc, q = F.coefs(cut, res)
    new = [g1, g1, g2]
    for order in ((0, 1, 2), (2, 0, 1), (0, 2, 1), (2, 1, 0), (1, 0, 2), (1, 2, 0)):     # every state between writes stays stable
        s, ok = state[:], True
        for i in order:
            s[i] = new[i]
            ok &= stable(*s)
        if ok: break
    else:
        order = (2, 0, 1)
    for i in order:
        W(1 + i, 0x0A, 0x82, (new[i] & 0xFFFC) | 3); state[i] = new[i]
    f, H = F.resp(g1, g2, 2048)
    return fc, 20 * np.log10(H.max())


# Ode to Joy (Beethoven, 1824): (note, beats); C4 = 60, one octave down for the filter
E, F_, G, D, C, G3 = 52, 53, 55, 50, 48, 43
A = [E, E, F_, G, G, F_, E, D, C, C, D, E]
TUNE = ([(n, 1) for n in A] + [(E, 1.5), (D, .5), (D, 2)] + [(n, 1) for n in A] + [(D, 1.5), (C, .5), (C, 2)] +
        [(D, 1), (D, 1), (E, 1), (C, 1), (D, 1), (E, .5), (F_, .5), (E, 1), (C, 1), (D, 1), (E, .5), (F_, .5), (E, 1), (D, 1), (C, 1), (D, 1), (G3, 2)] +
        [(n, 1) for n in A] + [(D, 1.5), (C, .5), (C, 2)])
BEAT = 60 / 100
total = sum(b for _, b in TUNE) * BEAT


def play(t0):
    t = t0
    for n, b in TUNE:
        while time.perf_counter() < t: time.sleep(0.001)
        midi(0x90 | CH, n, 100)
        time.sleep(max(0.05, b * BEAT * 0.85 - (time.perf_counter() - t)))
        midi(0x80 | CH, n, 0)
        t += b * BEAT


def path(x):
    """0..1 through the tune -> (cutoff, resonance): opens, closes slow, resonance climbs, a squelchy end, opens out"""
    cut = 0.45 + 0.35 * np.sin(np.pi * min(1, x / 0.25)) if x < 0.25 else \
          0.45 + 0.3 * np.cos(2 * np.pi * (x - 0.25) / 0.25) * 0.5 + 0.15 if x < 0.5 else \
          0.42 + 0.28 * abs(np.sin(6 * np.pi * (x - 0.5))) if x < 0.85 else 0.42 + (x - 0.85) / 0.15 * 0.4
    res = 0.5 if x < 0.25 else 0.5 + 0.35 * (x - 0.25) / 0.25 if x < 0.5 else 0.85 if x < 0.85 else 0.85 - (x - 0.85) / 0.15 * 0.3
    return float(np.clip(cut, 0.35, 0.85)), float(res)


old = peek(MENU_SEG, lsym("fxon"), 1)[0]
check_build()
log = []
try:
    midi(0xB0 | CH, 102, 0); time.sleep(0.5)
    taps = OUTS + [(1, 3, 2), (2, 3, 2), (3, 3, 3)]                     # feedback taps start at 0
    body = b"".join(bytes([fn]) + struct.pack("<HH", g & 0xFFFF, d) for fn, g, d in taps)
    lab.poke(HI, REC + 9, b"\0\0"); lab.poke(HI, REC + 11, body)
    lab.poke(HI, REC, b"FILTER  " + bytes([100])); lab.poke(HI, REC + 9, bytes([len(taps), 0])); lab.poke(HI, GAT, b"FILTR")
    midi(0xB0 | CH, 7, 2); midi(0xB0 | CH, 103, 2)          # (take 1 had 127 here: the first note hit +60 dB of filter, a clipped blast)
    midi(0xB0 | CH, 102, -(-(NFX - NG) * 128 // NFX)); time.sleep(0.8)
    assert peek(MENU_SEG, lsym("fxon"), 1)[0] == NFX - NG, "GUEST 1 not picked"
    fc, top = set_filter(*path(0))
    dev = next(i for i, d in enumerate(sd.query_devices()) if "Focusrite" in d["name"] and d["max_input_channels"] >= 2)
    rec = sd.rec(int(SR * (total + 3)), samplerate=SR, channels=2, device=dev, dtype="float32")
    t0 = time.perf_counter() + 0.5
    th = threading.Thread(target=play, args=(t0,)); th.start()
    while th.is_alive():
        x = (time.perf_counter() - t0) / total
        cut, res = path(min(max(x, 0), 1))
        fc, top = set_filter(cut, res)
        wet = int(np.clip(round(127 * 10 ** ((24.9 - top) / 20)), 2, 127))      # CC 1 = WET 0 (no send): 2 is the least       # line ~ -18 dB (lab numbers, CC 7 = 2)
        midi(0xB0 | CH, 103, wet)
        log.append((round(time.perf_counter() - t0, 2), round(fc), round(res, 2), wet))
        print(f"{log[-1][0]:6.2f} s  cutoff {fc:5.0f} Hz  resonance {res:.2f}  WET {wet}")
    sd.wait()
finally:
    midi(0xB0 | CH, 123, 0)
    midi(0xB0 | CH, 102, 0); time.sleep(0.4)
    midi(0xB0 | CH, 103, 127); midi(0xB0 | CH, 7, 127)
    midi(0xB0 | CH, 102, -(-old * 128 // NFX)); time.sleep(0.6)
    print("effect back:", peek(MENU_SEG, lsym("fxon"), 1)[0], "| CC 7 127, WET 99, notes off")
try:
    r = np.clip(rec, -1, 1)
    print(f"recorded: peak {20 * np.log10(np.abs(r).max() + 1e-9):.1f} dB, rms {db(r):.1f} dB -> {OUT}")
    with wave.open(OUT, "wb") as w:
        w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR); w.writeframes((r * 32767).astype("<i2").tobytes())
except NameError:
    pass
