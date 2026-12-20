"""SKY: a synth folder for the panel's SCSI drive. Every sound is made here, from nothing.

  python synthdisk.py make OUTDIR          SKY.img (a drive with only this folder) + preview.wav
  python synthdisk.py send ADDRESS         adds the folder to the drive of a panel (what is on it stays)
The pads are made in the frequency domain (Paul Nasca's PADsynth idea): they repeat without a seam by themselves.
Programs: SKY CHORDS (bank A: 8 chords, 4 growls, 4 bells, bank B: 16 bells), SKY PAD, WILD GROWL, GLASS BELL (across the keys).
"""
import os, struct, sys, urllib.request, wave
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hdisk as hd  # noqa: E402
from akaitool.akai import LM_LOOP_REL, LM_NOLOOP, T_PROG1, T_SAMP3, Keygroup, Loop, Program, Sample, Zone, enc_name, read_program, read_sample  # noqa: E402
from akaitool.image import program_bytes, sample_bytes  # noqa: E402

SR, N, G = 44100, 1 << 17, 32
hz = lambda n: 440 * 2 ** ((n - 69) / 12)
F = np.fft.rfftfreq(N, 1 / SR)


def cloud(parts, seed):
    """parts: (Hz, strength, width in cents). Each becomes a soft hump of random phases = many slow voices. One seamless round of N"""
    amp = np.zeros(len(F))
    for f, a, cents in parts:
        if f < 16000:
            w = max(f * (2 ** (cents / 1200) - 1), .35)
            lo, hi = np.searchsorted(F, [f - 5 * w, f + 5 * w])
            hump = np.exp(-((F[lo:hi] - f) / w) ** 2)
            amp[lo:hi] += a * hump / np.sqrt((hump ** 2).sum() + 1e-12)
    return np.fft.irfft(amp * np.exp(2j * np.pi * np.random.default_rng(seed).uniform(0, 1, len(F))), N)


bump = lambda f, c, w: np.exp(-(np.log2(f / c) / w) ** 2)


def pad(note, side):
    f, p = hz(note), []
    for h in range(1, 90):
        x = f * h
        p.append((x, h ** -.95 / (1 + (x / 6000) ** 2) * (1 + .9 * bump(x, 700, .5) + .7 * bump(x, 1150, .4)), 13 + 5 * h ** .5))       # the strings, with a bit of "ah"
        p.append((2 * x, .42 * h ** -1.1 / (1 + (x / 7000) ** 2), 26))                                                                     # the octave above, wider
        p.append((3 * x, .14 * h ** -1.3, 34))                                                                                            # a glimmer of the fifth over that
    return cloud(p, note * 10 + side)


def sub(note):
    f = round(hz(note) * N / SR) * SR / N
    t = np.arange(N) / SR
    x = np.sin(2 * np.pi * f * t) + .35 * np.sin(4 * np.pi * f * t + .4)
    return x * .8 + cloud([(hz(note) * h, h ** -1.6, 9) for h in range(1, 14)], 5) / .02 * .02


def growl(note):
    """a fat saw stack talking through a moving mouth: wow - yeah - wow, 8 times a round, every fourth one wide open"""
    f, t, out = hz(note), np.arange(N) / N, np.zeros(N)
    wob = .5 - .5 * np.cos(2 * np.pi * 8 * t)
    turn = .5 - .5 * np.cos(2 * np.pi * 2 * t)
    mouth1 = 260 * (3.2 + 1.5 * turn) ** wob
    mouth2 = 800 * (2.6 + 1.2 * turn) ** (wob ** 1.4)
    rng = np.random.default_rng(3)
    for d in (-17, -9, 0, 8, 16):
        k0 = round(f * 2 ** (d / 1200) * N / SR)                # whole rounds, so it repeats without a seam
        ph = rng.uniform(0, 1, 90)
        for h in range(1, 90):
            x = k0 * h * SR / N
            if x > 14000:
                break
            g = 1 / (1 + (x / mouth1) ** 4) + 1.5 * np.exp(-(np.log2(x / mouth1) / .33) ** 2) + 1.1 * np.exp(-(np.log2(x / mouth2) / .25) ** 2)
            out += g / h * np.sin(2 * np.pi * (k0 * h * t + ph[h]))
    out /= np.abs(out).max()
    return np.tanh(out * 2.6)


def bell(note):
    n = int(2.6 * SR)
    t, f, x = np.arange(n) / SR, hz(note), np.zeros(n)
    for d, pan in ((1, 1), (1.003, .7)):
        x += pan * np.exp(-t / .9) * np.sin(2 * np.pi * f * d * t + 1.7 * np.exp(-t / .22) * np.sin(2 * np.pi * f * 3.5 * t))
        x += pan * .35 * np.exp(-t / .5) * np.sin(4 * np.pi * f * d * t + .7 * np.exp(-t / .1) * np.sin(2 * np.pi * f * 7 * t))
    room = np.random.default_rng(8).normal(0, 1, n) * np.exp(-t / .55) * np.clip(t / .02, 0, 1)
    k = 2 * n
    room = np.fft.irfft(np.fft.rfft(room) / (1 + (np.fft.rfftfreq(n, 1 / SR) / 2600) ** 2), n)          # a warm room, no hiss
    wet = np.fft.irfft(np.fft.rfft(x, k) * np.fft.rfft(room, k), k)[:n]
    x = x / np.abs(x).max() + .38 * wet / np.abs(wet).max()
    return x * np.clip((n - np.arange(n)) / (.5 * SR), 0, 1) ** 1.5


def level(x, rms, peak=30000):
    x = x * (rms / np.sqrt((x ** 2).mean()))
    if np.abs(x).max() > peak:                                  # round the few highest tops
        x = np.where(np.abs(x) > .7 * peak, np.sign(x) * (.7 + .3 * np.tanh((np.abs(x) / peak - .7) / .3)) * peak, x)
    return x


def looped(name, x, root, rms):
    x = np.round(level(x, rms)).astype(np.int16)
    return Sample(name, np.concatenate([x[-G:], x, x[:G]]), root=root, loops=[Loop(G, G + N, 9999)], loop_mode=LM_LOOP_REL)


def sounds():
    b = bell(72)
    return [looped(f"SKY {r} {'LR'[s]}", pad(r, s), r, 6500) for r in (50, 64) for s in (0, 1)] + \
        [looped("SKY SUB", sub(36), 36, 9000), looped("WILD", growl(36), 36, 10000),
         Sample("GLASS", np.round(b / np.abs(b).max() * 30000).astype(np.int16), root=72, loop_mode=LM_NOLOOP)]


CHORDS = [(33, 55, 60, 64, 71), (29, 57, 60, 64, 67), (36, 55, 59, 62, 64), (31, 57, 59, 62, 67),       # Am9  Fmaj9  Cmaj9  G6/9
          (38, 53, 57, 60, 64), (28, 55, 59, 62, 66), (34, 57, 62, 64, 65), (28, 56, 59, 62, 65)]       # Dm9  Em9  Bbmaj7#11  E7b9
GROWLS, BELLS = (33, 36, 38, 40), (72, 76, 79, 83)
BANK_B = (57, 60, 62, 64, 67, 69, 72, 74, 76, 79, 81, 84, 86, 88, 91, 93)
PAD_ENV, SUB_ENV, WILD_ENV, BELL_ENV = (dict(filter=99, amp_att=a, amp_dec=99, amp_sus=99, amp_rel=r, fil_att=0, fil_dec=99, fil_sus=99, fil_rel=99) for a, r in ((42, 62), (12, 50), (8, 38), (0, 70)))


def wide(note):
    r = 50 if note < 58 else 64
    return [Zone(f"SKY {r} L", pan=-42), Zone(f"SKY {r} R", pan=42)]


def programs():
    # programs with the same number play together on the S2000: 31-34 are free next to the ROSETTA floppy's 1-9
    at = lambda key, note, zones, env: Keygroup(lo=key, hi=key, tune=(note - key) * 100, zones=zones, env=dict(env))
    ch = []
    for i, c in enumerate(CHORDS):
        ch += [at(36 + i, c[0], [Zone("SKY SUB", loud=-16)], SUB_ENV)] + [at(36 + i, n, wide(n), PAD_ENV) for n in c[1:]]
    ch += [at(44 + i, n, [Zone("WILD")], WILD_ENV) for i, n in enumerate(GROWLS)]
    ch += [at(48 + i, n, [Zone("GLASS", loud=12)], BELL_ENV) for i, n in enumerate(BELLS)] + [at(52 + i, n, [Zone("GLASS", loud=12)], BELL_ENV) for i, n in enumerate(BANK_B)]
    key = lambda lo, hi, z, e: Keygroup(lo=lo, hi=hi, zones=z, env=dict(e))
    return [Program("SKY CHORDS", ch, 30, loudness=70), Program("SKY PAD", [key(24, 57, wide(50), PAD_ENV), key(58, 127, wide(64), PAD_ENV)], 31, loudness=75),
            Program("WILD GROWL", [key(24, 127, [Zone("WILD")], WILD_ENV)], 32), Program("GLASS BELL", [key(24, 127, [Zone("GLASS")], BELL_ENV)], 33)]


def files():
    S, P = sounds(), programs()
    for p in P:
        for k in p.keygroups:
            for z in k.zones:
                assert any(s.name == z.sample for s in S), z.sample
    out = [(p.name, T_PROG1, program_bytes(p, T_PROG1)) for p in P] + [(s.name, T_SAMP3, sample_bytes(s, T_SAMP3)) for s in S]
    for n, t, d in out:                                         # read back with the reader the CD tool uses
        r = read_program(d, t) if t == T_PROG1 else read_sample(d, t)
        assert r and r.name == n and (t != T_PROG1 or len(r.keygroups) == d[0x2A])
        if t == T_PROG1:
            src = next(p for p in P if p.name == n)
            assert [(k.lo, k.hi, k.tune, [z.sample for z in k.zones]) for k in r.keygroups] == [(k.lo, k.hi, k.tune, [z.sample for z in k.zones]) for k in src.keygroups]
        elif r.loops:
            assert (r.loops[0].start, r.loops[0].end) == (G, G + N)
    return out, S, P


# ---------------------------------------------------------------- a small player, only to hear it here
def play(S, prog, notes, seconds):
    """notes: (start s, length s, key, velocity)"""
    out, smp = np.zeros((int(seconds * SR), 2)), {s.name: s for s in S}
    for at, ln, key, vel in notes:
        for k in prog.keygroups:
            if not k.lo <= key <= k.hi:
                continue
            for z in k.zones:
                s = smp[z.sample]
                step = 2 ** ((key - s.root + k.tune / 100) / 12)
                rel = {62: 1.1, 50: .5, 38: .2, 70: 1.8}[k.env["amp_rel"]]
                att = {42: .12, 12: .01, 8: .005, 0: .001}[k.env["amp_att"]]
                n = min(int((ln + 3 * rel) * SR), len(out) - int(at * SR))
                pos = np.arange(n) * step
                if s.loops:
                    L = s.loops[0]
                    pos = np.where(pos >= L.end, L.start + (pos - L.start) % (L.end - L.start), pos)
                y = np.interp(pos, np.arange(s.n), s.pcm, right=0)
                t = np.arange(n) / SR
                e = np.minimum(t / att, 1) * np.where(t > ln, np.exp(-(t - ln) / rel * 2.5), 1) * vel / 127 * 10 ** (z.loud / 50 * 12 / 20)
                a = int(at * SR)
                out[a:a + n] += (y * e)[:, None] * [np.cos((z.pan + 50) / 100 * np.pi / 2), np.sin((z.pan + 50) / 100 * np.pi / 2)]
    return out


def preview(S, P, path):
    b = 60 / 100
    n = []
    for r in range(2):
        o = r * 16 * b
        for i, c in enumerate((36, 37, 38, 39)):
            n.append((o + i * 4 * b, 3.9 * b, c, 100))
        m = ((0, 59), (1.5, 58), (3, 57), (4, 60), (5.5, 59), (7, 57), (8, 61), (9.5, 60), (11, 58), (12, 59), (13, 57), (14.5, 56))
        n += [(o + x * b, .4, k, 80) for x, k in m if r]
    o = 32 * b
    n += [(o, 3.9 * b, 40, 105), (o + 4 * b, 3.9 * b, 41, 105), (o + 8 * b, 3.9 * b, 42, 110), (o + 12 * b, 3.8 * b, 43, 115), (o + 16 * b, 6 * b, 36, 110)]
    n += [(o, 1.9 * b, 46, 90), (o + 4 * b, 1.9 * b, 47, 90), (o + 12 * b, 1.9 * b, 47, 95), (o + 16 * b, 4 * b, 44, 100)]
    with open(path[:-4] + ".txt", "w") as f:                    # the same notes for the dance screen's test
        f.write("\n".join(f"{int(ms)} {k} {v}" for ms, k, v in sorted([(a * 1000, k, v) for a, l, k, v in n] + [((a + l) * 1000, k, 0) for a, l, k, v in n])))
    x = play(S, P[0], n, 56 * b)
    top = np.abs(x).max()
    x = x / top * 30000
    with wave.open(path, "wb") as w:
        w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR); w.writeframes(x.astype("<i2").tobytes())
    return top


# ---------------------------------------------------------------- onto a panel
def add(h, name, fs):
    """h = the drive's first 3 clusters. Returns the new ones and the pieces to write (same as addVolume in sounds.h)"""
    h, C, NC = bytearray(h), hd.CLUSTER, hd.CLUSTERS
    assert h[:0xCA] == hd._header(NC), "not our drive"
    fat = list(struct.unpack_from(f"<{NC}H", h, hd.FAT_AT))
    slot = next(i for i in range(100) if not struct.unpack_from("<H", h, 0xCA + 16 * i + 12)[0])
    free = [c for c in range(3, NC) if not fat[c]]
    need = 2 + sum(-(-len(d) // C) for _, _, d in fs)
    assert need <= len(free), f"the drive is full: {need} pieces needed, {len(free)} free"
    d0, d1, *free = free
    fat[d0], fat[d1], folder, out = d1, 0x8000, bytearray(2 * C), []
    for i, (nm, ft, data) in enumerate(fs):
        k = -(-len(data) // C)
        cs, free = free[:k], free[k:]
        folder[24 * i:24 * i + 24] = enc_name(nm) + b"\0\0\x06\x0a" + bytes([ft]) + len(data).to_bytes(3, "little") + struct.pack("<HH", cs[0], 0x1100)
        for j, c in enumerate(cs):
            fat[c] = cs[j + 1] if j + 1 < k else 0xC000
            out.append((c * C, data[j * C:j * C + C].ljust(C, b"\0")))
    out += [(d0 * C, bytes(folder[:C])), (d1 * C, bytes(folder[C:]))]
    h[0xCA + 16 * slot:0xCA + 16 * slot + 16] = enc_name(name) + struct.pack("<HH", 3, d0)
    struct.pack_into(f"<{NC}H", h, hd.FAT_AT, *fat)
    return bytes(h), sorted(out)


def send(ip):
    url = f"http://{ip}/disk"
    get = lambda at, n: urllib.request.urlopen(f"{url}?at={at}&n={n}", timeout=30).read()

    def put(at, data):
        b = b"--x7\r\nContent-Disposition: form-data; name=\"f\"; filename=\"b\"\r\n\r\n" + data + b"\r\n--x7--\r\n"
        urllib.request.urlopen(urllib.request.Request(f"{url}?on=1&at={at}", b, {"X-Rosetta": "1", "Content-Type": "multipart/form-data; boundary=x7"}), timeout=60).read()
    h, (fs, _, _) = get(0, 3 * hd.CLUSTER), files()
    new, out = add(h, "SKY", fs)
    runs = []
    for at, d in out:
        if runs and runs[-1][0] + len(runs[-1][1]) == at and len(runs[-1][1]) < 1 << 18:
            runs[-1][1].extend(d)
        else:
            runs.append((at, bytearray(d)))
    for at, d in runs:
        put(at, bytes(d))
    for at, d in runs:
        assert get(at, len(d)) == d, "it did not arrive whole"
    put(0, new)                                                 # the list last: until then the folder is not there
    assert get(0, len(new)) == new
    print(f"SKY is on the drive, {sum(len(d) for _, d in runs) // 1024} KB, read back the same")


if __name__ == "__main__":
    if sys.argv[1] == "send":
        send(sys.argv[2])
    else:
        o = sys.argv[2]
        os.makedirs(o, exist_ok=True)
        fs, S, P = files()
        img, used = hd.build([("SKY", fs)])
        open(os.path.join(o, "SKY.img"), "wb").write(img)
        top = preview(S, P, os.path.join(o, "preview.wav"))
        print(f"{used // 1024} KB;", ", ".join(f"{n} {len(d) // 1024}" for n, _, d in fs), f"; loudest moment of the preview {top / 32768:.2f} x one full voice")
        for s in S:
            x = s.pcm.astype(float)
            jump = np.abs(np.diff(x))
            seam = abs(x[s.loops[0].end - 1] - x[s.loops[0].start]) if s.loops else 0
            print(f"  {s.name:9} peak {np.abs(x).max():.0f} rms {np.sqrt((x ** 2).mean()):.0f}  step at the loop {seam:.0f}, biggest step inside {jump.max():.0f}")
