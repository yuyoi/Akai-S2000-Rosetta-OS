"""An Akai sample CD for the S2000, over Wi-Fi: the panel shows the image as a hard disk (hw/colour_screen/firmware/s2000_panel/cd.h).
python tools/cdserve.py 192.168.1.x "My CD.iso"     .iso / .bin / .hds / .nrg with Akai partitions. Ctrl+C takes the CD out."""
import os, socket, struct, sys, time
PIECE, SIG = 32768, bytes([0x05, 0x0D, 0x0A, 0x1A, 0x0F, 0x27, 0x14, 0x34])


def start(f):                                       # a .nrg has something in front of the first partition
    h = f.read(1 << 20)
    if h[4:12] == SIG:
        return 0
    i = h.find(SIG)
    if i < 4 or (i - 4) % 2048:
        raise SystemExit("No Akai partition in that file.")
    return i - 4


def all_of(s, n):
    b = b""
    while len(b) < n:
        c = s.recv(n - len(b))
        if not c:
            raise ConnectionError("the panel hung up")
        b += c
    return b


def serve(ip, path, until=lambda: False):
    with open(path, "rb") as f:
        at = start(f)
        size = os.path.getsize(path) - at
        with socket.create_connection((ip, 82), 5) as s:
            s.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
            s.settimeout(None)
            s.sendall(b"S2KCD1\0\0" + struct.pack("<II", min(size // 512, 1 << 21), 0))
            print(f"CD in: {os.path.basename(path)}, {size >> 20} MB", flush=True)
            n = 0
            while not until():
                k, = struct.unpack("<I", all_of(s, 4))
                f.seek(at + k * PIECE)
                s.sendall(f.read(min(PIECE, max(0, size - k * PIECE))).ljust(PIECE, b"\0"))
                n += 1
                if n % 32 == 1:
                    print(f"{n * 32} KB sent, now at {k * PIECE >> 20} MB", flush=True)


if __name__ == "__main__":
    while True:
        try:
            serve(sys.argv[1], sys.argv[2])
        except KeyboardInterrupt:
            break
        except OSError as e:
            print(e, "- trying again", flush=True)
            time.sleep(2)
