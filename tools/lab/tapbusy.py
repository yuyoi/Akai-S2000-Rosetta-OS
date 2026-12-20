"""The moving effects while the OS is busy (chords, controllers, the wheel): how far does a tap jump at once? In the emulator.
  py -3 -I tools/lab/tapbusy.py build/X.img"""
import os, sys
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
def busy(w):
    global log
    log = []; t0 = ui.emu.nblocks; sel, reg, last, out_ = None, {}, None, []
    for k in range(24):
        n = [36 + (k * 5 + j * 4) % 48 for j in range(8)]
        ui.emu.midi_in(bytes(b for x in n for b in (0x90, x, 120))); ui.ticks(9); ui.emu.midi_in(bytes([0xE0, 0, 64 + k, 0xB0, 1, k])); ui.ticks(6)
        if k % 6 == 5 and w: mu.mem_write(0x73A5, bytes([1 if k % 12 == 5 else 255]))
        ui.emu.midi_in(bytes(b for x in n for b in (0x80, x, 0))); ui.ticks(9)
    lg, log = log, None; per = (ui.emu.nblocks - t0) / (24 * 24); w_ = {}
    for t, p, v in lg:
        if p == 0x80: sel = v & 0xFF if v >> 8 == 0x0A and v & 0xFF else None
        elif sel is None: continue
        elif p == 0x84: reg[sel] = (2 - v) & 0xFFFF
        elif p == 0x82:
            if last and last[0] != sel and last[2] == v & 3 and abs(reg.get(sel, 0) - reg.get(last[0], 9)) == 1:
                a, b = s16(last[1] & 0xFFFC), s16(v & 0xFFFC)
                if a + b: w_.setdefault(min(last[0], sel), []).append((t / per, (reg[last[0]] * a + reg[sel] * b) / (a + b)))
                last = None
            else: last = (sel, v, v & 3)
    r = [(abs(np.diff([x[1] for x in q])).max(), np.diff([x[0] for x in q]).max(), np.mean(np.diff([x[0] for x in q]) > 1.6)) for q in w_.values() if len(q) > 9]
    return max(x[0] for x in r), max(x[1] for x in r), max(x[2] for x in r)
for want in ("CHORUS", "FLANGER", "JUNO", "TAPE"):
    while want not in ui.screen(): ui.press((3, 0))
    ui.ticks(200); calm = max(abs(np.diff([x[2] for x in look(300) if x[1] == 1]))); a, b = busy(0), None
    print(f"{want:8} calm {calm:5.2f} samples | notes: {a[0]:6.2f} at once, longest gap {a[1]:5.1f} ticks, {a[2] * 100:4.1f} % late")
a = busy(1); print(f"TAPE + notes + wheel: {a[0]:.2f} at once, longest gap {a[1]:.1f} ticks", ui.screen())
