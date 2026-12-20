"""Going through all the effects, in the emulator: how loud is what gets cut off, and is each effect set up as before?
  py -3 -I tools/lab/typecheck.py build/X.img OUT.json      then compare: timecheck.py A.json B.json"""
import os, sys
H = os.path.dirname(os.path.abspath(__file__)); src = open(os.path.join(H, "timecheck.py")).read()
__file__ = os.path.join(H, "timecheck.py"); exec(compile(src[:src.index("def cc(")], __file__, "exec"))
def cuts():
    """the loudest tap that fx_apply silenced at once (gain 0, then delay 2)"""
    global log
    g, was, s, worst = {k: v[0] for k, v in tap.items()}, {}, None, 0
    for t, p, v in log:
        if p == 0x80: s = v & 0xFF if v >> 8 == 0x0A else None
        elif s is not None and 1 <= s <= 31:
            if p == 0x82: was[s] = g.get(s, 0); g[s] = v
            if p == 0x84 and (2 - v) & 0xFFFF == 2: worst = max(worst, abs(s16(was.get(s, 0) & 0xFFFC)) / 32768)
    return worst
name = lambda: ui.screen()[2:10].strip()
ends, prev, n = {}, None, 0
for rnd in range(2):                                  # once slowly, once as fast as the keys go
    for _ in range(26):
        old = name(); ui.press((3, 0))
        if rnd == 0: ui.ticks(150)
        else: ui.ticks(3)
        nm = name(); c = cuts(); play(); n += 1
        if rnd == 0:
            mods = any(0 < x[0] & 0xFFFC for x in tap.values()); still = {k: list(x) for k, x in sorted(tap.items()) if x[0] >> 2}
            ui.ticks(40); play(); later = {k: list(x) for k, x in sorted(tap.items()) if x[0] >> 2}
            ends.setdefault(nm, {})["start"] = {str(k): x for k, x in later.items() if still.get(k) == x}
            if c > .002: print(f"{old:9} -> {nm:9} cut off at volume {c:.3f}")
ui.ticks(300); play(); nm = name(); later = {str(k): list(x) for k, x in sorted(tap.items()) if x[0] >> 2}
print("after the fast round:", nm, "as it should be:", set(ends[nm]["start"].items() if 0 else map(str, ends[nm]["start"].items())) <= set(map(str, later.items())) , len(later), "taps")
json.dump(ends, open(sys.argv[2], "w")); print("switches", n, "| alive:", ui.screen())
