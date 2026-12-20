"""One MIDI IN byte forced in at every single instruction of the 09h switch at which the CPU takes interrupts: it must never be lost or land in the SysEx.
  py -3 -I tools/lab/midiin_race.py build/X.bin"""
import os, sys
H = os.path.dirname(os.path.abspath(__file__)); P = os.path.join(H, "midiin_check.py")
src = open(P).read(); __file__ = P
exec(compile(src[:src.index("WANT = [")], P, "exec"))
from unicorn.x86_const import UC_X86_REG_EFLAGS
def stepped(on, n, byte):
    """the switch, with the interrupt's own code run before instruction n. -> (was it possible, instructions in all)"""
    ui.stop_at = None; ctx, old = mu.context_save(), bytes(mu.mem_read(0x200, 0x100)); mu.ctl_flush_tb()
    for r in (UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS): mu.reg_write(r, 0)
    mu.reg_write(UC_X86_REG_SP, 0x2F0); mu.reg_write(UC_X86_REG_AX, on); mu.reg_write(UC_X86_REG_EFLAGS, 0x202)
    mu.mem_write(0x2F0, struct.pack("<HHH", 0x0100, 0x9000, 0)); mu.reg_write(UC_X86_REG_CS, SEG); at = (SEG << 4) + 0x15; k = 0; hit = False
    while at != 0x90100 and k < 4000:
        if k == n and mu.reg_read(UC_X86_REG_EFLAGS) & 0x200:
            hit = True; c2 = mu.context_save(); sp = mu.reg_read(UC_X86_REG_SP) - 6
            for r in (UC_X86_REG_DS, UC_X86_REG_ES): mu.reg_write(r, 0)
            ss = mu.reg_read(UC_X86_REG_SS); assert ss == 0
            mu.mem_write(sp, struct.pack("<HHH", 0x9962, 0, 0)); mu.reg_write(UC_X86_REG_SP, sp); mu.reg_write(UC_X86_REG_AX, byte); mu.reg_write(UC_X86_REG_CS, 0x0FE4)
            mu.ctl_flush_tb()
            try: mu.emu_start(LIN + 0x0CC8, LIN + 0x9962, count=2000)
            except Exception as e:
                ip = (mu.reg_read(UC_X86_REG_CS) << 4) + mu.reg_read(UC_X86_REG_IP)
                raise SystemExit(f"{e}: on={on} n={n} interrupted at {at:05x}, stopped at {ip:05x} {bytes(mu.mem_read(ip, 8)).hex()} cs {mu.reg_read(UC_X86_REG_CS):04x} sp {sp:04x} now {mu.reg_read(UC_X86_REG_SP):04x}, 0CC8: {bytes(mu.mem_read(LIN + 0xCC8, 8)).hex()}")
            mu.context_restore(c2); mu.ctl_flush_tb()
        mu.emu_start(at, 0x90100, count=1); at = (mu.reg_read(UC_X86_REG_CS) << 4) + mu.reg_read(UC_X86_REG_IP); k += 1
    assert at == 0x90100, hex(at)
    mu.mem_write(0x200, old); mu.context_restore(ctx); return hit, k
KEY = [0x91, 48, 99, 50, 98]; WANT = [(0x91, 48, 99), (0x91, 50, 98)]; wrong = tried = skipped = edits = 0
for which in (1, 0):
    n, total = 0, 1
    while n < total:
        for b in (0x10,): mu.mem_write(kg + 7, bytes([b]))
        settle(); notes.clear(); plug(KEY[0]); plug(KEY[1])
        hit, t = stepped(1, n if which else -1, KEY[2]); total = t if which else total
        emu.midi_in(SX); settle(); edits += mu.mem_read(kg + 7, 1)[0] == 0x32
        h2, t = stepped(0, -1 if which else n, KEY[2]); hit |= h2; total = total if which else t
        if not hit: plug(KEY[2]); skipped += 1
        plug(KEY[3]); plug(KEY[4]); settle(); tried += 1
        got = [(x[0], x[1], x[2]) for x in notes if x[0] < 0xF0]
        if got != WANT: wrong += 1; print("WRONG", "on" if which else "off", "instruction", n, got) if wrong < 6 else None
        n += 1
print(f"{tried} places, {tried - skipped} where a byte can come in | wrong {wrong} | SysEx edits done {edits}")
