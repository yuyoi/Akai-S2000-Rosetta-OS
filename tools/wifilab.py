"""The SysEx lab over Wi-Fi: PC -> panel (/akai) -> the stock OS's MIDI over SCSI (09h on / off, 0Ch in, 0Dh count, 0Eh out).
No MIDI cable. While it is on, the MIDI IN plug is dead, so use it as `with Wifi(ip) as lab:`; it always switches it off.

  py -3 -I tools/wifilab.py PANEL_ADDRESS ping | peek SEG:OFF N
"""
import sys
import time
import urllib.request


def nib(v, n):
    return [(v >> (4 * (n - 1 - k))) & 0xF for k in range(n)]


class Wifi:
    def __init__(self, ip):
        self.ip, self.buf = ip, b""

    def cmd(self, cdb, out=b"", tries=12):
        for k in range(tries):
            url = f"http://{self.ip}/akai?cdb={bytes(cdb).hex()}" + (f"&out={out.hex()}" if out else "")
            r = urllib.request.urlopen(url, timeout=8).read().decode().split("\n")
            if r[0] == "ok" and r[1] == "status 0":
                return bytes.fromhex(r[4])
            if out and r[0] != "bus busy" and r[0] != "no answer":
                break                               # the bytes may have gone in: never send them twice
            time.sleep(0.01 * (k + 1))
        raise IOError(f"SCSI {bytes(cdb).hex()}: {r[:3]}")

    def __enter__(self):
        self.cmd([9, 0, 1, 0, 0, 0])
        return self

    def __exit__(self, *a):
        for k in range(20):
            try:
                return self.cmd([9, 0, 0, 0, 0, 0]) and None
            except OSError:
                time.sleep(0.2)
        raise SystemExit("could not switch MIDI over SCSI off: the MIDI IN plug stays dead until the S2000 restarts")

    def waiting(self):
        return int.from_bytes(self.cmd([0x0D, 0, 0, 0, 0, 0]), "big")

    def send(self, data):
        data = bytes(data)
        for i in range(0, len(data), 160):          # its ring holds 256
            p = data[i:i + 160]
            try:
                self.cmd([0x0C, 0, *len(p).to_bytes(3, "big"), 0], p)
            except IOError as e:
                if "status 2" in str(e):            # the stock OS refuses 0Ch until 09h switched MIDI over SCSI on
                    raise IOError("MIDI over SCSI is off: use `with Wifi(ip) as lab:` (a cold boot starts it off)") from e
                raise

    def sx(self, body):
        self.send([0xF0, 0x7D, 0x53, *body, 0xF7])

    def get(self, timeout=2.0):
        """the next whole SysEx message from the S2000"""
        end = time.time() + timeout
        while time.time() < end:
            n = min(self.waiting(), 128)
            if n:
                self.buf += self.cmd([0x0E, 0, 0, 0, n, 0])
            if 0xF7 in self.buf and 0xF0 in self.buf:
                a = self.buf.index(0xF0)
                b = self.buf.index(0xF7, a)
                m, self.buf = self.buf[a:b + 1], self.buf[b + 1:]
                return m
            time.sleep(0.005)
        raise IOError(f"no answer, {len(self.buf)} B waiting: {self.buf.hex()}")

    def reply(self, code):
        while True:
            m = self.get()
            if m[:4] == bytes([0xF0, 0x7D, 0x53, code]):
                d = m[4:-1]
                return bytes(d[i] << 4 | d[i + 1] for i in range(0, len(d) - 1, 2))

    def ping(self):
        self.sx([0x05])
        return int.from_bytes(self.reply(0x45), "big")

    def peek(self, seg, off, n):
        out = b""
        while len(out) < n:
            k, o = min(48, n - len(out)), off + len(out)
            self.sx([0x04] + nib(seg, 4) + nib(o, 4) + nib(k, 2))
            r = self.reply(0x44)
            assert r[:4] == seg.to_bytes(2, "big") + o.to_bytes(2, "big") and len(r) == k + 4, r.hex()
            out += r[4:]
        return out

    def poke(self, seg, off, data):
        for i in range(0, len(data), 64):
            p = data[i:i + 64]
            self.sx([0x03] + nib(seg, 4) + nib(off + i, 4) + nib(len(p), 2) + [x for b in p for x in nib(b, 2)])


if __name__ == "__main__":
    with Wifi(sys.argv[1]) as lab:
        t = time.time()
        if sys.argv[2] == "ping":
            print(f"S2000 answers: version {lab.ping():#06x}, {1000 * (time.time() - t):.0f} ms")
        if sys.argv[2] == "peek":
            s, o = (int(x, 16) for x in sys.argv[3].split(":"))
            print(lab.peek(s, o, int(sys.argv[4], 0)).hex(" "))
