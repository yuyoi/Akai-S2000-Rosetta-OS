"""0.37's moving taps (src/rosetta_tap.asm) in a running 0.36C, over Wi-Fi: no stick, no restart, and back again.
  py -3 -I tools/lab/taplive.py IP new | old | cc30 N | cc31 N | state
The code goes to 4000:3800 (free: the hi code ends there, live reverse starts at 4000). Two small patches switch it: the wait loop's
call at 0FE4:019C, and the old once-a-pass call in lfo_hook. `old` puts both back byte for byte."""
import math
import os
import re
import subprocess
import sys
import tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.dirname(HERE))
import mkbaby  # noqa: E402
LO, HI, AT, END = 0x3EA0, 0x4000, 0x3800, 0x4000
SYMS = os.path.join(ROOT, "build", "lo_syms_036C.inc")
sym = {m[1]: int(m[2], 16) for m in re.finditer(r"^LO_(\w+) equ 0x(\w+)", open(SYMS).read(), re.M)}
WAIT, WOLD, WNEW = (0x0FE4, 0x019C), bytes.fromhex("9ae77f4523"), bytes([0x9A, AT & 255, AT >> 8, HI & 255, HI >> 8])
CMP = bytes([0x2E, 0x80, 0x3E, sym["nmods"] & 255, sym["nmods"] >> 8, 0x00])         # cmp byte [cs:nmods],0 / je .out -> jmp .out
PAR = AT + 3


def code():
    d = tempfile.mkdtemp()
    tab = ", ".join(str(int(round(16384 * math.sin(2 * math.pi * k / 256))) & 0xFFFF) for k in range(256))
    open(os.path.join(d, "t.asm"), "w").write(f"""
        cpu 186
        bits 16
        org {AT}
MENU_SEG equ {LO}
%include "lo_syms_036C.inc"
        jmp near stub
par:    times 12 db 0
stub:   push ax
        push es
        mov ax, MENU_SEG
        mov es, ax
        cmp byte [es:LO_nmods], 0
        je .n
        mov al, [0x73DA]
        mov ah, al
        sub al, [es:LO_lasttick]
        jz .n
        mov [es:LO_lasttick], ah
        pusha
        mov cl, al
        push cs
        call tap_run
        popa
.n:     pop es
        pop ax
        jmp 0x2345:0x7FE7
%include "rosetta_tap.asm"
sintab: dw {tab}
""")
    subprocess.run([mkbaby.NASM, "-f", "bin", "-o", os.path.join(d, "t.bin"), "-i", os.path.join(HERE, "tap036") + os.sep,
                    "-i", os.path.join(ROOT, "build") + os.sep, os.path.join(d, "t.asm")], check=True)
    b = open(os.path.join(d, "t.bin"), "rb").read()
    assert len(b) <= END - AT, len(b)
    return b


def spot(lab):
    """lfo_hook's `cmp nmods / je`, checked byte for byte"""
    o = sym["lfo_hook"]
    m = lab.peek(LO, o, 0x40)
    i = m.index(CMP)
    assert m.count(CMP) == 1 and m[i + 6] in (0x74, 0xEB), m.hex()
    assert lab.peek(*WAIT, 5) in (WOLD, WNEW)
    return o + i + 6


def new(lab):
    s = spot(lab)
    if lab.peek(*WAIT, 5) == WOLD:                    # not running: safe to write
        b = code()
        lab.poke(HI, AT, b)
        assert lab.peek(HI, AT, len(b)) == b
    lab.poke(LO, s, b"\xEB")
    lab.poke(*WAIT, WNEW)
    assert lab.peek(LO, s, 1) == b"\xEB" and lab.peek(*WAIT, 5) == WNEW


def old(lab):
    s = spot(lab)
    lab.poke(*WAIT, WOLD)
    lab.poke(LO, s, b"\x74")
    assert lab.peek(LO, s, 1) == b"\x74" and lab.peek(*WAIT, 5) == WOLD


if __name__ == "__main__":
    from wifilab import Wifi
    with Wifi(sys.argv[1]) as lab:
        c = sys.argv[2]
        if c in ("new", "old"):
            globals()[c](lab)
        if c in ("cc30", "cc31"):
            lab.poke(HI, PAR + int(c[2:]) - 20, bytes([int(sys.argv[3])]))
        print("running:", "new" if lab.peek(*WAIT, 5) == WNEW else "old", "| nmods", lab.peek(LO, sym["nmods"], 1)[0])
