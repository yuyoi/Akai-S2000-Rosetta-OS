"""Show what the panel draws, as text dots: python screen.py IP"""
import socket, os, base64, sys
s = socket.create_connection((sys.argv[1], 81), 6); s.settimeout(6)
s.sendall(f"GET / HTTP/1.1\r\nHost: x\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: {base64.b64encode(os.urandom(16)).decode()}\r\nSec-WebSocket-Version: 13\r\nSec-WebSocket-Protocol: arduino\r\n\r\n".encode())
b = b""
while b"\r\n\r\n" not in b: b += s.recv(2000)
b = b.split(b"\r\n\r\n", 1)[1]
def need(n):
    global b
    while len(b) < n: b += s.recv(4000)
    r, b = b[:n], b[n:]; return r
while True:
    h = need(2); n = h[1] & 127
    if n == 126: n = int.from_bytes(need(2), "big")
    p = need(n)
    if h[0] & 15 == 2 and p[:1] == b"L": break
for row in (0, 1):
    for y in range(8): print(" ".join("".join("#" if p[1 + (row * 16 + c) * 8 + y] >> (4 - x) & 1 else "." for x in range(5)) for c in range(16)))
    print()
