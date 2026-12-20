"""synclive.py in the emulator: same taps, gains back to back, nothing else touched, and clean after remove()."""
import os, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
import s2k_emu as E, s2k_ui as U, synclive as L
img = sys.argv[1]; os.environ["S2K_DISK"] = img
_b, ui = E.S2K._block, None
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
E.S2K._block = block
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
LO = 0x3EA00
class Mem:
    peek = lambda s, seg, o, n: bytes(mu.mem_read(seg * 16 + o, n))
    def poke(s, seg, o, d):
        mu.mem_write(seg * 16 + o, bytes(d)); mu.ctl_remove_cache(LO, LO + 0x1600); mu.ctl_remove_cache(0x43F00, 0x44000)      # or it goes on with the old code
m, at = Mem(), L.where(img)
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300)
for _ in range(9):
    ui.press((3, 0))
    if "CHORUS" in ui.screen(): break
print(ui.screen())
def look(tag):
    ui.emu.snd_log = []; ui.ticks(100); lg = [x[:2] for x in ui.emu.snd_log if x[0] in (0x80, 0x82, 0x84)]; ui.emu.snd_log = None
    looks = lg.count((0x80, 0x0A00)); lg = [x for x in lg if x != (0x80, 0x0A00)]; sel, g, seq = None, {}, []
    for p, w in lg:
        if p == 0x80: sel = w & 255
        else: g.setdefault((sel, p), []).append(w)
    print(f"{tag:8} taps {sorted({k[0] for k in g})} writes {len(lg)} clock looks {looks} tap 1 gains {min(g[1,0x82]):#x}..{max(g[1,0x82]):#x} delays {2+65536-max(g[1,0x84])}..{2+65536-min(g[1,0x84])}")
look("stock"); L.install(m, at); look("patched")
for k in (1, 8, 40): L.set_(m, k); look(f"step {k}")
L.remove(m, at); look("removed"); ui.press((1, 1)); print("still alive:", ui.screen())
