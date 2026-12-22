// The page /lite: the S2000's screen, its menu keys and 16 pads for OLD tablets and phones (Chrome 30+, Android 4.x, old iPads).
// Plain ES5, no CSS grid, no CSS variables, touch events (no pointer events). The full pages send such browsers here by themselves.
// Same socket and the same messages as page.h: [1 key down/up], [2 wheel steps], 3-byte MIDI; 257-byte screens come back.
#pragma once
static const char LITE[] PROGMEM = R"HTML(<!doctype html><html lang=en><head><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no"><title>S2000 lite</title>
<style>
*{-webkit-box-sizing:border-box;box-sizing:border-box}
html,body{margin:0;background:#cbc6b8;color:#2b2a27;font:bold 13px Arial,Helvetica,sans-serif;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:rgba(0,0,0,0)}
#box{max-width:1300px;margin:0 auto;padding:8px}
.row{display:-webkit-box;display:-webkit-flex;display:flex;margin:0 -4px}
.row>*{-webkit-box-flex:1;-webkit-flex:1;flex:1;margin:4px;min-width:0;display:block;width:100%}
button,select{font:inherit;color:#2b2a27;background:#ebe7dc;border:0;border-radius:5px;box-shadow:0 2px 0 #8d887b;padding:12px 2px;min-height:46px;-webkit-appearance:none}
select{padding:12px 6px}
button.d{background:#d6d0c1;box-shadow:none;-webkit-transform:translateY(2px);transform:translateY(2px)}
button.l{background:#2b2a27;color:#ebe7dc}
header{overflow:hidden;padding:2px 4px 8px}header b{font-size:19px}header i{font-style:normal;color:#6b675d;margin-left:6px;font-weight:normal}
#st{float:right;color:#6b675d;font-weight:normal;padding-top:4px}#st.bad{color:#a3261b}
#glass{background:#2b2a27;border-radius:8px;padding:8px 8px 2px;margin-bottom:6px}
canvas{display:block;width:100%;border-radius:3px}
#soft button{background:#4a4843;color:#eee9db;box-shadow:0 2px 0 #1a1917}
#strip{height:70px;border-radius:8px;background:#2b2a27;color:#cbc6b8;text-align:center;line-height:70px;font-weight:normal;margin:4px 0}
#strip.d{background:#4a4843}
#pads .row>div{position:relative;border-radius:7px;background:#3a3c40;color:#c8ced3;box-shadow:0 3px 0 #111}
#pads .row>div:before{content:"";display:block;padding-top:100%}
#pads span,#pads em{position:absolute;font-size:11px;font-style:normal;pointer-events:none}#pads span{left:7px;top:6px}#pads em{right:7px;bottom:6px;opacity:.8}
#pads .row>div.on{background:#e5583a;color:#111;-webkit-transform:translateY(2px);transform:translateY(2px);box-shadow:none}
.col{width:100%}
body.pads #B,body.menu #A{display:none}
@media (min-width:700px) and (orientation:landscape){.col{float:left;width:50%;padding:0 6px}#tabs{display:none}body.pads #B,body.menu #A{display:block}}
#foot{clear:both;text-align:center;padding:14px;font-weight:normal;color:#6b675d}#foot a{color:#2b2a27}
</style></head>
<body class=pads><div id=box>
<div class=col id=L>
<header><b>S2000</b><i>Rosetta OS &middot; lite</i><span id=st>Connecting</span></header>
<div id=glass><canvas id=lcd width=856 height=200></canvas>
<div class=row id=soft><button data-k=9>&#9650;</button><button id=col>COLOUR</button><button data-k=21>&#9650;</button></div></div>
<div class=row id=tabs><button id=tp>PADS</button><button id=tm>MENU</button></div>
<div id=B>
<div id=strip>&#9664; drag here = the data wheel &#9654;</div>
<div class=row><button id=dn>&#8722; DATA</button><button id=up>DATA +</button></div>
<div class=row><button data-k=4>&#9664; PAGE</button><button data-k=0>PAGE &#9654;</button><button data-k=20>&#9664; GROUP</button><button data-k=16>GROUP &#9654;</button></div>
<div class=row><button data-k=1>EDIT</button><button data-k=5>EXIT</button><button data-k=8>LOAD</button><button data-k=25>SAVE</button></div>
<div class=row><button data-k=17>MULTI</button><button data-k=12>EFFECTS</button><button data-k=13>GLOBAL</button><button data-k=29 style="color:#b8342a">&#9679; REC</button></div>
<div class=row><button data-k=24 style="color:#1e7d45">&#9654; PLAY</button><select id=ch></select></div>
</div></div>
<div class=col id=A>
<div class=row id=banks><button data-b=0>A</button><button data-b=1>B</button><button data-b=2>C</button><button data-b=3>D</button><button id=full>FULL LEVEL</button></div>
<div id=pads></div>
</div>
<div id=foot>A simple page for older tablets. <a href="/?full">The full page</a> needs a newer browser.</div>
</div><script>
(function(){
var $=function(i){return document.getElementById(i)};
function keep(k,v){try{if(v===undefined)return localStorage[k];localStorage[k]=v}catch(e){}}
function each(s,f){var l=document.querySelectorAll(s);for(var i=0;i<l.length;i++)f(l[i])}
function cls(el,c,on){var s=(' '+el.className+' ').replace(' '+c+' ',' ');el.className=(on?s+c:s).replace(/^\s+|\s+$/g,'')}
var N=['C','C#','D','D#','E','F','F#','G','G#','A','A#','B'];
var ws=null,bank=+(keep('bank')||0),full=0,ch=keep('ch');ch=ch===undefined||ch===null||ch===''?__CH__:+ch;
var say=function(t,bad){$('st').textContent=t;$('st').className=bad?'bad':''};
function raw(a,b,c){if(ws&&ws.readyState==1)ws.send(new Uint8Array([a,b,c]).buffer)}

// ---- its screen: dots, drawn the same way as the full page
var PAL=[['#080c10','#101820','rainbow'],['#0c0a07','#1a140b','#ffb54a'],['#020a03','#081407','#3dff5a'],['#06121c','#0d2030','#8fd8ff'],['#7f9c1d','#86a425','#1d2a0a']];
var pal=+(keep('lpal')||0)%PAL.length,g=$('lcd').getContext('2d'),cells=new Uint8Array(257);
function draw(b){cells=b;var p=PAL[pal],yes=p[2],c,y,x,r;g.fillStyle=p[0];g.fillRect(0,0,856,200);
 if(yes=='rainbow'){yes=g.createLinearGradient(0,0,856,0);for(var i=0;i<=12;i++)yes.addColorStop(i/12,'hsl('+i*30+',100%,'+(i>6&&i<10?68:55)+'%)')}
 for(c=0;c<32;c++)for(y=0;y<8;y++){r=b[1+c*8+y]||0;for(x=0;x<5;x++){g.fillStyle=(r>>(4-x))&1?yes:p[1];g.fillRect(16+(c&15)*52+x*9,12+(c>>4)*92+y*10,8,9)}}}
draw(cells);

// ---- the socket
function go(){if(!window.WebSocket){say('This browser cannot talk to the panel (no WebSocket)',1);return}
 try{ws=new WebSocket('ws://'+location.hostname+':81/')}catch(e){say('No socket: '+e.message,1);return}
 ws.binaryType='arraybuffer';
 ws.onmessage=function(e){if(typeof e.data!='string'){draw(new Uint8Array(e.data));return}
  var a=e.data.split(' ');if(a[0]=='build'||a[0]=='theme'||a[0]=='show'||a[0]=='saver')return;
  if(a[0]=='2')say('v'+a[1]);else if(a[0]=='1')say('Start the S2000 with the Rosetta stick in',1);else say('Waiting for the S2000',1)};
 ws.onclose=function(){letGo();say('Panel is gone, trying again',1);setTimeout(go,1000)}}
go();

// ---- fingers and the mouse: every press has an id, and a job for when it lets go
var held={};
function release(id){var f=held[id];if(f){delete held[id];f()}}
function letGo(){for(var id in held)if(held.hasOwnProperty(id))release(id)}
function press(el,down){
 el.addEventListener('touchstart',function(e){e.preventDefault();for(var i=0;i<e.changedTouches.length;i++){var t=e.changedTouches[i],id='t'+t.identifier;release(id);held[id]=down(t)}},false);
 el.addEventListener('mousedown',function(e){e.preventDefault();release('m');held.m=down(e)},false)}
function ends(e){for(var i=0;i<e.changedTouches.length;i++)release('t'+e.changedTouches[i].identifier)}
document.addEventListener('touchend',ends,false);document.addEventListener('touchcancel',ends,false);
document.addEventListener('mouseup',function(){release('m')},false);
window.addEventListener('blur',letGo,false);
document.addEventListener('contextmenu',function(e){e.preventDefault()},false);

// ---- keys: held as long as you hold them
function tap(k){raw(1,k,1);setTimeout(function(){raw(1,k,0)},60)}
each('[data-k]',function(b){var k=+b.getAttribute('data-k');press(b,function(){cls(b,'d',1);raw(1,k,1);return function(){cls(b,'d',0);raw(1,k,0)}})});
press($('lcd'),function(t){var r=$('lcd').getBoundingClientRect();if(t.clientY-r.top>r.height/2)tap(t.clientX-r.left<r.width/2?9:21);return function(){}});
$('col').onclick=function(){pal=(pal+1)%PAL.length;keep('lpal',pal);draw(cells)};

// ---- the data wheel: drag along the strip (22 px a step), or hold DATA - / +
function step(n){if(n)raw(2,n&255,0)}
var st=$('strip'),drag={};
press(st,function(t){var id=t.identifier===undefined?'m':'t'+t.identifier;drag[id]={x:t.clientX,acc:0};cls(st,'d',1);return function(){delete drag[id];cls(st,'d',0)}});
function moved(id,x){var d=drag[id];if(!d)return;d.acc+=x-d.x;d.x=x;var n=d.acc>0?Math.floor(d.acc/22):Math.ceil(d.acc/22);d.acc-=n*22;step(n)}
st.addEventListener('touchmove',function(e){e.preventDefault();for(var i=0;i<e.changedTouches.length;i++){var t=e.changedTouches[i];moved('t'+t.identifier,t.clientX)}},false);
document.addEventListener('mousemove',function(e){moved('m',e.clientX)},false);
function repeat(b,n){press(b,function(){cls(b,'d',1);step(n);var r=setTimeout(function(){r=setInterval(function(){step(n)},90)},400);return function(){cls(b,'d',0);clearTimeout(r);clearInterval(r)}})}
repeat($('dn'),-1);repeat($('up'),1);

// ---- MIDI channel
for(var i=1;i<17;i++){var o=document.createElement('option');o.value=i-1;o.textContent='MIDI '+i;$('ch').appendChild(o)}
$('ch').value=ch;$('ch').onchange=function(){ch=+$('ch').value;keep('ch',ch)};

// ---- pads: high on the pad = loud
var pads=[];
for(var r=3;r>=0;r--){var row=document.createElement('div');row.className='row';for(var c=0;c<4;c++){var d=document.createElement('div');d.appendChild(document.createElement('span'));d.appendChild(document.createElement('em'));row.appendChild(d);pads[r*4+c]=d}$('pads').appendChild(row)}
function label(){for(var i=0;i<16;i++){var n=36+bank*16+i;pads[i].firstChild.textContent='ABCD'.charAt(bank)+(i<9?'0':'')+(i+1);pads[i].lastChild.textContent=N[n%12]+(Math.floor(n/12)-2)}
 each('[data-b]',function(b){cls(b,'l',+b.getAttribute('data-b')==bank)});cls($('full'),'l',!!full)}
for(var p=0;p<16;p++)(function(i){var d=pads[i];press(d,function(t){var rc=d.getBoundingClientRect(),v=full?127:Math.round(127-80*Math.min(1,Math.max(0,(t.clientY-rc.top)/rc.height))),n=36+bank*16+i,s=ch;
 cls(d,'on',1);raw(0x90|s,n,v);return function(){raw(0x80|s,n,0);cls(d,'on',0)}})})(p);
each('[data-b]',function(b){b.onclick=function(){bank=+b.getAttribute('data-b');keep('bank',bank);label()}});
$('full').onclick=function(){full^=1;label()};label();

// ---- one screen: PADS or MENU (side by side on a tablet lying down)
function tab(t){document.body.className=t;keep('ltab',t);cls($('tp'),'l',t=='pads');cls($('tm'),'l',t=='menu')}
$('tp').onclick=function(){tab('pads')};$('tm').onclick=function(){tab('menu')};tab(keep('ltab')||'pads');
})();
</script></body></html>)HTML";
