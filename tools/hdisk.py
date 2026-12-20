"""A small Akai hard disk (S3000 layout, one 4 MB partition) for the panel's SCSI drive.

  python hdisk.py OUT.img [FLOPPY.img]     a drum kit made here + every program and sample from that boot floppy
Layout: akai_tool docs/FORMAT.md. Read back with akaitool's own reader before it is written.
"""
import os
import struct
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import testkit  # noqa: E402  (finds akaitool)
from akaitool.akai import LM_NOLOOP, LM_TO_END, T_PROG1, T_SAMP3, Keygroup, Program, Sample, Zone, enc_name  # noqa: E402
from akaitool.image import _header, program_bytes, sample_bytes  # noqa: E402

CLUSTER, CLUSTERS, VOL_AT, FAT_AT, SR = 8192, 512, 0xCA, 0x70A, 44100


def drums():
    rng = np.random.default_rng(7)

    def t(s):
        return np.arange(int(s * SR)) / SR

    def out(x):
        x = np.asarray(x, float)
        x[-220:] *= np.linspace(1, 0, 220)
        return (x / np.abs(x).max() * 30000).astype(np.int16)

    def noise(s, dec, hp=0.0):
        n = rng.uniform(-1, 1, int(s * SR))
        if hp:
            n = n - np.convolve(n, np.ones(int(1 / hp)) * hp, "same")
        return n * np.exp(-t(s) / dec)

    def sweep(s, f0, f1, fd, dec):
        f = f1 + (f0 - f1) * np.exp(-t(s) / fd)
        return np.sin(2 * np.pi * np.cumsum(f) / SR) * np.exp(-t(s) / dec)

    def metal(s, dec):
        return sum(np.sign(np.sin(2 * np.pi * f * t(s))) for f in (3187, 4210, 5311, 6043, 7411, 8530)) / 6 * np.exp(-t(s) / dec) + noise(s, dec, .25) * .7

    clap = np.zeros(int(.3 * SR))
    for at, dec in ((0, .006), (.011, .006), (.022, .06)):
        n = noise(.25, dec, .1)
        k = int(at * SR)
        clap[k:k + len(n)] += n[:len(clap) - k]
    return [("KICK", out(sweep(.45, 190, 48, .03, .16))), ("SNARE", out(sweep(.28, 260, 180, .02, .08) * .7 + noise(.28, .07, .1))),
            ("CLAP", out(clap)), ("HAT SHUT", out(metal(.09, .018))), ("HAT OPEN", out(metal(.45, .13))),
            ("TOM LOW", out(sweep(.5, 150, 88, .06, .18))), ("TOM HIGH", out(sweep(.4, 260, 160, .05, .13))),
            ("RIM", out(sweep(.06, 1900, 1650, .01, .012) + noise(.06, .005))), ("COWBELL", out((np.sign(np.sin(2 * np.pi * 562 * t(.35))) + np.sign(np.sin(2 * np.pi * 845 * t(.35)))) * np.exp(-t(.35) / .09))),
            ("ZAP", out(sweep(.35, 4200, 60, .05, .14)))]


def kit(name, sounds, first=36, number=20):            # number: programs with the same one play together; the ROSETTA floppy has 1-9
    """files of one program: sound i on pad i (key first+i), always at its own pitch"""
    kgs = []
    files = []
    for i, (nm, pcm) in enumerate(sounds):
        key = first + i
        files.append((nm, T_SAMP3, sample_bytes(Sample(nm, pcm, root=key, loop_mode=LM_TO_END), T_SAMP3)))
        kgs.append(Keygroup(lo=key, hi=key, zones=[Zone(sample=nm)]))
    return [(name, T_PROG1, program_bytes(Program(name, kgs, number), T_PROG1))] + files


def floppy_files(img):
    """(name, type, bytes) of the programs and samples on an Akai HD floppy"""
    fat = struct.unpack_from("<1600H", img, 0x600)
    for i in range(512):
        e = img[0x1400 + 24 * i:0x1400 + 24 * i + 24]
        if e[16] not in (0x70, 0x73, 0xF0, 0xF3):
            continue
        size, b = int.from_bytes(e[17:20], "little"), e[20] | e[21] << 8
        d = b""
        while 17 <= b < 1600 and len(d) < size:
            d += img[b * 1024:b * 1024 + 1024]
            b = fat[b]
        assert len(d) >= size, "broken chain"
        yield e[:12], e[16], d[:size]


def build(volumes):
    """volumes: [(name, [(name or 12 Akai bytes, type, data)])]"""
    img = bytearray(CLUSTER * CLUSTERS)
    img[:VOL_AT] = _header(CLUSTERS)
    fat = [0] * CLUSTERS
    fat[0:3] = [0x4000] * 3
    at = 3
    for v, (vname, files) in enumerate(volumes):
        img[VOL_AT + 16 * v:VOL_AT + 16 * v + 16] = enc_name(vname) + struct.pack("<HH", 3, at)
        d = at
        fat[d], fat[d + 1] = d + 1, 0x8000          # an S3000 folder is a chain of two, 0x8000 ends it (seen on hw 2026-12-20)
        at += 2
        for i, (nm, ft, data) in enumerate(files):
            n = -(-len(data) // CLUSTER)
            assert at + n <= CLUSTERS, "the disk is full"
            nm = nm if isinstance(nm, bytes) else enc_name(nm)
            img[d * CLUSTER + 24 * i:d * CLUSTER + 24 * i + 24] = nm + b"\x00\x00\x06\x0a" + bytes([ft]) + len(data).to_bytes(3, "little") + struct.pack("<HH", at, 0x1100)
            img[at * CLUSTER:at * CLUSTER + len(data)] = data
            for c in range(n):
                fat[at + c] = at + c + 1 if c + 1 < n else 0xC000
            at += n
    struct.pack_into(f"<{CLUSTERS}H", img, FAT_AT, *fat)
    return bytes(img), at * CLUSTER


if __name__ == "__main__":
    vols = [("WIFI DRUMS", kit("WIFI DRUMS", drums()))]
    if len(sys.argv) > 2:
        vols.append(("ROSETTA", list(floppy_files(open(sys.argv[2], "rb").read()))))
    img, used = build(vols)
    open(sys.argv[1], "wb").write(img)
    print(f"{sys.argv[1]}: {used // 1024} of {len(img) // 1024} KB used")
    for n, f in vols:
        print(f"  {n}: {len(f)} files, {sum(len(x[2]) for x in f) // 1024} KB")
