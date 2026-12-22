// The /analog page in a headless browser, against test/knobs_emu.py (start that first).   node test/analog_test.js [url] [picture.png]
const {spawn}=require('child_process'),fs=require('fs'),os=require('os'),path=require('path');
const URL_=process.argv[2]||'http://127.0.0.1:8099/analog',PIC=process.argv[3],dir=fs.mkdtempSync(path.join(os.tmpdir(),'analog-'));
const exe=['C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe','C:/Program Files/Google/Chrome/Application/chrome.exe'].find(fs.existsSync);
const sleep=ms=>new Promise(r=>setTimeout(r,ms));let bad=0;const check=(ok,t)=>{console.log(ok?'ok   ':'WRONG',t);bad+=!ok};
(async()=>{
 const br=spawn(exe,['--headless=new','--remote-debugging-port=9379','--user-data-dir='+dir,'--no-first-run','--disable-gpu','about:blank'],{stdio:'ignore'});
 let t;for(let i=0;i<60&&!t;i++){await sleep(250);try{t=(await(await fetch('http://127.0.0.1:9379/json')).json()).find(x=>x.type=='page')}catch(e){}}
 const ws=new WebSocket(t.webSocketDebuggerUrl);await new Promise(r=>ws.onopen=r);let id=0;const wait={},errs=[];
 ws.onmessage=e=>{const m=JSON.parse(e.data);if(m.id)wait[m.id](m);if(m.method=='Runtime.exceptionThrown')errs.push(m.params.exceptionDetails.exception?.description||m.params.exceptionDetails.text)};
 const cdp=(method,params={})=>new Promise(r=>{wait[++id]=r;ws.send(JSON.stringify({id,method,params}))});
 const js=async x=>{const m=await cdp('Runtime.evaluate',{expression:x,awaitPromise:true,returnByValue:true});if(m.result.exceptionDetails)throw Error(m.result.exceptionDetails.exception?.description);return m.result.result.value};
 const until=async(x,ms=60000)=>{const a=Date.now();while(Date.now()-a<ms){if(await js(x).catch(()=>false))return true;await sleep(100)}console.log('   gave up on',x,'| status:',await js("$('say').textContent"));return false};
 const shot=async f=>fs.writeFileSync(f,Buffer.from((await cdp('Page.captureScreenshot',{captureBeyondViewport:false})).result.data,'base64'));
 const view=(w,h)=>cdp('Emulation.setDeviceMetricsOverride',{width:w,height:h,deviceScaleFactor:2,mobile:true});
 await cdp('Runtime.enable');await cdp('Page.enable');await view(1180,820);
 await cdp('Page.addScriptToEvaluateOnNewDocument',{source:"window.midi=[];window.WebSocket=class{constructor(){this.readyState=1}send(b){midi.push([...b])}}"});await cdp('Page.navigate',{url:URL_});await sleep(800);
 const idle="!busy&&!Object.keys(want).length&&!!now",fresh="readProg(item).then(s=>JSON.stringify(s))",S=async()=>JSON.parse(await js(fresh));
 check(await until(idle),'the page reads the S2000: '+await js("$('p').options.length+' programs, '+$('p').selectedOptions[0].text+', '+now.k.length+' keygroups'"));
 const first=await js(fresh);check(first==await js('JSON.stringify(was)'),'what it shows is what the S2000 has');
 // the mouse, as a finger: down on one jack, move, up on another (real events through the browser)
 const mouse=async(type,[x,y])=>cdp('Input.dispatchMouseEvent',{type,x,y,button:'left',buttons:type=='mouseReleased'?0:1,clickCount:1});
 const at=async q=>js(`(()=>{const r=document.querySelector('${q}').getBoundingClientRect();return[r.left+r.width/2,r.top+r.height/2]})()`);
 const dragJ=async(a,b)=>{const p=await at(a),q=await at(b);await mouse('mousePressed',p);for(let k=1;k<=6;k++)await mouse('mouseMoved',[p[0]+(q[0]-p[0])*k/6,p[1]+(q[1]-p[1])*k/6]);await mouse('mouseReleased',q);await sleep(100);await until(idle)};
 const tap=async a=>{const p=await at(a);await mouse('mousePressed',p);await mouse('mouseReleased',p);await sleep(100);await until(idle)};
 const sg=v=>v>127?v-256:v;
 await dragJ('.h[data-o="8"]','.h[data-i="3"]');let s=await S();check(s.h[0x55]==8&&s.k[0][0x98]==25,'drag LFO 2 to VCF CV 2: source '+s.h[0x55]+', amount '+sg(s.k[0][0x98]));
 check(await js("$('cab').querySelectorAll('circle').length")>=4&&await js("getComputedStyle($('cab').querySelectorAll('path')[1]).strokeWidth")=='6px','the cable is drawn, 6 px, two plugs');
 await dragJ('.h[data-i="3"]','.h[data-i="8"]');s=await S();check(s.h[0x55]==0&&s.h[0x4C]==8&&s.h[0x59]==25,'pull it over to PAN 1: it moves with its amount');
 await tap('.h[data-i="8"]');s=await S();check(s.h[0x4C]==0,'tap PAN 1: unplugged');
 await tap('.h[data-o="9"]');check(await js("sel==9"),'tap ENV 1 out: it waits');await tap('.h[data-i="5"]');s=await S();check(s.h[0x4F]==9&&s.h[0x5C]==25,'... tap AM 1: patched');
 await dragJ('.h[data-o="8"]','.h[data-i="0"]');check(await js("/only takes LFO 1/.test($('say').textContent)"),'VIB refuses LFO 2: '+await js("$('say').textContent"));
 await dragJ('.h[data-o="7"]','.h[data-i="0"]');s=await S();check(sg(s.k[0][0x96])!=0,'VIB takes LFO 1: amount '+sg(s.k[0][0x96]));
 await dragJ('.h[data-o="10"]','.h[data-i="2"]');s=await S();check(s.h[0x54]==10&&s.k.every(k=>k[0x9C]&&k[0x9E]),'ENV 2 into CV 1 (its peak is set)');
 if(PIC){await sleep(200);await shot(PIC)}
 await js("$('u').onclick()");await sleep(300);await until(idle);check(await js(fresh)==first,'Undo all: every byte back');
 // every knob, one step with the arrow key, and its byte
 const ks=await js("[...document.querySelectorAll('.k')].map(d=>d.dataset.p)");let wrong=[];
 for(const k of ks){const b4=await js(`kval('${k}')`),[lo,hi]=await js(`krange('${k}')`),u=b4>=hi?'ArrowDown':'ArrowUp';await js(`document.querySelector('.k[data-p="${k}"]').onkeydown({key:'${u}',preventDefault(){}})`);await until(idle);
  const want=b4+(u=='ArrowUp'?1:-1),s=await S(),got=await js(`(()=>{const s=${JSON.stringify(s)};return /^m\\d+$/.test('${k}')?amtOf(s,+'${k}'.slice(1)):pv(s,'${k}')})()`);if(got!=want)wrong.push(`${k} ${b4}->${got} not ${want}`)}
 check(!wrong.length,ks.length+' knobs, each byte moves by one '+wrong.join(' | '));
 await js("$('u').onclick()");await sleep(300);await until(idle);check(await js(fresh)==first,'Undo all again');
 await dragJ('.h[data-o="8"]','.h[data-i="3"]');await view(390,844);await sleep(400);check(await js("rot&&$('cab').querySelectorAll('circle').length>=4"),'a phone held upright: the panel turns, cables stay');
 if(PIC)await shot(PIC.replace('.png','_phone.png'));
 const p=await at('.h[data-i="3"]');await mouse('mousePressed',p);await mouse('mouseReleased',p);await sleep(100);await until(idle);s=await S();check(s.h[0x55]==0,'... and a tap there still finds the jack');
 await js("$('u').onclick()");await sleep(300);await until(idle);check(await js(fresh)==first,'Undo all');
 check(!errs.length,'no script errors '+errs.join(' | '));console.log(bad?bad+' WRONG':'ALL OK');ws.close();br.kill();await sleep(500);try{fs.rmSync(dir,{recursive:true,force:true})}catch(e){}process.exit(bad?1:0)})();
