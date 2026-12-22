"""HW lab: the FILTER effect idea (tools/fxfilter.py) on the real delay line, before any OS code.
Questions: does a feedback tap 1 sample long work (the stock OS's unused preset has them, Rosetta never used < 2)?
Does a 2-pole resonant low-pass from 3 feedback taps land where the model says? How much noise / hum does it leave?
Source: a short low note (C2, channel 1, whatever program is there). The S2000 keeps rewriting a note's dry level, so
the outputs read the line 300 ms late: the dry note is over by then and only the filtered copy is heard. ECHO is
picked so Rosetta sends the notes into the line (WET = CC 103 sets how hard), then its taps are swapped for ours.
Needs: the build in build/ = the one on the S2000 (checked), Focusrite in 1-2 = S2000 main out.
  python -I filtbus.py          everything (about a minute), writes filtbus.json, puts the effect back
Everything is RAM / chip registers: the effect is re-picked at the end, a power cycle undoes it all anyway."""
import json, os, struct, sys, time
import numpy as np
from labcore import *  # noqa
sys.path.insert(0, os.path.join(ROOT, "tools"))
import fxfilter as F

AUDIO = next(i for i, d in enumerate(sd.query_devices()) if "Focusrite" in d["name"] and d["max_input_channels"] >= 2)
NOTE, CHAN = 36, 0
SRC_DB = -20.0                         # about where a note sits; only the send differences matter
OUT_G = 0.5


def areg(fn, port, val): W(fn, 0x0A, port, val)
def tap(fn, gw, delay): areg(fn, 0x82, gw); areg(fn, 0x84, (2 - delay) & 0xFFFF)
def tapg(fn, g, route, delay): tap(fn, (int(round(g * 32767)) & 0xFFFC) | route, delay)


def send_for(gain_db, line_db=-20.0):
    """send byte so the line sits near line_db rms: send 40h = -31.9 dB, 6 dB per halving"""
    need = line_db - SRC_DB - gain_db
    return max(1, min(0x7F, int(round(0x40 * 10 ** ((need + 31.9) / 20)))))


def send(b): W(V, 7, 0x84, (b << 8) | 0x0F)


def rec(secs=1.5):
    time.sleep(0.4)
    r = sd.rec(int(secs * SR), samplerate=SR, channels=2, device=AUDIO, dtype="float32")
    sd.wait()
    return r.astype(np.float64).sum(1)


def psd(x, n=4096):
    w = np.hanning(n); k = 0; acc = np.zeros(n // 2 + 1)
    for i in range(0, len(x) - n, n // 2):
        acc += np.abs(np.fft.rfft(x[i:i + n] * w)) ** 2; k += 1
    return np.fft.rfftfreq(n, 1 / SR), acc / max(k, 1)


def outs(d=13230):                      # output taps: both sides, d samples (300 ms)
    tapg(20, OUT_G, 1, d); tapg(21, OUT_G, 0, d)


import websockets.sync.client as wsc
ws = wsc.connect(f"ws://{os.environ['PANEL']}:81/", open_timeout=5)
import threading
def _drain():
    try:
        while True: ws.recv()
    except Exception: pass
threading.Thread(target=_drain, daemon=True).start()
def midi(*b): ws.send(bytes(b))
D = 13230
import fxbank
NFX = len(fxbank.bank()) + fxbank.NGUEST
ECHO = [p[0] for p in fxbank.bank()].index("ECHO")
wet = lambda sb: midi(0xB0 | CHAN, 103, max(1, min(127, sb)))          # CC 103 ~ the send byte (WET 0-99 -> 0..80h)


def burst():
    """the note for 150 ms; back: the delayed copy (its spectrum window) and the line after it (what stays)"""
    r = sd.rec(int(SR * 1.6), samplerate=SR, channels=2, device=AUDIO, dtype="float32")
    time.sleep(0.1); midi(0x90 | CHAN, NOTE, 100); time.sleep(0.15); midi(0x80 | CHAN, NOTE, 0)
    sd.wait(); x = r.astype(np.float64).sum(1)
    e = np.abs(x); on = int(np.argmax(e > e[:2000].max() * 4 + 1e-4))
    a = on + D + int(0.02 * SR)
    return x[a:a + 4096], x[on + D + int(0.5 * SR):on + D + int(1.0 * SR)], x[:2000]


res = {}
old = peek(MENU_SEG, lsym("fxon"), 1)[0]
check_build()
print("effect now:", old, "(put back at the end, WET back to 99)")
try:

    # GUEST 1 (0.47): Rosetta itself writes the taps of an effect the lab puts in its slot, FEEDBACK at 100 % = gains as given
    hb = peek(HI, 0x4B, 3); GAT, (NG, GLEN) = hb[0] | hb[1] << 8, (hb[2], peek(HI, 0x4E, 1)[0])
    REC = GAT + 5 * NG
    def guest(name, taps):
        """taps: [(fn, gain word, delay)] -> slot 1, picked (OFF first so it is read again)"""
        midi(0xB0 | CHAN, 102, 0); time.sleep(0.5)
        body = b"".join(bytes([fn]) + struct.pack("<HH", g & 0xFFFF, d) for fn, g, d in taps)
        assert 11 + len(body) <= GLEN
        lab.poke(HI, REC + 9, b"\0\0"); lab.poke(HI, REC + 11, body)
        lab.poke(HI, REC, name.encode()[:8].ljust(8) + bytes([100])); lab.poke(HI, REC + 9, bytes([len(taps), 0]))
        lab.poke(HI, GAT, b"FILTR")
        midi(0xB0 | CHAN, 102, -(-(NFX - NG) * 128 // NFX)); time.sleep(0.8)
        assert peek(MENU_SEG, lsym("fxon"), 1)[0] == NFX - NG, "GUEST 1 not picked"
    OUTS = [(20, (int(OUT_G * 32767) & 0xFFFC) | 1, D), (21, (int(OUT_G * 32767) & 0xFFFC) | 0, D)]

    wet(127); guest("REF", OUTS); time.sleep(1.6)
    VOL = {}                                              # the copy's level by MIDI volume (CC 7), all the send there is
    for v in (127, 64, 32, 16, 8, 4, 2):
        midi(0xB0 | CHAN, 7, v); time.sleep(0.2); VOL[v] = db(burst()[0])
    print("copy level by CC 7:", {k: round(x, 1) for k, x in VOL.items()})
    def measure(name, fb, model_H, gain_db):
        for v in VOL:                                     # the loudest volume that still lets WET reach it
            sb = int(round(127 * 10 ** ((-30 - gain_db - VOL[v]) / 20)))
            if sb >= 2: break
        if sb < 1:
            print(f"{name:28} too much gain even at CC 7 = 2 ({gain_db:.0f} dB)"); return {}
        midi(0xB0 | CHAN, 7, v); wet(min(sb, 127))
        guest("REF", OUTS); time.sleep(1.6)
        ref, _, _ = burst()
        guest("FILTER", OUTS + [(fn, (g & 0xFFFC) | 3, d) for fn, g, d in fb]); time.sleep(1.6)
        x, after, quiet = burst()
        w = np.hanning(4096)
        Pr, Px = np.abs(np.fft.rfft(ref * w)) ** 2, np.abs(np.fft.rfft(x * w)) ** 2
        f = np.fft.rfftfreq(4096, 1 / SR)
        harm = Pr > np.median(Pr) * 100
        got = 10 * np.log10(Px / Pr)
        band = harm & (f > 40) & (f < 12000)
        if not band.any():
            print(f"{name:28} WET {sb}: no copy heard (ref {db(ref):.1f})"); return {}
        mdl = 20 * np.log10(np.interp(f, *model_H))
        err = got[band] - mdl[band]
        pk = f[band][np.argmax(got[band])]
        fa = np.fft.rfftfreq(len(after), 1 / SR); Pa = np.abs(np.fft.rfft(after * np.hanning(len(after)))) ** 2
        r = dict(send=sb, peak_hz=float(pk), peak_db=float(got[band].max() - np.median(got[band][:3])),
                 vs_model_db=float(np.median(np.abs(err - np.median(err)))), offset_db=float(np.median(err)),
                 level_db=float(db(x)), ref_db=float(db(ref)), stays_db=float(db(after) - db(x)), quiet_db=float(db(quiet) - db(x)),
                 stays_hz=float(fa[5 + np.argmax(Pa[5:])]),
                 got=[[float(a), float(b), float(c)] for a, b, c in zip(f[band], got[band], mdl[band])])
        res[name] = r
        print(f"{name:28} CC7 {v:3} WET {sb:3} | peak {pk:6.0f} Hz {r['peak_db']:5.1f} dB | off model {r['vs_model_db']:4.1f} dB (offset {r['offset_db']:+.1f}) "
              f"| level {r['level_db']:6.1f} (ref {r['ref_db']:6.1f}) | after it: {r['stays_db']:6.1f} dB at {r['stays_hz']:.0f} Hz (silence {r['quiet_db']:.1f})")
        return r

    def one(g, d):                      # a single feedback tap: H = 1 / (1 - g z^-d)
        w = np.linspace(1e-4, np.pi, 4096); z = np.exp(-1j * w)
        return w * SR / 2 / np.pi, np.abs(1 / (1 - g * z ** d))

    # run 1 (12-22): a feedback tap set to 1 sample does nothing, one set to 2 acts as 1 sample (fit 0.4 dB): set = real + 1
    g = int(0.5 * 32768) & 0xFFFC
    measure("one tap set 2 (= 1), 0.5", [(1, g, 2)], one(0.5, 1), 6)
    measure("one tap set 3 (= 2), 0.5", [(1, g, 3)], one(0.5, 2), 6)
    for cut, rs in [(0.9, 0.5), (0.75, 0.8), (0.6, 0.5), (0.6, 0.8), (0.45, 0.8), (0.3, 0.8), (0.6, 1.0)]:
        g1, g2, fc, q = F.coefs(cut, rs)
        fH = F.resp(g1, g2, 4096)
        top = 20 * np.log10(fH[1].max())          # a saw's lows get the full low-pass gain, and the peak more
        r = measure(f"FILTER {fc:5.0f} Hz res {rs}", [(1, g1, 2), (2, g1, 2), (3, g2, 3)], fH, top)
        if r: r.update(cut=cut, res=rs, fc=fc, q=q, model_peak_hz=float(fH[0][np.argmax(fH[1])]))
finally:
    midi(0x80 | CHAN, NOTE, 0)
    taps_off(); fn11()
    wet(127); midi(0xB0 | CHAN, 7, 127)
    midi(0xB0 | CHAN, 102, -(-old * 128 // NFX)); time.sleep(0.8)
    print("effect back:", peek(MENU_SEG, lsym("fxon"), 1)[0], "WET:", bytes.fromhex(__import__('urllib.request').request.urlopen(f"http://{os.environ['PANEL']}/fx").read().decode())[3])
    json.dump(res, open(os.path.join(HERE, "filtbus.json"), "w"), indent=1)
