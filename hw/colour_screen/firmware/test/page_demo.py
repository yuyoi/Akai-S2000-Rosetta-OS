"""The web page as one file that runs anywhere: the real page.h with a small pretend S2000 behind it.
python test/page_demo.py OUT.html"""
import json, sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
src = (Path(__file__).parent.parent / "s2000_panel/page.h").read_text(encoding="utf8")
page = src[src.index('R"HTML(') + 7:src.index(')HTML"')].replace("__CH__", "0")
f = ImageFont.load_default_imagefont()
def cell(c):
    im = Image.new("1", (6, 11)); ImageDraw.Draw(im).text((0, 0), c, fill=1, font=f); return [sum(16 >> x for x in range(5) if im.getpixel((x, y + 2))) for y in range(8)]
font = {chr(c): cell(chr(c)) for c in range(32, 127)}
mock = """<script>/* DEMO ONLY: a pretend S2000, so the page works without one */
(()=>{const F=%s,M=['SAMPLES+ZONES','AMP ENVELOPE','FILTER+ENV2','PITCH+BEND','OUTPUT','KEYGROUPS','PROGRAM','MODS+LFO'],P=['RS PLUCK','RS BASS','RS STRINGS','RS DRUMS'];
let at='home',m=0,p=0,me;const show=()=>{const t=at=='home'?(P[p].padEnd(14)+String(36+p)).padEnd(16)+'LOAD  HALL  EDIT':at=='load'?'LOAD FROM FLOPPY'+'GO          EXIT':('EDIT PROGRAM '+(m+1)+'/8').padEnd(16)+('>'+M[m]).padEnd(16);
 const b=new Uint8Array(257);b[0]=76;[...t].forEach((c,i)=>b.set(F[c]||F[' '],1+i*8));me.onmessage({data:b.buffer})};
window.WebSocket=class{constructor(){me=this;this.readyState=1;setTimeout(()=>{show();this.onmessage({data:'2 0.36C'})},50)}
 send(b){if(typeof b=='string'||b[0]>2)return;if(b[0]==1){if(!b[2])return;const k=b[1];if(at=='home'){if(k==21||k==1)at='menu';if(k==9||k==8)at='load'}else if(k==5||k==9||k==21)at='home'}
  else{const n=b[1]>127?-1:1;if(at=='menu')m=Math.max(0,Math.min(7,m+n));if(at=='home')p=(p+n+4)%%4}show()}}})()</script>""" % json.dumps(font, separators=(",", ":"))
assert page.count("</div><script>") == 1
Path(sys.argv[1]).write_text(page.replace("</div><script>", "</div>" + mock + "<script>").replace("location='/update'", "alert('Only on the real panel')"), encoding="utf8")
