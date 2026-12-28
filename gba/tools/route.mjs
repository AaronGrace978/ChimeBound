import fs from 'node:fs'
const e=new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync('out/game.wasm')),{env:{sound(){}}}).exports
e.initGame()
let rec=[],marks=[],btn=0,log=[],checkpoints=[],all=process.argv.includes('all')
const [A,B,sel,start,r,l,u,d,R,L]=[1,2,4,8,16,32,64,128,256,512];
const get=e.inspect,m=()=>get(0),z=()=>get(1),room=()=>get(2),x=()=>get(3),y=()=>get(4),hp=()=>get(5),t=()=>get(13),gr=()=>get(14);
const stat=()=>[rec.length,'mode'+m(),z()+'.'+room(),'x'+x(),'y'+y(),'hp'+hp(),'powers'+get(7),'bells'+get(8),'boss'+get(10),'chimes'+get(11),'open'+get(12),'plate'+get(21),'clock'+get(22),'hover'+get(16)]
function info(){console.log(stat().join(' '))}
function frame(b=0){btn=b;e.advanceGame(b);rec.push(b);if(rec.length>64000)throw Error("limit")}
function next(n,b=0){for(let i=0;i<n;i++)frame(b)}
function press(b){if(btn&b)frame();frame(b);frame(0)}
function ok(cond,code='FAIL'){if(!cond)throw Error(code)}
function speech(){
 if(m()==2)press(start);
 for(let i=0;m()==4&&i<5;i++)press(A);
 ok(m()==3,'interrupted')
}
function begin(){
 next(80);press(start);
 for(let i=0;i<9;i++){next(40);mark("intro"+i);press(i===5?B:A)}
 ok(m()==3);next(24);mark("awake")
}
function mark(s){marks.push([rec.length,s])}
function tick(k=0){
 if(m()!==3)speech();
 frame(k);
 if(m()===10)throw Error('died')
}
function walk(X,attack=true,guard=0){
 let way=x()<X?1:-1,n=0,zone=z(),q=room();
 while((X-x())*way>1&&room()===q&&z()===zone){
 if(n++>320)throw Error('walking to '+X);
 tick((way==1?r:l)|(attack&&n%14===2?B:0)|guard)
 }
}
function long(X){next(26,r|A);frame(r|R);next(10,r);frame(A|r);let i=0;while(!gr()&&i++<110){tick(A|(x()<X?r:0))}info()}
function land(){
 let i=0;while(!gr()&&i++<95)tick();tick();
}
function jump(X,dbl=false,second=29,startAt=0){
 let way=x()<=X?1:-1,k=0,zone=z(),q=room();
 if(btn&A)frame();
 do{
 let mask=Math.abs(X-x())<2?0:x()<X?r:l;
 tick(mask|((dbl&&k===second-1)?0:A)|(k%15===4?B:0));
 k++;
 if(k>170)throw Error('jump '+X);
 }while(room()==q&&z()===zone&&(!gr()||k<3));
 if(process.env.DEBUG)info();
 tick()
}
function door(X){
 walk(X);land();speech();let q=room();press(u);speech();ok(room()!=q,'door '+X)
}
function end(){
 let q=room();walk(490);speech();ok(room()!==q,'blocked edge')
}
function home(){walk(78);press(u);mark('shrine'+z());press(start);next(12);mark('map'+z());press(start)}
function fork(){
 ok(room()==2);walk(130);speech();jump(163);mark('fork'+z());door(160);
}
function gift(){
 ok(room()==5);walk(95);jump(152);press(B);speech();ok(get(7)&1<<z(),'gift');

 if(z()&&process.argv.includes("links")){
 let prev=z();walk(127);jump(48,true);door(48);ok(z()===prev-1&&room()===9,"hidden door");door(48);
 ok(z()===prev&&room()===5,"return door");walk(160);land();
 }
 mark('gift'+z());door(280);end()
}
function rest(){
 walk(360);press(u);ok(hp()==8,'heal');walk(447);mark('door'+z());door(448);mark("battle"+z());
}
function chime(){
 ok(room()==8);walk(152);press(u);if(z()==4)return;
 speech();next(160);mark('chime'+z());ok(get(11)&1<<z());door(280)
}
function first(){
 home();walk(192);jump(285);walk(330);jump(408);end();
 walk(90);jump(170);walk(196);jump(308);walk(329);land();jump(423);end();
 fork();walk(72);jump(140);jump(216);jump(304);jump(399);end();gift();
 walk(144);mark('wall');frame(R|r);next(14,r);ok(get(12));end();
 walk(79);jump(156);jump(262);jump(343);rest();
 walk(48);press(B);next(22);walk(90);jump(121);press(B);next(27);walk(183);press(B);next(24);mark('market');end();chime()
}
function second(){
 home();walk(133);jump(232);walk(264);jump(356);end();
 walk(96);jump(184);jump(290);walk(313);land();jump(421);end();
 fork();walk(100);jump(181);jump(280);jump(371);walk(434);end();gift();
 walk(120);jump(234,true);mark('high');ok(get(12));end();
 walk(74);jump(174,true);jump(264,true);jump(337);rest();fight();end();chime()
}
function fight(){
 let n=0;
 while(get(10)&&n++<2000){
 let k=0;
 if(z()==1){
 let way=x()<61?r:x()>67?l:0;
 k=way|(n%65===0?0:A)|(n%16===5?B:0);
 }
 if(z()==2)k=L|(n%18===1?B:0);
 if(z()==3){
 let a=get(22)%180;k=(x()<153?r:x()>166?l:0);
 if(a>=83&&a<107)k|=A;
 if(a===108||a===113)k|=d;
 if(a>=116&&a%14===6)k|=B;
 }
 if(z()==4)k=L|(n%16===1?B:0)|(Math.abs(get(28)-x())>31?(x()<get(28)?r:l):0);
 if(n===50||n===125||n===351)mark('boss'+z()+'_'+n);
 tick(k)
 }
 ok(n<2000,'fight timeout');next(15);mark('won'+z())
}
function third(){
 home();walk(155);jump(306,true);walk(344);jump(422);end();
 walk(91);jump(227,true);walk(280);jump(426,true);end();
 fork();walk(85);long(242);walk(270);long(425);end();gift();
 walk(111);next(240,L);ok(get(12),'return');mark('mirror');end();
 walk(78);long(255);jump(347);rest();fight();end();chime()
}
function fourth(){
 home();walk(138);jump(213,true);jump(302,true);jump(425,true);end();
 walk(88);jump(175,true);jump(256,true);jump(336,true);jump(431,true);end();
 fork();walk(102);jump(185,true);jump(259,true);jump(342,true);jump(447,true);end();gift();
 walk(79);jump(183,true);frame(A);next(8,A);press(d);land();ok(get(12),'floor');end();
 walk(64);press(B);next(9);frame(R|r);next(39,r);frame(R|r);next(42,r);walk(345);rest();fight();end();chime()
}
function fifth(){
 home();walk(127);jump(210,true);jump(299,true);jump(410,true);end();
 walk(91);jump(187,true);jump(263,true);jump(338,true);jump(427,true);end();
 fork();walk(123);jump(252,true);jump(410,true);end();gift();
 walk(188);jump(322,true);end();
 walk(79);jump(156,true);jump(258,true);jump(335,true);rest();fight();end();chime()
}
function conclude(){
 ok(m()===11);mark('choice');press(A);ok(m()===2);
 for(let i=0;i<(all?5:4);i++){next(42);mark('finish'+i);press(A)}
 ok(m()==12,'credits');next(5);mark('credits');info()
}
try{
 begin();first();info();second();info();third();info();fourth();info();fifth();info();if(all)secrets();conclude();
}catch(err){console.log(err.stack);info();mark('oops');process.exitCode=1}
let lines=[],i=0;
for(let [n,label] of [...marks,[rec.length,'last']]){
 while(i<n){let j=i;while(i<n&&rec[i]===rec[j])i++;lines.push((i-j)+' '+rec[j])}
 lines.push('/tmp/gb-'+label+'.ppm')
}
fs.writeFileSync('out/'+(all?'all':'solo')+'.keys',lines.join('\n')+'\n')
function travel(i){
 if(m()===11){press(d);press(A)}else{press(start);press(A)}
 ok(m()===9,'travel');while(get(19)!==i)press(d);press(A);ok(z()===i&&room()===0,'travel wrong place')
}
function secrets(){
 for(let i=0;i<5;i++){
 travel(i);home();
 if(i===0){walk(192);jump(285);walk(330);jump(408)}
 if(i===1){walk(133);jump(232);walk(264);jump(356)}
 if(i===2){walk(155);jump(306,true);walk(344);jump(422)}
 if(i===3){walk(138);jump(213,true);jump(302,true);jump(425,true)}
 if(i===4){walk(127);jump(210,true);jump(299,true);jump(410,true)}
 end();walk(80);long(270);door(272);mark('secret'+i);
 if(i===0){walk(139);jump(252,true);walk(342);jump(426)}
 if(i===1){walk(113);next(238,L);walk(362);jump(426)}
 if(i===2){walk(88);jump(174,true);frame(A);next(8,A);press(d);land();walk(350);jump(426)}
 if(i===3){walk(99);jump(164,true);jump(240,true);jump(320,true);jump(422,true)}
 if(i===4){walk(88);jump(171,true);jump(264,true);jump(352,true);jump(426,true)}
 speech();ok(get(8)&1<<i,'missing '+i);mark('bell'+i);
 if(i<3){
 end();long(414);
 if(i===2&&x()<210){walk(138);long(269)}
 end();walk(242);end();
 if(i===2){walk(114);jump(252,true);jump(389,true)}
 end();walk(83);jump(180,true);door(184);
 walk(170);frame(R|r);next(15,r);walk(288);jump(409,true);if(y()>94)jump(417,true);speech();
 ok(get(8)&1<<(i+5),'missing bonus '+(i+5));mark('bell'+(i+5));
 }
 info()
 }
 end();long(414);end();end();walk(188);jump(322,true);end();
 walk(79);jump(156,true);jump(258,true);jump(335,true);rest();end();chime();
 ok(get(8)==255,'count')
}
