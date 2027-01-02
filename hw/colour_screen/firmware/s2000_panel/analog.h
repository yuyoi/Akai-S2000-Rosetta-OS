// The page /analog. Made by build.ps1 from hw/colour_screen/page_analog/page_analog.html: change that one, not this.
#pragma once
static const char PAGEANALOG[] PROGMEM = R"PANLG(<!doctype html><html lang=en><meta charset=utf-8><script>try{if(!/full/.test(location.search)&&!(window.CSS&&CSS.supports&&CSS.supports('display','grid')&&window.Promise&&window.fetch))location.replace('/lite')}catch(e){}</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#111111">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>Rosetta Analog</title>
<style>
/* ANALOG (12-22): the S2000's program as a patchable synth. Every knob is a byte of the program, every cable one of the 14 routes the
   S2000 has in every program (a source into pitch, filter, volume, pan or LFO 1, with the small knob under the jack as its amount).
   An input takes one cable, as the S2000 does. Akai's own SysEx through POST /sx (sx.h); bytes as /mods (page_mods.html). */
*{box-sizing:border-box;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
body{--print:#121315;margin:0;height:100vh;overflow:hidden;background:#111;color:var(--print);font:700 10px/1 "Helvetica Neue Condensed","Arial Narrow","Roboto Condensed",Arial,sans-serif;letter-spacing:.4px;touch-action:none;overscroll-behavior:none}
#rig{position:fixed;left:0;top:0;width:1320px;height:700px;transform-origin:0 0;display:grid;grid-template-rows:36px minmax(0,1fr) minmax(0,1fr) 58px;gap:10px;padding:0 14px 10px;
 background:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='600' height='200'%3E%3Cfilter id='n' x='0' y='0' width='1' height='1'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.006 .75' numOctaves='3' stitchTiles='stitch'/%3E%3CfeColorMatrix values='0 0 0 0 .1 0 0 0 0 .11 0 0 0 0 .13 0 0 0 1.1 -.4'/%3E%3C/filter%3E%3Crect width='600' height='200' filter='url(%23n)'/%3E%3C/svg%3E"),
 linear-gradient(103deg,#dfe2e5,#f6f7f8 14%,#ccd0d4 30%,#eceef0 46%,#bcc1c6 63%,#e8eaec 80%,#c6cacf)}
/* the black strip */
#strip{display:flex;align-items:center;gap:8px;white-space:nowrap;margin:0 -14px;padding:0 16px;background:#141516;color:#e4e6e8;box-shadow:0 1px 0 #fff}
#strip b{font-size:15px;letter-spacing:1.8px;background:linear-gradient(90deg,#ff2d46,#ffb300,#3ddc84,#2bb3ff,#b05cff);-webkit-background-clip:text;background-clip:text;color:#0000}
#strip>i{font:italic 700 15px Georgia,"Times New Roman",serif;margin-right:6px}
#strip a,#strip button,#strip select{color:#e4e6e8;background:#222427;font:inherit;text-decoration:none;font-size:10px;letter-spacing:1px;border:1px solid #74777a;padding:0 10px;height:26px;display:flex;align-items:center;border-radius:2px}
#strip select{max-width:170px}#strip button:disabled,#strip select:disabled{opacity:.45}#strip button:active{background:#4a4d52}
#say{flex:1;overflow:hidden;text-overflow:ellipsis;font-weight:400;color:#9fa3a8;letter-spacing:.3px;text-align:right}#say.bad{color:#ff8a6a}
/* modules */
.row{display:grid;gap:10px;min-height:0}#r1{grid-template-columns:.8fr 1.5fr 1.25fr 1.05fr}#r2{grid-template-columns:1fr 1fr 1.55fr 1.1fr 1.15fr}
.m{position:relative;border:1.5px solid var(--print);border-radius:4px;display:flex;flex-direction:column;padding:0 8px 6px;min-width:0}
.m h3{margin:0 -8px 4px;padding:5px 8px 4px;font-size:12px;letter-spacing:2px;border-bottom:1.5px solid var(--print);display:flex;justify-content:space-between}.m h3 small{font-size:9px;letter-spacing:1px;font-weight:400}
.kn,.jk{display:flex;justify-content:space-around;align-items:flex-start;gap:4px}.kn{flex:1;align-items:center}
/* knobs: black skirt, silver cap, printed scale (as /303) */
.k{display:flex;flex-direction:column;align-items:center;gap:2px;cursor:ns-resize;touch-action:none;min-width:0}.k span{white-space:nowrap;min-height:10px}
.k div{position:relative;width:58px;height:58px;display:grid;place-items:center}.k svg{position:absolute;inset:0;width:100%;height:100%;stroke:var(--print);stroke-width:1.1}
.k i{width:38px;height:38px;border-radius:50%;background:repeating-conic-gradient(#0d0e0f 0 8deg,#34363a 8deg 15deg);box-shadow:0 3px 4px #0008}
.k b,.k u{position:absolute;left:50%;top:50%}.k b{width:27px;height:27px;margin:-13.5px;border-radius:50%;box-shadow:0 0 0 1px #000;background:conic-gradient(#fff,#a9aeb3 10%,#eef0f1 22%,#8f959a 36%,#f4f5f6 50%,#a3a8ad 60%,#eceeef 72%,#8d9398 86%,#fff)}
.k u{width:3px;height:13px;margin:-13.5px -1.5px 0;transform-origin:50% 13.5px;background:#0b0c0d;border-radius:1px}
.k.s div{width:36px;height:36px}.k.s i{width:24px;height:24px}.k.s b{width:17px;height:17px;margin:-8.5px}.k.s u{width:2px;height:8px;margin:-8.5px -1px 0;transform-origin:50% 8.5px}.k.s span{font-size:9px}
.k.d span{color:#b3122a}
/* jacks: a silver nut round a black hole. Outputs sit on a black plate */
.j{display:flex;flex-direction:column;align-items:center;gap:3px;min-width:44px;padding:3px 2px 0;border-radius:4px}.j.o{background:#17181a;color:#e4e6e8;padding-bottom:4px}
.h{width:30px;height:30px;border-radius:50%;cursor:pointer;touch-action:none;background:radial-gradient(#050505 0 34%,#3a3c3f 36%,#d9dcdf 44%,#8b9095 60%,#f2f3f4 72%,#7d8287 100%);box-shadow:0 1px 2px #0009}
.h.sel{box-shadow:0 0 0 3px #ffb300,0 0 12px 3px #ffb300}.h.no{animation:no .3s}@keyframes no{25%{transform:translateX(-4px)}75%{transform:translateX(4px)}}
#ctl .jk{flex-wrap:wrap;justify-content:center;gap:6px 4px}#ctl .j{min-width:46px}
/* the cables */
#cab{position:absolute;left:0;top:0;width:1320px;height:700px;pointer-events:none;overflow:visible}#cab path{fill:none;stroke-linecap:round}#cab .z{opacity:.45;stroke-dasharray:2 9}
/* keys to hear it */
#keys{display:flex;gap:4px;align-items:stretch}#keys button{flex:1;border:0;border-radius:2px;font:inherit;font-size:11px;letter-spacing:1px;color:var(--print);background:linear-gradient(#f4f5f6,#d3d6d9 30%,#aeb3b8);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 2px 3px #0007;touch-action:none}
#keys button.d{background:#a3a8ad;box-shadow:inset 0 2px 3px #0006,0 0 0 1px #333}#keys span{display:flex;align-items:center;padding:0 10px;font-size:11px;letter-spacing:1.5px}
</style>
<div id=rig>
<div id=strip><b>ROSETTA</b><i>Analog</i><select id=p aria-label=Program disabled></select><select id=g aria-label=Keygroup disabled></select><button id=u disabled>UNDO ALL</button><span id=say>connecting</span><a href=/juno>JUNO</a><a href=/mods>MATRIX</a><a href=/knobs>KNOBS</a><a href=/>PADS</a></div>
<div class=row id=r1></div><div class=row id=r2></div>
<div id=keys><span>PLAY</span></div>
<svg id=cab></svg>
</div>
<script>
// ---- AKAI (the same as /knobs and /mods)
const AK='0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.',two=v=>[v&127,v>>7],nibs=b=>b.flatMap(v=>[v&15,v>>4]);
const toHex=b=>b.map(x=>x.toString(16).padStart(2,0)).join(''),fromHex=s=>(s.match(/../g)||[]).map(x=>parseInt(x,16));
const msg=(ch,op,...a)=>[0xF0,0x47,ch,op,0x48,...a,0xF7];
const split=b=>{const r=[];let m=null;for(const x of b){if(x==0xF0)m=[];if(m)m.push(x);if(x==0xF7&&m){r.push(m);m=null}}return r};
const part=(ch,op,item,kg,at,n)=>msg(ch,op,...two(item),kg,...two(at),...two(n));
const put=(ch,op,item,kg,at,b)=>msg(ch,op,...two(item),kg,...two(at),...two(b.length),...nibs(b));
const piece=(m,n)=>{const d=m.slice(12,-1);if(d.length!=2*n)throw Error('The answer was cut short');return Array.from({length:n},(_,i)=>d[2*i]|d[2*i+1]<<4)};
const names=m=>Array.from({length:m[5]|m[6]<<7},(_,k)=>m.slice(7+12*k,19+12*k).map(c=>AK[c]||' ').join('').trim());
// knobs: h = program byte, k = keygroup byte; lowest, highest (below 0 = a signed byte)
const P={tune:['h',0x42,-50,50],cut:['k',7,0,99],res:['k',0x95,0,15],trk:['k',8,-24,24],lvl:['h',0x19,0,99],vel:['h',0x1A,-50,50],pan:['h',0x18,-50,50],
 a1:['k',12,0,99],d1:['k',13,0,99],s1:['k',14,0,99],r1:['k',15,0,99],a2:['k',20,0,99],d2:['k',21,0,99],s2:['k',22,0,99],r2:['k',23,0,99],
 w1:['h',0x61,0,3],l1r:['h',0x21,0,99],l1d:['h',0x22,0,99],l1y:['h',0x23,0,99],l1m:['h',0x24,0,99],w2:['h',0x62,0,3],l2r:['h',0x1D,0,99],l2d:['h',0x1E,0,99],l2y:['h',0x1F,0,99]};
// the 14 inputs = the S2000's routes: label, source byte (null = always LFO 1), amount in the program (h) or each keygroup (k), its byte
const IN=[['VIB',null,'k',0x96],['PITCH',0x57,'k',0x9A],['CV 1',0x54,'k',0x97],['CV 2',0x55,'k',0x98],['CV 3',0x56,'k',0x99],
 ['AM 1',0x4F,'h',0x5C],['AM 2',0x50,'h',0x5D],['AM 3',0x58,'k',0x9B],['PAN 1',0x4C,'h',0x59],['PAN 2',0x4D,'h',0x5A],['PAN 3',0x4E,'h',0x5B],
 ['RATE',0x51,'h',0x5E],['DEPTH',0x52,'h',0x5F],['DELAY',0x53,'h',0x60]];
// the outputs = the S2000's sources (its own numbers)
const OUT={7:'LFO 1',8:'LFO 2',9:'ENV 1',10:'ENV 2',5:'VELO',6:'KEY',1:'WHEEL',2:'BEND',3:'AFTER',4:'EXT',11:'-WHEEL',12:'-BEND',13:'-EXT',14:'ENV 3'};
const COL={7:'#e8323c',8:'#f2a41c',9:'#2f7de1',10:'#27a65a',5:'#9b4fd6',6:'#d9468f',1:'#1fb3c4',2:'#e0682a',3:'#6b7d21',4:'#8a5a3c',11:'#3c4bb8',12:'#c43a2f',13:'#555a60',14:'#2aa198'};
const WAVES=['TRI','SAW','SQR','RND'];
const HP=[0x18,75],KP=[[7,17],[0x95,11]];                             // read: program 18..62, keygroup 07..17 and 95..9F
const sgn=v=>v>127?v-256:v,byte=v=>v&255,lim=(v,a,b)=>Math.max(a,Math.min(b,v));
// ---- END OF AKAI
const $=i=>document.getElementById(i),say=(t,bad)=>{$('say').textContent=t;$('say').className=bad?'bad':''};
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
const kgs=()=>{const g=+$('g').value;return now.k.map((_,i)=>i).filter(i=>g<0||i==g)},kv=(s,at)=>s.k[kgs()[0]][at];
const pv=(s,id)=>{const p=P[id],v=p[0]=='h'?s.h[p[1]]:kv(s,p[1]);return p[2]<0?sgn(v):v};
const srcOf=(s,i)=>IN[i][1]==null?7:s.h[IN[i][1]],amtOf=(s,i)=>sgn(IN[i][2]=='h'?s.h[IN[i][3]]:kv(s,IN[i][3]));
const plugged=(s,i)=>IN[i][1]==null?amtOf(s,i)!=0:srcOf(s,i)!=0;
// the messages for one change; now follows. A keygroup byte moves every chosen keygroup by the same step, so a kit keeps its differences.
function change(c){const out=[],h=(at,v)=>{if(now.h[at]!==v){now.h[at]=v;out.push(put(ch,0x28,item,0,at,[v]))}},
  k=(at,v,lo,hi)=>{const f=x=>lo<0?sgn(x):x,d=v-f(kv(now,at));if(d)for(const i of kgs()){const x=byte(lim(f(now.k[i][at])+d,lo,hi));if(now.k[i][at]!==x){now.k[i][at]=x;out.push(put(ch,0x2A,item,i,at,[x]))}}},
  peak=()=>now.k.forEach((o,i)=>{if(!o[0x9C]&&!o[0x9E])for(const at of[0x9C,0x9E]){o[at]=99;out.push(put(ch,0x2A,item,i,at,[99]))}});      // only the keygroups whose ENV 2 is flat
 if(c.t=='s'){h(IN[c.i][1],c.v);if(c.v==10)peak()}     // ENV 2 out of an S1000 load is flat: give it its peak
 else if(c.t=='a'){const r=IN[c.i];r[2]=='h'?h(r[3],byte(lim(c.v,-50,50))):k(r[3],c.v,-50,50)}
 else{const p=P[c.id];p[0]=='h'?h(p[1],byte(lim(c.v,p[2],p[3]))):k(p[1],c.v,p[2],p[3])}
 return out}
const undoMsgs=()=>{const out=[];for(const at in was.h)if(was.h[at]!==now.h[at])out.push(put(ch,0x28,item,0,+at,[was.h[at]]));
 was.k.forEach((o,i)=>{for(const at in o)if(o[at]!==now.k[i][at])out.push(put(ch,0x2A,item,i,+at,[o[at]]))});return out};
async function pump(){if(busy)return;busy=1;const mine=gen;try{for(let w;mine==gen&&Object.keys(want).length;){await sure();if(mine!=gen||(w=Object.keys(want)[0])===undefined)break;const c=want[w],before=copy(now),m=change(c);
  if(m.length)try{await ask(m)}catch(e){now=before;throw e}if(want[w]===c)delete want[w];if(mine==gen)show()}if(mine==gen&&was)say('You hear it on the next note. Nothing is saved to disk.')}
 catch(e){if(mine==gen){want={};say(e.message,1);openProg(1)}}finally{busy=0;if(Object.keys(want).length)pump()}}
const go=(w,c)=>{if(!now)return;want[w]=c;pump()};
// ---- the panel
const kn=(id,name,s)=>`<div class="k${s?' s':''}" data-p="${id}" tabindex=0 role=slider aria-label="${name}"><span>${name}</span><div>${SCALE}<i></i><b></b><u></u></div></div>`;
const SCALE='<svg viewBox="0 0 62 62">'+Array.from({length:11},(_,i)=>{const a=(i*28-140)*Math.PI/180,x=r=>31+Math.sin(a)*r,y=r=>31-Math.cos(a)*r;return`<path d="M${x(23.5)} ${y(23.5)}L${x(i%5?26:27.5)} ${y(i%5?26:27.5)}"/>`}).join('')+'</svg>';
const inj=i=>`<div class=j><span class=h data-i=${i} role=button aria-label="${IN[i][0]} input"></span><span>${IN[i][0]}</span>${kn('m'+i,'AMT',1)}</div>`;
const outj=s=>`<div class="j o"><span class=h data-o=${s} role=button aria-label="${OUT[s]} output"></span><span>${OUT[s]}</span></div>`;
const mod=(t,sub,knobs,jacks,id)=>`<div class=m${id?' id='+id:''}><h3>${t}<small>${sub}</small></h3><div class=kn>${knobs}</div><div class=jk>${jacks}</div></div>`;
$('r1').innerHTML=mod('VCO','PITCH',kn('tune','TUNE'),inj(0)+inj(1))+mod('VCF','FILTER',kn('cut','CUTOFF')+kn('res','RESO')+kn('trk','KEY TRK'),inj(2)+inj(3)+inj(4))
 +mod('VCA','VOLUME',kn('lvl','LEVEL')+kn('vel','VELO'),inj(5)+inj(6)+inj(7))+mod('PAN','STEREO',kn('pan','PAN'),inj(8)+inj(9)+inj(10));
$('r2').innerHTML=mod('ENV 1','VOLUME',kn('a1','A')+kn('d1','D')+kn('s1','S')+kn('r1','R'),outj(9))+mod('ENV 2','FILTER',kn('a2','A')+kn('d2','D')+kn('s2','S')+kn('r2','R'),outj(10))
 +mod('LFO 1','VIBRATO',kn('w1','WAVE')+kn('l1r','RATE')+kn('l1d','DEPTH')+kn('l1y','DELAY')+kn('l1m','WHEEL'),inj(11)+inj(12)+inj(13)+outj(7))
 +mod('LFO 2','',kn('w2','WAVE')+kn('l2r','RATE')+kn('l2d','DEPTH')+kn('l2y','DELAY'),outj(8))+mod('CONTROL','',`<div class=jk>${[5,6,1,2,3,4,11,12,13,14].map(outj).join('')}</div>`,'','ctl');
const rig=$('rig'),W=1320,H=700;let rot=false,sc=1,ox=0,oy=0;
function size(){rot=innerHeight>innerWidth;const vw=rot?innerHeight:innerWidth,vh=rot?innerWidth:innerHeight;sc=Math.min(vw/W,vh/H);ox=(vw-W*sc)/2;oy=(vh-H*sc)/2;
 rig.style.transform=rot?`translate(${innerWidth-oy}px,${ox}px) rotate(90deg) scale(${sc})`:`translate(${ox}px,${oy}px) scale(${sc})`;cables()}
const toRig=e=>rot?[(e.clientY-ox)/sc,(innerWidth-oy-e.clientX)/sc]:[(e.clientX-ox)/sc,(e.clientY-oy)/sc];
const ctr=el=>{let x=el.offsetWidth/2,y=el.offsetHeight/2;for(let e=el;e&&e!=rig;e=e.offsetParent){x+=e.offsetLeft;y+=e.offsetTop}return[x,y]};
// a knob's value: what the S2000 has, or where the finger is
const kval=id=>want[id]?want[id].v:/^m\d+$/.test(id)?amtOf(now,+id.slice(1)):pv(now,id);
const krange=id=>/^m\d+$/.test(id)?[-50,50]:[P[id][2],P[id][3]];
const ktext=(id,v)=>/^w\d$/.test(id)?WAVES[v]:krange(id)[0]<0&&v>0?'+'+v:''+v;
function knobShow(d){const id=d.dataset.p,[lo,hi]=krange(id),v=now?kval(id):lo,f=(v-lo)/(hi-lo),nm=d.getAttribute('aria-label');d.querySelector('i').style.transform=d.querySelector('u').style.transform=`rotate(${f*280-140}deg)`;
 d.firstChild.textContent=d.classList.contains('d')||/^w\d$/.test(id)?ktext(id,v):nm;d.setAttribute('aria-valuenow',v);d.setAttribute('aria-valuetext',ktext(id,v))}
document.querySelectorAll('.k').forEach(d=>{const id=d.dataset.p,[lo,hi]=krange(id);let y=null,acc=0,tapped=0;
 const set=v=>{v=lim(Math.round(v),lo,hi);if(v===kval(id))return;/^m\d+$/.test(id)?go(id,{t:'a',i:+id.slice(1),v}):go(id,{t:'p',id,v});knobShow(d);cables()};
 d.onpointerdown=e=>{if(!now)return;e.preventDefault();d.setPointerCapture(e.pointerId);if(e.timeStamp-tapped<300)set(lo<0?0:kval(id));tapped=e.timeStamp;y=toRig(e);acc=0;d.classList.add('d');knobShow(d)};
 d.onpointermove=e=>{if(!y)return;const p=toRig(e);acc+=((y[1]-p[1])+(p[0]-y[0])*.5)*(hi-lo)/170;y=p;const n=Math.trunc(acc);if(n){acc-=n;set(kval(id)+n)}};
 d.onpointerup=d.onpointercancel=()=>{y=null;d.classList.remove('d');knobShow(d)};
 d.addEventListener('wheel',e=>{e.preventDefault();if(now)set(kval(id)+(e.deltaY<0?1:-1))},{passive:false});
 d.onkeydown=e=>{const u={ArrowUp:1,ArrowRight:1,ArrowDown:-1,ArrowLeft:-1}[e.key];if(u&&now){e.preventDefault();set(kval(id)+u)}}});
// ---- the cables: hanging from the output to the input, a bit of slack
const jackOut=s=>document.querySelector(`.h[data-o="${s}"]`),jackIn=i=>document.querySelector(`.h[data-i="${i}"]`);
const sag=([x1,y1],[x2,y2])=>{const y=Math.min(Math.max(y1,y2)+24+Math.abs(x2-x1)*.3,H+20);return`M${x1} ${y1}C${x1+(x2-x1)/3} ${y},${x2-(x2-x1)/3} ${y},${x2} ${y2}`};   // slack grows with the distance across, as a cable hangs
const wire=(a,b,c,faint)=>{const z=faint?' class="z"':'',d=sag(a,b),plug=([x,y])=>`<circle cx="${x}" cy="${y}" r="9" fill="#17181a"></circle><circle cx="${x}" cy="${y}" r="6" fill="${c}"></circle>`;
 return`<path d="${d}" stroke="#0007" stroke-width="10"${z}></path><path d="${d}" stroke="${c}" stroke-width="6"${z}></path><path d="${d}" stroke="#fff5" stroke-width="1.5" transform="translate(-1.5,-1.5)"${z}></path>${plug(a)}${plug(b)}`};
let drag=null,sel=null;
function cables(){let s='';if(now)IN.forEach((_,i)=>{if(drag&&drag.from===i)return;if(!plugged(now,i))return;const src=srcOf(now,i),o=jackOut(src);if(o)s+=wire(ctr(o),ctr(jackIn(i)),COL[src],!amtOf(now,i))});
 if(drag&&drag.moved)s+=wire(ctr(jackOut(drag.src)),drag.at,COL[drag.src]);$('cab').innerHTML=s;
 document.querySelectorAll('.h[data-o]').forEach(h=>h.classList.toggle('sel',sel==+h.dataset.o))}
// patch: source s into input i (an amount if it had none); unplug; move from one input to another
const patch=(i,s,a)=>{if(IN[i][1]==null&&s!=7){const h=jackIn(i);h.classList.remove('no');void h.offsetWidth;h.classList.add('no');say('VIB only takes LFO 1.',1);return}
 if(IN[i][1]!=null)want['src'+i]={t:'s',i,v:s};const was0=amtOf(now,i);if(a!==undefined||!was0)want['m'+i]={t:'a',i,v:a!==undefined?a:25};pump();show()};
const unplug=i=>{if(IN[i][1]==null)want['m'+i]={t:'a',i,v:0};else want['src'+i]={t:'s',i,v:0};pump();show()};
rig.addEventListener('pointerdown',e=>{const h=e.target.closest('.h');if(!h||!now)return;e.preventDefault();rig.setPointerCapture(e.pointerId);
 if(h.dataset.o){drag={src:+h.dataset.o,at:toRig(e),start:toRig(e),moved:0};return}
 const i=+h.dataset.i;if(sel!=null&&!plugged(now,i)){patch(i,sel);sel=null;cables();return}
 drag=plugged(now,i)?{src:srcOf(now,i),from:i,amt:amtOf(now,i),at:toRig(e),start:toRig(e),moved:0}:null;sel=null;cables()});
rig.addEventListener('pointermove',e=>{if(!drag)return;drag.at=toRig(e);if(Math.hypot(drag.at[0]-drag.start[0],drag.at[1]-drag.start[1])>8)drag.moved=1;if(drag.moved)cables()});
rig.addEventListener('pointerup',e=>{if(!drag)return;const d=drag;drag=null;const t=document.elementFromPoint(e.clientX,e.clientY),h=t&&t.closest('.h[data-i]'),j=h?+h.dataset.i:null;
 if(!d.moved){if(d.from!==undefined)unplug(d.from);else sel=sel===d.src?null:d.src;cables();return}
 if(d.from!==undefined){if(j===d.from){cables();return}if(j!==null&&(IN[j][1]!=null||d.src==7)){unplug(d.from);patch(j,d.src,d.amt)}else unplug(d.from)}
 else if(j!==null)patch(j,d.src);cables()});
rig.addEventListener('pointercancel',()=>{drag=null;cables()});
function show(){document.querySelectorAll('.k').forEach(knobShow);$('u').disabled=!now||!undoMsgs().length;cables()}
async function openProg(quiet){const mine=++gen;want={};item=+$('p').value;keep('prog',$('p').selectedOptions[0].text);$('u').disabled=$('g').disabled=1;now=null;if(!quiet)say('Reading the program...');
 try{const s=await readProg(item);if(mine!=gen)return;if(!s.k.length)throw Error('This program has no keygroups.');was=s;now=copy(s);
  $('g').replaceChildren(new Option(s.k.length>1?`ALL ${s.k.length} KEYGROUPS`:'1 KEYGROUP',-1),...(s.k.length>1?s.k.map((_,i)=>new Option('KEYGROUP '+(i+1),i)):[]));$('g').disabled=s.k.length<2;show();
  if(!quiet)say('Drag a cable from an output to an input. Tap an input to pull its cable. To hear it, select this program on the S2000.')}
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
['C','D','E','F','G','A','B','C','D','E','F','G'].forEach((t,i)=>{const b=document.createElement('button'),n=48+[0,2,4,5,7,9,11,12,14,16,17,19][i];b.textContent=t;$('keys').append(b);const off=()=>{if(held[i]){held[i]=0;tx(0x80,n,0);b.classList.remove('d')}};
 b.onpointerdown=e=>{e.preventDefault();e.stopPropagation();b.setPointerCapture(e.pointerId);held[i]=1;tx(0x90,n,100);b.classList.add('d')};b.onpointerup=b.onpointercancel=off;addEventListener('blur',off)});
addEventListener('resize',size);document.oncontextmenu=e=>e.preventDefault();size();show();start();
</script><script src=/rs.js></script></html>
)PANLG";
