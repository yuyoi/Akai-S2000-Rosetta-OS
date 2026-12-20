"""REVERSE: how loud is each chunk still when its voice reaches the end and loops back to its start? Emulator.
  py -3 -I tools/lab/revwrap.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
import re
MAP = open(os.path.join(os.path.dirname(img), "rosetta_hi.map")).read(); Y = lambda n: 0x40000 + int(re.search(r"^\s*([0-9A-F]+)\s+[0-9A-F]+\s+" + n + r"\s*$", MAP, re.M)[1], 16)      # (img must be the last build)
W = lambda a: int.from_bytes(mu.mem_read(a, 2), "little"); O = (lambda f: lambda: f)(None)
from unicorn import UC_HOOK_CODE
late, room = [], []
def fade(uc, ad, sz, u):
    from unicorn.x86_const import UC_X86_REG_BX
    v = uc.reg_read(UC_X86_REG_BX) & 255; k = {29: 0, 27: 2}.get(v)
    if k is None: return
    played = (W(Y("rv_w")) - W(Y("rv_ws") + k)) & 0xFFFF; c = W(Y("rv_cl") + k); late.append(played - c); room.append(0)
LEN = {}
def start(uc, ad, sz, u):
    from unicorn.x86_const import UC_X86_REG_BX
    LEN[uc.reg_read(UC_X86_REG_BX) & 255] = W(Y("vs_len"))
mu.hook_add(UC_HOOK_CODE, fade, None, Y("vfade"), Y("vfade")); mu.hook_add(UC_HOOK_CODE, start, None, Y("vstart"), Y("vstart")); mu.ctl_flush_tb()
ui.emu.midi_in(bytes([0xB0, 102, 117])); ui.ticks(300); late.clear(); room.clear()
for k in range(700):
    if "busy" in sys.argv and k % 3 == 0: ui.emu.midi_in(bytes([0x90, 40 + k % 40, 100, 40 + (k - 24) % 40, 0]))
    ui.ticks(40)
l, r = np.array(late), np.array(room); over = l - r
print(f"{len(l)} chunks: the fade starts {np.median(l):.0f} samples late (at most {l.max()}), room behind it {r.min()}-{r.max()} | still sounding at the jump: {(over > 0).sum()} times, worst {20 * np.log10(max(over.max(), 1) / 1024):.0f} dB")
