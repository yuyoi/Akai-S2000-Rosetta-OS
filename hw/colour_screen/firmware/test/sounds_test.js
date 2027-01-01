// The Akai part of the sound page on a PC: node sounds_test.js OUT.img  (then read it with akaitool: python -m akaitool info OUT.img)
const fs=require('fs'),s=fs.readFileSync(__dirname+'/../s2000_panel/sounds.h','utf8'),js=s.slice(s.indexOf('// AKAI.'),s.indexOf('// END OF AKAI'));
const A=new Function(js+';return{blank,good,volumes,freeList,addVolume,dropVolume,makeFiles,tidy,clean,CL,NC}')();
const img=new Uint8Array(A.CL*A.NC);let h=A.blank(),bad=0;const ok=(n,x)=>{if(!x){bad++;console.log('WRONG',n)}};
const tone=(f,s)=>A.tidy([Float32Array.from({length:44100*s},(_,i)=>i<500?0:Math.sin(i*f*6.2832/44100)*.3*Math.exp(-i/9000))]);
const add=(name,n,kit,s=.4)=>{const slot=A.volumes(h).length,r=A.addVolume(h,name,A.makeFiles(name,Array.from({length:n},(_,i)=>({name:'tone '+i,pcm:tone(100+40*i,s)})),kit,slot));for(const p of r.pieces)img.set(p.data,p.at);img.set(h);return r};
const drop=i=>{const v=A.volumes(h)[i];A.dropVolume(h,v,img.slice(v.dir*A.CL,v.dir*A.CL+12288));img.set(h)};
ok('header',A.good(h));const all=A.freeList(h).length;ok('free',all==A.NC-3);
add('KIT ONE',16,true);add('BASS',1,false);const f2=A.freeList(h).length;add('KIT TWO',20,true);drop(2);ok('freed all',A.freeList(h).length==f2);
drop(0);const r=add('KIT THREE',40,true,.5);ok('fills the hole first',r.pieces.length>1);ok('slot used again',r.slot==0);ok('two folders',A.volumes(h).length==2);
let full=0;try{const b=h.slice();add('TOO BIG',64,true,3);}catch(e){full=/full/.test(e.message)}ok('full is told',full);ok('full changes nothing',A.volumes(h).length==2);
ok('names',A.clean('snåre (final).v2 long name')=='SN RE FINAL'||console.log(A.clean('snåre (final).v2 long name')));ok('silence',A.tidy([new Float32Array(100)]).length==0);
// the home screen is known with every effect on, and nothing else is taken for it
const atHome=new Function(s.match(/const atHome=.*?;/)[0]+'return atHome')();
for(const f of[' OFF ',' ROOM',' HALL','PLATE',' ECHO',' PING','CHORS','FLANG',' JUNO',' TAPE',' DUB ',' RESO','E+CHO','P+CHO','E+FLG','D+JNO','D+FLG','P+JNO','R+JNO','T+RES',' REV ','RVHAL','RVSHT','RVLNG','RVECH','RVOCT','RVPNG'])ok('home '+f,atHome('WIFI DRUMS  *  1LOAD '+f+' EDIT '));
for(const t of['DISK LOAD       FLOPPY      HDSK','Partition Volume  A   SKY       ','Clear Mem?      YES          NO ','Loading         SKY PAD         '])ok('not home '+t,!atHome(t));
// load() with a pretend S2000 (its texts as the real one shows them): a kit that does not fit is told at once, and a sound's name is never taken for an error
const src=s.slice(s.indexOf('const text=async'),s.indexOf('run(drive);show();'));
async function tryLoad(name,sounds,end,clear=true){                 // end = what the S2000 shows after the last sound, '' = it all fits
  const keys=[],said=[],home=p=>(p.padEnd(12)+'*  1LOAD  OFF  EDIT '),vol=()=>'Partition Volume  A '+V[at].padEnd(12),V=['OTHER',name];let at=0,page='home',left=[],prog='RS DRUMS',stays=0;
  const scr=()=>page=='home'?home(prog):page=='disk'?'DISK LOAD       FLOPPY      HDSK':page=='part'?vol():page=='ent'?'All P+S         Ent vol      GO ':page=='clear'?'Clear Mem?      YES          NO ':page=='load'?(left.length?'Loading         '+left.shift():(page=end?'msg':'ent',end||'All P+S         Ent vol      GO ')).padEnd(32):end.padEnd(32);
  class WS{constructor(){setTimeout(()=>this.onopen(),1)}close(){}send(b){if(b[0]==2){const n=b[1]>127?b[1]-256:b[1];if(page=='part')at=Math.max(0,Math.min(V.length-1,at+n));if(page=='home')prog=n<0?'RS DRUMS':'P ONE';return}if(!b[2])return;const k=b[1];keys.push(k);
    if(page=='msg'||k==5)page=page=='home'||page=='disk'?'home':page=='msg'?'ent':page=='ent'?'part':page=='part'?'disk':'home';else if(k==8)page='disk';else if(k==21&&page=='disk')page='part';else if(k==16&&page=='part')page='ent';else if(k==21&&page=='ent')page='clear';else if(page=='clear'){stays=k==21;left=sounds.slice();page='load'}}}
  const dir=new Uint8Array(A.CL);dir.set(H.enc('P ONE'.padEnd(12)),0);dir[16]=0x70;const fetch=async()=>({text:async()=>'ok\nstatus 0\nus 1\nbytes 36\n52'+'0'.repeat(4)+[...scr()].map(c=>c.charCodeAt(0).toString(16).padStart(2,'0')).join('')+'00\n'});
  const load=new Function('get','CL','dec','enc','WebSocket','location','say','$','fetch','wait','hex',src+';return load')(async()=>dir,A.CL,H.dec,H.enc,WS,{hostname:'x'},t=>said.push(t),()=>({checked:clear}),fetch,ms=>new Promise(r=>setTimeout(r,ms/100)),t=>t.match(/../g).map(x=>parseInt(x,16)));
  const t0=Date.now();try{await load({dir:3,name})}catch(e){return{err:e.message,keys,said,ms:Date.now()-t0,page,stays}}return{keys,said,ms:Date.now()-t0,page,prog,stays}}
const H=new Function(js+';return{dec,enc}')();
(async()=>{let r=await tryLoad('KIT TWO',['TONE 1','FULL BASS','TERROR','TOO MANY','NOT ENOUGH'],'');ok('it loads, whatever the sounds are called: '+(r.err||''),!r.err&&r.page=='home'&&r.prog=='P ONE'&&/is on the pads/.test(r.said.pop())&&!r.stays);
 for(const e of['INSUFFICIENT    WAVE MEMORY!','TOO MANY PROGS, KGRPS, SAMPLES!','NOT ENOUGH FREE SAMPLE SPACE!','PROG/KGRP/SAMPLESPACE FULL!']){r=await tryLoad('KIT TWO',['TONE 1','TONE 2'],e,false);ok(e+': '+r.err,/memory is full: KIT TWO did not fit/.test(r.err)&&r.ms<3000&&r.keys.pop()==5&&r.page=='home'&&r.stays)}
 r=await tryLoad('KIT TWO',['TONE 1'],'DISK ERROR');ok('another text is shown as it is: '+r.err,/did not expect: "DISK ERROR"/.test(r.err));
 fs.writeFileSync(process.argv[2],img);console.log(bad?bad+' wrong':'all right')})();
