"""Cold boot from the boot chip: reset vector -> floppy -> OS, with or without the LCD.

  py -3.11 -I tools/rom_emu.py boot_32k.bin disk.img [nolcd] [--blocks N]

Uses the devices of s2k_emu.py. BRKXA (0F E0 nn, V53: switch on the memory mapper and jump through vector nn) is
done by hand, with the pages taken as 1:1. nolcd: port 62h/60h read FFh (what the floating bus seems to give: the
stock chip hangs on hw without the LCD).
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import s2k_emu as E  # noqa: E402
from unicorn import UC_HOOK_CODE, UcError  # noqa: E402
from unicorn.x86_const import UC_X86_REG_BX, UC_X86_REG_CS, UC_X86_REG_EFLAGS, UC_X86_REG_IP  # noqa: E402

E.SITE_READS[0x203C] = lambda emu: emu.mu.reg_read(UC_X86_REG_BX)   # the boot chip's copy of the sample-RAM counter wait


def boot(rom, disk, lcd=True, blocks=30_000_000, log=print, tick=100):
    E.TICK_BLOCKS = tick                    # faster ticks: the drive motor wait is thousands of them
    emu = E.S2K(b"", disk=bytearray(disk))
    mu = emu.mu
    mu.mem_write(0xF8000, bytes(rom))
    ev, seen = {}, []
    s = {"stop": False, "brk": False}

    def mark(name):
        if name not in ev:
            ev[name] = emu.nblocks
            log(f"  {emu.nblocks:>10,} blocks: {name}")

    def brk(uc, address, size, ud):
        s["brk"] = True
        uc.emu_stop()

    def text(uc, address, size, ud):
        if emu.nblocks % 2000 == 0:
            t = emu.lcd.lines()
            if not seen or seen[-1] != t:
                seen.append(t)
        if emu.nblocks >= blocks:
            uc.emu_stop()

    import unicorn
    mu.hook_add(UC_HOOK_CODE, brk, None, 0xF80AF, 0xF80AF)
    mu.hook_add(unicorn.UC_HOOK_BLOCK, text)
    mu.hook_add(UC_HOOK_CODE, lambda *a: mark("floppy loaded, handing over to the OS"), None, 0x8FF00, 0x8FF00)
    mu.hook_add(UC_HOOK_CODE, lambda *a: mark("OS entry 0FE4:0002"), None, 0xFE42, 0xFE42)
    mu.hook_add(UC_HOOK_CODE, lambda *a: mark("OS main loop") if "OS entry 0FE4:0002" in ev else None, None, 0xFE4D, 0xFE4D)
    mu.hook_add(UC_HOOK_CODE, lambda *a: mark("Rosetta hi code running") if "OS entry 0FE4:0002" in ev else None,
                None, 0x40009, 0x40009)
    emu.nolcd = not lcd
    mu.reg_write(UC_X86_REG_EFLAGS, 2)
    mu.reg_write(UC_X86_REG_CS, 0xF800)
    err, pc = None, 0xF8000
    try:
        mu.emu_start(pc, 0xFFFFFFFF)
        if s["brk"]:
            off, seg = (int.from_bytes(mu.mem_read(0x44 + k, 2), "little") for k in (0, 2))
            mu.reg_write(UC_X86_REG_CS, seg)
            mark(f"boot chip runs in RAM ({seg:04x}:{off:04x})")
            if bytes(mu.mem_read(0x83A, 2)) == b"\x2B\xC9":
                mu.mem_write(0x83A, b"\xB1\x01")      # emulation only: the empty delay loops run short
            mu.emu_start((seg << 4) + off, 0xFFFFFFFF)
    except UcError as e:
        err = e
    cs, ip = mu.reg_read(UC_X86_REG_CS), mu.reg_read(UC_X86_REG_IP)
    log(f"  stop {cs:04x}:{ip:04x} (lin {(cs << 4) + ip:05x}) after {emu.nblocks:,} blocks, err {err}, "
        f"floppy reads {emu.fdc.reads}, hottest " + " ".join(f"{a:05x}x{n}" for a, n in emu.blocks.most_common(3)))
    return emu, ev, seen


if __name__ == "__main__":
    n = int(sys.argv[sys.argv.index("--blocks") + 1]) if "--blocks" in sys.argv else 30_000_000
    e, ev, seen = boot(open(sys.argv[1], "rb").read(), open(sys.argv[2], "rb").read(), "nolcd" not in sys.argv, n)
    for a, b in seen[:6] + seen[-4:]:
        print(f"  |{a}|{b}|")
