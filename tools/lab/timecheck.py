"""Turning TIME / FEEDBACK on every effect, in the emulator: how loud does a tap jump, and where do they all end up?
  py -3 -I tools/lab/timecheck.py build/X.img OUT.json      then compare two builds: timecheck.py A.json B.json"""
import json, os, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
if sys.argv[1].endswith(".json"):
    a, b = (json.load(open(p)) for p in sys.argv[1:3]); bad = 0
    for nm in a:
        for step in a[nm]:
            x, y = a[nm][step], b.get(nm, {}).get(step)
            if y is not None and sorted(x.values()) == sorted(y.values()): continue      # (0.40: a tap and its spare change jobs, so the numbers differ)
            d = [k for k in x if x[k] != (y or {}).get(k)]
            if y is None or d or len(x) != len(y): bad += 1; print("DIFFERENT", nm, step, [(k, x[k], (y or {}).get(k)) for k in d[:4]])
    print("effects", len(a), "| different ends:", bad); sys.exit(bool(bad))
import s2k_emu as E, s2k_ui as U
img = sys.argv[1]; os.environ["S2K_DISK"] = img
_b, _o, ui, log = E.S2K._block, E.S2K._out, None, None
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
def out(self, uc, port, size, value, ud):
    if log is not None and port in (0x80, 0x82, 0x84): log.append((self.nblocks, port, value))
    return _o(self, uc, port, size, value, ud)
E.S2K._block, E.S2K._out = block, out
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300); s16 = lambda v: v - 65536 if v & 0x8000 else v
tap = {}; sel = None; log = []
def play():
    """the chip's side of what was written since last time: (biggest delay change x gain, biggest gain step, last tick something moved)"""
    global sel, log
    jump = vol = 0; n, last = 0, 0; t0 = log[0][0] if log else 0
    for t, p, v in log:
        if p == 0x80: sel = v & 0xFF if v >> 8 == 0x0A else None; continue
        if sel is None or not 1 <= sel <= 31: continue
        g, d = tap.get(sel, (0, 0))
        if p == 0x84:
            nd = (2 - v) & 0xFFFF
            if nd != d and g >> 2: jump = max(jump, abs(s16(g & 0xFFFC)) / 32768 * min(abs(nd - d), 100))
            if nd != d: last = t
            tap[sel] = (g, nd)
        elif p == 0x82:
            vol = max(vol, abs(s16(v & 0xFFFC) - s16(g & 0xFFFC)) / 32768); last = t if v != g else last; tap[sel] = (v, d)
    log = []; return jump, vol, (last - t0)
t0 = ui.emu.nblocks; ui.ticks(50); per = (ui.emu.nblocks - t0) / 50; play()
def cc(n, v): ui.emu.midi_in(bytes([0xB0, n, v]))
ends, done = {}, set()
for _ in range(40):
    ui.press((3, 0)); nm = ui.screen()[2:10].strip()
    if nm in done: break
    done.add(nm); ui.ticks(150); play(); e = ends[nm] = {}
    mods = mu.mem_read(0x3EA00 + int(next(l.split()[2] for l in open(os.path.join(os.path.dirname(img), "lo_syms%s.inc" % ("_036C" if "036C" in img else ""))) if "LO_nmods " in l), 16), 1)[0]
    for what, n, v in (("TIME a bit", 104, 60), ("TIME short", 104, 5), ("TIME long", 104, 120), ("FB half", 105, 40), ("FB 0", 105, 0)):
        cc(n, v); ui.ticks(40); r = [play()]
        ui.ticks(1500 if mods else 4100); r.append(play())
        # a moving pair has no fixed place: only its still taps are compared
        if not mods: e[what] = {str(k): list(x) for k, x in sorted(tap.items()) if x[0] >> 2}
        if tap and what != "FB 0": print(f"{nm:9} {what:11} loudest jump {max(r[0][0], r[1][0]):7.3f}   biggest volume step {max(r[0][1], r[1][1]):.3f}   settled in {r[0][2] / per if r[1][2] == 0 else -1:5.1f} ticks")
json.dump(ends, open(sys.argv[2], "w")); print("alive:", ui.screen())
