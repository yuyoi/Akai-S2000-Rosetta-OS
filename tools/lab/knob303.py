"""The 303 knobs on sounding notes (src/rosetta_303.asm), in the emulator: what the voice's filter does while each one is turned.
  py -3 -I tools/lab/knob303.py build/X.img [OLD.img]      (OLD: the same notes with the knobs untouched must give the same filter)"""
import os, sys, subprocess, json
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); me = os.path.abspath(__file__); src = open(P).read(); args = sys.argv[1:]; __file__ = P; sys.argv = ["x", args[0]]
sys.path[:0] = [os.path.dirname(P), os.path.dirname(os.path.dirname(P))]; import livechip
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_SI
livechip.ON = True; V = {}; mu.hook_add(UC_HOOK_CODE, lambda uc, a, s, u: V.__setitem__(uc.reg_read(UC_X86_REG_SI), ui.emu.nblocks), None, 0x23450 + 0x59CD, 0x23450 + 0x59CD); mu.ctl_flush_tb()
cc = lambda c, v, ch=0: (ui.emu.midi_in(bytes([0xB0 | ch, c, v])), ui.ticks(8))
def st():
    """the newest sounding voice: cutoff now (log), resonance asked of the chip, ENV2 level, its stage"""
    si = max(V, key=V.get); q = bytes(mu.mem_read(0x2D950 + si, 0x1BC)); W = lambda o: int.from_bytes(q[o:o + 2], "little"); return W(0x11C), RES.get(W(0) & 0 or q[0x1BB] & 0, LAST[0]), W(0x138), q[0x10D]
LAST, RES = [0], {}
def regs(ticks):
    """-> the reg 6 targets written meanwhile (word 1: cutoff | resonance)"""
    global log
    log = []; ui.ticks(ticks); lg, log = log, None; sel, o = None, []
    for t, p, v in lg:
        if p == 0x80: sel = v
        elif p == 0x84 and sel is not None and sel >> 8 == 6: o.append(v)
    if o: LAST[0] = o[-1] & 15
    return o
def note(k, v=100): V.clear(); ui.emu.midi_in(bytes([0x90, k, v]))
def off(k): ui.emu.midi_in(bytes([0x80, k, 0])); ui.ticks(1500)
def pick(p): ui.emu.midi_in(bytes([0xC0, p])); ui.ticks(500); return ui.screen()[1:17].strip()
if "base" in args:                                                              # the filter of plain notes, for the comparison
    o = {}
    for p in range(0, 9, 2):
        nm = pick(p); note(45); r = regs(900); q = st(); off(45); o[nm] = [sorted(set(x & 0xFFF0 for x in r))[-1], sorted(set(x & 0xFFF0 for x in r))[0], r[-1] & 15 if r else None, q[2] >> 8, q[3]]
    print(json.dumps(o)); sys.exit()
bad = []; ok = lambda c, w: (print(("ok   " if c else "WRONG"), w), None if c else bad.append(w))
for p in (0, 3, 5) if "all" in args else (0,):
    nm = pick(p); print("==", nm); note(45); regs(700); c0, r0 = st()[:2]
    row = []
    for v in (64, 48, 32, 0, 96, 127, 64): cc(74, v); regs(150); row.append(st()[0])
    print("  CUTOFF 64 48 32 0 96 127 64 ->", row); ok(abs(row[0] - c0) < 40 and row[3] <= row[2] <= row[1] <= row[0] <= row[4] <= row[5] and row[3] <= max(16, c0 - 1900) and abs(row[6] - c0) < 60, "cutoff moves a sounding note, 64 = the program's")
    row = []
    for v in (64, 0, 80, 96, 127, 64): cc(71, v); regs(150); row.append(LAST[0])
    print("  RESONANCE 64 0 80 96 127 64 ->", row); ok(row[0] == row[5] == r0 and row[1] <= row[0] <= row[2] <= row[3] <= row[4] == 15, "resonance")
    cc(74, 0, 5); cc(71, 127, 5); cc(12, 127, 5); cc(75, 0, 5); regs(150); ok(abs(st()[0] - c0) < 60 and LAST[0] == r0, "knobs on channel 6 leave channel 1 alone"); cc(121, 0, 5); off(45)
    cc(74, 20); times = []
    for v in (0, 32, 96):
        cc(75, v); cc(12, 127); note(45); curve = []
        for k in range(90): regs(60); curve.append((st()[0], st()[2])); 
        t = next((k for k, x in enumerate(curve) if x[1] < 0x200), None); times.append(t); print(f"  DECAY {v:3}, ENV MOD 127: cutoff {[x[0] for x in curve[::7]]}, ENV2 at 0 after {(t or 99) * 60 / 1953:.2f} s"); off(45)
    ok(times[0] is not None and times[1] is not None and times[0] < times[1] and (times[2] is None or times[2] > times[1]), "decay: longer with the knob up")
    cc(12, 0); cc(75, 40); note(45); regs(60); a = st()[0]; regs(600); b = st()[0]; ok(abs(a - b) < 60, f"ENV MOD 0 = no filter movement ({a} -> {b})"); off(45)
    cc(121, 0); note(45); regs(700); ok(abs(st()[0] - c0) < 60, "CC 121 puts all four back"); off(45)
cc(74, 0); cc(71, 127); cc(12, 127); cc(75, 10)
for k in range(8): note(36 + 3 * k, 127); regs(30)
for k in range(8): off(36 + 3 * k)
cc(121, 0); print("alive:", ui.screen())
if len(args) > 1:
    a, b = (json.loads(subprocess.run([sys.executable, "-I", me, x, "base"], capture_output=True, text=True).stdout.strip().splitlines()[-1]) for x in args[:2]); d = [k for k in b if a.get(k) != b[k]]
    print(*(f"  {k}: new {a[k]} old {b[k]}" for k in d), sep="\n"); ok(not d, f"knobs untouched: {len(b)} programs, the same filter as in {os.path.basename(args[1])}")
print("WRONG:" if bad else "ALL OK", bad or "")
