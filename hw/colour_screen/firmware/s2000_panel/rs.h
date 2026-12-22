// RESAMPLE (Rosetta 0.49 on the S2000): one round button, the same on every page that plays (<script src=/rs.js>).
// On board, no cable: the hi code copies the chip's FX line (the voices' send mix) into free sample memory while
// you play, and files it as a new sample "RESAMPLE nn" when you press again (src/rosetta_resample.asm). The panel
// only talks to its control block (the hi header's +5E points at it) over the lab SysEx (F0 7D 53: 03 poke, 04 peek), through /sx.
#pragma once
static const char RSJS[] PROGMEM = R"JS((()=>{
if(window.rsOn)return;window.rsOn=1;
const H=b=>b.map(x=>x.toString(16).padStart(2,0)).join(''),F=s=>(s.match(/../g)||[]).map(x=>parseInt(x,16)),N=(v,n)=>Array.from({length:n},(_,k)=>v>>4*(n-1-k)&15);
const L=(...a)=>[0xF0,0x7D,0x53,...a,0xF7],peek=(sg,at,n)=>L(4,...N(sg,4),...N(at,4),...N(n,2)),poke=(sg,at,b)=>L(3,...N(sg,4),...N(at,4),...N(b.length,2),...b.flatMap(x=>N(x,2)));
const split=b=>{const r=[];let m=null;for(const x of b){if(x==0xF0)m=[];if(m)m.push(x);if(x==0xF7&&m){r.push(m);m=null}}return r};
const wait=ms=>new Promise(r=>setTimeout(r,ms)),keep=(k,v)=>{try{if(v===undefined)return localStorage[k];if(v===null)localStorage.removeItem(k);else localStorage[k]=v}catch(e){}};
let line=Promise.resolve();
const sx=ms=>line=line.catch(()=>0).then(async()=>{const c=new AbortController(),t=setTimeout(()=>c.abort(),12000);let a,x;
 try{a=await fetch('/sx',{method:'POST',headers:{'Content-Type':'text/plain'},body:H(ms.flat()),signal:c.signal});x=await a.text()}catch(e){throw Error('The panel is gone')}finally{clearTimeout(t)}
 if(!a.ok)throw Error(x);return split(F(x))});
const data=m=>{if(!m||m[1]!=0x7D||m[3]!=0x44)throw Error('The S2000 did not answer');const d=m.slice(4,-1);return Array.from({length:d.length>>1},(_,i)=>d[2*i]<<4|d[2*i+1]).slice(4)};
const HI=0x4000,rd=async(sg,at,n)=>data((await sx([peek(sg,at,n)]))[0]);
const wr=async(sg,at,b)=>{const g=data((await sx([poke(sg,at,b),peek(sg,at,b.length)])).pop());if(g.some((v,i)=>v!=b[i]))throw Error('A setting did not arrive. Try again.')};
const u32=(b,i)=>(b[i]|b[i+1]<<8|b[i+2]<<16|b[i+3]<<24)>>>0;
const AK='0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.';
let blk=0;
async function find(){
 const ver=await sx([L(5)]);const vv=ver[0];if(!vv||vv[3]!=0x45)throw Error('The S2000 did not answer');const d=vv.slice(4,-1),w=(d[0]<<4|d[1])<<8|(d[2]<<4|d[3]);
 if(w<0x49)throw Error('RESAMPLE needs Rosetta 0.49 on the S2000.');
 const p=await rd(HI,0x5E,2);blk=p[0]|p[1]<<8;if(blk<0x100||blk>0x4400)throw Error('This Rosetta build has no on-board RESAMPLE.');return blk}
const state=async()=>{const g=await rd(HI,blk,14);return{st:g[1],why:g[3],words:u32(g,4),idx:g[12],num:g[13]}};
// ---- the button
const st=document.createElement('style');st.textContent=`#rsb:not(.bar){position:fixed;right:14px;bottom:14px;z-index:99;width:74px;height:74px;border-radius:50%;border:0;
 background:#2a1416;color:#fff;font:700 10px/1.1 "Helvetica Neue",Arial,sans-serif;letter-spacing:.5px;box-shadow:0 3px 14px #0008;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:4px;padding:0}
 #rsb i{width:20px;height:20px;border-radius:50%;background:#e0453a;display:block}#rsb.on:not(.bar){background:#e0453a}#rsb.on i{background:#fff;border-radius:3px;width:16px;height:16px}
 #rsb.on:not(.bar){-webkit-animation:rsp 1.2s ease-in-out infinite;animation:rsp 1.2s ease-in-out infinite}#rsb.bar{--on:#e0453a}@-webkit-keyframes rsp{50%{box-shadow:0 0 0 10px #e0453a33}}@keyframes rsp{50%{box-shadow:0 0 0 10px #e0453a33}}#rsb:disabled{opacity:.6}
 #rss{position:fixed;right:96px;bottom:22px;z-index:99;max-width:320px;max-width:min(60vw,320px);background:#000c;color:#fff;font:600 13px/1.3 "Helvetica Neue",Arial,sans-serif;padding:8px 10px;border-radius:8px;display:none}
 #rsb:focus-visible{outline:2px solid #fff;outline-offset:3px}
 :where(#rsb.bar){display:inline-flex;align-items:center;gap:6px;font:700 12px/1 "Helvetica Neue",Arial,sans-serif;letter-spacing:.5px;padding:9px 12px;border-radius:6px;border:1.5px solid #d23b2e;background:none;color:#d23b2e;cursor:pointer}
 :where(#rsb.bar .led){width:9px;height:9px;border-radius:50%;background:#d23b2e}:where(#rsb.bar.on){background:#d23b2e;color:#fff}:where(#rsb.bar.on .led){background:#fff;border-radius:2px}
 @supports not (display:grid){[id=rsb].bar{display:-webkit-inline-flex;display:inline-flex;-webkit-align-items:center;align-items:center;font:700 12px/1 "Helvetica Neue",Arial,sans-serif;letter-spacing:.5px;padding:9px 12px;border-radius:6px;border:1.5px solid #d23b2e;background:none;color:#d23b2e}[id=rsb].bar .led{width:9px;height:9px;border-radius:50%;background:#d23b2e;margin-left:6px}[id=rsb].bar.on{background:#d23b2e;color:#fff}[id=rsb].bar.on .led{background:#fff;border-radius:2px}#rsb:not(.bar) i{margin-bottom:4px}}`;document.head.appendChild(st);   // (the @supports part: old browsers, no :where(), no gap in flex)
const b=document.createElement('button');b.id='rsb';b.setAttribute('aria-label','Resample: the S2000 records what it plays into a new sample');b.innerHTML='<i></i><span class=t>RESAMPLE</span>';
const s=document.createElement('div');s.id='rss';s.setAttribute('role','status');
// a page with <span id=rsslot> gets a key in its own bar (its own button look + lamp); the others get the round button in the corner
const slot=document.getElementById('rsslot');if(slot){b.className='bar';b.innerHTML='<span class=t>RESAMPLE</span><span class=led></span>';slot.replaceWith(b);s.style.right='14px';document.body.append(s)}else document.body.append(b,s);
let tT=0;const say=(t,ms)=>{s.textContent=t;s.style.display=t?'block':'none';clearTimeout(tT);if(ms)tT=setTimeout(()=>s.style.display='none',ms)};
const show=()=>{const o=JSON.parse(keep('rs')||'null'),w=o?clock(o):'RESAMPLE',x=b.querySelector('.t');b.classList.toggle('on',!!o);if(x.textContent!=w)x.textContent=w;const l=b.querySelector('.led');if(l)l.classList.toggle('on',!!o);if(b.getAttribute('aria-pressed')!=''+!!o)b.setAttribute('aria-pressed',!!o)};   // only what changed: an old tablet repaints for every touch
const clock=o=>{const t=Math.max(0,(Date.now()-o.t)/1000|0);return 'STOP '+(t/60|0)+':'+String(t%60).padStart(2,0)};
setInterval(show,500);show();
async function start(){
 await find();const g=await state();if(g.st==1)throw Error('It is already recording.');
 await wr(HI,blk+2,[64]);await wr(HI,blk+8,[0,0,0,0]);await wr(HI,blk,[1]);
 let r;for(let i=0;i<20;i++){await wait(120);r=await state();if(r.st==1||r.st==4)break}
 if(r.st==4)throw Error(['','Leave the S2000\'s REC page first.','Switch REV off first.','The S2000 has no room for another sample.'][r.why]||'The S2000 could not start.');
 if(r.st!=1)throw Error('The S2000 did not start recording.');
 keep('rs',JSON.stringify({t:Date.now(),blk,num:r.num}));
 say('Recording what the S2000 plays (mono, before the effect). Play! Press again to stop.',6000)}
async function stop(){
 const o=JSON.parse(keep('rs')||'null');if(!o)return;blk=o.blk;
 await wr(HI,blk,[2]);let r;for(let i=0;i<40;i++){await wait(150);r=await state();if(r.st!=1)break}
 keep('rs',null);show();
 if(r.st==2)say(`Done: RESAMPLE ${String(r.num-1||99).padStart(2,0)}, ${(r.words/44100).toFixed(1)} s, is sample ${r.idx+1} in the S2000's memory. Your sounds stay as they were.`,10000);
 else if(r.st==3)say(r.why==1?'The S2000 was busy (a disk load?) and fell behind: nothing was made.':r.why==2?'The S2000 would not file the sample (too many samples?).':'Too short (under 0.3 s): nothing was made.',8000);
 else say('The S2000 did not answer: press again.',6000)}
async function watch(){const o=JSON.parse(keep('rs')||'null');if(!o||busy)return;try{blk=o.blk;const r=await state();if(r.st!=1){keep('rs',null);show();
 say(r.st==2?`It filled the free memory: RESAMPLE ${String(r.num-1||99).padStart(2,0)}, ${(r.words/44100).toFixed(1)} s, is sample ${r.idx+1}.`:'Recording stopped.',10000)}}catch(e){}}
let busy=0;setInterval(watch,3000);
b.onclick=async()=>{busy=1;b.disabled=true;try{if(keep('rs'))await stop();else{say('Starting...');await start()}}
 catch(e){say(e.message,8000)}finally{busy=0;b.disabled=false;show()}};
})();)JS";
