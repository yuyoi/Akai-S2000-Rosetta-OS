"""The phone page /knobs against the emulated S2000: the real page, the real Akai OS behind it, /sx done here as sx.h does it.
  py -3 -I test/knobs_emu.py build/X.img [port]      (X.img in the repo's build folder; then open http://127.0.0.1:PORT/knobs)"""
import os, sys, threading
from http.server import BaseHTTPRequestHandler, HTTPServer
H = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(H, *[".."] * 4))
sys.path[:0] = [os.path.join(ROOT, "tools")]
import s2k_emu as E, s2k_ui as U
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_AX
img = sys.argv[1]; os.environ["S2K_DISK"] = img
_b, ui = E.S2K._block, None
def block(self, uc, a, s, u):
    _b(self, uc, a, s, u)
    if ui is not None and ui.stop_at is not None and self.nblocks >= ui.stop_at: uc.emu_stop()
E.S2K._block = block
ui = U.UI(open(os.path.splitext(img)[0] + ".bin", "rb").read()); ui.emu._block_impl = None; mu = ui.emu.mu
while mu.mem_read(0x3E023, 1)[0] != 1: ui.run_blocks(1_000_000)
ui.ticks(300); sent = bytearray()
def put(uc, a, s, u): sent.append(uc.reg_read(UC_X86_REG_AX) >> 8 & 255); uc.mem_write(0x3B150, b"\0\0")
mu.hook_add(UC_HOOK_CODE, put, None, 0x23450 + 0xA6B, 0x23450 + 0xA6B); mu.ctl_flush_tb()
def talk(b):
    out = b""
    while b:
        m, b = b[:b.index(0xF7) + 1], b[b.index(0xF7) + 1:]
        if m[0] != 0xF0 or len(m) > 200: return None, "Not a whole SysEx message"
        sent.clear(); ui.emu.midi_in(m)
        for _ in range(400):
            ui.ticks(1)
            if sent[-1:] == b"\xF7": break
        else: return None, "No answer to a message"
        assert len(sent) < 200, "too long for the Akai's ring"
        out += bytes(sent)
    return out, None
class Web(BaseHTTPRequestHandler):
    def log_message(self, *a): pass
    def reply(self, code, kind, body): self.send_response(code); self.send_header("Content-Type", kind); self.send_header("Content-Length", str(len(body))); self.end_headers(); self.wfile.write(body)
    def do_GET(self):
        s = open(os.path.join(H, "..", "s2000_panel", "knobs.h"), encoding="utf8").read()
        self.reply(200 if self.path == "/knobs" else 404, "text/html", s[s.index('R"HTML(') + 7:s.index(')HTML"')].encode())
    def do_POST(self):
        r, why = talk(bytes.fromhex(self.rfile.read(int(self.headers["Content-Length"])).decode())); self.reply(502 if why else 200, "text/plain", (why or r.hex()).encode())
print("ready", flush=True); HTTPServer(("127.0.0.1", int((sys.argv + [8099])[2] if len(sys.argv) > 2 else 8099)), Web).serve_forever()
