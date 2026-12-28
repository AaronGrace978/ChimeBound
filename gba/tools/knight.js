"use strict";
// Local origin at boot level. Legs use knee and heel positions, arms use elbow and fist.
const helm=[
'        aaaa          ',
'       acdefa         ',
'      acdaadea        ',
'      aca  aca        ',
'      acdaaca         ',
'       abdeda         ',
'     aacdeefedaa      ',
'    abcdddeeeffea     ',
'   abccdccefffefda    ',
'  abbcdddcdeeeedda    ',
'  abccdedceddeefeda   ',
'  abcccdedcdedeeeda   ',
'  abcccddeeeeddddda   ',
' abccdddeeeeffffeeea  ',
' abdeeeeffffeddddedea ',
'acdeedddcbbbaaaaaaaaaa',
'aedccbaaaaaaaaaaaaaaa ',
' aaaaaaaaaaaaaaaaaaa  ',
'   aaaaaaaaaaaaaaaaa  ',
'    aaaaaaaaaaaaaaa   ',
'     aaaaaaaaaaaaa    ',
'      aaaaaaaaaa      '];
const coat=[
'   aaaaaaaaaa  ',
'  aagghhggggaa ',
'  ahggggggagaa ',
' aaggggaagdfaa ',
' aagggaaadeda  ',
' aaaaacddeaaba ',
' abccddcceefea ',
' aabaaaaaedeaa ',
'aaghggggagggaa ',
'aggggggaagggga ',
'acdedcaaacddca ',
'aaaabaa  aaaaa '];
const boot=[' aaaaaa  ','acddeeda ','abccdcba ',' abbdcaa ',' accbccaa','acddedeeda','aaaaaaaaaa'];
const glove=[' aaaa ','adeed a','acddca','abccba',' aaaa '];
// Two weight transfers per cycle, with a held toe-off and a short flight.
const strides=[
 [10,-7,10,0], [9,-6,6,0], [6,-7,1,0],[0,-6,-3,0],
 [-5,-6,-8,0],[-7,-8,-13,-3],[-5,-10,-14,-7],[1,-12,-8,-9],
 [7,-13,-2,-8],[10,-11,6,-5]
];
const strikes=[
 [-2.65,-2.45,-1.81,-.95,-.2,.53,1.01,1.19,1.28,1.17,.96],
 [1.85,1.51,1.08,.36,-.52,-1.22,-1.79,-2.07,-2.08,-1.91,-1.47],
 [-2.9,-3.01,-2.63,-1.4,-.31,0,.08,.13,.17,.27,.51]
];

let stride=0;
const canvas=document.createElement('canvas'), ctx=canvas.getContext('2d');
const gold='#ffda72',white='#fff8ce',mint='#78ffeb',ink='#090e20',red='#ff5570',abs=Math.abs,sin=Math.sin,cos=Math.cos,R=Math.round;
function box(x,y,w,h,c){ctx.fillStyle=c;ctx.fillRect(R(x),R(y),R(w),R(h))}
const pal={a:'#0a0b1b',b:'#432233',c:'#955133',d:'#e49137',e:'#ffd05c',f:'#fff6b4',g:'#334058',h:'#70819a',r:'#9e1333',s:'#f0283a',w:'#ff7850',m:mint,p:'#329697',v:'#f2fffa',l:'#893e79',q:'#d05694',z:red};
function sprite(rows,x,y){
 rows.forEach((row,j)=>{for(let i=0;i<row.length;i++)if(pal[row[i]])box(x+i,y+j,1,1,pal[row[i]])})
}
const tiny=['   aaa   ','  aefda  ','   aca   ','  acdea  ',' acdefea ',' acdedea ','acddeeeea','aeeefffea','aaaaeaaaa','    a    '];
function bell(x,y,scale=1){
 ctx.save();ctx.translate(R(x),R(y));ctx.scale(scale,scale);sprite(tiny,-4,-5);ctx.restore()
}
function keyPose(o,f){
 const run=o.ground&&abs(o.vx)>1&&!o.guard, i=Math.floor(stride);
 let hip=-12+R(sin(f*.085)*.68),lean=0,tilt=0,
 a=[-3,-7,-6,0],b=[6,-7,5,0],rear=[-7,-5,-7,0],hand=[3,-1,8,0],angle=.47;
 if(run){
 hip=[-13,-11,-11,-12,-14][i%5];lean=[3,4,5,5,4][i%5];tilt=2;
 a=strides[i];b=strides[(i+5)%10];
 let arm=R(8*cos((i+1)*.628));
 rear=[-arm*.8,-5,-arm+2,-5-abs(arm)*.42];
 hand=[arm*.83,-5,arm+2,-4-abs(arm)*.65];angle=1.2-arm*.17
 }
 if(!o.ground){
 if(o.vy< -2){a=[-3,-6,-8,1];b=[8,-13,4,-6];lean=2;hip=-12;tilt=-1;hand=[7,-10,9,-15];rear=[-9,-5,-11,0];angle=-1.1}
 else if(o.vy<1.6){a=[-5,-7,-11,-5];b=[7,-11,10,-5];hip=-11;rear=[-10,-7,-14,-8];hand=[8,-7,13,-9];angle=.1}
 else{a=[-5,-7,-9,-3];b=[5,-6,5,1];lean=-1;tilt=1;hip=-12;hand=[8,-7,12,-12];rear=[-8,-9,-12,-13];angle=-.82}
 }
 if(o.land&&o.ground){hip+=Math.ceil(o.land*.72);lean+=3;tilt=2;hand=[6,-4,10,-3];angle=.34}
 if(o.turn&&o.ground){lean=-4;hip=-9;tilt=-2;a=[-6,-7,-10,0];b=[6,-5,3,0]}
 if(o.guard){lean=-2;hip=-10;rear=[4,-5,8,-7];hand=[7,-5,11,-9];angle=-.4}
 if(o.charge>13){lean=-3;tilt=1;hand=[-6,-4,-10,-6];angle=-2.05;rear=[7,-6,12,-6]}
 if(o.release){lean=5;hip=-10;tilt=2;hand=[8,-7,15,-7];angle=0;rear=[-9,-5,-14,-4]}
 if(o.slash){
 const j=11-o.slash;angle=o.down?1.57:strikes[o.combo-1][j];
 let reach=[8,9,11,13,16,16,15,14,12,10,9][j];
 lean=[-4,-4,0,4,6,6,5,4,3,2,1][j];tilt=R(lean*.5);
 if(o.combo===2)tilt=-tilt;
 if(o.ground){hip=[-10,-10,-11,-12,-12,-11,-10,-9,-9,-10,-11][j];a=[-3,-6,-10,0];b=[9,-6,9,0]}
 hand=[cos(angle+.4)*7,-7+sin(angle+.4)*7,cos(angle)*reach,-7+sin(angle)*reach];
 if(o.ground&&angle>0){angle=Math.min(angle,.93);hand[3]=Math.min(hand[3],-3);hand[2]=Math.max(hand[2],8)}
 rear=[-lean-4,-6,3-lean*2,-5];if(o.down){lean=2;tilt=3;a=[-6,-9,-11,-6];b=[6,-8,8,-4]}
 }
 if(o.dash){
 hip=-7;lean=9;tilt=5;a=[-7,-4,-15,0];b=[9,-6,4,0];rear=[-6,-6,-12,-6];hand=[-3,-4,-10,-2];angle=3.4
 }
 if(o.slam){a=[-6,-10,-8,-5];b=[7,-11,8,-6];hand=[5,-2,3,5];angle=1.57;hip=-11;tilt=3}
 if(o.stun){lean=-6;tilt=-4;hip=-12;hand=[7,-6,11,-4];rear=[-11,-10,-14,-13];angle=.3}
 if(o.sleep){hip=-12+R(o.sleep*7);lean=R(o.sleep*4);tilt=R(o.sleep*5);a=[-6,-4,-8,0];b=[8,-5,8,0];hand=[6,-3,11,-3];angle=.48}
 if(o.lift){hand=[9,-9,15,-8-o.lift*10];angle=.25-o.lift*1.15;tilt=-2}
 return {hip,lean,tilt,a,b,rear,hand,angle}
}
// Draw stepped bands at native pixel resolution, including the black silhouette.
function strip(x,y,X,Y,w,c){
 const n=Math.max(abs(X-x),abs(Y-y),1);
 for(let i=0;i<=n;i++)box(x+(X-x)*i/n-w/2,y+(Y-y)*i/n-w/2,w,w,c)
}
function scarf(o,f,q,live){
 const root=q.lean-4;
 for(let i=13;i>0;i--){
 let a=live&&cloth.length?cloth[i]:null;
 let x=a?(a.x-o.x)*o.dir:root-i*2.4,y=a?a.y-o.y:q.hip-10+sin(f*.15-i*.4)*i*.24+i*.28;
 let w=i>11?3:5;
 box(x-1,y-1,4,w+2,'#450f30');box(x-1,y,4,w,'#ac0d32');box(x-1,y,4,w-2,'#ff3342');
 if(i<10)box(x-1,y,4,1,'#ff8662');
 if(i>4)box(x-1,y+5+sin(i*.4+f*.16)*2,3,2,'#ac1239');
 if(i===11)box(x,y,1,4,'#ffbc50')
 }
}
function drawKnight(o,f,live=false){
 const q=keyPose(o,f),{hip,lean,tilt,a,b,hand,rear,angle}=q,H=hip-10;
 ctx.save();ctx.translate(R(o.x),R(o.y));ctx.scale(o.dir,1);
 scarf(o,f,q,live);
 function leg([x,y,X,Y],far){
 strip(0,hip,x,y,6,ink);strip(x,y,X,Y-4,6,ink);
 strip(0,hip,x,y,4,far?'#242039':'#3e4052');
 strip(x,y,X,Y-4,3,'#805038');sprite(boot,R(X)-4,R(Y)-7);
 if(far)box(X-3,Y-6,6,5,'#180b2877')
 }
 function arm([x,y,X,Y],far){
 x+=lean*.6; X+=lean*.6;y+=hip;Y+=hip;
 const sx=lean*.65+(far?2:-3),sy=hip-4;
 strip(sx,sy,x,y,6,ink);strip(x,y,X,Y,6,ink);
 strip(sx,sy,x,y,4,far?'#252038':'#494256');strip(x,y,X,Y,4,'#aa6037');
 if(!far)sprite([' aaaaa ','adeeda ','acddca ',' abba  '],R(sx)-3,sy-2);
 sprite(glove,R(X)-3,R(Y)-2)
 }
 leg(a,true);arm(rear,true);leg(b,false);
 for(let j=0;j<coat.length;j++)sprite([coat[j]],-7+R(lean*(11-j)/11),hip-8+j);
 function weapon(){
 arm(hand,false);
 let wx=hand[2]+lean*.6,wy=hip+hand[3];
 strip(wx,wy,wx+9*cos(angle),wy+9*sin(angle),3,ink);
 strip(wx,wy,wx+9*cos(angle),wy+9*sin(angle),1,gold);
 ctx.save();ctx.translate(R(wx+10*cos(angle)),R(wy+10*sin(angle)));ctx.rotate(angle-Math.PI/2);
 bell(0,0,o.slash||o.lift?1.4:1);box(1,-2,1,3,'#69312c');box(2,0,1,2,'#69312c');ctx.restore();
 }
 
 if(o.slash||o.release){
 ctx.save();
 if(o.ground){ctx.beginPath();ctx.rect(-85,-85,170,86);ctx.clip()}
 swipe(o,lean*.6,H);ctx.restore()
 }
 weapon();
 if(!o.slash&&!o.dash&&!o.lift&&o.ground&&abs(o.vx)<1){
 for(let i=0;i<5;i++)box(2+i,hip+1+R(sin(i*.85)*2),1,1,i%2?gold:'#aa703a')
 }
 let hx=lean-11,hy=H-23;
 for(let j=0;j<helm.length;j++){
 let dx=R(tilt*(19-j)/18);
 sprite([helm[j]],hx+dx,hy+j)
 }
 const eyes=o.sleep>.57?0:(f%207<5||o.stun?1:4);
 box(lean-4,H-5,12,5,ink);
 if(eyes){box(lean,H-5,2,eyes,white);box(lean+5,H-5,2,eyes,white)}
 sprite(['  aaaaaaaaaaaaa  ',' assssswwwwwsssa ','asssssrrrrrsssa  ',' arrrrsssssrra   ','  aaaaaaaaaa     '],lean-10,H);
 
 
 ctx.restore()
}
function swipe(){}