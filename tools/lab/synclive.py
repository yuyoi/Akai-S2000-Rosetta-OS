"""Crackle hunt, live: moving taps written in step with the chip's sample clock, switched in a running S2000 over Wi-Fi.
Patches 6 bytes in lfo_run (0.36C) to call a stub at 4000:3F00 (free: the hi code ends at 3800, live reverse starts at 4000).
  set(0) = as in 0.36, set(k) = wait for the next sample, then k - 1 short steps, then both gains."""
import os
import subprocess
import sys
import tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import mkbaby  # noqa: E402
LO, HI, STUB, VAL = 0x3EA0, 0x4000, 0x3F00, 0x3F80
OLD, AT_NEXT = bytes.fromhex("9cfa88d0b40a"), bytes.fromhex("e780")
NEW = bytes([0x9A, STUB & 255, STUB >> 8, HI & 255, HI >> 8, 0x90])
SRC = f"""
        cpu 186
        bits 16
        org {STUB}
        pop word [cs:rip]
        pop word [cs:rcs]
        pushf
        cli
        mov cl, [cs:{VAL}]
        or cl, cl
        jz .wr
        mov ch, 40
        call pos
        mov bh, ah
.e:     call pos
        xor ah, bh
        and ah, 0xF0
        jnz .g
        dec ch
        jnz .e
.g:     dec cl
        jnz .g
.wr:    mov al, dl
        mov ah, 0x0A
        jmp far [cs:rip]
pos:    mov ax, 0x0A00
        out 0x80, ax
        in ax, 0x82
        ret
rip:    dw 0
rcs:    dw 0
"""


def stub():
    d = tempfile.mkdtemp()
    a, b = os.path.join(d, "s.asm"), os.path.join(d, "s.bin")
    open(a, "w").write(SRC)
    subprocess.run([mkbaby.NASM, "-f", "bin", "-o", b, a], check=True)
    r = open(b, "rb").read()
    assert len(r) <= VAL - STUB
    return r


def where(img):
    lo = open(img, "rb").read()[17 * 1024:][0x3EA00:0x40000]
    assert lo.count(OLD + AT_NEXT) == 1
    return lo.index(OLD + AT_NEXT)


def install(lab, at):
    cur = lab.peek(LO, at, 8)
    assert cur in (OLD + AT_NEXT, NEW + AT_NEXT), f"not the code I know: {cur.hex()}"
    if cur[:6] == OLD:
        s = stub()
        assert lab.peek(HI, STUB, 16) is not None
        lab.poke(HI, VAL, b"\0")
        lab.poke(HI, STUB, s)
        assert lab.peek(HI, STUB, len(s)) == s
        lab.poke(LO, at, NEW)                 # one message = one go, between two passes of lfo_run
    assert lab.peek(LO, at, 8) == NEW + AT_NEXT


def set_(lab, k):
    lab.poke(HI, VAL, bytes([k]))


def remove(lab, at):
    if lab.peek(LO, at, 6) == NEW:
        lab.poke(LO, at, OLD)
    assert lab.peek(LO, at, 8) == OLD + AT_NEXT
