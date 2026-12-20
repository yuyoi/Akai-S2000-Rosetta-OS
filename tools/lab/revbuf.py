"""REVERSE while TIME is thrown about: is anything written into a buffer that a voice still plays? Emulator: the buffer writes (2345:1AC8) against the
voices' start / end registers and the time since.   py -3 -I tools/lab/revbuf.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_CX
W = lambda a: int.from_bytes(mu.mem_read(a, 2), "little"); t = lambda: ui.emu.nblocks / per
a = ui.emu.nblocks; ui.ticks(200); per = (ui.emu.nblocks - a) / 200
play, bad, writes, starts, sel = {}, [], 0, [], None; FADE, SPT = 1024, 44100 * .000512
def wr(uc, ad, s, u):
    global writes
    a = W(0x78E6) << 16 | W(0x78E4); n = uc.reg_read(UC_X86_REG_CX)
    if a < 0xFE0000: return
    writes += 1
    for v, (s0, e0, since, c) in play.items():
        at = (t() - since) * SPT                                     # where it plays now; after c + FADE it is silent
        if at < c + FADE and a < s0 + min(e0 - s0, c + FADE) and a + n > s0 + at: bad.append((round(t()), v, hex(a), hex(s0), round(at), c))
mu.hook_add(UC_HOOK_CODE, wr, None, 0x23450 + 0x1AC8, 0x23450 + 0x1AC8); mu.ctl_flush_tb()
ui.emu.midi_in(bytes([0xB0, 102, 117])); ui.ticks(300); print(ui.screen()); regs = {}
import random; random.seed(1)
for k in range(140):
    if k % 4 == 0 and k > 12: ui.emu.midi_in(bytes([0xB0, 104, random.choice([0, 20, 40, 64, 90, 127, k % 128])]))
    for _ in range(50):
        log = []; ui.ticks(4); lg, log = log, None
        for tt, p, v in lg:
            if p == 0x80: sel = v
            elif sel is not None: regs[sel, p] = v
            if p == 0x84 and sel is not None and sel >> 8 == 1 and sel & 255 in (27, 29):
                voice = sel & 255; hi = v >> 12 | 0xF0; s0 = hi << 16 | (regs[voice, 0x84] & 0xFFF) << 4; e0 = hi << 16 | (v & 0xFFF) << 4; play[voice] = (s0, e0, tt / per, e0 - s0 - FADE); starts.append((hex(s0), e0 - s0))
print("buffer writes", writes, "| voice starts", len(starts), starts[4:10], "| buffers used", sorted({s[0] for s in starts})); print("WRITTEN WHILE PLAYING:", len(bad), bad[:5]); print("alive", ui.screen())
