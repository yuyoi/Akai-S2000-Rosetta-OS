// The /mods page (mod matrix) in a headless browser, against test/knobs_emu.py (start that first).   node test/mods_test.js [url] [picture.png]
const {spawn}=require('child_process'),fs=require('fs'),os=require('os'),path=require('path');
const URL_=process.argv[2]||'http://127.0.0.1:8099/mods',PIC=process.argv[3],dir=fs.mkdtempSync(path.join(os.tmpdir(),'mods-'));
const exe=['C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe','C:/Program Files/Google/Chrome/Application/chrome.exe'].find(fs.existsSync);
const sleep=ms=>new Promise(r=>setTimeout(r,ms));let bad=0;const check=(ok,t)=>{console.log(ok?'ok   ':'WRONG',t);bad+=!ok};
(async()=>{
 const br=spawn(exe,['--headless=new','--remote-debugging-port=9378','--user-data-dir='+dir,'--no-first-run','--disable-gpu','about:blank'],{stdio:'ignore'});
 let t;for(let i=0;i<60&&!t;i++){await sleep(250);try{t=(await(await fetch('http://127.0.0.1:9378/json')).json()).find(x=>x.type=='page')}catch(e){}}
 const ws=new WebSocket(t.webSocketDebuggerUrl);await new Promise(r=>ws.onopen=r);let id=0;const wait={},errs=[];
 ws.onmessage=e=>{const m=JSON.parse(e.data);if(m.id)wait[m.id](m);if(m.method=='Runtime.exceptionThrown')errs.push(m.params.exceptionDetails.exception?.description||m.params.exceptionDetails.text)};
 const cdp=(method,params={})=>new Promise(r=>{wait[++id]=r;ws.send(JSON.stringify({id,method,params}))});
 const js=async x=>{const m=await cdp('Runtime.evaluate',{expression:x,awaitPromise:true,returnByValue:true});if(m.result.exceptionDetails)throw Error(m.result.exceptionDetails.exception?.description);return m.result.result.value};
 const until=async(x,ms=60000)=>{const a=Date.now();while(Date.now()-a<ms){if(await js(x).catch(()=>false))return true;await sleep(100)}console.log('   gave up on',x,'| status:',await js("$('s').textContent"));return false};
 const shot=async f=>fs.writeFileSync(f,Buffer.from((await cdp('Page.captureScreenshot',{captureBeyondViewport:false})).result.data,'base64'));
 await cdp('Runtime.enable');await cdp('Page.enable');await cdp('Emulation.setDeviceMetricsOverride',{width:390,height:844,deviceScaleFactor:2,mobile:true});
 await cdp('Page.addScriptToEvaluateOnNewDocument',{source:"window.midi=[];window.WebSocket=class{constructor(){this.readyState=1}send(b){midi.push([...b])}}"});await cdp('Page.navigate',{url:URL_});await sleep(800);
 const idle="!busy&&!Object.keys(want).length&&now&&!$('a0').disabled",fresh="readProg(item).then(s=>JSON.stringify(s))",S=async()=>JSON.parse(await js(fresh));
 check(await until(idle),'the page reads the S2000: '+await js("$('p').options.length+' programs, '+$('p').selectedOptions[0].text+', '+now.k.length+' keygroups'"));
 const first=await js(fresh);check(first==await js('JSON.stringify(was)'),'what it shows is what the S2000 has');
 console.log('   routes as read:',await js("RT.map(r=>r[1]+' '+SRC[srcOf(now,r)]+' '+amtOf(now,r)).join(' | ')"));
 // every route: a source and an amount
 const RT=await js('RT');
 for(const [i,r] of RT.entries()){const src=r[2]==null?7:1+(i*3)%14,amt=(i%2?-1:1)*(7+i*3);
  if(r[2]!=null){await js(`$('s${i}').value=${src};$('s${i}').onchange()`);await until(idle)}
  await js(`$('a${i}').value=${amt};$('a${i}').oninput()`);await until(idle);
  const s=await S(),gs=r[2]==null?7:s.h[r[2]],raw=r[3]=='h'?s.h[r[4]]:s.k[0][r[4]],ga=raw>127?raw-256:raw;
  check(gs==src&&ga==amt&&s.k.every(k=>r[3]=='h'||k[r[4]]==s.k[0][r[4]]||JSON.parse(first).k.length>1),`${r[1]}: ${src}/${amt} arrived as ${gs}/${ga}`)}
 check(await js(`${fresh}.then(s=>s==JSON.stringify(now))`),'page and S2000 agree on every byte');
 // the knobs
 const KN=await js('KN');for(const [i,f] of KN.entries()){const v=f[6]=='w'?2:Math.min(f[5],5+i*4);await js(`$('n${i}').value=${v};$('n${i}')[${f[6]=='w'}?'onchange':'oninput']()`);await until(idle);
  const s=await S(),g=f[2]=='h'?s.h[f[3]]:s.k[0][f[3]];check(g==v,`${f[0]} / ${f[1]}: ${v} arrived as ${g}`)}
 await js("$('u').onclick()");await sleep(300);await until(idle);check(await js(fresh)==first,'Undo all: every byte back');
 // the grid: a square on, the same square off
 await js(`$('mx').querySelector('.c[data-r="3"][data-s="8"]').click()`);await until(idle);let s=await S();
 check(s.h[0x55]==8&&s.k[0][0x98]!=0,'tap LFO2 x Filter 2: source '+s.h[0x55]+', amount '+(s.k[0][0x98]>127?s.k[0][0x98]-256:s.k[0][0x98]));
 check(await js(`!!$('mx').querySelector('.c[data-r="3"][data-s="8"] i').offsetWidth`),'... and the square shows a dot');
 await js(`$('mx').querySelector('.c[data-r="3"][data-s="8"]').click()`);await until(idle);s=await S();check(s.h[0x55]==0,'tap it again: off');
 await js(`$('mx').querySelector('.c[data-r="0"][data-s="3"]').click()`);await until(idle);check(await js(fresh)==JSON.stringify(s),'Vibrato is always LFO 1: other squares do nothing');
 await js("$('u').onclick()");await sleep(300);await until(idle);
 // quick starts
 await js("$('q0').onclick()");await until(idle);s=await S();check(s.h[0x55]==8&&s.k[0][0x98]==256-30&&s.h[0x1D]>=20&&s.h[0x1E]>=60,'Wobble: LFO 2 into Filter 2 at -30, LFO 2 speed '+s.h[0x1D]+' depth '+s.h[0x1E]+', cutoff '+s.k[0][7]);
 if(PIC){await js('scrollTo(0,0)');await sleep(200);await shot(PIC);await js("$('w2').scrollIntoView({block:'start'})");await sleep(300);await shot(PIC.replace('.png','_rows.png'))}
 await js("$('u').onclick()");await sleep(300);await until(idle);check(await js(fresh)==first,'Undo all takes it back');
 await js("$('q2').onclick()");await until(idle);s=await S();check(s.h[0x4C]==8&&s.h[0x59]==50,'Auto pan: LFO 2 into Pan 1 at +50');await js("$('u').onclick()");await sleep(300);await until(idle);
 // SPACE movers (OG SYSTEMs): Plane = LFO 2 triangle, slow, into Pan 1 +50 and the pitch -4; Whale = slower, pitch +5, Filter 2 +20, pan +25
 await js("$('q3').onclick()");await until(idle);s=await S();check(s.h[0x62]==0&&s.h[0x1D]==10&&s.h[0x1E]==99&&s.h[0x4C]==8&&s.h[0x59]==50&&s.h[0x57]==8&&s.k.every(k=>k[0x9A]==256-4),'Plane: LFO 2 tri speed 10 into Pan 1 +50, pitch -4 on every keygroup');
 await js("$('q4').onclick()");await until(idle);s=await S();check(s.h[0x61]==0&&s.h[0x21]==72&&s.h[0x22]==35&&s.k.every(k=>k[0x96]==8)&&s.h[0x62]==3&&s.h[0x4F]==8&&s.h[0x5C]==10,'Drone: LFO 1 buzz on the vibrato, LFO 2 random into pan and Volume 1');
 await js("$('u').onclick()");await sleep(300);await until(idle);await js("$('q6').onclick()");await until(idle);s=await S();check(s.h[0x1D]==4&&s.h[0x57]==8&&s.k.every(k=>k[0x9A]==5&&k[0x98]==20)&&s.h[0x55]==8&&s.h[0x59]==25,'Whale: LFO 2 speed 4 into pitch +5, Filter 2 +20, Pan 1 +25');
 await js("$('u').onclick()");await sleep(300);await until(idle);
 // a fast swipe ends on the last value
 await js("for(let v=-50;v<=33;v++){$('a2').value=v;$('a2').oninput()}");await until(idle);s=await S();check(s.k[0][0x97]==33,'a fast swipe ends on the last value');
 await js("$('u').onclick()");await sleep(300);await until(idle);check(await js(fresh)==first,'and Undo all again');
 const ks=await js('now.k.length');if(ks>1){await js("$('g').value=1;$('g').onchange()");await js("$('a2').value=-17;$('a2').oninput()");await until(idle);s=await S();const o=JSON.parse(first);
  check(s.k[1][0x97]==256-17&&s.k.every((k,i)=>i==1||k[0x97]==o.k[i][0x97]),'one keygroup only: the others stay');await js("$('u').onclick()");await sleep(300);await until(idle)}
 await js("$('p').value=$('p').options.length-1;$('p').onchange()");await sleep(300);check(await until(idle),'another program: '+await js("$('p').selectedOptions[0].text"));
 await js("Element.prototype.setPointerCapture=()=>0;$('k').children[0].onpointerdown({preventDefault(){},pointerId:1});$('k').children[0].onpointerup()");check(await js('JSON.stringify(midi)')=='[[144,48,100],[128,48,0]]','the keys play C3: '+await js('JSON.stringify(midi)'));
 check(!errs.length,'no script errors '+errs.join(' | '));console.log(bad?bad+' WRONG':'ALL OK');ws.close();br.kill();await sleep(500);try{fs.rmSync(dir,{recursive:true,force:true})}catch(e){}process.exit(bad?1:0)})();
