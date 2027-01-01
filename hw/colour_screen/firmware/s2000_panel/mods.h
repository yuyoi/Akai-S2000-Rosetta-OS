// The page /mods. Made by build.ps1 from hw/colour_screen/page_mods/page_mods.html: change that one, not this.
#pragma once
static const char PAGEMODS[] PROGMEM = R"PMODS(<!doctype html><html lang=en><meta charset=utf-8><script>try{if(!/full/.test(location.search)&&!(window.CSS&&CSS.supports&&CSS.supports('display','grid')&&window.Promise&&window.fetch))location.replace('/lite')}catch(e){}</script>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#141516"><title>S2000 mod matrix</title>
<style>
/* The mod matrix (Looney Tuney + OG SYSTEMs, 12-22). The S2000 already has 14 routes in every program: a source (wheel, LFO,
   envelope, velocity...) and an amount into pitch, filter, volume, pan or LFO 1. Its own screen spreads them over a dozen pages;
   here they are one grid. Akai's own SysEx through POST /sx (sx.h), the bytes as the stock EDIT pages show them (emulator, 12-22). */
*{box-sizing:border-box}body{margin:0 auto;padding:14px 14px 110px;background:#15131f;color:#eceaf6;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:600px}
h1{font-size:20px;margin:0;letter-spacing:-.4px}header{display:flex;align-items:center;justify-content:space-between;margin-bottom:10px}#rsslot{margin:0 14px 0 auto}a{color:#b9a5ff;padding:10px 0}
h2{font-size:13px;letter-spacing:1px;text-transform:uppercase;color:#9d97b8;margin:22px 0 4px}
button,select{font:inherit;color:inherit;border:0;border-radius:7px;background:#2c2841;padding:12px;min-height:48px}button:disabled,select:disabled{opacity:.4}
button:focus-visible,select:focus-visible,input:focus-visible{outline:2px solid #fff;outline-offset:2px}
.pick{display:grid;grid-template-columns:1fr 1fr;gap:8px}.pick #p{grid-column:1/3}
#s{min-height:22px;margin:10px 0 0;font-weight:500;color:#9d97b8}#s.bad{color:#ff9b8a}
.hint{font-weight:500;color:#9d97b8;font-size:13px;margin:2px 0 6px}
/* the grid: a row per route, a column per source */
#mx{display:grid;grid-template-columns:70px repeat(14,minmax(0,1fr));gap:2px;margin-top:6px;font-size:10px;touch-action:manipulation}
#mx span{display:flex;align-items:center;justify-content:center;min-height:30px;color:#9d97b8}
#mx .d{justify-content:flex-start;font-size:12px;color:#eceaf6;cursor:pointer}#mx .t{writing-mode:vertical-rl;transform:rotate(180deg);min-height:44px;font-size:10px}
#mx .c{background:#201d30;border-radius:4px;cursor:pointer}#mx .c.no{background:#18161f;cursor:default}
#mx .c i{display:block;border-radius:50%;background:#7dffb0}#mx .c i.n{background:#ffb86b}#mx .c i.z{background:none;border:2px solid #6b4be8;width:12px!important;height:12px!important}
.f{display:grid;grid-template-columns:96px 1fr 44px;gap:10px;align-items:center;min-height:46px}.f output{text-align:right;font-variant-numeric:tabular-nums}.f.new output{color:#ffb86b}
.r{display:grid;grid-template-columns:96px 1fr;gap:10px;align-items:center;margin-top:6px}.r select{min-height:40px;padding:8px}
.r+.f{margin-top:-4px}.off{opacity:.55}
input[type=range]{width:100%;height:44px;margin:0;background:#0000;accent-color:#6b4be8;touch-action:pan-y}
.quick{display:grid;grid-template-columns:1fr 1fr 1fr;gap:8px}.quick.q4{grid-template-columns:repeat(4,1fr)}@media(max-width:350px){.quick.q4{grid-template-columns:1fr 1fr}}.quick small{display:block;font-weight:500;color:#9d97b8;font-size:12px}
#k{position:fixed;left:0;right:0;bottom:0;display:flex;gap:4px;padding:8px 8px calc(8px + env(safe-area-inset-bottom));background:#0d0b15;touch-action:none;-webkit-user-select:none;user-select:none}
#k button{flex:1;padding:0;min-height:62px;background:#eceaf6;color:#15131f;border-radius:5px}#k button.d{background:#6b4be8;color:#fff}
/* SKIN (12-23): the look of /303 and /analog, Roland 1982 + the S2000: brushed silver, black print, grey keys, black windows. Only colours and shapes. */
html{background:#c9cdd1}
body{--print:#121315;color:var(--print);font-weight:700;letter-spacing:.2px;min-height:100vh;max-width:none;
 background:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='600' height='200'%3E%3Cfilter id='n' x='0' y='0' width='1' height='1'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.006 .75' numOctaves='3' stitchTiles='stitch'/%3E%3CfeColorMatrix values='0 0 0 0 .1 0 0 0 0 .11 0 0 0 0 .13 0 0 0 1.1 -.4'/%3E%3C/filter%3E%3Crect width='600' height='200' filter='url(%23n)'/%3E%3C/svg%3E"),
 linear-gradient(103deg,#dfe2e5,#f6f7f8 14%,#ccd0d4 30%,#eceef0 46%,#bcc1c6 63%,#e8eaec 80%,#c6cacf);background-attachment:fixed}
body>*{max-width:600px;margin-left:auto;margin-right:auto}
header{max-width:none;margin:-14px -14px 14px;padding:7px max(14px,calc(50% - 286px));background:#141516;color:#e4e6e8;box-shadow:0 1px 0 #fff}
h1{font:italic 700 19px Georgia,"Times New Roman",serif;letter-spacing:0}
header a{display:inline-flex;align-items:center;height:28px;padding:0 10px;color:#e4e6e8;background:#222427;border:1px solid #74777a;border-radius:2px;text-decoration:none;font-size:11px;letter-spacing:1px;text-transform:uppercase}
a{color:var(--print)}
h2{color:var(--print);font-size:12px;letter-spacing:2px;text-transform:uppercase;border-bottom:1.5px solid var(--print);padding-bottom:4px}
/* keys: grey rubber with a light edge; pressed = lit */
button,summary,label.b{color:var(--print);border-radius:3px;background:linear-gradient(#f4f5f6,#d3d6d9 30%,#aeb3b8);box-shadow:inset 0 1px 0 #fff,inset 1px 0 0 #fff9,0 0 0 1px #2a2c2f,0 2px 3px #0007;letter-spacing:.5px}
button:active{background:#a3a8ad;box-shadow:inset 0 2px 3px #0006,0 0 0 1px #333}
button[aria-pressed=true],details[open] summary,.two .l{color:var(--print);background:linear-gradient(#fff,#f0939f);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 0 10px 1px #ff2d4699}
.go,label.b{color:var(--print);background:linear-gradient(#fff,#a8e6b9);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 2px 3px #0007,0 0 10px 1px #1fca4f66}
button small,.quick small{color:#3a3d41}
/* windows: black glass, amber like the drum machine */
select,input[type=text],input:not([type]),#name,li input{color:#ffb547;background:#0b0906;border:0;border-radius:3px;box-shadow:inset 0 0 0 1px #000,inset 0 2px 6px #000,0 1px 0 #fff9;font-family:Consolas,"Courier New",monospace;font-weight:400}
select{-webkit-appearance:none;appearance:none;padding-right:28px;background:#0b0906 url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='10' height='6'%3E%3Cpath d='M0 0h10L5 6z' fill='%23ffb547'/%3E%3C/svg%3E") no-repeat right 10px center}
li input{background:#0b0906;color:#ffb547}
.f output{color:#ffb547;background:#0b0906;border-radius:3px;padding:6px 4px;box-shadow:inset 0 0 0 1px #000;font:400 14px Consolas,"Courier New",monospace}.f.new output{color:#ff6a7c}
/* faders: a black slot and a silver cap with a line */
input[type=range]{-webkit-appearance:none;appearance:none;background:none}
input[type=range]::-webkit-slider-runnable-track{height:6px;border-radius:3px;background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
input[type=range]::-moz-range-track{height:6px;border-radius:3px;background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:20px;height:32px;margin-top:-13px;border-radius:3px;border:0;background:linear-gradient(90deg,#9aa0a5,#f4f5f6 30%,#c8ccd0 46%,#0b0c0d 47%,#0b0c0d 53%,#c8ccd0 54%,#eef0f1 70%,#8d9398);box-shadow:0 0 0 1px #111,0 3px 4px #0008}
input[type=range]::-moz-range-thumb{width:20px;height:32px;border-radius:3px;border:0;background:linear-gradient(90deg,#9aa0a5,#f4f5f6 30%,#c8ccd0 46%,#0b0c0d 47%,#0b0c0d 53%,#c8ccd0 54%,#eef0f1 70%,#8d9398);box-shadow:0 0 0 1px #111,0 3px 4px #0008}
input[type=range]:disabled{opacity:.45}
input[type=checkbox]{accent-color:#121315}
#s,#xs,#gs,.hint,small,li i{color:#3a3d41}#s.bad,#xs.bad,#w.x,li button{color:#b3001b}#s.ok{color:#0a7d32}
li{border-bottom-color:#0003}#bar{background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}#bar b{background:linear-gradient(90deg,#1fca4f,#a8ffbf)}
/* the keys at the bottom: a black strip, white keys, a red lamp when played */
#k{max-width:none;background:#141516;box-shadow:0 -1px 0 #fff}
#k button{color:#121315;background:linear-gradient(#fff,#e6e8ea 80%,#c9cdd1);box-shadow:inset 0 -3px 0 #b3b8bd,0 0 0 1px #000;border-radius:0 0 4px 4px}
#k button.d{color:#fff;background:linear-gradient(#ffb3bd,#ff2d46);box-shadow:0 0 0 1px #000,0 0 12px 2px #ff2d4699}
/* the mod matrix on black glass, LED dots */
#mx{background:#191a1b;padding:6px;border-radius:3px;box-shadow:inset 0 0 0 1px #000,0 1px 0 #fff7}
#mx span{color:#9fa3a8}#mx .d{color:#e4e6e8}#mx .c{background:#2a2c2f}#mx .c.no{background:#1e1f21}
/* a phone upright: the links get a row of their own */
@media(max-width:460px){header{flex-wrap:wrap}h1{flex:1 0 calc(100% - 160px)}header a{flex:1;justify-content:center;margin-top:7px}}
#mx .c i{background:#3ddc84;box-shadow:0 0 6px #3ddc84}#mx .c i.n{background:#ffb300;box-shadow:0 0 6px #ffb300}#mx .c i.z{background:none;border-color:#e4e6e8;box-shadow:none}
</style>
<header><h1>Mod matrix</h1><span id=rsslot></span><a href="/analog">Analog</a>&nbsp;&nbsp;<a href="/knobs">Knobs</a>&nbsp;&nbsp;<a href="/">Pads</a></header>
<div class=pick><select id=p aria-label=Program disabled></select><select id=g aria-label=Keygroup disabled></select><button id=u disabled>Undo all</button></div>
<p id=s role=status>Asking the S2000...</p>
<h2>Quick starts</h2>
<div class=quick><button id=q0 disabled>Wobble<small>LFO 2 into the filter</small></button><button id=q1 disabled>Wah<small>Mod wheel into the filter</small></button><button id=q2 disabled>Auto pan<small>LFO 2 into pan</small></button></div><h2>SPACE movers</h2><p class=hint>OG SYSTEMs' idea: the things that move on the SPACE page, made by the S2000's own LFOs, so they keep moving with no phone.</p><div class="quick q4"><button id=q3 disabled>&#x2708;&#xFE0F; Plane<small>across, pitch drops away</small></button><button id=q4 disabled>&#x1F681; Drone<small>buzz, drifts about</small></button><button id=q5 disabled>&#x1F409; Dragon<small>big swoops, wings in the filter</small></button><button id=q6 disabled>&#x1F40B; Whale<small>slow, deep, breathing</small></button></div>
<h2>Routes</h2>
<p class=hint>Tap a square: that source goes into that route. Tap it again: off. Green = up, orange = down, ring = routed at 0.</p>
<div id=mx role=grid aria-label="Mod matrix"></div>
<div id=rows></div>
<script>
// ---- AKAI (the same as /knobs)
const AK='0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.',two=v=>[v&127,v>>7],nibs=b=>b.flatMap(v=>[v&15,v>>4]);
const toHex=b=>b.map(x=>x.toString(16).padStart(2,0)).join(''),fromHex=s=>(s.match(/../g)||[]).map(x=>parseInt(x,16));
const msg=(ch,op,...a)=>[0xF0,0x47,ch,op,0x48,...a,0xF7];
const split=b=>{const r=[];let m=null;for(const x of b){if(x==0xF0)m=[];if(m)m.push(x);if(x==0xF7&&m){r.push(m);m=null}}return r};
const part=(ch,op,item,kg,at,n)=>msg(ch,op,...two(item),kg,...two(at),...two(n));
const put=(ch,op,item,kg,at,b)=>msg(ch,op,...two(item),kg,...two(at),...two(b.length),...nibs(b));
const piece=(m,n)=>{const d=m.slice(12,-1);if(d.length!=2*n)throw Error('The answer was cut short');return Array.from({length:n},(_,i)=>d[2*i]|d[2*i+1]<<4)};
const names=m=>Array.from({length:m[5]|m[6]<<7},(_,k)=>m.slice(7+12*k,19+12*k).map(c=>AK[c]||' ').join('').trim());
// the S2000's sources, in its own order (stock OS: No Srce, Modwhl, Bend, Press., Externl, Veloc., Keybrd, Lfo1, Lfo2, Env1, Env2, !Modwhl, !Bend, !Extern, Env3)
const SRC=['Off','Mod wheel','Bend','Aftertouch','External','Velocity','Key','LFO 1','LFO 2','Env 1','Env 2','Mod wheel, upside down','Bend, upside down','External, upside down','Env 3'];
const SAB=['','WHEEL','BEND','AFTER','EXT','VELO','KEY','LFO1','LFO2','ENV1','ENV2','-WHEEL','-BEND','-EXT','ENV3'];
// a route: group, name, source byte in the program (null = always LFO 1), amount in the program (h) or each keygroup (k), its byte. Amounts -50..+50.
const RT=[['Pitch','Vibrato',null,'k',0x96],['Pitch','Pitch',0x57,'k',0x9A],
['Filter','Filter 1',0x54,'k',0x97],['Filter','Filter 2',0x55,'k',0x98],['Filter','Filter 3',0x56,'k',0x99],
['Volume','Volume 1',0x4F,'h',0x5C],['Volume','Volume 2',0x50,'h',0x5D],['Volume','Volume 3',0x58,'k',0x9B],
['Pan','Pan 1',0x4C,'h',0x59],['Pan','Pan 2',0x4D,'h',0x5A],['Pan','Pan 3',0x4E,'h',0x5B],
['Changes LFO 1','LFO 1 speed',0x51,'h',0x5E],['Changes LFO 1','LFO 1 depth',0x52,'h',0x5F],['Changes LFO 1','LFO 1 delay',0x53,'h',0x60]];
// the knobs that go with them: group, label, h/k, byte, lowest, highest (w = a wave)
const KN=[['Filter','Cutoff','k',7,0,99],['Filter','Resonance','k',0x95,0,15],
['LFO 1','Wave','h',0x61,0,3,'w'],['LFO 1','Speed','h',0x21,0,99],['LFO 1','Depth','h',0x22,0,99],['LFO 1','Delay','h',0x23,0,99],['LFO 1','Mod wheel','h',0x24,0,99],
['LFO 2','Wave','h',0x62,0,3,'w'],['LFO 2','Speed','h',0x1D,0,99],['LFO 2','Depth','h',0x1E,0,99],['LFO 2','Delay','h',0x1F,0,99]];
const WAVES=['Triangle','Saw','Square','Random'];
const HP=[0x1D,70],KP=[[7,1],[0x95,11]];                              // what is read: program 1D..62 (has 2A = keygroups), keygroup 07 and 95..9F
const sgn=v=>v>127?v-256:v,byte=v=>v&255,lim=(v,a,b)=>Math.max(a,Math.min(b,v));
// ---- END OF AKAI
const $=i=>document.getElementById(i),say=(t,bad)=>{$('s').textContent=t;$('s').className=bad?'bad':''};
let ch=0,was=null,now=null,item=0,busy=0,want={},gen=0;const copy=o=>JSON.parse(JSON.stringify(o));
const keep=(k,v)=>{try{return v===undefined?localStorage[k]:localStorage[k]=v}catch(e){}};
let line=Promise.resolve();
const ask=ms=>line=line.catch(()=>0).then(async()=>{const r=[];for(let i=0;i<ms.length;i+=24){const p=ms.slice(i,i+24);
 const c=new AbortController(),t=setTimeout(()=>c.abort(),15000);let a,x;try{a=await fetch('/sx',{method:'POST',headers:{'Content-Type':'text/plain'},body:toHex(p.flat()),signal:c.signal});x=await a.text()}catch(e){throw Error('The panel is gone')}finally{clearTimeout(t)}
 if(!a.ok)throw Error(x);const s=split(fromHex(x));if(s.length!=p.length)throw Error('An answer is missing');r.push(...s)}
 for(const m of r)if(m[3]==0x16&&m[5])throw Error('The S2000 said no.');return r});
// Who it is: name, number, keygroups. Its place in the S2000's list changes with every load and every deleted program, and a place past the end answers with the LAST one: look before a change.
const WHO=[3,40],who=m=>piece(m,WHO[1]).filter((_,x)=>x<13||x==39)+'';let okAt=0;
async function sure(){if(Date.now()-okAt<2000)return;const id=now&&now.id,t=$('p').selectedOptions[0].text,at=async i=>who((await ask([part(ch,0x27,i,0,...WHO)]))[0]);
 if(await at(item)!==id){const k=await list(t);if(k<0)throw Error(bare(t)+" isn't in the S2000 any more.");if([...$('p').options].filter(o=>o.text==t).length!=1||await at(k)!==id)throw Error("The programs in the S2000 have changed. This is what it has now.");item=k}
 okAt=Date.now()}
async function readProg(i){const[w,a]=await ask([part(ch,0x27,i,0,...WHO),part(ch,0x27,i,0,...HP)]),s={id:who(w),h:{},k:[]};piece(a,HP[1]).forEach((v,x)=>s.h[HP[0]+x]=v);okAt=Date.now();
 const n=s.h[0x2A],q=[];for(let k=0;k<n;k++)for(const[o,c]of KP)q.push(part(ch,0x29,i,k,o,c));const b=await ask(q);
 for(let k=0;k<n;k++){s.k[k]={};KP.forEach(([o,c],j)=>piece(b[k*KP.length+j],c).forEach((v,x)=>s.k[k][o+x]=v))}return s}
// which keygroups a change goes to, and what the page shows for a keygroup byte (the first of them)
const kgs=()=>{const g=+$('g').value;return now.k.map((_,i)=>i).filter(i=>g<0||i==g)},kv=(s,at)=>s.k[kgs()[0]][at];
const srcOf=(s,r)=>r[2]==null?7:s.h[r[2]],amtOf=(s,r)=>sgn(r[3]=='h'?s.h[r[4]]:kv(s,r[4])),knOf=(s,f)=>f[2]=='h'?s.h[f[3]]:kv(s,f[3]);
// the messages for one change; now follows. A keygroup byte moves every chosen keygroup by the same step, so a kit keeps its differences.
function change(c){const out=[],h=(at,v)=>{if(now.h[at]!==v){now.h[at]=v;out.push(put(ch,0x28,item,0,at,[v]))}},k=(at,v,lo,hi,signed)=>{const f=x=>signed?sgn(x):x,d=v-f(kv(now,at));
  if(d)for(const i of kgs()){const x=byte(lim(f(now.k[i][at])+d,lo,hi));if(now.k[i][at]!==x){now.k[i][at]=x;out.push(put(ch,0x2A,item,i,at,[x]))}}},
  peak=()=>now.k.forEach((o,i)=>{if(!o[0x9C]&&!o[0x9E])for(const at of[0x9C,0x9E]){o[at]=99;out.push(put(ch,0x2A,item,i,at,[99]))}});      // only the keygroups whose ENV 2 is flat
 if(c.t=='s'){h(RT[c.i][2],c.v);if(c.v==10)peak()}     // ENV 2 out of an S1000 load is flat: give it its peak (as /analog)
 else if(c.t=='a'){const r=RT[c.i];r[3]=='h'?h(r[4],byte(lim(c.v,-50,50))):k(r[4],c.v,-50,50,1)}
 else{const f=KN[c.i];f[2]=='h'?h(f[3],lim(c.v,f[4],f[5])):k(f[3],c.v,f[4],f[5],0)}
 return out}
// every byte back to how it was read
const undoMsgs=()=>{const out=[];for(const at in was.h)if(was.h[at]!==now.h[at])out.push(put(ch,0x28,item,0,+at,[was.h[at]]));
 was.k.forEach((o,i)=>{for(const at in o)if(o[at]!==now.k[i][at])out.push(put(ch,0x2A,item,i,+at,[o[at]]))});return out};
// ---- the page
let gh='<span></span>'+SAB.slice(1).map(t=>`<span class=t>${t}</span>`).join('');
RT.forEach((r,i)=>{gh+=`<span class=d data-r=${i}>${r[1]}</span>`;for(let s=1;s<15;s++)gh+=`<span class="c${r[2]==null&&s!=7?' no':''}" role=gridcell data-r=${i} data-s=${s} aria-label="${SRC[s]} into ${r[1]}"><i></i></span>`});
$('mx').innerHTML=gh;
let rh='',grp='';const head=g=>{if(g!=grp){grp=g;rh+=`<h2>${g}</h2>`;if(g=='Filter')rh+='<p class=hint>A filter route is heard when the cutoff is below 99.</p>';}};
const slider=(id,lab,lo,hi)=>`<div class=f><label for=${id}>${lab}</label><input type=range id=${id} min=${lo} max=${hi} disabled><output></output></div>`;
const knobsOf=g=>KN.forEach((f,i)=>{if(f[0]==g)rh+=f[6]=='w'?`<div class=r><label for=n${i}>${f[1]}</label><select id=n${i} disabled>${WAVES.map((w,j)=>`<option value=${j}>${w}</option>`).join('')}</select></div>`:slider('n'+i,f[1],f[4],f[5])});
RT.forEach((r,i)=>{head(r[0]);if(r[0]=='Filter'&&r[1]=='Filter 1')knobsOf('Filter');
 rh+=`<div class=r id=w${i}><label for=s${i}>${r[1]}</label><select id=s${i} disabled>${r[2]==null?'<option value=7>LFO 1, always</option>':SRC.map((t,s)=>`<option value=${s}>${t}</option>`).join('')}</select></div>`+slider('a'+i,'Amount',-50,50)});
rh+='<h2>LFO 1</h2><p class=hint>LFO 1 is silent until its Depth or the mod wheel is up.</p>';knobsOf('LFO 1');rh+='<h2>LFO 2</h2>';knobsOf('LFO 2');$('rows').innerHTML=rh;
const sign=v=>v>0?'+'+v:''+v;
function show(){if(!now)return;RT.forEach((r,i)=>{const s=srcOf(now,r),a=amtOf(now,r),sl=$('a'+i),se=$('s'+i);se.value=s;se.disabled=r[2]==null;
  if(want['a'+i]===undefined)sl.value=a;sl.nextSibling.value=sign(+sl.value);sl.disabled=0;sl.parentNode.classList.toggle('new',a!=amtOf(was,r)||s!=srcOf(was,r));
  $('w'+i).classList.toggle('off',!s||!a);sl.parentNode.classList.toggle('off',!s||!a);
  document.querySelectorAll(`#mx .c[data-r="${i}"]`).forEach(c=>{const on=+c.dataset.s==s,e=c.firstChild,px=on&&a?8+Math.round(Math.abs(a)/50*12):0;
   e.className=on&&!a?'z':a<0?'n':'';e.style.width=e.style.height=px+'px';c.setAttribute('aria-selected',on)})});
 KN.forEach((f,i)=>{const e=$('n'+i),v=knOf(now,f);if(want['n'+i]===undefined)e.value=v;if(e.nextSibling)e.nextSibling.value=e.value;e.disabled=0;(e.closest('.f')||e.parentNode).classList.toggle('new',v!=knOf(was,f))});
 $('u').disabled=!undoMsgs().length;for(let q=0;q<QS.length;q++)$('q'+q).disabled=0}
async function pump(){if(busy)return;busy=1;const mine=gen;try{for(let w;mine==gen&&Object.keys(want).length;){await sure();if(mine!=gen||(w=Object.keys(want)[0])===undefined)break;const c=want[w],before=copy(now),m=change(c);
  if(m.length)try{await ask(m)}catch(e){now=before;throw e}if(want[w]===c)delete want[w];if(mine==gen)show()}if(mine==gen&&was)say('You hear it on the next note. Nothing is saved to disk.')}
 catch(e){if(mine==gen){want={};say(e.message,1);openProg(1)}}finally{busy=0;if(Object.keys(want).length)pump()}}
const go=(w,c)=>{want[w]=c;pump()};
RT.forEach((r,i)=>{$('s'+i).onchange=()=>go('s'+i,{t:'s',i,v:+$('s'+i).value});$('a'+i).oninput=()=>{const v=+$('a'+i).value;$('a'+i).nextSibling.value=sign(v);go('a'+i,{t:'a',i,v})}});
KN.forEach((f,i)=>{const e=$('n'+i);e[f[6]=='w'?'onchange':'oninput']=()=>{if(e.nextSibling)e.nextSibling.value=e.value;go('n'+i,{t:'n',i,v:+e.value})}});
// a square: that source into that route (with some amount if it had none), the same square again: off
const route=(i,s,a)=>{const r=RT[i];if(r[2]!=null)want['s'+i]={t:'s',i,v:s};if(a!==undefined)want['a'+i]={t:'a',i,v:a};pump()};
$('mx').onclick=e=>{const c=e.target.closest('.c'),d=e.target.closest('.d');if(d){$('w'+d.dataset.r).scrollIntoView({behavior:'smooth',block:'center'});return}
 if(!c||!now||c.classList.contains('no'))return;const i=+c.dataset.r,s=+c.dataset.s,r=RT[i],a=amtOf(now,r);
 if(r[2]==null){route(i,7,a?0:25);return}if(srcOf(now,r)==s){route(i,0);return}route(i,s,a?undefined:25)};
// quick starts: a route that is free gets it, else the named one
const QS=[()=>{route(3,8,-30);if(knOf(now,KN[8])<20)go('n8',{t:'n',i:8,v:55});if(knOf(now,KN[9])<60)go('n9',{t:'n',i:9,v:99});if(knOf(now,KN[0])>85)go('n0',{t:'n',i:0,v:70})},
 ()=>{route(2,1,40);if(knOf(now,KN[0])>70)go('n0',{t:'n',i:0,v:50})},
 ()=>{route(8,8,50);if(knOf(now,KN[8])<20)go('n8',{t:'n',i:8,v:35});if(knOf(now,KN[9])<60)go('n9',{t:'n',i:9,v:99})},
// SPACE movers: LFO 2 (triangle or random) moves pan, pitch, filter and loudness together; Drone's buzz is LFO 1 on the vibrato
 ()=>{setKn(7,0);setKn(8,10);setKn(9,99);route(8,8,50);route(1,8,-4)},
 ()=>{setKn(2,0);setKn(3,72);setKn(4,35);route(0,7,8);setKn(7,3);setKn(8,30);setKn(9,99);route(8,8,30);route(5,8,10)},
 ()=>{setKn(7,0);setKn(8,14);setKn(9,99);route(8,8,50);route(3,8,25);route(5,8,15)},
 ()=>{setKn(7,0);setKn(8,4);setKn(9,99);route(1,8,5);route(3,8,20);route(8,8,25)}];
function setKn(i,v){go('n'+i,{t:'n',i,v})}
QS.forEach((f,q)=>$('q'+q).onclick=()=>{if(now)f()});
async function openProg(quiet){const mine=++gen;want={};item=+$('p').value;keep('prog',$('p').selectedOptions[0].text);
 document.querySelectorAll('#rows input,#rows select,.quick button').forEach(e=>e.disabled=1);$('u').disabled=$('g').disabled=1;if(!quiet)say('Reading the routes...');
 try{const s=await readProg(item);if(mine!=gen)return;if(!s.k.length)throw Error('This program has no keygroups.');was=s;now=copy(s);
  $('g').replaceChildren(new Option(s.k.length>1?`All ${s.k.length} keygroups`:'1 keygroup',-1),...(s.k.length>1?s.k.map((_,i)=>new Option('Only keygroup '+(i+1),i)):[]));$('g').disabled=s.k.length<2;show();
  if(!quiet)say('Select the same program on the S2000 to hear it. The keys below play it.')}
 catch(e){if(mine==gen)say(e.message,1)}}
$('p').onchange=()=>openProg();$('g').onchange=()=>show();
$('u').onclick=async()=>{const mine=gen;want={};$('u').disabled=1;try{await sure();if(mine!=gen)return;await ask(undoMsgs());now=copy(was);show();say('Back to how it was.')}catch(e){say(e.message,1);openProg(1)}};
const bare=t=>t.replace(/^\d+\s+/,'');
// the S2000's programs into the menu. t = the one to pick: by number and name, else by name. -1 = it isn't there, the first one is picked
async function list(t){const l=names((await ask([msg(ch,2)]))[0]);if(!l.length)throw Error('No programs in memory yet. Load a sound first.');const no=(await ask(l.map((_,i)=>part(ch,0x27,i,0,15,1)))).map(m=>piece(m,1)[0]+1);
 $('p').replaceChildren(...l.map((n,i)=>new Option(no[i]+'  '+n,i)));const o=[...$('p').options];let k=o.findIndex(x=>x.text==t);if(k<0&&t)k=o.findIndex(x=>bare(x.text)==bare(t));$('p').value=Math.max(0,k);return k}
async function start(){try{try{await list(keep('prog'))}catch(e){throw/No answer/.test(e.message)?Error('The S2000 is there, but SysEx gets no answer. Set its exclusive channel to 1 in GLOBAL.'):e}$('p').disabled=0;openProg()}
 catch(e){say(e.message+' Trying again.',1);setTimeout(start,3000)}}
// ---- one octave, so you can hear it
let ws;const held={},mc=()=>Math.max(0,Math.min(15,+(keep('ch')||0))),tx=(s,n,v)=>{if(ws&&ws.readyState==1)ws.send(new Uint8Array([s|mc(),n,v]))};
(function wsgo(){try{ws=new WebSocket('ws://'+location.hostname+':81/');ws.onclose=()=>setTimeout(wsgo,1500)}catch(e){}})();
const kb=document.createElement('div');kb.id='k';document.body.append(kb);
['C','D','E','F','G','A','B','C'].forEach((t,i)=>{const b=document.createElement('button'),n=48+[0,2,4,5,7,9,11,12][i];b.textContent=t;kb.append(b);const off=()=>{if(held[i]){held[i]=0;tx(0x80,n,0);b.classList.remove('d')}};
 b.onpointerdown=e=>{e.preventDefault();b.setPointerCapture(e.pointerId);held[i]=1;tx(0x90,n,100);b.classList.add('d')};b.onpointerup=b.onpointercancel=off;addEventListener('blur',off)});kb.oncontextmenu=e=>e.preventDefault();
start();
</script><script src=/rs.js></script></html>
)PMODS";
