"""REVERSE as sound, in the emulator: the delay line holds a sine, the buffers are what the code really writes, each voice is read the way the chip does
(start, rate, loop from its registers, level from the fades). How big is the biggest jump?   py -3 -I tools/lab/revsound.py build/X.img [oct 0|1]"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_CX, UC_X86_REG_DX
sys.path.insert(0, 'tools'); import fxbank; NFX = len(fxbank.bank()) + fxbank.NGUEST; K = 327; line = lambda a: np.round(12000 * np.sin(2 * np.pi * K * a / 65536)).astype(np.int16)
W = lambda a: int.from_bytes(mu.mem_read(a, 2), "little"); BUF = np.zeros(0x20000, np.int16); pend = []
def rd(uc, ad, s, u): pend.append((W(0x78E4), uc.reg_read(UC_X86_REG_CX), uc.reg_read(UC_X86_REG_DX))) if W(0x78E6) == 0 else None
def back(uc, ad, s, u):                                                  # the read is done (its caller is in the hi code): the sine instead of what the emulator has
    if pend: a, n, seg = pend.pop(); uc.mem_write(seg * 16, line(np.arange(a, a + n)).tobytes())
def wr(uc, ad, s, u):
    a = W(0x78E6) << 16 | W(0x78E4); n = uc.reg_read(UC_X86_REG_CX)
    if a >= 0xFE0000: BUF[a - 0xFE0000:a - 0xFE0000 + n] = np.frombuffer(bytes(uc.mem_read(uc.reg_read(UC_X86_REG_DX) * 16, 2 * n)), np.int16)
import re; MAP = open(os.path.join(os.path.dirname(img), "rosetta_hi.map")).read(); Y = lambda n: 0x40000 + int(re.search(r"^\s*([0-9A-F]+)\s+[0-9A-F]+\s+" + n + r"\s*$", MAP, re.M)[1], 16)
code = bytes(mu.mem_read(0x40000, 0x3C00)); at = code.find(bytes([0x9A, 0xA0, 0x1A, 0x45, 0x23]), Y("rev_copy") - 0x40000); assert at > 0
mu.hook_add(UC_HOOK_CODE, rd, None, 0x23450 + 0x1AA0, 0x23450 + 0x1AA0); mu.hook_add(UC_HOOK_CODE, wr, None, 0x23450 + 0x1AC8, 0x23450 + 0x1AC8); mu.hook_add(UC_HOOK_CODE, back, None, 0x40000 + at + 5, 0x40000 + at + 5)
LATE = 170                                                               # samples the fade starts late on the real one (3.6 ms passes + a bit)
mu.ctl_flush_tb(); ui.emu.midi_in(bytes([0xB0, 102, -(-20 * 128 // NFX)])); ui.ticks(300)
if len(sys.argv) > 2: mu.mem_write(Y("lr_oct"), bytes([int(sys.argv[2])])); ui.ticks(2500)
regs, sel, out = {}, None, []
def voice(v):
    base = ((regs[v, 1, 0x84] >> 12 | 0xF0) - 0xFE) << 16; s0 = base | (regs[v, 0, 0x84] & 0xFFF) << 4; e = base | (regs[v, 1, 0x84] & 0xFFF) << 4; lp = regs[v, 2, 0x82]; rate = regs[v, 1, 0x82] / 4096
    C = W(Y("rv_c")); p = s0 + np.arange(C + LATE + 1024) * rate
    while (p >= e).any(): p = np.where(p >= e, p - lp, p)
    env = np.minimum(1, np.arange(len(p)) / 1024); env[C + LATE:] = 1 - np.arange(1024) / 1024; i = p.astype(int); y = BUF[i] * env; w = 2 * np.pi * K / 65536 * rate
    d = abs(y[2:] - 2 * np.cos(w) * y[1:-1] + y[:-2]); k = int(d.argmax()); return 20 * np.log10(d.max() / 12000 + 1e-6), k, C, lp, e - s0, rate
for k in range(260):
    log = []; ui.ticks(20); lg, log = log, None; on = []
    for t, p, v in lg:
        if p == 0x80: sel = v
        elif sel is not None and sel & 255 in (27, 29):
            regs[sel & 255, sel >> 8, p] = v
            if sel >> 8 == 1 and p == 0x84: on.append(sel & 255)
    out += [voice(v) for v in on]
o = out[2:]; w = max(o); print(f"(buffers loudest {abs(BUF.astype(int)).max()}) {len(o)} chunks | biggest jump {w[0]:.0f} dB under the tone, typical {np.median([x[0] for x in o]):.0f} dB, at sample {w[1]} of {w[2]} (loop {w[3]}, end {w[4]}, rate {w[5]}) | {ui.screen()}")
