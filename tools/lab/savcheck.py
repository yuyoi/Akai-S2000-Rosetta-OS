"""SAV (the REV menu's knobs) with different floppies in the drive: is anything written that isn't Rosetta's own block? In the emulator.
  py -3 -I tools/lab/savcheck.py build/X.img SOUNDS.img"""
import os, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
import s2k_emu as E, s2k_ui as U
img, other = sys.argv[1:3]; os.environ["S2K_DISK"] = img
_b, ui = E.S2K._block, None
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
E.S2K._block = block
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu, fdc = ui.emu.mu, ui.emu.fdc
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300); own, sounds = bytes(fdc.disk), open(other, "rb").read()
wheel = lambda n: (mu.mem_write(0x73A5, bytes([n & 255])), ui.ticks(3000))
KN = 273 + 18                                                          # Rosetta's own knob block: the last KB of its 19
def drive(d):
    """another floppy in the drive (None: empty). S2K has its own handle on the image, for the DMA"""
    d = None if d is None else bytearray(d); fdc.disk = ui.emu.disk = d; fdc.writes.clear(); return d
if len(sys.argv) > 3:                                                  # look: which screens come by
    ui.press((3, 0)); print(ui.screen())
    for k in sys.argv[3:]:
        if k[0] == "w": wheel(int(k[1:]))
        elif k[0] == "c": ui.emu.midi_in(bytes([0xB0, 102, int(k[1:])])); ui.ticks(300)
        else: ui.press(tuple(map(int, k.split(","))))
        print(k, ui.screen())
    sys.exit()
ui.press((1, 1)); ui.press((7, 1)); ui.press((3, 0)); ui.emu.midi_in(bytes([0xB0, 102, 74])); ui.ticks(300)       # SAMPLE, EFFECTS, REVERSE
for k in ((0, 0),) * 3 + ((5, 1),) * 3: ui.press(k)                                              # page 4, the SAV field
assert ">SAV" in ui.emu.lcd.lines()[1], ui.screen()
snap, bad = ui.snapshot(), 0
for name, d, ok in (("its own floppy", own, "OK"), ("a sounds floppy", sounds, "ERR"), ("an empty drive", None, "ERR"),
                    ("write-protected", own, "ERR"), ("other version", own[:273 * 1024 + 4] + b"\x53" + own[273 * 1024 + 5:], "ERR")):
    ui.restore(snap); fdc = ui.emu.fdc; d = drive(d); fdc.protected = name[0] == "w"; was = bytes(d or b""); wheel(1); seen = []
    for _ in range(30):                                                # an empty drive: the OS waits, then says so
        fin = ui.emu.lcd.lines()[1]
        if not seen or seen[-1] != ui.screen(): seen.append(ui.screen())
        if fin.rstrip().endswith(("OK", "ERR")): break
        ui.ticks(1000)
    print("".join(f"{'':17s}{x}\n" for x in seen[:-1]), end="")
    ch = sorted({i // 1024 for i in range(0, len(was), 1024) if was[i:i + 1024] != d[i:i + 1024]})
    good = fin.rstrip().endswith(ok) and (ch == [KN] if ok == "OK" else not ch); bad += not good
    print(f"{name:16s} |{fin}| blocks changed: {ch or 'none'}", "" if good else "<-- WRONG")
    ui.press((5, 1)); print(" " * 16, "alive:", ui.screen())
print("ALL GOOD" if not bad else f"{bad} WRONG"); sys.exit(bad > 0)
