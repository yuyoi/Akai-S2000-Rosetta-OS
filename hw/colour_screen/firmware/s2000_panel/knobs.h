// The page /knobs: the S2000's programs with their filter, envelopes, LFO and output as sliders. It speaks Akai's own SysEx (S1000 / S3000
// style: F0 47 channel op 48 ... F7) through POST /sx (sx.h). The Effect side is MIDI CC 102-108 and 20-29 over the pads' socket, read back by GET /fx.
//  Bytes and ranges: src/rosetta_synui.asm and the stock EDIT pages.
#pragma once
static const char KNOBS[] PROGMEM = R"HTML(<!doctype html><html lang=en><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#15131f"><title>S2000 knobs</title>
<style>*{box-sizing:border-box}body{margin:0 auto;padding:14px 14px 110px;background:#15131f;color:#eceaf6;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:560px}
h1{font-size:20px;margin:0;letter-spacing:-.4px}header{display:flex;align-items:center;justify-content:space-between;margin-bottom:10px}a{color:#b9a5ff;padding:10px 0}
button,select{font:inherit;color:inherit;border:0;border-radius:7px;background:#2c2841;padding:12px;min-height:48px}button:disabled,select:disabled{opacity:.4}button:focus-visible,select:focus-visible,input:focus-visible{outline:2px solid #fff;outline-offset:2px}
.pick{display:grid;grid-template-columns:1fr 1fr;gap:8px}.pick #p{grid-column:1/3}#w.x{color:#ff9b8a}h2{font-size:15px;margin:24px 0 4px;color:#b9a5ff}
.f{display:grid;grid-template-columns:92px 1fr 44px;gap:10px;align-items:center;min-height:46px}.f output{text-align:right;font-variant-numeric:tabular-nums}.f.new output{color:#ffb86b}.f button{grid-column:2/4}button[aria-pressed=true]{background:#6b4be8;color:#fff}.tabs{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-bottom:10px}[hidden]{display:none!important}#xt{width:100%}
input[type=range]{width:100%;height:44px;margin:0;background:#0000;accent-color:#6b4be8;touch-action:pan-y}#s,#xs{min-height:22px;margin:10px 0 0;font-weight:500;color:#9d97b8}#s.bad,#xs.bad{color:#ff9b8a}
#k{position:fixed;left:0;right:0;bottom:0;display:flex;gap:4px;padding:8px 8px calc(8px + env(safe-area-inset-bottom));background:#0d0b15;touch-action:none;-webkit-user-select:none;user-select:none}#k button{flex:1;padding:0;min-height:62px;background:#eceaf6;color:#15131f;touch-action:none}#k button.d{background:#6b4be8;color:#fff}</style>
<header><h1>Knobs</h1><a href="/">Pads</a></header>
<div class=tabs><button id=ts aria-pressed=true>Sound</button><button id=tx aria-pressed=false>Effect</button></div>
<div id=fx hidden><select id=xt aria-label=Effect disabled></select><p id=xs role=status>Asking the S2000...</p><div id=xf></div></div>
<div id=snd><div class=pick><select id=p aria-label=Program disabled></select><select id=g aria-label=Keygroup disabled></select><button id=u disabled>Undo all</button><select id=m aria-label="Saved sounds" disabled></select><button id=w disabled>Save sound</button></div><p id=s role=status>Asking the S2000...</p><div id=f></div></div><div id=k></div>
<script>
// ---- AKAI. No page in here: test/knobs_test.js runs this part on a PC.
const AK='0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.',two=v=>[v&127,v>>7],nibs=b=>b.flatMap(v=>[v&15,v>>4]);
const toHex=b=>b.map(x=>x.toString(16).padStart(2,0)).join(''),fromHex=s=>(s.match(/../g)||[]).map(x=>parseInt(x,16));
const msg=(ch,op,...a)=>[0xF0,0x47,ch,op,0x48,...a,0xF7];
const split=b=>{const r=[];let m=null;for(const x of b){if(x==0xF0)m=[];if(m)m.push(x);if(x==0xF7&&m){r.push(m);m=null}}return r};
const part=(ch,op,item,kg,at,n)=>msg(ch,op,...two(item),kg,...two(at),...two(n));                // 27h / 29h: read a piece of a program / keygroup
const put=(ch,op,item,kg,at,b)=>msg(ch,op,...two(item),kg,...two(at),...two(b.length),...nibs(b));  // 28h / 2Ah: write one
const piece=(m,n)=>{const d=m.slice(12,-1);if(d.length!=2*n)throw Error('The answer was cut short');return Array.from({length:n},(_,i)=>d[2*i]|d[2*i+1]<<4)};
const names=m=>Array.from({length:m[5]|m[6]<<7},(_,k)=>m.slice(7+12*k,19+12*k).map(c=>AK[c]||' ').join('').trim());
// group, label, where (k = keygroup byte, h = program byte), offset, min, max, extra
const F=[['Filter','Cutoff','k',7,0,99],['Filter','Resonance','k',0x95,0,15],['Filter','Key track','k',8,-24,24],['Filter','Env amount','k',0x99,-50,50,'fe'],
['Volume envelope','Attack','k',12,0,99],['Volume envelope','Decay','k',13,0,99],['Volume envelope','Sustain','k',14,0,99],['Volume envelope','Release','k',15,0,99],
['Filter envelope','Attack','k',20,0,99],['Filter envelope','Decay','k',21,0,99],['Filter envelope','Sustain','k',22,0,99],['Filter envelope','Release','k',23,0,99],
['Vibrato','Rate','h',33,0,99],['Vibrato','Depth','h',34,0,99],['Vibrato','Delay','h',35,0,99],['Vibrato','Mod wheel','h',36,0,99],
['Output','Loudness','h',25,0,99],['Output','Velocity','h',26,-50,50],['Output','Pan','h',24,-50,50],['Output','Tune','h',66,-50,50]];
const sgn=(v,f)=>f[4]<0&&v>127?v-256:v,byte=v=>v&255,lim=(v,f)=>Math.max(f[4],Math.min(f[5],v));
// the sound as read: h = {offset: byte}, k = [{offset: byte}]. A slider moves every keygroup by the same amount from where it was, so a kit keeps its differences.
const KR=[[7,17],[0x95,11]],HR=[[24,13],[42,1],[66,1],[0x56,1]];
function change(ch,item,was,now,f,v,kg){const out=[],set=(op,k,o,old,at,x)=>{if(o[at]!==x){o[at]=x;out.push(put(ch,op,item,k,at,[x]))}};
 if(f[2]=='h'){set(0x28,0,now.h,was.h,f[3],byte(v));return out}
 const on=now.k.map((_,i)=>i).filter(i=>kg<0||i==kg),d=v-sgn(was.k[on[0]][f[3]],f);
 if(f[6]=='fe'&&d)set(0x28,0,now.h,was.h,0x56,10);                                                // the filter listens to envelope 2
 for(const i of on){const o=now.k[i];set(0x2A,i,o,was.k[i],f[3],byte(lim(sgn(was.k[i][f[3]],f)+d,f)));if(f[6]=='fe'&&d&&!o[0x9C]&&!o[0x9E]){set(0x2A,i,o,0,0x9C,99);set(0x2A,i,o,0,0x9E,99)}}
 return out}
// o becomes like from, for the bytes of one piece: a message if anything differs
const same=(ch,op,item,k,o,from,[at,n])=>{const b=Array.from({length:n},(_,i)=>from[at+i]);if(b.every((x,i)=>x===o[at+i]))return[];b.forEach((x,i)=>o[at+i]=x);return[put(ch,op,item,k,at,b)]};
const undo=(ch,item,was,now)=>{now=JSON.parse(JSON.stringify(now));return[...HR.flatMap(r=>same(ch,0x28,item,0,now.h,was.h,r)),...was.k.flatMap((k,i)=>KR.flatMap(r=>same(ch,0x2A,item,i,now.k[i],k,r)))]};
// a sound to keep: everything that was read except the tuning and the number of keygroups, those belong to the samples
const KEEP=HR.filter(([o])=>o!=42&&o!=66),grab=s=>({h:Object.fromEntries(KEEP.flatMap(([o,n])=>Array.from({length:n},(_,i)=>[o+i,s.h[o+i]]))),k:s.k.map(k=>({...k}))});
// ... onto another program: keygroup by keygroup; if that one has more, the last one goes on
const recall=(ch,item,now,p)=>[...KEEP.flatMap(r=>same(ch,0x28,item,0,now.h,p.h,r)),...now.k.flatMap((o,i)=>KR.flatMap(r=>same(ch,0x2A,item,i,o,p.k[Math.min(i,p.k.length-1)],r)))];
const fits=p=>!!p&&!!p.h&&Array.isArray(p.k)&&p.k.length>0&&KEEP.every(([o,n])=>Array.from({length:n},(_,i)=>p.h[o+i]).every(Number.isInteger))&&p.k.every(k=>KR.every(([o,n])=>Array.from({length:n},(_,i)=>k[o+i]).every(Number.isInteger)));
// ---- END OF AKAI
const $=i=>document.getElementById(i),say=(t,bad)=>{$('s').textContent=t;$('s').className=bad?'bad':''};let ch=0,was,now,item=0,busy=0,want={},gen=0;
const copy=o=>JSON.parse(JSON.stringify(o));
let line=Promise.resolve();                                            // one request at a time
const ask=ms=>line=line.catch(()=>0).then(async()=>{const r=[];for(let i=0;i<ms.length;i+=24){const p=ms.slice(i,i+24);
 const c=new AbortController(),t=setTimeout(()=>c.abort(),15000);let a,x;try{a=await fetch('/sx',{method:'POST',headers:{'Content-Type':'text/plain'},body:toHex(p.flat()),signal:c.signal});x=await a.text()}catch(e){throw Error('The panel is gone')}finally{clearTimeout(t)}
 if(!a.ok)throw Error(x);const s=split(fromHex(x));if(s.length!=p.length)throw Error('An answer is missing');r.push(...s)}
 for(const m of r)if(m[3]==0x16&&m[5])throw Error('The S2000 said no. Was the program deleted? Reload the page.');return r});
async function read(i){const a=await ask([...HR.map(([o,n])=>part(ch,0x27,i,0,o,n))]),s={h:{},k:[]};HR.forEach(([o,n],j)=>piece(a[j],n).forEach((v,x)=>s.h[o+x]=v));
 const n=s.h[42],q=[];for(let k=0;k<n;k++)for(const[o,c]of KR)q.push(part(ch,0x29,i,k,o,c));const b=await ask(q);
 for(let k=0;k<n;k++){s.k[k]={};KR.forEach(([o,c],j)=>piece(b[k*KR.length+j],c).forEach((v,x)=>s.k[k][o+x]=v))}return s}
const kg=()=>+$('g').value,val=(s,f)=>sgn(f[2]=='h'?s.h[f[3]]:s.k[Math.max(0,kg())][f[3]],f),sign=(v,f)=>f[4]<0&&v>0?'+'+v:''+v;
function show(){F.forEach((f,i)=>{const r=$('r'+i),v=val(now,f);if(want[i]===undefined)r.value=v;r.nextSibling.value=sign(+r.value,f);r.parentNode.classList.toggle('new',+r.value!=val(was,f));r.disabled=0});
 $('u').disabled=!undo(0,0,was,now).length;$('w').disabled=$('m').disabled=0}
let h='';F.forEach((f,i)=>{if(!i||F[i-1][0]!=f[0])h+=`<h2>${f[0]}</h2>`;h+=`<div class=f><label for=r${i}>${f[1]}</label><input type=range id=r${i} min=${f[4]} max=${f[5]} disabled><output></output></div>`});$('f').innerHTML=h;
async function pump(){if(busy)return;busy=1;const mine=gen;try{for(let i;mine==gen&&(i=Object.keys(want)[0])!==undefined;){const v=want[i],before=copy(now),m=change(ch,item,was,now,F[i],v,kg());
  if(m.length)try{await ask(m)}catch(e){now=before;throw e}if(want[i]===v)delete want[i];if(mine==gen)show()}if(mine==gen&&was)say('You hear a change on the next note. Nothing is saved to disk.')}
 catch(e){if(mine==gen){want={};say(e.message,1);open(1)}}finally{busy=0;if(Object.keys(want).length)pump()}}
F.forEach((f,i)=>$('r'+i).oninput=()=>{want[i]=+$('r'+i).value;$('r'+i).nextSibling.value=sign(want[i],f);pump()});
async function open(quiet){const mine=++gen;want={};item=+$('p').value;keep('prog',$('p').selectedOptions[0].text);F.forEach((_,i)=>$('r'+i).disabled=1);$('u').disabled=$('g').disabled=$('w').disabled=$('m').disabled=1;picked('');if(!quiet)say('Reading the sound...');
 try{const s=await read(item);if(mine!=gen)return;if(!s.k.length)throw Error('This program has no keygroups.');was=s;now=copy(s);
  $('g').replaceChildren(new Option(s.k.length>1?`All ${s.k.length} keygroups`:'1 keygroup',-1),...(s.k.length>1?s.k.map((_,i)=>new Option('Only keygroup '+(i+1),i)):[]));$('g').disabled=s.k.length<2;show();if(!quiet)say('Select the same program on the S2000 to hear it.')}
 catch(e){if(mine==gen)say(e.message,1)}}
const keep=(k,v)=>{try{return v===undefined?localStorage[k]:localStorage[k]=v}catch(e){}};
$('p').onchange=()=>open();$('g').onchange=()=>show();
$('u').onclick=async()=>{want={};const m=undo(ch,item,was,now);$('u').disabled=1;try{await ask(m);now=copy(was);show();say('Back to how it was.')}catch(e){say(e.message,1);open(1)}};
// ---- sounds kept on this phone. Picking one puts it on the open program; while it is picked, the button deletes it.
const saved=()=>{try{const o=JSON.parse(keep('sounds')||'{}');return o&&typeof o=='object'?o:{}}catch(e){return{}}};
function picked(n){const l=Object.keys(saved()).sort((a,b)=>a.localeCompare(b));$('m').replaceChildren(new Option(l.length?'Saved sounds':'No saved sounds',''),...l.map(x=>new Option(x,x)));$('m').value=l.includes(n)?n:'';
 const x=!!$('m').value;$('w').textContent=x?'Delete saved':'Save sound';$('w').classList.toggle('x',x)}
$('m').onchange=async()=>{const n=$('m').value;picked(n);if(!n)return;const p=saved()[n];if(!fits(p))return say('That saved sound is damaged.',1);want={};const mine=gen,before=copy(now),m=recall(ch,item,now,p);$('m').disabled=$('w').disabled=1;
 try{await ask(m);if(mine!=gen)return;show();say(n+' is on this program now. Undo all takes it back.')}catch(e){if(mine==gen){now=before;say(e.message,1);open(1)}}};
$('w').onclick=()=>{const o=saved(),n=$('m').value;if(n){delete o[n];keep('sounds',JSON.stringify(o));picked('');return say(n+' is deleted from this phone.')}
 let x=prompt('Name for this sound',$('p').selectedOptions[0].text.replace(/^\d+\s+/,''));x=x&&x.trim().slice(0,24);if(!x)return;if(x in o&&!confirm('Replace '+x+'?'))return;
 Object.defineProperty(o,x,{value:grab(now),enumerable:true,configurable:true,writable:true});const t=JSON.stringify(o);keep('sounds',t);if(keep('sounds')!==t)return say('This phone has no room to save it.',1);picked(x);say(x+' is saved on this phone.')};
async function start(){try{let a;try{a=await ask([msg(ch,2)])}catch(e){throw/No answer/.test(e.message)?Error('The S2000 is there, but SysEx gets no answer. Set its exclusive channel to 1 in GLOBAL.'):e}
  const l=names(a[0]);if(!l.length)throw Error('No programs in memory yet. Load a sound first.');const no=(await ask(l.map((_,i)=>part(ch,0x27,i,0,15,1)))).map(m=>piece(m,1)[0]+1);
  $('p').replaceChildren(...l.map((n,i)=>new Option(no[i]+'  '+n,i)));const k=[...$('p').options].findIndex(o=>o.text==keep('prog'));$('p').value=Math.max(0,k);$('p').disabled=0;open()}
 catch(e){say(e.message+' Trying again.',1);setTimeout(start,3000)}}
// ---- the effect. group, label, CC, byte of /fx's answer, lowest, highest (none = the CC's own 0-127, 0 = a switch)
const X=[['Effect','Wet',103,3,0,99],['Effect','Time',104,8,25,200],['Effect','Feedback',105,4,0,'fb'],['Effect','Speed',106,10,10,400],['Effect','Input',107,6,0,99],['Effect','Wild',108,7,0,0],
['Backwards','Level',26,18],['Backwards','Length',27,19],['Backwards','Repeats',28,20],['Backwards','Octave up',29,21,0,0],
['Analog drift','Drift',20,12],['Analog drift','Drift speed',21,13],['Analog drift','Detune',22,14],['Filter LFO','Depth',23,15],['Filter LFO','Speed',24,16],['Filter LFO','Spread',25,17]];
let xst=null,xnames=null,hot=0,tab='s',xread=0;const cc={},xsay=(t,b)=>{$('xs').textContent=t;$('xs').className=b?'bad':''};
const xhi=f=>f[5]=='fb'?(xst?xst[5]:0):f[5]===undefined?127:f[5],xlo=f=>f[4]||0,xraw=f=>f[2]==104||f[2]==106?xst[f[3]]|xst[f[3]+1]<<8:xst[f[3]];
const xval=(f,p)=>xlo(f)+Math.floor(p*(xhi(f)-xlo(f))/127),xpos=(f,v)=>xhi(f)>xlo(f)?Math.min(127,Math.max(0,Math.ceil((v-xlo(f))*127/(xhi(f)-xlo(f))))):0;   // the OS's own rounding
h='';X.forEach((f,i)=>{if(!i||X[i-1][0]!=f[0])h+=`<h2>${f[0]}</h2>`;h+=f[5]===0?`<div class=f><span>${f[1]}</span><button id=x${i} aria-pressed=false aria-label="${f[1]}" disabled>Off</button></div>`:`<div class=f><label for=x${i}>${f[1]}</label><input type=range id=x${i} min=0 max=127 disabled><output></output></div>`});$('xf').innerHTML=h;
const xon=(i,v)=>{$('x'+i).setAttribute('aria-pressed',!!v);$('x'+i).textContent=v?'On':'Off'};
function xshow(){X.forEach((f,i)=>{const e=$('x'+i),v=xraw(f);if(f[5]===0){e.disabled=0;return xon(i,f[2]==108?v:v>63)}e.disabled=xhi(f)==0;e.value=xpos(f,v);e.nextSibling.value=xhi(f)?v:'none'});$('xt').value=xst[1]}
async function xget(n){const r=await fetch('/fx?n='+n),t=await r.text();if(!r.ok)throw Error(t);const b=fromHex(t);if(b[0]!=70)throw Error(b[0]?'The effect needs Rosetta 0.37 on the S2000.':'The S2000 is still starting.');return b}
async function xload(){if(xread)return;xread=1;try{if(!xnames){const b=await xget('all'),l=[];for(let i=0;i<b.length;i+=36)l.push(String.fromCharCode(...b.slice(i+23,i+31)).trim());if(l.length!=b[2])throw Error('The answer was cut short');xnames=l;$('xt').replaceChildren(...l.map((n,i)=>new Option(i?n:'No effect',i)));$('xt').disabled=0}
  const b=await xget(0);if(Date.now()-hot>600&&!Object.keys(cc).length){xst=b;xshow();xsay('You hear it right away, on every program.')}}
 catch(e){xnames=xst=null;$('xt').disabled=1;X.forEach((f,i)=>$('x'+i).disabled=1);xsay(e.message+' Trying again.',1)}finally{xread=0}}
setInterval(()=>{if(tab=='x'&&!document.hidden)xload()},1200);
setInterval(()=>{for(const c of Object.keys(cc)){if(!ws||ws.readyState!=1)return xsay('Not connected to the panel.',1);tx(0xB0,+c,cc[c]);delete cc[c]}},30);   // a fast swipe sends only where it is now
X.forEach((f,i)=>{const e=$('x'+i),go=p=>{hot=Date.now();cc[f[2]]=p};if(f[5]===0)e.onclick=()=>{const v=e.getAttribute('aria-pressed')!='true';xon(i,v);go(v?127:0)};else e.oninput=()=>{e.nextSibling.value=xval(f,+e.value);go(+e.value)}});
$('xt').onchange=()=>{hot=Date.now();cc[102]=Math.ceil($('xt').value*128/xnames.length)};
function show2(t){tab=t;keep('tab',t);$('snd').hidden=t!='s';$('fx').hidden=t!='x';$('ts').setAttribute('aria-pressed',t=='s');$('tx').setAttribute('aria-pressed',t=='x');if(t=='x')xload()}
$('ts').onclick=()=>show2('s');$('tx').onclick=()=>show2('x');
// ---- one octave, so you can hear it
let ws;const held={},mc=()=>Math.max(0,Math.min(15,+(keep('ch')||0))),tx=(s,n,v)=>{if(ws&&ws.readyState==1)ws.send(new Uint8Array([s|mc(),n,v]))};
(function go(){try{ws=new WebSocket('ws://'+location.hostname+':81/');ws.onclose=()=>setTimeout(go,1500)}catch(e){}})();
['C','D','E','F','G','A','B','C'].forEach((t,i)=>{const b=document.createElement('button'),n=60+[0,2,4,5,7,9,11,12][i];b.textContent=t;$('k').append(b);const off=()=>{if(held[i]){held[i]=0;tx(0x80,n,0);b.classList.remove('d')}};
 b.onpointerdown=e=>{e.preventDefault();b.setPointerCapture(e.pointerId);held[i]=1;tx(0x90,n,100);b.classList.add('d')};b.onpointerup=b.onpointercancel=off;addEventListener('blur',off)});$('k').oncontextmenu=e=>e.preventDefault();
if(keep('tab')=='x')show2('x');
start();
</script></html>)HTML";
