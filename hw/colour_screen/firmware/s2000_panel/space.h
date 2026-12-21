// The page /space: you in the middle of a circle, animals around you. Drag them; each call is a note on the S2000, and right
// before it the panel sends CC 10 (pan) on that channel: the stock S2000 sets a voice's left/right at its note-on (emulator,
// 2026-12-21), so every short call lands where its animal is. Distance = velocity. A held note does not move (the stock OS).
// REC + drag = that animal walks the same way again and again; four scenes are kept on the phone. Timing runs on the phone.
#pragma once
static const char SPACE[] PROGMEM = R"HTML(<!doctype html><html lang=en><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#101418"><title>S2000 space</title>
<style>*{box-sizing:border-box;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
body{margin:0 auto;padding:12px 12px 60px;background:#101418;color:#e8eef2;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:560px}
header{display:flex;align-items:center;justify-content:space-between;margin-bottom:8px}h1{font-size:20px;margin:0}a{color:#8fd3b6;padding:10px 0}
button,select{font:inherit;color:inherit;border:0;border-radius:7px;background:#243038;padding:10px 6px;min-height:46px}button.l{background:#2f9e74;color:#fff}button.rec.l{background:#d94b3d}
button:focus-visible,select:focus-visible{outline:2px solid #fff;outline-offset:2px}
.row{display:grid;gap:6px;margin-bottom:8px}.r5{grid-template-columns:repeat(5,1fr)}.r4{grid-template-columns:repeat(4,1fr)}.r3{grid-template-columns:repeat(3,1fr)}
#sp{display:block;width:100%;aspect-ratio:1;border-radius:50%;touch-action:none;background:radial-gradient(circle,#1b2a24 0,#121c19 60%,#0c1210 100%);margin:4px 0 10px}
.zoo button{font-size:24px;padding:4px}.places button{font-size:11px;padding:4px 2px;letter-spacing:.3px}.zoo button small{display:block;font-size:10px;letter-spacing:.5px}
#ed{background:#18222a;border-radius:9px;padding:10px;margin-bottom:8px}#ed[hidden]{display:none}#ed h2{font-size:15px;margin:0 0 6px}
.f{display:grid;grid-template-columns:86px 1fr 40px;gap:8px;align-items:center;min-height:40px}.f output{text-align:right}input[type=range]{width:100%;accent-color:#2f9e74}
#say{color:#9fb3bf;min-height:22px;margin:4px 0 8px}#say.bad{color:#ff9b8a}small{color:#9fb3bf;font-weight:500}
</style>
<header><h1>SPACE</h1><a href="/">Back to the pads</a></header>
<p id=say role=status>Pick an animal, then tap the circle to put it there.</p>
<div class="row r5 zoo" role=group aria-label="Animals"><button data-a=cricket>&#x1F997;<small>CRICKET</small></button><button data-a=frog>&#x1F438;<small>FROG</small></button><button data-a=owl>&#x1F989;<small>OWL</small></button><button data-a=bird>&#x1F426;<small>BIRD</small></button><button data-a=drip>&#x1F4A7;<small>DRIP</small></button></div>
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
 <div class=f><span>Busy</span><input type=range id=eb min=10 max=300 aria-label="How often it calls"><output id=ebo></output></div>
 <div class="row r3" style="margin:6px 0 0"><button id=ew aria-pressed=false>WANDER</button><button id=ec>STOP PATH</button><button id=ex>REMOVE</button></div></div>
<div class="row r4" role=group aria-label=Scenes><button data-s=0>SCENE 1</button><button data-s=1>SCENE 2</button><button data-s=2>SCENE 3</button><button data-s=3>SCENE 4</button></div>
<div class="row r3"><button id=sv>SAVE TO SCENE</button><select id=pg aria-label="Program for channel"><option value="">Program: as it is</option></select><button id=help>HOW</button></div>
<p><small>Each animal plays the program on its channel: RS SINE (program 5) makes good crickets and birds, RS SQUARE frogs, RS PAD owls. Up is in front of you;
behind you is only quieter, stereo can't do more (headphones help). It plays while this page is open and the phone is awake.<br>
A place sets the S2000's effect for everything it plays, and stays after you leave. Damping darkens the animals' channels; STOP and ALL QUIET give them their own filter back.</small></p>
<script>
const $=i=>document.getElementById(i),all=s=>[...document.querySelectorAll(s)],R=Math.random,keep=(k,v)=>{try{if(v===undefined)return localStorage[k];localStorage[k]=v}catch(e){}};
// ---- the panel's socket: MIDI bytes as they are
let ws,up=0;(function go(){try{ws=new WebSocket('ws://'+location.hostname+':81/');ws.binaryType='arraybuffer';ws.onopen=()=>{up=1;say(playing?'Playing.':'Connected. Press PLAY.')};ws.onclose=()=>{up=0;say('Not connected to the panel. Trying again.',1);setTimeout(go,1500)}}catch(e){}})();
const tx=(a,b,c)=>{if(ws&&ws.readyState==1)ws.send(new Uint8Array([a,b,c]))};
function say(t,bad){$('say').textContent=t;$('say').classList.toggle('bad',!!bad)}
// ---- animals: a call = notes [ms from now, note, velocity 0-1, length ms]; every = ms between calls (with Busy 100)
const KIND={
 cricket:{e:'\u{1F997}',note:100,vel:.7,every:1100,call:()=>{const n=3+(R()*3|0),o=[];for(let i=0;i<n;i++)o.push([i*55,0,1-i*.08,28]);return o}},
 frog:{e:'\u{1F438}',note:45,vel:.9,every:2600,call:()=>{const o=[];for(let i=0;i<4;i++)o.push([i*42,0,.9,22]);if(R()<.5)for(let i=0;i<3;i++)o.push([380+i*42,-2,.8,22]);return o}},
 owl:{e:'\u{1F989}',note:67,vel:.8,every:7000,call:()=>[[0,0,.9,420],[900,-1,.7,170],[1150,-1,.75,260]]},
 bird:{e:'\u{1F426}',note:91,vel:.75,every:3400,call:()=>{const sc=[0,2,4,7,9,12,14],n=3+(R()*6|0),o=[];let t=0;for(let i=0;i<n;i++){const d=45+R()*50;o.push([t,sc[R()*sc.length|0],.7+R()*.3,d*.8]);t+=d}if(R()<.3)for(let i=0;i<6;i++)o.push([t+i*35,12+(i&1)*2,.7,28]);return o}},
 drip:{e:'\u{1F4A7}',note:86,vel:.75,every:1500,call:()=>[[0,(R()*12|0)-6,.6+R()*.4,40]]}};
let A=JSON.parse(keep('space')||'[]');A.forEach(a=>{a.t0=0;a.next=0});let sel=-1,pick=null,playing=0,on=0,drag=null;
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
function tick(){const now=performance.now();if(playing)for(const a of A){if(!a.next)a.next=now+R()*KIND[a.k].every;if(now>=a.next){play(a);a.next=now+KIND[a.k].every*(.6+R()*.8)*100/a.b}
  if(a.w&&!a.path&&drag?.a!==a){a.dx=(a.dx||0)*.98+(R()-.5)*.0016;a.dy=(a.dy||0)*.98+(R()-.5)*.0016;[a.x,a.y]=clamp(a.x+a.dx,a.y+a.dy)}}
 draw(now);requestAnimationFrame(tick)}
function draw(now){g.clearRect(0,0,W,W);g.strokeStyle='#ffffff14';g.lineWidth=2;for(const r of[1/3,2/3,1]){g.beginPath();g.arc(C,C,RAD*r,0,7);g.stroke()}
 g.fillStyle='#ffffff30';g.font='600 18px sans-serif';g.textAlign='center';g.fillText('FRONT',C,40);g.fillText('L',22,C+6);g.fillText('R',W-22,C+6);g.fillText('BEHIND',C,W-26);
 g.font='34px sans-serif';g.fillText('\u{1F642}',C,C+12);
 A.forEach((a,i)=>{const[x,y]=at(a,now),px=C+x*RAD,py=C+y*RAD;if(a.path){g.strokeStyle='#8fd3b640';g.lineWidth=3;g.beginPath();a.path.forEach(([,u,v],j)=>j?g.lineTo(C+u*RAD,C+v*RAD):g.moveTo(C+u*RAD,C+v*RAD));g.stroke()}
  const glow=Math.max(0,1-(now-(a.lit||0))/250);if(glow){g.fillStyle=`rgba(143,211,182,${glow*.5})`;g.beginPath();g.arc(px,py,34+glow*10,0,7);g.fill()}
  if(i==sel){g.strokeStyle='#fff';g.lineWidth=3;g.beginPath();g.arc(px,py,30,0,7);g.stroke()}g.font='40px sans-serif';g.fillText(KIND[a.k].e,px,py+14)})
 if(drag?.rec){g.fillStyle='#d94b3d';g.beginPath();g.arc(W-30,30,12,0,7);g.fill()}}
// ---- touch: tap an animal to pick it, drag to move it (REC: the way you drag is its path), tap empty space to put the chosen kind there
cv.onpointerdown=e=>{const[x,y]=xy(e),now=performance.now();let hit=-1,best=.12;A.forEach((a,i)=>{const[u,v]=at(a,now),d=Math.hypot(u-x,v-y);if(d<best){best=d;hit=i}});
 if(hit<0){if(!pick)return say('Pick an animal above first.');if(A.length>=16)return say('16 animals is the most.',1);const[cx,cy]=clamp(x,y);
  A.push({k:pick,ch:+(keep('sch')||0),x:cx,y:cy,p:0,v:127,b:100,w:0,path:null,t0:0});sel=A.length-1;save();editor();return}
 sel=hit;editor();cv.setPointerCapture(e.pointerId);const a=A[hit];const rec=on;if(!rec)a.path=null;drag={a,id:e.pointerId,rec,t0:now,pts:[[0,...at(a,now)]]}};
cv.onpointermove=e=>{if(!drag||e.pointerId!==drag.id)return;const[x,y]=clamp(...xy(e));drag.a.x=x;drag.a.y=y;if(drag.rec)drag.pts.push([performance.now()-drag.t0,x,y])};
cv.onpointerup=cv.onpointercancel=e=>{if(!drag||e.pointerId!==drag.id)return;const d=drag;drag=null;
 if(d.rec&&d.pts.length>4&&d.pts[d.pts.length-1][0]>400){d.pts.push([d.pts[d.pts.length-1][0]+300,...d.pts[0].slice(1)]);d.a.path=d.pts;d.a.t0=performance.now();say('Path kept: it walks that way again and again. REC again for another animal.')}save();editor()};
// ---- the editor of the chosen one
for(let c=0;c<16;c++)$('ech').add(new Option('MIDI '+(c+1),c));
function editor(){const a=A[sel];$('ed').hidden=!a;if(!a)return;$('en').textContent=KIND[a.k].e+' '+a.k.toUpperCase()+(a.path?' (walks its path)':'');$('ech').value=a.ch;
 [['ep','p'],['ev','v'],['eb','b']].forEach(([id,f])=>{$(id).value=a[f];$(id+'o').value=a[f]});$('ew').classList.toggle('l',!!a.w);$('ew').setAttribute('aria-pressed',!!a.w);$('ec').disabled=!a.path}
[['ep','p'],['ev','v'],['eb','b']].forEach(([id,f])=>$(id).oninput=()=>{const a=A[sel];if(!a)return;a[f]=+$(id).value;$(id+'o').value=a[f];save()});
$('ech').onchange=()=>{const a=A[sel];if(!a)return;a.ch=+$('ech').value;keep('sch',a.ch);save()};
$('ew').onclick=()=>{const a=A[sel];if(!a)return;a.w=a.w?0:1;save();editor()};$('ec').onclick=()=>{const a=A[sel];if(!a)return;a.path=null;save();editor()};
$('ex').onclick=()=>{if(sel<0)return;A.splice(sel,1);sel=-1;save();editor()};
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
function quiet(){const chs=new Set(A.map(a=>a.ch&15));for(const c of chs){tx(0xB0|c,123,0);tx(0xB0|c,10,64);tx(0xB0|c,121,0)}voices=0}
$('go').onclick=()=>{playing=!playing;$('go').textContent=playing?'STOP':'PLAY';$('go').classList.toggle('l',!!playing);if(!playing)quiet();else{A.forEach(a=>a.next=0);dampNow();say(up?'Playing.':'Not connected to the panel yet.',!up)}};
$('rec').onclick=()=>{on=!on;$('rec').classList.toggle('l',!!on);$('rec').setAttribute('aria-pressed',!!on);say(on?'REC: drag an animal the way it should walk, then let go.':'REC off: dragging moves an animal and stops its path.')};
$('hush').onclick=()=>{if(playing)$('go').onclick();quiet();say('All quiet.')};
// ---- scenes: four on this phone
let scene=+(keep('scene')||0);const sc=()=>all('[data-s]').forEach(b=>b.classList.toggle('l',+b.dataset.s==scene));sc();
all('[data-s]').forEach(b=>b.onclick=()=>{const s=keep('scene'+b.dataset.s);scene=+b.dataset.s;keep('scene',scene);sc();if(!s)return say('Scene '+(scene+1)+' is empty: build one, then SAVE TO SCENE.');
 quiet();const o=JSON.parse(s);A=Array.isArray(o)?o:o.A;A.forEach(a=>{a.next=0;a.t0=performance.now()});if(!Array.isArray(o)){size=o.size;damp=o.damp;keep('size',size);goPlace(o.place,0);if(playing)dampNow()}sel=-1;editor();save();say('Scene '+(scene+1)+'.')});
$('sv').onclick=()=>{keep('scene'+scene,JSON.stringify({A:A.map(a=>({...a,next:0})),place,size,damp}));say('Saved to scene '+(scene+1)+'.')};
for(let p=0;p<16;p++)$('pg').add(new Option('Program '+(p+1)+' on the chosen channel',p));
$('pg').onchange=()=>{const a=A[sel];if($('pg').value===''||!a)return;tx(0xC0|(a.ch&15),+$('pg').value,0);say('Program '+(+$('pg').value+1)+' on MIDI '+((a.ch&15)+1)+'. That changes what the S2000 plays there.');$('pg').value=''};
$('help').onclick=()=>say('Tap an animal kind, tap the circle. Drag to move. REC + drag = it walks that path. PLAY starts them all.');
editor();requestAnimationFrame(tick);
</script></html>)HTML";
