"""What one effect writes to the chip's taps while TIME and WET move, as a file: compare two builds.   py -3 -I tools/lab/samefx.py build/X.img EFFECT out.json"""
import os, sys, json
want, outf = sys.argv[2:4]
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
for _ in range(40):
    ui.press((3, 0))
    if ui.screen()[2:10].strip() == want: break
else: sys.exit("no " + want)
ui.ticks(600); log = []
for v in list(range(30, 110, 3)) + [20, 120, 64]: ui.emu.midi_in(bytes([0xB0, 104, v, 103, 127 - v])); ui.ticks(60)
ui.ticks(1500); lg, log = log, None; sel = None; o = {}
for t, p, v in lg:
    if p == 0x80: sel = v & 255 if v >> 8 == 10 and v & 255 else None
    elif sel and p in (0x82, 0x84): o.setdefault(f"{sel}/{p:x}", []).append(v)
json.dump(o, open(outf, "w")); print(want, {k: len(x) for k, x in o.items()})
