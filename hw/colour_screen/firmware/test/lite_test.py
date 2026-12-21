"""Checks the /lite page (s2000_panel/lite.h) in headless Chrome with a pretend panel behind the socket: keys, pads with two fingers,
the data strip, banks, the screen, and the layout on a phone and on a tablet lying down. Also: its script is plain ES5 (Chrome 31).
python test/lite_test.py          (needs Chrome; the ES5 check needs node + acorn, it is skipped without them)"""
import http.server, os, subprocess, sys, tempfile, threading, shutil, json
sys.stdout.reconfigure(encoding="utf-8"); D = os.path.dirname(os.path.abspath(__file__)); CH = r'C:\Program Files\Google\Chrome\Application\chrome.exe'
src = open(os.path.join(D, '..', 's2000_panel', 'lite.h'), encoding='utf-8').read()
PAGE = src[src.index('R"HTML(') + 7:src.index(')HTML"')].replace('__CH__', '2')
STUB = "<script>window.LOG=[];window.WebSocket=function(){var s=this;s.readyState=1;window.WS=s;s.send=function(b){LOG.push(typeof b=='string'?b:Array.prototype.slice.call(new Uint8Array(b)))};setTimeout(function(){s.onmessage({data:'2 0.49C'})},30)};</script>"
TEST = r"""
(async()=>{const R=[],ok=(n,c,x)=>R.push((c?'ok   ':'FAIL ')+n+(x===undefined?'':'  ['+x+']')),zz=ms=>new Promise(r=>setTimeout(r,ms)),$=i=>document.getElementById(i);
const mid=e=>{const r=e.getBoundingClientRect();return[r.x+r.width/2,r.y+r.height/2]};
const ms=(e,t,x,y)=>e.dispatchEvent(new MouseEvent(t,{bubbles:true,cancelable:true,clientX:x,clientY:y}));
const tch=(e,t,id,x,y)=>{const T=new Touch({identifier:id,target:e,clientX:x,clientY:y});e.dispatchEvent(new TouchEvent(t,{bubbles:true,cancelable:true,touches:t=='touchend'?[]:[T],changedTouches:[T]}))};
const W=innerWidth,H=innerHeight,wide=W>=700&&W>H;await zz(80);
ok('status shows the version',$('st').textContent=='v0.49C',$('st').textContent);
if(!wide){$('tm').click();await zz(20)}
const vis=[...document.querySelectorAll('button,select,#strip,canvas')].filter(e=>e.offsetParent!==null);
const bad=vis.filter(e=>{const r=e.getBoundingClientRect();return r.left<-.5||r.right>W+.5||r.width<20});ok('nothing sticks out sideways',!bad.length,bad.map(e=>e.textContent).join());
ok(wide?'tablet lying down: menu and pads side by side':'phone: one at a time, MENU shows the keys',wide?$('B').offsetParent&&$('A').offsetParent&&$('A').getBoundingClientRect().left>W/3:$('B').offsetParent&&!$('A').offsetParent);
// the screen
const b=new Uint8Array(257);b[0]=76;for(let i=1;i<257;i++)b[i]=31;WS.onmessage({data:b.buffer});const px=$('lcd').getContext('2d').getImageData(20,16,1,1).data;ok('the screen draws dots',px[0]+px[1]+px[2]>200,[...px.slice(0,3)]);
// keys
LOG.length=0;const pg=document.querySelector('[data-k="0"]'),[px1,py1]=mid(pg);ms(pg,'mousedown',px1,py1);ok('PAGE pressed',JSON.stringify(LOG)=='[[1,0,1]]',JSON.stringify(LOG));ms(document,'mouseup',0,0);ok('and let go',JSON.stringify(LOG[1])=='[1,0,0]');
LOG.length=0;const ex=document.querySelector('[data-k="5"]'),[ex1,ey1]=mid(ex);tch(ex,'touchstart',7,ex1,ey1);tch(ex,'touchend',7,ex1,ey1);ok('EXIT by finger',JSON.stringify(LOG)=='[[1,5,1],[1,5,0]]',JSON.stringify(LOG));
// the data wheel
LOG.length=0;const st=$('strip'),[sx,sy]=mid(st);tch(st,'touchstart',3,sx,sy);tch(st,'touchmove',3,sx+50,sy);tch(st,'touchmove',3,sx+20,sy);tch(st,'touchend',3,sx+20,sy);ok('strip: right 50 px = 2 steps, back 30 = 1 down',JSON.stringify(LOG)=='[[2,2,0],[2,255,0]]',JSON.stringify(LOG));
LOG.length=0;const up=$('up'),[ux,uy]=mid(up);tch(up,'touchstart',4,ux,uy);await zz(700);tch(up,'touchend',4,ux,uy);const n=LOG.length;await zz(200);ok('DATA + held repeats, stops on let go',n>=3&&LOG.length==n&&LOG.every(m=>m+''=='2,1,0'),n);
// pads
if(!wide){$('tp').click();await zz(20)}
const P=[...document.querySelectorAll('#pads .row>div')];ok('16 pads, A01 is C1 bottom left',P.length==16&&P[12].textContent=='A01C1',P[12].textContent);
LOG.length=0;const r0=P[12].getBoundingClientRect(),r1=P[15].getBoundingClientRect();tch(P[12],'touchstart',1,r0.x+5,r0.y+2);tch(P[15],'touchstart',2,r1.x+5,r1.bottom-2);
ok('two fingers, two notes on channel 3, top = loud',LOG.length==2&&LOG[0][0]==146&&LOG[0][1]==36&&LOG[0][2]>=120&&LOG[1][1]==39&&LOG[1][2]<=55,JSON.stringify(LOG));ok('both lit',P[12].className.includes('on')&&P[15].className.includes('on'));
tch(P[12],'touchend',1,0,0);ok('one let go, one note off',JSON.stringify(LOG[2])=='[130,36,0]'&&LOG.length==3);tch(P[15],'touchend',2,0,0);ok('the other one too',JSON.stringify(LOG[3])=='[130,39,0]'&&!P[15].className.includes('on'));
LOG.length=0;document.querySelector('[data-b="1"]').click();$('full').click();const rb=P[0].getBoundingClientRect();tch(P[0],'touchstart',5,rb.x+5,rb.bottom-2);tch(P[0],'touchend',5,0,0);ok('bank B + FULL LEVEL: B13 = 64 at 127',JSON.stringify(LOG)=='[[146,64,127],[130,64,0]]',JSON.stringify(LOG));
$('ch').value=0;$('ch').onchange();LOG.length=0;ms(P[0],'mousedown',rb.x+5,rb.y+5);ms(document,'mouseup',0,0);ok('MIDI 1 picked: channel 1, mouse works too',JSON.stringify(LOG)=='[[144,64,127],[128,64,0]]',JSON.stringify(LOG));
WS.onclose&&0;await fetch('/r',{method:'POST',body:R.join('\n')})})().catch(e=>fetch('/r',{method:'POST',body:'FAIL '+e.stack}));
"""
got = {}; ready = threading.Event()
class H(http.server.BaseHTTPRequestHandler):
    def log_message(self, *a): pass
    def out(self, b, t='text/html'): self.send_response(200); self.send_header('Content-Type', t + '; charset=utf-8'); self.end_headers(); self.wfile.write(b)
    def do_GET(self):
        p, _, q = self.path.partition('?')
        if p == '/frame': w, h = q.split(','); self.out(f"<body style='margin:0'><iframe width={w} height={h} style='border:0;display:block' src='/lite'></iframe>".encode())
        elif p == '/lite': self.out((PAGE.replace('<style>', STUB + '<style>', 1).replace('</body>', '<script src=/t.js></script></body>')).encode())
        elif p == '/t.js': self.out(TEST.encode(), 'text/javascript')
        else: self.send_error(404)
    def do_POST(self): got['r'] = self.rfile.read(int(self.headers['Content-Length'])).decode(); self.out(b''); ready.set()
s = http.server.ThreadingHTTPServer(('127.0.0.1', 0), H); threading.Thread(target=s.serve_forever, daemon=True).start(); U = f'http://127.0.0.1:{s.server_port}'
bad = 0; T = tempfile.mkdtemp()
try:
    js = PAGE[PAGE.index('<script>') + 8:PAGE.index('</script>')]
    acorn = os.path.expanduser(r'~\.vscode\extensions\pythagoratechnologies.gpt-pilot-vs-code-0.2.32\ui\node_modules')
    r = subprocess.run(['node', '-e', "try{require('acorn').parse(require('fs').readFileSync(0,'utf8'),{ecmaVersion:5});console.log('ok   plain ES5 (Chrome 31 can read it)')}catch(e){console.log('FAIL not ES5: '+e.message)}"],
                       input=js, capture_output=True, text=True, env={**os.environ, 'NODE_PATH': acorn})
    line = r.stdout.strip() or 'skip ES5 check (no node / acorn)'; print(line); bad += line.startswith('FAIL')
    for w, h in [(390, 760), (1280, 760)]:
        ready.clear(); got.clear(); p = subprocess.Popen([CH, '--headless=new', '--disable-gpu', '--no-first-run', '--user-data-dir=' + T, '--window-size=1400,900', '--touch-events=enabled', f'{U}/frame?{w},{h}'], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        ready.wait(40); subprocess.run(['taskkill', '/F', '/T', '/PID', str(p.pid)], capture_output=True); r = got.get('r', 'FAIL no answer').split('\n'); f = [x for x in r if not x.startswith('ok')]; bad += len(f)
        print(f'== {w} x {h}: {len(r) - len(f)} ok, {len(f)} failed'); print('\n'.join(r))
finally: s.shutdown(); shutil.rmtree(T, ignore_errors=True)
sys.exit(bool(bad))
