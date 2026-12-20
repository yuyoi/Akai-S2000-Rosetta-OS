// The /knobs page in a headless browser, against test/knobs_emu.py (start that first).   node test/knobs_test.js [url] [picture.png]
const {spawn}=require('child_process'),fs=require('fs'),os=require('os'),path=require('path');
const URL_=process.argv[2]||'http://127.0.0.1:8099/knobs',PIC=process.argv[3],dir=fs.mkdtempSync(path.join(os.tmpdir(),'knobs-'));
const exe=['C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe','C:/Program Files/Google/Chrome/Application/chrome.exe'].find(fs.existsSync);
const sleep=ms=>new Promise(r=>setTimeout(r,ms));let bad=0;const check=(ok,t)=>{console.log(ok?'ok   ':'WRONG',t);bad+=!ok};
(async()=>{
 const br=spawn(exe,['--headless=new','--remote-debugging-port=9377','--user-data-dir='+dir,'--no-first-run','--disable-gpu','about:blank'],{stdio:'ignore'});
 let t;for(let i=0;i<60&&!t;i++){await sleep(250);try{t=(await(await fetch('http://127.0.0.1:9377/json')).json()).find(x=>x.type=='page')}catch(e){}}
 const ws=new WebSocket(t.webSocketDebuggerUrl);await new Promise(r=>ws.onopen=r);let id=0;const wait={},errs=[];
 ws.onmessage=e=>{const m=JSON.parse(e.data);if(m.id)wait[m.id](m);if(m.method=='Runtime.exceptionThrown')errs.push(m.params.exceptionDetails.exception?.description||m.params.exceptionDetails.text)};
 const cdp=(method,params={})=>new Promise(r=>{wait[++id]=r;ws.send(JSON.stringify({id,method,params}))});
 const js=async x=>{const m=await cdp('Runtime.evaluate',{expression:x,awaitPromise:true,returnByValue:true});if(m.result.exceptionDetails)throw Error(m.result.exceptionDetails.exception?.description);return m.result.result.value};
 const until=async(x,ms=60000)=>{const a=Date.now();while(Date.now()-a<ms){if(await js(x))return true;await sleep(100)}console.log('   gave up on',x,'| status:',await js("$('s').textContent"));return false};
 await cdp('Runtime.enable');await cdp('Page.enable');await cdp('Emulation.setDeviceMetricsOverride',{width:390,height:844,deviceScaleFactor:2,mobile:true});await cdp('Page.navigate',{url:URL_});await sleep(800);
 const idle="!busy&&!Object.keys(want).length&&now&&!$('r0').disabled",fresh="read(item).then(s=>JSON.stringify(s))";
 check(await until(idle),'the page reads the S2000: '+await js("$('p').options.length+' programs, '+$('p').selectedOptions[0].text+', '+now.k.length+' keygroups'"));
 const first=await js(fresh);check(first==await js('JSON.stringify(was)'),'what it shows is what the S2000 has');
 if(PIC)fs.writeFileSync(PIC,Buffer.from((await cdp('Page.captureScreenshot',{captureBeyondViewport:false})).result.data,'base64'));
 const move=async(i,v)=>{await js(`$('r${i}').value=${v};$('r${i}').oninput()`);await until(idle)};
 const n=await js('F.length');for(let i=0;i<n;i++){const v=await js(`(()=>{const f=F[${i}],v=val(now,f),a=Math.round((f[4]+f[5])/2)+3;return a==v?a+1:a})()`);await move(i,v);
  const s=JSON.parse(await js(fresh)),f=await js(`F[${i}]`),raw=f[2]=='h'?s.h[f[3]]:s.k[0][f[3]],got=f[4]<0&&raw>127?raw-256:raw;check(got==v,`${f[0]} / ${f[1]}: ${v} arrived as ${got}`)}
 check(await js(`${fresh}.then(s=>s==JSON.stringify(now))`),'page and S2000 still agree on every byte');
 await js("$('u').onclick()");await sleep(300);await until(idle);check(await js(fresh)==first,'Undo all: every byte back');
 await js("for(let v=20;v<=70;v++){$('r0').value=v;$('r0').oninput()}");await until(idle);check(await js('read(item).then(s=>s.k[0][7])')==70,'a fast swipe ends on the last value');
 await js("$('u').onclick()");await sleep(300);await until(idle);
 const ks=await js('now.k.length');if(ks>1){await js("$('g').value=1;$('g').onchange()");await move(1,7);const s=JSON.parse(await js(fresh)),o=JSON.parse(first);check(s.k[1][149]==7&&s.k.every((k,i)=>i==1||k[149]==o.k[i][149]),'one keygroup only: the others stay')}
 await js("$('p').value=$('p').options.length-1;$('p').onchange()");await sleep(300);check(await until(idle),'another program: '+await js("$('p').selectedOptions[0].text"));
 // saved sounds
 await js("localStorage.removeItem('sounds');picked('');window.prompt=()=>'test one';window.confirm=()=>true");await move(0,33);await move(4,21);await js("$('w').onclick()");check(await js("Object.keys(saved())=='test one'&&$('m').value=='test one'"),'a sound is saved on the phone');
 const kept=await js("JSON.stringify(saved()['test one'])");await js("$('p').value=0;$('p').onchange()");await sleep(300);await until(idle);const b4=await js(fresh);await js("$('m').value='test one';$('m').onchange()");await sleep(300);await until(idle+"&&!$('m').disabled");
 const s=JSON.parse(await js(fresh)),p=JSON.parse(kept),o=JSON.parse(b4);check(s.k.every((k,i)=>JSON.stringify(k)==JSON.stringify(p.k[Math.min(i,p.k.length-1)]))&&Object.keys(p.h).every(a=>s.h[a]==p.h[a]),'... and goes onto another program: '+p.k.length+' keygroups onto '+s.k.length);
 check(s.h[42]==o.h[42]&&s.h[66]==o.h[66]&&s.k.length==o.k.length,'its tuning and keygroups stay');await js("$('u').onclick()");await sleep(300);await until(idle);check(await js(fresh)==b4,'Undo all takes it back');
 await js("localStorage.sounds='{\"bad\":{\"h\":{},\"k\":[{}]}}';picked('');$('m').value='bad';$('m').onchange()");await sleep(200);check(/damaged/.test(await js("$('s').textContent"))&&await js(fresh)==b4,'a damaged one is refused');await js("$('w').onclick()");check(await js("Object.keys(saved()).length")==0,'and deleted');
 if(PIC)fs.writeFileSync(PIC,Buffer.from((await cdp('Page.captureScreenshot',{captureBeyondViewport:false})).result.data,'base64'));
 check(!errs.length,'no script errors '+errs.join(' | '));console.log(bad?bad+' WRONG':'ALL OK');ws.close();br.kill();await sleep(500);try{fs.rmSync(dir,{recursive:true,force:true})}catch(e){}process.exit(bad?1:0)})();
