// RESAMPLE (Rosetta 0.49 on the S2000): one round button, the same on every page that plays (<script src=/rs.js>).
// The S2000's main outs go into its own record input (a cable). Press: the panel sets the S2000 up for a take (MONO,
// start FOOT so it waits for us, the longest length that fits, input monitor off: no feedback), opens REC, ARMs and
// starts it with key events (KEYEV, 0:73D4). Press again: REC once more, Rosetta cuts the take there. Then every setting
// goes back as it was, the current sample too: the S2000 makes a new take its current sample, and a program whose
// keygroups follow the current sample (the RS kit's) would then play the take instead of its own sound. Everything over the lab SysEx (F0 7D 53: 03 poke, 04 peek), through /sx.
#pragma once
static const char RSJS[] PROGMEM = R"JS((()=>{
if(window.rsOn)return;window.rsOn=1;
const H=b=>b.map(x=>x.toString(16).padStart(2,0)).join(''),F=s=>(s.match(/../g)||[]).map(x=>parseInt(x,16)),N=(v,n)=>Array.from({length:n},(_,k)=>v>>4*(n-1-k)&15);
const L=(...a)=>[0xF0,0x7D,0x53,...a,0xF7],peek=(at,n)=>L(4,...N(0,4),...N(at,4),...N(n,2)),poke=(at,b)=>L(3,...N(0,4),...N(at,4),...N(b.length,2),...b.flatMap(x=>N(x,2)));
const split=b=>{const r=[];let m=null;for(const x of b){if(x==0xF0)m=[];if(m)m.push(x);if(x==0xF7&&m){r.push(m);m=null}}return r};
const wait=ms=>new Promise(r=>setTimeout(r,ms)),keep=(k,v)=>{try{if(v===undefined)return localStorage[k];if(v===null)localStorage.removeItem(k);else localStorage[k]=v}catch(e){}};
let line=Promise.resolve();
const sx=ms=>line=line.catch(()=>0).then(async()=>{const c=new AbortController(),t=setTimeout(()=>c.abort(),12000);let a,x;
 try{a=await fetch('/sx',{method:'POST',headers:{'Content-Type':'text/plain'},body:H(ms.flat()),signal:c.signal});x=await a.text()}catch(e){throw Error('The panel is gone')}finally{clearTimeout(t)}
 if(!a.ok)throw Error(x);return split(F(x))});
const data=m=>{if(!m||m[1]!=0x7D||m[3]!=0x44)throw Error('The S2000 did not answer');const d=m.slice(4,-1);return Array.from({length:d.length>>1},(_,i)=>d[2*i]<<4|d[2*i+1]).slice(4)};
const rd=async(at,n)=>data((await sx([peek(at,n)]))[0]);
const wr=async(at,b)=>{const g=data((await sx([poke(at,b),peek(at,b.length)])).pop());if(g.some((v,i)=>v!=b[i]))throw Error('A setting did not arrive. Try again.')};
const key=k=>wr(0x73D4,[k]),le=v=>[v&255,v>>8&255,v>>16&255,v>>>24],u32=(b,i)=>(b[i]|b[i+1]<<8|b[i+2]<<16|b[i+3]<<24)>>>0;
const mode=async()=>(await rd(0x762B,2)).join(',');
// ---- the button
const st=document.createElement('style');st.textContent=`#rsb{position:fixed;right:14px;bottom:14px;z-index:99;width:74px;height:74px;border-radius:50%;border:0;
 background:#2a1416;color:#fff;font:700 10px/1.1 "Helvetica Neue",Arial,sans-serif;letter-spacing:.5px;box-shadow:0 3px 14px #0008;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:4px;padding:0}
 #rsb i{width:20px;height:20px;border-radius:50%;background:#e0453a;display:block}#rsb.on{background:#e0453a}#rsb.on i{background:#fff;border-radius:3px;width:16px;height:16px}
 #rsb.on{animation:rsp 1.2s ease-in-out infinite}@keyframes rsp{50%{box-shadow:0 0 0 10px #e0453a33}}#rsb:disabled{opacity:.6}
 #rss{position:fixed;right:96px;bottom:22px;z-index:99;max-width:min(60vw,320px);background:#000c;color:#fff;font:600 13px/1.3 "Helvetica Neue",Arial,sans-serif;padding:8px 10px;border-radius:8px;display:none}
 #rsb:focus-visible{outline:2px solid #fff;outline-offset:3px}`;document.head.appendChild(st);
const b=document.createElement('button');b.id='rsb';b.setAttribute('aria-label','Resample: record what the S2000 plays into a new sample');b.innerHTML='<i></i><span>RESAMPLE</span>';
const s=document.createElement('div');s.id='rss';s.setAttribute('role','status');document.body.append(b,s);
let tT=0;const say=(t,ms)=>{s.textContent=t;s.style.display=t?'block':'none';clearTimeout(tT);if(ms)tT=setTimeout(()=>s.style.display='none',ms)};
const show=()=>{const o=JSON.parse(keep('rs')||'null');b.classList.toggle('on',!!o);b.querySelector('span').textContent=o?clock(o):'RESAMPLE';b.setAttribute('aria-pressed',!!o)};
const clock=o=>{const t=Math.max(0,(Date.now()-o.t)/1000|0);return 'STOP '+(t/60|0)+':'+String(t%60).padStart(2,0)};
setInterval(show,500);show();
async function start(){
 const ver=await sx([L(5)]);const vv=ver[0];if(!vv||vv[3]!=0x45)throw Error('The S2000 did not answer');const d=vv.slice(4,-1),w=(d[0]<<4|d[1])<<8|(d[2]<<4|d[3]);
 if(w<0x49)throw Error('RESAMPLE needs Rosetta 0.49 on the S2000.');
 const m=await mode();if(m.startsWith('4,'))throw Error('Leave the S2000\'s REC page first, then press RESAMPLE.');
 const g=await rd(0x7500,0x58),free=u32(g,0x45),want=Math.min(free-0x1000,300*44100);
 if(want<0x3000)throw Error('The S2000 has no memory free for a new sample.');
 const cur=await rd(0x7639,2),o={t:0,st:g[0],tr:g[2],len:u32(g,8),mon:g[0x57],max:want,cur};keep('rs',JSON.stringify(o));
 await wr(0x7500,[0]);await wr(0x7502,[2]);await wr(0x7508,le(want));await wr(0x7557,[0]);
 await key(0xC2);let ok=0;for(let i=0;i<30&&!ok;i++){await wait(150);ok=(await mode())=='4,5'}
 if(!ok)throw Error('The S2000 did not open its REC page.');
 await wait(300);await key(0x41);await wait(700);await key(0xC2);await wait(300);
 o.t=Date.now();keep('rs',JSON.stringify(o));
 say(`Recording (mono, the left input), up to ${(want/44100/60|0)}:${String(want/44100%60|0).padStart(2,0)}. Play! Press again to stop.`,6000)}
async function stop(){
 const o=JSON.parse(keep('rs')||'null');if(!o)return;
 if(o.t){await key(0xC2);let m='';for(let i=0;i<40;i++){await wait(150);m=await mode();if(!m.startsWith('4,'))break;if(i==12)await key(0xC2)}
  if(m.startsWith('4,'))say('The S2000 is still on its REC page: press its REC key to stop.');
  else{o.made=(await rd(0x7639,1))[0];for(let i=0;i<4&&m!='0,0';i++){await wait(500);await key(0xC0);await wait(400);m=await mode()}}}   // C0 = EXIT, until its main page
 await wr(0x7500,[o.st]);await wr(0x7502,[o.tr]);await wr(0x7508,le(o.len));await wr(0x7557,[o.mon]);if(o.cur)await wr(0x7639,o.cur);keep('rs',null);show();
 const sec=o.t?((Date.now()-o.t)/1000).toFixed(1):0;say(o.t?`Done: a new ${sec} s sample in the S2000's memory${o.made!=null?' (sample '+(o.made+1)+')':''}. Your sounds and its REC settings are back as they were.`:'Its REC settings are back as they were.',9000)}
b.onclick=async()=>{b.disabled=true;try{if(keep('rs'))await stop();else{say('Setting up the take...');await start()}}
 catch(e){say(e.message);if(keep('rs')&&!JSON.parse(keep('rs')).t){try{await stop()}catch(_){}}}finally{b.disabled=false;show()}};
})();)JS";
