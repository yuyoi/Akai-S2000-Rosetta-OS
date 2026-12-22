// The page /scope. Made by build.ps1 from hw/colour_screen/page_scope/page_scope.html: change that one, not this.
#pragma once
static const char PAGESCOPE[] PROGMEM = R"PSCOP(<!doctype html><html lang=en><meta charset=utf-8><script>try{if(!/full/.test(location.search)&&!(window.CSS&&CSS.supports&&CSS.supports('display','grid')&&window.Promise&&window.fetch))location.replace('/lite')}catch(e){}</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#070908">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000 scopes</title>
<style>
*{box-sizing:border-box;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
/* Scopes for the S2000: one for everything, one per MIDI channel. The panel reads the S2000's 32 voices (channel, key, loudness)
   about 8 times a second; this page draws each sounding note's wave at its pitch and loudness. Notes and loudness are real,
   the wave's shape is drawn: the panel has no audio input. */
body{margin:0;height:100vh;overflow:hidden;background:#070908;color:#9fb8a6;font:700 10px/1 "Helvetica Neue Condensed","Arial Narrow","Roboto Condensed",Arial,sans-serif;letter-spacing:.5px}
#top{position:fixed;left:0;right:0;top:0;height:34px;display:flex;align-items:center;gap:6px;padding:0 max(8px,env(safe-area-inset-right)) 0 max(8px,env(safe-area-inset-left));background:#0c0f0d;box-shadow:0 1px 0 #ffffff12}
#top b{font-size:13px;letter-spacing:1.8px;color:#7dffb0;text-shadow:0 0 8px #2bff8a66;margin-right:auto;white-space:nowrap}
button,a.b{font:inherit;letter-spacing:1px;color:#cfe9d8;background:#151a17;border:1px solid #2f3a33;border-radius:4px;height:24px;min-width:34px;padding:0 9px;display:flex;align-items:center;justify-content:center;text-decoration:none;cursor:pointer}
button.on{background:#1d3a2a;border-color:#4fe08f;color:#fff}
#say{position:fixed;left:0;right:0;bottom:max(4px,env(safe-area-inset-bottom));text-align:center;font-weight:400;color:#6f8a78;pointer-events:none}#say.bad{color:#ff8a6a}
canvas{position:fixed;left:0;top:34px;display:block;touch-action:manipulation}
#rsb{margin:0}
</style>
<div id=top><b>SCOPES</b><button data-m=16 class=on>16</button><button data-m=8>8</button><button data-m=2>2</button><button data-m=1>1</button><button id=fr title="Hold the picture">HOLD</button><a class=b href=/>BACK</a></div>
<canvas id=cv></canvas><div id=say>connecting</div>
<script>
const $=i=>document.getElementById(i),cv=$('cv'),cx=cv.getContext('2d'),NAMES='C C# D D# E F F# G G# A A# B'.split(' ');
let ws,up=0,mode=+(localStorage.scMode||16),pick=JSON.parse(localStorage.scPick||'[0,1]'),hold=0,seen=0,old=0,nseen=0;
// what sounds: key "ch:key" -> {ch,key,want,lvl} ; lvl eases toward want between the panel's looks
const V=new Map();
function say(t,b){$('say').textContent=t;$('say').className=b?'bad':''}
function go(){ws=new WebSocket('ws://'+location.hostname+':81/');ws.binaryType='arraybuffer';
 ws.onopen=()=>{up=1;ws.send('scope');say('')};
 ws.onmessage=e=>{if(typeof e.data!='string'||e.data.slice(0,3)!='vox')return;
  if(e.data=='vox old'){old=1;say('This needs Rosetta 0.49J or newer on the S2000',1);return}
  old=0;seen=performance.now();nseen++;if(hold)return;
  for(const v of V.values())v.want=0;
  for(const w of e.data.split(' ').slice(1)){const ch=parseInt(w[0],16),key=parseInt(w.slice(1,3),16),l=parseInt(w.slice(3),16)/4095,k=ch+':'+key;
   const v=V.get(k);if(v)v.want=Math.max(v.want,l);else V.set(k,{ch,key,want:l,lvl:0,ph:Math.random()})}};
 ws.onclose=()=>{up=0;say('The panel is not there: trying again',1);setTimeout(go,1500)}}
go();
setInterval(()=>{if(up&&!old&&performance.now()-seen>3000)say('No voices from the S2000 yet (is it on, and a disk not loading?)',1);else if(up&&!old&&$('say').className)say('')},1000);
// each channel its own colour and wave: 0 saw, 1 square, 2 triangle, 3 sine; channel 10 = drums = a noisy burst
const HUE=[150,190,90,40,280,330,210,20,60,0,170,250,120,300,230,10],SHAPE=c=>c==9?4:c%4;
function wave(s,ph){const p=ph-Math.floor(ph);switch(s){case 0:return 1-2*p;case 1:return p<.5?.8:-.8;case 2:return p<.5?4*p-1:3-4*p;case 3:return Math.sin(6.2832*p);
 default:{const n=Math.sin(ph*91.7)*43758.5453;return(n-Math.floor(n))*2-1}}}
function sizes(){const r=devicePixelRatio||1,w=innerWidth,h=innerHeight-34;cv.width=w*r;cv.height=h*r;cv.style.width=w+'px';cv.style.height=h+'px';cx.setTransform(r,0,0,r,0,0)}
addEventListener('resize',sizes);sizes();
function tiles(){const w=cv.clientWidth,h=cv.clientHeight-14,mh=mode>=8?Math.round(h*.34):mode==2?Math.round(h*.4):0,t=[];
 t.push({x:4,y:4,w:w-8,h:(mode==1?h:mode>=8?mh:mh)-8,ch:-1});
 if(mode==1){t[0].ch=pick[0];return t}
 const n=mode==16?16:mode==8?8:2,cols=mode==16?(w>h?8:4):mode==8?(w>h?4:2):(w>h?2:1),rows=Math.ceil(n/cols),gy=mh,cw=(w-4)/cols,chh=(h-gy-4)/rows;
 const list=mode==2?pick:mode==8?busiest():[...Array(16).keys()];
 for(let i=0;i<n;i++)t.push({x:4+(i%cols)*cw,y:gy+Math.floor(i/cols)*chh,w:cw-4,h:chh-4,ch:list[i]});return t}
function busiest(){const s=Array(16).fill(0);for(const v of V.values())s[v.ch]+=v.lvl+(v.want>0?1:0);
 return[...Array(16).keys()].sort((a,b)=>s[b]-s[a]||a-b).slice(0,8).sort((a,b)=>a-b)}
cv.onclick=e=>{const r=cv.getBoundingClientRect(),x=e.clientX-r.left,y=e.clientY-r.top;for(const t of tiles())if(t.ch>=0&&x>=t.x&&x<t.x+t.w&&y>=t.y&&y<t.y+t.h){
 if(mode==1){mode=16}else{pick=[t.ch,pick[0]==t.ch?pick[1]:pick[0]];mode=mode==2?1:2;if(mode==1)pick=[t.ch,pick[1]]}save();return}};
function save(){localStorage.scMode=mode;localStorage.scPick=JSON.stringify(pick);for(const b of document.querySelectorAll('[data-m]'))b.className=+b.dataset.m==mode?'on':''}
for(const b of document.querySelectorAll('[data-m]'))b.onclick=()=>{mode=+b.dataset.m;save()};save();
$('fr').onclick=()=>{hold=!hold;$('fr').className=hold?'on':''};
function draw(t){const now=performance.now()/1000,dt=Math.min(.1,now-(draw.l||now));draw.l=now;
 if(!hold)for(const[k,v]of V){v.lvl+=(v.want-v.lvl)*Math.min(1,dt*(v.want>v.lvl?18:6));if(v.want==0&&v.lvl<.004)V.delete(k)}
 const w=cv.clientWidth,h=cv.clientHeight;cx.fillStyle='#070908';cx.fillRect(0,0,w,h);
 for(const T of tiles())scope(T,T.ch<0?[...V.values()]:[...V.values()].filter(v=>v.ch==T.ch),hold?draw.h:now);
 if(!hold)draw.h=now;requestAnimationFrame(draw)}
function scope(T,vs,now){const{x,y,w,h,ch}=T,mid=y+h/2,big=ch<0||mode<=2,hue=ch<0?140:HUE[ch];
 cx.fillStyle='#0b100d';cx.fillRect(x,y,w,h);cx.strokeStyle='#18241d';cx.lineWidth=1;cx.beginPath();
 for(let i=1;i<8;i++){const gx=x+w*i/8;cx.moveTo(gx,y);cx.lineTo(gx,y+h)}for(let i=1;i<4;i++){const gy=y+h*i/4;cx.moveTo(x,gy);cx.lineTo(x+w,gy)}cx.stroke();
 cx.strokeStyle='#22332a';cx.strokeRect(x+.5,y+.5,w-1,h-1);
 // the lowest note holds the picture still (a triggered scope); the window shows about 3 of its cycles
 let lo=null,sum=0;for(const v of vs){sum+=v.lvl;if(!lo||v.key<lo.key)lo=v}
 const f0=lo?440*Math.pow(2,(lo.key-69)/12):110,win=Math.min(.04,Math.max(.004,3/f0)),t0=lo?now-((now*f0)%1)/f0:now;
 const g=1/Math.max(1,Math.sqrt(vs.length))*.9,n=Math.max(60,Math.min(w,400)|0);
 cx.beginPath();for(let i=0;i<=n;i++){const tt=t0+win*i/n;let s=0;for(const v of vs){const f=440*Math.pow(2,(v.key-69)/12);s+=v.lvl*wave(SHAPE(v.ch),tt*f+(v===lo?0:v.ph))}
  const yy=mid-Math.max(-1,Math.min(1,s*g))*h*.45;i?cx.lineTo(x+w*i/n,yy):cx.moveTo(x,yy)}
 cx.lineJoin='round';cx.strokeStyle=`hsla(${hue},100%,60%,.22)`;cx.lineWidth=big?6:4;cx.stroke();cx.strokeStyle=`hsl(${hue},100%,${vs.length?70:40}%)`;cx.lineWidth=big?1.8:1.3;cx.stroke();
 cx.fillStyle=`hsl(${hue},70%,70%)`;cx.font=`700 ${big?12:10}px Arial`;cx.fillText(ch<0?'ALL':'CH '+(ch+1),x+6,y+(big?16:13));
 const names=[...new Set(vs.filter(v=>v.lvl>.02).sort((a,b)=>a.key-b.key).map(v=>NAMES[v.key%12]+(Math.floor(v.key/12)-1)))].slice(0,big?8:3).join(' ');
 cx.fillStyle='#8fb39c';cx.font=`400 ${big?11:9}px Consolas,monospace`;cx.fillText(names,x+(big?60:6),y+(big?16:h-6));
 const m=Math.min(1,sum);cx.fillStyle=`hsla(${hue},100%,60%,.8)`;cx.fillRect(x+w-5,y+h-h*m,3,h*m);
 if(ch<0)cx.fillStyle='#4d6656',cx.font='400 9px Arial',cx.fillText(Math.round(win*1000)+' ms',x+w-44,y+h-6)}
requestAnimationFrame(draw);
</script><script src=/rs.js></script></html>
)PSCOP";
