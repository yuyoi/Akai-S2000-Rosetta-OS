"""A quick power off / on: RAM still holds the last build's hi code. Does the new build read its own from the floppy?
  py -3 -I tools/warmboot.py build/NEW.bin build/OLD.img   (needs build/NEW.img next to it)"""
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import s2k_emu as E  # noqa: E402
import s2k_ui as U  # noqa: E402
new = os.path.splitext(sys.argv[1])[0] + ".img"
os.environ["S2K_DISK"] = new
hi = lambda p: open(p, "rb").read()[273 * 1024:][:0x3800]
init = E.S2K.__init__


def warm(self, *a, **k):
    init(self, *a, **k)
    self.mu.mem_write(0x40000, hi(sys.argv[2]))


E.S2K.__init__ = warm
_b = E.S2K._block
ui = None


def block(self, uc, address, size, ud):
    _b(self, uc, address, size, ud)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at:
        uc.emu_stop()


E.S2K._block = block
ui = U.UI(open(sys.argv[1], "rb").read())
ui.emu._block_impl = None
for _ in range(45):
    ui.run_blocks(1_000_000)
got = bytes(ui.emu.mu.mem_read(0x40000, 0x400))
print(os.path.basename(new), "state", ui.emu.mu.mem_read(0x3E023, 1)[0], "| runs its OWN code:", got == hi(new)[:0x400], "| runs the OLD code:", got == hi(sys.argv[2])[:0x400], "|", ui.screen())
