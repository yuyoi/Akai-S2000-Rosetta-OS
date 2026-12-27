"""Can a PC push a NEW sample into the S2000 with messages under 200 bytes (the SCSI MIDI limit)?
Standard MIDI Sample Dump: header F0 7E cc 01 (21 bytes) makes the sample, then 127-byte data packets, each ACKed.
Then reads it back (RSPACK) and lists the samples. Emulator, MIDI plug.
  py -3.11 -I tools/lab/akaipush.py build/X.img"""
import os, sys, math
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
import s2k_emu as E, s2k_ui as U
img = sys.argv[1]; os.environ["S2K_DISK"] = img
_b, ui = E.S2K._block, None
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
E.S2K._block = block
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300)
TX, RINGPUT, sent = 0x3B050, 0x23450 + 0xA6B, bytearray()
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_AX
def put(uc, a, s_, u): sent.append(uc.reg_read(UC_X86_REG_AX) >> 8 & 255); uc.mem_write(TX + 0x100, b"\0\0")
mu.hook_add(UC_HOOK_CODE, put, None, RINGPUT, RINGPUT); mu.ctl_flush_tb()
def raw(msg, t=300, until=b"\xF7"):
    ui.ticks(3); sent.clear(); ui.emu.midi_in(bytes(msg))
    for _ in range(t):
        ui.ticks(1)
        if until and sent.endswith(until): break
    return bytes(sent)
L = lambda v: (v & 127, v >> 7)
L3 = lambda v: (v & 127, v >> 7 & 127, v >> 14 & 127)
L4 = lambda v: (v & 127, v >> 7 & 127, v >> 14 & 127, v >> 21 & 127)
AK = "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-."
def slist():
    r = raw([0xF0, 0x47, 0, 4, 0x48, 0xF7], 1500); n = r[5] | r[6] << 7
    return ["".join(AK[x] if x < 41 else "?" for x in r[7 + 12 * k:19 + 12 * k]).strip() for k in range(n)]
before = slist(); N = len(before); print("samples before", N, before[-3:])

LEN = int(sys.argv[2]) if len(sys.argv) > 2 else 2000
seed = 12345; pcm = []
for i in range(LEN): seed = (seed * 1103515245 + 12345) & 0x7FFFFFFF; pcm.append((seed >> 8) % 60001 - 30000)   # no repeats: the offset is unique
hdr = [0xF0, 0x7E, 0, 0x01, *L(N), 16, *L3(22676), *L3(LEN), *L3(0), *L3(LEN - 1), 0x7F, 0xF7]
r = raw(hdr, 600); print("header", len(hdr), "B -> answer", r.hex(" ") or "(none)")
acks = naks = 0; pk = 0
for i in range(0, LEN, 40):
    d = []
    for v in pcm[i:i + 40] + [0] * max(0, i + 40 - LEN):
        u = (v + 32768) & 0xFFFF; d += [u >> 9 & 127, u >> 2 & 127, (u & 3) << 5]
    body = [0x7E, 0, 0x02, pk & 127, *d]; ck = 0
    for b in body: ck ^= b
    r = raw([0xF0, *body, ck & 127, 0xF7], 300)
    if r[:4] == b"\xF0\x7E\x00\x7F": acks += 1
    elif r[:4] == b"\xF0\x7E\x00\x7E": naks += 1
    elif pk < 3: print("  packet", pk, "answer", r.hex(" ") or "(none)")
    pk += 1
print("packets", pk, "ACK", acks, "NAK", naks)
ui.ticks(200)
after = slist(); print("samples after", len(after), after[-3:])
if len(after) > N:
    h = raw([0xF0, 0x47, 0, 0x0A, 0x48, *L(N), 0xF7], 1500); print("header back", len(h), h[:40].hex(" "))
    r = raw([0xF0, 0x47, 0, 0x0C, 0x48, *L(N), *L4(0), *L4(400), 1, 0, 0, 0xF7], 300)
    back = []
    for k in range(10):
        if b"\xF0\x7E" not in r: break
        p = r[r.index(b"\xF0\x7E"):]; dd = p[5:125]
        for j in range(0, 120, 3):
            u = dd[j] << 9 | dd[j + 1] << 2 | dd[j + 2] >> 5; back.append(u - 32768)
        r = raw([0xF0, 0x7E, 0, 0x7F, p[4], 0xF7], 300)
    print("read back", len(back), back[:8], "sent", pcm[:8])
    hits = [(sg, sh) for sg in (1, -1) for sh in range(0, LEN - 40) if all(sg * back[i] == pcm[i + sh] for i in range(40))]
    print("exact matches (sign, start in what was sent):", hits[:5])
    if hits: sg, sh = hits[0]; print("whole read-back equal:", all(sg * back[i] == pcm[i + sh] for i in range(min(len(back), LEN - sh))))
def rspack(num, n):
    r = raw([0xF0, 0x47, 0, 0x0C, 0x48, *L(num), *L4(0), *L4(n), 1, 0, 0, 0xF7], 300); out = []
    while b"\xF0\x7E" in r and len(out) < n:
        p = r[r.index(b"\xF0\x7E"):]; dd = p[5:125]
        for j in range(0, 120, 3): out.append((dd[j] << 9 | dd[j + 1] << 2 | dd[j + 2] >> 5) - 32768)
        r = raw([0xF0, 0x7E, 0, 0x7F, p[4], 0xF7], 300)
    return out
import wave, struct, json
K = before.index("RS KICK"); kb = rspack(K, 200)
with wave.open("sounds/rs_drums/rs_kick.wav", "rb") as w: kw = list(struct.unpack("<%dh" % w.getnframes(), w.readframes(w.getnframes())))
print("RS KICK read", kb[:6], "wav", kw[:6], "wav[1000:]", kw[1000:1003])
json.dump(dict(back=back if len(after) > N else [], pcm=pcm, kick_read=kb, kick_wav=kw[:4000]), open(os.environ.get("PUSHDUMP", "push.json"), "w"))
print("alive", ui.screen())
