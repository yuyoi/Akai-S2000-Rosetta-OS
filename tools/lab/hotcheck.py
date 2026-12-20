"""tools/hotswap.py against the emulated S2000: swap NEW into a running OLD with an effect on, then compare with a cold start of NEW.
  py -3 -I tools/lab/hotcheck.py build/OLD build/NEW [effect steps]"""
import os, struct, sys
QUICK = "quick" in sys.argv; BROKEN = "broken" in sys.argv; P = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tapcheck.py"); old, new = sys.argv[1:3]; steps = int((sys.argv + [8])[3] if len(sys.argv) > 3 else 8)
src = open(P).read(); __file__ = P; sys.argv = ["x", old + ".img"]; exec(compile(src[:src.index('if "live" in sys.argv')], P, "exec"))
import hotswap as S, wifilab
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_AX, UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SP, UC_X86_REG_SS
sent = bytearray()
def put(uc, a, s, u): sent.append(uc.reg_read(UC_X86_REG_AX) >> 8 & 255); uc.mem_write(0x3B150, b"\0\0")
mu.hook_add(UC_HOOK_CODE, put, None, 0x23450 + 0xA6B, 0x23450 + 0xA6B); mu.ctl_flush_tb()
def fxpage(n=0):
    ui.stop_at = None; ctx, st, buf = mu.context_save(), bytes(mu.mem_read(0x200, 0x100)), bytes(mu.mem_read(0x81CA, 64)); mu.ctl_flush_tb()
    mu.mem_write(0x820C, bytes([0x12, 0x12, 4, n, 36, 0])); mu.mem_write(0x2F0, struct.pack("<HH", 0x0100, 0x9000))
    for r in (UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS): mu.reg_write(r, 0)
    import re; seg = int(re.search(r"PANEL_SEG = (0x[0-9A-F]+)", open("tools/mkbaby.py").read())[1], 16)
    mu.reg_write(UC_X86_REG_SP, 0x2F0); mu.reg_write(UC_X86_REG_CS, seg); mu.emu_start((seg << 4) + 9, 0x90100, count=20000)
    out = bytes(mu.mem_read(0x81CA, 36)); mu.mem_write(0x200, st); mu.mem_write(0x81CA, buf); mu.context_restore(ctx); mu.ctl_flush_tb(); return out
class Fake(wifilab.Wifi):
    def __enter__(self): return self
    def __exit__(self, *a): pass
    def waiting(self): ui.ticks(2); return len(sent)
    def send(self, d): mu.ctl_flush_tb(); ui.emu.midi_in(bytes(d)); ui.ticks(12); mu.ctl_flush_tb()
    def cmd(self, c, out=b"", tries=1): n = c[4]; b = bytes(sent[:n]); del sent[:n]; return b
class T:
    time = staticmethod(__import__("time").time)
    sleep = staticmethod(lambda s: ui.ticks(min(int(s * 1953), 2000)))
S.fxpage = lambda ip, n: fxpage(n)
S.Wifi, S.time = Fake, T; wifilab.time = type("W", (), dict(time=staticmethod(__import__("time").time), sleep=staticmethod(lambda s: ui.ticks(1))))
for _ in range(steps): ui.press((3, 0))
ui.emu.midi_in(bytes([0xB0, 103, 68, 0xB0, 104, 100, 0x90, 48, 110, 55, 110])); ui.ticks(300); print("before:", ui.screen())
if BROKEN:                                                                      # one wrong byte on the way: it must refuse and run on
    poke = Fake.poke
    Fake.poke = lambda l, seg, off, d: poke(l, seg, off, bytes([d[0] ^ 4]) + bytes(d[1:]) if seg == S.STG and off == 64 * 200 else d)
sys.argv = ["hotswap", "emulator", old, new] + (["quick"] if QUICK else [])
try: S.main()
except SystemExit as e: print("refused:", e, "| still 0x%04x" % Fake("").ping()); ui.press((3, 0)); print(ui.screen()); sys.exit()
for k in range(6): print("after: ", ui.screen()); ui.ticks(600)
live = bytes(mu.mem_read(0, 0x44000)); q = look(300); print("moving taps after:", {t: round(float(max(abs(np.diff([x[2] for x in q if x[1] == t])))), 2) for t in {x[1] for x in q}})
open("build/hotcheck_live.bin", "wb").write(live)
for _ in range(26): ui.press((3, 0))
print("26 more effect changes:", ui.screen())
if "quick" in sys.argv: sys.exit()
ui2 = U.UI(open(new + ".bin", "rb").read()); m2 = ui2.emu.mu                      # a cold start
os.environ["S2K_DISK"] = new + ".img"; ui = ui2; ui.emu._block_impl = None; mu = m2
for _ in range(400):
    if mu.mem_read(0x3E023, 1)[0] == 1: break
    ui.run_blocks(1_000_000)
ui.ticks(300); cold = bytes(mu.mem_read(0, 0x44000)); img = S.os_of(new); oi = S.os_of(old)
diff = [i for i in range(0x1000, 0x44000) if live[i] != cold[i] and cold[i] == img[i]]        # bytes a cold start leaves as in the image, and the swapped one has not
print(f"against a cold start: {len(diff)} B of the image's own differ; still the OLD build's: {sum(live[i] == oi[i] != img[i] for i in diff)}")
r = []
for i in diff:
    if r and i - r[-1][1] < 6: r[-1][1] = i
    else: r.append([i, i])
print(" ".join(f"{a:x}-{b:x}" for a, b in r[:50]))
