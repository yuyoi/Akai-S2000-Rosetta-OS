"""Effect type, TIME and FEEDBACK by MIDI CC in one burst, and one by one: the same end? Also with WILD.
  py -3 -I tools/lab/burstcheck.py build/X.img"""
import os, sys
H = os.path.dirname(os.path.abspath(__file__)); src = open(os.path.join(H, "timecheck.py")).read()
__file__ = os.path.join(H, "timecheck.py"); exec(compile(src[:src.index("ends, done")], __file__, "exec"))
now = lambda: {k: x for k, x in sorted(tap.items()) if x[0] >> 2}
cc(102, 127); ui.ticks(200); top = ui.screen(); names, bad = {}, 0
for wild in (0, 127):
    cc(106, wild); ui.ticks(60)
    for t in range(0, 120, 9):
        ends = []
        for gap in (80, 0):
            cc(102, 0); ui.ticks(200); cc(102, 12); ui.ticks(200)               # from silence, then from another effect
            for n, v in ((102, t), (104, 30), (103, 90)):                      # (105 = FB: depends on the map, kept out)
                cc(n, v); ui.ticks(gap) if gap else None
            ui.ticks(4000); play(); ends.append({k: x[1] for k, x in now().items()})
        mods = mu.mem_read(0x3EA00 + int(next(l.split()[2] for l in open(os.path.join(os.path.dirname(img), "lo_syms.inc")) if "LO_nmods " in l), 16), 1)[0]
        still = lambda e: sorted(d for f, d in e.items() if f >= 12 or not mods)      # (0.41: a still tap and its partner change jobs; a moving pair has no fixed place)
        same = still(ends[0]) == still(ends[1]); bad += not same
        print("wild" if wild else "    ", t, "moving" if mods else "still ", len(ends[0]), "taps", "ok" if same else f"DIFFERENT {ends}")
print("bad:", bad, "| alive:", ui.screen())
