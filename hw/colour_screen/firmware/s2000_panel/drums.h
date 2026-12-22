// The page /drums. Made by build.ps1 from hw/colour_screen/page_drums/page_drums.html: change that one, not this.
#pragma once
static const char PAGEDRUMS[] PROGMEM = R"PDRUM(<!doctype html><html lang=en><meta charset=utf-8><script>try{if(!/full/.test(location.search)&&!(window.CSS&&CSS.supports&&CSS.supports('display','grid')&&window.Promise&&window.fetch))location.replace('/lite')}catch(e){}</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#17181a">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000 drums</title>
<style>
*{box-sizing:border-box;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
/* A graphite drum machine: amber number windows, rubber step keys that light up in their track's colour. The beat runs in the panel, not in this page. */
body{margin:0;height:100vh;overflow:hidden;background:#0d0d0e;color:#c9ccd1;font:700 10px/1 "Helvetica Neue Condensed","Arial Narrow","Roboto Condensed",Arial,sans-serif;letter-spacing:.4px;touch-action:none;overscroll-behavior:none}
#rig{position:fixed;left:0;top:0;transform-origin:0 0;display:flex;flex-direction:column;gap:6px;padding:0 max(10px,env(safe-area-inset-right)) max(8px,env(safe-area-inset-bottom)) max(10px,env(safe-area-inset-left));
 background:radial-gradient(120% 90% at 50% 0,#2a2c30,#1b1c1f 70%)}
#rig.rot{transform:rotate(90deg) translateY(-100%)}
button{font:inherit;color:inherit;letter-spacing:inherit;border:0;background:none;padding:0;cursor:pointer;touch-action:none}
:focus-visible{outline:2px solid #ffb547;outline-offset:1px}[hidden]{display:none!important}
/* the strip with the name */
#top{flex:none;height:28px;display:flex;align-items:center;gap:8px;margin:0 -60px;padding:0 70px;background:#0f1011;box-shadow:0 1px 0 #ffffff14;white-space:nowrap}
#top b{font-size:13px;letter-spacing:1.6px;background:linear-gradient(90deg,#ff5f45,#ffb547,#ffe25a,#6fe08a,#4cc3ff,#b27cff);-webkit-background-clip:text;background-clip:text;color:#0000}
#top i{font:italic 700 13px Georgia,"Times New Roman",serif;color:#e6e8eb;margin-right:auto}
#top a,#top>button{color:#e4e6e8;background:#222427;text-decoration:none;font-size:9px;letter-spacing:1px;border:1px solid #5d6064;padding:0 10px;height:22px;display:flex;align-items:center;border-radius:2px}
#rsb{margin:0}
/* the deck: PLAY, number windows, patterns */
#deck{flex:none;height:56px;display:flex;gap:8px;align-items:stretch}
.key{display:flex;align-items:center;justify-content:center;gap:6px;border-radius:5px;background:linear-gradient(#3a3c41,#2b2d31);box-shadow:inset 0 1px 0 #ffffff1f,0 2px 0 #0a0a0b,0 3px 6px #0007;color:#d9dce0;font-size:10px;letter-spacing:1px}
.key:active,.key.d{transform:translateY(1px);box-shadow:inset 0 1px 0 #ffffff12,0 1px 0 #0a0a0b}
.led{width:7px;height:7px;border-radius:50%;background:#3b1410;box-shadow:inset 0 1px 1px #0008;flex:none}.on>.led,.led.on{background:#ff4a2e;box-shadow:0 0 6px #ff4a2e,0 0 2px #ffb0a0 inset}
#play{flex:0 1 92px;min-width:54px;font-size:12px;flex-direction:column;gap:5px}#play.on{color:#fff}#play svg{width:20px;height:20px;fill:currentColor}
.win{display:flex;flex-direction:column;gap:3px;min-width:0}.win small{font-size:8px;letter-spacing:1.2px;color:#8d9197;padding-left:2px}
.lcd{flex:1;display:flex;align-items:center;gap:4px;border-radius:4px;background:#0b0906;box-shadow:inset 0 0 0 1px #000,inset 0 2px 6px #000,0 1px 0 #ffffff12;padding:0 4px;min-height:0}
.lcd b{flex:1;text-align:center;font:400 22px/1 "Consolas","Courier New",monospace;color:#ffb547;text-shadow:0 0 6px #ff9d1f88;letter-spacing:0;cursor:ns-resize;touch-action:none;white-space:nowrap}
.lcd button{width:24px;height:24px;flex:none;border-radius:3px;background:#24211c;color:#ffcf85;font:700 15px Arial,sans-serif}.lcd button:active{background:#4a3f2e}
#wt{flex:0 1 170px;min-width:112px}#ws{flex:0 1 96px;min-width:54px}#wl{flex:0 1 118px;min-width:86px}#wpc{flex:0 1 110px;min-width:80px}#wpc,.sm #wp{display:none}.sm #wpc{display:flex}
#tap{flex:0 1 44px;min-width:34px;font-size:9px}
#pats,#pages{flex:1;display:flex;gap:4px}#pats .key,#pages .key{flex:1;min-width:0;font-size:12px;flex-direction:column;gap:4px}
#wp{flex:1.6}#wg{flex:0 1 180px;min-width:0}.sm #wg{flex:0 1 110px}#pats .key.l,#pages .key.l{color:#ffcf85}
#acc{flex:0 1 64px;min-width:46px;flex-direction:column;gap:5px}#more{flex:0 0 36px;font-size:18px}
.xs .lcd b{font-size:17px}.xs .lcd button{width:20px}.xs #deck{gap:5px}.xs .hd{width:96px}.xs .hd em{display:none}.xs .ln{width:32px;font-size:13px}.xs .mu{width:28px}.xs .tr{gap:4px}.xs .st{gap:3px}.xs #play{font-size:10px}
/* the tracks */
#grid{flex:1;min-height:0;display:flex;flex-direction:column;gap:4px}
.tr{flex:1;min-height:0;max-height:80px;display:flex;gap:6px;align-items:stretch}
.hd{width:132px;flex:none;display:flex;align-items:center;gap:7px;padding:0 8px;border-radius:4px;background:#232528;text-align:left;min-width:0;overflow:hidden}
.hd span{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-size:11px;color:#e8eaed}.hd em{font-style:normal;font:400 12px "Consolas","Courier New",monospace;color:#ffb547;flex:none}
.hd:active{background:#2e3135}
.mu{width:34px;flex:none;border-radius:4px;background:#232528;font-size:10px;display:flex;align-items:center;justify-content:center;flex-direction:column;gap:3px;color:#8d9197}.mu .led{width:6px;height:6px}
.tr.m .mu{color:#ffcf85}.tr.m .s.v{filter:saturate(.15) brightness(.55)}
.ln{width:40px;flex:none;border-radius:4px;background:#0b0906;box-shadow:inset 0 0 0 1px #000;font:400 15px "Consolas","Courier New",monospace;color:#ffb547;display:flex;align-items:center;justify-content:center;cursor:ns-resize;touch-action:none}
.st{flex:1;min-width:0;display:grid;grid-template-columns:repeat(16,minmax(0,1fr));gap:4px}
.s{position:relative;border-radius:4px;background:#2c2e32;box-shadow:inset 0 1px 0 #ffffff14,0 2px 0 #0c0c0d;touch-action:none;min-width:0}
.s.g{background:#36383d}
.s.b:before{content:"";position:absolute;left:50%;top:3px;width:3px;height:3px;margin-left:-1.5px;border-radius:50%;background:#ffffff38}
.s.v{box-shadow:inset 0 1px 0 #fff6,0 2px 0 #0c0c0d}   /* colour, glow and strength: steps() */
.s.v.a:after{content:"";position:absolute;inset:28% 28%;border-radius:2px;background:#fff9}
.s.x{background:#1d1e21;box-shadow:inset 0 0 0 1px #26282c;opacity:.55}
.s.p{outline:2px solid #fff;outline-offset:-2px}.s.p:not(.v){background:#5a5d63}
#say{flex:none;height:12px;font-size:10px;color:#8d9197;text-align:center;font-weight:400}#say.bad{color:#ff7a62}
/* sheets */
#veil{position:fixed;inset:0;background:#000a;display:flex;align-items:center;justify-content:center;z-index:5}
.sh{width:min(560px,94%);max-height:94%;overflow:auto;background:#212326;border-radius:8px;box-shadow:0 10px 40px #000;padding:14px;display:flex;flex-direction:column;gap:10px;touch-action:pan-y}
.sh h2{margin:0;font-size:14px;letter-spacing:1.5px;color:#e8eaed;display:flex;align-items:center;gap:10px}.sh h2 i{width:12px;height:12px;border-radius:3px}
.rw{display:flex;gap:8px;align-items:center}.rw>small{width:58px;flex:none;color:#8d9197;font-size:9px;letter-spacing:1.2px}
.rw .key{height:40px;flex:1;min-width:0}.rw input,.rw select{flex:1;min-width:0;height:40px;border-radius:4px;border:0;background:#0b0906;color:#ffb547;font:400 16px "Consolas","Courier New",monospace;padding:0 10px;box-shadow:inset 0 0 0 1px #000;-webkit-user-select:text;user-select:text}
.rw select{-webkit-appearance:none;appearance:none}
#kb{position:relative;flex:1;height:84px}#kb button{position:absolute;top:0;border-radius:0 0 4px 4px;font-size:9px;display:flex;align-items:flex-end;justify-content:center;padding-bottom:6px}
#kb .w{height:84px;background:linear-gradient(#e9e6df,#cfccc4);color:#333;box-shadow:inset 0 -3px 0 #a9a69e}#kb .k{height:52px;background:linear-gradient(#2c2d30,#121314);color:#aaa;z-index:1;box-shadow:inset 0 -3px 0 #000}
#kb .on{background:linear-gradient(#ffcf85,#ff9d1f)!important;color:#1a1000!important}
.big{font:400 22px "Consolas","Courier New",monospace;color:#ffb547;text-align:center;flex:1;white-space:nowrap}
</style>
<body><div id=rig>
<div id=top><b>S2000</b><i>Drum Machine</i><span id=rsslot></span><a href="/">&#9664; PANEL</a></div>
<div id=deck>
 <button id=play class=key aria-label="Play or stop"><svg viewBox="0 0 20 20"><path id=pi d="M5 3l12 7-12 7z"/></svg><span id=pt>PLAY</span></button>
 <div class=win id=wt><small>TEMPO</small><div class=lcd><button data-n="bpm,-1" aria-label="Slower">&minus;</button><b id=bpm tabindex=0 role=slider aria-label=Tempo>120.0</b><button data-n="bpm,1" aria-label="Faster">+</button></div></div>
 <button id=tap class=key>TAP</button>
 <div class=win id=ws><small>SWING</small><div class=lcd><b id=sw tabindex=0 role=slider aria-label=Swing>50%</b></div></div>
 <div class=win id=wl><small>STEPS (ALL)</small><div class=lcd><button data-n="len,-1" aria-label="Fewer steps">&minus;</button><b id=len tabindex=0 role=slider aria-label="Steps of every track">16</b><button data-n="len,1" aria-label="More steps">+</button></div></div>
 <div class=win id=wp><small>PATTERN</small><div id=pats></div></div>
 <div class=win id=wpc><small>PATTERN</small><div class=lcd><button data-n="pat,-1" aria-label="Pattern before">&minus;</button><b id=pat>A</b><button data-n="pat,1" aria-label="Next pattern">+</button></div></div>
 <div class=win id=wg><small>VIEW</small><div id=pages></div></div>
 <button id=acc class=key><span class=led></span>ACCENT</button>
 <button id=more class=key aria-label="More">&#8943;</button>
</div>
<div id=grid></div>
<div id=say></div>
</div>
<div id=veil hidden></div>
<script>
const $=i=>document.getElementById(i),el=(t,c,h)=>{const e=document.createElement(t);if(c)e.className=c;if(h!==undefined)e.innerHTML=h;return e};
const keep=(k,v)=>{try{return v===undefined?localStorage[k]:localStorage[k]=v}catch(e){}};
const NN=['C','C#','D','D#','E','F','F#','G','G#','A','A#','B'],nm=n=>NN[n%12]+(Math.floor(n/12)-2);      // the S2000's names: 36 = C1
const COL=['#ff5f45','#ffb547','#ffe25a','#6fe08a','#3fd3c3','#4cc3ff','#7d8cff','#b27cff','#ff6fb5','#ff8a5c','#c8e05a','#5ae0b0','#5aa8ff','#a07cff','#ff5a8a','#e0c890'];
const KIT=[['KICK',36],['SNARE',38],['CLAP',39],['CLOSED HAT',42],['OPEN HAT',46],['LOW TOM',41],['HIGH TOM',45],['CRASH',49]];
const NORMAL=12,ACCENT=15,SOFT=7,MAXL=64;
const fresh=()=>({bpm:120,sw:50,t:KIT.map(([n,no],i)=>({n,no,len:16,m:0,c:i,v:Array(16).fill(0)}))});
const demo=p=>{const s=(t,a,v=NORMAL)=>a.forEach(i=>p.t[t].v[i]=v);s(0,[0,4,8,12],ACCENT);s(0,[10],SOFT);s(1,[4,12]);s(2,[12],SOFT);s(3,[0,2,4,6,8,10,12,14]);s(3,[2,6,10,14],SOFT);s(4,[14]);return p};
let S;try{S=JSON.parse(keep('drums'))}catch(e){}
if(!S||!S.p)S={p:[demo(fresh()),...Array(7).fill(0).map(fresh)],cur:0,ch:+(keep('ch')||0),view:0};
const P=()=>S.p[S.cur],save=()=>keep('drums',JSON.stringify(S));
let ws,up=0,run=0,k=-1,sent='',acc=0;

// ---- turned sideways by itself when the phone stands up
let rot=false;const pt=e=>rot?[e.clientY,innerWidth-e.clientX]:[e.clientX,e.clientY];
function size(){rot=innerHeight>innerWidth;const w=rot?innerHeight:innerWidth,h=rot?innerWidth:innerHeight;$('rig').style.width=w+'px';$('rig').style.height=h+'px';$('rig').classList.toggle('rot',rot);
 document.body.classList.toggle('sm',w<1000);document.body.classList.toggle('xs',w<760);if($('grid').children.length)draw()}
addEventListener('resize',size);size();

// ---- the line to the panel: the beat lives there
const say=(t,bad)=>{$('say').textContent=t;$('say').className=bad?'bad':''};
const line=()=>{const p=P();return 'seq '+Math.round(p.bpm*10)+' '+p.sw+' '+S.ch+' '+p.t.length+p.t.map(t=>' '+t.no+' '+t.len+' '+t.m+' '+t.v.slice(0,t.len).map(x=>x.toString(16)).join('')).join('')};
let later;function sync(){save();clearTimeout(later);later=setTimeout(()=>{const l=line();if(l!=sent&&up){sent=l;ws.send(l)}},25)}
function hear(l){const a=l.split(' ');if(l==sent)return;const p=P(),n=+a[4];let i=5;p.bpm=a[1]/10;p.sw=+a[2];S.ch=+a[3];const old=p.t;p.t=[];
 for(let j=0;j<n;j++){const no=+a[i],len=+a[i+1],m=+a[i+2],v=[...a[i+3]].map(c=>parseInt(c,16));i+=4;const o=old[j]||{n:'TRACK '+(j+1),c:j};p.t.push({n:o.n,c:o.c,no,len,m,v})}
 sent=l;save();draw()}
function go(){ws=new WebSocket('ws://'+location.hostname+':81/');ws.binaryType='arraybuffer';let got=0;
 ws.onopen=()=>{up=1;ws.send('drums');say('')};
 ws.onmessage=e=>{if(typeof e.data!='string')return;const[w,x]=e.data.split(' ');
  if(w=='seq'){got=1;hear(e.data)}
  else if(w=='run'){if(!got){got=1;sent='';sync()}run=x=='1';if(!run){k=-1;head()}lamp()}
  else if(w=='step'){k=+x;head()}
  else if(w=='seqbad')say('The panel did not take the pattern',1)};
 ws.onclose=()=>{up=0;run=0;lamp();say('Panel is gone, trying again',1);setTimeout(go,1000)}}
const midi=(a,b,c)=>{if(up)ws.send(new Uint8Array([a|S.ch,b,c]))};

// ---- the tracks
function draw(){const p=P(),g=$('grid');g.replaceChildren();const v0=S.view*16;
 p.t.forEach((t,ti)=>{const r=el('div','tr'+(t.m?' m':''));r.col=COL[t.c%16];r.ti=ti;
  const h=el('button','hd','<span></span><em></em>');h.children[0].textContent=t.n;h.children[1].textContent=nm(t.no);h.style.boxShadow='inset 3px 0 0 '+r.col;h.onclick=()=>track(ti);
  const mu=el('button','mu','<span class="led'+(t.m?' on':'')+'"></span>M');mu.onclick=()=>{t.m^=1;sync();draw()};mu.setAttribute('aria-label','Mute '+t.n);
  const ln=el('b','ln',t.len);ln.setAttribute('role','slider');ln.setAttribute('aria-label','Steps of '+t.n);drag(ln,6,d=>{setLen(t,t.len+d);ln.textContent=t.len;steps(r,t);sync()});
  const st=el('div','st');for(let i=0;i<16;i++){const s=el('div','s');s.i=v0+i;st.append(s)}r.st=st;
  r.append(h,mu,ln,st);g.append(r);steps(r,t)});
 const L=Math.max(...p.t.map(t=>t.len),1);$('len').textContent=L;$('bpm').textContent=p.bpm.toFixed(1);$('sw').textContent=p.sw+'%';
 const pg=Math.ceil(L/16);if(S.view>=pg)S.view=pg-1;
 $('pages').replaceChildren(...Array.from({length:pg},(_,i)=>{const b=el('button','key'+(i==S.view?' l':''),'<span class=led></span>'+(i*16+1)+(document.body.classList.contains('sm')?'':'-'+(i*16+16)));b.onclick=()=>{S.view=i;save();draw()};return b}));
 $('pats').replaceChildren(...S.p.map((q,i)=>{const b=el('button','key'+(i==S.cur?' l':''),'<span class="led'+(i==S.cur?' on':'')+'"></span>'+'ABCDEFGH'[i]);b.onclick=()=>{S.cur=i;sync();draw()};return b}));$('pat').textContent='ABCDEFGH'[S.cur];$('wg').hidden=pg<2;
 head()}
function steps(r,t){for(const s of r.st.children){const i=s.i,x=i>=t.len,v=x?0:t.v[i];s.className='s'+((i>>2)&1?' g':'')+(i%4==0?' b':'')+(x?' x':'')+(v?' v':'')+(v==ACCENT?' a':'');
  const l=+(v/15).toFixed(2),q=s.style;if(v){q.background=r.col;q.boxShadow='0 0 '+l*10+'px '+r.col+',inset 0 1px 0 #fff6,0 2px 0 #0c0c0d';q.opacity=.4+l*.6}else q.background=q.boxShadow=q.opacity=''}}
function head(){const p=P();for(const r of $('grid').children){const t=p.t[r.ti];const at=k<0?-1:k%t.len;for(const s of r.st.children)s.classList.toggle('p',s.i==at)}
 const L=Math.max(...p.t.map(t=>t.len));[...$('pages').children].forEach((b,i)=>b.firstChild.classList.toggle('on',k>=0&&Math.floor(k%L/16)==i))}
function setLen(t,n){n=Math.max(1,Math.min(MAXL,n));for(let i=t.len;i<n;i++)if(t.v[i]===undefined)t.v[i]=i>=16?t.v[i-16]:0;t.len=n}      // longer: steps you had come back, new bars carry the one before on
const twice=t=>{const L=t.len;setLen(t,L*2);for(let i=L;i<t.len;i++)t.v[i]=t.v[i-L]}

// ---- painting steps: touch one, drag along the row
let paint=null;
$('grid').addEventListener('pointerdown',e=>{const s=e.target;if(!s.classList.contains('s')||s.classList.contains('x'))return;e.preventDefault();
 const r=s.closest('.tr'),t=P().t[r.ti],v=t.v[s.i];let n;
 if(acc)n=!v?ACCENT:v==NORMAL?ACCENT:v==ACCENT?SOFT:NORMAL;else n=v?0:NORMAL;
 paint={id:e.pointerId,r,t,n,last:[...r.st.children].indexOf(s)};set(s);if(n&&!run)midi(0x90,t.no,n*8+7>127?127:n*8+7),setTimeout(()=>midi(0x80,t.no,0),120)});
addEventListener('pointermove',e=>{if(!paint||e.pointerId!=paint.id)return;const s=document.elementFromPoint(e.clientX,e.clientY);if(!s||s.parentNode!=paint.r.st)return;
 const a=[...paint.r.st.children],i=a.indexOf(s),j=paint.last,d=i>j?1:-1;for(let x=j+d;x!=i+d;x+=d)if(!a[x].classList.contains('x'))set(a[x]);paint.last=i});      // a fast swipe skips keys: fill them in
addEventListener('pointerup',e=>{if(paint&&e.pointerId==paint.id)paint=null});addEventListener('pointercancel',()=>paint=null);
function set(s){const{t,n,r}=paint;if(t.v[s.i]==n)return;t.v[s.i]=n;steps(r,t);sync()}

// ---- number windows: drag up and down, or the - and + keys (held = repeats)
function drag(e,px,f){let y0=null,a=0;e.addEventListener('pointerdown',x=>{x.preventDefault();e.setPointerCapture(x.pointerId);y0=pt(x)[1];a=0});
 e.addEventListener('pointermove',x=>{if(y0===null)return;const y=pt(x)[1];a+=y0-y;y0=y;const n=Math.trunc(a/px);if(n){a-=n*px;f(n)}});
 e.addEventListener('lostpointercapture',()=>y0=null);e.addEventListener('wheel',x=>{x.preventDefault();f(x.deltaY<0?1:-1)},{passive:false});
 e.addEventListener('keydown',x=>{if(x.key=='ArrowUp'||x.key=='ArrowRight'){x.preventDefault();f(1)}if(x.key=='ArrowDown'||x.key=='ArrowLeft'){x.preventDefault();f(-1)}})}
const bpm=d=>{const p=P();p.bpm=Math.max(40,Math.min(300,Math.round((p.bpm+d)*10)/10));$('bpm').textContent=p.bpm.toFixed(1);sync()};
const sw=d=>{const p=P();p.sw=Math.max(50,Math.min(75,p.sw+d));$('sw').textContent=p.sw+'%';sync()};
const lenAll=d=>{const p=P(),L=Math.max(...p.t.map(t=>t.len))+d;p.t.forEach(t=>setLen(t,L));sync();draw()};
drag($('bpm'),3,d=>bpm(d*.5));drag($('sw'),5,sw);drag($('len'),8,lenAll);
const pat=d=>{S.cur=(S.cur+d+8)%8;sync();draw()};
document.querySelectorAll('[data-n]').forEach(b=>{const[w,d]=b.dataset.n.split(','),f=()=>w=='bpm'?bpm(+d):w=='pat'?pat(+d):lenAll(+d);let r;
 b.addEventListener('pointerdown',e=>{e.preventDefault();f();r=setTimeout(function again(){f();r=setTimeout(again,w=='bpm'?60:140)},400)});
 for(const x of['pointerup','pointerleave','pointercancel'])b.addEventListener(x,()=>clearTimeout(r))});
let taps=[];$('tap').addEventListener('pointerdown',e=>{e.preventDefault();const n=performance.now();taps=taps.filter(t=>n-t<2500);taps.push(n);
 if(taps.length>1){const b=60000*(taps.length-1)/(n-taps[0]);P().bpm=Math.max(40,Math.min(300,Math.round(b*10)/10));$('bpm').textContent=P().bpm.toFixed(1);sync()}});
// ---- PLAY / STOP, ACCENT
function lamp(){$('play').classList.toggle('on',!!run);$('pt').textContent=run?'STOP':'PLAY';$('pi').setAttribute('d',run?'M4 4h12v12H4z':'M5 3l12 7-12 7z')}
$('play').onclick=()=>{if(!up)return say('The panel is not there',1);sync();setTimeout(()=>ws.send(run?'stop':'play'),40)};
$('acc').onclick=()=>{acc^=1;$('acc').classList.toggle('on',!!acc)};
addEventListener('keydown',e=>{if(e.target.tagName=='INPUT')return;if(e.key==' '){e.preventDefault();$('play').click()}});

// ---- the sheets: one track, and the rest
function sheet(...kids){const v=$('veil'),s=el('div','sh');s.append(...kids);v.replaceChildren(s);v.hidden=0;v.onclick=e=>{if(e.target==v)shut()};return s}
const shut=()=>{$('veil').hidden=1;draw()};
const rw=(label,...kids)=>{const r=el('div','rw');r.append(el('small','',label),...kids);return r},key=(t,f)=>{const b=el('button','key',t);b.onclick=f;return b};
function track(ti){const p=P(),t=p.t[ti],h=el('h2','','<i></i>');h.firstChild.style.background=COL[t.c%16];h.append(t.n);
 const name=el('input');name.value=t.n;name.maxLength=12;name.oninput=()=>{t.n=name.value.toUpperCase()||'TRACK';h.lastChild.textContent=t.n;save()};
 const big=el('div','big'),kb=el('div');kb.id='kb';let oct=Math.floor(t.no/12);
 const show=()=>{big.textContent=nm(t.no)+'  ('+t.no+')';kb.replaceChildren();const W=[0,2,4,5,7,9,11],B={1:0,3:1,6:3,8:4,10:5};
  for(let i=0;i<12;i++){const w=W.indexOf(i),b=el('button',w>=0?'w':'k',NN[i]+(i==0?(oct-2):''));const no=oct*12+i;
   b.style.left=w>=0?(w*100/7)+'%':((B[i]+1)*100/7-4.2)+'%';b.style.width=w>=0?'calc('+(100/7)+'% - 2px)':'8.4%';if(no==t.no)b.classList.add('on');
   b.onclick=()=>{if(no>127)return;t.no=no;show();sync();midi(0x90,no,100);setTimeout(()=>midi(0x80,no,0),150)};kb.append(b)}};
 const ln=el('div','big');const sl=()=>ln.textContent=t.len+' steps';
 sheet(h,rw('NAME',name),rw('NOTE',big,key('OCT &minus;',()=>{if(oct>0){oct--;show()}}),key('OCT +',()=>{if(oct<10){oct++;show()}}),key('&#9654; TEST',()=>{midi(0x90,t.no,110);setTimeout(()=>midi(0x80,t.no,0),150)})),rw('',kb),
  rw('STEPS',key('&minus;',()=>{setLen(t,t.len-1);sl();sync()}),ln,key('+',()=>{setLen(t,t.len+1);sl();sync()}),key('&times; 2',()=>{twice(t);sl();sync()})),
  rw('SHIFT',key('&#9664; EARLIER',()=>{const v=t.v.slice(0,t.len);v.push(v.shift());t.v.splice(0,t.len,...v);sync()}),key('LATER &#9654;',()=>{const v=t.v.slice(0,t.len);v.unshift(v.pop());t.v.splice(0,t.len,...v);sync()})),
  rw('FILL',...[1,2,4,8].map(n=>key('EVERY '+n,()=>{for(let i=0;i<t.len;i++)t.v[i]=i%n?t.v[i]:(t.v[i]||NORMAL);sync()})),key('CLEAR',()=>{t.v.fill(0);sync()})),
  rw('',key('REMOVE TRACK',()=>{if(p.t.length>1){p.t.splice(ti,1);sync();shut()}}),key('DONE',shut)));show();sl()}
// ---- BEATS (Looney Tuney): TR-style starting points. A beat sets the steps, tempo and swing of this pattern; the tracks keep their sounds.
// One line per track of KIT (kick, snare, clap, closed hat, open hat, low tom, high tom, crash): X = accent, x = normal, o = soft, . = rest
const BEATS={HOUSE:[124,54,'X...X...X...X...','','....x.......x...','o...o...o...o...','..x...x...x...x.'],
 TECHNO:[132,50,'X...X...X...X...','','....x.......x...','xoxoxoxoxoxoxoxo','..x...x...x...x.','','','x...............'],
 ELECTRO:[118,52,'X......x..X.....','....X.......X...','....x.......x...','x.x.x.x.x.x.x.x.','','..........o..o..','.............o..'],
 'HIP HOP':[90,62,'X......xX.x.....','....X.......X...','','x.x.x.x.x.x.x.x.','..............o.'],
 BREAKS:[132,54,'X.x.......xx......xX......x.....','....X..o.o..X..o.o..X..o.o..X...','','x.x.x.x.x.x.x.x.','..............x...............x.','','','x...............................'],
 DNB:[174,50,'X.........X.....X.........x..x..','....X.......X.......X..o....X..o','','x.o.x.o.x.o.x.o.','..............x...............x.','','','x...............................'],
 GABBA:[190,50,'X...X...X...X...','','....o.......o...','..x...x...x...x.','','','','x...............']};
let before=null;                                         // the pattern as it was before the last beat, for UNDO BEAT
function beat(name){const[b,sw,...r]=BEATS[name],p=P(),L=r.reduce((m,s)=>Math.max(m,s.length),16);before={i:S.cur,p:JSON.parse(JSON.stringify(p))};
 KIT.forEach(([n,no],i)=>{if(!p.t[i])p.t.push({n,no,len:L,m:0,c:i,v:[]})});
 p.t.forEach((t,i)=>{const s=r[i]||'';t.len=L;t.m=0;t.v=Array.from({length:L},(_,j)=>s?{X:ACCENT,x:NORMAL,o:SOFT}[s[j%s.length]]||0:0)});      // a 16-step line repeats in a 32-step beat
 p.bpm=b;p.sw=sw;S.view=0;sync();say(name+' in pattern '+'ABCDEFGH'[S.cur]+', '+b+' BPM. Yours is back with \u22ef then UNDO BEAT.')}
let names=null;
async function programs(sel){sel.replaceChildren(new Option('Asking the S2000...',''));sel.disabled=1;
 try{const AK='0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.',hex=a=>a.map(b=>b.toString(16).padStart(2,0)).join('');
  const r=await fetch('/sx',{method:'POST',headers:{'Content-Type':'text/plain'},body:hex([0xF0,0x47,0,2,0x48,0xF7])});const x=await r.text();if(!r.ok)throw Error(x);
  const m=(x.match(/f0.*?f7/i)||[''])[0].match(/../g).map(b=>parseInt(b,16)),n=m[5]|m[6]<<7;names=[];for(let i=0;i<n;i++)names.push(m.slice(7+12*i,19+12*i).map(c=>AK[c]||' ').join('').trim());
  const q=names.map((_,i)=>[0xF0,0x47,0,0x27,0x48,i&127,i>>7,0,15,0,1,0,0xF7]);const r2=await fetch('/sx',{method:'POST',headers:{'Content-Type':'text/plain'},body:q.map(hex).join('')});const y=await r2.text();
  const no=(y.match(/f0.*?f7/gi)||[]).map(z=>{const b=z.match(/../g).map(c=>parseInt(c,16));return b[12]|b[13]<<4});
  sel.replaceChildren(new Option('Pick a program',''),...names.map((s,i)=>new Option(s+(no[i]!==undefined?'  (PC '+(no[i]+1)+')':''),no[i]!==undefined?no[i]:'')));sel.disabled=0}
 catch(e){sel.replaceChildren(new Option('No answer from the S2000',''))}}
$('more').onclick=()=>{const p=P(),ch=el('select');for(let i=0;i<16;i++)ch.add(new Option('MIDI '+(i+1),i));ch.value=S.ch;ch.onchange=()=>{S.ch=+ch.value;sync()};
 const pr=el('select');pr.onchange=()=>{if(pr.value!=='')midi(0xC0,+pr.value,0)};programs(pr);
 sheet(el('h2','','PATTERN '+'ABCDEFGH'[S.cur]),rw('S2000',ch,pr),
  rw('TRACKS',key('+ ADD TRACK',()=>{if(p.t.length<16){const L=Math.max(...p.t.map(t=>t.len));p.t.push({n:'TRACK '+(p.t.length+1),no:37+p.t.length,len:L,m:0,c:p.t.length,v:Array(L).fill(0)});sync();shut()}}),key('UNMUTE ALL',()=>{p.t.forEach(t=>t.m=0);sync();shut()})),
  rw('BEATS',...Object.keys(BEATS).slice(0,4).map(n=>key(n,()=>{beat(n);shut()}))),
  rw('',...Object.keys(BEATS).slice(4).map(n=>key(n,()=>{beat(n);shut()})),key('UNDO BEAT',()=>{if(!before)return say('No beat to undo');S.p[before.i]=before.p;S.cur=before.i;before=null;sync();shut();say('Your pattern is back')})),
  rw('COPY TO',...'ABCDEFGH'.split('').map((c,i)=>key(c,()=>{if(i!=S.cur){S.p[i]=JSON.parse(JSON.stringify(p));save();say('Copied to '+c)}}))),
  rw('',key('CLEAR STEPS',()=>{p.t.forEach(t=>t.v.fill(0));sync();shut()}),key('NEW KIT',()=>{S.p[S.cur]=fresh();sync();shut()}),key('DONE',shut)))};
draw();lamp();go();
</script><script src=/rs.js></script></html>
)PDRUM";
