"""TIME dragged on the effects with still taps: is there always a tap sounding? Per output / feedback: the sum of the gains while the knob turns. Emulator.
  py -3 -I tools/lab/timeturn.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
REG, WR = {}, []
def chip(lg):
    sel = None
    for t, p, v in lg:
        if p == 0x80: sel = v & 0xFF if v >> 8 == 0x0A and v & 0xFF else None
        elif sel and p == 0x84: 
            if REG.get((sel, 4)) != v: WR.append((t, sel, "len", abs(s16(REG.get((sel, 2), 0) & 0xFFFC)), (s16(REG.get((sel, 4), v)) - s16(v)))); REG[sel, 4] = v
        elif sel and p == 0x82: REG[sel, 2] = v; WR.append((t, sel, "vol", v, 0))
def sums():
    o = {0: 0, 1: 0, 2: 0, 3: 0}
    for (f, w), v in REG.items():
        if w == 2: o[v & 3] += abs(s16(v & 0xFFFC))
    return o
def run(n, k=1):
    global log
    r = []
    for _ in range(n): log = []; ui.ticks(k); lg, log = log, None; chip(lg); r.append(sums())
    return r
log = []; seen = []; bad = 0
while True:
    ui.press((3, 0)); nm = ui.screen()[2:10].strip()
    if nm in seen: break
    seen.append(nm); ui.emu.midi_in(bytes([0xB0, 104, 64])); ui.ticks(500); lg, log = log, None; chip(lg)
    b = run(3, 20)[-1]; WR.clear(); r = []; v = 64
    for k in range(40): v += 1 if k < 20 else -1; ui.emu.midi_in(bytes([0xB0, 104, v])); r += run(12, 4)
    e = run(60, 40)[-1]; r += run(5, 4); lo = {q: min(x[q] for x in r) / b[q] for q in b if b[q]}; hi = {q: max(x[q] for x in r) / b[q] for q in b if b[q]}
    jump = [(g, d) for t, f, w, g, d in WR if w == "len" and g > 400 and abs(d) > 4]; same = all(abs(e[q] - b[q]) < 60 for q in b); bad += not same or len(jump) > 0
    print(f"{nm:9} sound kept while TIME turns: {min(lo.values(), default=1) * 100:4.0f} % at the lowest, {max(hi.values(), default=1) * 100:4.0f} % at the highest | a sounding tap jumped {len(jump)} times | ends as it began: {same}"); log = []
print("bad:", bad, "alive:", ui.screen())
