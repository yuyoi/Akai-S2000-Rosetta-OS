"""Is the stock mono legato + portamento a 303 slide? In the emulator: sets both on the EDIT pages, then plays overlapping notes and watches pitch + ENV2.
  py -3 -I tools/lab/slide303.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "knob303.py"); src = open(P).read(); me = __file__; __file__ = P; IMG = sys.argv[1]; sys.argv = [P, IMG]
exec(compile(src[:src.index('if "base" in args')], P, "exec"))
K_ONLY = False
wheel = lambda n: (mu.mem_write(0x73A5, bytes([n & 255])), ui.ticks(120))
pick(0); seg = int.from_bytes(mu.mem_read(0xB0D0, 2), "little"); hdr = lambda: bytes(mu.mem_read(seg * 16, 384)); print("program", mu.mem_read(seg * 16 + 3, 12).hex(), hex(seg))
ui.press((2, 1)); ui.press((0, 1)); menu = ui.snapshot(); FOUND = {}
def show(a, b): return {hex(i): (a[i], b[i]) for i in range(384) if a[i] != b[i]}
def group(n):                                          # our EDIT PROGRAM menu -> the pages of group n
    while ui.screen()[1:17] != f"EDIT PROGRAM {n}/8": ui.press((0, 0), 40, 120)
    ui.press((5, 1))
for grp, want, turns in ((7, "Mono Legato", ((0, 2),)), (4, "Port  Rate", ((0, 2), (1, 40)))):
    ui.restore(menu); mu.ctl_flush_tb(); group(grp); first = None
    for k in range(40):
        t = ui.screen()
        if want in t: break
        if t == first: break
        first = first or t; ui.press((0, 0), 40, 120)
    for cur, n in turns:
        if cur: mu.mem_write(0x73A4, b"\x01"); ui.ticks(80)
        a = hdr(); wheel(n); d = show(a, hdr()); FOUND.update({int(i, 16): v[1] for i, v in d.items()}); print(want, "|", t, "->", ui.screen(), d)
ui.restore(menu); mu.ctl_flush_tb(); ui.press((2, 1)); print("back:", ui.screen(), "to set:", {hex(i): v for i, v in FOUND.items()})
if "keys" in sys.argv or K_ONLY: sys.exit()
prog = hdr()
from unicorn.x86_const import UC_X86_REG_AX
PITCH = {}; mu.hook_add(UC_HOOK_CODE, lambda uc, a, z, u: PITCH.__setitem__(uc.reg_read(UC_X86_REG_SI), uc.reg_read(UC_X86_REG_AX)), None, 0x23450 + 0x5611, 0x23450 + 0x5611); mu.ctl_flush_tb()
def play(title, overlap, setb={}):
    for i, v in setb.items(): mu.mem_write(seg * 16 + i, bytes([v]))
    cc(121, 0); cc(75, 100); cc(12, 127); cc(74, 10)
    note(45); ui.ticks(250)
    if not overlap: ui.emu.midi_in(bytes([0x80, 45, 0])); ui.ticks(20)
    a = dict(V); V.clear(); lv0 = max(a, key=a.get); ui.emu.midi_in(bytes([0x90, 57, 100])); o = []
    for k in range(10):
        ui.ticks(40); si = max(V, key=V.get); q = bytes(mu.mem_read(0x2D950 + si, 0x1BC)); W = lambda x: int.from_bytes(q[x:x + 2], "little"); o.append((PITCH.get(si, 0) / 256, W(0x138) >> 8, q[0x10D]))
    ui.emu.midi_in(bytes([0x80, 45, 0, 57, 0])); ui.ticks(1200)
    print(f"{title}: {'the same voice' if si == lv0 else 'another voice'}; pitch {[round(x[0], 1) for x in o]}; ENV2 {[x[1] for x in o]}")
for i, v in ((0x48, 1), (0x70, 0), (0x6E, 40)): mu.mem_write(seg * 16 + i, bytes([v]))
print("mono legato on, the program's portamento OFF, rate 40")
play("CC 65 off, separate   ", False); cc(65, 127); play("CC 65 on,  overlapping", True); cc(65, 127, 5); cc(65, 0); play("CC 65 off, overlapping", True); play("CC 65 off, separate   ", False)
print("header 1-50h:", prog[:0x60].hex())
