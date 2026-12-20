"""Playing a keyboard on MIDI IN while the phone talks SysEx over SCSI: no note may be lost or changed. In the emulator: the plug's interrupt
code and the 09h switch are called directly, the parser and the SysEx are the OS's own.
  py -3 -I tools/lab/midiin_check.py build/X.bin"""
import os, sys
H = os.path.dirname(os.path.abspath(__file__)); T = os.path.dirname(H); sys.path.insert(0, T)
src = open(os.path.join(T, "panel_emu.py")).read(); __file__ = os.path.join(T, "panel_emu.py")
exec(compile(src[:src.index("# the far entry +C ends")], __file__, "exec"))
from unicorn.x86_const import UC_X86_REG_AX, UC_X86_REG_BX
LIN = 0x0FE4 << 4
new = bytes(mu.mem_read(LIN + 0x0CC8, 1)) == b"\x9A"                  # 0.37; else the stock way, to see it fail
def run(seg, off, al, stop):
    ui.stop_at = None; ctx, old = mu.context_save(), bytes(mu.mem_read(0x200, 0x100)); mu.ctl_flush_tb()
    for r in (UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS): mu.reg_write(r, 0)
    mu.reg_write(UC_X86_REG_SP, 0x2F0); mu.reg_write(UC_X86_REG_AX, al)
    mu.mem_write(0x2F0, struct.pack("<HHH", *((0x9962, 0, 0) if seg == 0x0FE4 else (0x0100, 0x9000, 0))))
    mu.reg_write(UC_X86_REG_CS, seg); mu.emu_start((seg << 4) + off, stop, count=200000)
    at = (mu.reg_read(UC_X86_REG_CS) << 4) + mu.reg_read(UC_X86_REG_IP); assert at == stop, hex(at)
    ring = mu.mem_read(0x73A0, 2)[1]; assert ring != 2, 'the ring is in the page of the borrowed stack'
    mu.mem_write(0x200, old); mu.context_restore(ctx)
print('MIDI IN ring: read at', mu.mem_read(0x73A2, 2)[::-1].hex(), 'write at', mu.mem_read(0x73A0, 2)[::-1].hex(), '| SysEx answer ring', mu.mem_read(0x81C2, 2)[::-1].hex())
feed = []
mu.hook_add(UC_HOOK_CODE, lambda uc, a, s_, u: feed.append((uc.reg_read(UC_X86_REG_AX) & 255, struct.unpack('<HH', uc.mem_read((uc.reg_read(UC_X86_REG_SS) << 4) + uc.reg_read(UC_X86_REG_SP), 4))[0])), None, LIN + 0x6076, LIN + 0x6076)
def plug(b):                                                          # one byte arrives at the MIDI IN plug
    run(0x0FE4, 0x0CC8, b, LIN + 0x9962)
def switch(on):
    if new: run(SEG, 0x15, on, 0x90100)
    else: mu.mem_write(0x7576, bytes([on]))
def settle():                                                         # until the OS has read everything and is back in its loop
    for _ in range(60):
        ui.ticks(5)
        if mu.mem_read(0x73A0, 2) == mu.mem_read(0x73A2, 2) and not mu.mem_read(0x7DF2, 1)[0]: ui.ticks(3); return
    raise SystemExit(f'the OS never finished reading | cases {cases} | wrong {wrong}')
ui.ticks(400); settle()
kg = int.from_bytes(mu.mem_read((int.from_bytes(mu.mem_read(0xB0D0, 2), 'little') << 4) + 1, 2), 'little') << 4
edits = 0
SX = bytes([0xF0, 0x47, 0, 0x2A, 0x48, 0, 0, 0, 7, 0, 1, 0, 2, 3, 0xF7])
KEYS = bytes([0x91, 48, 99, 50, 98, 0xF8, 52, 97, 0xC3, 5, 0x91, 48, 0, 0xFE, 50, 0, 52, 0, 0xE1, 0, 64, 0x90, 60, 1])
WANT = [(0x91, 48, 99), (0x91, 50, 98), (0x91, 52, 97), (0xC3, 5), (0x91, 48, 0), (0x91, 50, 0), (0x91, 52, 0), (0xE1, 0, 64), (0x90, 60, 1)]; wrong = cases = 0
for start in [None] + list(range(len(KEYS) + 1)):
    for during in ((0,) if start is None else (0, 1, 2, 5, 11)):
        settle(); notes.clear(); i = 0; feed.clear()
        for b in KEYS[:start] if start is not None else KEYS: plug(b); i += 1
        if start is not None:
            switch(1); mid = KEYS[i:i + during]
            for k, b in enumerate(SX):
                emu.midi_in(bytes([b]))
                if k % 3 == 1 and mid: plug(mid[0]); mid = mid[1:]; i += 1
            for b in mid: plug(b); i += 1
            settle(); edits += mu.mem_read(kg + 7, 1)[0] == 0x32; mu.mem_write(kg + 7, b'\x10'); switch(0)
            for b in KEYS[i:]: plug(b)
        settle(); got = [(n[0], n[1], n[2]) if n[0] >> 4 not in (0xC, 0xD) else (n[0], n[2]) for n in notes if n[0] < 0xF0]
        if start is None: continue                                    # a warm-up: the OS still had things of its own to say
        cases += 1
        if got != WANT: wrong += 1; print("WRONG" if wrong < 40 else "", f"SysEx after byte {start}, {during} bytes during it:", got, '\n    parser fed:', ' '.join(f'{b:02x}' + ('' if r == 0x6061 else f'<{r:04x}>') for b, r in feed)) if wrong < 40 else None
print("0.37 way" if new else "stock way", "| cases", cases, "| wrong", wrong, "| the SysEx switch is off:", mu.mem_read(0x7576, 1)[0] == 0, "| SysEx edits done:", edits, "| alive:", ui.screen())
