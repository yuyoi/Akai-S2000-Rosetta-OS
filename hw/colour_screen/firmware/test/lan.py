"""Test the panel over the network: python lan.py IP half | update FILE | status"""
import socket, sys, time, urllib.request, urllib.error, re, uuid
ip, what = sys.argv[1], sys.argv[2]
def slot():
    try: t = urllib.request.urlopen(f"http://{ip}/update", timeout=4).read().decode()
    except Exception as e: return "no answer: " + type(e).__name__
    return re.search(r"Running now: ([^<]*)", t).group(1)
if what == "status": print(slot())
if what == "half":                       # a request that never ends must not stop or restart the panel
    s = socket.create_connection((ip, 80), 5); s.sendall(b"GET / HT"); t = time.time(); dead = None
    s.settimeout(1)
    while time.time() - t < 9:
        try:
            if s.recv(100) == b"": dead = "closed"; break
        except TimeoutError: pass
        except OSError as e: dead = type(e).__name__; break
    print("half request: held", round(time.time() - t, 1), "s", dead or "still open"); s.close(); time.sleep(1); print("after:", slot())
if what == "update":
    b = uuid.uuid4().hex; f = open(sys.argv[3], "rb").read(); hdr = {"Content-Type": "multipart/form-data; boundary=" + b}
    if "nokey" not in sys.argv: hdr["X-Rosetta"] = "1"
    body = f'--{b}\r\nContent-Disposition: form-data; name="f"; filename="x.bin"\r\nContent-Type: application/octet-stream\r\n\r\n'.encode() + f + f"\r\n--{b}--\r\n".encode()
    print("before:", slot()); t = time.time()
    try: r = urllib.request.urlopen(urllib.request.Request(f"http://{ip}/update" + ("" if "nokey" in sys.argv else "?rosetta=1"), body, hdr), timeout=120); print(r.status, r.read().decode())
    except urllib.error.HTTPError as e: print(e.code, e.read().decode())
    except Exception as e: print("failed:", e)
    print("took", round(time.time() - t, 1), "s")
    for _ in range(int(next((a[5:] for a in sys.argv if a.startswith("wait=")), 12)) // 3): time.sleep(3); print(" ", slot())
