"""A fake colour panel for testing Rosetta PC without a SCSI card: serves the panel's /akai relay page on 127.0.0.1:80 and
answers each SCSI command from the emulated S2000. MIDI over SCSI (09h on/off, 0Ch in -> the OS's MIDI-in ring, 0Dh count,
0Eh fetch <- what the OS sends out of its UART), Rosetta's INQUIRY pages 0/3 (screen text + version, faked from the LCD),
Akai's remote command 20h (13h = MIDI: played into the OS, the rest ignored). Then:
  rosetta_pc_32.exe --relay 127.0.0.1 --rawrelay --isos
  py -3.11 -I tools/lab/fakepanel.py build/X.img"""
import os, sys, threading, re, time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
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
TX, RINGPUT, out = 0x3B050, 0x23450 + 0xA6B, bytearray()
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_AX
def put(uc, a, s_, u): out.append(uc.reg_read(UC_X86_REG_AX) >> 8 & 255); uc.mem_write(TX + 0x100, b"\0\0")
mu.hook_add(UC_HOOK_CODE, put, None, RINGPUT, RINGPUT); mu.ctl_flush_tb()
lock = threading.Lock(); log = open(os.environ.get("FAKELOG", os.devnull), "w")
stats = {"in": 0, "msgs": 0}

def scsi(cdb, data):
    """-> (status, bytes back)"""
    op = cdb[0]
    with lock:
        if op == 0x12:                                    # INQUIRY; byte 1 = 12h: Rosetta's pages
            p = cdb[2] if cdb[1] == 0x12 else -1
            ui.ticks(1); s = ui.screen().replace("|", "")[:32].ljust(32)
            if p == 0: return 0, bytes([ord("R"), ui.emu.nblocks >> 16 & 255, 0x80]) + s.encode("latin-1", "replace")[:32] + b"\0"
            if p == 3: return 0, bytes([ord("R"), 0, 0, 0, 0x51, 0x00, ord("C")]) + bytes(29)
            if p in (1, 2): return 0, bytes(36)
            return 0, b"AKAI    S2000" + bytes(23)
        if op == 0x09: ui.ticks(1); return 0, b""
        if op == 0x0C:                                    # MIDI in, in pieces the ring can hold
            for i in range(0, len(data), 96): ui.emu.midi_in(data[i:i + 96]); ui.ticks(2)
            stats["in"] += len(data); stats["msgs"] += data.count(0xF7)
            log.write("%.3f IN  " % time.time() + data.hex() + "\n"); log.flush()
            return 0, b""
        if op == 0x0D: ui.ticks(1); n = len(out); return 0, bytes([n >> 16 & 255, n >> 8 & 255, n & 255])
        if op == 0x0E:
            n = cdb[2] << 16 | cdb[3] << 8 | cdb[4]; b = bytes(out[:n]); del out[:n]
            if b: log.write("OUT " + b.hex() + "\n"); log.flush()
            return 0, b
        if op == 0x20:                                    # Akai remote; 13h = two MIDI messages (cdb 2-4, data 0-2): logged and played
            if cdb[1] == 0x13:
                log.write("%.3f MIDI " % time.time() + bytes(cdb[2:5]).hex() + " " + bytes(data[:3]).hex() + "\n"); log.flush()
                for m in (bytes(cdb[2:5]), bytes(data[:3])):
                    if m[0] & 0x80: ui.emu.midi_in(m)
            ui.ticks(1); return 0, b""
        if op == 0x00: return 0, b""
        return 1, b""

PAGES = os.path.join(os.path.dirname(H), "..", "hw", "colour_screen")
def sysex(data):
    """the phone's POST /sx: each SysEx message in, the S2000's answer to it back (as the panel's sx.h does)"""
    msgs, m, got = [], None, bytearray()
    for x in data:
        if x == 0xF0: m = bytearray()
        if m is not None: m.append(x)
        if x == 0xF7 and m is not None: msgs.append(bytes(m)); m = None
    with lock:
        for mm in msgs:
            del out[:]
            ui.emu.midi_in(mm)
            for _ in range(600):
                ui.ticks(1)
                if 0xF7 in out: break
            if 0xF7 not in out: return None
            got += out[out.index(0xF0):out.index(0xF7) + 1]; del out[:]
    return bytes(got)

class Hd(BaseHTTPRequestHandler):
    def log_message(self, *a): pass
    def send(self, code, body, kind="text/plain"):
        self.send_response(code); self.send_header("Content-Type", kind); self.send_header("Content-Length", str(len(body))); self.end_headers(); self.wfile.write(body)
    def do_POST(self):
        n = int(self.headers.get("Content-Length", 0)); body = self.rfile.read(n).decode().strip()
        if self.path.startswith("/sx"):
            b = sysex(bytes.fromhex(body))
            return self.send(200, b.hex().encode()) if b is not None else self.send(500, b"No answer from the S2000")
        self.send(404, b"")
    def do_GET(self):
        q = dict(re.findall(r"(\w+)=([0-9A-Fa-f]*)", self.path.split("?", 1)[-1]))
        page = self.path.split("?")[0].strip("/")
        if page in ("juno", "analog", "mods", "303", "drums", "scope"):    # the phone pages, from their sources (no socket: no notes)
            return self.send(200, open(os.path.join(PAGES, "page_" + page, "page_" + page + ".html"), "rb").read(), "text/html")
        if page == "rs.js": return self.send(200, b"", "application/javascript")
        if page == "fx":                                   # FAKED: Rosetta's effect list (the real one comes from INQUIRY page 4)
            nm = ["OFF", "ROOM", "HALL", "PLATE", "ECHO", "CHORUS", "FLANGER", "JUNO", "TAPE", "DUB", "RESO"]
            e = b"".join(bytes([70, 0, len(nm)]) + bytes(20) + n.encode().ljust(8) + bytes(5) for n in nm)
            return self.send(200, e.hex().encode())
        if not self.path.startswith("/akai"):
            self.send_response(404); self.end_headers(); return
        st, b = scsi(bytes.fromhex(q.get("cdb", "")), bytes.fromhex(q.get("out", "")))
        body = f"ok\nstatus {st}\nbytes {len(b)}\n{b.hex()}\n".encode()
        self.send_response(200); self.send_header("Content-Length", str(len(body))); self.end_headers(); self.wfile.write(body)

def report():
    import time
    while True:
        time.sleep(20)
        with lock: print("screen", ui.screen(), "in", stats["in"], "B,", stats["msgs"], "messages", flush=True)
threading.Thread(target=report, daemon=True).start()
AT = os.environ.get("FAKEIP", "127.0.0.1")               # another 127.x.x.x: two of them at the same time
print(f"fake panel up on {AT}:80", ui.screen(), flush=True)
ThreadingHTTPServer((AT, 80), Hd).serve_forever()
