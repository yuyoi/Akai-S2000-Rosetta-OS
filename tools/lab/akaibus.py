"""The S2000 as a SCSI DEVICE in the emulator, run by its own code. Two models, for tests only:

  Target     its MB89352 chip when a PC calls: every command goes through the OS's real handler (0FE4:BB37 on, with Rosetta's
             hooks: screen pages, mailbox, 09h switch), bytes by hand or by DMA channel 0 through the 4 KB ring at 0:90D0
  SampleMem  the sample memory behind the L7A1045: 2345:1B5A reads words, 2345:1B61 writes words (word address in [78E4/78E6])

  import akaibus; ui, bus = akaibus.boot("build/X.img"); status, back = bus.cmd(bytes([0x12, 0, 0, 0, 36, 0]))
  py -3.11 -I tools/lab/akaibus.py build/X.img                       a short check of the lot
  py -3.11 -I tools/lab/akaibus.py build/X.img --serve 127.0.0.7     a colour panel's /akai and /sx pages in front of it, for Rosetta PC
                                                                     (--relay 127.0.0.7, with or without --rawrelay)
"""
import hashlib, os, pickle, random, sys, tempfile, time, zlib
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, os.path.dirname(H)]
import s2k_emu as E, s2k_ui as U
from unicorn import UC_HOOK_CODE
from unicorn import x86_const as R
from unicorn.x86_const import UC_X86_REG_DX
OUT, IN, CMD, STATUS, MSGOUT, MSGIN = 0, 1, 2, 3, 6, 7
WORDS = 16 << 20                                            # 32 MB


class SampleMem:
    def __init__(self, emu):
        self.mem, self.reads, self.writes = bytearray(WORDS * 2), 0, 0
        rd, wr = (0x2345 << 4) + 0x1B5A, (0x2345 << 4) + 0x1B61
        emu.mu.hook_add(UC_HOOK_CODE, self.read, None, rd, rd); emu.mu.hook_add(UC_HOOK_CODE, self.write, None, wr, wr)

    def args(self, uc):
        w = lambda a: int.from_bytes(uc.mem_read(a, 2), "little")
        return (w(0x78E4) | w(0x78E6) << 16) % WORDS * 2, (uc.reg_read(UC_X86_REG_DX) << 4) + w(0x78E8), w(0x78EA) * 2

    def read(self, uc, a, s, u): at, to, n = self.args(uc); uc.mem_write(to, bytes(self.mem[at:at + n]).ljust(n, b"\0")); self.reads += n
    def write(self, uc, a, s, u): at, of, n = self.args(uc); self.mem[at:at + n] = bytes(uc.mem_read(of, n))[:max(0, WORDS * 2 - at)]; self.writes += n


class Call:
    def __init__(self, cdb, out): self.cdb, self.out, self.at, self.got, self.status, self.msg, self.end, self.short = bytes(cdb), bytes(out), 0, bytearray(), None, None, False, 0


class Target:
    """What the OS sees of its SCSI chip. The PC's side takes and gives bytes at once; DMA moves a random piece each time the OS looks."""
    def __init__(self, emu, seed=1):
        self.emu, self.reg, self.own, self.ints, self.call, self.fifo, self.xfer, self.base, self.left = emu, {}, 6, 0, None, [], None, None, 0
        self.rnd, self.odd, self.resets = random.Random(seed), [], 0

    def tc(self): return self.reg.get(12, 0) << 16 | self.reg.get(13, 0) << 8 | self.reg.get(14, 0)
    def set_tc(self, n): self.reg[12], self.reg[13], self.reg[14] = n >> 16 & 255, n >> 8 & 255, n & 255
    def ready(self): return not self.reg.get(1, 0x80) & 0x80 and self.reg.get(1, 0) & 4 and self.call is None
    def select(self, c): self.call = c; self.ints |= 0x80; self.xfer = None; self.fifo = []

    def drop(self):
        if self.call: self.call.end = True
        self.call = self.xfer = None; self.fifo = []
        if getattr(self, "onfree", None): self.onfree()

    def read(self, port):
        r = port >> 1
        if r == 0: return 1 << self.own
        if r == 4: self.step(); return self.ints
        if r == 5: return 0 if self.call is None else 8 | self.reg.get(8, 0) & 7
        if r == 6: return (0x40 if self.call else 0) | (0x30 if self.xfer else 0) | (4 if self.tc() == 0 else 0) | (0 if self.fifo else 1)
        if r == 10:
            v = self.fifo.pop(0) if self.fifo else 0xFF
            if self.xfer == "take": self.moved(1)
            return v
        if r == 11: return 1 << self.own | 0x80              # who calls: the PC's card is ID 7
        return 0 if r in (3, 7, 9) else self.reg.get(r, 0)

    def write(self, port, v):
        r = port >> 1; self.reg[r] = v
        if r == 0: self.own = v & 7
        elif r == 1 and v & 0x80: self.ints = 0; self.drop()
        elif r == 4: self.ints &= ~v & 255
        elif r == 10 and self.xfer == "give": self.put(bytes([v])); self.moved(1)
        elif r == 2:
            if v & 0x10: self.resets += 1; self.drop(); return
            op = v >> 5
            if op == 0 and self.call: self.drop()
            elif op == 4 and self.call: self.start(v & 4)
            elif op not in (0, 4): self.odd.append("SCMD %02X" % v)

    def start(self, byhand):
        ph, n, c = self.reg.get(8, 0) & 7, self.tc(), self.call
        self.phase, self.left = ph, n
        if ph in (OUT, CMD):
            src = c.out if ph == OUT else c.cdb; at = c.at if ph == OUT else 0
            d = src[at:at + n]
            if len(d) < n: c.short += n - len(d); d = d + bytes(n - len(d))      # the OS asks for more than the PC has
            if ph == OUT: c.at += n
            self.fifo, self.xfer = (list(d), "take") if byhand else ([], "dma"); self.todo = d
        else: self.xfer = "give" if byhand else "dma"
        self.base = None
        if not n: self.moved(0)

    def put(self, d):
        c = self.call
        if self.phase == IN: c.got += d
        elif self.phase == STATUS: c.status = d[0]
        elif self.phase == MSGIN: c.msg = d[0]
        else: self.odd.append("phase %d" % self.phase)

    def moved(self, k):
        self.left -= k; self.set_tc(self.left)
        if self.left <= 0: self.xfer = None; self.ints |= 0x10

    def step(self):
        if self.xfer != "dma" or self.emu.ports.get(0xC00F, 1) & 1: return       # channel 0 held: the bus waits
        d, mu = self.emu.dma[0], self.emu.mu
        if self.base is None: self.base, self.size, self.pos = (d.get("hi", 0) & 15) << 16 | d["lo"], d["n"] + 1, 0
        k = min(self.left, self.rnd.randrange(150, 1900)); left = k
        while left:
            p = self.pos % self.size; n = min(left, self.size - p)
            if self.phase == OUT: mu.mem_write(self.base + p, self.todo[:n]); self.todo = self.todo[n:]
            else: self.put(bytes(mu.mem_read(self.base + p, n)))
            self.pos += n; left -= n
        d["lo"] = (self.base + self.pos % self.size) & 0xFFFF; self.moved(k)


class Bus:
    def __init__(self, ui, t, mem): self.ui, self.t, self.mem, self.slow, self.plug, self.rd = ui, t, mem, 0, bytearray(), None; t.onfree = lambda: setattr(ui, "stop_at", 0)

    def plug_out(self):
        """The MIDI OUT plug takes a byte every 0.32 ms from the OS's ring (256 bytes at 3B05:0, how many at 100h, where to write at 102h). Without
        it the OS waits for ever (2345:0A76) when an answer's rest goes there because 09h went off in the middle of it."""
        mu = self.ui.emu.mu; n, w = (int.from_bytes(mu.mem_read(a, 2), "little") for a in (0x3B150, 0x3B152))
        if self.rd is None: self.rd = (w - n) & 255
        if 0 < n <= 256: self.plug += mu.mem_read(0x3B050 + self.rd, 1); self.rd = (self.rd + 1) & 255; mu.mem_write(0x3B150, (n - 1).to_bytes(2, "little"))

    def cmd(self, cdb, out=b"", ticks=6000):
        """-> (status, what came back). Status None: nobody there, or it let go of the bus halfway."""
        t, c = self.t, Call(cdb, out)
        if not t.ready(): self.ui.ticks(1)
        if not t.ready(): return None, b""
        t.select(c); n0 = self.ui.emu.nblocks
        while not c.end and self.ui.emu.nblocks - n0 < ticks * E.TICK_BLOCKS: self.ui.ticks(1)
        self.slow = max(self.slow, (self.ui.emu.nblocks - n0) / E.TICK_BLOCKS)
        if not c.end: t.drop()
        return (c.status if c.msg is not None else None), bytes(c.got)


REGS = [R.UC_X86_REG_AX, R.UC_X86_REG_BX, R.UC_X86_REG_CX, R.UC_X86_REG_DX, R.UC_X86_REG_SI, R.UC_X86_REG_DI, R.UC_X86_REG_BP, R.UC_X86_REG_SP,
        R.UC_X86_REG_CS, R.UC_X86_REG_DS, R.UC_X86_REG_ES, R.UC_X86_REG_SS, R.UC_X86_REG_IP, R.UC_X86_REG_EFLAGS]
KEEP = ("lcd", "fdc", "icu", "ports", "dma", "keyrow", "nblocks", "ticks", "tick_pending")


def boot(img, seed=1, say=lambda *a: None, fresh=False):
    """-> (ui, bus), up and running. The first time the OS comes up for real (1 to 4 minutes); how it stood then is kept in the temp
    folder, the next start takes a second."""
    os.environ["S2K_DISK"] = img; _b, _i, _r, me, late = E.S2K._block, E.S2K.__init__, E.S2K._fdc_read, {}, []; osb = open(os.path.splitext(img)[0] + ".bin", "rb").read(); im = open(img, "rb").read()
    keep = os.path.join(tempfile.gettempdir(), "s2k_up_%s.pickle" % hashlib.md5(osb + im + b"2").hexdigest()[:16])
    def init(self, *a, **k): _i(self, *a, **k); me["t"] = Target(self, seed); me["m"] = SampleMem(self)
    def floppy(self, *c): late.append((self.nblocks + 8000, c))      # the OS asks for the next 1 KB, then stores the last one from the same buffer: a floppy
    def block(self, uc, a, s, u):                                     # that answers at once (s2k_emu's) puts the sound of every sample 1 KB too early
        if late and self.nblocks >= late[0][0]: _r(self, *late.pop(0)[1])
        _b(self, uc, a, s, u); ui = me.get("ui")
        if self.nblocks % 626 == 0 and "bus" in me: me["bus"].plug_out()
        if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
    E.S2K.__init__, E.S2K._block, E.S2K._fdc_read = init, block, floppy
    try: ui = me["ui"] = U.UI(osb)
    finally: E.S2K.__init__ = _i
    emu, mu, n = ui.emu, ui.emu.mu, 0; emu._block_impl = None
    if os.path.exists(keep) and not fresh:
        o = pickle.load(open(keep, "rb")); mu.mem_write(0, zlib.decompress(o["ram"])); me["m"].mem[:] = zlib.decompress(o["smp"])
        for r, v in zip(REGS, o["regs"]): mu.reg_write(r, v)
        for k in KEEP: setattr(emu, k, o[k])
        emu.fdc.disk = emu.disk = bytearray(o["disk"]); ui.started = True; mu.ctl_flush_tb()
    else:
        old, since = "", 0                                  # up: Rosetta's loader says so (3E023 = 1). Akai's own OS: its programs are there and the screen stands still
        while (mu.mem_read(0x3E023, 1)[0] != 1 or n < 12) if b"ROSETTA" in osb else (not mu.mem_read(0x74F4, 1)[0] or n - since < 15):
            ui.run_blocks(1_000_000); n += 1
            if ui.screen() != old: old, since = ui.screen(), n; say(n, old, "programs", mu.mem_read(0x74F4, 1)[0], "sample memory", me["m"].reads, me["m"].writes)
            if n > 400: raise SystemExit("it does not come up: " + ui.screen())
        ui.ticks(300)
        o = {k: getattr(emu, k, None) for k in KEEP}; o["ram"] = zlib.compress(bytes(mu.mem_read(0, 0x100000)), 1); o["smp"] = zlib.compress(bytes(me["m"].mem), 1)
        o["regs"] = [mu.reg_read(r) for r in REGS]; o["disk"] = bytes(emu.disk)
        with open(keep + ".new%d" % os.getpid(), "wb") as f: pickle.dump(o, f)
        for t in range(50):                                 # a virus scanner may have the new file open for a moment
            try: os.replace(keep + ".new%d" % os.getpid(), keep); break
            except PermissionError: time.sleep(.2)
    emu.scsi = me["t"]                                      # only now: with a chip there at power-on the OS waits for a hard disk first
    mu.mem_write(0x8215, b"\0")                             # "chip not set up yet": its main loop finds it and sets it up
    while not me["t"].ready(): ui.ticks(5)
    say("up after", n, "M blocks", ui.screen())
    me["bus"] = Bus(ui, me["t"], me["m"]); return ui, me["bus"]


AK = "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-."
L2, L4 = (lambda v: [v & 127, v >> 7 & 127]), (lambda v: [v >> 7 * k & 127 for k in range(4)])


def sx(bus, m, want=2, cut=96):
    """one SysEx message over the cable (MIDI over SCSI must be on), its answer"""
    for i in range(0, len(m), cut):
        s, _ = bus.cmd([0x0C, 0, 0, 0, len(m[i:i + cut]), 0], bytes(m[i:i + cut])); assert s == 0, ("0Ch", s)
    back = b""
    for _ in range(4000):
        s, b = bus.cmd([0x0D, 0, 0, 0, 0, 0]); n = b[1] << 8 | b[2]
        if n:
            s, b = bus.cmd([0x0E, 0, 0, 0, min(n, 192), 0]); assert s == 0, ("0Eh", s, n); back += b
            if back.endswith(b"\xF7"): return back
        else: bus.ui.ticks(1)
    return back


def names(bus, op):
    r = sx(bus, [0xF0, 0x47, 0, op, 0x48, 0xF7]); n = r[5] | r[6] << 7
    return ["".join(AK[x] if x < 41 else "?" for x in r[7 + 12 * k:19 + 12 * k]).strip() for k in range(n)]


def header(bus, i):
    r = sx(bus, [0xF0, 0x47, 0, 0x0A, 0x48, *L2(i), 0xF7]); assert len(r) == 392, len(r)
    return bytes(r[7 + 2 * k] | r[8 + 2 * k] << 4 for k in range(192))


def fast(bus, i, at, n, block=4096):
    """n words of sample i from word at, in blocks"""
    s, _ = bus.cmd([0x0C, 0, 0, 0, 20, 0], bytes([0xF0, 0x47, 0, 0x0C, 0x48, *L2(i), *L4(at), *L4(n), 1, 0, 0, 0, 0xF7])[:20]); back, left = b"", 0
    for _ in range(4000):
        s, b = bus.cmd([0x0D, 0, 0, 0, 0, 0x80]); left = b[0] << 16 | b[1] << 8 | b[2]
        if left: break
        bus.ui.ticks(1)
    first = left
    while left:
        k = min(left, block); s, b = bus.cmd([0x0E, 0, k >> 16, k >> 8 & 255, k & 255, 0x80]); assert s == 0 and len(b) == k, ("block", s, len(b), k, left)
        back += b; s, b = bus.cmd([0x0D, 0, 0, 0, 0, 0x80]); left = b[0] << 16 | b[1] << 8 | b[2]
    return first, back


def serve(ui, bus, at, extra=None):
    """The panel's two pages (hw/colour_screen/firmware/s2000_panel: scsi.h /akai, sx.h /sx) over the real handler. extra(page, query) -> bytes or None
    = pages of a test's own. Between two calls the S2000 goes on by itself, so notes play and its screen moves. But HTTP is slower than a cable:
    while calls come in, it gets 4 ms at most between two of them, as with a real card (its answers wait 10 ms for a reader)."""
    import re, threading
    from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
    lock = bus.lock = threading.Lock(); last = [0.0]; bus.hurt = None      # hurt(cdb, out) -> (status, back) instead of the real thing, or None
    def akai(cdb, out, room):
        t = time.time(); ui.ticks(max(1, min(8, int((t - last[0]) * 2000)))); r = bus.hurt(cdb, out) if bus.hurt else None
        s, b = r if r is not None else bus.cmd(cdb, out)
        last[0] = time.time(); return ("ok\nstatus %d" % s if s is not None else "no answer\nstatus 255") + "\nus 1000\nbytes %d\n%s\n" % (len(b[:room]), b[:room].hex().upper())
    def talk(data):
        bus.cmd([9, 0, 1, 0, 0, 0]); back = b""
        try:
            for m in re.findall(rb"\xF0[^\xF7]*\xF7", data, re.S): back += sx(bus, m) if m[1:4] != b"\x7D\x53\x03" else (bus.cmd([0x0C, 0, 0, 0, len(m), 0], m), b"")[1]
        finally: bus.cmd([9, 0, 0, 0, 0, 0])
        return back.hex()
    class H(BaseHTTPRequestHandler):
        wbufsize, disable_nagle_algorithm = 1 << 16, True                    # the answer in one piece: in two it takes 40 ms more
        def log_message(self, *a): pass
        def give(self, b, code=200): b = b if isinstance(b, bytes) else b.encode(); self.send_response(code); self.send_header("Content-Length", str(len(b))); self.end_headers(); self.wfile.write(b)
        def do_POST(self):
            d = bytes.fromhex(self.rfile.read(int(self.headers.get("Content-Length", 0))).decode())
            with lock: self.give(talk(d))
        def do_GET(self):
            page, _, q = self.path.partition("?"); q = dict(x.split("=", 1) for x in q.split("&") if "=" in x)
            with lock: b = akai(bytes.fromhex(q["cdb"]), bytes.fromhex(q.get("out", "")), 2048 if bus.small else 1 << 20) if page == "/akai" else extra(page.strip("/"), q) if extra else None
            self.give(b if b is not None else b"", 200 if b is not None else 404)
    def idle():
        while True:
            time.sleep(.03)
            with lock:
                if time.time() - last[0] > .4: ui.ticks(8)
    bus.small = getattr(bus, "small", False); threading.Thread(target=idle, daemon=True).start()
    print("the S2000 is up at", at, ui.screen(), flush=True); ThreadingHTTPServer((at, 80), H).serve_forever()


if __name__ == "__main__":
    if "--serve" in sys.argv: serve(*boot(sys.argv[1]), sys.argv[sys.argv.index("--serve") + 1])
    t0 = time.time(); ui, bus = boot(sys.argv[1], say=print); print("%.0f s" % (time.time() - t0)); mem = lambda a, n=1: int.from_bytes(ui.emu.mu.mem_read(a, n), "little")
    def show(what, cdb, out=b""):
        s, b = bus.cmd(bytes.fromhex(cdb), bytes(out)); print("%-26s status %s, %d B back: %s  %r" % (what, s, len(b), b[:40].hex(" "), b[:40])); return b
    show("INQUIRY", "120000002400"); show("Rosetta's page 0", "121200002400"); show("page 3", "121203002400"); show("ready", "000000000000")
    show("0Dh before it is on", "0D0000000000"); show("sense", "030000001200")
    show("09h on, blocks", "090001010000"); print("[7576] %d [8213] %d" % (mem(0x7576), mem(0x8213)))
    sm = names(bus, 4); pr = names(bus, 2); print(len(pr), "programs", pr[:4], len(sm), "samples", sm[:6])
    t0 = time.time(); ok = 0
    for i in range(len(sm)):
        h = header(bus, i); at, n = int.from_bytes(h[22:26], "little"), int.from_bytes(h[26:30], "little"); want = bytes(bus.mem.mem[at * 2:at * 2 + n * 2]); n0 = ui.emu.nblocks
        first, b = fast(bus, i, 0, n, 4096 if i % 2 else 2048); ok += b == want
        if i < 4 or b != want: print("%-12s place %07X %6d words, %7d bytes waiting, %7d came, %s the sample memory; %.0f ms; screen %s" % (sm[i], at, n, first, len(b), "=" if b == want else "NOT", (ui.emu.nblocks - n0) / 1000 * .511, ui.screen()))
    print("%d of %d samples came over as they are in the sample memory, %.0f s" % (ok, len(sm), time.time() - t0))
    show("09h off", "090000000000"); print("[7576] %d [8213] %d" % (mem(0x7576), mem(0x8213)))
    print("odd:", bus.t.odd, "resets", bus.t.resets, "slowest command %.1f ticks" % bus.slow, "sample memory written", bus.mem.writes, "read", bus.mem.reads, ui.screen())
