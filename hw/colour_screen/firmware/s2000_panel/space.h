// The page /space: you in the middle of a circle, animals around you. Drag them; each call is a note on the S2000, and right
// before it the panel sends CC 10 (pan) on that channel: the stock S2000 sets a voice's left/right at its note-on (emulator,
// 2026-12-21), so every short call lands where its animal is. Distance = velocity. Held notes DO follow live pan, bend and CC 7 (hw 12-21): the moving things use that.
// REC + drag = that animal walks the same way again and again; four scenes are kept on the phone. Timing runs on the phone.
// When the page goes, whichever way, the panel ends its notes and puts pan, volume, bend and the filter back (midi.h, gone()).
#pragma once
static const char SPACE[] PROGMEM = R"HTML(<!doctype html><html lang=en><meta charset=utf-8><script>try{if(!/full/.test(location.search)&&!(window.CSS&&CSS.supports&&CSS.supports('display','grid')&&window.Promise&&window.fetch))location.replace('/lite')}catch(e){}</script>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#101418"><title>S2000 space</title>
<style>*{box-sizing:border-box;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
body{margin:0 auto;padding:12px 12px 60px;background:#101418;color:#e8eef2;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:560px}
header{display:flex;align-items:center;justify-content:space-between;margin-bottom:8px}#rsb{margin:0 14px 0 auto}h1{font-size:20px;margin:0}a{color:#8fd3b6;padding:10px 0}
button,select{font:inherit;color:inherit;border:0;border-radius:7px;background:#243038;padding:10px 6px;min-height:46px}button.l{background:#2f9e74;color:#fff}button.rec.l{background:#d94b3d}
button:focus-visible,select:focus-visible{outline:2px solid #fff;outline-offset:2px}
.row{display:grid;gap:6px;margin-bottom:8px}.r5{grid-template-columns:repeat(5,1fr)}.r4{grid-template-columns:repeat(4,1fr)}.r3{grid-template-columns:repeat(3,1fr)}.r2{grid-template-columns:1fr 1fr}.r6{grid-template-columns:repeat(6,1fr)}@media(max-width:350px){.r5,.r6{grid-template-columns:repeat(3,1fr)}}
#sp{display:block;width:100%;aspect-ratio:1;border-radius:50%;touch-action:none;background:radial-gradient(circle,#1b2a24 0,#121c19 60%,#0c1210 100%);margin:4px 0 10px}
.zoo button{font-size:24px;padding:4px}.places button{font-size:11px;padding:4px 2px;letter-spacing:.3px}.zoo button small{display:block;font-size:10px;letter-spacing:.5px}
#ed{background:#18222a;border-radius:9px;padding:10px;margin-bottom:8px}#ed[hidden]{display:none}#ed h2{font-size:15px;margin:0 0 6px}
.f{display:grid;grid-template-columns:86px 1fr 40px;gap:8px;align-items:center;min-height:40px}.f output{text-align:right}input[type=range]{width:100%;accent-color:#2f9e74}
#say{color:#9fb3bf;min-height:22px;margin:4px 0 8px}#say.bad{color:#ff9b8a}small{color:#9fb3bf;font-weight:500}
</style>
<header><h1>SPACE</h1><span id=rsslot></span><a href="/">Back to the pads</a></header>
<p id=say role=status>Pick an animal, then tap the circle to put it there.</p>
<div class="row r5 zoo" role=group aria-label="Animals"><button data-a=cricket>&#x1F997;<small>CRICKET</small></button><button data-a=frog>&#x1F438;<small>FROG</small></button><button data-a=owl>&#x1F989;<small>OWL</small></button><button data-a=bird>&#x1F426;<small>BIRD</small></button><button data-a=drip>&#x1F4A7;<small>DRIP</small></button></div>
<div class="row r6 zoo" role=group aria-label="Things that move"><button data-a=car>&#x1F697;<small>CAR</small></button><button data-a=train>&#x1F682;<small>TRAIN</small></button><button data-a=plane>&#x2708;&#xFE0F;<small>PLANE</small></button><button data-a=dragon>&#x1F409;<small>DRAGON</small></button><button data-a=whale>&#x1F40B;<small>WHALE</small></button><button data-a=saw>&#x1FA9A;<small>CHAINSAW</small></button></div>
<canvas id=sp width=600 height=600 aria-label="You in the middle, the animals around you. Up is in front of you."></canvas>
<h2 style="font-size:15px;margin:6px 0">WHERE YOU ARE</h2>
<div class="row r5 places" id=pl role=group aria-label=Places></div>
<div class=f><span>Room size</span><input type=range id=rs min=0 max=100 aria-label="Room size"><output id=rso></output></div>
<div class=f><span>Damping</span><input type=range id=rd min=0 max=100 aria-label=Damping><output id=rdo></output></div>
<div class="row r3"><button id=go>PLAY</button><button id=rec class=rec aria-pressed=false>REC PATH</button><button id=hush>ALL QUIET</button></div>
<div id=ed hidden><h2 id=en></h2>
 <div class=f><span>Channel</span><select id=ech aria-label=Channel></select><span></span></div>
 <div class=f><span>Pitch</span><input type=range id=ep min=-24 max=24 aria-label=Pitch><output id=epo></output></div>
 <div class=f><span>Loud</span><input type=range id=ev min=10 max=127 aria-label=Loudness><output id=evo></output></div>
 <div class=f><span id=ebl>Busy</span><input type=range id=eb min=10 max=300 aria-label="How often it calls, or how fast it goes"><output id=ebo></output></div>
 <div class=f id=mrow><span>Sound</span><select id=mpg aria-label="Its sound on the S2000"></select><span></span></div>
 <div class="row r4" style="margin:6px 0 0"><button id=ew aria-pressed=false>WANDER</button><button id=ef aria-pressed=false>FLY BY</button><button id=ec>STOP PATH</button><button id=ex>REMOVE</button></div></div>
<div class="row r4" role=group aria-label=Scenes><button data-s=0>SCENE 1</button><button data-s=1>SCENE 2</button><button data-s=2>SCENE 3</button><button data-s=3>SCENE 4</button></div>
<div class="row r2"><button id=sv>SAVE TO SCENE</button><button id=help>HOW</button></div>
<h2 style="font-size:15px;margin:10px 0 6px">SOUNDS ON THE S2000</h2>
<div class=f><span>Animals</span><select id=apg aria-label="The animals' sound"><option>Asking the S2000...</option></select><span></span></div>
<div class="row r2"><button id=setup>SET UP SOUNDS</button><button id=give>GIVE MY SOUNDS BACK</button></div>
<p><small>The animals share one sound (RS SINE: crickets, birds, drips). Each thing that moves gets its own channel and sound (car RS SAW, dragon WILD GROWL...): SET UP SOUNDS puts them together on the S2000 as program 100, GIVE MY SOUNDS BACK undoes it (a power-off does too). Moving things glide left and right, get quieter far away and bend as they pass (Doppler). Up is in front of you;
behind you is only quieter, stereo can't do more (headphones help). It plays while this page is open and the phone is awake.<br>
A place sets the S2000's effect for everything it plays, and stays after you leave. Damping darkens the animals' channels. STOP, ALL QUIET and leaving this page put filter, left / right, volume and bend back.</small></p>
<script>
const $=i=>document.getElementById(i),all=s=>[...document.querySelectorAll(s)],R=Math.random,keep=(k,v)=>{try{if(v===undefined)return localStorage[k];localStorage[k]=v}catch(e){}};
// ---- the panel's socket: MIDI bytes as they are
let ws,up=0;(function go(){try{ws=new WebSocket('ws://'+location.hostname+':81/');ws.binaryType='arraybuffer';ws.onopen=()=>{up=1;if(playing){dampNow();plays()}else say('Connected. Press PLAY.')};
 ws.onclose=()=>{up=0;A.forEach(a=>{a.on=0});say('Not connected to the panel. Trying again.',1);setTimeout(go,1500)}}catch(e){}})();     // the panel ended the held notes: what moves starts again
document.addEventListener('freeze',()=>ws&&ws.close());      // a phone locked for long stops the page but goes on answering the panel: hang up, so the panel puts everything back. Awake again: go() connects
const tx=(a,b,c)=>{if(ws&&ws.readyState==1)ws.send(new Uint8Array([a,b,c]))};
function say(t,bad){$('say').textContent=t;$('say').classList.toggle('bad',!!bad)}
// Moving things hold their notes: the stock S2000 glides a held voice to the live CC 10 pan and follows bend + CC 7 (hw 2026-12-21)
// ---- animals: a call = notes [ms from now, note, velocity 0-1, length ms]; every = ms between calls (with Busy 100)
const KIND={
 cricket:{e:'\u{1F997}',note:100,vel:.7,every:1100,call:()=>{const n=3+(R()*3|0),o=[];for(let i=0;i<n;i++)o.push([i*55,0,1-i*.08,28]);return o}},
 frog:{e:'\u{1F438}',note:45,vel:.9,every:2600,call:()=>{const o=[];for(let i=0;i<4;i++)o.push([i*42,0,.9,22]);if(R()<.5)for(let i=0;i<3;i++)o.push([380+i*42,-2,.8,22]);return o}},
 owl:{e:'\u{1F989}',note:67,vel:.8,every:7000,call:()=>[[0,0,.9,420],[900,-1,.7,170],[1150,-1,.75,260]]},
 bird:{e:'\u{1F426}',note:91,vel:.75,every:3400,call:()=>{const sc=[0,2,4,7,9,12,14],n=3+(R()*6|0),o=[];let t=0;for(let i=0;i<n;i++){const d=45+R()*50;o.push([t,sc[R()*sc.length|0],.7+R()*.3,d*.8]);t+=d}if(R()<.3)for(let i=0;i<6;i++)o.push([t+i*35,12+(i&1)*2,.7,28]);return o}},
 drip:{e:'\u{1F4A7}',note:86,vel:.75,every:1500,call:()=>[[0,(R()*12|0)-6,.6+R()*.4,40]]},
 car:{e:'\u{1F697}',m:1,notes:[36,43],vel:.85,hint:'RS SAW',dur:4},train:{e:'\u{1F682}',m:1,notes:[31,38,43],vel:.9,hint:'RS SQUARE',dur:9,horn:[67,71]},
 plane:{e:'\u2708\uFE0F',m:1,notes:[40,47,52,59],vel:.8,hint:'RS SUPERSAW',dur:10},dragon:{e:'\u{1F409}',m:1,notes:[36],vel:1,hint:'WILD GROWL',dur:5,roar:[31,34]},
 whale:{e:'\u{1F40B}',m:1,notes:[52],vel:.8,hint:'RS SINE',dur:0,song:[48,52,55,57,59,62,64]},saw:{e:'\u{1FA9A}',m:1,notes:[50],vel:.9,hint:'RS SAW',dur:0,revs:1}};
const SCALE=60,SOUND=343;                                             // the circle's edge is 60 m away; speed of sound
let A=JSON.parse(keep('space')||'[]');A.forEach(a=>{a.t0=a.next=a.on=0});let sel=-1,pick=null,playing=0,on=0,drag=null;
const save=()=>keep('space',JSON.stringify(A.map(a=>({...a,next:0}))));
const cv=$('sp'),g=cv.getContext('2d'),W=600,C=300,RAD=280;
const xy=e=>{const r=cv.getBoundingClientRect();return[((e.clientX-r.left)/r.width*W-C)/RAD,((e.clientY-r.top)/r.height*W-C)/RAD]};
const clamp=(x,y)=>{const d=Math.hypot(x,y);return d>1?[x/d,y/d]:[x,y]};
// where it is now: its path, if it has one, else where it stands
function at(a,t){if(!a.path||a.path.length<2)return[a.x,a.y];const L=a.path[a.path.length-1][0],u=((t-a.t0)%L+L)%L;let i=1;while(i<a.path.length-1&&a.path[i][0]<u)i++;
 const p=a.path[i-1],q=a.path[i],k=q[0]>p[0]?(u-p[0])/(q[0]-p[0]):0;return[p[1]+(q[1]-p[1])*k,p[2]+(q[2]-p[2])*k]}
// ---- sound: pan right before each note on that channel; distance -> velocity; behind -> a bit quieter
let voices=0;
function play(a){const k=KIND[a.k],ch=a.ch&15;for(const[t,n,v,len]of k.call())setTimeout(()=>{if(!playing||!A.includes(a)||voices>24)return;
 const[x,y]=at(a,performance.now()),d=Math.min(1,Math.hypot(x,y)),pan=Math.max(0,Math.min(127,Math.round(64+63*x))),
  vel=Math.max(1,Math.min(127,Math.round(a.v*v*k.vel*(1-.5*d)*(y>0?1-.2*y:1)))),note=Math.max(0,Math.min(127,k.note+n+a.p+pitch));
 tx(0xB0|ch,10,pan);tx(0x90|ch,note,vel);voices++;a.lit=performance.now();setTimeout(()=>{tx(0x80|ch,note,0);voices--},len)},t)}
// a fly-by: through the point you tapped, at a random angle, from 1.6 out to 1.6 out, then a pause off stage
function flyPath(a){const k=KIND[a.k],th=R()*Math.PI,ux=Math.cos(th),uy=Math.sin(th),pu=a.x*ux+a.y*uy,q=Math.sqrt(pu*pu-(a.x*a.x+a.y*a.y)+2.56),t1=-pu-q,t2=-pu+q,
 dur=k.dur*1000*100/a.b;return[[0,a.x+t1*ux,a.y+t1*uy],[dur,a.x+t2*ux,a.y+t2*uy],[dur*1.6+1500,a.x+t2*ux,a.y+t2*uy]]}
function moverOff(a){const ch=a.ch&15;for(const n of a.held||[])tx(0x80|ch,n,0);a.held=[];a.on=0;tx(0xB0|ch,10,64);tx(0xB0|ch,7,127);tx(0xE0|ch,0,64);a.sp=a.sv=a.sb=-99}
const nt=(a,n)=>Math.max(0,Math.min(127,n+a.p+pitch));
function moverTick(a,now){const k=KIND[a.k],ch=a.ch&15,[x,y]=at(a,now),d=Math.hypot(x,y);
 if(!playing||d>1.5){if(a.on)moverOff(a);a.ld=undefined;return}
 const dt=a.lt?(now-a.lt)/1000:0,v=dt>0&&a.ld!==undefined?(d-a.ld)/dt*SCALE:0;a.ld=d;a.lt=now;
 a.dop=(a.dop||0)*.6+.4*12*Math.log2(SOUND/(SOUND+Math.max(-300,Math.min(300,v))));
 if(k.revs){if(!(now<a.nr)){a.rt=(R()*2.4-1.2);a.nr=now+250+R()*700}a.rv=(a.rv||0)*.7+.3*a.rt}
 const extra=(k.revs?a.rv:0)+(a.k=='whale'?.25*Math.sin(now/900):0);
 const pan=Math.max(0,Math.min(127,Math.round(64+63*(d>1?x/d:x)))),vol=Math.max(0,Math.round(d<=1?127*(1-.55*d)*(y>0?1-.15*y:1):127*.45*Math.max(0,1-(d-1)/.5))),
  bend=Math.max(0,Math.min(16383,8192+Math.round((a.dop+extra)/2*8191)));
 if(!a.on){tx(0xB0|ch,10,pan);tx(0xB0|ch,7,vol);tx(0xE0|ch,bend&127,bend>>7);a.sp=pan;a.sv=vol;a.sb=bend;a.held=k.notes.map(n=>nt(a,n));
  for(const n of a.held)tx(0x90|ch,n,Math.max(1,Math.min(127,Math.round(a.v*k.vel))));a.on=1;a.lit=now;
  if(k.horn){const h=k.horn.map(n=>nt(a,n));setTimeout(()=>{if(!a.on)return;h.forEach(n=>tx(0x90|ch,n,110));setTimeout(()=>h.forEach(n=>tx(0x80|ch,n,0)),900)},300+R()*800)}
  a.nr2=now+800+R()*1500;return}
 if(Math.abs(pan-a.sp)>=1){tx(0xB0|ch,10,pan);a.sp=pan}if(Math.abs(vol-a.sv)>=2){tx(0xB0|ch,7,vol);a.sv=vol}if(Math.abs(bend-a.sb)>=40){tx(0xE0|ch,bend&127,bend>>7);a.sb=bend}
 if(now>=a.nr2){a.nr2=now+1500+R()*2500;a.lit=now;
  if(k.roar){const n=nt(a,k.roar[R()*k.roar.length|0]);tx(0x90|ch,n,127);setTimeout(()=>tx(0x80|ch,n,0),700)}
  if(k.song){const o=a.held[0],n=nt(a,k.song[R()*k.song.length|0]);tx(0x80|ch,o,0);tx(0x90|ch,n,Math.round(a.v*k.vel));a.held=[n]}}}
let mt=0;
function tick(){const now=performance.now();if(now-mt>=50){mt=now;for(const a of A)if(KIND[a.k].m)moverTick(a,now)}
 if(playing)for(const a of A){if(KIND[a.k].m){if(a.w&&!a.path&&drag?.a!==a){a.dx=(a.dx||0)*.98+(R()-.5)*.0016;a.dy=(a.dy||0)*.98+(R()-.5)*.0016;[a.x,a.y]=clamp(a.x+a.dx,a.y+a.dy)}continue}
  if(!a.next)a.next=now+R()*KIND[a.k].every;if(now>=a.next){play(a);a.next=now+KIND[a.k].every*(.6+R()*.8)*100/a.b}
  if(a.w&&!a.path&&drag?.a!==a){a.dx=(a.dx||0)*.98+(R()-.5)*.0016;a.dy=(a.dy||0)*.98+(R()-.5)*.0016;[a.x,a.y]=clamp(a.x+a.dx,a.y+a.dy)}}
 draw(now);requestAnimationFrame(tick)}
function me(){g.save();g.translate(C,C);g.scale(1.4,1.4);g.lineWidth=2.5;g.strokeStyle='#cfeee0';g.fillStyle='#1d3b31';
 g.beginPath();g.ellipse(0,14,46,17,0,0,7);g.fill();g.stroke();                                          // shoulders
 for(const s of[-1,1]){g.fillStyle=s<0?'#5aa9e6':'#e6735a';g.beginPath();g.ellipse(s*22,0,5,9,0,0,7);g.fill();g.stroke()}   // ears: blue left, red right
 g.fillStyle='#2a4a3f';g.beginPath();g.ellipse(0,0,19,22,0,0,7);g.fill();g.stroke();                        // head
 g.beginPath();g.moveTo(-6,-20);g.lineTo(0,-30);g.lineTo(6,-20);g.stroke();                                 // nose: front
 g.font='700 13px sans-serif';g.fillStyle='#5aa9e6';g.fillText('L',-38,-6);g.fillStyle='#e6735a';g.fillText('R',38,-6);g.restore()}
function draw(now){g.clearRect(0,0,W,W);g.strokeStyle='#ffffff14';g.lineWidth=2;for(const r of[1/3,2/3,1]){g.beginPath();g.arc(C,C,RAD*r,0,7);g.stroke()}
 g.fillStyle='#ffffff30';g.font='600 18px sans-serif';g.textAlign='center';g.fillText('FRONT',C,40);g.fillText('L',22,C+6);g.fillText('R',W-22,C+6);g.fillText('BEHIND',C,W-26);
 me();
 A.forEach((a,i)=>{const[x,y]=at(a,now),px=C+x*RAD,py=C+y*RAD;if(a.path){g.strokeStyle='#8fd3b640';g.lineWidth=3;g.beginPath();a.path.forEach(([,u,v],j)=>j?g.lineTo(C+u*RAD,C+v*RAD):g.moveTo(C+u*RAD,C+v*RAD));g.stroke()}
  const glow=Math.max(0,1-(now-(a.lit||0))/250);if(glow){g.fillStyle=`rgba(143,211,182,${glow*.5})`;g.beginPath();g.arc(px,py,34+glow*10,0,7);g.fill()}
  if(i==sel){g.strokeStyle='#fff';g.lineWidth=3;g.beginPath();g.arc(px,py,30,0,7);g.stroke()}g.font='40px sans-serif';g.fillText(KIND[a.k].e,px,py+14)})
 if(drag?.rec){g.fillStyle='#d94b3d';g.beginPath();g.arc(W-30,30,12,0,7);g.fill()}}
// ---- touch: tap an animal to pick it, drag to move it (REC: the way you drag is its path), tap empty space to put the chosen kind there
cv.onpointerdown=e=>{const[x,y]=xy(e),now=performance.now();let hit=-1,best=.12;A.forEach((a,i)=>{const[u,v]=at(a,now),d=Math.hypot(u-x,v-y);if(d<best){best=d;hit=i}});
 if(hit<0){if(!pick)return say('Pick an animal above first.');if(A.length>=16)return say('16 animals is the most.',1);const[cx,cy]=clamp(x,y);
  const mv=!!KIND[pick].m,o={k:pick,ch:mv?freeCh():+(keep('sch')||0),x:cx,y:cy,p:0,v:127,b:100,w:pick=='whale'?1:0,path:null,t0:performance.now(),prog:mv?freeProg(KIND[pick].hint):undefined};
  if(mv&&o.ch<0)return say('No free MIDI channel left.',1);if(mv&&KIND[pick].dur)o.path=flyPath(o);A.push(o);sel=A.length-1;save();editor();
  if(mv)say(KIND[pick].dur?'It flies through where you tapped, again and again. SET UP SOUNDS once, then PLAY.':'It stays near where you tapped. SET UP SOUNDS once, then PLAY.');return}
 sel=hit;editor();cv.setPointerCapture(e.pointerId);const a=A[hit];const rec=on;if(!rec)a.path=null;drag={a,id:e.pointerId,rec,t0:now,pts:[[0,...at(a,now)]]}};
cv.onpointermove=e=>{if(!drag||e.pointerId!==drag.id)return;const[x,y]=clamp(...xy(e));drag.a.x=x;drag.a.y=y;if(drag.rec)drag.pts.push([performance.now()-drag.t0,x,y])};
cv.onpointerup=cv.onpointercancel=e=>{if(!drag||e.pointerId!==drag.id)return;const d=drag;drag=null;
 if(d.rec&&d.pts.length>4&&d.pts[d.pts.length-1][0]>400){d.pts.push([d.pts[d.pts.length-1][0]+300,...d.pts[0].slice(1)]);d.a.path=d.pts;d.a.t0=performance.now();say('Path kept: it walks that way again and again. REC again for another animal.')}save();editor()};
// ---- the editor of the chosen one
for(let c=0;c<16;c++)$('ech').add(new Option('MIDI '+(c+1),c));
function freeCh(){const u=new Set(A.map(a=>a.ch&15));u.add(+(keep('sch')||0));for(let c=1;c<16;c++)if(!u.has(c))return c;return -1}
function freeProg(h){const u=new Set(A.map(a=>a.prog));u.add($('apg').value);const f=(progs||[]).filter(p=>!u.has(p.name));return(f.find(p=>p.name==h)||f[0]||{}).name}
function editor(){const a=A[sel];$('ed').hidden=!a;if(!a)return;const mv=!!KIND[a.k].m;$('mrow').hidden=!mv;$('ef').hidden=!mv||!KIND[a.k].dur;$('ebl').textContent=mv?'Speed':'Busy';
 $('ef').classList.toggle('l',!!(mv&&a.path));if(mv&&progs){if(a.prog===undefined)a.prog=freeProg(KIND[a.k].hint);$('mpg').value=a.prog??''}$('en').textContent=KIND[a.k].e+' '+a.k.toUpperCase()+(a.path?' (walks its path)':'');$('ech').value=a.ch;
 [['ep','p'],['ev','v'],['eb','b']].forEach(([id,f])=>{$(id).value=a[f];$(id+'o').value=a[f]});$('ew').classList.toggle('l',!!a.w);$('ew').setAttribute('aria-pressed',!!a.w);$('ec').disabled=!a.path}
[['ep','p'],['ev','v'],['eb','b']].forEach(([id,f])=>$(id).oninput=()=>{const a=A[sel];if(!a)return;a[f]=+$(id).value;$(id+'o').value=a[f];if(f=='b'&&KIND[a.k].m&&KIND[a.k].dur&&a.path){a.path=flyPath(a);a.t0=performance.now()}if(f=='p'&&a.on)moverOff(a);save()});
$('ef').onclick=()=>{const a=A[sel];if(!a)return;if(a.path)a.path=null;else{a.path=flyPath(a);a.t0=performance.now()}save();editor()};
$('mpg').onchange=()=>{const a=A[sel];if(!a)return;a.prog=$('mpg').value;save();say('SET UP SOUNDS to hear the new sound.')};
$('ech').onchange=()=>{const a=A[sel];if(!a)return;if(a.on)moverOff(a);a.ch=+$('ech').value;if(!KIND[a.k].m)keep('sch',a.ch);save()};
$('ew').onclick=()=>{const a=A[sel];if(!a)return;a.w=a.w?0:1;save();editor()};$('ec').onclick=()=>{const a=A[sel];if(!a)return;a.path=null;save();editor()};
$('ex').onclick=()=>{if(sel<0)return;if(A[sel].on)moverOff(A[sel]);A.splice(sel,1);sel=-1;save();editor()};
all('.zoo button').forEach(b=>b.onclick=()=>{pick=b.dataset.a;all('.zoo button').forEach(x=>x.classList.toggle('l',x==b));say('Tap the circle to put a '+pick+' there. Up is in front of you.')});
// ---- places: the effect by its name (GET /fx), WET/TIME/FB/RATE = CC 103-106 (0-127), damp 0-100 = CC 74 64..14 on the animals' channels, pitch for the calls
const PL=[['FIELD','OFF',0,0,0,0,0,0],['SMALL ROOM','ROOM',55,22,0,0,10,0],['BIG ROOM','ROOM',70,75,0,0,10,0],['HALL','HALL',75,85,0,0,15,0],['CAVE','HALL',110,127,0,0,40,0],
 ['FOREST','ROOM',40,45,0,0,50,0],['CITY','SLAPBACK',55,45,35,0,10,0],['MOUNTAINS','ECHO',65,127,22,0,25,0],['VALLEY','PINGPONG',60,95,70,0,30,0],['UNDERWATER','CHORUS',95,100,0,18,85,-3]];
let place=+(keep('place')||0),size=+(keep('size')||50),damp=keep('damp')===undefined?0:+keep('damp'),fxl=null,pitch=0;
PL.forEach((q,i)=>{const b=document.createElement('button');b.textContent=q[0];b.dataset.p=i;b.onclick=()=>goPlace(i,1);$('pl').appendChild?.(b)});
async function names(){if(fxl)return fxl;const r=await fetch('/fx?n=all'),t=await r.text();if(!r.ok)throw Error(t);const b=(t.match(/../g)||[]).map(v=>parseInt(v,16)),l=[];
 for(let i=0;i<b.length;i+=36)l.push(String.fromCharCode(...b.slice(i+23,i+31)).replace(/\0/g,'').trim().toUpperCase());if(b[0]!=70||l.length!=b[2])throw Error('The S2000 is busy');return fxl=l}
const tcc=()=>Math.max(0,Math.min(127,Math.round(PL[place][3]*(.35+1.3*size/100))));
function dampNow(){const v=Math.round(64-damp*.5);for(const c of new Set(A.map(a=>a.ch&15)))tx(0xB0|c,74,v)}
async function goPlace(i,fresh){place=i;keep('place',i);const q=PL[i];pitch=q[7];if(fresh){damp=q[6];keep('damp',damp)}showPlace();
 try{const l=await names(),k=q[1]=='OFF'?0:l.indexOf(q[1]);if(k<0)return say('This S2000 has no '+q[1]+' effect.',1);
  tx(0xB0,102,Math.ceil(k*128/l.length));if(k)setTimeout(()=>{tx(0xB0,103,q[2]);tx(0xB0,104,tcc());if(q[4])tx(0xB0,105,q[4]);if(q[5])tx(0xB0,106,q[5])},700);
  if(playing)dampNow();say(q[0]+(k?': '+q[1]+' on the S2000.':': no effect.'))}catch(e){say('Could not ask the S2000 for its effects: '+e.message,1)}}
function showPlace(){all('[data-p]').forEach(b=>b.classList.toggle('l',+b.dataset.p==place));$('rs').value=size;$('rso').value=size;$('rd').value=damp;$('rdo').value=damp}
$('rs').oninput=()=>{size=+$('rs').value;$('rso').value=size;keep('size',size);clearTimeout(rsT);rsT=setTimeout(()=>{if(place)tx(0xB0,104,tcc())},60)};let rsT=0;
$('rd').oninput=()=>{damp=+$('rd').value;$('rdo').value=damp;keep('damp',damp);if(playing)dampNow()};
showPlace();pitch=PL[place][7];
// ---- play, record, quiet
function quiet(){for(const a of A)if(a.on)moverOff(a);const chs=new Set(A.map(a=>a.ch&15));for(const c of chs){tx(0xB0|c,123,0);tx(0xB0|c,10,64);tx(0xB0|c,121,0);tx(0xB0|c,7,127);tx(0xE0|c,0,64)}voices=0}
const plays=()=>A.some(a=>KIND[a.k].m)&&!keep('orig')?say('Playing. Moving things need SET UP SOUNDS first.',1):say('Playing.');
$('go').onclick=()=>{playing=!playing;$('go').textContent=playing?'STOP':'PLAY';$('go').classList.toggle('l',!!playing);if(!playing)quiet();else{A.forEach(a=>a.next=0);dampNow();if(up)plays();else say('Not connected to the panel yet.',1)}};
$('rec').onclick=()=>{on=!on;$('rec').classList.toggle('l',!!on);$('rec').setAttribute('aria-pressed',!!on);say(on?'REC: drag an animal the way it should walk, then let go.':'REC off: dragging moves an animal and stops its path.')};
$('hush').onclick=()=>{if(playing)$('go').onclick();quiet();say('All quiet.')};
// ---- scenes: four on this phone
let scene=+(keep('scene')||0);const sc=()=>all('[data-s]').forEach(b=>b.classList.toggle('l',+b.dataset.s==scene));sc();
all('[data-s]').forEach(b=>b.onclick=()=>{const s=keep('scene'+b.dataset.s);scene=+b.dataset.s;keep('scene',scene);sc();if(!s)return say('Scene '+(scene+1)+' is empty: build one, then SAVE TO SCENE.');
 quiet();const o=JSON.parse(s);A=Array.isArray(o)?o:o.A;A.forEach(a=>{a.next=a.on=0;a.t0=performance.now();named(a)});if(!Array.isArray(o)){size=o.size;damp=o.damp;keep('size',size);goPlace(o.place,0);if(playing)dampNow()}sel=-1;editor();save();say('Scene '+(scene+1)+'.')});
$('sv').onclick=()=>{keep('scene'+scene,JSON.stringify({A:A.map(a=>({...a,next:0})),place,size,damp}));say('Saved to scene '+(scene+1)+'.')};
// ---- the S2000's programs, over Akai's own SysEx (as /knobs). SET UP SOUNDS: the animals' program and one per moving thing get program number SN
// (shown as 100) and their channel, then a program change to SN plays them together (the S2000's own multi). In RAM only; the old numbers are kept here.
const AK='0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.',two=v=>[v&127,v>>7],nibs=b=>b.flatMap(v=>[v&15,v>>4]);
const toHex=b=>b.map(x=>x.toString(16).padStart(2,0)).join(''),fromHex=s=>(s.match(/../g)||[]).map(x=>parseInt(x,16));
const msg=(ch,op,...a)=>[0xF0,0x47,ch,op,0x48,...a,0xF7],split=b=>{const r=[];let m=null;for(const x of b){if(x==0xF0)m=[];if(m)m.push(x);if(x==0xF7&&m){r.push(m);m=null}}return r};
const part=(ch,op,item,kg,at,n)=>msg(ch,op,...two(item),kg,...two(at),...two(n)),put=(ch,op,item,kg,at,b)=>msg(ch,op,...two(item),kg,...two(at),...two(b.length),...nibs(b));
const piece=(m,n)=>{const d=m.slice(12,-1);if(d.length!=2*n)throw Error('The answer was cut short');return Array.from({length:n},(_,i)=>d[2*i]|d[2*i+1]<<4)};
const pnames=m=>Array.from({length:m[5]|m[6]<<7},(_,k)=>m.slice(7+12*k,19+12*k).map(c=>AK[c]||' ').join('').trim());
let line=Promise.resolve();
const ask=ms=>line=line.catch(()=>0).then(async()=>{const r=[];for(let i=0;i<ms.length;i+=24){const p=ms.slice(i,i+24);
 const c=new AbortController(),t=setTimeout(()=>c.abort(),15000);let a,x;try{a=await fetch('/sx',{method:'POST',headers:{'Content-Type':'text/plain'},body:toHex(p.flat()),signal:c.signal});x=await a.text()}catch(e){throw Error('The panel is gone')}finally{clearTimeout(t)}
 if(!a.ok)throw Error(x);const s=split(fromHex(x));if(s.length!=p.length)throw Error('An answer is missing');r.push(...s)}
 for(const m of r)if(m[3]==0x16&&m[5])throw Error('The S2000 said no. Reload the page.');return r});
const nib=(v,n)=>Array.from({length:n},(_,k)=>v>>4*(n-1-k)&15),peekMsg=(seg,at,n)=>[0xF0,0x7D,0x53,4,...nib(seg,4),...nib(at,4),...nib(n,2),0xF7];
async function selected(){const[m]=await ask([peekMsg(0,0x758A,1)]);if(m[1]!=0x7D||m[3]!=0x44)throw Error('A wrong answer');const d=m.slice(4,-1);return d[8]<<4|d[9]}   // [758A] = the selected program (Rosetta lab peek)
// A sound is known by its name here, never by its place in the S2000's list: every load sorts that list again, a deleted program or a power-off makes it shorter.
const SN=99;let progs=null;
const named=a=>{if(progs&&typeof a.prog=='number')a.prog=(progs[a.prog]||{}).name};                                  // an older version of this page kept the place
async function list(){const[m]=await ask([msg(0,2)]),nm=pnames(m);if(!nm.length)throw Error('No programs in memory yet. Load a sound first.');
 const r=await ask(nm.map((_,i)=>part(0,0x27,i,0,0x0F,2)));progs=nm.map((n,i)=>{const p=piece(r[i],2);return{name:n,no:p[0],ch:p[1]}});A.forEach(named);
 const opts=()=>progs.map(p=>new Option(p.name,p.name));$('apg').replaceChildren(...opts());$('mpg').replaceChildren(...opts());
 const k=keep('apg'),by=n=>progs.find(p=>p.name==n);$('apg').value=(by(k)||progs[k]||by('RS SINE')||progs[0]).name;editor()}
async function loadProgs(){try{await list()}
 catch(e){$('apg').replaceChildren(new Option('No answer: '+e.message));setTimeout(loadProgs,4000)}}
$('apg').onchange=()=>keep('apg',$('apg').value);
// What SET UP SOUNDS changed: [name, its own number, its own channel] each. It is still set up if a program of that name has number SN.
const ours=n=>progs.findIndex(p=>p.name==n&&p.no==SN),spot=n=>{const i=ours(n);return i<0?progs.findIndex(p=>p.name==n):i};
const kept=()=>{const o=JSON.parse(keep('orig')||'[]');return Array.isArray(o)?o:Object.keys(o).filter(i=>progs[i]&&progs[i].no==SN).map(i=>[progs[i].name,...o[i]])};      // {place: ..}: from an older version of this page
$('setup').onclick=async()=>{if(!progs)return say('Still asking the S2000 for its programs.',1);say('Asking the S2000...');
 try{await list();const plan=[[$('apg').value,+(keep('sch')||0)]];
  for(const a of A)if(KIND[a.k].m){if(spot(a.prog)<0)return say((a.prog?a.prog+" isn't in the S2000 any more. ":'')+'Pick a sound for the '+a.k+'.',1);plan.push([a.prog,a.ch&15])}
  const seen=new Set();for(const[n]of plan){if(seen.has(n))return say(n+' is used twice: each moving thing needs its own sound.',1);seen.add(n)}
  const set=kept().filter(o=>ours(o[0])>=0),back=set.filter(o=>!seen.has(o[0])),                                   // set up before this; not in the plan any more: back to its own
   orig=plan.map(([n])=>{const p=progs[spot(n)];return set.find(o=>o[0]==n)||[n,p.no,p.ch]});
  if(!set.length||keep('orignum')===undefined){let n=SN;try{n=await selected()}catch(e){}keep('orignum',n==SN?orig[0][1]:n)}
  keep('orig',JSON.stringify([...orig,...back]));
  await ask([...plan.map(([n,c])=>put(0,0x28,spot(n),0,0x0F,[SN,c])),...back.map(([n,no,c])=>put(0,0x28,ours(n),0,0x0F,[no,c]))]);
  keep('orig',JSON.stringify(orig));tx(0xC0,SN,0);say('Set up: '+[...seen].join(', ')+' play together (program 100).')}
 catch(e){say('Could not set up: '+e.message,1)}};
$('give').onclick=async()=>{if($('go').textContent=='STOP')$('go').onclick();quiet();if(!keep('orig'))return say('Nothing to give back.');say('Asking the S2000...');
 try{await list();const o=kept(),mine=o.filter(x=>ours(x[0])>=0),gone=o.filter(x=>spot(x[0])<0).map(x=>x[0]);      // neither of the two: back by itself, after a power-off
  if(mine.length){await ask(mine.map(([n,no,c])=>put(0,0x28,ours(n),0,0x0F,[no,c])));const n=+keep('orignum');tx(0xC0,isNaN(n)?0:n,0)}
  try{localStorage.removeItem('orig');localStorage.removeItem('orignum')}catch(e){}
  say(gone.length?(mine.length?'Given back. ':'')+'Not in the S2000 any more: '+gone.join(', ')+'.':'Your sounds are back as they were.',gone.length)}
 catch(e){say('Could not give them back: '+e.message,1)}};
loadProgs();
$('help').onclick=()=>say('Tap a kind, tap the circle. Drag to move. REC + drag = it walks that path. Moving things: SET UP SOUNDS once. PLAY starts them all.');
editor();requestAnimationFrame(tick);
</script><script src=/rs.js></script></html>)HTML";
