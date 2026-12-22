"""Checks the /drums page in headless Chrome with a pretend panel behind the socket, at a phone lying down, a phone standing
(the page turns itself) and a tablet. python test_drums.py [shots FOLDER]"""
import http.server, os, subprocess, sys, tempfile, threading, shutil
sys.stdout.reconfigure(encoding="utf-8"); D = os.path.dirname(os.path.abspath(__file__)); CH = r'C:\Program Files\Google\Chrome\Application\chrome.exe'
WEB = os.environ.get('WEB', '')   # WEB=conv: the page as the panel serves it (firmware/build/web, made by web/oldweb.js); WEB=emu: that page as an old tablet sees it
WD = os.path.join(D, '..', 'firmware', 'build', 'web', *(['emu'] if WEB == 'emu' else []))
def web_extra(p):   # the files the emu pages ask for
    if p in ('/oldapi.js', '/emutouch.js'): return open(os.path.join(D, '..', 'firmware', 'web', p[1:]), 'rb').read()
PAGE = open(os.path.join(WD, 'drums.html') if WEB else os.path.join(D, 'page_drums.html'), encoding='utf-8').read()
shots = sys.argv[sys.argv.index('shots') + 1] if 'shots' in sys.argv else None
STUB = "<script>localStorage.clear();window.LOG=[];window.WebSocket=function(){var s=this;s.readyState=1;window.WS=s;s.send=function(b){LOG.push(typeof b=='string'?b:Array.from(new Uint8Array(b)))};setTimeout(function(){s.onopen&&s.onopen()},20)};</script>"
TEST = r"""
(async()=>{const R=[],ok=(n,c,x)=>R.push((c?'ok   ':'FAIL ')+n+(x===undefined?'':'  ['+x+']')),zz=ms=>new Promise(r=>setTimeout(r,ms)),$=i=>document.getElementById(i);
const mid=e=>{const r=e.getBoundingClientRect();return[r.x+r.width/2,r.y+r.height/2]},pe=(e,t,x,y,id=1)=>e.dispatchEvent(new PointerEvent(t,{bubbles:true,cancelable:true,clientX:x,clientY:y,pointerId:id,isPrimary:true}));
const tell=s=>WS.onmessage({data:s}),seqs=()=>LOG.filter(x=>typeof x=='string'&&x.startsWith('seq ')),lastSeq=()=>seqs().slice(-1)[0]||'';
await zz(80);ok('says hello as a drum page',LOG[0]=='drums',LOG[0]);
tell('run 0');await zz(80);const s0=lastSeq();ok('the panel had nothing: the page sends its pattern',s0.startsWith('seq 1200 50 0 8 36 16 0 f000f000'),s0.slice(0,40));
// everything on the screen
const W=innerWidth,H=innerHeight,rot=H>W,vis=[...document.querySelectorAll('#rig button,#rig .s,#rig .lcd b,#rig .ln')].filter(e=>e.offsetParent!==null);
const out=vis.filter(e=>{const r=e.getBoundingClientRect();return r.left<-.5||r.top<-.5||r.right>W+.5||r.bottom>H+.5||r.width<8||r.height<8});ok('everything is on the screen'+(rot?' (turned)':''),!out.length,out.length+' out: '+out.slice(0,4).map(e=>e.textContent||e.className).join('|'));
const st=[...document.querySelectorAll('.tr')[1].querySelectorAll('.s')],sz=st[0].getBoundingClientRect();ok('step keys big enough to hit',Math.min(sz.width,sz.height)>=16,Math.round(sz.width)+'x'+Math.round(sz.height));
// tap a step, drag along the row
LOG.length=0;let [x,y]=mid(st[0]);pe(st[0],'pointerdown',x,y);let [x2,y2]=mid(st[3]);pe(window,'pointermove',x2,y2);pe(window,'pointerup',x2,y2);await zz(60);
ok('snare: tap step 1 and drag to 4 = 4 steps on',lastSeq().includes(' 38 16 0 ccccc0000000c000'),lastSeq().split(' 38 ')[1].slice(0,25));
ok('it sounds the drum while stopped',LOG.some(m=>m+''=='144,38,103'),JSON.stringify(LOG.filter(m=>typeof m!='string')));
// accent
$('acc').click();[x,y]=mid(st[0]);pe(st[0],'pointerdown',x,y);pe(window,'pointerup',x,y);await zz(60);ok('ACCENT on a lit step makes it loud',lastSeq().includes(' 38 16 0 fccc'),lastSeq().split(' 38 ')[1].slice(0,25));$('acc').click();
// play, playhead
LOG.length=0;$('play').click();await zz(80);ok('PLAY asks the panel',LOG.includes('play'));tell('run 1');tell('step 21');await zz(20);
const ph=[...document.querySelectorAll('.tr')[0].querySelectorAll('.s')].findIndex(s=>s.classList.contains('p'));ok('step 21 of a 16-step track lights step 6',ph==5,ph);ok('PLAY key says STOP',$('pt').textContent=='STOP');
$('play').click();await zz(80);ok('and STOP',LOG.includes('stop'));tell('run 0');
// tempo + steps
LOG.length=0;const plus=document.querySelector('[data-n="bpm,1"]');pe(plus,'pointerdown',0,0);pe(plus,'pointerup',0,0);await zz(60);ok('tempo + = 121',lastSeq().startsWith('seq 1210 '),lastSeq().slice(0,12));
const lp=document.querySelector('[data-n="len,1"]');for(let i=0;i<16;i++){pe(lp,'pointerdown',0,0);pe(lp,'pointerup',0,0)}await zz(60);
ok('STEPS 32: the kick carries on into steps 17-32',/ 36 32 0 (f000f000f070f000){2}/.test(lastSeq()),lastSeq().split(' 36 ')[1].slice(0,40));
ok('VIEW shows 2 pages',$('pages').children.length==2&&!$('wg').hidden);
// a track's sheet: a new note
document.querySelector('.tr .hd').click();await zz(30);const keys=[...document.querySelectorAll('#kb button')];ok('the kick sheet shows C1 lit',keys.find(b=>b.classList.contains('on')).textContent=='C1');
LOG.length=0;keys[1].click();await zz(60);ok('C# makes the kick 37 and plays it',lastSeq().includes(' 37 32 0 ')&&LOG.some(m=>m+''=='144,37,100'));
document.querySelector('#veil').click();await zz(30);ok('the row shows C#1',document.querySelector('.tr .hd em').textContent=='C#1');
// another phone changed the pattern
tell('seq 900 60 0 2 36 4 0 f0f0 38 3 1 0c0');await zz(30);ok('a pattern from the panel shows here',document.querySelectorAll('.tr').length==2&&$('bpm').textContent=='90.0'&&$('sw').textContent=='60%');
// BEATS (Looney Tuney): BREAKS fills the KIT, 32 steps, its tempo and swing; UNDO BEAT gives the 2-track pattern back
LOG.length=0;$('more').click();await zz(30);const bk=[...document.querySelectorAll('.sh .key')].find(b=>b.textContent=='BREAKS');ok('the sheet has BEATS',!!bk&&[...document.querySelectorAll('.sh .key')].some(b=>b.textContent=='GABBA'));bk.click();await zz(60);
ok('BREAKS: 132 BPM, swing 54, 8 tracks',lastSeq().startsWith('seq 1320 54 0 8 '),lastSeq().slice(0,20));ok('its kick: 32 steps, accents and ghost-free',lastSeq().includes(' 36 32 0 f0c0000000cc000000cf000000c00000 '),lastSeq().split(' 36 ')[1].slice(0,40));
ok('a 16-step hat line repeats to 32',lastSeq().includes(' 42 32 0 '+'c0c0c0c0c0c0c0c0'.repeat(2)));ok('VIEW shows 2 pages',$('pages').children.length==2);
$('more').click();await zz(30);[...document.querySelectorAll('.sh .key')].find(b=>b.textContent=='UNDO BEAT').click();await zz(60);ok('UNDO BEAT: the old pattern is back',lastSeq().startsWith('seq 900 60 0 2 36 4 0 f0f0 38 3 1 0c0'),lastSeq().slice(0,40));
$('more').click();await zz(30);[...document.querySelectorAll('.sh .key')].find(b=>b.textContent=='GABBA').click();await zz(60);ok('GABBA: 190 BPM, four on the floor, all accents',lastSeq().startsWith('seq 1900 50 0 8 ')&&lastSeq().includes(' 36 16 0 f000f000f000f000 '),lastSeq().slice(0,60));
await fetch('/r',{method:'POST',body:R.join('\n')})})().catch(e=>fetch('/r',{method:'POST',body:'FAIL '+e.stack}));
"""
got = {}; ready = threading.Event()
class H(http.server.BaseHTTPRequestHandler):
    def log_message(self, *a): pass
    def out(self, b, t='text/html'): self.send_response(200); self.send_header('Content-Type', t + '; charset=utf-8'); self.end_headers(); self.wfile.write(b)
    def do_GET(self):
        p, _, q = self.path.partition('?')
        if p == '/frame': w, h = q.split(',')[:2]; self.out(f"<body style='margin:0;background:#000'><iframe width={w} height={h} style='border:0;display:block' src='/drums{'?shot' if 'shot' in q else ''}{'sheet' if 'sheet' in q else ''}'></iframe>".encode())
        elif p == '/drums':
            t = PAGE.replace('<style>', STUB + ("<script src=/emutouch.js></script>" if WEB == 'emu' else '') + '<style>', 1)
            t = t.replace('</html>', '<script src=/t.js></script></html>') if 'shot' not in q else t.replace('</html>', "<script>setTimeout(()=>{WS.onmessage({data:'run 1'});WS.onmessage({data:'step 6'});if(location.search.includes('sheet'))document.querySelectorAll('.hd')[1].click()},200)</script></html>")
            self.out(t.encode())
        elif web_extra(p): self.out(web_extra(p), 'text/javascript')
        elif p == '/t.js': self.out(TEST.encode(), 'text/javascript')
        elif p == '/rs.js': self.out(b'', 'text/javascript')
        else: self.send_error(404)
    def do_POST(self):
        b = self.rfile.read(int(self.headers['Content-Length'])).decode()
        if self.path == '/sx': self.send_error(500); return   # no S2000 here: the more-sheet's program list says so
        self.out(b'')
        if self.path.startswith('/jserr'):   # an old browser telling the panel (web/compat.js): only errors count
            if not ('| loaded,' in b or '| after 8 s' in b or '| sound: clock' in b or '| drag ' in b): got.setdefault('js', []).append(b)
            return
        got['r'] = b + ''.join('\nFAIL old browser told: ' + x for x in got.get('js', [])); ready.set()
s = http.server.ThreadingHTTPServer(('127.0.0.1', 0), H); threading.Thread(target=s.serve_forever, daemon=True).start(); U = f'http://127.0.0.1:{s.server_port}'
bad = 0; T = tempfile.mkdtemp()
try:
    for w, h in [(844, 390), (390, 844), (1280, 800), (667, 320)]:
        ready.clear(); got.clear(); p = subprocess.Popen([CH, '--headless=new', '--disable-gpu', '--no-first-run', '--user-data-dir=' + T, '--window-size=1400,1000', f'{U}/frame?{w},{h}'], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        ready.wait(40); subprocess.run(['taskkill', '/F', '/T', '/PID', str(p.pid)], capture_output=True); r = got.get('r', 'FAIL no answer').split('\n'); f = [x for x in r if not x.startswith('ok')]; bad += len(f)
        print(f'== {w} x {h}: {len(r) - len(f)} ok, {len(f)} failed'); print('\n'.join(x for x in r if not x.startswith('ok')) or '')
        if shots:
            os.makedirs(shots, exist_ok=True)
            for x in ['shot'] + (['shot,sheet'] if (w, h) == (844, 390) else []):
                subprocess.run([CH, '--headless=new', '--disable-gpu', '--no-first-run', '--user-data-dir=' + T, '--hide-scrollbars', f'--window-size={max(w,500)},{h}', '--virtual-time-budget=1500',
                                '--screenshot=' + os.path.join(shots, f'drums_{w}x{h}{"_sheet" if "sheet" in x else ""}.png'), f'{U}/frame?{w},{h},{x}'], capture_output=True, timeout=60)
finally: s.shutdown(); shutil.rmtree(T, ignore_errors=True)
sys.exit(bool(bad))
