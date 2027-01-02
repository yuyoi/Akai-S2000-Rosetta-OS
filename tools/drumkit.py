"""RS DRUMS: the drum kit from the Hex Girl trailer, made in code (no one's samples), as a program on the boot floppy.

A stash to take from: the sounds live as plain WAVs in sounds/rs_drums/ (44.1 kHz, 16-bit, mono), so any other
project (another sampler, a game, a page) can just copy them. This script is the recipe that made them.

  python -I tools/drumkit.py wav        (re)make sounds/rs_drums/*.wav from the recipe (needs numpy + scipy)
  python -I tools/drumkit.py            list what goes on the disk
  (mkbaby.py adds RS DRUMS from the WAVs unless DRUMKIT=0; it only needs the stdlib + numpy)

The program: one keygroup per drum on the General MIDI drum keys the phone's DRUMS page plays (KICK 36, SNARE 38,
CLAP 39, CLOSED HAT 42, OPEN HAT 46, LOW TOM 41, HIGH TOM 45, CRASH 49), each played to its end, so the page's
short gates don't cut a crash. The closed hat cuts the open one only by sounding over it (the S2000 has mute groups; the kit doesn't use them).
"""
import os
import sys
import wave

import numpy as np

_HERE = os.path.dirname(os.path.abspath(__file__))
WAVDIR = os.path.join(_HERE, "..", "sounds", "rs_drums")
FS = 44100
# (file / sample name, key, level in the kit 0-1). Order = the recipe's random-number order: keep it.
KIT = [("RS KICK", 36, 0.95), ("RS CLAP", 39, 0.80), ("RS HAT CL", 42, 0.55), ("RS HAT OP", 46, 0.55),
       ("RS CRASH", 49, 0.60), ("RS SNARE", 38, 0.85), ("RS TOM LO", 41, 0.85), ("RS TOM HI", 45, 0.85)]
PROG_NAME = "RS DRUMS"
PROG_NUMBER = 9                               # program 10 on the S2000 (rompler.py has 1-9)


def recipe():
    """{name: float array} the trailer's synth, same seed and order, so these are the sounds from the ad"""
    from scipy.signal import butter, sosfilt
    rng = np.random.default_rng(7)

    def hp(x, f):
        return sosfilt(butter(2, f, "hp", fs=FS, output="sos"), x)

    def bp(x, lo, hi):
        return sosfilt(butter(2, [lo, hi], "bp", fs=FS, output="sos"), x)

    def kick():
        t = np.arange(int(.55 * FS)) / FS
        f = 46 + 190 * np.exp(-t / .028) + 40 * np.exp(-t / .004)
        s = np.sin(2 * np.pi * np.cumsum(f) / FS) * np.exp(-t / .30) ** 1.2
        s += .5 * hp(rng.standard_normal(len(t)), 2500) * np.exp(-t / .003)        # click
        return np.tanh(s * 3.2) * .95

    def clap():
        t = np.arange(int(.4 * FS)) / FS
        n = bp(rng.standard_normal(len(t)), 900, 5000)
        e = np.zeros_like(t)
        for d in (0, .011, .022):
            e += (t >= d) * np.exp(-np.clip(t - d, 0, None) / .006) * .8
        e += (t >= .03) * np.exp(-np.clip(t - .03, 0, None) / .11)
        tone = np.sin(2 * np.pi * 185 * t) * np.exp(-t / .06) * .6
        return np.tanh((n * e * 2.2 + tone) * 1.6) * .75

    def hat(open_=False):
        t = np.arange(int((.32 if open_ else .05) * FS)) / FS
        m = sum(np.sign(np.sin(2 * np.pi * f * t)) for f in (205.3, 304.4, 369.6, 522.7, 540, 800))
        return hp(m + 1.5 * rng.standard_normal(len(t)), 7000) * np.exp(-t / (.09 if open_ else .014)) * .22

    def crash():
        t = np.arange(int(2.2 * FS)) / FS
        s = hp(rng.standard_normal(len(t)) + .5 * sum(np.sign(np.sin(2 * np.pi * f * t)) for f in (431, 587, 733, 912)), 4500)
        s = s * np.exp(-t / .7) * .3
        n = int(1.6 * FS)                     # the tail past 1.6 s is -20 dB and down: cut, with a 0.2 s fade
        s = s[:n]
        s[-int(.2 * FS):] *= np.linspace(1, 0, int(.2 * FS))
        return s

    def snare():
        t = np.arange(int(.25 * FS)) / FS
        return np.tanh((bp(rng.standard_normal(len(t)), 1500, 8000) * np.exp(-t / .05) * 1.3
                        + np.sin(2 * np.pi * 210 * t) * np.exp(-t / .03))) * .55

    def tom(f0):                              # new (the ad had none): the kick's pitch drop, higher, with a stick
        t = np.arange(int(.45 * FS)) / FS
        f = f0 * (1 + .6 * np.exp(-t / .04))
        s = np.sin(2 * np.pi * np.cumsum(f) / FS) * np.exp(-t / .16)
        s += .25 * bp(rng.standard_normal(len(t)), 1000, 6000) * np.exp(-t / .008)
        return np.tanh(s * 2.0) * .9

    out = {"RS KICK": kick(), "RS CLAP": clap(), "RS HAT CL": hat(), "RS HAT OP": hat(True), "RS CRASH": crash(),
           "RS SNARE": snare(), "RS TOM LO": tom(95), "RS TOM HI": tom(150)}
    assert list(out) == [k[0] for k in KIT]
    return out


def fname(name):
    return name.lower().replace(" ", "_") + ".wav"


def write_wavs():
    os.makedirs(WAVDIR, exist_ok=True)
    for name, x in recipe().items():
        lvl = next(l for n, _, l in KIT if n == name)
        pcm = np.round(x / np.abs(x).max() * lvl * 32767).astype("<i2")
        with wave.open(os.path.join(WAVDIR, fname(name)), "wb") as w:
            w.setnchannels(1)
            w.setsampwidth(2)
            w.setframerate(FS)
            w.writeframes(pcm.tobytes())
        print(f"  {fname(name):16s} {len(pcm) / FS:.2f} s")


def read_wav(name):
    with wave.open(os.path.join(WAVDIR, fname(name)), "rb") as w:
        assert (w.getnchannels(), w.getsampwidth(), w.getframerate()) == (1, 2, FS), name
        return np.frombuffer(w.readframes(w.getnframes()), "<i2").copy()


def build():
    """[(name, type, bytes)] for testkit.add_files: 8 samples + the RS DRUMS program"""
    sys.path.insert(0, _HERE)
    import testkit  # noqa: F401  (finds the akaitool package)
    from akaitool.akai import LM_TO_END, PB_TO_END, T_PROG1, T_SAMP3, Keygroup, Program, Sample, Zone
    from akaitool.image import program_bytes, sample_bytes
    files, kgs = [], []
    for name, key, _ in KIT:
        s = Sample(name, read_wav(name), root=key, loop_mode=LM_TO_END)
        files.append((name, T_SAMP3, sample_bytes(s, T_SAMP3, addr=0x10400)))
        env = dict(filter=99, amp_att=0, amp_dec=99, amp_sus=99, amp_rel=90,
                   fil_att=0, fil_dec=99, fil_sus=99, fil_rel=99)
        kgs.append(Keygroup(lo=key, hi=key, zones=[Zone(sample=name, playback=PB_TO_END)], env=env))
    kgs.sort(key=lambda k: k.lo)
    p = Program(PROG_NAME, keygroups=kgs, midi_prog=PROG_NUMBER, polyphony=31, loudness=85)
    b = bytearray(program_bytes(p, T_PROG1))
    for o in range(150, len(b), 150):
        b[o + 0x86:o + 0x88] = bytes(2)                     # (as in rompler.py: the same disk with every version of akaitool)
    files.append((PROG_NAME, T_PROG1, bytes(b)))
    return files


if __name__ == "__main__":
    if sys.argv[1:] == ["wav"]:
        write_wavs()
    else:
        fs = build()
        for n, t, b in fs:
            print(f"  {n:12s} {len(b) // 1024:4d} KB")
        print(f"  {len(fs)} files, {sum(len(b) for _, _, b in fs) / 1024:.0f} KB")
