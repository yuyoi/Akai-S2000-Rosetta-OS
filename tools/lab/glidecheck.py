"""Turning WET and TIME while a chord is held: how far does a voice's send level, or a moving tap, go at once? In the emulator.
  py -3 -I tools/lab/glidecheck.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
cc = lambda c, v: ui.emu.midi_in(bytes([0xB0, c, v]))
def turn(c, vals, gap, tail=2300):
    """the knob through vals, one every gap ticks -> {voice: send levels}, {tap: delays}"""
    global log
    ui.emu.midi_in(bytes([0x90, 48, 110, 55, 110, 60, 110, 64, 110])); ui.ticks(60); log = []; t0 = ui.emu.nblocks
    for k, v in enumerate(vals):
        if k % 4 == 0: ui.emu.midi_in(bytes([0x90, 48, 110, 55, 110, 60, 110, 64, 110]))    # (a pluck dies away)
        cc(c, v); ui.ticks(gap)
    ui.ticks(tail); per = (ui.emu.nblocks - t0) / (len(vals) * gap + tail); lg, log = log, None; sel = None; snd, reg, last, tap = {}, {}, None, {}
    for t, p, v in lg:
        if p == 0x80: sel = v
        elif sel is None: continue
        elif p == 0x84 and sel >> 8 != 0x0A and v & 15 == 15 and v != 0xFFFF and (v >> 8 > 127 or v >> 8 == 0): snd.setdefault(sel & 255, []).append((t, (256 - (v >> 8)) & 255))
        elif sel >> 8 == 0x0A and sel & 255:
            f = sel & 255
            if p == 0x84: reg[f] = (2 - v) & 0xFFFF
            elif p == 0x82:
                if last and last[0] != f and last[2] == v & 3 and abs(reg.get(f, 0) - reg.get(last[0], 9)) == 1:
                    a, b = s16(last[1] & 0xFFFC), s16(v & 0xFFFC)
                    if a + b: tap.setdefault(min(last[0], f), []).append((reg[last[0]] * a + reg[f] * b) / (a + b))
                    last = None
                else: last = (f, v, v & 3)
    # a level change counts only inside a sounding voice (the OS writes it every ~30 ticks), not from one note to the next
    jump = max([abs(b[1] - a[1]) for x in snd.values() for a, b in zip(x, x[1:]) if b[0] - a[0] < 45 * per] or [0])
    return jump, sorted({x[-1][1] for x in snd.values()}), tap
big = lambda d: max([float(abs(np.diff(x)).max()) for x in d.values() if len(x) > 1] or [0.])
while "JUNO" not in ui.screen(): ui.press((3, 0))
ui.emu.midi_in(bytes([0x90, 48, 110, 55, 110, 60, 110, 64, 110])); ui.ticks(400); print(ui.screen())
for nm, c, vals in (("WET down, slow", 103, range(127, -1, -4)), ("WET up, slow", 103, range(0, 128, 4)), ("WET in one go", 103, (0,)), ("WET back in one go", 103, (127,)),
                    ("TIME up", 104, range(64, 128, 4)), ("TIME down", 104, range(127, 20, -4)), ("TIME back in one go", 104, (64,))):
    j, e, t = turn(c, vals, 60); print(f"{nm:20} send level: biggest step {j:5.0f} of 128, ends {e} | tap: biggest step {big(t):6.2f} samples |", ui.screen()[:16])
