"""Pictures of every panel page as a new browser and as an old one (Chrome 30 / Android 4.x) shows it, plus any script errors.
   python web/shots.py OUTFOLDER [page ...] [WxH ...]      from firmware/, after node web/oldweb.js
   new = build/web/NAME.html in this Chrome; old = build/web/emu/NAME.html: same page, CSS cut to what old Chrome reads, new APIs taken away."""
import http.server, os, subprocess, sys, tempfile, threading, shutil, json, re
sys.stdout.reconfigure(encoding="utf-8")
CH = r'C:\Program Files\Google\Chrome\Application\chrome.exe'
W = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'build', 'web'); HERE = os.path.dirname(os.path.abspath(__file__))
args = sys.argv[1:]; OUT = args.pop(0)
pages = [a for a in args if not re.match(r'^\d+x\d+$', a)] or ['page', 'knobs', 'space', 'sounds', 'update', '303', 'drums']
sizes = [tuple(map(int, a.split('x'))) for a in args if re.match(r'^\d+x\d+$', a)] or [(1280, 800), (844, 390), (390, 844)]
STUB = """<script>window.__E=[];window.onerror=function(m,u,l,c,e){__E.push(m+' @'+l+':'+c)};
window.WebSocket=function(){var s=this;s.readyState=1;s.send=function(){};window.WS=s;setTimeout(function(){s.onopen&&s.onopen()},20)};
setTimeout(function(){var x=new XMLHttpRequest();x.open('POST','/err?'+location.pathname);x.send(__E.join('\\n'))},1500)</script>"""
errs = {}
class H(http.server.BaseHTTPRequestHandler):
    def log_message(self, *a): pass
    def out(self, b, t='text/html', code=200): self.send_response(code); self.send_header('Content-Type', t + '; charset=utf-8'); self.end_headers(); self.wfile.write(b)
    def do_GET(self):
        p, _, q = self.path.partition('?')
        if p == '/frame': w, h, src = q.split(','); self.out(f"<body style='margin:0;background:#000'><iframe width={w} height={h} style='border:0;display:block' src='{src}'></iframe>".encode()); return
        m = re.match(r'^/(new|old|src)/(\w+)$', p)
        if m:
            f = os.path.join(W, {'new': '', 'old': 'emu', 'src': 'src'}[m[1]], m[2] + '.html'); t = open(f, encoding='utf-8').read()
            t = t.replace('__CH__', '0').replace('__VER__', 'test').replace('__SLOT__', 'app0')
            at = t.find('<style>'); at = at if at >= 0 else t.find('<body')
            t = t[:at] + STUB + t[at:]
            t = t.replace('src=/rs.js', f'src=/{m[1]}/rs.js'); self.out(t.encode()); return
        m = re.match(r'^/(new|old|src)/rs\.js$', p)
        if m: self.out(open(os.path.join(W, 'src' if m[1] == 'src' else '', 'rs.js'), encoding='utf-8').read().encode(), 'text/javascript'); return
        if p == '/oldapi.js': self.out(open(os.path.join(HERE, 'oldapi.js'), encoding='utf-8').read().encode(), 'text/javascript'); return
        self.out(b'', code=404)
    def do_POST(self):
        p, _, q = self.path.partition('?'); b = self.rfile.read(int(self.headers.get('Content-Length', 0))).decode()
        if b: errs[q] = b
        self.out(b'')
s = http.server.ThreadingHTTPServer(('127.0.0.1', 0), H); threading.Thread(target=s.serve_forever, daemon=True).start(); U = f'http://127.0.0.1:{s.server_port}'
MODES = os.environ.get('MODES', 'new,old').split(',')   # MODES=src,new: the pages as written against the made ones, both in this Chrome
os.makedirs(OUT, exist_ok=True); T = tempfile.mkdtemp()
try:
    for pg in pages:
        for w, h in sizes:
            for mode in MODES:
                png = os.path.join(OUT, f'{pg}_{w}x{h}_{mode}.png')
                subprocess.run([CH, '--headless=new', '--disable-gpu', '--no-first-run', '--user-data-dir=' + T, '--hide-scrollbars', '--touch-events=enabled', f'--window-size={max(w, 500)},{h}',
                                '--virtual-time-budget=2500', '--screenshot=' + png, f'{U}/frame?{w},{h},/{mode}/{pg}'], capture_output=True, timeout=90)
    for k, v in sorted(errs.items()): print('ERRORS', k, '\n  ' + v.replace('\n', '\n  '))
    print('pictures in', OUT, '| errors on', len(errs), 'page loads')
finally: s.shutdown(); shutil.rmtree(T, ignore_errors=True)
