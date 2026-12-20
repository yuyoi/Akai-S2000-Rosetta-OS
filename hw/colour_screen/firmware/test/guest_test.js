// The guest effects of /knobs, the part without a page: are the bytes the ones tools/fxbank.py makes, and is every effect of the library allowed?
//   node test/guest_test.js [library.json]     (writes the library for tools/lab/fxaudition.py)
const fs=require('fs'),{execFileSync}=require('child_process'),P=__dirname+'/../../../../tools',src=fs.readFileSync(__dirname+'/../s2000_panel/knobs.h','utf8');
const part=src.slice(src.indexOf('const AK='),src.indexOf('// ---- END OF AKAI')),{record,LIB,poke}=new Function(part+';return{record,LIB,poke}')();let bad=0;
const py=JSON.parse(execFileSync('py',['-3','-I','-c',`
import sys,json,re; sys.path.insert(0,sys.argv[1]); import fxbank as B
b=B.bank(); t=B.nasm(b); o=[]
for i,(n,s,m,r) in enumerate(b):
    q=t[t.index(f"fxp{i}:   db"):]; q=q[:q.find("\\nfx",5)]; e=list(n.ljust(8).encode()); v=[]
    if "LOREL" in q: continue
    for l in q.split("\\n"):
        l=l.split("db '")[1].split("', ",1)[1] if "db '" in l else l.strip(); w=l.startswith("dw"); 
        for x in l.replace("dw","").replace("db","").split(","): x=int(x.strip(),0); v+= [x&255,x>>8] if w else [x]
    o.append(dict(n=n,bytes=e+v,st=[[g,"RLB"[r],d/44.1] for _,g,r,d in s],mv=[[k["gain"],"RLB"[k["route"]],k["center"]/44.1,k["depth"]/44.1,k["inc"]*(2e6/4087)/65536,k["phase"]/65536*360+1e-6] for k in m]))
print(json.dumps(o))`,P],{maxBuffer:1e8}));
for(const e of py){if(e.st.length>6)continue;const r=record(e.n,e.st,e.mv),ok=r.length==e.bytes.length&&r.every((v,i)=>v==e.bytes[i]||i==8);bad+=!ok;if(!ok)console.log('WRONG',e.n,'\n',r.join(' '),'\n',e.bytes.join(' '))}
console.log(py.length,'built-in effects compared');
for(const e of LIB){const r=record(e.n,e.st,e.mv),fb=[...e.st,...e.mv].filter(t=>t[1]=='B').reduce((a,t)=>a+Math.abs(t[0]),0);const ok=r.length<=146&&e.n.length<=8&&fb<=.97;bad+=!ok;console.log(ok?'ok   ':'WRONG',e.n.padEnd(9),r.length,'bytes, feedback',fb.toFixed(2),'limit',r[8],poke(0,r).length,'messages')}
if(process.argv[2])fs.writeFileSync(process.argv[2],JSON.stringify(LIB));console.log(bad?'WRONG '+bad:'ALL OK');
