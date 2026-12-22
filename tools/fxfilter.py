"""FILTER on the delay line (idea from the M-DC1 lane: a delay with 1-2 sample feedback = a resonant low-pass).
The S2000's line: buffer[n] = clip16(send[n] + sum(fb gain * buffer[n - d])), gains Q15 with the low 2 bits = route.
Two feedback taps at 1 sample (a1 / 2 each: one tap stops at 0.9999) + one at 2 samples (a2) = a 2-pole resonant
low-pass, H = 1 / (1 - a1 z^-1 - a2 z^-2). Output taps read the line. Model only: hw lab = tools/lab/filtbus.py.

  python tools/fxfilter.py            the table: cutoff / resonance asked vs got, how quiet the send must be, noise
  python tools/fxfilter.py wav OUT    a 303-ish riff through it (sweeps) as a wav, to listen to"""
import sys
import numpy as np

SR = 44100
STEP = 4                                   # gain word: Q15, the low 2 bits are the route


def coefs(cut, res):
    """cut 0..1 -> 60 Hz .. 7.7 kHz (7 octaves), res 0..1 -> damping. Returns (a1, a2) as the chip will hold them
    (quantised gain words), plus the wanted fc and Q."""
    fc = 60 * 2 ** (cut * 7)
    q = 0.6 + 24 * res ** 2.2               # most of the knob in the useful range, the top near self-oscillation
    th = 2 * np.pi * fc / SR
    al = np.sin(th) / (2 * q)
    a1, a2 = 2 * np.cos(th) / (1 + al), -(1 - al) / (1 + al)
    g1 = int(round(a1 / 2 * 32768 / STEP)) * STEP          # two taps at 1 sample
    g2 = int(round(a2 * 32768 / STEP)) * STEP
    g1 = min(g1, 32767 & ~3)
    return g1, g2, fc, q


def resp(g1, g2, n=1 << 15):
    a1, a2 = 2 * g1 / 32768, g2 / 32768
    w = np.linspace(1e-4, np.pi, n)
    z = np.exp(-1j * w)
    return w * SR / 2 / np.pi, np.abs(1 / (1 - a1 * z - a2 * z * z))


def line(x, g1, g2, rnd="floor"):
    """The chip, sample by sample: int16 line, products >> 15 (floor or round), saturate. x = the send (int)."""
    g1 = np.broadcast_to(np.asarray(g1), x.shape)
    g2 = np.broadcast_to(np.asarray(g2), x.shape)
    y = np.zeros(len(x) + 2, np.int64)
    sh = (lambda v: v >> 15) if rnd == "floor" else (lambda v: (v + 16384) >> 15)
    for n in range(len(x)):
        s = x[n] + 2 * sh(g1[n] * y[n + 1]) + sh(g2[n] * y[n])
        y[n + 2] = max(-32768, min(32767, s))
    return y[2:]


def table():
    print("cut  res |  fc want   got   peak dB | send must be | noise vs full scale (saw, line peaks -3 dB)")
    for cut in (0.15, 0.3, 0.45, 0.6, 0.75, 0.9):
        for res in (0.0, 0.5, 0.8, 1.0):
            g1, g2, fc, q = coefs(cut, res)
            f, H = resp(g1, g2)
            r = np.abs(np.roots([1, -2 * g1 / 32768, -g2 / 32768]))
            if r.max() >= 1:
                print(f"{cut:4} {res:4} | {fc:7.0f}  UNSTABLE"); continue
            pk = np.argmax(H)
            # a 55 Hz saw (the voice), scaled so the filtered line peaks at -3 dBFS; noise = line - exact float filter
            t = np.arange(SR // 4)
            saw = ((t * 55 / SR) % 1) * 2 - 1
            exact = np.zeros(len(t) + 2)
            a1, a2 = 2 * g1 / 32768, g2 / 32768
            for n in range(len(t)):
                exact[n + 2] = saw[n] + a1 * exact[n + 1] + a2 * exact[n]
            k = 0.7 * 32767 / np.abs(exact[2:]).max()
            x = np.round(saw * k).astype(np.int64)
            y = line(x, g1, g2)
            ref = exact[2:] * k
            nz = y[SR // 8:] - ref[SR // 8:]
            snr = 20 * np.log10(np.sqrt(np.mean(ref[SR // 8:] ** 2)) / (np.sqrt(np.mean(nz ** 2)) + 1e-9))
            print(f"{cut:4} {res:4} | {fc:7.0f} {f[pk]:6.0f} {20 * np.log10(H[pk] / H[0]):6.1f}    | {20 * np.log10(k / 32767):6.1f} dB    | "
                  f"{snr:5.1f} dB")


def riff(out):
    """16 steps of 303-ish notes (a saw from the voice) through the line, cutoff swept by an envelope per note,
    the taps rewritten every 2 ms (the OS tick) like the S2000 would."""
    import wave
    bpm, steps = 125, [36, 36, 48, 36, 39, 36, 43, 41] * 4
    stepn = int(SR * 15 / bpm)
    n = stepn * len(steps)
    ph, x = 0.0, np.zeros(n)
    cut = np.zeros(n)
    for i, note in enumerate(steps):
        f = 440 * 2 ** ((note - 69) / 12)
        for j in range(stepn):
            k = i * stepn + j
            ph = (ph + f / SR) % 1
            x[k] = (ph * 2 - 1) * (j < stepn * 0.55)
            cut[k] = 0.35 + 0.4 * np.exp(-j / (SR * 0.12)) * (1.4 if i % 4 == 2 else 1)   # env mod + an accent
    tick = int(SR * 0.002)
    g1, g2 = np.zeros(n, np.int64), np.zeros(n, np.int64)
    for k in range(0, n, tick):
        a, b, *_ = coefs(min(cut[k], 0.95), 0.75)
        g1[k:k + tick], g2[k:k + tick] = a, b
    y = line(np.round(x * 32767 * 10 ** (-38 / 20)).astype(np.int64), g1, g2)
    y = (y / max(1, np.abs(y).max()) * 30000).astype("<i2")
    with wave.open(out, "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes(y.tobytes())
    print(out, f"clipped {np.mean(np.abs(y) >= 30000) * 100:.2f} % of samples")


if __name__ == "__main__":
    riff(sys.argv[2]) if sys.argv[1:2] == ["wav"] else table()
