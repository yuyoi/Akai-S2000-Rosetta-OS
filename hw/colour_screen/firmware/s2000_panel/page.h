// The web page: an MPC-style front for the S2000. Its screen, 16 pads, the wheel, every key of the sampler, and an XY pad.
// To the panel: 3 bytes. 80h and up = MIDI, 1 key down/up, 2 wheel steps. From it: 'L' + 32 cells x 8 rows of dots, or a line of text.
#pragma once
static const char PAGE[] PROGMEM = R"HTML(<!doctype html><html lang=en><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#cbc6b8">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000</title>
<style>
.off #pads,.off #xy{opacity:.4}*{box-sizing:border-box;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
:root{--case:#cbc6b8;--edge:#a9a493;--ink:#33322e;--soft:#6d695d;--key:#e6e2d6;--pad:#45474b;--hot:#e4572e;--go:#2f8f5b}
html,body{height:100%;touch-action:pan-y}
body{margin:0;background:var(--case);color:var(--ink);font:600 12px/1.2 "Helvetica Neue",Arial,sans-serif;overscroll-behavior:none;display:flex;justify-content:center}
#box{width:100%;max-width:1060px;padding:max(10px,env(safe-area-inset-top)) 12px 12px;display:grid;gap:12px;align-content:start}
header{display:flex;align-items:baseline;gap:8px}
header b{font-size:19px;letter-spacing:-.4px;font-weight:800}header i{font-weight:500;font-size:13px;color:var(--soft);font-style:normal}
#st{margin-left:auto;font-weight:500;color:var(--soft);text-align:right}#st.bad{color:#b3301a}
#glass{background:#2b2a27;border-radius:8px;padding:10px 10px 0;box-shadow:inset 0 2px 5px #0008}
#lcd{width:100%;display:block;border-radius:3px;touch-action:none}
#soft{display:flex;justify-content:space-between;padding:8px 0 10px}
#soft button{width:30%;background:#54524c;color:#eee9db;box-shadow:0 2px 0 #1a1917;padding:9px 0}
button,select{font:inherit;color:inherit;border:0;border-radius:5px;background:var(--key);box-shadow:0 2px 0 var(--edge),0 3px 5px #0003;padding:11px 4px;touch-action:none;min-height:40px}
button.d,button:active{transform:translateY(2px);box-shadow:0 0 0 var(--edge)}
button.l{background:var(--hot);color:#fff}
button:focus-visible,select:focus-visible{outline:2px solid #2258c7;outline-offset:2px}
#tabs{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
#tabs .l{background:var(--ink);color:var(--key)}
#pads{display:grid;grid-template-columns:repeat(4,1fr);gap:9px;touch-action:none;background:#b7b2a3;padding:10px;border-radius:10px;box-shadow:inset 0 1px 4px #0005}
.p{aspect-ratio:1;border-radius:7px;background:linear-gradient(#505257,var(--pad) 40%,#3a3c40);box-shadow:0 3px 0 #232427,0 5px 7px #0005,inset 0 1px 0 #6b6d72;color:#b9b7ae;display:flex;flex-direction:column;justify-content:space-between;padding:7px;font-size:11px}
.p span{pointer-events:none}.p span+span{align-self:end;font-weight:500;color:#96958e}
.p.on{transform:translateY(2px);background:hsl(var(--h,30) 85% 55%);color:#1b1b1b;box-shadow:0 0 0 #232427,0 0 18px hsl(var(--h,30) 85% 55%)}.p.on span+span{color:#1b1b1b}
.row{display:grid;gap:8px;margin-bottom:10px}.r6{grid-template-columns:repeat(4,1fr) 1.5fr 1.5fr}.r4{grid-template-columns:repeat(4,1fr)}.r2{grid-template-columns:1fr 1fr}
#deck{display:grid;grid-template-columns:1fr 1fr;gap:14px;align-items:center;margin-bottom:14px}
#wheel{position:relative;width:100%;max-width:190px;aspect-ratio:1;border-radius:50%;margin:auto;touch-action:none;cursor:grab;background:radial-gradient(circle at 50% 42%,#f0ede3,#d8d3c5 62%,#b9b4a4 64%,#8f8a7b 70%,#b3ae9e 71%);box-shadow:0 5px 10px #0005}
#dent{position:absolute;inset:0;pointer-events:none}#dent:after{content:"";position:absolute;left:50%;top:15%;width:21%;height:21%;margin-left:-10.5%;border-radius:50%;background:radial-gradient(circle at 50% 70%,#d9d4c6,#a29d8d);box-shadow:inset 0 2px 4px #0006}
#nav{display:grid;gap:8px}#nav .r2{margin:0}
#xy{position:relative;aspect-ratio:1;border-radius:8px;background:linear-gradient(#fff1 1px,#0000 1px) 0 0/25% 25%,linear-gradient(90deg,#fff1 1px,#0000 1px) 0 0/25% 25%,#36383c;touch-action:none;overflow:hidden;margin-bottom:10px;box-shadow:inset 0 2px 6px #0008}
#dot{position:absolute;width:38px;height:38px;margin:-19px;border-radius:50%;background:var(--hot);left:50%;top:50%;pointer-events:none;box-shadow:0 0 16px var(--hot)}
.ax{position:absolute;color:#c9c6bb;pointer-events:none}
small{display:block;color:var(--soft);font-weight:500;margin:0 0 5px}
section{display:none}body[data-t=pads] #A,body[data-t=keys] #B,body[data-t=xy] #C{display:block}
@media(min-width:860px){#box{grid-template-columns:1fr 1fr;column-gap:26px}header{grid-column:1/3}#glass{grid-column:1}#tabs{grid-column:1;grid-template-columns:1fr 1fr}#tabs [data-t=pads]{display:none}
 #A{display:block!important;grid-column:2;grid-row:2/6}#B,#C{grid-column:1}body[data-t=pads] #B{display:block}body[data-t=pads] #tabs [data-t=keys]{background:var(--ink);color:var(--key)}}
@media(max-width:859px) and (orientation:landscape){#box{grid-template-columns:1fr 1fr}header{display:none}#tabs{grid-column:1}#glass{grid-column:1}section{grid-column:2;grid-row:1/5}#pads{width:min(100%,calc(100vh - 80px))}}
</style>
<body data-t=pads><div id=box>
<header><b>S2000</b><i>Rosetta OS</i><span id=st>Connecting</span></header>
<div id=glass><canvas id=lcd width=856 height=200 aria-label="The S2000's screen"></canvas>
<div id=soft><button data-k=9 aria-label="Left soft key">&#9650;</button><button data-k=21 aria-label="Right soft key">&#9650;</button></div></div>
<div id=tabs><button data-t=pads>PADS</button><button data-t=keys>MENU</button><button data-t=xy>XY PAD</button></div>
<section id=A><div class="row r6"><button data-b=0>A</button><button data-b=1>B</button><button data-b=2>C</button><button data-b=3>D</button><button id=full>FULL LEVEL</button><button id=lev>16 LEVELS</button></div><div id=pads></div></section>
<section id=B><div id=deck><div id=wheel role=slider aria-label="Data wheel" tabindex=0><div id=dent></div></div>
<div id=nav><div class="row r2"><button data-k=4 aria-label="Page back">&#9664; PAGE</button><button data-k=0 aria-label="Next page">PAGE &#9654;</button></div>
<div class="row r2"><button data-k=20 aria-label="Group back">&#9664; GROUP</button><button data-k=16 aria-label="Next group">GROUP &#9654;</button></div>
<div class="row r2"><button data-k=1>EDIT</button><button data-k=5>EXIT</button></div></div></div>
<div class="row r4"><button data-k=8>LOAD</button><button data-k=25>SAVE</button><button data-k=17>MULTI</button><button data-k=12>EFFECTS</button></div>
<div class="row r4"><button data-k=13>GLOBAL</button><button data-k=29 style="color:#c22d12">&#9679; REC</button><button data-k=24 style="color:#1d7a48">&#9654; PLAY</button><select id=ch aria-label="MIDI channel"></select></div>
<div class="row r2"><button id=view>COLOUR SCREEN: NEXT VIEW</button><button id=upd>UPDATE PANEL</button></div></section>
<section id=C><div id=xy><div id=dot></div><span class=ax style="left:10px;bottom:8px" id=lx></span><span class=ax style="left:10px;top:8px" id=ly></span></div>
<div class="row r2"><label><small>Sideways</small><select id=cx style="width:100%"></select></label><label><small>Up and down</small><select id=cy style="width:100%"></select></label></div></section>
</div><script>
const $=i=>document.getElementById(i),all=s=>[...document.querySelectorAll(s)],N=['C','C#','D','D#','E','F','F#','G','G#','A','A#','B'];
const CC=[[103,'FX wet'],[104,'FX time'],[105,'FX feedback'],[106,'FX rate'],[107,'FX input'],[20,'Synth CC 20'],[21,'Synth CC 21'],[22,'Synth CC 22'],[23,'Synth CC 23'],[24,'Synth CC 24'],[25,'Synth CC 25'],[1,'Mod wheel'],[7,'Volume']];
const keep=(k,v)=>{try{if(v===undefined)return localStorage[k];localStorage[k]=v}catch(e){}};
let ws,g=$('lcd').getContext('2d'),bank=+(keep('bank')||0),full=0,lev=0,src=36,q={},last={};
const raw=(a,b,c)=>{if(ws&&ws.readyState==1)ws.send(new Uint8Array([a,b,c]))},tx=(s,a,b)=>raw(s|+$('ch').value,a,b);
for(let i=1;i<17;i++)$('ch').add(new Option('MIDI '+i,i-1));$('ch').value=keep('ch')||__CH__;
// ---- its screen
function draw(b){g.fillStyle='#b9c49a';g.fillRect(0,0,856,200);
 for(let c=0;c<32;c++)for(let y=0;y<8;y++){const r=b[1+c*8+y];for(let x=0;x<5;x++){g.fillStyle=r>>(4-x)&1?'#1f2a1c':'#b0bb91';g.fillRect(16+(c&15)*52+x*9,12+(c>>4)*92+y*10,8,9)}}}
draw(new Uint8Array(257));
const say=(t,bad)=>{$('st').textContent=t;$('st').className=bad?'bad':''};
function go(){ws=new WebSocket('ws://'+location.hostname+':81/');ws.binaryType='arraybuffer';
 ws.onmessage=e=>{if(typeof e.data!='string')return draw(new Uint8Array(e.data));
  const[k,v]=e.data.split(' ');document.body.classList.toggle('off',k!='2');k=='2'?say('v'+v):k=='1'?say('Pads are off: start the S2000 with the 0.36 stick in',1):say('Waiting for the S2000',1)};
 ws.onclose=()=>{document.body.classList.add('off');say('Panel is gone, trying again',1);setTimeout(go,1000)}}
go();
// ---- keys: held as long as you hold them
const kd={};const kup=id=>{const b=kd[id];if(b){delete kd[id];b.classList.remove('d');raw(1,+b.dataset.k,0)}};
all('[data-k]').forEach(b=>{b.onpointerdown=e=>{e.preventDefault();kup(e.pointerId);kd[e.pointerId]=b;b.classList.add('d');raw(1,+b.dataset.k,1)};
 b.onkeydown=e=>{if((e.key==' '||e.key=='Enter')&&!e.repeat){e.preventDefault();e.stopPropagation();tap(+b.dataset.k)}}});
const tap=k=>{raw(1,k,1);setTimeout(()=>raw(1,k,0),60)};
$('lcd').onpointerdown=e=>{const r=$('lcd').getBoundingClientRect();if(e.clientY-r.top>r.height/2)tap(e.clientX-r.left<r.width/2?9:21)};
// ---- the wheel: 15 degrees a step, or your mouse wheel
let ang=null,turn=0,acc=0;const W=$('wheel'),at=e=>{const r=W.getBoundingClientRect();return Math.atan2(e.clientY-r.top-r.height/2,e.clientX-r.left-r.width/2)*180/Math.PI};
const step=n=>{if(n)raw(2,n&255,0)},spin=d=>{turn+=d;acc+=d;$('dent').style.transform=`rotate(${turn}deg)`;const n=Math.trunc(acc/15);acc-=n*15;step(n)};
W.onpointerdown=e=>{W.setPointerCapture(e.pointerId);ang=at(e)};W.onpointermove=e=>{if(ang===null)return;const a=at(e);let d=a-ang;if(d>180)d-=360;if(d<-180)d+=360;ang=a;spin(d)};
W.onpointerup=W.onpointercancel=()=>ang=null;
for(const w of[W,$('lcd')])w.addEventListener('wheel',e=>{e.preventDefault();spin(e.deltaY>0?-15:15)},{passive:false});
// ---- pads
const pads=[],on={};for(let r=3;r>=0;r--)for(let c=0;c<4;c++){const d=document.createElement('div');d.className='p';d.i=r*4+c;d.append(document.createElement('span'),document.createElement('span'));$('pads').append(d);pads[d.i]=d}
const note=i=>lev?src:36+bank*16+i,name=n=>N[n%12]+(Math.floor(n/12)-2);
const label=()=>{pads.forEach((d,i)=>{d.children[0].textContent='ABCD'[bank]+String(i+1).padStart(2,0);d.children[1].textContent=lev?(i+1)*8-1:name(note(i))});all('[data-b]').forEach(b=>b.classList.toggle('l',+b.dataset.b==bank));$('full').classList.toggle('l',!!full);$('lev').classList.toggle('l',!!lev)};label();
function hit(id,i,v){off(id);const n=note(i);if(lev)v=(i+1)*8-1;else{src=n;if(full)v=127}on[id]={d:pads[i],n,s:+$('ch').value};pads[i].style.setProperty('--h',130-v);pads[i].classList.add('on');tx(0x90,n,v)}
function off(id){const h=on[id];if(h){delete on[id];raw(0x80|h.s,h.n,0);if(!Object.values(on).some(o=>o.d==h.d))h.d.classList.remove('on')}}
$('pads').addEventListener('pointerdown',e=>{const d=e.target;if(d.i===undefined)return;e.preventDefault();d.releasePointerCapture&&d.hasPointerCapture(e.pointerId)&&d.releasePointerCapture(e.pointerId);
 const r=d.getBoundingClientRect();hit(e.pointerId,d.i,Math.round(127-80*Math.min(1,Math.max(0,(e.clientY-r.top)/r.height))))});
for(const t of['pointerup','pointercancel'])addEventListener(t,e=>{off(e.pointerId);kup(e.pointerId)});
// two fingers are for two pads, never for zooming (iPhones ignore the viewport line)
for(const t of['gesturestart','gesturechange'])document.addEventListener(t,e=>e.preventDefault(),{passive:false});
document.addEventListener('touchmove',e=>{if(e.touches.length>1)e.preventDefault()},{passive:false});$('pads').addEventListener('touchstart',e=>e.preventDefault(),{passive:false});
addEventListener('blur',()=>{Object.keys(on).forEach(off);Object.keys(kd).forEach(kup)});addEventListener('contextmenu',e=>e.preventDefault());
all('[data-b]').forEach(b=>b.onclick=()=>{bank=+b.dataset.b;keep('bank',bank);label()});$('full').onclick=()=>{full^=1;label()};$('lev').onclick=()=>{lev^=1;label()};
// ---- a PC keyboard: four rows are the pads, arrows and Esc walk the menus
const PK='zxcvasdfqwer1234',GO={ArrowLeft:4,ArrowRight:0,Escape:5,Enter:21,Backspace:9};
addEventListener('keydown',e=>{if(e.ctrlKey||e.metaKey||e.altKey||e.target.tagName=='SELECT')return;const i=PK.indexOf(e.key.toLowerCase());
 if(i>=0){if(!e.repeat)hit('k'+i,i,e.shiftKey?127:100)}else if(e.key=='ArrowUp'||e.key=='ArrowDown'){e.preventDefault();spin(e.key=='ArrowUp'?15:-15)}else if(e.key in GO&&!e.repeat){e.preventDefault();tap(GO[e.key])}});
addEventListener('keyup',e=>{const i=PK.indexOf(e.key.toLowerCase());if(i>=0)off('k'+i)});
// ---- tabs, XY
const tab=t=>{document.body.dataset.t=t;keep('tab',t);all('#tabs button').forEach(b=>b.classList.toggle('l',b.dataset.t==t))};all('#tabs button').forEach(b=>b.onclick=()=>tab(b.dataset.t));tab(keep('tab')||'pads');
for(const[k,n]of CC){$('cx').add(new Option(n,k));$('cy').add(new Option(n,k))}$('cx').value=keep('cx')||103;$('cy').value=keep('cy')||104;
const lab=()=>{$('lx').textContent=$('cx').selectedOptions[0].text+' \u2192';$('ly').textContent='\u2191 '+$('cy').selectedOptions[0].text};
$('cx').onchange=$('cy').onchange=()=>{last={};keep('cx',$('cx').value);keep('cy',$('cy').value);lab()};lab();$('ch').onchange=()=>keep('ch',$('ch').value);
let hold=null;const xy=$('xy');
function pos(e){const r=xy.getBoundingClientRect(),x=Math.min(1,Math.max(0,(e.clientX-r.left)/r.width)),y=Math.min(1,Math.max(0,(e.clientY-r.top)/r.height));
 $('dot').style.left=x*100+'%';$('dot').style.top=y*100+'%';q[$('cx').value]=Math.round(x*127);q[$('cy').value]=Math.round((1-y)*127)}
xy.onpointerdown=e=>{hold=e.pointerId;xy.setPointerCapture(hold);pos(e)};xy.onpointermove=e=>{if(e.pointerId===hold)pos(e)};xy.onpointerup=xy.onpointercancel=e=>{if(e.pointerId===hold)hold=null};
setInterval(()=>{for(const k in q){if(last[k]!==q[k])tx(0xB0,+k,last[k]=q[k]);delete q[k]}},20);
$('view').onclick=()=>{if(ws.readyState==1)ws.send('view')};$('upd').onclick=()=>location='/update';
</script></html>)HTML";
