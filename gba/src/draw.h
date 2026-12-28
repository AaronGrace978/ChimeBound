static void motes(){
 for(int i=0;i<14;i++){
 int x=(i*61+frame/7)%246-3,y=(i*73+159-(frame/3)%160)%160;
 fx(x,y,0,(frame+31*i)%113<8?STAR:DOT);
 }}
static void status(){
 for(int k=0;k<=10;k++){put(k,0,1,PAPER);put(k,1,1,PAPER);put(k,2,1,PAPER);}
 put(1,1,19,GOLD);
 for(int i=0;i<8;i++){
 put(2+i,1,p.hp>i?17:16,PAPER);put(2+i,2,p.energy>i?18:1,AQUA);
 }
 for(int i=24;i<30;i++){put(i,0,1,PAPER);put(i,1,1,PAPER);}
 put(25,1,19,GOLD);num(26,1,bits(save.bells),PAPER);text(27,1,"/8",GOLD);
 if(saveIcon>0&&saveIcon%16<11)put(11,1,23,AQUA);
 if(bossHP){
 caption(17,bossNames[zone],PAPER);
 for(int i=0;i<20;i++)put(5+i,18,i*bossMax<bossHP*20?17:16,ROSE);
 if(bossMute)caption(3,"SILENCED",ROSE);
 if(zone==3&&bossAge%180>=100&&bossAge%180<154&&!bossLock)caption(3,"SLAM NOW",GOLD);
 return;
 }
 if(hover==1)caption(18,room==8?"UP  RING GREAT CHIME":"UP  SAVE AND REST",AQUA);
 else if(hover==2)caption(18,"B  RING",GOLD);
 else if(hover>=10&&hover<30){
 const char*n=hover==22?"UP  OLDER BELL":hover==23?"UP  RETURN PASSAGE":hover==14?"UP  UPPER ROAD":hover==12?"UP  RETURN TO FORK":hover==17?"UP  ENTER":hover==21?"UP  NEXT REGION":"UP  SIDE PASSAGE";
 caption(18,n,GOLD);
 }else if(clueTime&&tip)caption(18,tip,GOLD);
 else if(hover>30){
 const char*const h[]={"","R  DASH THROUGH","A THEN A  ECHO JUMP","L  REFLECT","DOWN  SLAM CRYSTAL","FIND THE KING'S ROOM","B  RING, THEN RUN",""};
 if(gateKind!=FOG)caption(18,(save.powers&BIT(zone))||room>=9?h[gateKind]:"RETURN TO THE UPPER ROAD",AQUA);
 }else if(zone==0&&room==0){
 if(px()<130)caption(18,"D-PAD  MOVE    A  JUMP",PAPER);
 else if(px()<370)caption(18,"A  JUMP THE GAP",PAPER);
 else caption(18,"B  STRIKE    HOLD  CHARGE",PAPER);
 }else if(room==2&&!(save.powers&BIT(zone)))caption(18,"UP AT THE HIGH DOOR",AQUA);
 else if(room==6&&zone==3&&!opened)caption(18,timer?"GO!":"B  STRIKE THE CLOCK",GOLD);
 if(nativeFrame<95)caption(3,names[zone][room],GOLD);
 if(timer)for(int i=0;i<timer/12;i++)put(7+i,4,18,AQUA);
}
static void actor(){
 int x=px()-cam,y=py(),left=p.face<0;
 int id=(frame/10)%6;if(frame%205<4)id=74;
 if(ABS(p.vx)>15)id=6+p.run/2;
 if(!p.ground)id=p.vy<-15?19:p.vy<26?20:21;
 if(p.land&&p.ground)id=22;
 if(p.skid&&p.ground)id=23;
 if(p.guard)id=26;
 if(p.charge>16)id=24;
 if(p.attack){
 int k=MIN(10,(15-p.attack)*4/5);
 id=(p.down?63:30+(p.combo-1)*11)+k;
 if(k>=2&&k<9){
 int dir=p.combo==2?2:0,j=MIN(2,(k-2)/2);
 if(p.combo==2)j=2-j;
 if(p.down)fx(x-32,y-28,3,WAVE1);
 else if(p.combo==3)fx(x-32+p.face*25,y-50,3,WAVE0+64*j);
 else draw(x-32+p.face*8,y-49,3,ARC0+j*64,10,left|(dir&0));
 }}
 if(p.ring)id=25;
 if(p.dash)id=16+((p.dash>>1)&1);
 if(p.slam)id=29;
 if(p.hurt)id=27;
 if((saveIcon>54||bgSweep>115)&&shrineX&&ABS(px()-shrineX)<30)id=18;
 if(mode==STORY)id=0;
 if(!p.inv||p.inv%6<4)blitHero(x,y,p.face,id,p.hurt>5);
 if(p.dash){
 draw(x-(left?38:26)-p.face*14,y-51,3,64,GHOST,left);
 for(int i=0;i<5;i++)fx(x-p.face*(22+i*5),y-4-i*5,0,GLINT);
 }
 if(p.charge>=32&&!bossMute)for(int i=0;i<3;i++){
 fx(x-4+wave(frame*2+i*21)*2/3,y-23+wave(frame*2+i*21+16)*2/3,0,STAR);
 }
 if(p.guard)fx(x-32,y-51,3,BARRIER);
 if(echoAge)fx(echoX-32-cam,echoY-32,3,WAVE0+(echoAge>12?0:echoAge>6?64:128));
}
static void vesper(int x,int y){
 int k=frame/2;
 draw(x-16,y-16+wave(k)/9,2,VES,10,(frame/80)&1);
 for(int j=0;j<4;j++)fx(x-2+wave(k+16*j)/2,y+15-(k+8*j)%32,0,j==0?GLINT:DOT);
}
static void gate(){
 if(!gateKind||opened)return;
 int x=lockX-cam;
 if(gateKind==RETURN||gateKind==TIME){
 fx(switchX-8-cam,switchY-8,1,timer?MIST:LOCK);
 if(gateKind==RETURN)fx(x-4,113,0,ORB);
 }
 if(gateKind==FOG){
 for(int i=0;i<5;i++)draw(x-7+(i&1)*6,10+i*24,2,MUSH,10,0);
 if(frame%110<18)fx(x,98,0,STAR);
 }
 if(gateKind==TIME&&timer)for(int i=0;i<8;i++)fx(x+2,28+13*i,0,GLINT);
 if(gateKind==WALL)for(int j=0;j<3;j++)fx(x+(j&1)*7,58+27*j+wave(frame/2)/5,0,STAR);
}
static void bossDraw(){
 if(room!=7)return;
 if(!zone){
 for(int i=0;i<3;i++){
 int y=i==1?71:111;
 fx(plate[i]-8,y-8+wave(nativeFrame/2+i*19)/10,1,BELL);
 if(plateDone&BIT(i))fx(plate[i]-4,y-18,0,GLINT);
 }
 return;
 }
 if(!bossHP){fx(215,106,0,STAR);return;}
 int n=bossAge,a=n%180;
 if(zone==1){
 for(int i=0;i<3;i++){
 int x=58+i*62,y=84+wave(n/2+i*15)/3;
 for(int t=25;t<y-12;t+=8)fx(x-4,t,0,CHAIN);
 draw(x-16,y-16,2,SPR4,bossFlash>5?FLASH:SPR4_P,0);
 if((n+i*60)%180<20)fx(x-4,y+8,0,ORB);
 }}
 if(zone==2){
 draw(bossX-32,bossY-64,3,SPR5,bossFlash>5?FLASH:SPR5_P,(n/120)&1);
 if(n%65<18)fx(bossX-27,bossY-39,0,STAR);
 }
 if(zone==3){
 int y=92+(bossLock?6:0);
 fx(pendX-8,pendY-8,1,HOOK);
 int count=MAX(3,(158-pendX)/7);
 for(int i=1;i<count;i++)fx(154+(pendX-158)*i/count,y-4+(pendY-y)*i/count,0,CHAIN);
 draw(bossX-32,72+(bossLock?6:0),3,SPR6,bossFlash>5?FLASH:SPR6_P,0);
 if(a>88&&a<154)fx(pendX-5,pendY-19,0,STAR);
 }
 if(zone==4){
 draw(bossX-32,bossY-64+wave(n/2)/13,3,SPR7,bossFlash>5?FLASH:SPR7_P,px()>bossX);
 for(int i=0;i<6;i++)fx(bossX+wave(n/2+i*11),bossY-(n+i*10)%66,0,phase?GLINT:DOT);
 if(n%(phase?168:204)>83&&n%(phase?168:204)<105)fx(bossX-4,bossY-72,0,ORB);
 }}
static void field(){
 hideGeo=0;scroll=cam;para=wide==240?8:cam*16/(wide-240);
 if(cameraKick)scroll=LIMIT(cam+(cameraKick%2?1:-1)*(cameraKick/3),0,256);
 if(!(save.chimes&BIT(zone)))gray=zone==4?8:10;
 else if(bgSweep)gray=bgSweep/14;
 exposure=mode==TALK?0:fadeTime;
 if(mode==GAME)status();
 actor();bossDraw();
 for(int i=0;i<LEN(shots);i++){
 Shot*s=shots+i;if(s->age)fx((s->x>>4)-cam-4,(s->y>>4)-4,0,s->reflected?SOUL:ORB);
 }
 for(int i=0;i<nenemy;i++){
 Enemy*e=enemies+i;if(e->hp<=0)continue;
 int x=e->x-cam,y=e->y,kind=e->kind;
 int dy=kind==SPORE?wave(e->clock*2)/12:ABS(wave(e->clock*3))/15;
 draw(x-16,y-32-dy+(e->stun?4:0),2,SPR0+kind*16,e->flash>4?FLASH:1+kind,px()>e->x);
 if(e->stun)fx(x-4,y-32,0,STAR);
 if(kind==SENTRY&&!e->stun)fx(x+(px()>e->x?6:-14),y-19-dy,0,frame%62<8?GLINT:DOT);
 if(kind==PIPE){fx(x+4,y-25-(nativeFrame%16),0,DOT);
 if(e->clock%163<12)fx(x-4,y-16,0,ORB);
 }
 if(kind==MUTE){
 for(int v=1;v<=3;v++)fx(x+(px()>e->x?-1:1)*(v*5)-6,y-15-v*2+wave(e->clock-v*5)/9,1,MIST);
 }
 if(kind==SPORE){
 if(e->clock%117<14)fx(x-4,y-8,0,ORB);
 for(int i=0;i<3;i++)fx(x-4+wave(e->clock+i*19)/3,y-10+(e->clock+i*9)%25,0,DOT);
 }
 }
 if(shrineX){
 draw(shrineX-32-cam,shrineY-64,3,SPR8,SPR8_P,0);
 fx(shrineX-cam-4,shrineY-52,0,frame%60<30?STAR:GLINT);
 }
 if(powerX&&!(save.powers&BIT(zone))){
 fx(powerX-cam-8,64+wave(frame)/8,1,BELL);fx(powerX-cam-4,50,0,STAR);
 }
 if(spiritX)vesper(spiritX-cam,spiritY);
 if(little>=0&&!(save.bells&BIT(little))){
 fx(itemX-8-cam,itemY-8+wave(frame)/10,1,BELL);fx(itemX-4-cam,itemY-22,0,STAR);
 for(int i=0;i<4;i++)fx(itemX-cam+wave(frame+i*16)/2,itemY+wave(frame+16+i*16)/2,0,DOT);
 }
 for(int i=0;i<nlink;i++){
 Link*d=doors+i;
 fx(d->x-cam-4,d->y-(d->type==7?57:35)+wave(frame/2)/13,0,d->type>=9&&d->type!=11?STAR:GLINT);
 }
 for(int i=0;i<nplat;i++)if(ground[i].kind==GEAR)fx(ground[i].x-cam,ground[i].y,2,LIFT);
 for(int i=0;i<ntrap;i++){
 Trap*h=&traps[i];int x=h->x-cam,y=h->y;
 if(h->kind==1&&nativeFrame%162>75){
 int count=nativeFrame%162>104?5:1;
 for(int j=0;j<count;j++)fx(x-8+(wave(frame+j*16)>>4),y-j*10-12-(frame%5),1,MIST);
 }
 if(h->kind==2){fx(x-14,y-13-(frame%24),0,DOT);fx(x+8,y-13-((frame+10)%21),0,DOT);}
 if(h->kind==3){
 int d=wave(clockT/3),dy=y-8-ABS(d);
 fx(x+d*5/4-8,dy-8,1,BELL);for(int j=1;j<=10;j++)fx(x-4+d*j/8,dy*j/10-3,0,CHAIN);
 }}
 for(int i=0;i<LEN(dust);i++)if(dust[i].life)fx((dust[i].x>>4)-cam,(dust[i].y>>4),0,dust[i].id);
 gate();
 if(zone==3&&room!=7){
 for(int x=3+(room%4);x<wide/8-1;x+=13){
 int h=4+(x*5+room*3)%5;
 fx(x*8-12-cam,h*8-13,2,COG);
 fx(x*8-14-cam+wave(clockT/2)/4,h*8+wave(clockT/2+16)/4,0,GLINT);
 }}
 motes();
}
static void speech(const char*name,const char*line,int mark){
 panel(0,13,30,7,AQUA);
 text(2,14,name,GOLD);text(2,16,line,PAPER);
 if(mark&&frame%54<38)put(28,18,62,AQUA);
}
static void storyDraw(){
 const Card*c=card();para=MIN(16,since/14);
 exposure=MAX(0,13-since);
 if(sceneType==0&&sceneStep==5){
 for(int i=0;i<6;i++)fx(120+wave(frame/2+11*i),86+wave(frame/2+11*i+16)/2,0,DOT);
 }
 if(sceneType==0&&sceneStep==6){
  // A bell toll lifts the little keeper. Vesper gathers out of the answering motes.
  gray=MAX(6,15-since/6);para=8;
  for(int x=0;x<30;x++){put(x,12,x%7==0?130:128,TERR);if(x%4==1)put(x,11,144,TERR);}
  blitHero(75,96,1,since<12?28:since<23?75:since<38?76:since<72?18:(frame/10)%6,0);
  if(since<26)fx(59,41,3,WAVE0+64*(since/9));
  if(since>=40)vesper(170,61);
  for(int i=0;i<10;i++){
   int dist=MAX(0,57-since+i);
   fx(166+dist*wave(i*7+since)/32,58+dist*wave(i*7+since+16)/32,0,GLINT);
  }
  if(since<45){panel(0,13,30,7,AQUA);center(16,"...",PAPER);return;}
 }
 if(sceneType==CHORUS&&sceneStep==0){
 for(int j=0;j<8;j++)fx(113+wave(frame/3+j*8)*3,51+wave(frame/3+j*8+16),1,BELL);
 }
 if(c->bg==5){
 int x=100+MIN(102,(since+75*(sceneStep-3))/3);
 blitHero(x,105,1,6+(frame/3)%10,0);vesper(x-46,74);
 }
 motes();speech(c->who,c->line,1);
 if(!sceneStep&&sceneType==0)caption(0,"A  NEXT     START  SKIP",GOLD);
}
static void titleDraw(){
 para=0;exposure=MAX(0,14-since);
 if(mode==CONFIRM){panel(2,6,26,9,ROSE);center(8,"ERASE THIS JOURNEY?",PAPER);center(10,"GO BACK",choice?DIM:GOLD);center(12,"START OVER",choice?GOLD:DIM);put(6,10+choice*2,19,GOLD);}
 else{
 if(!hasSave){
 text(2,13,"PRESS START",frame%110<90?GOLD:PAPER);
 if(frame%110<90)put(1,13,42,GOLD);
 }else{
 text(3,12,"CONTINUE",choice?DIM:GOLD);text(3,14,"NEW GAME",choice?GOLD:DIM);put(1,12+choice*2,19,GOLD);
 }
 motes();
 }}
static void travelMenu(){
 panel(1,2,28,16,AQUA);center(4,"BELL TRAVEL",GOLD);
 for(int i=0;i<5;i++){
 int open=save.shrines&BIT(i);
 text(6,6+2*i,open?regions[i]:"???",i==choice?GOLD:open?PAPER:DIM);
 if(i==choice)put(4,6+2*i,19,GOLD);
 }center(16,"A TRAVEL    B BACK",AQUA);
}
static void menuDraw(){
 panel(0,0,30,20,AQUA);
 if(mode==TRAVEL){travelMenu();return;}
 if(mode==CHOICE){
 center(2,"THE FINAL CHIME",GOLD);
 if(save.bells==255)text(2,5,"EIGHT BELLS CAN CARRY\nTHE NOTE TOGETHER.",PAPER);
 else text(2,5,"A LONE RINGER WILL BE\nUNMADE. YOU MAY RETURN\nFOR THE MISSING BELLS.",PAPER);
 center(10,save.bells==255?"RING TOGETHER":"RING ALONE",choice?DIM:GOLD);
 center(12,"RETURN TO THE CITY",choice?GOLD:DIM);put(3,10+choice*2,19,GOLD);
 center(17,"A CHOOSE    B WAIT",AQUA);return;
 }
 const char*const tabs[]={"MAP","JOURNAL","ITEMS","VESPER"};
 text(2,1,"MAP  JOURNAL  ITEMS  VESPER",DIM);
 int positions[]={2,7,16,23};
 text(positions[mode-MAP],1,tabs[mode-MAP],GOLD);
 if(mode==MAP){
 center(3,regions[zone],AQUA);
 int X[]={3,6,10,14,10,14,18,22,26,6,18};
 int Y[]={9,9,9,9,6,6,9,9,9,12,12};
 for(int i=4;i<26;i++)put(i,9,168,DIM);
 for(int j=7;j<9;j++)put(10,j,169,DIM);
 for(int i=11;i<14;i++)put(i,6,168,DIM);
 for(int i=10;i<12;i++){put(6,i,169,DIM);if(zone<3)put(18,i,169,DIM);}
 for(int i=0;i<(zone<3?11:10);i++){
 int seen=save.seen[zone]&BIT(i);
 put(X[i],Y[i],room==i?22:seen?23:21,AQUA);
 if(room==i)put(X[i],Y[i]-1,19,GOLD);
 if(i>=9&&seen&&(save.bells&BIT(i==9?zone:zone+5)))put(X[i]+1,12,42,GOLD);
 }
 if(zone>0&&(save.powers&BIT(zone))){
 put(14,5,20,AQUA);text(16,5,"OLD BELL",DIM);
 }
 if(zone<4&&(save.powers&BIT(zone+1))&&(save.seen[zone]&BIT(9))){
 put(8,12,20,AQUA);text(9,12,"RETURN",DIM);
 }
 center(14,names[zone][room],GOLD);
 center(16,bossHP?"TRAVEL LOCKED IN BATTLE":"A  TRAVEL TO A SHRINE",PAPER);
 }else if(mode==JOURNAL){
 center(3,"LITTLE BELLS",GOLD);put(24,3,19,GOLD);num(25,3,bits(save.bells),PAPER);text(26,3,"/8",PAPER);
 for(int i=0;i<8;i++){
 int found=save.bells&BIT(i);if(i==choice)put(2,5+i,62,AQUA);
 put(4,5+i,19,found?GOLD:DIM);text(6,5+i,found?BellNames[i]:"-  -  -",i==choice?GOLD:found?PAPER:DIM);
 }
 if(save.bells&BIT(choice))text(2,14,memories[choice],PAPER);
 else{center(14,regions[choice%5],AQUA);center(16,choice<5?"ABOVE THE SECOND STREET":"NEAR THE BOSS DOOR",PAPER);}
 }else if(mode==ITEMS){
 center(3,"THE CRACKED BELL",GOLD);
 for(int i=0;i<5;i++){
 put(3,5+i,save.powers&BIT(i)?22:21,GOLD);text(5,5+i,powerNames[i],save.powers&BIT(i)?PAPER:DIM);
 }
 text(3,11,"A JUMP   B STRIKE\nHOLD B   CHARGED RING\nR DASH   L SHIELD\nDOWN     SLAM IN AIR\nDOWN+A   DROP THROUGH\nUP       USE DOOR / SAVE",AQUA);
 }else{
 vesper(119,53);center(10,"VESPER",GOLD);text(2,12,goal(),PAPER);
 center(16,"UP AT SHRINES TO SAVE",AQUA);
 }
 center(18,"< > TABS   START RESUME",DIM);
}
static void display(){
 startDraw();
 if(mode==TITLE||mode==CONFIRM)titleDraw();
 else if(mode==STORY)storyDraw();
 else if(mode==CREDITS){
 motes();panel(2,5,26,10,GOLD);center(7,"CHIMEBOUND",GOLD);center(9,sceneType==CHORUS?"A CHORUS":"THE LAST TOLLER",PAPER);
 center(11,"THANK YOU FOR PLAYING",AQUA);center(13,"A  TITLE SCREEN",GOLD);
 }else if(mode==GAME||mode==TALK||mode==FAINT){
 field();
 if(mode==TALK){
 if(afterText==1){
 int k=since%46;
 if(k<23)fx(shrineX-cam-32,shrineY-55,3,WAVE0+64*(k/8));
 for(int i=0;i<12;i++)fx(shrineX-cam+(wave(since+i*5)*2),shrineY-((since+i*9)%80),0,i%2?GLINT:STAR);
 }
 panel(0,0,30,7,AQUA);
 text(2,1,voice,GOLD);text(2,3,words[lineNo],PAPER);
 if(frame%54<38)put(28,5,62,AQUA);
 }
 if(mode==FAINT){panel(2,6,26,8,ROSE);center(8,"A FADING ECHO",GOLD);center(10,"A  RETRY ROOM",PAPER);center(12,"B  LAST SHRINE",PAPER);}
 }else menuDraw();
 preparePalette(zone);
}
