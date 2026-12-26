"""Does the S2000 send sample DATA out (S1000 RSPACK 0Ch -> MIDI Sample Dump packets F0 7E .. 02 .. F7)?
The first step for Looney's "Akai disk .img on the PC": the PC app pulls/pushes samples itself. Emulator, MIDI plug.
  py -3.11 -I tools/lab/akaipack.py build/X.img"""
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
def raw(msg, t=300):
    ui.ticks(3); sent.clear(); ui.emu.midi_in(bytes(msg))
    for _ in range(t):
        ui.ticks(1)
        if sent[-1:] == b"\xF7": break
    return bytes(sent)
L = lambda v: (v & 127, v >> 7)
L4 = lambda v: (v & 127, v >> 7 & 127, v >> 14 & 127, v >> 21 & 127)
r = raw([0xF0, 0x47, 0, 4, 0x48, 0xF7], 1500); n = r[5] | r[6] << 7
AK = "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-."
names = ["".join(AK[x] if x < 41 else "?" for x in r[7 + 12 * k:19 + 12 * k]).strip() for k in range(n)]
S = names.index("RS KICK"); print("samples", n, "RS KICK =", S)
h = raw([0xF0, 0x47, 0, 0x0A, 0x48, *L(S), 0xF7], 1500); print("header", len(h), h[:24].hex(" "))
for nm, args in (("ss oo4 nn4", (*L(S), *L4(0), *L4(64))), ("ss oo4 nn4 ii", (*L(S), *L4(0), *L4(64), 1)),
                 ("ss oo4 nn4 ii 00 00", (*L(S), *L4(0), *L4(64), 1, 0, 0))):
    r = raw([0xF0, 0x47, 0, 0x0C, 0x48, *args, 0xF7], 250); print(f"RSPACK {nm}: {len(r)} bytes", r[:32].hex(" "))
    for k in range(3):
        if r[:2] != b"\xF0\x7E" and b"\xF0\x7E" not in r: break
        p = r[r.index(b"\xF0\x7E"):]; print("  packet", len(p), p[:12].hex(" "))
        r = raw([0xF0, 0x7E, 0, 0x7F, p[4] if len(p) > 4 else 0, 0xF7], 250); print("  after ACK", len(r), r[:12].hex(" "))
print("alive", ui.screen())
