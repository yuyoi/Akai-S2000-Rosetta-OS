"""The panel's drive over Wi-Fi: python disk.py IP | put FILE [on] | get FILE [bytes] | check FILE"""
import sys, time, urllib.request, urllib.error, uuid
ip, what = sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else ""
def get(p, t=60): return urllib.request.urlopen(f"http://{ip}{p}", timeout=t).read()
def put(data, at=0, on=False, key="1"):
    b = uuid.uuid4().hex
    body = f'--{b}\r\nContent-Disposition: form-data; name="f"; filename="d"\r\nContent-Type: application/octet-stream\r\n\r\n'.encode() + data + f"\r\n--{b}--\r\n".encode()
    r = urllib.request.Request(f"http://{ip}/disk?at={at}&on={int(on)}", body, {"Content-Type": "multipart/form-data; boundary=" + b, "X-Rosetta": key})
    try: return urllib.request.urlopen(r, timeout=180).read().decode().strip()
    except urllib.error.HTTPError as e: return f"{e.code} {e.read().decode().strip()}"
if __name__ == "__main__":
    t = time.time()
    if what == "put": print(put(open(sys.argv[3], "rb").read(), 0, "on" in sys.argv), f"{time.time() - t:.1f} s")
    if what == "get": d = get(f"/disk?at=0&n={sys.argv[4] if len(sys.argv) > 4 else 4 << 20}"); open(sys.argv[3], "wb").write(d); print(len(d), f"{time.time() - t:.1f} s")
    if what == "check": a = open(sys.argv[3], "rb").read(); d = get(f"/disk?at=0&n={len(a)}"); print("same" if a == d else f"DIFFERENT, first at {next(i for i in range(len(a)) if i >= len(d) or a[i] != d[i])}", f"{time.time() - t:.1f} s")
    print(get("/disk").decode().strip())
