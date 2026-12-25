"""Shared S2000 lab helpers (Rosetta 0.31+ hi mailbox over SysEx): ports, mailbox, atomic chip writes, voices.
The Focusrite MIDI is picked when present (it drops long SysEx replies: peeks <= 32 B, retried)."""
import os, re, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.dirname(HERE))
import numpy as np
import sounddevice as sd
import s2kfx

_ins, _outs = s2kfx.mido.get_input_names(), s2kfx.mido.get_output_names()
_pick = lambda names, key: next((n for n in names if key in n), None)
if _pick(_ins, "Focusrite USB MIDI"):
    s2kfx.MIDI_IN, s2kfx.MIDI_OUT = _pick(_ins, "Focusrite USB MIDI"), _pick(_outs, "Focusrite USB MIDI")


class PanelLab(s2kfx.Lab):
    """The same lab SysEx, through the panel (PANEL=address): POST /sx sends it over the SCSI wires and returns the
    answer in the same reply, so no MIDI cable is needed."""
    def __init__(self, ip):
        import urllib.request
        self.ip, self.u, self.got = ip, urllib.request, b""

    def sx(self, body):
        m = bytes([0xF0, 0x7D, 0x53] + body + [0xF7])
        assert body[0] in (0x03, 0x04, 0x05, 0x07), "the panel's /sx waits for an answer to all but a poke: use the mailbox"
        for k in range(6):
            try:
                r = self.u.urlopen(self.u.Request(f"http://{self.ip}/sx", data=m.hex().encode(), method="POST", headers={"Content-Type": "text/plain"}), timeout=5)
                self.got = bytes.fromhex(r.read().decode().strip()); return
            except Exception as e:
                err = f"{e} {getattr(e, 'read', lambda: b'')().decode(errors='replace')}"; time.sleep(0.2)
        raise SystemExit(f"panel /sx failed: {err}")

    def poke(self, seg, off, data):
        """the panel takes messages up to 200 bytes: 64 per poke, many pokes in one POST (pokes have no answer)"""
        nib = s2kfx.nib
        msgs = [bytes([0xF0, 0x7D, 0x53, 0x03] + nib(seg, 4) + nib(off + i, 4) + nib(len(data[i:i + 64]), 2) + [v for b in data[i:i + 64] for v in nib(b, 2)] + [0xF7])
                for i in range(0, len(data), 64)]
        for k in range(0, len(msgs), 12):
            body = b"".join(msgs[k:k + 12]) + bytes([0xF0, 0x7D, 0x53, 0x05, 0xF7])    # a ping at the end: the panel wants one answer
            for _ in range(6):
                try:
                    self.u.urlopen(self.u.Request(f"http://{self.ip}/sx", data=body.hex().encode(), method="POST", headers={"Content-Type": "text/plain"}), timeout=8).read(); break
                except Exception as e:
                    err = e; time.sleep(0.2)
            else:
                raise SystemExit(f"panel /sx poke failed: {err}")

    def select(self, n):
        """the effect, by CC 102 through the panel's socket (the S2000's own way; select over SysEx has no answer)"""
        import websockets.sync.client as wsc
        import fxbank
        nfx = len(fxbank.bank()) + fxbank.NGUEST
        with wsc.connect(f"ws://{self.ip}:81/", open_timeout=5) as ws:
            ws.send(bytes([0xB0, 102, -(-n * 128 // nfx)])); time.sleep(0.3)

    def reply(self, code, timeout=2.0):
        d = self.got
        i = d.find(bytes([0xF0, 0x7D, 0x53, code]))
        if i < 0:
            raise ValueError(f"no reply {code:#x}")
        j = d.index(0xF7, i)
        b = list(d[i + 4:j])
        return bytes((b[k] << 4) | b[k + 1] for k in range(0, len(b) - 1, 2))
AUDIO = int(os.environ.get("BUSLAB_IN", 3))
CH = [int(c) for c in os.environ.get("BUSLAB_CH", "0,1").split(",")]
HI, SR, MENU_SEG = 0x4000, 44100, 0x3EA0
VOICES, VSZ = 0x9F80, 0x1BC
BUILD = os.environ.get("LAB_BUILD", os.path.join(ROOT, "build"))   # maps of the build the S2000 runs
_hmap = open(os.path.join(BUILD, "rosetta_hi.map")).read()
hsym = lambda n: int(re.search(r"^\s*([0-9A-F]+)\s+[0-9A-F]+\s+" + n + r"\s*$", _hmap, re.M).group(1), 16)
_lsyms = open(os.path.join(BUILD, "lo_syms.inc")).read()
lsym = lambda n: int(re.search(r"^LO_" + n + r"\s+equ\s+(\S+)", _lsyms, re.M).group(1), 0)
MBOX, MB_ADDR, MB_RES = hsym("mbox"), hsym("mb_addr"), hsym("mb_res")
lab = PanelLab(os.environ["PANEL"]) if os.environ.get("PANEL") else s2kfx.Lab()


def peek(seg, off, n):
    out = b""
    while n:
        k = min(n, 32)
        for _ in range(5):
            try:
                r = lab.peek(seg, off, k)
                if len(r) == k:
                    break
            except (SystemExit, ValueError):   # a garbled reply (Focusrite) = retry
                pass
            time.sleep(0.1)
        else:
            raise SystemExit(f"peek {seg:04X}:{off:04X} failed")
        out += r
        off += k
        n -= k
    return out


def check_build():
    hb = open(os.path.join(BUILD, "rosetta_hi.bin"), "rb").read()
    assert peek(HI, 0, 64) == hb[:64], "hi code on the S2000 != build/rosetta_hi.bin: boot the matching build"


def mb(cmd, addr, count):
    lab.poke(HI, MB_ADDR, struct.pack("<IH", addr, count))
    lab.poke(HI, MBOX, bytes([cmd]))
    for _ in range(60):
        if peek(HI, MBOX, 1)[0] == 0:
            return struct.unpack("<H", peek(HI, MB_RES, 2))[0]
        time.sleep(0.05)
    raise SystemExit("mailbox timeout")


W = lambda v, r, port, val: mb(6, (port << 16) | (r << 8) | v, val & 0xFFFF)     # chip write, atomic
R = lambda v, r, port: mb(7, (port << 16) | (r << 8) | v, 0)                     # chip read
fn11 = lambda: W(11, 0x0A, 0x84, 3)                                             # stock line length: never 0
TAPS = [f for f in range(1, 32) if f != 11]


def taps_off():
    for fn in TAPS:
        W(fn, 0x0A, 0x82, 0)
        W(fn, 0x0A, 0x84, 0)


def ebank(bank, v, e2=None, e4=None):      # second bank, own select port E0 (the OS writes it at key-on only)
    lab.outw(0xE0, (bank << 8) | v)
    if e2 is not None:
        lab.outw(0xE2, e2)
    if e4 is not None:
        lab.outw(0xE4, e4)


def reserve(v, on):
    a = VOICES + v * VSZ + 0x14D
    b = peek(0x2D95, a, 1)[0]
    lab.poke(0x2D95, a, bytes([(b | 1) if on else (b & 0xFE)]))


def cutoff(v, w):                          # voice filter: w = 7FF0h open .. ~0380h dark, low 4 bits = resonance
    W(v, 5, 0x84, w >> 1)
    W(v, 6, 0x84, w)


def ring_reader(v, lr=0x4040, send=0, cut=0x7FF0, rate=0x1000, lvl=0x3F80):
    """Voice v plays the whole 65536-word delay ring at word 0 as a fixed delay tap (end 0x10000, loop 4000h x4:
    hw-checked 2026-12-18, readlab). The delay = where the line's write head is at key-on."""
    W(v, 3, 0x8C, 0)
    W(v, 7, 0x82, lr)
    W(v, 7, 0x84, send)
    ebank(2, v, 0, 0)
    W(v, 5, 0x84, cut >> 1)
    ebank(4, v, None, 0x20)
    W(v, 6, 0x82, 0)
    W(v, 6, 0x84, cut)
    ebank(1, v, 0, 0x8000)
    W(v, 4, 0x84, lvl)
    W(v, 4, 0x82, lvl >> 2)
    W(v, 8, 0x8C, 0)
    W(v, 9, 0x8C, 0)
    W(v, 0, 0x86, 0x100)
    W(v, 0, 0x84, 0)
    W(v, 0, 0x82, 0)
    W(v, 2, 0x84, 0xC000)                  # loop multiplier -4.0
    W(v, 2, 0x82, 0x4000)                  # x 4000h = the 65536 ring
    W(v, 1, 0x82, rate)
    W(v, 1, 0x86, 0)
    W(v, 1, 0x84, 0x1000)                  # end = word 10000h
    k = R(v, 8, 0x88)
    W(v, 8, 0x88, (k & 0x7F) | 0x100)      # key on


def vfade(v, lvl=0x3F80):
    W(v, 4, 0x84, 0)
    W(v, 4, 0x82, 0x8000 | (lvl >> 2))


def noise_load():                          # noise into sample RAM word FE0000 (4 KB over SysEx: seconds)
    rng = np.random.default_rng(1)
    lab.poke(0x4C00, 0, (rng.uniform(-1, 1, 2048) * 4000).astype("<i2").tobytes())
    mb(2, 0x00FE0000, 2048)


def noise(on=True, period=2000):           # voice 25 (hi test tone) plays it as a loop (noise_load first)
    return mb(8, 0x00FE0000, period) if on else mb(8, 0, 0)


def take(secs):
    r = sd.rec(int(secs * SR), samplerate=SR, channels=max(CH) + 1, device=AUDIO, dtype="float32")
    sd.wait()
    return r[:, CH].astype(np.float64)


db = lambda x: 20 * np.log10(np.sqrt(np.mean(np.square(x))) + 1e-12)
