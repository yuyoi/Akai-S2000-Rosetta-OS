"""A new Rosetta build into a running S2000 over Wi-Fi: no stick, no restart, the samples stay in memory. (A restart brings the stick's build back.)

  py -3 -I tools/hotswap.py PANEL_ADDRESS build/S2K_ROSETTA_037C build/S2K_ROSETTA_038C [--look]

1 the effect goes off, 2 the build goes into spare RAM (4500:0000 on = the live reverse's memory, free while no effect is on; a build up to
0.48: 4A00:0000), 3 the S2000 checks the sum and swaps it in between two ticks with the
interrupts off (src/hotswap.asm), 4 everything is read back, 5 the effect comes on again. --look only checks that the running build is OLD.
NEW's folder has to hold its maps (rosetta_hi.map: build/ has the last build's). Play nothing meanwhile.
"""
import os
import re
import struct
import subprocess
import sys
import time
import urllib.request

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from wifilab import Wifi  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
OS_AT, STG = 17 * 1024, 0x4500                      # (main() sets STG)
HI, MENU, LOADER = 0x40000, 0x3EA00, 0x3E020
_NASM_LOCAL = os.path.join(ROOT, "..", "esp32_utility_box", "gp16", "tools", "nasm-2.16.03", "nasm.exe")
NASM = os.environ.get("NASM") or (_NASM_LOCAL if os.path.exists(_NASM_LOCAL) else "nasm")        # (as in mkbaby.py)


def os_of(prefix):
    """the OS + its hi code, exactly: the hi code ends with kn_blk, its first 1 KB-aligned empty block (16 KB up to 0.48,
    17 KB in 0.49; the test kit's samples follow it on the floppy)"""
    o = open(prefix + ".img", "rb").read()[OS_AT:]
    kn = next(i for i in range(HI, HI + 0x4C00, 1024) if not any(o[i:i + 1024]))
    return o[:kn + 1024]


def one(pattern, data, what):
    m = list(re.finditer(pattern, data, re.S))
    assert len(m) == 1, f"{what}: {len(m)} places"
    return m[0]


def ret_at(o):
    """lfo_hook: call LOAD_SEG:0000 / pop ax / retf -> the offset after the call"""
    return one(rb"\x9A\x00\x00\x02\x3E(?=\x58\xCB)", o[MENU:HI], "lfo_hook").end()


def symbol(name, folder=os.path.join(ROOT, "build")):
    s = open(os.path.join(folder, "rosetta_hi.map")).read()
    return int(re.search(r"^\s*([0-9A-F]+)\s+[0-9A-F]+\s+" + name + r"\s*$", s, re.M)[1], 16)


def package(old, new, knobs, folder=os.path.join(ROOT, "build")):
    """-> the bytes for STG:0000"""
    hi = bytearray(new[HI:])
    kn = symbol("kn_blk", folder)
    assert not any(hi[kn:kn + 1024]), f"the maps in {folder} are not this build's"
    hi[kn:kn + 1024] = knobs
    rec, i = [], 0
    while i < MENU:                                     # the OS itself: only the bytes that changed
        if old[i] == new[i]:
            i += 1
            continue
        a = i & ~1
        while i < MENU and old[i:i + 8] != new[i:i + 8]:
            i += 1
        rec.append((a, bytes(new[a:(i + 1) & ~1])))
    menu = new[MENU:HI].rstrip(b"\0")
    diff = sorted({i & ~1 for i in range(MENU, HI) if old[i] != new[i]})
    if len(diff) > 16:                                  # the same menu code needn't travel (it made 0.49J too big for the room)
        rec.append((MENU, menu + bytes(len(menu) & 1)))
    else:
        rec += [(i, bytes(new[i:i + 2])) for i in diff]                                        # only its version number (0.54)
    rec.append((HI, bytes(hi)))
    data = b"".join(struct.pack("<HHH", len(d) // 2, a & 15, a >> 4) + d for a, d in rec) + b"\0\0"
    out = os.path.join(ROOT, "build", "hotswap.bin")
    subprocess.run([NASM, "-f", "bin", "-o", out, os.path.join(ROOT, "src", "hotswap.asm")], check=True)
    stub = bytearray(open(out, "rb").read())
    s = 0
    for (w,) in struct.iter_unpack("<H", data):
        s = ((s << 1 | s >> 15) + w) & 0xFFFF
    j = one(rb"\xEA\x09\x00\x00\x40", old[LOADER:LOADER + 480], "the loader's jump").start() + 1
    assert one(rb"\xEA\x09\x00\x00\x40", new[LOADER:LOADER + 480], "the new loader's jump").start() + 1 == j
    struct.pack_into("<HHHHH", stub, 7, j, ret_at(old), ret_at(new), len(data) // 2, s)
    assert STG * 16 + len(stub) + len(data) <= 0x50000, f"{len(stub) + len(data)} B don't fit into the S2000's spare RAM"
    return bytes(stub) + data, rec, j


def fxpage(ip, n):
    return bytes.fromhex(urllib.request.urlopen(f"http://{ip}/fx?n={n}", timeout=8).read().decode())


def fx(ip):
    b = fxpage(ip, 0)
    return dict(on=b[1], count=b[2], WET=b[3], FB=b[4], IN=b[6], WILD=b[7], TIME=b[8] | b[9] << 8, RATE=b[10] | b[11] << 8, FBMAX=fxpage(ip, b[1])[31])


def main():
    global STG
    assert re.search(r"_0(\d\d)[A-Z]", sys.argv[2]), "OLD's file name has to hold its version, like build/S2K_ROSETTA_053C"
    ip, old, new = sys.argv[1], os_of(sys.argv[2]), os_of(sys.argv[3])
    was = fx(ip)
    with Wifi(ip) as lab:
        ver = lab.ping()
        want = int(re.search(r"_0(\d\d)[A-Z]", sys.argv[2])[1])
        print(f"the S2000 runs {ver:#06x}, effect now {was}")
        assert ver == int(str(want), 16), "not the old build you named"
        STG = 0x4500 if ver >= 0x49 else 0x4A00           # 44 KB of room or 24 (0.54's package is 26)
        for a in (MENU + 0x60, MENU + ret_at(old) - 24, HI + 0x10, HI + 0x1000, HI + 0x2000, LOADER + 6):      # (a few variables may lie in between)
            same = sum(x == y for x, y in zip(lab.peek(a >> 4, a & 15, 48), old[a:a + 48]))
            assert same > 41, f"{a:#x} is not as in the old build: {same} of 48 B"
        okn = old[HI:].rstrip(b"\0")
        print(f"  it is that build (hi code {len(okn)} B)")
        if "--look" in sys.argv:
            return
        t = time.time()
        k = 0x3800 if ver == 0x37 else len(old) - HI - 1024   # the running build's saved knobs: its hi code's last 1 KB (0.49 moved it)
        knobs = lab.peek(HI >> 4, k, 1024)
        assert knobs[:4] in (b"RKNB", bytes(4)), knobs[:8].hex()
        knobs = knobs[:0x40] + bytes(0x1C0) + knobs[0x200:0x280] + bytes(0x180)  # (from 0.40 on the still taps' list lives in between)
        pkg, rec, j = package(old, new, knobs, os.path.dirname(os.path.abspath(sys.argv[3])))
        lab.send([0xB0, 102, 0])
        for i in range(0, len(pkg), 64):
            lab.poke(STG, i, pkg[i:i + 64])
        assert lab.peek(STG, 0, 17 + 48) == pkg[:65], "the start did not arrive whole: nothing changed"
        print(f"  {len(pkg)} B sent in {time.time() - t:.0f} s")
        lab.poke(LOADER >> 4, j, struct.pack("<HH", 0, STG))
        for _ in range(50):
            time.sleep(0.1)
            st, tries = struct.unpack("<HH", lab.peek(STG, 3, 4))
            if st in (1, 2):
                break
        if st != 1:
            lab.poke(LOADER >> 4, j, struct.pack("<HH", 9, HI >> 4))
            raise SystemExit(f"not swapped (status {st}, waited {tries}): the old build runs on")
        print(f"  swapped in (it waited {tries} passes); the S2000 says {lab.ping():#06x}")
        bad = 0
        osrec = [(a, d) for a, d in rec if a < MENU]
        for a, d in osrec:
            bad += lab.peek(a >> 4, a & 15, len(d)) != d
        code = new[HI:][:0x2800]                        # (its variables live in between: compare the code most of it is)
        got = lab.peek(HI >> 4, 0, len(code))
        print(f"  read back: OS bytes wrong in {bad} of {len(osrec)} places, hi code {sum(x != y for x, y in zip(code, got))} of {len(code)} B "
              f"differ (variables), {time.time() - t:.0f} s")
        if was["on"] or was["WET"] != 99 or was["IN"]:
            if was["on"]:
                lab.send([0xB0, 102, -(-was["on"] * 128 // fx(ip)["count"])])
                time.sleep(0.5)
            now = fx(ip)
            for cc, nm, lo, hi_ in ((103, "WET", 0, 99), (104, "TIME", 25, 200), (105, "FB", 0, was["FBMAX"]), (106, "RATE", 10, 400), (107, "IN", 0, 99), (108, "WILD", 0, 1)):
                if hi_ and was[nm] != now[nm]:          # (a CC has 128 steps: RATE 100 came back as 102)
                    lab.send([0xB0, cc, min(127, -(-(was[nm] - lo) * 127 // (hi_ - lo)))])
                    time.sleep(0.1)
            time.sleep(0.5)
    print("effect now", fx(ip), "before", was)
    print("Press HOME on the S2000 once: the page on its screen was opened by the old build.")


if __name__ == "__main__":
    main()
