# Export hand-keyed animation frames at native resolution.
from playwright.sync_api import sync_playwright
import base64
from pathlib import Path
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
 page=b.new_page()
 page.add_init_script("window.requestAnimationFrame=()=>0")
 page.add_script_tag(content=Path('tools/knight.js').read_text())
 r=page.evaluate('''()=>{
 canvas.width=640;canvas.height=512;ctx.imageSmoothingEnabled=false;
 for(let i=0;i<80;i++){
 let x=26+64*(i%10),y=51+64*Math.floor(i/10);
 let o={x,y,dir:1,ground:true,vx:0};
 let f=20+i*8;
 if(i>=6&&i<16){stride=i-6;o.vx=2;f=10+stride*3}
 if(i===16||i===17)o.dash=1;
 if(i===18)o.lift=1;
 if(i>=19&&i<22){o.ground=false;o.vy=(i-20)*4}
 if(i===22)o.land=6;
 if(i===23)o.turn=5;
 if(i===24)o.charge=25;
 if(i===25)o.release=3;
 if(i===26)o.guard=true;
 if(i===27)o.stun=5;
 if(i===28)o.sleep=1;
 if(i===29)o.slam=true;
 if(i>=30&&i<63){o.slash=11-((i-30)%11);o.combo=Math.floor((i-30)/11)+1}
 if(i>=63&&i<74){o.slash=11-(i-63);o.combo=1;o.ground=false;o.down=true}
 if(i===74)f=1;
 if(i===75)o.sleep=.61;
 if(i===76)o.lift=.48;
 ctx.save();ctx.beginPath();ctx.rect(x-26,y-51,64,64);ctx.clip();
 if(i===25||i>=30&&i<74){
 const old=swipe;swipe=()=>{};drawKnight(o,f);swipe=old;
 }else drawKnight(o,f);ctx.restore()
 }return canvas.toDataURL()}''')
 Path('art/knight.png').write_bytes(base64.b64decode(r.split(',')[1]))
