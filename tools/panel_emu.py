"""The colour panel's side (src/rosetta_panel.asm) in the emulator: is the copy the same as the LCD, do the INQUIRY pages and
the MIDI mailbox work, next to a keyboard on MIDI IN?

  py -3.11 -I tools/panel_emu.py build/S2K_ROSETTA_036.bin [nolcd]
"""
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import s2k_emu as E  # noqa: E402
import s2k_ui as U  # noqa: E402
from unicorn import UC_HOOK_CODE  # noqa: E402
from unicorn.x86_const import (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_DX, UC_X86_REG_ES, UC_X86_REG_IP,  # noqa: E402
                               UC_X86_REG_SP, UC_X86_REG_SS)

SEG = int(re.search(r"PANEL_SEG = (0x[0-9A-F]+)", open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "mkbaby.py")).read()).group(1), 16)
INFO = 0x12
bad = 0


def check(ok, what):
    global bad
    if not ok:
        bad += 1
        print("  WRONG:", what)


os_bin = open(sys.argv[1], "rb").read()
nolcd = "nolcd" in sys.argv
E.S2K.nolcd = nolcd
os.environ["S2K_DISK"] = os.path.splitext(sys.argv[1])[0] + ".img"
_block = E.S2K._block


def block(self, uc, address, size, ud):
    _block(self, uc, address, size, ud)
    if ui.stop_at is not None and self.nblocks >= ui.stop_at:
        uc.emu_stop()


ui = None
E.S2K._block = block
ui = U.UI(os_bin)
ui.emu._block_impl = None
emu, mu = ui.emu, ui.emu.mu
bad_at = []


def same(where):
    s = bytes(mu.mem_read((SEG << 4) + INFO + 3, 32))
    l = bytes(emu.lcd.ddram[0:16] + emu.lcd.ddram[0x40:0x50])
    c = bytes(mu.mem_read((SEG << 4) + INFO + 36, 64))
    if s != l or c != bytes(emu.lcd.cgram):
        check(False, f"{where}: copy {s!r} LCD {l!r} custom {'same' if c == bytes(emu.lcd.cgram) else 'DIFFERENT'}")
    return s


n = 0
while n < 40:
    ui.run_blocks(1_000_000)
    n += 1
    same(f"boot {n}M")
    if mu.mem_read(0x3E023, 1)[0] == 1 and n > 30:
        break
print(f"booted, hi loader state {mu.mem_read(0x3E023, 1)[0]}, {ui.screen()}")
seen = set()
for k in "1,1 3,0 4,0 4,0 1,1 3,1 4,0 1,1 4,1 4,0 1,1 7,1 1,1 6,1 4,0 1,1 1,1 0,0 4,0 2,0 1,1 1,1".split():
    r, c = map(int, k.split(","))
    ui.press((r, c))
    seen.add(same("key " + k))
print(f"{len(seen)} different screens, copy = LCD: {bad == 0}")


# ---- call a far routine of ours from a quiet moment, like the OS does
def far(off, setup, until=0x0100):
    ui.stop_at = None
    ctx, mem = mu.context_save(), {a: bytes(mu.mem_read(a, 0x200)) for a in (0x81C0,)}
    for a, d in setup.items():
        mu.mem_write(a, d)
    for r in (UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        mu.reg_write(r, 0)
    mu.reg_write(UC_X86_REG_SP, 0x2F0)
    old = bytes(mu.mem_read(0x200, 0x120))
    mu.mem_write(0x2F0, struct.pack("<HHH", 0x0100, 0x9000, 0x1234))
    mu.reg_write(UC_X86_REG_CS, SEG)
    mu.emu_start((SEG << 4) + off, 0x90000 + until, count=20000)
    out = bytes(mu.mem_read(0x81CA, 36))
    at = (mu.reg_read(UC_X86_REG_CS) << 4) + mu.reg_read(UC_X86_REG_IP)
    sp = mu.reg_read(UC_X86_REG_SP)
    mu.mem_write(0x200, old)
    mu.context_restore(ctx)
    for a, d in mem.items():
        mu.mem_write(a, d)
    return out, at, sp


o, at, sp = far(9, {0x820C: bytes([0x12, 0, 0, 0, 36, 0])})
check(o == bytes(mu.mem_read(0x6B00, 36)) and at == 0x90100 and sp == 0x2F4, "stock INQUIRY")
o, at, sp = far(9, {0x820C: bytes([0x12, 0x12, 0, 0, 36, 0])})
check(o[0] == 0x52 and o[3:35] == same("page 0") and at == 0x90100 and sp == 0x2F4, f"our page 0: {o!r}")
print("  page 0:", o[3:19], o[19:35], "cursor", hex(o[2]), "queue", o[35])
o, at, sp = far(9, {0x820C: bytes([0x12, 0x12, 3, 0, 36, 0])})
check(o[:4] == bytes(mu.mem_read(0x762B, 4)), "status page")
print("  status:", o[:6].hex(" "))
for p in (1, 2):
    o, at, sp = far(9, {0x820C: bytes([0x12, 0x12, p, 0, 36, 0])})
    check(o[:32] == bytes(emu.lcd.cgram[32 * (p - 1):32 * p]), f"custom characters {p}")

# ---- the mailbox: what does the OS's parser hand on? (2B9D:00AF runs once per finished message / real-time byte)
notes = []
mu.hook_add(UC_HOOK_CODE, lambda uc, a, s, u: notes.append((uc.mem_read(0x7BD5, 1)[0], uc.mem_read(0x7BD6, 1)[0], uc.reg_read(UC_X86_REG_DX) >> 8)),
            None, (0x0FE4 << 4) + 0x610B, (0x0FE4 << 4) + 0x610B)


# the far entry +C ends by sending the OS to 0FE4:BF61, so only its stored bytes count here
def put(m1, m2=b"\0\0\0"):
    for m in (m1, m2):
        if m[0] < 0x80:
            continue
        a = (SEG << 4) + INFO + 36 + 64 + 3
        i = int.from_bytes(mu.mem_read(a, 2), "little")
        for b in m:
            mu.mem_write(a + 4 + i % 48, bytes([b]))
            i += 1
        mu.mem_write(a, i.to_bytes(2, "little"))


def ring(d):
    emu.midi_in(d)


A = (SEG << 4) + INFO + 36 + 64 + 3
before = bytes(mu.mem_read(A, 4))
o, at, sp = far(0xC, {0x820C: bytes([0x20, 0x13, 0x90, 60, 100, 0]), 0x81CA: bytes([0x80, 60, 0, 0, 0])}, 0xBF61)
check(at == 0x9BF61 and sp == 0x2F4, f"mailbox returns to the ret at 0FE4:BF61: {at:#x}")
a2 = bytes(mu.mem_read(A, 4))
i0, i1 = (int.from_bytes(x[:2], "little") for x in (before, a2))
q = bytes(mu.mem_read(A + 4 + (i0 + k) % 48, 1)[0] for k in range(6))
check(i1 - i0 == 6 and q == bytes([0x90, 60, 100, 0x80, 60, 0]), f"mailbox holds {q.hex()} ({i1 - i0})")
ui.ticks(60)
check((0x90, 60, 100) in notes and (0x80, 60, 0) in notes, f"mailbox played: {notes}")
notes.clear()
# a keyboard with running status, cut in the middle, and the pads in between
ring([0x91, 48])
ui.ticks(20)
put(bytes([0x92, 70, 80]), bytes([0xC3, 5, 0]))
ui.ticks(40)
check(notes == [], f"waits for the keyboard's message to end: {notes}")
ring([99])
ui.ticks(40)
ring([50, 98])                          # running status must still be 91
ui.ticks(40)
check([n for n in notes if n[0] == 0x91] == [(0x91, 48, 99), (0x91, 50, 98)], f"keyboard: {notes}")
check((0x92, 70, 80) in notes and any(n[0] == 0xC3 and n[2] == 5 for n in notes), f"pads: {notes}")
notes.clear()
ring([0xF0, 0x7D])
ui.ticks(20)
put(bytes([0x90, 61, 90]))
ui.ticks(40)
check(notes == [], "waits for a SysEx to end")
ring([0x53, 0x7F, 0xF7])
ui.ticks(40)
check((0x90, 61, 90) in notes, f"after the SysEx: {notes}")
notes.clear()
for k in range(40):
    put(bytes([0x90, 36 + k % 16, 1 + k]))
    ui.ticks(6)
ui.ticks(40)
check(len(notes) == 40 and [n[2] for n in notes] == list(range(1, 41)), f"40 notes in a row: {len(notes)}")
same("the end")
print(f"{'no LCD' if nolcd else 'with LCD'}: {bad} wrong")
sys.exit(bad != 0)
