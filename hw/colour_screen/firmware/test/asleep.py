"""A phone that fell asleep with the page open must not slow the others down: python asleep.py IP
Opens pages that never read, changes the screen with the wheel, and times a key press from a good page."""
import sys, time, socket, os, base64, re, urllib.request
ip = sys.argv[1]
def ws(rcv=None):
    s = socket.socket()
    if rcv: s.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, rcv)
    s.settimeout(5); s.connect((ip, 81)); s.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
    s.sendall(f"GET / HTTP/1.1\r\nHost: {ip}:81\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: {base64.b64encode(os.urandom(16)).decode()}\r\nSec-WebSocket-Version: 13\r\n\r\n".encode()); return s
def send(s, *b): m = os.urandom(4); s.sendall(bytes([0x82, 0x80 | len(b)]) + m + bytes(x ^ m[i & 3] for i, x in enumerate(b)))
def sent(): return int(re.search(r"(\d+) sent", urllib.request.urlopen(f"http://{ip}/stat", timeout=20).read().decode()).group(1))
def feed(s):                                           # the good page reads and answers pings, like a browser
    s.setblocking(False)
    try:
        d = s.recv(65536)
        if b"\x89\x00" in d: s.setblocking(True); s.sendall(bytes([0x8A, 0x80]) + os.urandom(4))
    except BlockingIOError: pass
    s.setblocking(True)
good = ws(); time.sleep(.5); feed(good)
dead = [ws(512) for _ in range(2)]; worst = 0
for i in range(40):
    n = sent(); t = time.time(); send(good, 2, 1 if i & 1 else 255, 0)
    while sent() == n and time.time() - t < 12: feed(good); time.sleep(.01)
    d = time.time() - t; worst = max(worst, d)
    if d > .4: print(f"  step {i}: {d:.2f} s")
    time.sleep(.2); feed(good)
print(f"worst {worst * 1000:.0f} ms")
