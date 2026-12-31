"""Boot an S2000 with Rosetta from a SCSI disk image (BlueSCSI, ZuluSCSI, SCSI2SD): no floppy, no Gotek.

  py -3.11 -I tools/mkhd.py ROSETTA.img                         -> "HD50_512 ROSETTA nnnC.hda": a new 60 MB disk
  py -3.11 -I tools/mkhd.py ROSETTA.img --into MINE.hda         -> a copy of MINE.hda with Rosetta in it, sounds kept
  py -3.11 -I tools/mkhd.py --check ANY.hda                     what is on it, and does it boot

  ROSETTA.img = your own Rosetta floppy (tools/mkbaby.py), 0.31 or newer. --out FILE, --mb N (new disk, 2-510),
  --no-sounds (only the system, not the floppy's programs and samples).

What the boot chip wants (its code, and the original chip running in tools/rom_emu.py against tools/scsi_emu.py):
SCSI ID 5, 512 or 1024 byte blocks, partition A, volume 1, the FIRST file of type 63h there with 0Ah in byte 15 of its
folder entry. It loads size >> 16 pieces of 64 KB to 5000:0000 and starts them. Rosetta's extra code is the fifth piece:
0.54 finds it in RAM, 0.31 - 0.53 read those 64 KB from the same file again. Both want the file to be 320 KB long. Up to
0.53 the floppy's own OS file is shorter, so a copy of it made with a disk tool ends in ROSETTA+ FAILED.
Layout of a new disk = byte for byte what the S2000's own FORMAT writes, the file = what its SAVE, System writes.
"""
import argparse
import os
import struct
import sys

CLU, VOL, FAT, OS_TYPE = 8192, 0xCA, 0x70A, 0x63
PART = 7680                                         # clusters in a full 60 MB partition
SYS, DIR_END, FILE_END = 0x4000, 0x8000, 0xC000     # FAT marks; 0 = free, else the next cluster
CHARS = "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-."
OS_LEN, HI_AT = 0x50000, 0x40000
SOUNDS = (0x70, 0x73, 0xF0, 0xF3)                   # programs and samples


class Bad(Exception):
    pass


def enc(s, n=12):
    return bytes(CHARS.index(c) if c in CHARS else 10 for c in s.upper()[:n].ljust(n))


def dec(b):
    return "".join(CHARS[c] if c < len(CHARS) else "?" for c in b).rstrip()


# ---- the floppy
def floppy_files(img):
    """[(12 name bytes, 4 bytes, type, data)] of a 1.6 MB Akai floppy image"""
    if len(img) != 1638400:
        raise Bad("the floppy image has to be a raw .img of 1,638,400 bytes (not .hfe)")
    fat, out = struct.unpack_from("<1600H", img, 0x600), []
    for i in range(512):
        e = img[0x1400 + 24 * i:0x1418 + 24 * i]
        if not e[16]:
            continue
        size, b, d = int.from_bytes(e[17:20], "little"), e[20] | e[21] << 8, b""
        while 17 <= b < 1600 and len(d) < size:
            d += img[b * 1024:b * 1024 + 1024]
            b = fat[b]
        if len(d) < size:
            raise Bad(f"the floppy image is damaged ({dec(e[:12])} is cut off)")
        out.append((bytes(e[:12]), bytes(e[12:16]), e[16], d[:size]))
    return out


def rosetta(img):
    """-> version text, the 320 KB OS file, the floppy's sounds"""
    files = floppy_files(img)
    system = [f for f in files if f[2] == OS_TYPE]
    if not system:
        raise Bad("no operating system on that floppy")
    d = system[0][3]
    if d[HI_AT:HI_AT + 4] != b"RSHI":
        raise Bad("that floppy has no Rosetta on it (or one older than the extra 64 KB)")
    v = struct.unpack_from("<H", d, HI_AT + 4)[0]
    if v < 0x31:
        raise Bad(f"Rosetta 0.{v:02x} can't start from a SCSI disk: 0.31 or newer is needed")
    k = d.find(b"S2000 v0.")
    name = d[k + 7:k + 13].decode("ascii", "replace").strip(" *\0") if k >= 0 else f"0.{v:02x}"
    return name, d.ljust(OS_LEN, b"\0"), [f for f in files if f[2] in SOUNDS]


# ---- the hard disk
def header(clusters):
    """the first 0x70A bytes, as FORMAT writes them: signature, checksum, 100 inactive volumes"""
    words = [clusters] + [i * 0x0D05 & 0xFFFF for i in range(98)]
    h = struct.pack("<99H", *words) + struct.pack("<I", sum(words))
    return h + b"".join(enc(f"VOLUME {i:03d}") + bytes(4) for i in range(1, 101))


def fmt(mb):
    """a new disk. One 60 MB partition after the other, the last one takes the rest"""
    if not 2 <= mb <= 510:
        raise Bad("--mb: 2 to 510")
    left, sizes = mb * 128, []
    while left >= 128 and len(sizes) < 17:
        sizes.append(min(left, PART))
        left -= sizes[-1]
    img, at = bytearray(mb << 20), 0
    for n in sizes:
        h = header(n)
        img[at:at + len(h)] = h
        struct.pack_into("<3H", img, at + FAT, SYS, SYS, SYS)
        at += n * CLU
    struct.pack_into("<128H", img, 0x4400, *(i * 0x270F & 0xFFFF for i in range(128)))       # the partition table: sector 34
    struct.pack_into(f"<{len(sizes) + 2}H", img, 0x4500, len(sizes), *sizes, sum(sizes) & 0xFFFF)
    img[0x4600:0x4604] = b"TAGS"
    for i in range(26):
        img[0x4604 + 12 * i:0x4610 + 12 * i] = enc(f"TAG {chr(65 + i)}")
    return img


class Part:
    """partition A of a disk image"""

    def __init__(self, img):
        self.img = img
        if len(img) < 3 * CLU or img[4:12] != bytes.fromhex("050d0a1a0f271434"):
            raise Bad("not an Akai hard disk image (no Akai partition at its start)")
        self.n = min(struct.unpack_from("<H", img, 0)[0], len(img) // CLU)
        words = struct.unpack_from("<99H", img, 0)
        if any(words[1 + i] != i * 0x0D05 & 0xFFFF for i in range(98)) or struct.unpack_from("<I", img, 0xC6)[0] != sum(words):
            raise Bad("the first partition's header is damaged")

    def fat(self, c, v=None):
        if v is None:
            return struct.unpack_from("<H", self.img, FAT + 2 * c)[0]
        struct.pack_into("<H", self.img, FAT + 2 * c, v)

    def chain(self, c):
        out = []
        while 3 <= c < self.n and len(out) <= self.n:
            out.append(c)
            c = self.fat(c)
        return out, c                               # c = what ended it

    def free(self):
        return [c for c in range(3, self.n) if not self.fat(c)]

    def volume(self, i):
        a = VOL + 16 * i
        kind, first = struct.unpack_from("<HH", self.img, a + 12)
        return dec(self.img[a:a + 12]), kind, first

    def folder(self, i):
        """-> where in the image each of the volume's 24-byte entries is"""
        _, kind, first = self.volume(i)
        if not kind & 1:
            return []
        clus = self.chain(first)[0]
        size, per = (0x2FD0, CLU) if kind & 2 else (0xBD0, CLU)
        # an entry never crosses a cluster in the S1000 folder; in the S3000 one it does (8192 / 24 is not whole)
        return [[clus[(24 * e + k) // per] * CLU + (24 * e + k) % per for k in range(24)] for e in range(size // 24)
                if (24 * e + 23) // per < len(clus)]

    def entry(self, where, data=None):
        if data is None:
            return bytes(self.img[a] for a in where)
        for a, b in zip(where, data):
            self.img[a] = b

    def files(self, i):
        return [(w, e) for w in self.folder(i) for e in [self.entry(w)] if e[16]]

    def write(self, data):
        """data into free clusters -> the first one"""
        need, room = -(-len(data) // CLU), self.free()
        if need > len(room):
            raise Bad(f"partition A is full: {len(room) * 8} KB free, {need * 8} KB needed. Delete something in it first")
        cs = room[:need]
        for k, c in enumerate(cs):
            self.img[c * CLU:(c + 1) * CLU] = data[k * CLU:(k + 1) * CLU].ljust(CLU, b"\0")
            self.fat(c, cs[k + 1] if k + 1 < need else FILE_END)
        return cs[0]

    def drop(self, first):
        for c in self.chain(first)[0]:
            self.fat(c, 0)

    def activate(self, i, name):
        """a new, empty S3000 volume"""
        room = self.free()
        if len(room) < 2:
            raise Bad("partition A is full")
        a, b = room[:2]
        self.fat(a, b)
        self.fat(b, DIR_END)
        self.img[a * CLU:(a + 1) * CLU] = bytes(CLU)
        self.img[b * CLU:(b + 1) * CLU] = bytes(0xFD6) + b"\x32\x09\x0c\xff" + bytes(CLU - 0xFDA)    # as the S2000 starts one
        self.img[VOL + 16 * i:VOL + 16 * i + 16] = enc(name) + struct.pack("<HH", 3, a)

    def put(self, i, name, kind, data, extra=b"\0\0\x06\x0a"):
        """a file into volume i. An OS takes the place of the volume's first OS, so the boot chip meets it first"""
        old = [(w, e) for w, e in self.files(i) if e[16] & 0x7F == kind & 0x7F and (kind == OS_TYPE or e[:12] == name)]
        if old:
            where = old[0][0]
            self.drop(old[0][1][20] | old[0][1][21] << 8)
        else:
            spare = [w for w in self.folder(i) if not self.entry(w)[16]]
            if not spare:
                raise Bad(f"volume {i + 1} is full")
            where = spare[0]
        first = self.write(data)
        self.entry(where, name + extra + bytes([kind]) + len(data).to_bytes(3, "little") + struct.pack("<HH", first, 0x1100))


def install(img, version, system, sounds):
    p = Part(img)
    if not p.volume(0)[1] & 1:
        p.activate(0, "ROSETTA")
    p.put(0, enc("ROSETTA " + version.replace("0.", "0").upper()), OS_TYPE, system)
    have = {(e[:12], e[16] & 0x7F) for _, e in p.files(0)}
    for name, extra, kind, data in sounds:
        if (name, kind & 0x7F) not in have:         # never over somebody's own sound of the same name
            p.put(0, name, kind, data, extra)
    return p


def check(img):
    """-> (list of lines, list of problems)"""
    lines, bad = [], []
    p = Part(img)
    owner = {}
    for i in range(100):
        name, kind, first = p.volume(i)
        if not kind & 1:
            continue
        clus, end = p.chain(first)
        want = 2 if kind & 2 else 1
        if len(clus) < want:
            bad.append(f"volume {i + 1} {name}: its folder is cut off")
        for c in clus:
            owner.setdefault(c, []).append(f"volume {i + 1}'s folder")
        fs = p.files(i)
        lines.append(f"volume {i + 1:3d} {name:12s} {len(fs)} files")
        for _, e in fs:
            size, at = int.from_bytes(e[17:20], "little"), e[20] | e[21] << 8
            clus, end = p.chain(at)
            if len(clus) * CLU < size:
                bad.append(f"{name} / {dec(e[:12])}: {size} bytes, but only {len(clus) * 8} KB of it are on the disk")
            for c in clus:
                owner.setdefault(c, []).append(f"{name} / {dec(e[:12])}")
    for c, who in owner.items():
        if len(who) > 1:
            bad.append(f"cluster {c} belongs to {' and '.join(who[:3])}")
            break
    # the boot chip's own rules
    vol, kind, _ = p.volume(0)
    system = [e for _, e in p.files(0) if e[16] & 0x7F == OS_TYPE] if kind & 1 else []
    if not system:
        bad.append("it won't boot: no operating system in volume 1")
    else:
        e = system[0]
        clus = p.chain(e[20] | e[21] << 8)[0]
        d = b"".join(bytes(img[c * CLU:(c + 1) * CLU]) for c in clus)
        lines.append(f"boots: {dec(e[:12])}, {len(clus) * 8} KB")
        if e[15] != 0x0A:
            bad.append("it won't boot: the OS file isn't marked for an S2000")
        if d[HI_AT:HI_AT + 4] != b"RSHI":
            bad.append("no Rosetta extras in the OS file: ROSETTA+ FAILED, or it is a stock OS")
        elif len(clus) < 40:
            bad.append(f"ROSETTA+ FAILED: the OS file is {len(clus) * 8} KB on the disk, it has to be 320 KB")
    lines.append(f"free in partition A: {len(p.free()) * 8 / 1024:.1f} MB")
    return lines, bad


def main():
    a = argparse.ArgumentParser(usage=__doc__)
    a.add_argument("floppy", nargs="?")
    a.add_argument("--into")
    a.add_argument("--out")
    a.add_argument("--mb", type=int, default=60)
    a.add_argument("--no-sounds", action="store_true")
    a.add_argument("--check")
    o = a.parse_args()
    if o.check:
        lines, bad = check(bytearray(open(o.check, "rb").read()))
        print("\n".join(lines + ["PROBLEM: " + b for b in bad]))
        return 1 if bad else 0
    if not o.floppy:
        a.error("which Rosetta floppy image?")
    version, system, sounds = rosetta(open(o.floppy, "rb").read())
    img = bytearray(open(o.into, "rb").read()) if o.into else fmt(o.mb)
    install(img, version, system, [] if o.no_sounds else sounds)
    lines, bad = check(img)
    out = o.out or os.path.join(os.path.dirname(o.into or o.floppy), f"HD50_512 ROSETTA {version.replace('0.', '0')}.hda")
    if bad:
        raise Bad("; ".join(bad))
    if o.into and os.path.exists(out) and os.path.samefile(out, o.into):
        raise Bad("that would write over your own image: give another name with --out")
    with open(out, "wb") as f:
        f.write(img)
    print("\n".join(lines + [f"{out}: {len(img) >> 20} MB. Put it in the root of the SD card, SCSI ID 5, no floppy in the drive."]))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Bad as e:
        sys.exit(f"mkhd: {e}")
