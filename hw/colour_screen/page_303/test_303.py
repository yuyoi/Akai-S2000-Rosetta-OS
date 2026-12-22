"""Checks page_303.html in headless Chrome: lying down, small, standing up (it turns itself), PC. A pretend S2000 sits behind the socket.
   python test_303.py            needs Chrome, nothing else. Pictures: python test_303.py shots FOLDER [THEME | box | df]"""
import http.server, os, subprocess, sys, tempfile, threading, shutil
sys.stdout.reconfigure(encoding="utf-8"); D = os.path.dirname(os.path.abspath(__file__)); CH = r'C:\Program Files\Google\Chrome\Application\chrome.exe'
STUB = "<script>window.LOG=[];window.WebSocket=class{constructor(){this.readyState=1;window.WS=this;setTimeout(()=>this.onopen&&this.onopen(),50)}send(b){LOG.push([performance.now(),...(typeof b=='string'?[b[0],b]:b)])}};</script>"
WEB = os.environ.get('WEB', '')   # WEB=conv: the page as the panel serves it (firmware/build/web, made by web/oldweb.js); WEB=emu: that page as an old tablet sees it
WD = os.path.join(D, '..', 'firmware', 'build', 'web', *(['emu'] if WEB == 'emu' else []))
def web_extra(p):   # the files the emu pages ask for
    if p in ('/oldapi.js', '/emutouch.js'): return open(os.path.join(D, '..', 'firmware', 'web', p[1:]), 'rb').read()
got = {}; ready = threading.Event()
class H(http.server.BaseHTTPRequestHandler):
    def log_message(self, *a): pass
    def out(self, b, t='text/html'): self.send_response(200); self.send_header('Content-Type', t + '; charset=utf-8'); self.end_headers(); self.wfile.write(b)
    def do_GET(self):
        p, _, q = self.path.partition('?')
        if p == '/frame': w, h, k = q.split(','); self.out(f"<body style='margin:0'><iframe id=f width={w} height={h} style='border:0;display:block' src='/page?{k}'></iframe>".encode())
        elif p == '/page':
            q, th = q[:4], q[4:]
            s = open(os.path.join(WD, '303.html') if WEB else os.path.join(D, 'page_303.html'), encoding='utf-8').read().replace('<style>', STUB + ("<script src=/emutouch.js></script>" if WEB == 'emu' else '') + '<style>', 1)
            self.out((s + ('<script src=/test.js></script>' if q == 'test' else '<script>setTimeout(()=>{' + SHOT + '},100)</script>' if q == 'play' else '')).encode())
        elif web_extra(p): self.out(web_extra(p), 'text/javascript')
        elif p == '/rs.js' and WEB: self.out(open(os.path.join(WD, 'rs.js'), 'rb').read(), 'text/javascript')
        elif p == '/rs.js':
            t = open(os.path.join(D, '..', 'firmware', 's2000_panel', 'rs.h'), encoding='utf-8').read(); self.out(t[t.index('R"JS(') + 5:t.rindex(')JS"')].encode(), 'text/javascript')
        elif p == '/test.js': self.out(open(os.path.join(D, 'test_303.js'), 'rb').read(), 'text/javascript')
        else: self.send_error(404)
    def do_POST(self):
        b = self.rfile.read(int(self.headers['Content-Length'])).decode(); self.out(b'')
        if self.path.startswith('/jserr'):   # an old browser telling the panel (web/compat.js): only errors count
            if not ('| loaded,' in b or '| after 8 s' in b or '| sound: clock' in b or '| drag ' in b): got.setdefault('js', []).append(b)
            if '| drag ' in b: print('   ', b[:400])
            return
        got['r'] = b + ''.join('\nFAIL old browser told: ' + x for x in got.get('js', [])); ready.set()
SHOT = "ac={currentTime:1};timer=1;env={t:1,acc:0};lamp(6);runs(1);location.search.slice(6)&&theme(+location.search.slice(6));if(location.search.includes('df')){S.df=1;lampDF();drawer(true);$('k3').style.animation='none'}if(location.search.includes('box')){fetch=async()=>({ok:false,text:async()=>''});$('box').hidden=0;tell('Tap a program to make it slide like a 303: one note at a time, with glide.');'RS SAW,RS SQUARE,ACID 1,ACID 2,SUB BASS,FM BASS,STRINGS,PIANO,CHOIR,BRASS,ORGAN,PAD 1,PAD 2,KICKS,SNARES,HATS,VOX,FX 1,FX 2,BELLS'.split(',').forEach((t,i)=>{const k=el('button','',$('list'));el('span','led'+(i?'':' on'),k);el('span','',k).textContent=i+1+'  '+t;el('em','',k).textContent=i?'':'UNDO'})}"
s = http.server.ThreadingHTTPServer(('127.0.0.1', 0), H); threading.Thread(target=s.serve_forever, daemon=True).start(); U = f'http://127.0.0.1:{s.server_port}'
def chrome(prof, *a): return [CH, '--headless=new', '--disable-gpu', '--no-first-run', '--mute-audio', '--autoplay-policy=no-user-gesture-required', '--user-data-dir=' + prof, *a]
TH = sys.argv[3] if len(sys.argv) > 3 else ''
SIZES = [(844, 335), (667, 320), (390, 760), (1280, 640)]; bad = 0; T = tempfile.mkdtemp()
try:
    if sys.argv[1:2] == ['shots']:
        for w, h in SIZES:
            f = os.path.abspath(os.path.join(sys.argv[2], f'303_{w}x{h}.png'))
            subprocess.run(chrome(T, '--hide-scrollbars', '--force-device-scale-factor=2', f'--window-size={max(w, 500)},{h}', '--virtual-time-budget=900', '--screenshot=' + f, f'{U}/frame?{w},{h},play=' + TH), capture_output=True, timeout=60); print(f)
    else:
        for w, h in SIZES:
            ready.clear(); got.clear(); p = subprocess.Popen(chrome(T, '--window-size=1400,900', '--remote-debugging-port=0', f'{U}/frame?{w},{h},test'), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            ready.wait(40); subprocess.run(['taskkill', '/F', '/T', '/PID', str(p.pid)], capture_output=True); r = got.get('r', 'FAIL no answer').split('\n'); f = [x for x in r if not x.startswith('ok')]; bad += len(f)
            print(f'== {w} x {h}: {len(r) - len(f)} ok, {len(f)} failed'); print('\n'.join(r if w == 844 else f))
finally: s.shutdown(); shutil.rmtree(T, ignore_errors=True)
sys.exit(bool(bad))
