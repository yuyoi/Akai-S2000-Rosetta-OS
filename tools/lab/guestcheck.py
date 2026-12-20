"""A guest effect (0.47): written into its slot over SysEx as the panel does it, then picked: are its taps the same as the built-in one's? Emulator.
  py -3 -I tools/lab/guestcheck.py build/X.img"""
import os, sys, re
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); src = open(P).read(); __file__ = P
exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
REG = {}; sel = None; log = []
def run(ticks):
    global log, sel
    ui.ticks(ticks)
    for t, p, v in log:
        if p == 0x80: sel = v & 0xFF if v >> 8 == 0x0A and v & 0xFF else None
        elif sel and p in (0x82, 0x84): REG[sel, p] = v
    log = []; return tuple(sorted((REG[f, 0x82], (2 - REG.get((f, 0x84), 0)) & 0xFFFF) for f, p in list(REG) if p == 0x82 and REG[f, p] >> 2))
rd = lambda a, n: bytes(mu.mem_read(a, n)); w = lambda a: int.from_bytes(rd(a, 2), "little"); at = 0x40000 + w(0x4004B); ng, ln = rd(0x4004D, 2); N = rd(0x40000 + w(0x40015), 1) and None
hx = 0x3EA00 + w(0x3EA00 + int(re.search(r"LO_fxhdr\s+equ\s+(\S+)", open(os.path.join(os.path.dirname(P), "..", "..", "build", "lo_syms.inc")).read())[1], 0)); N = rd(hx + 6, 1)[0]; ptr = 0x3EA00 + w(hx)
print("guests", ng, "of", ln, "B at", hex(at), "| effects", N); bad = 0
def poke(a, d):
    for i in range(0, len(d), 64):
        p = d[i:i + 64]; nib = lambda v, n: [(v >> 4 * (n - 1 - k)) & 15 for k in range(n)]
        ui.emu.midi_in(bytes([0xF0, 0x7D, 0x53, 3] + nib(0x4000, 4) + nib(a - 0x40000 + i, 4) + nib(len(p), 2) + [x for b in p for x in nib(b, 2)] + [0xF7])); run(120)
cc = lambda n: ui.emu.midi_in(bytes([0xB0, 102, -(-n * 128 // N)]))
for k, n in enumerate((22, 1, 4, 24)):                                        # CHORD, ROOM, ECHO, GATED as guests, the two slots in turn
    s = k % ng; r = at + 5 * ng + s * ln; a = 0x3EA00 + w(ptr + 2 * n); cnt = rd(a + 9, 1)[0]; rec = rd(a, 11 + 5 * cnt)
    cc(n); want = run(1500); poke(r + 9, b"\0\0"); poke(r + 11, rec[11:]); poke(r, b"GUESTY%d " % s + rec[8:9]); poke(r + 9, rec[9:11]); poke(at + 5 * s, b"GSTY%d" % s)
    cc(N - ng + s); got = run(1500); ok = got == want and len(got) == cnt; bad += not ok; print(f"effect {n} in slot {s + 1}: {len(got)} taps", "same as the built-in one" if ok else f"WRONG {want[:3]} {got[:3]}", ui.screen())
cc(N - 1); run(600); cc(0); run(600); print("ALL OK" if not bad else f"WRONG {bad}", ui.screen())
