// The page /303. Made by build.ps1 from hw/colour_screen/page_303/page_303.html: change that one, not this.
#pragma once
static const char PAGE303[] PROGMEM = R"P303(<!doctype html><html lang=en><meta charset=utf-8><script>try{if(!/full/.test(location.search)&&!(window.CSS&&CSS.supports&&CSS.supports('display','grid')&&window.Promise&&window.fetch))location.replace('/lite')}catch(e){}</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#1b1c1e">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000 bass line</title>
<style>
*{box-sizing:border-box;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
/* A brushed silver panel with black print, like the Roland boxes of 1982. Colour is light: the screens and the name take the S2000's theme, every row of keys has its own lamp. */
body{--print:#121315;--on:#ff2d46;margin:0;height:100vh;overflow:hidden;background:#111;color:var(--print);font:700 9px/1 "Helvetica Neue Condensed","Arial Narrow","Roboto Condensed",Arial,sans-serif;letter-spacing:.3px;touch-action:none;overscroll-behavior:none}
#rig{position:fixed;left:0;top:0;transform-origin:0 0;display:grid;grid-template-rows:28px auto minmax(0,1fr) auto;gap:6px;padding:0 max(10px,env(safe-area-inset-right)) max(7px,env(safe-area-inset-bottom)) max(10px,env(safe-area-inset-left));
 background:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='600' height='200'%3E%3Cfilter id='n' x='0' y='0' width='1' height='1'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.006 .75' numOctaves='3' stitchTiles='stitch'/%3E%3CfeColorMatrix values='0 0 0 0 .1 0 0 0 0 .11 0 0 0 0 .13 0 0 0 1.1 -.4'/%3E%3C/filter%3E%3Crect width='600' height='200' filter='url(%23n)'/%3E%3C/svg%3E"),
 linear-gradient(103deg,#dfe2e5,#f6f7f8 14%,#ccd0d4 30%,#eceef0 46%,#bcc1c6 63%,#e8eaec 80%,#c6cacf)}
#rig.rot{transform:rotate(90deg) translateY(-100%);padding:0 max(10px,env(safe-area-inset-bottom)) max(7px,env(safe-area-inset-left)) max(10px,env(safe-area-inset-top))}
/* the black strip with the name */
#strip{display:flex;align-items:center;gap:6px;white-space:nowrap;margin:0 -60px;padding:0 64px;background:#141516;color:#e4e6e8;box-shadow:0 1px 0 #fff}#strip b{font-size:13px;letter-spacing:1.6px;background:var(--mix);-webkit-background-clip:text;background-clip:text;color:#0000}#strip>i{font:italic 700 13px Georgia,"Times New Roman",serif;letter-spacing:.2px}#strip>i{margin:0 auto 0 4px}
#strip a,#strip button{color:#e4e6e8;background:#222427;font:inherit;text-decoration:none;font-size:9px;letter-spacing:1px;border:1px solid #74777a;padding:0 9px;height:24px;display:flex;align-items:center;justify-content:center;gap:6px;border-radius:2px;touch-action:none}#strip button:active{background:#4a4d52}#strip button:disabled{opacity:.45}#strip .led{width:14px;height:6px;border-radius:2px}#new{min-width:68px}#clr{min-width:50px}.n{display:flex;align-items:center;font-size:9px;letter-spacing:1px}.n button{width:28px;padding:0!important;font:700 14px Arial,sans-serif!important}.n span{margin-right:6px}#len{width:24px;text-align:center;font-size:14px;letter-spacing:0}.sm #strip{gap:4px}.sm #strip a,.sm #strip button{padding:0 6px;letter-spacing:.5px}.sm #col{font-size:0}.nb #strip>i,.nb .n span{display:none}.nb #strip b{margin-right:auto}.nb #strip{gap:4px}.nb #strip a,.nb #strip button{padding:0 6px;letter-spacing:.5px}.sm #col i{width:20px}#col i{width:26px;height:6px;border-radius:1px;background:var(--mix)}[hidden]{display:none!important}
:focus-visible{outline:2px solid #2258c7;outline-offset:1px}
canvas{display:block;width:100%;height:100%}.glass{background:#191a1b;padding:4px;border-radius:2px;box-shadow:inset 0 0 0 1px #000,0 1px 0 #fff7;min-width:0;min-height:0}
/* knobs: black skirt, silver cap, printed scale */
#top{display:grid;grid-template-columns:minmax(104px,1.6fr) 46px minmax(0,6fr) minmax(0,2.2fr);gap:8px;height:80px}
.box{display:grid;grid-auto-flow:column;grid-auto-columns:minmax(0,1fr);border:1px solid var(--print);border-radius:3px;padding-top:4px}
.k{display:flex;flex-direction:column;align-items:center;gap:1px;cursor:ns-resize;touch-action:none;min-width:0}.k span{white-space:nowrap}
.k div{position:relative;width:62px;height:62px;display:grid;place-items:center}.k svg{position:absolute;inset:0;width:100%;height:100%;stroke:var(--print);stroke-width:1.1}.k svg text{font:700 7px Arial,sans-serif;stroke:none;fill:var(--print);text-anchor:middle}
.k i{width:38px;height:38px;border-radius:50%;background:repeating-conic-gradient(#0d0e0f 0 8deg,#34363a 8deg 15deg);box-shadow:0 3px 4px #0008;display:grid;place-items:center}
.k b,.k u{position:absolute;left:50%;top:50%}.k b{width:27px;height:27px;margin:-13.5px;border-radius:50%;box-shadow:0 0 0 1px #000;background:conic-gradient(#fff,#a9aeb3 10%,#eef0f1 22%,#8f959a 36%,#f4f5f6 50%,#a3a8ad 60%,#eceeef 72%,#8d9398 86%,#fff)}
.k u{width:3px;height:13px;margin:-13.5px -1.5px 0;transform-origin:50% 13.5px;background:#0b0c0d;border-radius:1px}
.k.big i{width:44px;height:44px;background:repeating-conic-gradient(#0d0e0f 0 6deg,#2c2e31 6deg 12deg)}.k.big b{width:33px;height:33px;margin:-16.5px}.k.big u{height:16px;margin-top:-16.5px;transform-origin:50% 16.5px}
/* the wave: a slide switch */
#wave{border:0;background:none;font:inherit;color:inherit;padding:4px 0 0;display:grid;grid-template-columns:1fr 16px;grid-template-rows:auto 1fr 1fr;gap:3px 5px;align-items:center;touch-action:none}#wave>b{grid-column:1/3;text-align:center}
#wave svg{width:22px;height:12px;fill:none;stroke:var(--print);stroke-width:2}#slot{grid-column:2;grid-row:2/4;width:14px;height:46px;background:#101112;border-radius:2px;box-shadow:0 1px 0 #fff8;padding:2px}#slot:after{content:"";display:block;height:20px;border-radius:1px;background:repeating-linear-gradient(#4b4d50 0 2px,#17181a 2px 4px);box-shadow:0 0 0 1px #000;transition:transform .08s}#wave[aria-checked=true] #slot:after{transform:translateY(22px)}
/* 16 steps: lamps, one long LCD, three rows of keys */
#seq{display:grid;grid-template-columns:40px minmax(0,1fr);grid-template-rows:18px minmax(0,1fr) repeat(3,28px);gap:0;min-height:0}.t{align-self:center;white-space:nowrap;line-height:1.35}
.r{display:grid;grid-template-columns:repeat(16,minmax(0,1fr));padding:0 4px;min-width:0}#lamps{align-items:end;padding-bottom:3px}#lamps div{display:flex;align-items:center;justify-content:center;gap:4px}
.led{display:block;width:8px;height:8px;border-radius:50%;background:#3a3d41;box-shadow:inset 0 1px 1px #000a,0 0 0 1px #0009}.led.on{background:radial-gradient(#fff 12%,var(--on) 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px var(--on)}
.f .led{width:min(24px,52%);height:7px;border-radius:2px}.f .led.on{background:linear-gradient(90deg,var(--on),#fff 50%,var(--on))}.two .led{width:34%}.f.lit{background:linear-gradient(#fff,color-mix(in srgb,var(--on) 45%,#e4e6e8))}
#lamps{--on:#ff2d46}.oct .led{--on:#ffb300}.oct .led:first-child{--on:#2f7dff}.oct .f{--on:#ffb300}.oct .f.lo{--on:#2f7dff}.acc{--on:#ff1f5a}.sld{--on:#00c2b2}#pats{--on:#8a4dff}#play{--on:#1fca4f}#out{--on:#1fca4f}
#lamps div.now{color:#fff}#lamps div.now{background:#121315;border-radius:2px;box-shadow:0 0 0 2px #121315}
#lcdbox{position:relative}#lanes{position:absolute;inset:4px 0}.lane{touch-action:none;cursor:ns-resize}
.key{border:0;background:none;font:inherit;color:inherit;letter-spacing:inherit;padding:3px 2px;min-width:0;touch-action:none;display:grid}
.f{display:flex;align-items:center;justify-content:center;gap:5px;border-radius:2px;background:linear-gradient(#f4f5f6,#d3d6d9 30%,#aeb3b8);box-shadow:inset 0 1px 0 #fff,inset 1px 0 0 #fff9,0 0 0 1px #2a2c2f,0 2px 3px #0007;min-width:0}.key:disabled{opacity:.45}.key:active .f,.key.d .f{background:#a3a8ad;box-shadow:inset 0 2px 3px #0006,0 0 0 1px #333}
.r .key:nth-child(4n+1){padding-left:4px}.r .key:nth-child(4n){padding-right:4px}.x{opacity:.35}
/* bottom: print above, key below */
#bar{display:flex;gap:5px;border-top:1px solid var(--print);padding-top:4px}#bar .key{flex:1;grid-template-rows:9px 24px;gap:3px;padding:0 1px;text-align:center;white-space:nowrap}#play{flex:0 0 76px!important}
.grp{display:flex;flex:1;border-left:1px solid var(--print);padding-left:4px;min-width:0}#pats .key{min-width:0}#pats .key:nth-child(4n):not(:last-child){margin-right:5px}
/* the S2000's programs */
#box{position:absolute;left:0;right:0;bottom:0;top:28px;padding:8px 14px;background:inherit;display:grid;grid-template-rows:auto minmax(0,1fr);gap:8px}#head{display:flex;align-items:center;gap:12px}#say{margin:0;flex:1;font-size:12px;line-height:1.3;letter-spacing:0}#say.bad{color:#b3001b}#shut{width:84px;height:34px;padding:0}
#list{overflow-y:auto;touch-action:pan-x pan-y;overscroll-behavior:contain;background:#141516;border-radius:3px;padding:6px;display:grid;grid-template-columns:repeat(3,minmax(0,1fr));grid-auto-rows:38px;gap:5px;align-content:start}#list button{--on:#1fca4f;display:flex;align-items:center;gap:8px;padding:0 9px;border:0;border-radius:2px;background:#2a2c30;color:#eceef0;font:700 12px/1 Arial,sans-serif;text-align:left;touch-action:pan-x pan-y;min-width:0}#list button:disabled{opacity:.5}#list .led{width:14px;height:7px;border-radius:2px;flex:none}#list em{margin-left:auto;font:700 9px Arial,sans-serif;color:#9a9da1}#list span+span{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
@media(min-width:1000px) and (min-height:520px){#box{top:36px}body{font-size:12px}#rig{grid-template-rows:36px auto minmax(0,1fr) auto;gap:12px}#strip b,#strip>i{font-size:19px!important}#strip a,#strip button,.n{font-size:11px}#strip a,#strip button{height:28px}#new{min-width:84px}#clr{min-width:62px}#play{flex-basis:130px!important}#top{height:118px}.k div{width:94px;height:94px}.k i{width:58px;height:58px}.k b{width:42px;height:42px;margin:-21px}.k u{width:4px;height:20px;margin:-21px -2px 0;transform-origin:50% 21px}.k.big i{width:68px;height:68px}.k.big b{width:52px;height:52px;margin:-26px}.k.big u{height:25px;margin-top:-26px;transform-origin:50% 26px}
 #seq{grid-template-columns:56px minmax(0,1fr);grid-template-rows:24px minmax(0,1fr) repeat(3,42px)}.led{width:10px;height:10px}#bar .key{grid-template-rows:12px 34px}#len{width:30px;font-size:17px}#slot{height:70px}#slot:after{height:32px}#wave[aria-checked=true] #slot:after{transform:translateY(34px)}}
/* browsers without CSS variables / grid / conic gradients (old tablets): the same thing, by hand */
@supports not (--a:0){#lamps .led.on{background:radial-gradient(#fff 12%,#ff2d46 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #ff2d46}#lamps .f .led.on{background:linear-gradient(90deg,#ff2d46,#fff 50%,#ff2d46)}#lamps .f.lit{background:linear-gradient(#fff,#f0939f)}.oct .led.on{background:radial-gradient(#fff 12%,#ffb300 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #ffb300}.oct .f .led.on{background:linear-gradient(90deg,#ffb300,#fff 50%,#ffb300)}.oct .f.lit{background:linear-gradient(#fff,#f0cf80)}.acc .led.on{background:radial-gradient(#fff 12%,#ff1f5a 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #ff1f5a}.acc .f .led.on{background:linear-gradient(90deg,#ff1f5a,#fff 50%,#ff1f5a)}.acc .f.lit{background:linear-gradient(#fff,#f08ca8)}.sld .led.on{background:radial-gradient(#fff 12%,#00c2b2 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #00c2b2}.sld .f .led.on{background:linear-gradient(90deg,#00c2b2,#fff 50%,#00c2b2)}.sld .f.lit{background:linear-gradient(#fff,#7dd6d0)}#pats .led.on{background:radial-gradient(#fff 12%,#8a4dff 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #8a4dff}#pats .f .led.on{background:linear-gradient(90deg,#8a4dff,#fff 50%,#8a4dff)}#pats .f.lit{background:linear-gradient(#fff,#bca1f2)}#play .led.on{background:radial-gradient(#fff 12%,#1fca4f 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #1fca4f}#play .f .led.on{background:linear-gradient(90deg,#1fca4f,#fff 50%,#1fca4f)}#play .f.lit{background:linear-gradient(#fff,#8bd9a3)}#out .led.on{background:radial-gradient(#fff 12%,#1fca4f 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #1fca4f}#out .f .led.on{background:linear-gradient(90deg,#1fca4f,#fff 50%,#1fca4f)}#out .f.lit{background:linear-gradient(#fff,#8bd9a3)}#list button .led.on{background:radial-gradient(#fff 12%,#1fca4f 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #1fca4f}#list button .f .led.on{background:linear-gradient(90deg,#1fca4f,#fff 50%,#1fca4f)}#list button .f.lit{background:linear-gradient(#fff,#8bd9a3)}.oct .led.on:first-child{background:radial-gradient(#fff 12%,#2f7dff 55%);box-shadow:0 0 0 1px #0007,0 0 9px 2px #2f7dff}.oct .f .led.on:first-child{background:linear-gradient(90deg,#2f7dff,#fff 50%,#2f7dff)}.oct .f.lit.lo{background:linear-gradient(#fff,#93b7f2)}}
@supports not (display:grid){#lamps,#scope{-webkit-transform:translateZ(0)}}   /* old tablets: the step lamps and the little screen on their own layers, so they don't repaint the page */
@supports not (display:grid){#rig{display:-webkit-flex;display:flex;-webkit-flex-direction:column;flex-direction:column}#rig>*{-webkit-flex:none;flex:none}#rig>*+*{margin-top:6px}#strip{height:28px}#seq{-webkit-flex:1;flex:1;min-height:0;position:relative}
#top{display:-webkit-flex;display:flex}#top>*{-webkit-flex:none;flex:none;margin-left:8px}#top>:first-child{margin-left:0;-webkit-flex:1.6 1 0px;flex:1.6 1 0px;min-width:104px}#top>#wave{width:46px}#top>#k1{-webkit-flex:6 1 0px;flex:6 1 0px;min-width:0}#top>#k2{-webkit-flex:2.2 1 0px;flex:2.2 1 0px;min-width:0}
.box{display:-webkit-flex;display:flex}.box>*{-webkit-flex:1 1 0px;flex:1 1 0px;min-width:0}.k div,.k i{display:-webkit-flex;display:flex;-webkit-align-items:center;align-items:center;-webkit-justify-content:center;justify-content:center}
#wave{display:-webkit-flex;display:flex;-webkit-flex-direction:column;flex-direction:column;position:relative;padding-right:21px}#wave>b{text-align:center;margin-bottom:3px}#wave svg{-webkit-flex:1 1 0px;flex:1 1 0px;min-height:0;margin:0 auto}#slot{position:absolute;right:0;top:60%;margin-top:-23px}
#seq>*{position:absolute;margin:0}#seq>:nth-child(odd){left:0;width:40px;display:-webkit-flex;display:flex;-webkit-align-items:center;align-items:center}#seq>:nth-child(even){left:40px;right:0}
#seq>:nth-child(1),#seq>:nth-child(2){top:0;height:18px}#seq>:nth-child(3),#seq>:nth-child(4){top:18px;bottom:84px}#seq>:nth-child(5),#seq>:nth-child(6){bottom:56px;height:28px}#seq>:nth-child(7),#seq>:nth-child(8){bottom:28px;height:28px}#seq>:nth-child(9),#seq>:nth-child(10){bottom:0;height:28px}
#lamps{-webkit-align-items:flex-end;align-items:flex-end}.key{display:-webkit-flex;display:flex;-webkit-flex-direction:column;flex-direction:column}.key>.f{-webkit-flex:1;flex:1}#bar .key>.f{-webkit-flex:none;flex:none;height:24px;margin-top:3px}
#box{display:-webkit-flex;display:flex;-webkit-flex-direction:column;flex-direction:column}#box>#list{-webkit-flex:1;flex:1;min-height:0}#box>*+*{margin-top:8px}#list button{height:38px}
@media(min-width:1000px) and (min-height:520px){#rig>*+*{margin-top:12px}#strip{height:36px}#seq>:nth-child(odd){width:56px}#seq>:nth-child(even){left:56px}#seq>:nth-child(1),#seq>:nth-child(2){height:24px}#seq>:nth-child(3),#seq>:nth-child(4){top:24px;bottom:126px}#seq>:nth-child(5),#seq>:nth-child(6){bottom:84px;height:42px}#seq>:nth-child(7),#seq>:nth-child(8){bottom:42px;height:42px}#seq>:nth-child(9),#seq>:nth-child(10){bottom:0;height:42px}#bar .key>.f{height:34px}#slot{margin-top:-35px}}}
@supports not (background:conic-gradient(red,red)){.k i{background:radial-gradient(#34363a,#0d0e0f)}.k b{background:radial-gradient(circle at 40% 35%,#fff,#dfe2e5 35%,#9aa0a5)}}
/* DEVILFISH: a drawer that drops down over the scope and the knobs */
#df{--on:#ff3030}#top.dfo>:not(#k3){display:none}#k3[hidden]{display:none}#k3{grid-column:1/-1;grid-template-columns:repeat(5,minmax(0,1fr)) auto;grid-auto-flow:row;animation:drop .2s ease-out;--on:#ff3030}@keyframes drop{from{transform:translateY(-30px);opacity:0}}
#dfk{display:flex;gap:6px;align-items:center;padding:0 8px 0 4px}#dfk .key{width:66px;grid-template-rows:9px 24px;gap:3px;text-align:center;white-space:nowrap}.sm #dfk .key{width:56px}
.sm #strip{gap:3px}.sm #strip a,.sm #strip button{padding:0 4px;letter-spacing:.2px}      /* room for DF on a small phone */
@supports not (display:grid){#top>#k3{-webkit-flex:1 1 0px;flex:1 1 0px;margin-left:0}#k3>#dfk{-webkit-flex:none;flex:none}#dfk .key{display:block}#dfk .f{height:24px;margin-top:3px}}
</style>
<body><div id=rig>
<div id=strip><b>ROSETTA</b><i>Bass Line</i><div class=n><span>STEPS</span><button id=less aria-label="One step less">&minus;</button><output id=len></output><button id=more aria-label="One step more">+</button></div>
<button id=new><span>NEW RIFF</span></button><button id=clr><span>CLEAR</span></button><button id=out>S2000 OUT<span class=led></span></button><button id=snd>SOUND</button><button id=df aria-label=Devilfish aria-pressed=false aria-expanded=false><span id=dft>DEVILFISH</span><span class=led></span></button><span id=rsslot></span><button id=col aria-label="Next colour">COLOUR<i></i></button><a id=back href="/" hidden>PADS</a></div>
<div id=top><div class=glass><canvas id=scope aria-label="The wave"></canvas></div>
<button id=wave role=switch aria-label="Square wave"><b>WAVE</b><svg viewBox="0 0 24 14"><path d="M1 13L12 1V13L23 1V13"/></svg><svg viewBox="0 0 24 14" style="grid-column:1"><path d="M1 13V1H8V13H16V1H23V13"/></svg><span id=slot></span></button>
<div class=box id=k1></div><div class=box id=k2></div><div class=box id=k3 hidden role=group aria-label=Devilfish><div id=dfk><button id=dfon class=key aria-pressed=false>DEVILFISH<span class=f><span class=led></span></span></button><button id=dfoff class=key>CLASSIC<span class=f><span class=led></span></span></button><button id=dfx class=key>CLOSE<span class=f></span></button></div></div></div>
<div id=seq></div>
<div id=bar><button id=play class=key aria-pressed=false aria-label="Run or stop">RUN / STOP<span class=f><span class=led></span></span></button><div class=grp id=pats role=group aria-label=Pattern></div></div>
<div id=box role=dialog aria-label="Sounds on the S2000" hidden><div id=head><p id=say role=status></p><button id=shut class=key><span class=f>CLOSE</span></button></div><div id=list></div></div>
</div><script>
// browsers without conic gradients (old tablets): the knob skirts and silver caps drawn once on a canvas, same colours
if(!(window.CSS&&CSS.supports&&CSS.supports('background','conic-gradient(red,red)'))){
 const pic=f=>{const c=document.createElement('canvas');c.width=c.height=160;const x=c.getContext('2d');for(let d=0;d<360;d+=.5){x.beginPath();x.moveTo(80,80);x.arc(80,80,120,(d-90.3)*Math.PI/180,(d-89.2)*Math.PI/180);x.closePath();x.fillStyle=f(d);x.fill()}return'url('+c.toDataURL()+') center/100% 100%'};
 const rgb=h=>[1,3,5].map(i=>parseInt(h.substr(i,2),16)),mix=(a,b,k)=>'rgb('+a.map((v,i)=>Math.round(v+(b[i]-v)*k))+')';
 const cap=[[0,'#ffffff'],[36,'#a9aeb3'],[79.2,'#eef0f1'],[129.6,'#8f959a'],[180,'#f4f5f6'],[216,'#a3a8ad'],[259.2,'#eceeef'],[309.6,'#8d9398'],[360,'#ffffff']];
 const silver=d=>{let i=0;while(cap[i+1][0]<d)i++;const a=cap[i],b=cap[i+1];return mix(rgb(a[1]),rgb(b[1]),(d-a[0])/(b[0]-a[0]))};
 const st=document.createElement('style');st.textContent='.k i{background:'+pic(d=>d%15<8?'#0d0e0f':'#34363a')+'}.k.big i{background:'+pic(d=>d%12<6?'#0d0e0f':'#2c2e31')+'}.k b{background:'+pic(silver)+'}';document.head.appendChild(st)}
const $=i=>document.getElementById(i),el=(t,c,p)=>{const e=document.createElement(t);if(c)e.className=c;if(p)p.append(e);return e};
const SLOW=!(window.CSS&&CSS.supports&&CSS.supports('display','grid'));   // an old tablet (web/compat.js does the rest)
const keep=(k,v)=>{try{return v===undefined?localStorage[k]:localStorage[k]=v}catch(e){}};
const NN=['C','C#','D','D#','E','F','F#','G','G#','A','A#','B',"C'"],LOW=36;      // a step's note = 36 + 0-12 + 12 x octave (-1, 0, 1)
// ---- turned sideways by itself when the phone stands up or its rotation is locked: x and y as the player sees them
let rot=false;const pt=e=>rot?[e.clientY,innerWidth-e.clientX]:[e.clientX,e.clientY];
function size(){rot=innerHeight>innerWidth;const w=rot?innerHeight:innerWidth,h=rot?innerWidth:innerHeight;$('rig').className=(rot?'rot':'')+(w<800?' sm':'')+(w<1000?' nb':'');$('rig').style.width=w+'px';$('dft').textContent=w<800?'DF':'DEVILFISH';$('rig').style.height=h+'px';for(const c of[$('scope'),$('lcd')]){c.d=w>1000&&h>519?3:2;c.nx=c.clientWidth/c.d|0;c.ny=c.clientHeight/c.d|0;c.width=c.nx*4;c.height=c.ny*4}steps()}
// ---- knobs: name, key, default, shown as
const K=[['TUNE','tune',.5,v=>{const n=Math.round(v*24-12);return n>0?'+'+n:n}],['CUTOFF','cut',.38],['RESO','res',.7],['ENV MOD','env',.55],['DECAY','dec',.4],['ACCENT','acc',.6],['TEMPO','bpm',.5,v=>bpm(v)],['VOLUME','vol',.7],
 ['ACC DECAY','adc',.4,0,'k3'],['SLIDE','sld',.625,0,'k3'],['SOFT ATK','atk',0,0,'k3'],['TRACK','trk',.5,0,'k3'],['DRIVE','drv',0,0,'k3']];      // the last 5: DEVILFISH
const bpm=v=>Math.round(60+v*130);let S=null;
// a pattern: "note octave accent slide" per step, ~ = tie, - = rest
const read=t=>{const n=t.trim().split(/\s+/).map(x=>{const m=/^(\d+)([ud]?)(a?)(s?)$/.exec(x);return x[0]=='~'?{on:2,p:0,o:0,a:0,s:x[1]=='s'?1:0}:m?{on:1,p:+m[1],o:m[2]=='u'?1:m[2]=='d'?-1:0,a:m[3]?1:0,s:m[4]?1:0}:{on:0,p:0,o:0,a:0,s:0}});while(n.length<16)n.push({on:0,p:0,o:0,a:0,s:0});return{len:16,n}};
const FIRST=['0a ~ 12s 0 - 3 0as 10d 0 - 0ua 0 7s 5 3a ~','0 - 0u 0a - 0s 7 - 0a 10 - 0us 0 - 3a 1','0a ~ ~ 3 5 - 0ua - 7as 10 ~ - 0 3s 5 0ua','5a - 5 5us 5 - 8a 5 3s 5 - 12 5a 1s 0 -',...Array(12).fill('')];
const fresh=()=>({k:Object.fromEntries(K.map(k=>[k[1],k[2]])),w:0,df:0,pat:0,out:0,p:FIRST.map(read)});
function load(){const f=fresh();try{const o=JSON.parse(keep('303')||'null');if(!o)return f;for(const k of K)if(o.k[k[1]]>=0&&o.k[k[1]]<=1)f.k[k[1]]=o.k[k[1]];f.w=o.w?1:0;f.df=o.df?1:0;f.out=o.out?1:0;if(o.pat>=0&&o.pat<16)f.pat=o.pat|0;
 if(Array.isArray(o.p)&&(o.p.length==8||o.p.length==16)&&o.p.every(p=>p.len>0&&p.len<17&&p.n.length==16&&p.n.every(s=>[0,1,2].includes(s.on)&&s.p>=0&&s.p<13&&Math.abs(s.o)<2)))f.p=[...o.p,...f.p.slice(o.p.length)]}catch(e){}return f}
S=load();let later;const save=()=>{toPanel();clearTimeout(later);later=setTimeout(()=>keep('303',JSON.stringify(S)),300)},pat=()=>S.p[S.pat];
const SCALE='<svg viewBox="0 0 62 62">'+Array.from({length:11},(_,i)=>{const a=(i*28-140)*Math.PI/180,x=r=>31+Math.sin(a)*r,y=r=>31-Math.cos(a)*r;return`<path d="M${x(23.5)} ${y(23.5)}L${x(i%5?26:27.5)} ${y(i%5?26:27.5)}"/>`}).join('')+'</svg>';
K.forEach(([name,key,def,text,box],i)=>{const d=el('div','k'+(i==6||i==7?' big':''),$(box||(i>5?'k2':'k1'))),s=el('span','',d),n=el('div','',d);n.innerHTML=SCALE+'<i></i><b></b><u></u>';s.textContent=name;d.tabIndex=0;d.setAttribute('role','slider');d.setAttribute('aria-label',name);d.setAttribute('aria-valuemin',0);d.setAttribute('aria-valuemax',100);
 const set=v=>{S.k[key]=Math.min(1,Math.max(0,v));show();live();save();if(box)dfTurn()},show=()=>{const v=S.k[key],o=text?text(v):Math.round(v*100);n.querySelector('i').style.transform=n.querySelector('u').style.transform='rotate('+(v*280-140)+'deg)'+(SLOW?' translateZ(0)':'');s.textContent=d.classList.contains('d')||key=='bpm'?name+' '+o:name;d.setAttribute('aria-valuenow',Math.round(v*100));d.setAttribute('aria-valuetext',o)};
 let y=null,tapped=0;d.onpointerdown=e=>{e.preventDefault();d.setPointerCapture(e.pointerId);if(e.timeStamp-tapped<300)set(def);tapped=e.timeStamp;y=pt(e);d.classList.add('d');show()};
 d.onpointermove=e=>{if(!y)return;const p=pt(e);set(S.k[key]+((y[1]-p[1])+(p[0]-y[0])*.5)/170);y=p};d.onpointerup=d.onpointercancel=()=>{y=null;d.classList.remove('d');show()};
 d.addEventListener('wheel',e=>{e.preventDefault();set(S.k[key]+(e.deltaY<0?.02:-.02))},{passive:false});d.onkeydown=e=>{const u={ArrowUp:.02,ArrowRight:.02,ArrowDown:-.02,ArrowLeft:-.02}[e.key];if(u){e.preventDefault();set(S.k[key]+u)}};show()});
$('wave').onclick=()=>{S.w^=1;waves();live();save();pick()};const waves=()=>$('wave').setAttribute('aria-checked',!!S.w);
// ---- DEVILFISH (OG SYSTEMs): the well-known 303 mod as an option; CLASSIC = the 303 as it was. Its drawer drops down over the scope and knobs.
// ACC DECAY = accents get their own decay (on the S2000: CC 75 just before each note, sent by the panel's clock, bass.h).
// SLIDE = glide time (on the S2000: the RS program's portamento rate +6Eh, higher = SLOWER: 0 = 0.06 s an octave, 40 = 0.1 s, as CLASSIC, 84 = 0.35 s: the Devil Fish's range).
// SOFT ATK = a softer start on notes without accent (on the S2000: ENV1 attack, so every note). TRACK = how much the cutoff follows the notes
// (filter key track 0-24; the middle = 12 = 1:1, what the RS programs have). DRIVE = overdrive on this phone only (the S2000 has its own DRIVE effect). S2000 values: emulator only, not heard yet.
function devil(on){S.df=on?1:0;lampDF();delete sent[75];live();save();toPanel();dfProg()}
function lampDF(){for(const b of[$('df'),$('dfon')]){b.setAttribute('aria-pressed',!!S.df);b.querySelector('.led').classList.toggle('on',!!S.df)}lit($('dfon'),[!!S.df]);$('dfoff').querySelector('.led').classList.toggle('on',!S.df);lit($('dfoff'),[!S.df])}
function drawer(open){$('top').classList.toggle('dfo',open);$('k3').hidden=!open;$('df').setAttribute('aria-expanded',open)}
let dfT=0;function dfTurn(){if(!S.df)devil(1);clearTimeout(dfT);dfT=setTimeout(dfProg,400)}         // a turned DEVILFISH knob switches it on; the S2000 gets it once the knob rests
$('df').onclick=()=>drawer($('k3').hidden);$('dfx').onclick=()=>drawer(false);$('dfon').onclick=()=>devil(!S.df);$('dfoff').onclick=()=>{if(S.df)devil(0)};$('k3').append($('dfk'));
const decOf=a=>a?(S.df?.05+S.k.adc*.55:.07):.05+S.k.dec*.55,glide=()=>S.df?.022*6**((S.k.sld-.625)*1.6):.022;
// ---- the 16 steps. Drag a note up or down, tap it: note, tie, rest.
// The LCD is made of dots: 5 x 7 letters, columns, lowest bit on top
const FONT={};'0 3E5149453E 1 00427F4000 2 7249494946 3 2141494D33 4 1814127F10 5 2745454539 6 3C4A494931 7 4121110907 8 3649494936 9 464949291E A 7C1211127C B 7F49494936 C 3E41414122 D 7F4141413E E 7F49494941 F 7F09090901 G 3E41415173 P 7F09090906 # 147F147F14 - 0808080808 + 08083E0808'.split(' ').forEach((x,i,a)=>{if(i%2)FONT[a[i-1]]=x.match(/../g).map(h=>parseInt(h,16))});FONT["'"]=[0,5,3];
const LCDS=[['#080c10','#101820','rainbow'],['#b9c49a','#b0bb91','#1f2a1c'],['#120a00','#1f1300','#ffa726'],['#0b2d8f','#1438a0','#f2f8ff'],['#0d0428','#1b0c3c','#ffd24a,#ff7f50,#ff4f9a'],['#020a03','#081407','#3dff5a'],['#0b0e10','#171b1e','#8d979e,#ffffff,#8d979e,#ffffff,#8d979e'],['#070612','#110f22','#8f45ff,#6450ff,#4a74ff,#6450ff,#9a45ff,#d05cff']];   // the themes of page.h, in its order
let COL,TH=0;const inks=()=>COL[2]=='rainbow'?[0,60,120,180,240,300,360].map(h=>`hsl(${h},100%,${h==240?70:55}%)`):COL[2].split(',');
// One colour per note, so the same note looks the same on every step. RAINBOW: 12 that are easy to tell apart, the high C = C. The others: low to high inside their own colours. CLASSIC has one ink.
const HUES='#ff3b30 #ff6f4d #ff9a1f #ffc81f #f4f03a #a6f02c #2fe05a #1fe0b4 #28c8ff #5a86ff #a46bff #ff55d0 #ff3b30'.split(' '),CODE=[0,'#1f2a1c','#ff6a3d,#ffa726,#fff07a','#63d2ff,#b9ecff,#ffffff','#ffe36a,#ff7f50,#ff4fb4','#19c9b0,#3dff5a,#e2ff5a','#7d878e,#ffffff','#4a8cff,#8f5aff,#ff6cf0'],DIM='#9fb0bc #4c5a42 #b07020 #a9c4f2 #b08ad0 #2c9a41 #8d979e #8e86c8'.split(' ');
const hue=n=>{if(!CODE[TH])return HUES[n];const a=CODE[TH].split(','),t=n/12*(a.length-1),i=Math.min(a.length-2,t|0),v=(x,k)=>parseInt(x.slice(k,k+2),16);return a[1]?'#'+[1,3,5].map(k=>Math.round(v(a[i],k)+(v(a[i+1],k)-v(a[i],k))*(t-i)).toString(16).padStart(2,'0')).join(''):a[0]};
function theme(i){if(!LCDS[i])return;TH=i;COL=LCDS[i];keep('th',i);const a=inks();if(i==1)a[0]=COL[0];document.body.style.setProperty('--mix',`linear-gradient(90deg,${a.concat(a[1]?[]:a).join()})`);notes()}
$('col').onclick=()=>{theme((TH+1)%LCDS.length);if(ws&&ws.readyState==1)ws.send('theme '+TH)};
function paint(c,dots,pal,from=0,to=0,tint=0){const g=c.getContext('2d'),a=inks();g.fillStyle=COL[1];g.fillRect(0,0,c.width,c.height);let ink=a[0];if(a[1]){ink=g.createLinearGradient(0,0,c.width,0);a.forEach((x,i)=>ink.addColorStop(i/(a.length-1),x))}
 if(to){g.fillStyle=pal[tint];g.globalAlpha=.3;g.fillRect(from*4,0,(to-from)*4,c.height);g.globalAlpha=1}g.fillStyle=ink;for(let y=0,old=0;y<c.ny;y++)for(let x=0;x<c.nx;x++){const v=dots[y*c.nx+x];if(v){if(pal&&v!=old)g.fillStyle=pal[old=v];g.fillRect(x*4,y*4,4,4)}}g.globalAlpha=.4;g.fillStyle=COL[0];for(let x=0;x<c.nx;x++)g.fillRect(x*4+3,0,1,c.height);for(let y=0;y<c.ny;y++)g.fillRect(0,y*4+3,c.width,1);g.globalAlpha=1}
const text=(D,c,x,y,t,v=1)=>{for(const ch of t){const f=FONT[ch];if(f){f.forEach((b,i)=>{for(let k=0;k<7;k++)if(b>>k&1&&x+i>=0&&x+i<c.nx&&y+k<c.ny)D[(y+k)*c.nx+x+i]=v});x+=f.length}x+=1}};
// which step's note sounds here: itself, the one a tie hangs on, or none (-1)
const root=(p,i)=>{for(let k=0;k<p.len;k++){const j=((i-k)%p.len+p.len)%p.len;if(p.n[j].on!=2)return p.n[j].on?j:-1}return -1},after=(p,i)=>p.n[(i+1)%p.len];
const cell=[],line=(t,c)=>{const s=el('span','t',$('seq'));s.textContent=t;return el('div','r '+c,$('seq'))};
{const r=line('STEP','');r.id='lamps';for(let i=0;i<16;i++){const d=el('div','',r);cell[i]={led:el('span','led',d)};el('span','',d).textContent=i+1}}
el('span','t',$('seq')).innerHTML='NOTE<br>TIE<br>REST';{const g=el('div','glass',$('seq'));g.id='lcdbox';el('canvas','',g).id='lcd';const r=el('div','r',g);r.id='lanes'}
const row=(t,c,f)=>{const r=line(t,c);for(let i=0;i<16;i++)f(i,r)};
for(let i=0;i<16;i++){const d=cell[i].lane=el('div','lane',$('lanes'));d.tabIndex=0;d.setAttribute('role','button');let y=null,from=0,moved=0;
 const to=v=>{const s=pat().n[i];v=Math.min(12,Math.max(0,v));if(v!=s.p||s.on!=1){s.p=v;s.on=1;steps();save()}},flip=()=>{const s=pat().n[i];s.on=[1,2,0][s.on];steps();save()};
 d.onpointerdown=e=>{e.preventDefault();d.setPointerCapture(e.pointerId);y=pt(e)[1];from=pat().n[i].p;moved=0};d.onpointermove=e=>{if(y===null)return;const m=y-pt(e)[1];if(Math.abs(m)>6)moved=1;if(moved)to(from+Math.round(m/9))};
 d.onpointerup=()=>{if(y!==null&&!moved)flip();y=null};d.onpointercancel=()=>y=null;d.onkeydown=e=>{if(e.key=='ArrowUp'||e.key=='ArrowDown'){e.preventDefault();e.stopPropagation();to(pat().n[i].p+(e.key=='ArrowUp'?1:-1))}else if(e.key=='Enter'){e.preventDefault();flip()}}}
const knob=(i,r,f,n=1)=>{const b=el('button','key',r),k=el('span','f',b);b.l=Array.from({length:n},()=>el('span','led',k));b.onclick=()=>{f(pat().n[i]);steps();save()};return b};
row('OCT −+','oct two',(i,r)=>cell[i].o=knob(i,r,s=>s.o=s.o==0?1:s.o==1?-1:0,2));row('ACCENT','acc',(i,r)=>cell[i].a=knob(i,r,s=>s.a^=1));row('SLIDE','sld',(i,r)=>cell[i].s=knob(i,r,s=>s.s^=1));
let at=-1;                                                // the step that plays
function steps(){const p=pat();cell.forEach((c,i)=>{const s=p.n[i],x=i>=p.len;c.lane.setAttribute('aria-label',`Step ${i+1}: `+(s.on==2?'tie':s.on?NN[s.p]:'rest'));c.lane.setAttribute('aria-pressed',!!s.on);c.led.parentNode.classList.toggle('x',x);
  const on=(b,v,l)=>{b.classList.toggle('x',x);v.forEach((q,k)=>b.l[k].classList.toggle('on',!!q));lit(b,v);b.setAttribute('aria-label',`Step ${i+1} ${l}`);b.setAttribute('aria-pressed',v.some(q=>q))};
  on(c.o,[s.o<0,s.o>0],'octave '+(s.o>0?'up':s.o<0?'down':'normal'));on(c.a,[s.a],'accent');on(c.s,[s.s],'slide')});
 $('len').textContent=p.len;[...$('pats').children].forEach((b,i)=>{b.setAttribute('aria-pressed',i==S.pat);b.querySelector('.led').classList.toggle('on',i==S.pat);lit(b,[i==S.pat])});notes()}
function lit(b,v){const f=b.querySelector('.f');if(f){f.classList.toggle('lit',v.some(q=>q));f.classList.toggle('lo',v.length>1&&!!v[0])}}
// the long LCD: a colour = which note, a frame = a note, a filled one = with accent, a line to the next one = slide
function notes(){const c=$('lcd'),p=pat(),w=c.nx,h=c.ny;if(!w||h<12)return;const D=new Uint8Array(w*h),X=i=>Math.round(i*w/16),Y=s=>h-11-Math.round((h-12)*s.p/12*(h-11)/(h-12)),set=(x,y,v=1)=>{if(x>=0&&x<w&&y>=0&&y<h)D[y*w+x]=v};let tint=1;
 for(let i=0;i<16;i++){const me=p.n[i],q=i<p.len?root(p,i):-1,s=q<0?me:p.n[q],tie=me.on==2&&i>0,more=i<p.len-1&&after(p,i).on==2,a=X(i)+(tie?-2:2),b=X(i+1)-2,y=Math.max(0,Y(s)),ink=q<0?1:2+s.p;if(i==at)tint=ink;if(i&&i%4==0)for(let k=0;k<h;k+=2)set(X(i),k);if(i>=p.len){for(let k=h-6;k<h-4;k++)set((a+b)/2|0,k);continue}
  if(q<0){for(let x=a+4;x<b-3;x++)set(x,h-6);continue}
  for(let x=a;x<b;x++)for(let k=0;k<11;k++)if(s.a||k==0||k==10||(x==a&&!tie)||(x==b-1&&!more))set(x,y+k,ink);const t=me.on==2?'-':NN[s.p],tw=t.length*6-1-(t[1]=="'"?2:0);text(D,c,Math.round((a+b-tw)/2),y+2,t,s.a?0:ink);
  const n=after(p,i);if(me.s&&n.on==1){const y2=Math.max(0,Y(n))+5,y1=y+5,m=Math.max(4,Math.abs(y2-y1));for(let k=0;k<=m;k++){const x=b+Math.round(4*k/m),q=Math.round(y1+(y2-y1)*k/m);set(x,q,ink);set(x,q+1,ink)}}}
 const go=at>=0&&at<p.len;paint(c,D,[0,DIM[TH],...NN.map((_,n)=>hue(n))],go?X(at):0,go?X(at+1):0,tint)}
for(let i=0;i<16;i++){const b=el('button','key',$('pats'));b.append('P'+(i+1));el('span','led',el('span','f',b));b.setAttribute('aria-label','Pattern '+(i+1));b.onclick=()=>{S.pat=i;steps();save()}}
$('less').onclick=()=>{pat().len=Math.max(1,pat().len-1);steps();save()};$('more').onclick=()=>{pat().len=Math.min(16,pat().len+1);steps();save()};
let undo=null;const change=(b,t,f)=>b.onclick=()=>{if(undo&&undo.b==b&&undo.i==S.pat){S.p[undo.i]=undo.p;undo=null;b.firstChild.textContent=t;steps();save();return}
 if(undo)undo.b.firstChild.textContent=undo.t;undo={b,t,i:S.pat,p:JSON.parse(JSON.stringify(pat()))};f();b.firstChild.textContent='UNDO';const u=undo;setTimeout(()=>{if(undo==u){undo=null;b.firstChild.textContent=t}},4000);steps();save()};
change($('clr'),'CLEAR',()=>S.p[S.pat]={...read(''),len:pat().len});
change($('new'),'NEW RIFF',()=>{const sc=[0,0,0,0,3,5,7,10,12,1],r=n=>Math.random()<n;S.p[S.pat]={len:pat().len,n:Array.from({length:16},(_,i)=>({on:i==0||r(.7)?1:r(.35)?2:0,p:i?sc[Math.random()*sc.length|0]:0,o:r(.2)?1:r(.12)?-1:0,a:r(.28)?1:0,s:r(.25)?1:0}))}});
// ---- the sound on this phone: one oscillator, two low-pass filters in a row, so you can hear a riff without the S2000
let ac,osc,f1,f2,amp,master,sh,shG=0,timer=0,next=0,pos=0,tied=null,marks=[],env={t:-9,acc:0},hz=65.4;
const cents=()=>S.k.cut*6000,semi=()=>Math.round(S.k.tune*24-12),freq=n=>440*2**((n-69)/12);
function wire(){ac=new(window.AudioContext||webkitAudioContext)();osc=ac.createOscillator();f1=ac.createBiquadFilter();f2=ac.createBiquadFilter();amp=ac.createGain();master=ac.createGain();sh=ac.createWaveShaper();
 f1.type=f2.type='lowpass';f1.frequency.value=f2.frequency.value=90;amp.gain.value=0;osc.connect(f1);f1.connect(f2);f2.connect(amp);amp.connect(sh);sh.connect(master);master.connect(ac.destination);osc.start();live()}
function live(){if(!ac)return;const t=ac.currentTime,g=S.df?1.6+S.k.drv*10:1.6;if(g!=shG){shG=g;const c=new Float32Array(1025);for(let i=0;i<1025;i++)c[i]=Math.tanh((i/512-1)*g)*Math.tanh(1.6)/Math.tanh(g);sh.curve=c}osc.type=S.w?'square':'sawtooth';for(const f of[f1,f2])f.detune.setTargetAtTime(cents(),t,.01);f1.Q.setTargetAtTime(S.k.res*19,t,.01);f2.Q.setTargetAtTime(S.k.res*5-1,t,.01);master.gain.setTargetAtTime(S.out?0:S.k.vol*.5,t,.01)}
function play(i,t,d){const p=pat(),s=p.n[i],n=LOW+s.p+12*s.o+semi(),hold=s.s||after(p,i).on==2&&p.len>1;marks.push({t,i,n:s.on==1?n:null,a:s.a,tie:tied!==null});
 const end=n=>{if(hold)tied=n;else{tied=null;amp.gain.setTargetAtTime(0,t+d*.55,.008);midi(t+d*.55,()=>off(n))}};
 if(s.on==2&&tied!==null)return end(tied);                                                        // a tie: nothing new happens, it just rings on
 if(s.on!=1){if(tied!==null){amp.gain.setTargetAtTime(0,t,.006);midi(t,()=>off())}tied=null;return}
 if(tied!==null)osc.frequency.setTargetAtTime(freq(n),t,glide());else{osc.frequency.setValueAtTime(freq(n),t);const tr=S.df?2**((n-48)/12*S.k.trk*2):1,top=90*tr*2**(S.k.env*4.5*(s.a?1+.5*S.k.acc:1)),dec=decOf(s.a);for(const f of[f1,f2]){f.frequency.setValueAtTime(Math.min(top,9000),t);f.frequency.setTargetAtTime(90*tr,t+.003,dec)}}
 amp.gain.setTargetAtTime((s.a?.42+.45*S.k.acc:.42),t,S.df&&!s.a?.002+S.k.atk*.012:.002);midi(t,()=>note(n,s.a?90+Math.round(37*S.k.acc):84));end(n)}
// the audio clock moves in jumps, so what it says is late by up to one jump: the smallest difference to the steady clock is the true one
let gap=1e9,busy=0;const look=()=>gap=Math.min(gap,performance.now()-ac.currentTime*1000);
const run=()=>{look();knobs();while(next<ac.currentTime+.12){const d=15/bpm(S.k.bpm);if(pos>=pat().len)pos=0;play(pos,next,d);next+=d;pos++}};
const runs=v=>{$('play').setAttribute('aria-pressed',!!v);$('play').querySelector('.led').classList.toggle('on',!!v);lit($('play'),[!!v])},lamp=i=>{at=i;cell.forEach((x,k)=>{x.led.classList.toggle('on',k==i);x.led.parentNode.classList.toggle('now',k==i)});notes()};
async function start(){if(S.out&&up){if(timer)return;for(const c in sent)delete sent[c];held=null;sentLine='';timer=setInterval(knobs,25);knobs();toPanel();ws.send('bplay');mine(2);runs(1);return}   // the S2000: the panel keeps time (bass.h)
 if(busy)return;busy=1;if(!ac)wire();await ac.resume();gap=1e9;for(let i=0;i<12;i++){look();await new Promise(r=>setTimeout(r,5))}busy=0;if(document.hidden)return;live();pos=0;tied=null;marks=[];next=ac.currentTime+.06;timer=setInterval(run,25);run();runs(1)}
function stop(stay){clearInterval(timer);timer=0;jobs.forEach(clearTimeout);jobs.clear();if((S.out||own)&&up&&!stay){ws.send('bstop');mine(0)}for(const c in sent)delete sent[c];held=null;if(ac){amp.gain.cancelScheduledValues(0);amp.gain.setTargetAtTime(0,ac.currentTime,.01);for(const f of[f1,f2,osc])f.frequency.cancelScheduledValues(0)}marks=[];lamp(-1);runs(0)}
$('play').onclick=()=>timer?stop():start();addEventListener('keydown',e=>{if(e.key==' '&&e.target.tagName!='BUTTON'){e.preventDefault();$('play').click()}});document.addEventListener('visibilitychange',()=>{if(document.hidden&&timer&&!S.out)stop()});   // on the S2000 it keeps going with the screen off
const leave=()=>{if(timer&&!S.out)stop(1)};addEventListener('pagehide',leave);$('back').onclick=leave;      // leaving ends the phone's own sound. On the S2000 the riff plays on, like the drums: open this page again to stop it
// ---- the S2000: the same socket and the same 3 bytes as the pads. A slide = CC 65 on, then the next note starts before the old one ends.
// Rosetta 0.39C: CC 74 cutoff, 71 resonance, 12 env mod, 75 decay, on notes that already sound. 64 = what the program says. CC 121 = all back to 64.
let ws,up=0,held=null;const jobs=new Set(),tx=(a,b,c)=>{if(ws&&ws.readyState==1)ws.send(new Uint8Array([a|Math.max(0,Math.min(15,+(keep('ch')||0))),b,c]))};
const midi=(t,f)=>{if(!S.out)return;const j=setTimeout(()=>{jobs.delete(j);f()},Math.max(0,t*1000+gap-performance.now()));jobs.add(j)};
const CC=[[74,'cut'],[71,'res'],[12,'env'],[75,'dec']],sent={};
// the riff for the panel's clock: "bass BPM10 CH LEN" + a step each: r = rest, t0/t1 = tie, NOTE,VELOCITY,0/1 (1 = still held at the next step)
function riff(){const p=pat(),o=[];for(let i=0;i<p.len;i++){const s=p.n[i],h=s.s||after(p,i).on==2&&p.len>1?1:0;o.push(s.on==2?'t'+h:s.on==1?(LOW+s.p+12*s.o+semi())+','+(s.a?90+Math.round(37*S.k.acc):84)+','+h+(S.df?','+Math.round(S.k[s.a?'adc':'dec']*127):''):'r')}
 return 'bass '+Math.round(bpm(S.k.bpm)*10)+' '+Math.max(0,Math.min(15,+(keep('ch')||0)))+' '+p.len+' '+o.join(' ')}
let sentLine='';function toPanel(){try{if(!S.out||!timer||!up)return;const l=riff();if(l!=sentLine){sentLine=l;ws.send(l)}}catch(e){}}   // every change goes over at once, the panel takes it at the next step
function heard(k){if(!S.out||!timer)return;const p=pat(),i=k%p.len,s=p.n[i];lamp(i);if(s.on==1){hz=freq(LOW+s.p+12*s.o+semi());env={t:performance.now()/1000,acc:s.a}}}   // the lamps and the little screen follow the panel's steps
// own: this phone pressed RUN (2 = the panel has not answered yet), so the riff has its knobs: it sends them again when it comes back. STOP ends that riff also when the
// phone's own sound plays by now (the connection blinked). Kept in the browser: a phone may drop the page while its screen is dark. A phone that only looks on sends no knob until one is turned there.
let own=keep('303own')=='1'?1:0;const mine=v=>keep('303own',(own=v)?'1':'');
function panelRuns(on){if(on){if(own)mine(1)}else if(own<2)mine(0);
 if(on&&!timer&&!busy&&up){if(!S.out){S.out=1;outs();live()}sentLine=riff();if(!own)for(const[c,k]of CC)sent[c]=Math.round(S.k[k]*127);timer=setInterval(knobs,25);runs(1)}else if(!on&&timer&&S.out){clearInterval(timer);timer=0;for(const c in sent)delete sent[c];lamp(-1);runs(0)}}
function knobs(){if(S.out&&timer)for(const[c,k]of CC){if(c==75&&S.df)continue;const v=Math.round(S.k[k]*127);if(sent[c]!==v)tx(0xB0,c,sent[c]=v)}}      // only what changed, at most every 25 ms
function rest(){off();tx(0xB0,65,0);tx(0xB0,121,0);for(const c in sent)delete sent[c]}                                // the program is itself again
function note(n,v){const old=held;if(old===n)return;held=n;tx(0xB0,65,old===null?0:127);tx(0x90,n,v);if(old!==null)tx(0x80,old,0)}   // a slide to the same note just rings on
function off(n){if(held!==null&&(n===undefined||n===held)){tx(0x80,held,0);held=null}}
const outs=()=>{$('out').setAttribute('aria-pressed',!!S.out);$('out').querySelector('.led').classList.toggle('on',!!S.out);$('out').disabled=!up&&!S.out;$('snd').disabled=!up};
$('out').onclick=()=>{if(!S.out&&!up)return;if(timer)stop();if(S.out){jobs.forEach(clearTimeout);jobs.clear();rest()}S.out^=1;outs();live();save();if(S.out&&S.df)dfProg()};
(function go(){if(!/^http/.test(location.protocol))return;$('back').hidden=0;try{ws=new WebSocket('ws://'+location.hostname+':81/');ws.binaryType='arraybuffer';ws.onopen=()=>{up=1;outs();ws.send('303')};ws.onmessage=e=>{const d=e.data;if(typeof d!='string')return;if(d.startsWith('theme '))theme(+d.slice(6));else if(d.startsWith('bstep '))heard(+d.slice(6));else if(d.startsWith('brun '))panelRuns(d[5]=='1')};ws.onclose=()=>{up=0;if(own)own=1;if(timer&&S.out){clearInterval(timer);timer=0;lamp(-1);runs(0)}held=null;for(const c in sent)delete sent[c];if(S.out){S.out=0;live()}outs();setTimeout(go,2000)}}catch(e){}})();
// ---- SOUND: the S2000's programs, over the same SysEx as /knobs. A tap gives one what slide needs, a second tap gives it its old values back.
const AK='0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.',two=v=>[v&127,v>>7],sx=(op,...a)=>[0xF0,0x47,0,op,0x48,...a,0xF7],NEED=[[0x48,1],[0x6E,40],[0x70,0]];   // Mono Legato on, glide time, the program's own glide off (CC 65 decides)
const peek=(i,at)=>sx(0x27,...two(i),0,...two(at),1,0),poke=(i,at,v)=>sx(0x28,...two(i),0,...two(at),1,0,v&15,v>>4),was={};
async function ask(ms){const out=[];for(let i=0;i<ms.length;i+=24){const q=ms.slice(i,i+24),c=new AbortController(),t=setTimeout(()=>c.abort(),15000);let a,x;try{a=await fetch('/sx',{method:'POST',headers:{'Content-Type':'text/plain'},body:q.flat().map(b=>b.toString(16).padStart(2,0)).join(''),signal:c.signal});x=await a.text()}catch(e){throw Error('The panel does not answer.')}finally{clearTimeout(t)}
 if(!a.ok)throw Error(x);const m=(x.match(/f0.*?f7/gi)||[]).map(y=>y.match(/../g).map(b=>parseInt(b,16)));if(m.length!=q.length)throw Error('An answer is missing.');out.push(...m)}if(out.some(m=>m[3]==0x16&&m[5]))throw Error('The S2000 said no.');return out}
const bytes=async ms=>(await ask(ms)).map(m=>{if(m.length!=15)throw Error('The answer was cut short.');return m[12]|m[13]<<4}),tell=(t,bad)=>{$('say').textContent=t;$('say').className=bad?'bad':''};
// who is at place i: 12 letters and the number. Places change with every load and every deleted program, and one past the end answers with the LAST program
const who=async i=>{const d=(await ask([sx(0x27,...two(i),0,3,0,13,0)]))[0].slice(12,-1);return Array.from({length:13},(_,x)=>d[2*x]|d[2*x+1]<<4)+''},title=b=>b.map(c=>AK[c]||' ').join('').trim(),
 progs=async()=>{const m=(await ask([sx(2)]))[0];return Array.from({length:m[5]|m[6]<<7},(_,k)=>m.slice(7+12*k,19+12*k))};
let opened=0;async function sounds(){if(timer)stop();const me=++opened;$('box').hidden=0;$('list').replaceChildren();tell('Asking the S2000...');
 try{const l=await progs(),names=l.map(title);if(!l.length)throw Error('No programs in memory yet. Load a sound first.');
  const b=await bytes(names.flatMap((_,i)=>[peek(i,15),peek(i,0x48)]));if(me!=opened)return;
  const tags=l.map((x,i)=>[...x,b[2*i]]+'');
  names.forEach((t,i)=>{const k=el('button','',$('list')),l=el('span','led',k),id=tags[i]+' '+tags.slice(0,i).filter(x=>x==tags[i]).length;el('span','',k).textContent=b[2*i]+1+'  '+t;const e=el('em','',k),lit=v=>{l.classList.toggle('on',!!v);e.textContent=v?was[id]?'UNDO':'SLIDE':'';k.setAttribute('aria-pressed',!!v)};lit(b[2*i+1]);
   k.onclick=async()=>{const all=[...$('list').children];all.forEach(x=>x.disabled=1);try{if(await who(i)!=tags[i]){await sounds();return tell('The programs in the S2000 have changed. This is the list now.',1)}const old=was[id],now=await bytes(NEED.map(([a])=>peek(i,a))),to=old||NEED.map(x=>x[1]);await ask(NEED.map(([a],j)=>poke(i,a,to[j])));
     if(await bytes(NEED.map(([a])=>peek(i,a)))+''!=to+'')throw Error('The S2000 did not take it.');if(old)delete was[id];else if(now+''!=to+'')was[id]=now;lit(to[0]);
     tell(old?t+' is back to how it was.':t+' slides now. Select it on the S2000 and turn S2000 OUT on. To keep it, save it on the S2000.')}catch(x){tell(x.message,1)}all.forEach(x=>x.disabled=0)}});
  tell('Tap a program to make it slide like a 303: one note at a time, with glide.')}catch(e){if(me==opened)tell(e.message,1)}}
// ---- WAVE on the S2000: RS SAW or RS SQUARE (the Rosetta ROM, programs 1 and 2 from the stick), found by name, made ready to slide, picked by program change
let picking=0;async function pick(){if(!S.out||!up||picking)return;picking=1;const want=S.w?'RS SQUARE':'RS SAW';
 try{const i=(await progs()).map(title).indexOf(want);
  if(i<0)throw Error(want+' is not in the S2000. It comes from the Rosetta stick at power-on.');
  const[no,...have]=await bytes([peek(i,15),...NEED.map(([a])=>peek(i,a))]);if(have+''!=NEED.map(x=>x[1])+'')await ask(NEED.map(([a,v])=>poke(i,a,v)));
  off();tx(0xC0,no,0);if(S.df)setTimeout(dfProg,0)}catch(e){$('box').hidden=0;$('list').replaceChildren();tell(e.message,1)}picking=0}
// DEVILFISH on the S2000: the RS program the WAVE switch picks gets SLIDE, TRACK and SOFT ATK; CLASSIC puts back what it had (as long as the page is open)
const kpeek=(i,g,at)=>sx(0x29,...two(i),g,...two(at),1,0),kpoke=(i,g,at,v)=>sx(0x2A,...two(i),g,...two(at),1,0,v&15,v>>4),dfWas={};let dfBusy=0,dfAgain=0;
async function dfProg(){if(!S.out||!up)return;if(dfBusy){dfAgain=1;return}dfBusy=1;
 try{do{dfAgain=0;
  if(!S.df){if(Object.keys(dfWas).length){const l=(await progs()).map(title);for(const t in dfWas){const w=dfWas[t],i=l.indexOf(t);if(i>=0&&(await bytes([peek(i,0x2A)]))[0]==w.o.length)await ask([poke(i,0x6E,w.r),...w.o.flatMap((v,g)=>[kpoke(i,g,8,v[0]),kpoke(i,g,12,v[1])])]);delete dfWas[t]}}continue}
  const want=S.w?'RS SQUARE':'RS SAW',i=(await progs()).map(title).indexOf(want);
  if(i<0)throw Error(want+' is not in the S2000. It comes from the Rosetta stick at power-on.');
  const[g,r]=await bytes([peek(i,0x2A),peek(i,0x6E)]);if(!dfWas[want]||dfWas[want].o.length!=g){const b=g?await bytes(Array.from({length:g},(_,k)=>[kpeek(i,k,8),kpeek(i,k,12)]).flat()):[];dfWas[want]={r,o:Array.from({length:g},(_,k)=>[b[2*k],b[2*k+1]])}}
  await ask([poke(i,0x6E,Math.round(84*S.k.sld**1.58)),...dfWas[want].o.flatMap((_,g)=>[kpoke(i,g,8,Math.round(S.k.trk*24)),kpoke(i,g,12,Math.round(S.k.atk*15))])])}while(dfAgain)}
 catch(e){$('box').hidden=0;$('list').replaceChildren();tell(e.message,1)}dfBusy=0}
$('snd').onclick=sounds;$('shut').onclick=()=>{opened++;$('box').hidden=1};addEventListener('keydown',e=>{if(e.key=='Escape'){$('shut').click();drawer(false)}});
if(S.out)S.out=0;                                        // always starts on the phone: the S2000 is a choice, once it answers
// ---- the picture: two turns of the wave, worked out from the knobs, opening and closing with the notes
const buf=new Float32Array(960);function wave(open){const N=160,ratio=Math.min(70,90*2**(cents()/1200)*open/hz),w=2*Math.PI*ratio/N,y=[];
 const lp=db=>{const q=10**(db/20),a=Math.sin(w)/(2*q),c=Math.cos(w),n=1+a;return[(1-c)/2/n,(1-c)/n,-2*c/n,(1-a)/n,0,0,0,0]},A=lp(S.k.res*19),B=lp(S.k.res*5-1);
 const go=(f,x)=>{const o=f[0]*x+f[1]*f[4]+f[0]*f[5]-f[2]*f[6]-f[3]*f[7];f[5]=f[4];f[4]=x;f[7]=f[6];f[6]=o;return o};for(let i=0;i<960;i++){const p=i%N/N;buf[i]=go(B,go(A,S.w?(p<.5?.8:-.8):1-2*p))}return buf}
// the little screen: drawn again only when something on it changed; an old tablet gets ~15 a second while it plays (its whole page waits on each one)
let drawn='',drawnAt=0;
function draw(){requestAnimationFrame(draw);const c=$('scope'),W=c.nx,H=c.ny;if(!W)return;if(timer){const t=performance.now();if(SLOW&&t-drawnAt<60)return;drawnAt=t;drawn=''}else{const k=[W,H,S.pat,S.w,JSON.stringify(S.k),hz,env.t,env.acc,inks(),COL[1],c.width].join();if(k==drawn)return;drawn=k}const now=S.out&&timer?performance.now()/1000:ac?ac.currentTime:0;
 while(marks.length&&marks[0].t<=now&&timer){const m=marks.shift();lamp(m.i);if(m.n!==null){hz=freq(m.n);if(!m.tie)env={t:m.t,acc:m.a}}}
 const e=timer?Math.exp(-(now-env.t)/(decOf(env.acc))):.35,b=wave(1+(2**(S.k.env*4.5*(env.acc?1+.5*S.k.acc:1))-1)*Math.max(0,Math.min(1,e)));
 const D=new Uint8Array(W*H);text(D,c,1,1,'P'+(S.pat+1));const q=''+bpm(S.k.bpm);text(D,c,W-q.length*6,1,q);for(let x=0;x<W;x++){let a=1e9,z=-1;for(let k=Math.floor(x*320/W);k<=Math.ceil((x+1)*320/W);k++){const y=Math.min(H-2,Math.max(10,Math.round(10+(H-12)*(.5-Math.tanh(b[Math.min(959,600+k)]*.7)*.5))));a=Math.min(a,y);z=Math.max(z,y)}for(let k=a;k<=z;k++)D[k*W+x]=1}paint(c,D)}
for(const t of['gesturestart','contextmenu','touchmove'])document.addEventListener(t,e=>{if(t!='touchmove'||!$('list').contains(e.target))e.preventDefault()},{passive:false});
addEventListener('resize',size);COL=LCDS[0];waves();outs();lampDF();size();theme(+(keep('th')||0));draw();
</script><script src=/rs.js></script></html>
)P303";
