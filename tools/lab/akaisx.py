"""Which of Akai's own SysEx messages (S1000 / S3000 style, F0 47 ch op 48 ... F7) does the S2000 answer? In the emulator, MIDI plug.
  py -3 -I tools/lab/akaisx.py build/X.img"""
import os, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
import s2k_emu as E, s2k_ui as U
img = sys.argv[1]; os.environ["S2K_DISK"] = img
_b, _o, ui, tx = E.S2K._block, E.S2K._out, None, {}
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
def out(self, uc, port, size, value, ud):
    tx.setdefault(port, []).append(value & 0xFF); return _o(self, uc, port, size, value, ud)
E.S2K._block, E.S2K._out = block, out
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300)
TX, RINGPUT, sent = 0x3B050, 0x23450 + 0xA6B, bytearray()         # 2345:0A6B = one byte (AH) into the UART's ring
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_AX
def put(uc, a, s_, u): sent.append(uc.reg_read(UC_X86_REG_AX) >> 8 & 255); uc.mem_write(TX + 0x100, b"\0\0")   # the UART isn't emulated
mu.hook_add(UC_HOOK_CODE, put, None, RINGPUT, RINGPUT); mu.ctl_flush_tb()
def ask(op, *a, t=200):
    """send one message, collect the answer up to its F7"""
    ui.ticks(3); sent.clear(); ui.emu.midi_in(bytes([0xF0, 0x47, 0, op, 0x48, *a, 0xF7]))
    for _ in range(t):
        ui.ticks(1)
        if sent[-1:] == b"\xF7": break
    return bytes(sent)
AK = "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-."
name = lambda b: "".join(AK[x] if x < 41 else "?" for x in b).strip()
def data(r, skip): d = r[skip:r.index(0xF7) if 0xF7 in r else None]; return bytes(d[i] | d[i + 1] << 4 for i in range(0, len(d) - 1, 2))
L = lambda v: (v & 127, v >> 7)
r = ask(0); print("status", r.hex(" "))
for op, nm in ((2, "programs"), (4, "samples")):
    r = ask(op, t=1500); n = r[5] | r[6] << 7 if len(r) > 7 else 0; print(nm, n, len(r), [name(r[7 + 12 * k:19 + 12 * k]) for k in range(min(n, 40))])
for op, nm, a in ((0x27, "program part", (*L(0), 0, *L(3), *L(12))), (0x29, "keygroup part", (*L(0), 0, *L(0), *L(32))), (0x2B, "sample part", (*L(0), 0, *L(3), *L(12))),
                  (6, "whole program", L(0)), (8, "whole keygroup", (*L(0), 0)), (0x0A, "whole sample header", L(0)), (0x31, "effects 31h", (*L(0), 0, *L(0), *L(16))), (0x2D, "fx header 2Dh", (*L(0), 0, *L(0), *L(16))), (0x33, "misc 33h", (*L(0), 0, *L(0), *L(16)))):
    r = ask(op, *a, t=1500); print(f"{nm}: {len(r)} bytes", r[:40].hex(" "))
print(ui.screen())

# ---- writes: 28h (program) and 2Ah (keygroup), part of a header
nibs = lambda b: [x for v in b for x in (v & 15, v >> 4)]
def rd(op, item, kg, at, n): r = ask(op, *L(item), kg, *L(at), *L(n), t=1500); return data(r, 12)
def wr(op, item, kg, at, b): return ask(op, *L(item), kg, *L(at), *L(len(b)), *nibs(b), t=200)
P = 0
a = rd(0x29, P, 0, 0, 192); h = rd(0x27, P, 0, 0, 192); print("keygroup", len(a), a[:32].hex(" "), "| header", len(h), h[:76].hex(" "))
n = h[42]; print("keygroups", n)
t0 = ui.emu.nblocks; r = wr(0x2A, P, 0, 7, bytes([33])); print("write cutoff 33 -> answer", r.hex(" "))
b = rd(0x29, P, 0, 0, 192); print("changed bytes:", [(k, x, y) for k, (x, y) in enumerate(zip(a, b)) if x != y])
for at, v, nm in ((12, 50, "attack"), (13, 40, "decay"), (14, 30, "sustain"), (15, 60, "release"), (0x95, 9, "reso")):
    wr(0x2A, P, 0, at, bytes([v])); c = rd(0x29, P, 0, 0, 192); print(nm, [(k, x, y) for k, (x, y) in enumerate(zip(b, c)) if x != y]); b = c
for at, v, nm in ((25, 70, "loudness"), (24, 236, "pan -20"), (33, 44, "lfo rate"), (34, 22, "lfo depth"), (35, 11, "lfo delay"), (17, 7, "poly 8"), (65, 128, "tune cents"), (66, 2, "tune semis")):
    wr(0x28, P, 0, at, bytes([v])); g = rd(0x27, P, 0, 0, 192); print(nm, [(k, x, y) for k, (x, y) in enumerate(zip(h, g)) if x != y]); h = g
print("bad program:", wr(0x2A, 90, 0, 7, bytes([33])).hex(" "), "| keygroup 50:", wr(0x2A, 0, 50, 7, bytes([33])).hex(" "), "| too high:", wr(0x2A, 0, 0, 7, bytes([200])).hex(" "), rd(0x29, 0, 0, 7, 1).hex())
print("alive", ui.screen(), "status", ask(0).hex(" "))
