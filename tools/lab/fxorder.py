"""Every effect after every kind of other effect: do its taps end up the same whatever was on before, also after TIME was turned? Emulator.
  py -3 -I tools/lab/fxorder.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
N = 30; REG = {}; sel = None; log = []
def go(n, ticks):
    """CC 102 -> effect n"""
    global log, sel
    for c, v in n: ui.emu.midi_in(bytes([0xB0, c, v]))
    ui.ticks(ticks)
    for t, p, v in log:
        if p == 0x80: sel = v & 0xFF if v >> 8 == 0x0A and v & 0xFF else None
        elif sel and p in (0x82, 0x84): REG[sel, p] = v
    log = []; return tuple(sorted((REG[f, 0x82], (2 - REG.get((f, 0x84), 0)) & 0xFFFF) for f, p in list(REG) if p == 0x82 and REG[f, p] >> 2))
pick = lambda n: (102, -(-n * 128 // N)); names = {}; bad = 0
still = [1, 2, 3, 4, 5, 10, 11, 21, 22, 24, 25, 26]                                         # the ones with still taps only; before them: a reverb, an echo, a moving one, a combo
for n in still:
    ends = {}
    for before in (q for q in (0, 2, 4, 8, 13, 11, 5) if q != n):       # (picking the one that is on changes nothing)
        go([pick(before)], 700); go([(104, 90)], 3000); a = go([pick(n)], 900); b = go([(104, 100)], 5000); ends.setdefault((a, b), []).append(before)
    nm = ui.screen()[2:10]; bad += len(ends) > 1; print(f"effect {n:2}: {len(next(iter(ends))[0])} taps,", "the same whatever was on before" if len(ends) == 1 else f"DIFFERENT after {sorted(ends.values(), key=len)[:-1]}")
print("ALL OK" if not bad else f"WRONG: {bad}", ui.screen())
