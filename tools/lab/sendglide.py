"""The voices' send level (12 bits, reg 7 word 1) while WET moves and effects go on and off, a chord held: how far does it go at once, in 1/128? Emulator (it answers
reads of reg 7 with what was written, as the chip does).   py -3 -I tools/lab/sendglide.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
CH = {"sel": 0}; hist = {}; tick0 = ui.emu.nblocks; ui.ticks(100); PER = (ui.emu.nblocks - tick0) / 100; _in, _out = E.S2K._in, E.S2K._out
def o2(self, uc, port, size, value, ud):
    if port == 0x80: CH["sel"] = value
    elif port == 0x84 and CH["sel"] >> 8 == 7: v = CH["sel"] & 255; CH[v] = value; hist.setdefault(v, []).append((self.nblocks / PER, value))
    return _out(self, uc, port, size, value, ud)
def i2(self, uc, port, size, ud):
    if port == 0x84 and CH["sel"] >> 8 == 7: return CH.get(CH["sel"] & 255, 0)
    return _in(self, uc, port, size, ud)
E.S2K._out, E.S2K._in = o2, i2
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")); import fxbank; NFX = len(fxbank.bank()) + fxbank.NGUEST   # (the build in tools/)
ui.ticks(300); pick = lambda n: -(-n * 128 // NFX); cc = lambda c, v: ui.emu.midi_in(bytes([0xB0, c, v]))
lev = lambda w: -(s16(w) >> 4) / 16 if w & 15 == 15 else 0.        # not to the delay line = nothing sent
def test(nm, moves, gap=60, tail=2500):
    ui.emu.midi_in(bytes([0x90, 48, 110, 55, 110, 60, 110, 64, 110])); ui.ticks(80); on = {v: x[-1][1] for v, x in hist.items()}; hist.clear(); n = ui.emu.nblocks
    for c, v in moves: cc(c, v); ui.ticks(gap)
    ui.ticks(tail); big, gaps, ends = 0, [], set()
    for v, x in hist.items():
        x = [(0, on.get(v, 0))] + x; d = [(abs(lev(b) - lev(a)), t - t0) for (t0, a), (t, b) in zip(x, x[1:]) if a != b]
        if len(d) > 3 or len(moves) < 9: big = max([big] + [q for q, _ in d]); gaps += [g for q, g in d[1:] if q]; ends.add(lev(x[-1][1]))
    print(f"{nm:26} biggest step {big:7.3f} of 128 | a new level every {np.median(gaps) if gaps else 0:5.1f} ticks | ends {sorted(ends)} |", ui.screen()[:17], flush=True); return big
ui.emu.midi_in(bytes([0xC0, 7])); cc(102, 0); ui.ticks(1500)
test("OFF -> ECHO", [(102, pick(4))]); test("WET slowly down", [(103, v) for v in range(127, 60, -1)]); test("WET fast up", [(103, v) for v in range(60, 128, 8)], 20)
test("ECHO -> JUNO", [(102, pick(8))]); test("JUNO -> OFF", [(102, 0)]); test("OFF -> JUNO -> OFF, quick", [(102, pick(8)), (102, 0)], 120); test("OFF -> REVERSE", [(102, pick(20))]); test("REVERSE -> OFF", [(102, 0)])
cc(106, 127); ui.ticks(50); print("alive:", ui.screen())
