"""Can SysEx make a program ready for the 303 page (Mono Legato on, portamento rate 40, its own portamento off)? In the emulator: what RS programs have
now, writes the three header bytes with op 28h the way the phone's /knobs page does, reads them back with 27h.
  py -3 -I tools/lab/sx303.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "knob303.py"); src = open(P).read(); IMG = sys.argv[1]; sys.argv = [P, IMG]; __file__ = P
exec(compile(src[:src.index('if "base" in args')], P, "exec"))
two = lambda v: [v & 127, v >> 7]
def msg(op, *a): return bytes([0xF0, 0x47, 0, op, 0x48, *a, 0xF7])
W = lambda a: int.from_bytes(mu.mem_read(a, 2), "little"); heads = []; seg = W(0xB0D0)
while seg and len(heads) < 60 and mu.mem_read(seg * 16, 1)[0] == 1: heads.append(seg); seg = W(seg * 16 + 0x3C) if False else 0
h = heads[0] * 16 if heads else W(0xB0D0) * 16; B = (0x48, 0x6E, 0x6F, 0x70)
pick(0); print("first program, header 48 6E 6F 70:", [mu.mem_read(h + i, 1)[0] for i in B], "| before:", ui.screen())
before = bytes(mu.mem_read(h, 192)); mu.mem_write(0x7576, b"\x01")
for at, v in ((0x48, 1), (0x6E, 40), (0x70, 0)): ui.emu.midi_in(msg(0x28, *two(0), 0, *two(at), *two(1), v & 15, v >> 4)); ui.ticks(60)
mu.mem_write(0x7576, b"\x00"); after = bytes(mu.mem_read(h, 192)); print("changed:", {hex(i): (before[i], after[i]) for i in range(192) if before[i] != after[i]}, "| now", [after[i] for i in B])
print("ALL OK" if [after[i] for i in (0x48, 0x6E, 0x70)] == [1, 40, 0] and all(before[i] == after[i] for i in range(192) if i not in B) else "WRONG", ui.screen())
