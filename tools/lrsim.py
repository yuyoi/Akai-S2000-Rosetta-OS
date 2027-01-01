"""Live reverse (src/rosetta_lrev.asm) in unicorn: the hi code's real lr_len / lr_fill, fed a simulated ADC ring and
DMA pointers, every mode checked against numpy. Run it after any engine change, before hardware:

  py -3.11 -I tools/lrsim.py [BUILD FOLDER] [sweep]     (rosetta_hi.bin, .map, lo_syms.inc from build/ or the folder; unicorn, numpy)

sweep = every BPM x DIV x OCT x some START / END / SWELL / FWD: says which ones play something else than the last chunk backwards, and
which ones are not in time (a chunk is DIV long, or half of it when the history can't hold that: 0.54).

Each pass the "ADC" writes 200-600 samples into the ring at 0:90D0, lr_fill runs, then "ch3" reads as many frames
from our ring (it starts 512 frames behind our first write, like on hw). L must equal the input 512 frames late;
R must be the previous chunk backwards (at the octave's speed, inside START..END), or with FWD (0.33) the input
forwards from LR_FM + (read - written) history samples back. Half / quarter rate shows
~0.5 % error (the interpolation); full rate is exact. "runaway" = a loop that never ends.
"""
import os
import re
import struct
import sys
import threading
import time

import numpy as np
from unicorn import UC_ARCH_X86, UC_HOOK_INSN, UC_MODE_16, Uc
from unicorn.x86_const import (UC_X86_INS_IN, UC_X86_INS_OUT, UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_EFLAGS,
                               UC_X86_REG_ES, UC_X86_REG_SP, UC_X86_REG_SS)

HERE = os.path.dirname(os.path.abspath(__file__))
B = next((a for a in sys.argv[1:] if os.path.isdir(a)), os.path.join(HERE, "..", "build"))
hi = open(os.path.join(B, "rosetta_hi.bin"), "rb").read()
hmap = open(os.path.join(B, "rosetta_hi.map")).read()
lsyms = open(os.path.join(B, "lo_syms.inc")).read()


HSYM = {m[1]: int(m[0], 16) for m in re.findall(r"^\s*([0-9A-F]+)\s+[0-9A-F]+\s+(\S+)\s*$", hmap, re.M)}
hs = HSYM.__getitem__


def ls(n):
    return int(re.search(r"^LO_" + n + r"\s+equ\s+(\S+)", lsyms, re.M).group(1), 0)


RING, HI, LO, D, SR = 0x90D0, 0x40000, 0x3EA00, 512, 44100
HOFF = int(re.search(r"^LR_HOFF\s+equ\s+(\S+)", open(os.path.join(HERE, "..", "src", "rosetta_lrev.asm"), encoding="utf-8").read(), re.M).group(1), 0)
REVERSE = 20                                                  # its place in the effects list
mu = Uc(UC_ARCH_X86, UC_MODE_16)
mu.mem_map(0, 0x100000)
mu.mem_write(HI, hi)
dmau = {"sel": 0, 2: RING, 3: 0}


def port_in(uc, port, size, ud):
    if port == 0xC001:
        return dmau["sel"]
    if port == 0xC004:
        return dmau.get(dmau["sel"], 0) & 0xFFFF
    return 0


def port_out(uc, port, size, value, ud):
    if port == 0xC001:
        dmau["sel"] = value & 3


mu.hook_add(UC_HOOK_INSN, port_in, None, 1, 0, UC_X86_INS_IN)
mu.hook_add(UC_HOOK_INSN, port_out, None, 1, 0, UC_X86_INS_OUT)
began = [0.0]


def watch():                                                  # (a hook on every instruction made this 20 x slower)
    while True:
        time.sleep(1)
        if began[0] and time.time() - began[0] > 10:
            print("runaway", flush=True)
            os._exit(1)


threading.Thread(target=watch, daemon=True).start()
RET = len(hi) + 16


def call(label):
    """near call into the hi code (CS = 4000h, DS = ES = 0 as from its tick)"""
    mu.mem_write(0x7FFE, struct.pack("<H", RET))
    mu.reg_write(UC_X86_REG_SS, 0)
    mu.reg_write(UC_X86_REG_SP, 0x7FFE)
    mu.reg_write(UC_X86_REG_CS, 0x4000)
    mu.reg_write(UC_X86_REG_DS, 0)
    mu.reg_write(UC_X86_REG_ES, 0)
    mu.reg_write(UC_X86_REG_EFLAGS, 2)
    began[0] = time.time()
    mu.emu_start(HI + hs(label), HI + RET)
    began[0] = 0.0


def w8(a, v):
    mu.mem_write(a, bytes([v & 0xFF]))


def w16(a, v):
    mu.mem_write(a, struct.pack("<H", v & 0xFFFF))


def r16(a):
    return struct.unpack("<H", mu.mem_read(a, 2))[0]


def run(sig, lenms=390, pfb=0, bpm=0, div=1, oct_=0, st=0, en=99, fwd=0, sw=0, passes=400, seed=1):
    """knobs as on the REV menu; returns (state, input, L, R) as ch3 read them"""
    rng = np.random.default_rng(seed)
    w8(LO + ls("fxon"), REVERSE)
    w16(LO + ls("pfb"), pfb)
    for n, v in (("lr_bpm", bpm), ("lr_div", div), ("lr_oct", oct_), ("lr_st", st), ("lr_en", en), ("lr_fwd", fwd), ("lr_sw", sw)):
        w8(HI + hs(n), v)
    w16(HI + hs("lr_lenms"), lenms)
    mu.mem_write(HI + HOFF, bytes(0x10000 - HOFF))           # = lr_start's state, minus the OS / chip calls
    w16(HI + hs("lr_hw"), HOFF)
    w16(HI + hs("lr_j"), 0xFFFF)
    w16(HI + hs("lr_wb"), 0xE000 + D * 4)
    w16(HI + hs("lr_last"), 0)
    for n in ("lr_hph", "lr_side", "lr_evaon", "lr_evron", "lr_fw"):
        w8(HI + hs(n), 0)
    mu.mem_write(HI + hs("lr_c3f"), bytes(4))
    mu.mem_write(HI + hs("lr_wf"), struct.pack("<I", D))
    w16(HI + hs("lr_c3a"), 0xE000)
    w16(HI + hs("lr_pka"), 0)
    w16(HI + hs("lr_cg"), 256)
    w16(HI + hs("lr_cgn"), 256)
    adc = ch3 = 0
    ring, out = np.zeros(4096, "<i2"), []
    call("lr_len")
    if passes is None:                                        # enough for a few chunks
        passes = min(2 + 5 * r16(HI + hs("lr_nq")) // 400, len(sig) // 600)
    for _ in range(passes):
        k = int(rng.integers(100, 300)) * 2
        ring[np.arange(adc, adc + k) % 4096] = sig[adc:adc + k]
        mu.mem_write(RING, ring.tobytes())
        adc += k
        dmau[2] = RING + 2 * (adc % 4096)
        dmau[3] = 0xE000 + 4 * (ch3 % 2048)
        call("lr_len")
        call("lr_fill")
        o = np.frombuffer(bytes(mu.mem_read(HI + 0xE000, 0x2000)), "<i2").reshape(-1, 2)
        out.append(o[np.arange(ch3, ch3 + k) % 2048].astype(int))
        ch3 += k
    L, R = np.concatenate(out).T
    state = dict(n=r16(HI + hs("lr_n")), rl=mu.mem_read(HI + hs("lr_rl"), 1)[0], f=r16(HI + hs("lr_f")),
                 s=r16(HI + hs("lr_s")), e=struct.unpack("<b", bytes(mu.mem_read(HI + hs("lr_e"), 1)))[0])
    return state, np.array(sig[:adc]), np.array(L), np.array(R)


T = np.arange(600000)
SIG = (np.sin(2 * np.pi * 110 * T / SR) * 12000 + np.sin(2 * np.pi * 37 * T / SR) * 8000).astype(int)


def check(name, quiet=False, **kw):
    stt, inp, L, R = run(SIG, **kw)
    n, f, sl = stt["n"], stt["f"], stt["s"]
    p0 = kw.get("st", 0) * n // 100 & ~1
    sp = 2.0 ** kw.get("oct_", 0)
    o = np.arange(D + 2 * n, min(D + (len(inp) // n - 1) * n, len(R)), 7)     # (from the third chunk on)
    c, j = np.divmod(o - D, n)
    js = j % sl
    ok = (js >= f + 32) & (js <= sl - f - 32) & (n - j >= f + 32)             # not in a fade
    if not ok.any():                                          # (all fade: SWELL 99) only what's near full level
        ok = np.abs(js - f) < 40
    c, j, js, o = c[ok], j[ok], js[ok], o[ok]
    if kw.get("fwd"):                                         # FWD: from (C - A)+ + LR_FM history samples back
        rl = stt["rl"]
        back = (max(int(n * sp) >> rl, n >> rl) - (n >> rl) + 2048) << rl
        want = c * n - 1 - back + j * sp
    else:
        want = c * n - 1 - (p0 + js) * sp
    errs = np.abs(R[o] - np.interp(want, np.arange(len(inp)), inp)) if len(o) else np.zeros(1)
    lok = np.array_equal(L[D + 2000:D + 6000], inp[2000:6000])
    if quiet:
        return stt, float(np.median(errs)), float(np.percentile(errs, 95)), len(errs), lok
    print(f"{name:22s} chunk {n:5d} ({n / SR * 1000:4.0f} ms) slice {sl:5d} 44.1k>>{stt['rl']} e {stt['e']:2d} | "
          f"L ok {lok} | R err median {np.median(errs):5.1f} max {errs.max():5.0f}")


def sweep():
    from itertools import product
    bad = late = n = half = 0
    mult = [mu.mem_read(HI + hs("lr_divm") + i, 1)[0] for i in range(5)]       # sixteenths of a 1/4
    for bpm, div, oct_, (st, en, sw), fwd in product((40, 55, 70, 80, 92, 110, 128, 150, 174, 200, 255), range(5), (-1, 0, 1),
                                                     ((0, 99, 0), (3, 75, 0), (0, 99, 60), (50, 59, 20), (90, 99, 99)), (0, 1)):
        if fwd and st:
            continue
        s, med, p95, cnt, lok = check("", True, bpm=bpm, div=div, oct_=oct_, st=st, en=en, sw=sw, fwd=fwd, passes=None)
        want = 60 / bpm / 16 * mult[div] * SR
        n += 1
        t = min((abs(s["n"] / (want / k) - 1), k) for k in (1, 2, 4, 8))
        half += t[1] > 1
        wrong = med > 700 or p95 > 2500 or not lok
        bad += wrong
        late += t[0] > 0.002
        if wrong or t[0] > 0.002:
            print(f"bpm {bpm:3d} div {div} oct {oct_:2d} start {st:2d} end {en:2d} swell {sw:2d} {'FWD' if fwd else 'REV'}: chunk {s['n']:5d} of {want:7.0f} "
                  f"44.1k>>{s['rl']} | R err median {med:5.0f}, 95 % {p95:5.0f} of 20000 ({cnt} looked at){'' if lok else ' L WRONG'}")
    print(f"{n} settings: {bad} play something else than the chunk before, {late} not in time, {half} shorter than asked (half, a quarter, an eighth)")


if __name__ == "__main__" and "sweep" in sys.argv:
    sweep()
elif __name__ == "__main__":
    check("FREE 160 ms", lenms=160)
    check("FREE 390 ms (22k)", lenms=390)
    check("92 bpm 1/8", bpm=92, div=1)
    check("92 bpm 1/4 (11k)", bpm=92, div=3)
    check("160 ms oct +1", lenms=160, oct_=1)
    check("160 ms oct -1", lenms=160, oct_=-1)
    check("92 bpm 1/4 oct -1", bpm=92, div=3, oct_=-1)
    check("START 20 END 39", lenms=160, st=20, en=39)
    check("1/8 START 50 END 59", bpm=92, div=1, st=50, en=59)
    check("160 ms FB 40 (+repeats)", lenms=160, pfb=40)
    check("FWD 92 bpm 1/16 oct +1", bpm=92, div=0, oct_=1, fwd=1)
    check("FWD 80 ms oct +1", lenms=80, oct_=1, fwd=1)
    check("FWD 150 ms oct +1", lenms=150, oct_=1, fwd=1)
    check("FWD 300 ms oct +1 (22k)", lenms=300, oct_=1, fwd=1)
    check("FWD 160 ms oct 0", lenms=160, fwd=1)
    check("FWD 390 ms oct 0 (22k)", lenms=390, fwd=1)
    check("FWD 160 ms oct -1", lenms=160, oct_=-1, fwd=1)
    check("FWD 92 bpm 1/4 oct -1", bpm=92, div=3, oct_=-1, fwd=1)
    check("FWD 92 1/4 START 50 (unused)", bpm=92, div=3, st=50, en=59, fwd=1)
    check("FWD 80 ms oct +1 FB 60", lenms=80, oct_=1, fwd=1, pfb=60)   # shimmer: R differs on purpose   # feedback adds the repeats: R differs on purpose
