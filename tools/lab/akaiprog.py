"""After a MIDI Sample Dump makes a new sample: can the PC name it, set its root key and loop (2Ch sample part), and make a NEW
program for it (07h whole program + 09h keygroup, or 28h/2Ah parts)? Emulator, MIDI plug.
  py -3.11 -I tools/lab/akaiprog.py build/X.img"""
import os, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
import s2k_emu as E, s2k_ui as U
img = sys.argv[1]; os.environ["S2K_DISK"] = img
_b, ui = E.S2K._block, None
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
E.S2K._block = block
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300)
TX, RINGPUT, sent = 0x3B050, 0x23450 + 0xA6B, bytearray()
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_AX
def put(uc, a, s_, u): sent.append(uc.reg_read(UC_X86_REG_AX) >> 8 & 255); uc.mem_write(TX + 0x100, b"\0\0")
mu.hook_add(UC_HOOK_CODE, put, None, RINGPUT, RINGPUT); mu.ctl_flush_tb()
def raw(msg, t=400):
    ui.ticks(3); sent.clear(); msg = bytes(msg)
    for i in range(0, len(msg), 96):                 # the OS's MIDI-in ring is 256 B: feed it in pieces, as the PC must over SCSI
        ui.emu.midi_in(msg[i:i + 96]); ui.ticks(2)
    for _ in range(t):
        ui.ticks(1)
        if sent.endswith(b"\xF7"): break
    return bytes(sent)
L = lambda v: (v & 127, v >> 7)
L3 = lambda v: (v & 127, v >> 7 & 127, v >> 14 & 127)
AK = "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-."
enc = lambda s: [AK.index(c) if c in AK else 10 for c in s.upper().ljust(12)[:12]]
nib = lambda b: [x for v in b for x in (v & 15, v >> 4)]
unnib = lambda d: bytes(d[2 * i] | d[2 * i + 1] << 4 for i in range(len(d) // 2))
def lst(op):
    r = raw([0xF0, 0x47, 0, op, 0x48, 0xF7], 1500); n = r[5] | r[6] << 7
    return ["".join(AK[x] if x < 41 else "?" for x in r[7 + 12 * k:19 + 12 * k]).strip() for k in range(n)]
def rd(op, item, kg, at, n):
    r = raw([0xF0, 0x47, 0, op, 0x48, *L(item), kg, *L(at), *L(n), 0xF7], 1500); return unnib(r[12:-1]) if len(r) > 13 else r
def wr(op, item, kg, at, b): return raw([0xF0, 0x47, 0, op, 0x48, *L(item), kg, *L(at), *L(len(b)), *nib(b), 0xF7], 400)

S = lst(4); N = len(S); P = lst(2); NP = len(P); print("samples", N, "programs", NP, P)
LEN = 4000
hdr = [0xF0, 0x7E, 0, 0x01, *L(N), 16, *L3(22676), *L3(LEN), *L3(0), *L3(LEN - 1), 0x7F, 0xF7]
r = raw(hdr, 600); acks = 0
for i in range(0, LEN, 40):
    d = []
    for v in range(40): u = (v * 997 * (i + 1)) & 0xFFFF; d += [u >> 9 & 127, u >> 2 & 127, (u & 3) << 5]
    body = [0x7E, 0, 0x02, (i // 40) & 127, *d]; ck = 0
    for b in body: ck ^= b
    acks += raw([0xF0, *body, ck & 127, 0xF7], 300)[:4] == b"\xF0\x7E\x00\x7F"
print("pushed", LEN // 40, "packets, ACK", acks, "->", lst(4)[N:])
h0 = rd(0x2B, N, 0, 0, 192); print("sample header (2Bh)", len(h0), h0[:48].hex(" "))
k0 = lst(4).index("RS KICK"); hk = rd(0x2B, k0, 0, 0, 192); print("RS KICK header      ", hk[:48].hex(" "))
print("name write:", wr(0x2C, N, 0, 3, bytes(enc("PC TEST"))).hex(" "), "->", lst(4)[N:])
print("root 48:", wr(0x2C, N, 0, 2, bytes([48])).hex(" "), "->", rd(0x2B, N, 0, 2, 1).hex())
h1 = rd(0x2B, N, 0, 0, 192); print("changed:", [(k, x, y) for k, (x, y) in enumerate(zip(h0, h1)) if x != y])

ph = rd(0x27, NP - 1, 0, 0, 192); kg = rd(0x29, NP - 1, 0, 0, 192); print("program", P[-1], "header", len(ph), ph[:48].hex(" ")); print("keygroup", len(kg), kg[:64].hex(" "))
for nm in ("RS KICK", "RS SNARE"):
    e = bytes(enc(nm)); print(nm, "at keygroup offsets", [i for i in range(len(kg) - 11) if kg[i:i + 12] == e])
r = raw([0xF0, 0x47, 0, 0x06, 0x48, *L(NP - 1), 0xF7], 1500); print("06h whole program answer", len(r), r[:12].hex(" "))
oh = unnib(r[7:-1]) if len(r) > 8 else b""; print("06h header bytes", len(oh), "same as 27h read:", oh[:192] == ph[:192])
# a NEW program: 07h whole header with a new number
newh = bytearray(ph); newh[3:15] = bytes(enc("PC PROG")); newh[42] = 1
r = raw([0xF0, 0x47, 0, 0x07, 0x48, *L(NP), *nib(newh), 0xF7], 1500); print("07h new program", len(newh), "->", r.hex(" ") or "(no answer)", "| programs now", lst(2))
NP2 = len(lst(2))
if NP2 > NP:
    newk = bytearray(kg); at = [i for i in range(len(kg) - 11) if kg[i:i + 12] == bytes(enc("RS KICK"))]
    if at: newk[at[0]:at[0] + 12] = bytes(enc("PC TEST"))
    r = raw([0xF0, 0x47, 0, 0x09, 0x48, *L(NP), 0, *nib(newk), 0xF7], 1500); print("09h keygroup ->", r.hex(" ") or "(no answer)")
    k2 = rd(0x29, NP, 0, 0, 192); print("new keygroup back", k2[:64].hex(" "), "same as sent:", k2 == bytes(newk))
    print("new program header back nk =", rd(0x27, NP, 0, 42, 1).hex(), "name", lst(2)[NP:])
print("alive", ui.screen())
