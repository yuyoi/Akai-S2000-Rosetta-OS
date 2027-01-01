// The page /sounds: pick sounds on the phone, they become a drum kit (or a keyboard sound) on the drive, and the S2000 loads it.
// Everything Akai is made in the browser: 44.1 kHz mono samples, the program, the folder. Layout as in tools/hdisk.py.
#pragma once
static const char SOUNDS[] PROGMEM = R"HTML(<!doctype html><html lang=en><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#141516"><title>S2000 sounds</title>
<style>*{box-sizing:border-box}body{margin:0 auto;padding:14px 14px 40px;background:#15131f;color:#eceaf6;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:560px}
h1{font-size:20px;margin:0;letter-spacing:-.4px}header{display:flex;align-items:center;justify-content:space-between;margin-bottom:14px}a{color:#b9a5ff;padding:10px 0}
button,input,label.b{font:inherit;color:inherit;border:0;border-radius:7px;background:#2c2841;padding:13px;min-height:48px}button:disabled{opacity:.4}
label.b,.go{display:block;width:100%;text-align:center;background:#6b4be8;color:#fff;font-size:17px;padding:17px;cursor:pointer}label.b input{position:absolute;opacity:0;width:1px;height:1px}label.b:focus-within,button:focus-visible,input:focus-visible{outline:2px solid #fff;outline-offset:2px}
.two{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin:12px 0}.two .l{background:#eceaf6;color:#15131f}
ul{list-style:none;padding:0;margin:10px 0}li{display:grid;grid-template-columns:40px 1fr auto 48px;gap:8px;align-items:center;border-bottom:1px solid #2c2841;padding:5px 0}li i{color:#9d97b8;font-style:normal;font-weight:500;font-size:13px}li input{width:100%;background:#0000;padding:8px 4px;text-transform:uppercase}li button{background:#0000;color:#ff9b8a}
#name{width:100%;text-transform:uppercase;margin:4px 0 12px}small{color:#9d97b8;font-weight:500}#bar{height:10px;border-radius:5px;background:#2c2841;overflow:hidden;margin:8px 0 4px}#bar b{display:block;height:100%;width:0;background:#6b4be8}
.c{display:flex;gap:10px;align-items:center;margin:0 0 12px;min-height:44px}.c input{width:24px;height:24px;min-height:0;accent-color:#6b4be8}#s{min-height:44px;margin:12px 0;white-space:pre-line}#s.bad{color:#ff9b8a}#s.ok{color:#7dea9c}#kp{min-height:4.1em;margin:10px 0}h2{font-size:15px;margin:26px 0 0}/* SKIN (12-23): the look of /303 and /analog, Roland 1982 + the S2000: brushed silver, black print, grey keys, black windows. Only colours and shapes. */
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
#s,#xs,#gs,.hint,small,li i{color:#3a3d41}#s.bad,#xs.bad,#w.x,#kp.bad,li button{color:#b3001b}#s.ok,#kp.ok{color:#0a7d32}
li{border-bottom-color:#0003}#bar{background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}#bar b{background:linear-gradient(90deg,#1fca4f,#a8ffbf)}
/* the keys at the bottom: a black strip, white keys, a red lamp when played */
#k{max-width:none;background:#141516;box-shadow:0 -1px 0 #fff}
#k button{color:#121315;background:linear-gradient(#fff,#e6e8ea 80%,#c9cdd1);box-shadow:inset 0 -3px 0 #b3b8bd,0 0 0 1px #000;border-radius:0 0 4px 4px}
#k button.d{color:#fff;background:linear-gradient(#ffb3bd,#ff2d46);box-shadow:0 0 0 1px #000,0 0 12px 2px #ff2d4699}
/* the mod matrix on black glass, LED dots */
#mx{background:#191a1b;padding:6px;border-radius:3px;box-shadow:inset 0 0 0 1px #000,0 1px 0 #fff7}
#mx span{color:#9fa3a8}#mx .d{color:#e4e6e8}#mx .c{background:#2a2c2f}#mx .c.no{background:#1e1f21}
#mx .c i{background:#3ddc84;box-shadow:0 0 6px #3ddc84}#mx .c i.n{background:#ffb300;box-shadow:0 0 6px #ffb300}#mx .c i.z{background:none;border-color:#e4e6e8;box-shadow:none}
</style>
<header><h1>Sounds to the S2000</h1><a href="/">Pads</a></header>
<label class=b>Pick sounds<input type=file id=f multiple accept="audio/*,.wav,.mp3,.m4a,.aac,.ogg,.flac,.aif,.aiff"></label>
<div class=two><button id=kit>One sound per pad</button><button id=keys>Across the keys</button></div>
<ul id=l></ul><label><small>Name on the S2000</small><input id=name maxlength=12 autocomplete=off spellcheck=false></label>
<label class=c><input type=checkbox id=clr>Empty the S2000's memory first</label><button class=go id=go disabled>Send and load</button><p id=s role=status></p>
<h2>On the drive</h2><div id=bar><b></b></div><small id=free></small><p id=kp></p><ul id=v></ul>
<script>
// AKAI. No page in here: test/sounds_test.js runs this part on a PC.
const CL=8192,NC=512,FAT=0x70A,VOL=0xCA,hex=s=>Uint8Array.from(s.match(/../g),x=>parseInt(x,16)),
PT=hex('01000000000000000000000000000000001f01187f00ff630050140000030000003200001e000002000000000000000000000000000000000100000000000a0a0a00000000003200000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000'),KT=hex('020000187f000063000000000063632d00000000006363630000000000000004ffff0a0a0a0a0a0a0a0a0a0a0a0a0000000000000000ffffffff0a0a0a0a0a0a0a0a0a0a0a0a0000000000000000ffffffff0a0a0a0a0a0a0a0a0a0a0a0a0000000000000000ffffffff0a0a0a0a0a0a0a0a0a0a0a0a0000000000000000ffffffff0000000001010000000000000000000000000000'),HT=hex('00020000050d0a1a0f27143419411e4e235b28682d753282378f3c9c41a946b64bc350d055dd5aea5ff7640469116e1e732b78387d458252875f8c6c917996869b93a0a0a5adaabaafc7b4d4b9e1beeec3fbc808cd15d222d72fdc3ce149e656eb63f070f57dfa8aff9704a509b20ebf13cc18d91de622f327002c0d311a36273b344041454e4a5b4f68547559825e8f639c68a96db672c377d07cdd81ea86f78b049011951e9a2b9f38a445a952ae5fb36cb879bd86c293c7a0ccadd1bad6c7dbd4e0e1e5eed5bb2f00');
const clean=s=>s.toUpperCase().replace(/[^0-9A-Z#+\-. ]/g,' ').replace(/ +/g,' ').trim().slice(0,12).trim()||'SOUND';
const enc=s=>Uint8Array.from(s.padEnd(12).slice(0,12),c=>{const i='0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.'.indexOf(c);return i<0?10:i});
const dec=b=>[...b].map(i=>'0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.'[i]||' ').join('').trim();
function sampleFile(name,pcm,root,mode){const n=pcm.length,o=new Uint8Array(192+2*n),d=new DataView(o.buffer);o[0]=3;o[1]=1;o[2]=root;o.set(enc(name),3);o[15]=0x80;o[16]=1;o[19]=mode;
 d.setUint32(22,0x100,true);d.setUint32(26,n,true);d.setUint32(34,n,true);for(let i=0;i<8;i++){d.setUint32(38+12*i,n,true);d.setUint32(44+12*i,Math.min(n,4896),true);d.setUint16(48+12*i,9999,true)}
 o[0x88]=o[0x89]=255;d.setUint16(0x8A,44100,true);for(let i=0;i<n;i++)d.setInt16(192+2*i,pcm[i],true);return o}
function programFile(name,num,groups){const o=new Uint8Array(150*(1+groups.length)),d=new DataView(o.buffer);o.set(PT);d.setUint16(1,150,true);o.set(enc(name),3);o[15]=num;o[0x2A]=groups.length;
 groups.forEach((g,i)=>{const k=150*(i+1);o.set(KT,k);d.setUint16(k+1,i+1<groups.length?k+150:0,true);o[k+3]=g.lo;o[k+4]=g.hi;o.set(enc(g.name),k+34);o[k+46]=0;o[k+47]=127});return o}
const blank=()=>{const h=new Uint8Array(3*CL),d=new DataView(h.buffer);h.set(HT);for(let i=0;i<3;i++)d.setUint16(FAT+2*i,0x4000,true);return h};
const good=h=>h.length>=3*CL&&HT.subarray(0,0xCA).every((x,i)=>h[i]==x);
function volumes(h){const d=new DataView(h.buffer,h.byteOffset),r=[];for(let i=0;i<100;i++){const a=VOL+16*i;if(d.getUint16(a+12,true))r.push({slot:i,name:dec(h.subarray(a,a+12)),type:d.getUint16(a+12,true),dir:d.getUint16(a+14,true)})}return r}
const freeList=h=>{const d=new DataView(h.buffer,h.byteOffset),r=[];for(let c=3;c<NC;c++)if(!d.getUint16(FAT+2*c,true))r.push(c);return r};
const need=files=>2+files.reduce((s,f)=>s+Math.ceil(f.data.length/CL),0);
// adds a folder. h = the first 3 clusters, changed in place. Returns the pieces to write: [{at,data}], neighbours joined
function addVolume(h,name,files){const d=new DataView(h.buffer,h.byteOffset),fr=freeList(h),used=volumes(h).map(v=>v.slot);let slot=0;while(used.includes(slot))slot++;
 if(slot>99)throw Error('100 folders is the limit.');if(need(files)>fr.length)throw Error('The drive is full. Erase something below.');if(files.length>340)throw Error('Too many sounds.');
 const set=(c,v)=>d.setUint16(FAT+2*c,v,true),out=[],dir=new Uint8Array(2*CL),dd=new DataView(dir.buffer),d0=fr.shift(),d1=fr.shift();set(d0,d1);set(d1,0x8000);
 files.forEach((f,i)=>{const n=Math.ceil(f.data.length/CL),cs=fr.splice(0,n),e=24*i;dir.set(enc(f.name),e);dir.set([0,0,6,10,f.type,f.data.length&255,f.data.length>>8&255,f.data.length>>16],e+12);dd.setUint16(e+20,cs[0],true);dd.setUint16(e+22,0x1100,true);
  cs.forEach((c,k)=>{set(c,k+1<n?cs[k+1]:0xC000);const b=new Uint8Array(CL);b.set(f.data.subarray(k*CL,(k+1)*CL));out.push({c,b})})});
 out.push({c:d0,b:dir.subarray(0,CL)},{c:d1,b:dir.subarray(CL)});out.sort((a,b)=>a.c-b.c);
 const a=VOL+16*slot;h.set(enc(name),a);d.setUint16(a+12,3,true);d.setUint16(a+14,d0,true);
 const runs=[];for(const o of out){const l=runs[runs.length-1];if(l&&l.c+l.bs.length==o.c)l.bs.push(o.b);else runs.push({c:o.c,bs:[o.b]})}
 return{slot,pieces:runs.map(r=>{const x=new Uint8Array(r.bs.length*CL);r.bs.forEach((b,i)=>x.set(b,i*CL));return{at:r.c*CL,data:x}})}}
// frees a folder: dir = its folder's bytes (2 clusters, 1 for an S1000 one)
function dropVolume(h,v,dir){const d=new DataView(h.buffer,h.byteOffset),gone=c=>{for(let i=0;i<NC&&c>2&&c<NC;i++){const n=d.getUint16(FAT+2*c,true);d.setUint16(FAT+2*c,0,true);c=n}};
 for(let e=0;e+24<=dir.length;e+=24)if(dir[e+16])gone(dir[e+20]|dir[e+21]<<8);gone(v.dir);h.fill(0,VOL+16*v.slot,VOL+16*v.slot+16)}
// sounds: [{name,pcm}] -> files. kit = one per pad from C1 up, else each sound is a program of its own across the keys
function makeFiles(prog,sounds,kit,num){const seen={},F=[];for(const s of sounds){let n=clean(s.name),k=2;while(seen[n])n=clean(s.name).slice(0,10)+' '+k++;seen[n]=1;F.push({n,pcm:s.pcm})}
 const smp=F.map((f,i)=>({name:f.n,type:0xF3,data:sampleFile(f.n,f.pcm,kit?36+i:60,kit?3:2)}));
 if(kit)return[{name:prog,type:0x70,data:programFile(prog,num,F.map((f,i)=>({name:f.n,lo:36+i,hi:36+i})))},...smp];
 return[...F.map((f,i)=>{const n=F.length>1?f.n:prog;return{name:n,type:0x70,data:programFile(n,num+i,[{name:f.n,lo:24,hi:127}])}}),...smp]}
// mono, no silence in front, as loud as it goes
function tidy(chs){const n=chs[0].length,x=new Float32Array(n);for(const c of chs)for(let i=0;i<n;i++)x[i]+=c[i]/chs.length;let p=0;for(const v of x)p=Math.max(p,Math.abs(v));if(p<1e-4)return new Int16Array(0);
 let a=0;while(Math.abs(x[a])<p*.01)a++;a=Math.max(0,a-32);let z=n;while(z>a+1&&Math.abs(x[z-1])<p*.001)z--;const o=new Int16Array(z-a);for(let i=0;i<o.length;i++)o[i]=Math.round(x[a+i]/p*32000);
 const k=Math.min(64,o.length);for(let i=0;i<k;i++)o[o.length-1-i]=o[o.length-1-i]*i/k;return o}
// END OF AKAI
</script><script>
const $=i=>document.getElementById(i),say=(t,c='')=>{$('s').textContent=t;$('s').className=c},wait=t=>new Promise(r=>setTimeout(r,t));
let S=[],kit=true,H=null,busy=false;
const get=async(at,n)=>{const r=await fetch(`/disk?at=${at}&n=${n}`);if(!r.ok)throw Error('The panel has no drive yet.');return new Uint8Array(await r.arrayBuffer())};
const put=(at,data,tick)=>new Promise((ok,no)=>{const x=new XMLHttpRequest,d=new FormData;d.append('f',new Blob([data]));x.open('POST','/disk?on=1&at='+at);x.setRequestHeader('X-Rosetta','1');x.upload.onprogress=e=>tick&&tick(e.loaded/e.total);
 x.onload=()=>x.status==200?ok():no(Error(x.responseText.trim()));x.onerror=()=>no(Error('Lost the panel. Try again.'));x.send(d)});
const kb=n=>n>1048576?(n/1048576).toFixed(1)+' MB':Math.ceil(n/1024)+' KB';
async function drive(){const r=await fetch('/scsi?on=1');if(!r.ok)throw Error('The drive does not start.');H=await get(0,3*CL);if(!good(H)){const any=H.some(x=>x);H=blank();if(any)say('The drive holds something I can\'t read. Sending will replace it.','bad')}
 const f=freeList(H).length;$('bar').firstChild.style.width=100-100*f/(NC-3)+'%';$('free').textContent=kb(f*CL)+' free of '+kb(NC*CL);
 $('v').replaceChildren(...volumes(H).map(v=>{const l=document.createElement('li'),n=document.createElement('span'),b=document.createElement('button'),a=document.createElement('button');l.style.gridTemplateColumns='1fr auto auto';n.textContent=v.name;a.textContent='Load';a.style.color='#0a7d32';b.textContent='Erase';
  a.onclick=()=>run(()=>load(v));b.onclick=()=>{if(b.dataset.sure){run(()=>erase(v))}else{b.dataset.sure=1;b.textContent='Erase it?';setTimeout(()=>{delete b.dataset.sure;b.textContent='Erase'},3000)}};l.append(n,a,b);return l}));safe()}
// ---- is it safe to switch off? The panel writes the drive to its flash only while nothing plays (store.h)
let asks=0;async function safe(){if(asks||document.hidden)return;asks=1;try{const r=await fetch('/disk'),t=r.ok?await r.text():'',m=t.match(/^disk: (\d+) KB still/),k=/^disk: kept/.test(t);$('kp').className=m?'bad':k?'ok':'';
 $('kp').textContent=m?`Leave the power on: ${m[1]} KB are not kept yet. The panel keeps them once nothing has played for about 3 seconds: stop DRUMS and the 303.`:k?'All kept. You can switch the power off: the sounds are still here after it.':/^disk: no flash/.test(t)?'This panel can\'t keep sounds: they are gone when its power goes off.':''}catch(e){}asks=0}
setInterval(safe,2000);
async function erase(v){const dir=await get(v.dir*CL,CL);let all=dir;const d=new DataView(H.buffer),n=d.getUint16(FAT+2*v.dir,true);if(n>2&&n<NC){const b=await get(n*CL,CL);all=new Uint8Array(2*CL);all.set(dir);all.set(b,CL);all=all.subarray(0,24*512)}
 dropVolume(H,v,all);await put(0,H);await drive();say(v.name+' is gone from the drive. What the S2000 has loaded still plays.')}
function show(){$('kit').classList.toggle('l',kit);$('keys').classList.toggle('l',!kit);let n=0;
 $('l').replaceChildren(...S.map((s,i)=>{n+=s.pcm.length*2;const l=document.createElement('li'),p=document.createElement('i'),t=document.createElement('input'),z=document.createElement('i'),x=document.createElement('button');p.textContent=kit?'ABCD'[i>>4]+String((i&15)+1).padStart(2,0):'';t.value=s.name;t.maxLength=12;t.setAttribute('aria-label','Name');t.onchange=()=>{t.value=s.name=clean(t.value)};
  z.textContent=(s.pcm.length/44100).toFixed(1)+' s';x.textContent='\u2715';x.setAttribute('aria-label','Remove '+s.name);x.onclick=()=>{S.splice(i,1);show()};l.append(p,t,z,x);return l}));$('go').disabled=busy||!S.length;$('go').textContent=S.length?`Send and load (${kb(n)})`:'Send and load'}
$('kit').onclick=()=>{kit=true;show()};$('keys').onclick=()=>{kit=false;show()};
$('f').onchange=async()=>{const fs=[...$('f').files];$('f').value='';let bad=[];const C=window.OfflineAudioContext||window.webkitOfflineAudioContext;
 for(const f of fs){if(S.length>=64){bad.push(f.name+' (64 is the limit)');continue}say('Reading '+f.name);try{const c=new C(1,1,44100),b=await f.arrayBuffer(),a=await new Promise((y,n)=>{const p=c.decodeAudioData(b,y,n);if(p&&p.catch)p.catch(n)}),ch=[];for(let i=0;i<a.numberOfChannels;i++)ch.push(a.getChannelData(i));
   const pcm=tidy(ch);if(!pcm.length)throw 0;S.push({name:clean(f.name.replace(/\.[^.]*$/,'')),pcm})}catch(e){bad.push(f.name)}}
 if(!$('name').value&&S[0])$('name').value=S.length>1?'WIFI KIT':S[0].name;say(bad.length?'Could not read: '+bad.join(', '):'',bad.length?'bad':'');show()};
async function run(f){if(busy)return;busy=true;show();try{await f()}catch(e){say(e.message||'That did not work.','bad')}busy=false;show()}
$('go').onclick=()=>run(async()=>{await drive();const nm=clean($('name').value||'WIFI KIT'),old=volumes(H);let n=nm,k=2;while(old.some(v=>v.name==n))n=nm.slice(0,10).trim()+' '+k++;
 let slot=0;while(old.some(v=>v.slot==slot))slot++;const h=H.slice(),files=makeFiles(n,S,kit,40+slot*8%80),r=addVolume(h,n,files),tot=r.pieces.reduce((s,p)=>s+p.data.length,0);let done=0;
 for(const p of r.pieces){await put(p.at,p.data,q=>say(`Sending ${Math.round(100*(done+q*p.data.length)/tot)} %`));done+=p.data.length}
 await put(0,h);H=h;await drive();await load(volumes(H).find(v=>v.slot==r.slot))});
// ---- the S2000 loads it: we press its buttons and read its screen, like a hand would
const text=async()=>{for(let i=0;i<40;i++){try{const t=(await(await fetch('/akai?cdb=121200002400')).text()).split('\n');if(t[0]=='ok'&&t[4].length>=72&&t[4].startsWith('52'))return String.fromCharCode(...hex(t[4].slice(6,70)))}catch(e){}await wait(80)}throw Error('The S2000 does not answer. Is it on, with Rosetta 0.36 or newer?')};
const until=async(f,ms)=>{const t0=Date.now();let t;do{t=await text();if(f(t))return t;await wait(60)}while(Date.now()-t0<ms);return null};
const atHome=t=>/^.{16}LOAD .{5} EDIT $/.test(t);      // the middle is the effect's name, always 5 wide
async function load(v){const b=await get(v.dir*CL,CL);let prog='';for(let e=0;e<CL;e+=24)if(b[e+16]==0x70||b[e+16]==0xF0){prog=dec(b.subarray(e,e+12));break}
 const w=new WebSocket('ws://'+location.hostname+':81/');await new Promise((y,n)=>{w.onopen=y;w.onerror=()=>n(Error('Lost the panel. Try again.'))});
 const key=async k=>{w.send(new Uint8Array([1,k,1]));await wait(70);w.send(new Uint8Array([1,k,0]));await wait(120)},wheel=async n=>{w.send(new Uint8Array([2,n&255,0]));await wait(220)};
 const stuck=async()=>{throw Error('The S2000 shows something I did not expect: "'+(await text()).replace(/ +/g,' ').trim()+'". Load it by hand: LOAD, HDSK, '+v.name+'.')};
 const home=async()=>{for(let i=0;i<8&&!atHome(await text());i++){await key(5);await wait(150)}};
 try{say('Loading '+v.name);await home();if(!atHome(await text()))await stuck();
  await key(8);if(!await until(t=>t.includes('HDSK'),2000))await stuck();await key(21);if(!await until(t=>t.startsWith('Partition Volume'),6000))await stuck();
  await key(21);const on=t=>t.startsWith('Partition')&&dec(enc(t.slice(20,32)))==v.name;let t=await text();if(!on(t)){await wheel(-60);for(let i=0;i<101&&!on(t=await text());i++)await wheel(1)}if(!on(t))await stuck();
  await key(16);if(!await until(t=>t.includes('Ent vol'),3000))await stuck();await key(21);
  t=await until(t=>t.startsWith('Clear Mem')||t.startsWith('Loading'),3000);if(t&&t.startsWith('Clear Mem'))await key($('clr').checked?9:21);
  let seen=0;const t0=Date.now();for(;;){t=await text();if(t.startsWith('Loading'))say('Loading '+t.slice(16).trim());if(t.includes('Ent vol')){if(++seen>5)break}else seen=0;const nm=t.startsWith('Loading')||t.includes('Ent vol');      // there a name is on the screen, and a sound may be called FULL BASS or TERROR
   if(!nm&&/^ *(insufficient|too many|not enough)|space full!/i.test(t)){await home();throw Error('The S2000\'s memory is full: '+v.name+' did not fit, only some of its sounds are in. Tick "Empty the S2000\'s memory first" and press Load below, or send fewer or shorter sounds.')}if(Date.now()-t0>180000||!nm&&/error/i.test(t))await stuck();await wait(250)}
  await home();
  const is=t=>t.startsWith(prog.padEnd(12));if(prog&&!is(await text())){await wheel(-60);await wheel(-60);for(let i=0;i<128&&!is(t=await text());i++)await wheel(1)}
  say(v.name+' is on the pads.','ok')}finally{w.close()}}
run(drive);show();
</script></html>)HTML";
