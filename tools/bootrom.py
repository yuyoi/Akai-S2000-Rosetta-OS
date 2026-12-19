"""Patch the S2000's boot chip (IC12, AM27C256, "S2000 V1.02") so it starts without the LCD on P9.

  py -3.11 -I tools/bootrom.py original_32k.bin out_prefix

Read your own chip first; the original is not in this repo. Writes out_prefix.bin (32 KB) and out_prefix_x2.bin
(64 KB, the same code twice, for a 27C512-size chip: pin 1 = A15 on the board picks either half).

The chip copies itself to RAM at 0 and runs there. Its LCD code (0x20E-0x2C3) polls the busy flag forever before
every write. The init routine's five unrolled writes (0x214-0x265) become calls, and the room that frees holds a
busy wait with a time limit: no answer in 65536 polls = no LCD, and its first byte becomes a ret.
"""
import hashlib
import sys

MD5 = "a706a306d246b4b8417e46833be489d3"
POLL = bytes.fromhex("E462A88075FA")
INIT, INIT_END = 0x214, 0x266


def rel(at, to):
    return ((to - at) & 0xFFFF).to_bytes(2, "little")


def patch(rom):
    rom = bytearray(rom)
    assert hashlib.md5(rom).hexdigest() == MD5, "not the S2000 V1.02 boot chip"
    assert bytes(rom[INIT_END - 2:INIT_END]) == b"\xF8\xC3"
    cmds = (0x38, 0x0C, 0x04, 0x02, 0x01)
    for i, c in enumerate(cmds):
        assert rom[INIT + 16 * i:INIT + 16 * i + 3] == bytes([0x50, 0xB4, c])
    code = bytearray(b"\x50")                                   # push ax
    cmd = INIT + 1 + 5 * len(cmds) + 3                          # after the calls and pop ax / clc / ret
    wait = cmd + 8
    for c in cmds:
        code += bytes([0xB4, c, 0xE8]) + rel(INIT + len(code) + 5, cmd)   # mov ah, c / call cmd
    code += b"\x58\xF8\xC3"                                     # pop ax / clc / ret
    assert INIT + len(code) == cmd
    code += b"\xE8" + rel(cmd + 3, wait) + b"\x8A\xC4\xE6\x62\xC3"   # cmd: call wait / mov al,ah / out 62h,al / ret
    assert INIT + len(code) == wait
    code += b"\x51\x2B\xC9"                                     # wait: push cx / sub cx,cx
    code += b"\xE4\x62\xA8\x80\xE0\xFA"                         # in al,62h / test al,80h / loopnz
    code += b"\x74\x08"                                         # jz ok
    code += b"\x2E\xC6\x06" + (wait - 0xD0).to_bytes(2, "little") + b"\xC3"   # mov byte [cs:wait], ret  (CS = 000D)
    code += b"\x90\x90"
    code += b"\x59\xC3"                                         # ok: pop cx / ret
    assert len(code) <= INIT_END - INIT, len(code)
    rom[INIT:INIT_END] = code + bytes(INIT_END - INIT - len(code))
    n = 0
    at = rom.find(POLL)
    while at >= 0:
        rom[at:at + 6] = b"\xE8" + rel(at + 3, wait) + b"\x90\x90\x90"
        n += 1
        at = rom.find(POLL)
    assert n == 4, n
    return bytes(rom)


if __name__ == "__main__":
    new = patch(open(sys.argv[1], "rb").read())
    open(sys.argv[2] + ".bin", "wb").write(new)
    open(sys.argv[2] + "_x2.bin", "wb").write(new * 2)
    print("patched, md5", hashlib.md5(new).hexdigest())
