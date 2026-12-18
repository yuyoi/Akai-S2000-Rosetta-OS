"""Which voice-struct bytes hold the note / keygroup? Dump all 32 voice structs: idle, note 60 held, note 67 held."""
import sys, time, mido, pickle
sys.path.insert(0, __import__("os").path.join(__import__("os").path.dirname(__file__), ".."))
from labcore import *  # noqa
check_build()
B, SZ = VOICES, VSZ
def dump():
    return peek(0x2D95, B, SZ * 32)
snaps = {"idle": dump()}
for n in (60, 67):
    lab.out.send(mido.Message("note_on", note=n, velocity=100)); time.sleep(0.2)
    snaps[n] = dump()
    lab.out.send(mido.Message("note_off", note=n)); time.sleep(0.3)
pickle.dump(snaps, open("vnote.pkl", "wb"))
for n in (60, 67):
    a, b = snaps["idle"], snaps[n]
    vs = sorted({i // SZ for i in range(len(a)) if a[i] != b[i]})
    print(f"note {n}: voices changed {vs}")
    for v in vs[:2]:
        s = b[v * SZ:(v + 1) * SZ]
        hits = [hex(o) for o in range(SZ) if s[o] == n]
        print(f"  voice {v}: offsets holding {n}: {hits}; +F0 far ptr {s[0xF2] | s[0xF3] << 8:04x}:{s[0xF0] | s[0xF1] << 8:04x}")
