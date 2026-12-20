"""The real S2000 on the Focusrite's inputs 1 + 2, played and steered through the panel (Wi-Fi). Shared helpers.
(Input 1 is also the room mic's plug: nothing is recorded outside rec().)"""
import json, time, urllib.request, warnings
import numpy as np, sounddevice as sd
import websockets.sync.client as wsc
warnings.filterwarnings("ignore"); IP = __import__('os').environ.get('PANEL', 's2000.local'); SR = 44100; DEV = next(i for i, d in enumerate(sd.query_devices()) if "Focusrite" in d["name"] and d["max_input_channels"] >= 2)
ws = wsc.connect(f"ws://{IP}:81/", open_timeout=5)
def _drain():                                           # the panel sends its screen all the time: unread, it drops us
    try:
        while True: ws.recv()
    except Exception: pass
import threading; threading.Thread(target=_drain, daemon=True).start()
def midi(*b): ws.send(bytes(b))
def fx(): return urllib.request.urlopen(f"http://{IP}/fx", timeout=5).read().decode()
def rec(sec, events):
    """events: [(second, (bytes))] -> audio [n, 2], the seconds they really went out"""
    t = []; r = sd.rec(int(sec * SR), samplerate=SR, channels=2, device=DEV, dtype="float32"); t0 = time.perf_counter()
    for at, b in sorted(events, key=lambda e: e[0]):
        time.sleep(max(0, t0 + at - time.perf_counter())); midi(*b); t.append(time.perf_counter() - t0)
    sd.wait(); return r, t
