// The web page: an MPC-style front for the S2000. Its screen, 16 pads, the wheel, every key of the sampler, and an XY pad.
// To the panel: 3 bytes. 80h and up = MIDI, 1 key down/up, 2 wheel steps. From it: 'L' + 32 cells x 8 rows of dots, or a line of text.
#pragma once
static const char PAGE[] PROGMEM = R"HTML(<!doctype html><html lang=en><meta charset=utf-8><script>try{if(!/full/.test(location.search)&&!(window.CSS&&CSS.supports&&CSS.supports('display','grid')&&window.Promise&&window.fetch))location.replace('/lite')}catch(e){}</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#cbc6b8">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000</title>
<style>
.off #pads,.off #xy{opacity:.4}*{box-sizing:border-box;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
/* THEMES. Everything that is only looks goes through these names. A theme = one block that changes some of them. */
body{--case:#cbc6b8;--edge:#a9a493;--ink:#33322e;--soft:#6d695d;--bad:#b3301a;--key:#e6e2d6;--keyink:var(--ink);--pad:#45474b;--padink:#b9b7ae;--hot:#e4572e;--rec:#c22d12;--play:#1d7a48;
--case-bg:var(--case);--key-bg:var(--key);--tray-bg:#b7b2a3;--pad-bg:linear-gradient(#505257,var(--pad) 40%,#3a3c40);--glass-bg:#2b2a27;--soft-bg:#54524c;
--wheel-bg:radial-gradient(circle at 50% 42%,#f0ede3,#d8d3c5 62%,#b9b4a4 64%,#8f8a7b 70%,#b3ae9e 71%);--dent-bg:radial-gradient(circle at 50% 70%,#d9d4c6,#a29d8d);--xy-bg:#36383c;
--lcd:#b9c49a;--lcd-off:#b0bb91;--lcd-on:#1f2a1c}
body[data-theme=RAINBOW]{--lcd:#080c10;--lcd-off:#101820;--lcd-on:rainbow}
body[data-theme=AMBER]{--rec:#ff6b52;--play:#4fe08a;--case:#1d1813;--edge:#0c0a07;--ink:#ffc46b;--soft:#a98352;--bad:#ff7a5c;--key:#352a1e;--pad:#2b231a;--padink:#d79b4a;--hot:#c96a00;--tray-bg:#120f0b;--pad-bg:linear-gradient(#3b3023,var(--pad) 40%,#211a12);--glass-bg:#0c0a07;--soft-bg:#352a1e;
--wheel-bg:radial-gradient(circle at 50% 42%,#4a3b29,#33281b 62%,#1c150d 64%,#0c0906 70%,#2a2117 71%);--dent-bg:radial-gradient(circle at 50% 70%,#5a4731,#241b11);--xy-bg:#15110c;--lcd:#120a00;--lcd-off:#1f1300;--lcd-on:#ffa726}
body[data-theme=ICE]{--case:#c9d5de;--edge:#93a5b3;--ink:#1d3142;--soft:#557083;--key:#eaf2f7;--pad:#2d4a63;--padink:#b9d5e8;--hot:#1677c9;--tray-bg:#a9bac7;--pad-bg:linear-gradient(#3d5f7c,var(--pad) 40%,#233c52);--glass-bg:#14222e;--soft-bg:#34506a;
--wheel-bg:radial-gradient(circle at 50% 42%,#f7fbfd,#dbe7ef 62%,#a9bac7 64%,#7c91a1 70%,#b4c4cf 71%);--dent-bg:radial-gradient(circle at 50% 70%,#e3edf3,#93a5b3);--xy-bg:#1f3547;--lcd:#0b2d8f;--lcd-off:#1438a0;--lcd-on:#f2f8ff}
body[data-theme=SUNSET]{--rec:#ff6b52;--play:#4fe08a;--case:#24103f;--edge:#12061f;--ink:#ffd9f0;--soft:#b08ad0;--bad:#ff8a7a;--key:#45206b;--pad:#331654;--padink:#7de3f4;--hot:#e0407f;--case-bg:linear-gradient(#180a35,#4a1468 55%,#8f2468) fixed;--tray-bg:#1a0a30;--pad-bg:linear-gradient(#4a2474,var(--pad) 40%,#260f40);--glass-bg:#0f0620;--soft-bg:#45206b;
--wheel-bg:radial-gradient(circle at 50% 42%,#ffc94d,#ff7a59 45%,#d63384 62%,#3a1560 64%,#1b0833 70%,#5a2488 71%);--dent-bg:radial-gradient(circle at 50% 70%,#ffd98a,#c43a78);--xy-bg:#1a0a30;--lcd:#0d0428;--lcd-off:#1b0c3c;--lcd-on:#ff9a5a}
body[data-theme=GREEN]{--rec:#ff6b52;--play:#4fe08a;--case:#0e1510;--edge:#050806;--ink:#8dfc9c;--soft:#58a065;--bad:#ff8a6b;--key:#1b2a1f;--pad:#162219;--padink:#63c974;--hot:#17803a;--tray-bg:#070b08;--pad-bg:linear-gradient(#22352a,var(--pad) 40%,#101912);--glass-bg:#050806;--soft-bg:#1b2a1f;
--wheel-bg:radial-gradient(circle at 50% 42%,#2a4232,#1c2d22 62%,#0d1610 64%,#050806 70%,#1a281e 71%);--dent-bg:radial-gradient(circle at 50% 70%,#34523e,#101912);--xy-bg:#0a100c;--lcd:#020a03;--lcd-off:#081407;--lcd-on:#3dff5a}
body[data-theme=STEEL]{--case:#8f969c;--edge:#4b5156;--ink:#14181b;--soft:#343b40;--bad:#7c1405;--key:#c3c9ce;--pad:#2b2f33;--padink:#c8ced3;--hot:#c2410c;--case-bg:repeating-linear-gradient(90deg,#fff1 0 1px,#0000 1px 3px),linear-gradient(115deg,#a7aeb4,#7f868c 30%,#b4bbc0 52%,#858c92 75%,#a1a8ae) fixed;
--key-bg:linear-gradient(#e3e7ea,#b2b9be 48%,#9ba2a8 52%,#c6ccd0);--tray-bg:linear-gradient(#3f4549,#5d6469);--pad-bg:linear-gradient(160deg,#4c5257,var(--pad) 45%,#1d2023);--glass-bg:linear-gradient(#1a1d20,#2b2f33);--soft-bg:linear-gradient(#5d6469,#3a3f44);
--wheel-bg:radial-gradient(circle,#0000 61%,#4b5156 64%,#23272a 70%,#8f969c 71%),conic-gradient(#eef1f3,#8d949a 12%,#dfe3e6 25%,#7f868c 38%,#eef1f3 50%,#8d949a 62%,#dfe3e6 75%,#7f868c 88%,#eef1f3);--dent-bg:radial-gradient(circle at 50% 70%,#dfe3e6,#767d83);--xy-bg:#23272a;--lcd:#0b0e10;--lcd-off:#171b1e;--lcd-on:#d8dee3}
body[data-theme=PURPLE]{--hot:#6b4be8;--lcd:#070612;--lcd-off:#110f22;--lcd-on:#8f45ff,#6450ff,#4a74ff,#6450ff,#9a45ff,#d05cff}   /* several colours = they run across the letters */
/* END OF THEMES */
html,body{height:100%;touch-action:pan-y}
body{margin:0;background:var(--case-bg);color:var(--ink);font:600 12px/1.2 "Helvetica Neue",Arial,sans-serif;overscroll-behavior:none;display:flex;justify-content:center}
#box{width:100%;max-width:1060px;padding:max(10px,env(safe-area-inset-top)) 12px 12px;display:grid;gap:12px;align-content:start}
header{display:flex;align-items:baseline;gap:8px}
header b{font-size:19px;letter-spacing:-.4px;font-weight:800}header i{font-weight:500;font-size:13px;color:var(--soft);font-style:normal}
#st{margin-left:auto;font-weight:500;color:var(--soft);text-align:right}#st.bad{color:var(--bad)}
#glass{background:var(--glass-bg);border-radius:8px;padding:10px 10px 0;box-shadow:inset 0 2px 5px #0008}
#lcd{width:100%;display:block;border-radius:3px;touch-action:none}
#soft{display:flex;justify-content:space-between;padding:8px 0 10px}
#col i{display:block;height:8px;border-radius:4px;margin:0 10px 5px;background:var(--mix,#fff)}#soft button{width:31%;background:var(--soft-bg);color:#eee9db;box-shadow:0 2px 0 #1a1917;padding:9px 0}
button,select{font:inherit;color:var(--keyink);border:0;border-radius:5px;background:var(--key-bg);box-shadow:0 2px 0 var(--edge),0 3px 5px #0003;padding:11px 4px;touch-action:none;min-height:40px}
button.d,button:active{transform:translateY(2px);box-shadow:0 0 0 var(--edge)}
button.l{background:var(--hot);color:#fff}#glass,#pads{background-size:cover}option{background:var(--key);color:var(--keyink)}
button:focus-visible,select:focus-visible{outline:2px solid #2258c7;outline-offset:2px}
#tabs{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
#rsb.bar{display:flex;align-items:center;justify-content:center;gap:5px;color:var(--rec,#d23b2e);padding:11px 2px}#rsb.bar .led{width:9px;height:9px;border-radius:50%;background:var(--rec,#d23b2e);flex:none}
#rsb.bar.on{background:#d23b2e;color:#fff}#rsb.bar.on .led{background:#fff;border-radius:2px}
#tabs .l{background:var(--ink);color:var(--key)}
#pads{display:grid;grid-template-columns:repeat(4,1fr);gap:9px;touch-action:none;background:var(--tray-bg);padding:10px;border-radius:10px;box-shadow:inset 0 1px 4px #0005}
.p{aspect-ratio:1;border-radius:7px;background:var(--pad-bg);box-shadow:0 3px 0 #0009,0 5px 7px #0005,inset 0 1px 0 #fff3;color:var(--padink);display:flex;flex-direction:column;justify-content:space-between;padding:7px;font-size:11px}
.p span{pointer-events:none}.p span+span{align-self:end;font-weight:500;opacity:.8}
.p.on{transform:translateY(2px);color:#1b1b1b}   /* its colour: lit() */.p.on span+span{color:#1b1b1b}
.row{display:grid;gap:8px;margin-bottom:10px}.r6{gap:6px;grid-template-columns:repeat(4,1fr) 1.4fr 1.4fr 1.5fr}.r6 button{padding:11px 2px}.r4{grid-template-columns:repeat(4,1fr);gap:8px}
.r5{grid-template-columns:repeat(5,1fr);gap:8px}.r2{grid-template-columns:1fr 1fr;gap:8px}.r3{grid-template-columns:1.2fr 1fr 1fr;gap:8px}#xfx{grid-template-columns:1fr 92px;gap:8px}
[data-k="29"]{color:var(--rec)!important}[data-k="24"]{color:var(--play)!important}#snd{background:var(--hot)!important;color:#fff!important}
#deck{display:grid;grid-template-columns:1fr 1fr;gap:14px;align-items:center;margin-bottom:14px}
#wheel{position:relative;width:100%;max-width:190px;aspect-ratio:1;border-radius:50%;margin:auto;touch-action:none;cursor:grab;background:var(--wheel-bg);box-shadow:0 5px 10px #0005}
#dent{position:absolute;inset:0;pointer-events:none}#dent:after{content:"";position:absolute;left:50%;top:15%;width:21%;height:21%;margin-left:-10.5%;border-radius:50%;background:var(--dent-bg);box-shadow:inset 0 2px 4px #0006}
#nav{display:grid;gap:8px}#nav .r2{margin:0}
#xy{position:relative;aspect-ratio:1;border-radius:8px;background:linear-gradient(#fff1 1px,#0000 1px) 0 0/25% 25%,linear-gradient(90deg,#fff1 1px,#0000 1px) 0 0/25% 25%,var(--xy-bg);touch-action:none;overflow:hidden;margin-bottom:10px;box-shadow:inset 0 2px 6px #0008}
#dot{position:absolute;width:38px;height:38px;margin:-19px;border-radius:50%;background:var(--hot);left:50%;top:50%;pointer-events:none;box-shadow:0 0 16px var(--hot)}
.ax{position:absolute;color:#c9c6bb;pointer-events:none}
small{display:block;color:var(--soft);font-weight:500;margin:0 0 5px}
#show{margin:0}section{display:none}body[data-t=pads] #A,body[data-t=keys] #B,body[data-t=xy] #C{display:block}
@media(min-width:860px){#box{grid-template-columns:1fr 1fr;column-gap:26px}header{grid-column:1/3}#glass{grid-column:1}#tabs{grid-column:1;grid-template-columns:1fr 1fr 1fr}#tabs [data-t=pads]{display:none}
 #A{display:block!important;grid-column:2;grid-row:2/6}#B,#C,#show{grid-column:1}body[data-t=pads] #B{display:block}body[data-t=pads] #tabs [data-t=keys]{background:var(--ink);color:var(--key)}}
@media(max-width:859px) and (orientation:landscape){#box{grid-template-columns:1fr 1fr}header{display:none}#tabs{grid-column:1}#glass{grid-column:1}#show{grid-column:1;grid-row:3}section{grid-column:2;grid-row:1/5}#pads{width:min(100%,calc(100vh - 80px))}}
/* browsers without grid (old tablets): the same two columns, the right one placed by hand */
@supports not (display:grid){@media(min-width:860px){#box{position:relative}#box>*{width:calc(50% - 13px)}#box>header{width:auto}#A{position:absolute;right:12px;top:45px;width:calc(50% - 25px);margin-top:0!important}#tabs{display:flex}#tabs>*{-webkit-flex:1!important;flex:1!important;width:auto!important;margin:0 0 0 8px!important}#tabs>:nth-child(2){margin-left:0!important}#tabs [data-t=pads]{display:none}}
@media(max-width:859px) and (orientation:landscape){#box{position:relative}#box>*{width:calc(50% - 6px)}#box>section{position:absolute;right:12px;top:10px;width:calc(50% - 18px);margin-top:0!important}#box>header+*{margin-top:0!important}#pads{width:calc(100vh - 80px);max-width:100%}#tabs{display:flex}#tabs>*{-webkit-flex:1!important;flex:1!important;width:auto!important;margin:0 0 0 8px!important}#tabs>:first-child{margin-left:0!important}}}
</style>
<body data-t=pads><div id=box>
<header><b>S2000</b><i>Rosetta OS</i><span id=st>Connecting</span></header>
<div id=glass><canvas id=lcd width=856 height=200 aria-label="The S2000's screen"></canvas>
<div id=soft><button data-k=9 aria-label="Left soft key">&#9650;</button><button id=col aria-label="Next colour"><i></i>COLOUR</button><button data-k=21 aria-label="Right soft key">&#9650;</button></div></div>
<div id=tabs><button data-t=pads>PADS</button><button data-t=keys>MENU</button><button data-t=xy>XY PAD</button><span id=rsslot></span></div>
<section id=A><div class="row r6"><button data-b=0>A</button><button data-b=1>B</button><button data-b=2>C</button><button data-b=3>D</button><button id=full>FULL LEVEL</button><button id=lev>16 LEVELS</button><button id=hold aria-pressed=false>HOLD</button></div><div id=pads></div></section>
<section id=B><div id=deck><div id=wheel role=slider aria-label="Data wheel" tabindex=0><div id=dent></div></div>
<div id=nav><div class="row r2"><button data-k=4 aria-label="Page back">&#9664; PAGE</button><button data-k=0 aria-label="Next page">PAGE &#9654;</button></div>
<div class="row r2"><button data-k=20 aria-label="Group back">&#9664; GROUP</button><button data-k=16 aria-label="Next group">GROUP &#9654;</button></div>
<div class="row r2"><button data-k=1>EDIT</button><button data-k=5>EXIT</button></div></div></div>
<div class="row r4"><button data-k=8>LOAD</button><button data-k=25>SAVE</button><button data-k=17>MULTI</button><button data-k=12>EFFECTS</button></div>
<div class="row r4"><button data-k=13>GLOBAL</button><button data-k=29>&#9679; REC</button><button data-k=24>&#9654; PLAY</button><select id=ch aria-label="MIDI channel"></select></div>
<button id=snd style="width:100%;margin-bottom:10px">SOUNDS FROM THIS PHONE</button><button id=knb style="width:100%;margin-bottom:10px">KNOBS: FILTER, ENVELOPES</button><button id=ban style="width:100%;margin-bottom:10px">ANALOG: PATCH CABLES</button><button id=bjn style="width:100%;margin-bottom:10px">JUNO: SLIDERS, CHORUS</button><button id=bmx style="width:100%;margin-bottom:10px">MOD MATRIX: LFOS, WHEEL, VELOCITY</button><div class="row r2"><button id=b303>303 BASS LINE</button><button id=bdr>DRUM MACHINE</button></div><button id=bsc style="width:100%;margin-bottom:10px">SCOPES: ALL + EVERY CHANNEL</button><div class="row r4" role=group aria-label="Screen saver: the scopes on the S2000's screen when nobody is at it"><button data-v=0>SAVER OFF</button><button data-v=1>1 MIN</button><button data-v=5>5 MIN</button><button data-v=15>15 MIN</button></div><button id=bsp style="width:100%;margin-bottom:10px;display:flex;align-items:center;gap:14px;text-align:left;padding:12px 14px;background:#1d3b31;color:#cfeee0"><svg viewBox="0 0 120 96" width=120 height=96 aria-hidden=true style="flex:none" fill=none stroke=currentColor stroke-width=3 stroke-linecap=round stroke-linejoin=round><rect x=36 y=4 width=48 height=26 rx=3 /><path d="M52 34h16"/><rect x=8 y=10 width=14 height=20 rx=3 /><circle cx=15 cy=22 r=3 /><rect x=98 y=10 width=14 height=20 rx=3 /><circle cx=105 cy=22 r=3 /><rect x=8 y=68 width=14 height=20 rx=3 /><circle cx=15 cy=80 r=3 /><rect x=98 y=68 width=14 height=20 rx=3 /><circle cx=105 cy=80 r=3 /><ellipse cx=60 cy=72 rx=20 ry=8 /><circle cx=60 cy=62 r=10 fill="#0003"/><path d="M50 60c-4 0-4 6 0 6M70 60c4 0 4 6 0 6M57 52.5l3-4 3 4"/><path d="M34 50a30 30 0 0 1 0-18M86 50a30 30 0 0 0 0-18" stroke-width=2.5 opacity=.7 /></svg><span><span style="display:block;font-size:22px;letter-spacing:1px">SPACE</span><span style="font-weight:500;font-size:13px">Surround sound design: animals, cars, planes, dragons and whales moving around you</span></span></button><div class="row r3"><select id=th aria-label="Theme"></select><button id=view>NEXT VIEW</button><button id=upd>UPDATE PANEL</button></div></section>
<section id=C><div class=row id=xfx><select id=xe aria-label=Effect disabled><option>Asking the S2000...</option></select><button id=xo aria-pressed=false disabled>OFF</button></div><div id=xy><div id=dot></div><span class=ax style="left:10px;bottom:8px" id=lx></span><span class=ax style="left:10px;top:8px" id=ly></span></div>
<div class="row r2"><label><small>Sideways</small><select id=cx style="width:100%"></select></label><label><small>Up and down</small><select id=cy style="width:100%"></select></label></div></section>
<div class="row r5" id=show role=group aria-label="On the S2000's screen" style="grid-template-columns:repeat(6,1fr);gap:6px"><button data-s=0>16 x 2</button><button data-s=1>LISTS</button><button data-s=3>HOME</button><button data-s=2>DANCE</button><button data-s=5>SCOPE</button><button id=tap>TAP BEAT</button></div>
</div><script>
const $=i=>document.getElementById(i),all=s=>[...document.querySelectorAll(s)],N=['C','C#','D','D#','E','F','F#','G','G#','A','A#','B'];
const CC=[[103,'FX wet'],[104,'FX time'],[105,'FX feedback'],[106,'FX rate'],[107,'FX input'],[20,'Synth CC 20'],[21,'Synth CC 21'],[22,'Synth CC 22'],[23,'Synth CC 23'],[24,'Synth CC 24'],[25,'Synth CC 25'],[1,'Mod wheel'],[7,'Volume']];
const keep=(k,v)=>{try{if(v===undefined)return localStorage[k];localStorage[k]=v}catch(e){}};
let ws,g=$('lcd').getContext('2d'),bank=+(keep('bank')||0),full=0,lev=0,latch=0,src=36,q={},last={};
const VER='__VER__';
const raw=(a,b,c)=>{if(ws&&ws.readyState==1)ws.send(new Uint8Array([a,b,c]))},tx=(s,a,b)=>raw(s|+$('ch').value,a,b);
for(let i=1;i<17;i++)$('ch').add(new Option('MIDI '+i,i-1));$('ch').value=keep('ch')||__CH__;
// ---- its screen
const TH=['RAINBOW','CLASSIC','AMBER','ICE','SUNSET','GREEN','STEEL','PURPLE'];let cells=new Uint8Array(257);      // the same order as in theme.h
TH.forEach((n,i)=>$('th').add(new Option('THEME: '+n,i)));
function theme(i){if(!TH[i])return;document.body.dataset.theme=TH[i];$('th').value=i;keep('th',i);const c=getComputedStyle(document.body);const on=c.getPropertyValue('--lcd-on').trim();document.body.style.setProperty('--mix',on=='rainbow'?'linear-gradient(90deg,red,#ff0,#0f0,#0ff,#44f,#f0f)':on.includes(',')?`linear-gradient(90deg,${on})`:`linear-gradient(90deg,${on} 60%,${c.getPropertyValue('--lcd').trim()} 60%)`);document.querySelector('[name=theme-color]').content=c.getPropertyValue('--case').trim();draw(cells)}
const swap=i=>{theme(i);if(ws.readyState==1)ws.send('theme '+i)};$('th').onchange=()=>swap(+$('th').value);$('col').onclick=()=>swap((+$('th').value+1)%TH.length);
function draw(b){cells=b;const c=getComputedStyle(document.body),v=n=>c.getPropertyValue(n).trim(),no=v('--lcd-off');let yes=v('--lcd-on');g.fillStyle=v('--lcd');g.fillRect(0,0,856,200);
 if(yes=='rainbow'){yes=g.createLinearGradient(0,0,856,0);for(let i=0;i<=12;i++)yes.addColorStop(i/12,`hsl(${i*30},100%,${i>6&&i<10?68:55}%)`)}
 else if(yes.includes(',')){const a=yes.split(',');yes=g.createLinearGradient(0,0,856,0);a.forEach((x,i)=>yes.addColorStop(i/(a.length-1),x.trim()))}
 for(let c=0;c<32;c++)for(let y=0;y<8;y++){const r=b[1+c*8+y];for(let x=0;x<5;x++){g.fillStyle=r>>(4-x)&1?yes:no;g.fillRect(16+(c&15)*52+x*9,12+(c>>4)*92+y*10,8,9)}}}
theme(+(keep('th')||0));
const say=(t,bad)=>{$('st').textContent=t;$('st').className=bad?'bad':''};
function go(){ws=new WebSocket('ws://'+location.hostname+':81/');ws.binaryType='arraybuffer';
 ws.onmessage=e=>{if(typeof e.data!='string')return draw(new Uint8Array(e.data));
  const[k,v]=e.data.split(' ');if(k=='build'){const b=e.data.slice(6);if(b!=VER&&keep('got')!=b){keep('got',b);location.reload()}return}      // the panel was updated while this page was open
  if(k=='theme')return theme(+v);if(k=='saver')return all('[data-v]').forEach(b=>b.classList.toggle('l',b.dataset.v==v));if(k=='show')return all('[data-s]').forEach(b=>b.classList.toggle('l',b.dataset.s==v));document.body.classList.toggle('off',k!='2');if(k!='2')free();k=='2'?say('v'+v):k=='1'?say('Pads are off: start the S2000 with Rosetta 0.36 or newer',1):say('Waiting for the S2000',1)};
 ws.onclose=()=>{Object.keys(on).forEach(k=>off(k,1));document.body.classList.add('off');say('Panel is gone, trying again',1);setTimeout(go,1000)}}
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
const note=i=>lev?src:36+bank*16+i,noteName=n=>N[n%12]+(Math.floor(n/12)-2);
const label=()=>{pads.forEach((d,i)=>{d.children[0].textContent='ABCD'[bank]+String(i+1).padStart(2,0);d.children[1].textContent=lev?(i+1)*8-1:noteName(note(i))});all('[data-b]').forEach(b=>b.classList.toggle('l',+b.dataset.b==bank));$('full').classList.toggle('l',!!full);$('lev').classList.toggle('l',!!lev);$('hold').classList.toggle('l',!!latch);$('hold').setAttribute('aria-pressed',!!latch)};label();
// HOLD: a pad rings on after you let go (up), until the next hit with no finger down takes its place, or HOLD goes off
const free=f=>Object.keys(on).forEach(k=>{if(on[k].up&&(!f||f(on[k])))off(k,1)});
function hit(id,i,v){off(id,1);const n=note(i),c=+$('ch').value;free(Object.values(on).some(o=>!o.up)?o=>o.n==n&&o.s==c:0);if(lev)v=(i+1)*8-1;else{src=n;if(full)v=127}on[id]={d:pads[i],n,s:+$('ch').value};lit(pads[i],130-v);tx(0x90,n,v)}
function lit(d,h){const c=h==null?'':'hsl('+h+',85%,55%)';d.style.background=c;d.style.boxShadow=c&&'0 0 18px '+c;d.classList.toggle('on',h!=null)}
function off(id,stop){const h=on[id];if(h&&latch&&!stop)h.up=1;else if(h){delete on[id];raw(0x80|h.s,h.n,0);if(!Object.values(on).some(o=>o.d==h.d))lit(h.d)}}
$('pads').addEventListener('pointerdown',e=>{const d=e.target;if(d.i===undefined)return;e.preventDefault();d.releasePointerCapture&&d.hasPointerCapture(e.pointerId)&&d.releasePointerCapture(e.pointerId);
 const r=d.getBoundingClientRect();hit(e.pointerId,d.i,Math.round(127-80*Math.min(1,Math.max(0,(e.clientY-r.top)/r.height))))});
for(const t of['pointerup','pointercancel'])addEventListener(t,e=>{off(e.pointerId);kup(e.pointerId)});
// two fingers are for two pads, never for zooming (iPhones ignore the viewport line)
for(const t of['gesturestart','gesturechange'])document.addEventListener(t,e=>e.preventDefault(),{passive:false});
document.addEventListener('touchmove',e=>{if(e.touches.length>1)e.preventDefault()},{passive:false});$('pads').addEventListener('touchstart',e=>e.preventDefault(),{passive:false});
addEventListener('blur',()=>{Object.keys(on).forEach(k=>off(k));Object.keys(kd).forEach(kup)});addEventListener('contextmenu',e=>e.preventDefault());
all('[data-b]').forEach(b=>b.onclick=()=>{bank=+b.dataset.b;keep('bank',bank);label()});$('full').onclick=()=>{full^=1;label()};$('lev').onclick=()=>{lev^=1;label()};$('hold').onclick=()=>{latch^=1;if(!latch)free();label()};
// ---- a PC keyboard: four rows are the pads, arrows and Esc walk the menus
const PK='zxcvasdfqwer1234',GO={ArrowLeft:4,ArrowRight:0,Escape:5,Enter:21,Backspace:9};
addEventListener('keydown',e=>{if(e.ctrlKey||e.metaKey||e.altKey||e.target.tagName=='SELECT')return;const i=PK.indexOf(e.key.toLowerCase());
 if(i>=0){if(!e.repeat)hit('k'+i,i,e.shiftKey?127:100)}else if(e.key=='ArrowUp'||e.key=='ArrowDown'){e.preventDefault();spin(e.key=='ArrowUp'?15:-15)}else if(e.key in GO&&!e.repeat){e.preventDefault();tap(GO[e.key])}});
addEventListener('keyup',e=>{const i=PK.indexOf(e.key.toLowerCase());if(i>=0)off('k'+i)});
// ---- the screen where she dances to what you play
all('[data-s]').forEach(b=>b.onclick=()=>{if(ws.readyState==1)ws.send('show '+b.dataset.s)});all('[data-v]').forEach(b=>b.onclick=()=>{if(ws.readyState==1)ws.send('saver '+b.dataset.v)});$('tap').onpointerdown=e=>{e.preventDefault();if(ws.readyState==1)ws.send('tap')};
// ---- tabs, XY
const tab=t=>{document.body.dataset.t=t;keep('tab',t);all('#tabs button').forEach(b=>b.classList.toggle('l',b.dataset.t==t))};all('#tabs button').forEach(b=>b.onclick=()=>tab(b.dataset.t));tab(['keys','xy'].includes(keep('tab'))?keep('tab'):'pads');
for(const[k,n]of CC){$('cx').add(new Option(n,k));$('cy').add(new Option(n,k))}$('cx').value=keep('cx')||103;$('cy').value=keep('cy')||104;
const lab=()=>{$('lx').textContent=$('cx').selectedOptions[0].text+' \u2192';$('ly').textContent='\u2191 '+$('cy').selectedOptions[0].text};
$('cx').onchange=$('cy').onchange=()=>{last={};keep('cx',$('cx').value);keep('cy',$('cy').value);lab()};lab();$('ch').onchange=()=>keep('ch',$('ch').value);
let hold=null;const xy=$('xy');
function pos(e){const r=xy.getBoundingClientRect(),x=Math.min(1,Math.max(0,(e.clientX-r.left)/r.width)),y=Math.min(1,Math.max(0,(e.clientY-r.top)/r.height));
 $('dot').style.left=x*100+'%';$('dot').style.top=y*100+'%';q[$('cx').value]=Math.round(x*127);q[$('cy').value]=Math.round((1-y)*127)}
xy.onpointerdown=e=>{hold=e.pointerId;xy.setPointerCapture(hold);pos(e)};xy.onpointermove=e=>{if(e.pointerId===hold)pos(e)};xy.onpointerup=xy.onpointercancel=e=>{if(e.pointerId===hold)hold=null};
setInterval(()=>{for(const k in q){if(last[k]!==q[k])tx(0xB0,+k,last[k]=q[k]);delete q[k]}},20);
// ---- the effect above the XY pad: the list and the one that plays from GET /fx, a pick = CC 102 (as on /knobs)
let xn=null,xcur=0,xlast=+(keep('xlast')||0),xhot=0,xbusy=0;
async function xget(n){const r=await fetch('/fx?n='+n),t=await r.text();if(!r.ok)throw Error(t);const b=(t.match(/../g)||[]).map(v=>parseInt(v,16));if(b[0]!=70)throw Error('not yet');return b}
function xon(){const on=xcur>0;$('xo').textContent=on?'ON':'OFF';$('xo').setAttribute('aria-pressed',on);$('xo').classList.toggle('l',on)}
async function xload(){if(xbusy)return;xbusy=1;try{if(!xn){const b=await xget('all'),l=[];for(let i=0;i<b.length;i+=36)l.push(String.fromCharCode(...b.slice(i+23,i+31)).replace(/\0/g,'').trim());if(l.length!=b[2])throw Error('cut short');xn=l;$('xe').replaceChildren(...l.map((n,i)=>new Option(i?n:'No effect',i)))}
 const b=await xget(0);if(Date.now()-xhot>1500){xcur=b[1];if(b[1])xlast=b[1];$('xe').value=b[1]}$('xe').disabled=$('xo').disabled=0;xon()}
 catch(e){xn=null;$('xe').replaceChildren(new Option('Effect: waiting for the S2000'));$('xe').disabled=$('xo').disabled=1}finally{xbusy=0}}
function xset(n){if(!xn)return;xhot=Date.now();xcur=n;if(n){xlast=n;keep('xlast',n)}$('xe').value=n;xon();tx(0xB0,102,Math.ceil(n*128/xn.length))}
$('xe').onchange=()=>xset(+$('xe').value);$('xo').onclick=()=>xset(xcur?0:(xlast||1));
setInterval(()=>{if(document.body.dataset.t=='xy'&&!document.hidden)xload()},1500);
$('view').onclick=()=>{if(ws.readyState==1)ws.send('view')};$('upd').onclick=()=>location='/update';$('snd').onclick=()=>location='/sounds';$('knb').onclick=()=>location='/knobs';$('bmx').onclick=()=>location='/mods';$('ban').onclick=()=>location='/analog';$('bjn').onclick=()=>location='/juno';$('b303').onclick=()=>location='/303';$('bdr').onclick=()=>location='/drums';$('bsc').onclick=()=>location='/scope';$('bsp').onclick=()=>location='/space';
</script><script src=/rs.js></script></html>)HTML";
