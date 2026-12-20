"""Turning the wheel through the programs while somebody plays: how long does a note wait? In the emulator (instructions, not time).
  py -3 -I tools/lab/browsecheck.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "passprof.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('prof("idle")')], P, "exec"))
from unicorn import UC_HOOK_INSN
from unicorn.x86_const import *
n, notes, loops, outs, on = [0], [], [0], [], [0]
def h(uc, a, s, u):
    n[0] += 1
    if a == 0xFE40 + 0x610B: notes.append(n[0])
    if a in (0x2B166,) or bytes(uc.mem_read(a, 2)) == b"\xE2\xFE": loops[0] += 1
def o(uc, port, size, v, ud):
    if on[0]: outs.append((port, v))
mu.hook_add(UC_HOOK_CODE, h); mu.hook_add(UC_HOOK_INSN, o, None, 1, 0, UC_X86_INS_OUT); mu.ctl_flush_tb()
def step(k=1, play=True):
    a = n[0]; notes.clear(); loops[0] = 0; mu.mem_write(0x73A5, bytes([k & 255])); ui.ticks(2)
    if play: ui.emu.midi_in(bytes([0x90, 60, 100]))
    b = n[0]; ui.ticks(260); r = (notes[0] - b if notes else None, loops[0], ui.screen())
    ui.emu.midi_in(bytes([0x80, 60, 0])); ui.ticks(60); return r
seen = [step(1 if k < 5 else -1) for k in range(10)]
for i, r in enumerate(seen): print(f"click {i + 1}: the note waits {r[0]} instructions, {r[1]} of the OS's empty counts, {r[2]}")
# with the loop "on" the wait must stay: the bits another mode would leave in [7349]
v = mu.mem_read(0x7349, 1)[0]
for bits in (0x18, 0x38, 0x00, 0x08):
    mu.mem_write(0x7349, bytes([v & 0xC7 | bits])); r = step(); print(f"port C0h bits {bits:02x} before: {r[1]} empty counts (must be 65536)", "ok" if r[1] >= 65536 else "WRONG"); r = step(); print("   the next click:", r[1])
