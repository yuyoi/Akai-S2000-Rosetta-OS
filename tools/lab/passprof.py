"""Where does one pass of the OS's wait loop go? Instructions per routine, in the emulator, idle and with an effect + held notes.
  py -3 -I tools/lab/passprof.py build/X.img [notes]"""
import bisect, os, re, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
import s2k_emu as E, s2k_ui as U
from unicorn import UC_HOOK_CODE
img = sys.argv[1]; B = os.path.dirname(img); os.environ["S2K_DISK"] = img
_b, ui = E.S2K._block, None
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
E.S2K._block = block
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300)
syms = []
for f, base in (("rosetta_menu.map", 0x3EA00), ("rosetta_hi.map", 0x40000)):
    for m in re.finditer(r"^\s*([0-9A-F]+)\s+[0-9A-F]+\s+([A-Za-z_]\w*)\s*$", open(os.path.join(B, f)).read(), re.M):
        if int(m[1], 16) < 0x3800: syms.append((base + int(m[1], 16), m[2]))
syms.sort(); at = [s[0] for s in syms]
def name(a):
    if a >= 0x3EA00 and a < 0x43800: i = bisect.bisect_right(at, a) - 1; return ("menu " if a < 0x40000 else "hi ") + syms[i][1]
    if 0x3E480 <= a < 0x3E800: return "panel"
    if 0x3E020 <= a < 0x3E200: return "loader"
    return f"stock {a >> 8:03x}xx"
def prof(tag):
    c, passes = {}, [0]
    def h(uc, a, s, u):
        c[a] = c.get(a, 0) + 1
        if a == 0xFE4A: passes[0] += 1
    k = mu.hook_add(UC_HOOK_CODE, h); mu.ctl_flush_tb(); ui.ticks(60); mu.hook_del(k)
    g = {}
    for a, n in c.items(): g[name(a)] = g.get(name(a), 0) + n
    n = max(passes[0], 1); print(f"== {tag}: {passes[0]} passes, {sum(c.values()) / n:.0f} instructions a pass")
    for k_, v in sorted(g.items(), key=lambda x: -x[1])[:16]: print(f"   {v / n:7.1f}  {k_}")
prof("idle")
if "notes" in sys.argv:
    for _ in range(9):
        ui.press((3, 0))
        if "CHORUS" in ui.screen(): break
    ui.emu.midi_in(bytes([0x90, 48, 100, 55, 100, 60, 100])); ui.ticks(60); prof("CHORUS + 3 notes")
