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
fs.writeFileSync(process.argv[2],img);console.log(bad?bad+' wrong':'all right');
