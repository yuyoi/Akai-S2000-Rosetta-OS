"""Every moving effect in the emulator: is the delay the chip gets (length + the pair's gains) a smooth sine?
  py -3 -I tools/lab/tapcheck.py build/X.img"""
import os, re, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
import s2k_emu as E, s2k_ui as U
import numpy as np
img = sys.argv[1]; os.environ["S2K_DISK"] = img
_b, _o, ui, log = E.S2K._block, E.S2K._out, None, None
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
def out(self, uc, port, size, value, ud):
    if log is not None and 0x80 <= port <= 0x84: log.append((self.nblocks, port, value))
    return _o(self, uc, port, size, value, ud)
E.S2K._block, E.S2K._out = block, out
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300)
s16 = lambda v: v - 65536 if v & 0x8000 else v
def look(ticks=700):
    global log
    log = []; t0 = ui.emu.nblocks; ui.ticks(ticks); lg, log = log, None
    per = (ui.emu.nblocks - t0) / ticks
    sel, reg, wr = None, {}, []                       # the gain writes, in pairs
    last = None
    for t, p, v in lg:
        if p == 0x80: sel = v & 0xFF if v >> 8 == 0x0A and v & 0xFF else None
        elif sel is None: continue
        elif p == 0x84: reg[sel] = (2 - v) & 0xFFFF
        elif p == 0x82:
            if last and last[0] != sel and last[2] == v & 3 and abs(reg.get(sel, 0) - reg.get(last[0], 9)) == 1:
                a, b = s16(last[1] & 0xFFFC), s16(v & 0xFFFC)
                wr.append((t / per, min(last[0], sel), (reg[last[0]] * a + reg[sel] * b) / (a + b), a + b)); last = None
            else: last = (sel, v, v & 3)
    return wr
if "live" in sys.argv:                                # the same code sent into a running 0.36C (taplive.py)
    import taplive
    class Mem:
        peek = lambda s_, seg, o, n: bytes(mu.mem_read(seg * 16 + o, n))
        def poke(s_, seg, o, d): mu.mem_write(seg * 16 + o, bytes(d)); mu.ctl_flush_tb()
    while "CHORUS" not in ui.screen(): ui.press((3, 0))
    m = Mem(); tap = lambda n: (lambda q: f"{len(q)} moves, biggest step {max(abs(np.diff([x[2] for x in q if x[1] == 1]))):.3f}")(look(200))
    print("old", tap(0)); taplive.new(m); print("new", tap(0)); taplive.old(m); print("old again", tap(0)); taplive.new(m); print("new again", tap(0))
done = set()
for _ in range(40):
    ui.press((3, 0)); nm = ui.screen()[2:10].strip()
    if nm in done: break
    done.add(nm)
    if "REV" in nm: continue
    w = look()
    if not w: continue
    for tap in sorted({x[1] for x in w}):
        q = [x for x in w if x[1] == tap]; t = np.array([x[0] for x in q]); d = np.array([x[2] for x in q]); g = np.array([x[3] for x in q])
        # best sine through it (the rate is searched)
        best = None
        for f in np.linspace(.1, 4, 1561):
            A = np.c_[np.ones_like(t), np.sin(2 * np.pi * f * t * .000511), np.cos(2 * np.pi * f * t * .000511)]; c, *_ = np.linalg.lstsq(A, d, rcond=None); e = d - A @ c
            if best is None or e.std() < best[0]: best = (e.std(), f, np.hypot(*c[1:]), abs(e).max())
        print(f"{nm:9} tap {tap:2}: every {np.diff(t).mean():4.2f} ticks (longest {np.diff(t).max():4.1f}), biggest step {abs(np.diff(d)).max():5.3f} samples, off the sine {best[3]:5.3f} at most, {best[1]:.2f} Hz, depth {best[2]:5.1f}, gain sum {g.min()}..{g.max()}")
print("alive:", ui.screen())
