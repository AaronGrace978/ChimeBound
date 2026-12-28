static int px(void){return p.x>>4;}
static int py(void){return p.y>>4;}
static void sparks(int x,int y,int amount,int color){
 for(int i=0;i<amount;i++){
 Particle*d=&dust[resID++%LEN(dust)];
 d->x=x*16;d->y=y*16;d->vx=randomN()%85-42;d->vy=-randomN()%62;d->life=10+randomN()%17;d->id=color;
 }}
static void ringAt(int x,int y){
 echoX=x;echoY=y;echoAge=19;sparks(x,y,9,DOT);
}
static void shoot(int x,int y,int dx,int dy){
 for(int i=0;i<LEN(shots);i++)if(!shots[i].age){
 Shot*s=shots+i;s->x=x*16;s->y=y*16;s->vx=dx;s->vy=dy;s->age=195;s->reflected=0;return;
 }}
static void hurt(int dir){
 if(p.inv||p.dash||mode!=GAME)return;
 p.hp--;p.inv=84;p.vx=dir*30;p.vy=-34;
 p.hurt=9;p.charge=p.attack=p.slam=p.ring=0;
 sparks(px(),py()-18,7,ORB);playSfx(4);cameraKick=6;
 if(!p.hp)navigate(FAINT);
}
static int striking(int x,int y,int w){
 int dx=x-px(),dy=y-py()+19;
 if(p.ring>0&&ABS(dx)<76+w&&ABS(dy)<64)return 1;
 if(p.attack<3||p.attack>12)return 0;
 if(p.down)return dy>=0&&dy<42+w&&ABS(dx)<19+w;
 return ABS(dy)<23+w&&dx*p.face>=-9-w&&dx*p.face<=35+w;
}
static int strain(int x,int y){
 return ABS(px()-x)<43&&ABS(py()-18-y)<36;
}
static void knock(int x,int y){
 sparks(x,y,7,STAR);playSfx(7);freeze=p.combo==3?4:2;cameraKick=p.combo==3?5:2;
 if(p.down&&p.attack){p.vy=-58;p.air=1;p.down=0;}
}
static void wounded(Enemy*e,int power){
 e->last=damageID;e->flash=8;
 e->hp-=power;knock(e->x,e->y-12);
 if(e->hp<=0){
 sparks(e->x,e->y-10,8,GLINT);
 p.energy=MIN(8,p.energy+2);
 if((randomN()&3)==0&&p.hp<8)p.hp++;
 }}
static void broken(int damage){
 if(!bossHP||bossFlash)return;
 bossFlash=9;bossHP=MAX(0,bossHP-damage);bossLast=damageID;
 knock(bossX,bossY-26);
 if(zone==4&&bossHP<=16&&!phase&&bossHP){
 phase=1;bossMute=165;bossAge=0;clear(shots,sizeof shots);
 say("THE HOLLOW KING","YOU WILL KNOW THE MERCY\nOF ONE QUIET HOUR.","YOUR BELL HAS GONE STILL.\nDODGE UNTIL IT RETURNS.\nL CAN REFLECT HIS VOICE.",0);
 }
 if(!bossHP){
 save.boss|=BIT(zone);commit();clear(shots,sizeof shots);
 freeze=8;cameraKick=14;sparks(bossX,bossY-24,24,STAR);ringAt(bossX,bossY-24);
 playSfx(2);p.hp=p.energy=8;
 hint("SEAL BROKEN   GO RIGHT",150);
 }
}
static void bossLogic(int impact){
 if(!bossHP)return;
 if(bossFlash)bossFlash--;
 if(bossMute)bossMute--;
 if(bossLock)bossLock--;
 int n=++bossAge,a=n%180;
 if(zone==1){
 for(int i=0;i<3;i++){
 int x=58+i*62,y=84+wave(n/2+i*15)/3;
 if((n+i*60)%180==20){shoot(x,y,px()>x?17:-17,6);shoot(x,y,0,18);playSfx(0);}
 if(bossLast!=damageID&&striking(x,y,14)){
 bossX=x;bossY=y+20;broken(p.ring?4:2);
 }
 if(bossHP&&ABS(px()-x)<18&&ABS(py()-18-y)<18)hurt(px()>x?1:-1);
 }
 }else if(zone==2){
 bossX=176+(wave(n/4)>>1);bossY=110+(wave(n/2)>>2);
 if(n%65==18){shoot(bossX-18,bossY-32,-19,5);shoot(bossX-8,bossY-25,-13,9);}
 if(a==60||a==89)shoot(bossX-25,125,-13,0);
 if(bossLast!=damageID&&striking(bossX,bossY-39,11)&&py()<119)broken(p.ring?5:3);
 if(ABS(px()-bossX)<24&&ABS(py()-18-bossY+28)<31)hurt(px()>bossX?1:-1);
 }else if(zone==3){
 bossX=183;bossY=136;
 int sweep=a<100?a:100;
 pendX=151-(wave(sweep*16/100)*104/32);
 pendY=119+wave(sweep*32/100)*15/32-a/10;
 if(a==100){playSfx(4);cameraKick=4;}
 if(a>=100&&a<=153&&impact){bossLock=65;broken(4);}
 if(a>=154){pendX=47+(a-154)*104/26;pendY=104+(a-154)*15/26;}
 if(!bossLock){
 if(ABS(px()-pendX)<15&&ABS(py()-18-pendY)<21&&a<100)hurt(-1);
 if(a==63)shoot(153,121,-24,0);
 }else if(bossLast!=damageID&&striking(bossX,102,16))broken(2);
 if(ABS(px()-bossX)<23)hurt(-1);
 }else if(zone==4){
 int cycle=phase?168:204;int q=n%cycle;
 int side=((n/cycle)&1)?-1:1;
 int t=LIMIT(q-104,0,42);
 bossX=(side>0?188:52)-side*(t*136/42);
 bossY=136-(wave(t*32/42)*76>>5);
 if(q==30||q==68||(phase&&q==12)){
 shoot(bossX,117,-side*26,0);shoot(bossX,83,-side*23,0);playSfx(0);}
 if(q==146){shoot(bossX,127,side*32,0);cameraKick=5;}
 if(!bossMute&&bossLast!=damageID&&striking(bossX,bossY-28,16))broken(p.ring?4:p.combo==3?3:2);
 if(ABS(px()-bossX)<23&&ABS(py()-bossY+12)<38)hurt(px()>bossX?1:-1);
 }}
static void encounters(int impact){
 if(room==7)bossLogic(impact);
 if(mode!=GAME)return;
 if(room==7&&zone==0&&plateDone!=7){
 for(int i=0;i<3;i++){
 int y=i==1?71:111;
 if(!(plateDone&BIT(i))&&striking(plate[i],y,4)){
 plateDone|=BIT(i);playSfx(6);sparks(plate[i],y,12,STAR);
 if(plateDone==7){save.boss|=1;commit();hint("THE CHIME ANSWERS  >",120);}
 }}
 }
 if(gateKind==RETURN&&!opened&&nativeFrame%94==20)shoot(lockX-3,117,-19,0);
 if(gateKind==TIME&&!opened){
 if(!timer&&striking(switchX,switchY,6)){timer=195;paint();hint("RUN BEFORE TIME RETURNS",100);playSfx(6);}
 if(timer&&--timer==0){if(px()>lockX)unlockGate();else {paint();hint("RING THE CLOCK AGAIN",64);}}
 }
 for(int i=0;i<nenemy;i++){
 Enemy*e=enemies+i;if(e->hp<=0)continue;
 if(e->stun)e->stun--;else e->clock++;
 if(e->flash)e->flash--;
 int kind=e->kind,c=e->clock;
 if(!e->stun){
 e->x=e->base+wave(c/3)*((kind==PIPE)?4:18)/32;
 if(kind==SPORE){
 e->y=e->floor+wave(c/2)/3;
 if(c%117==14&&ABS(e->x-px())<180){
 int d=px()-e->x;
 shoot(e->x,e->y-12,d>0?15:-15,LIMIT((py()-e->y-6)*15/MAX(24,ABS(d)),-17,17));
 }}
 if(kind==PIPE&&c%163==12)shoot(e->x,e->y-10,px()>e->x?17:-17,0);
 }
 int dx=px()-e->x,dy=py()-e->y;
 if(impact&&ABS(dx)<83){e->stun=144;wounded(e,2);}
 if(e->hp<=0)continue;
 if(p.dash&&ABS(dx)<22&&ABS(dy)<22&&kind<=PIPE){wounded(e,4);continue;}
 if(e->last!=damageID&&striking(e->x,e->y-12,7)){
 if(kind==SENTRY&&!e->stun){hint("SLAM TO STUN",58);e->last=damageID;}
 else wounded(e,p.ring?5:p.combo==3?3:2);
 }
 if(e->hp>0&&!e->stun&&ABS(dx)<16&&ABS(dy-5)<21){
 if(kind==SPORE){e->hp=0;sparks(e->x,e->y,9,SMOKE);}
 hurt(dx<0?-1:1);
 }}
 for(int i=0;i<LEN(shots);i++){
 Shot*s=shots+i;if(!s->age)continue;
 s->x+=s->vx;s->y+=s->vy;s->age--;
 int x=s->x>>4,y=s->y>>4;
 if(x<1||x>wide||y>156||y<0){s->age=0;continue;}
 if(s->reflected){
 if(gateKind==RETURN&&ABS(x-lockX)<14&&!opened){unlockGate();s->age=0;continue;}
 for(int j=0;j<nenemy;j++)if(enemies[j].hp>0&&ABS(enemies[j].x-x)<14&&ABS(enemies[j].y-y-12)<17){wounded(enemies+j,3);s->age=0;break;}
 if(bossHP&&ABS(x-bossX)<27&&ABS(y-bossY+33)<41&&zone!=3){broken(3);s->age=0;}
 }else if(ABS(x-px())<(p.guard?25:11)&&ABS(y-py()+18)<(p.guard?26:18)){
 if(p.guard){
 s->reflected=1;s->vx=x<px()?-35:35;s->vy=-s->vy;
 if(zone==2&&bossHP)s->vy=(bossY-34-y)*35/MAX(32,ABS(x-bossX));
 playSfx(3);sparks(x,y,6,GLINT);p.energy=MIN(8,p.energy+1);
 }else{hurt(s->vx<0?-1:1);s->age=0;}
 }}
 for(int i=0;i<ntrap;i++){
 Trap*h=&traps[i];int x=h->x,y=h->y;
 if(h->kind==1&&nativeFrame%162>104&&ABS(px()-x)<10&&py()>y-51)hurt(px()>x?1:-1);
 if(h->kind==2&&ABS(px()-x)<17&&py()>=y-5)hurt(-1);
 if(h->kind==3&&ABS(px()-x-wave(clockT/3)*5/4)<13&&ABS(py()-14-(y-8-ABS(wave(clockT/3))))<20)hurt(-1);
 }}
static void checkpoint(){
 save.region=zone;save.checkpoint=room;save.shrines|=BIT(zone);
 p.hp=p.energy=8;commit();ringAt(shrineX,shrineY-24);playSfx(2);
}
static void greatChime(){
 checkpoint();
 if(zone==4){navigate(CHOICE);return;}
 if(!(save.chimes&BIT(zone))){
 save.chimes|=BIT(zone);commit();bgSweep=150;
 say("VESPER",revelations[zone],replies[zone],0);afterText=1;
 }else hint("CHIME RESTORED  >",100);
}
static void interact(){
 hover=0;
 for(int i=0;i<nlink;i++){
 Link*d=doors+i;
 if(ABS(px()-d->x)>18||ABS(py()-d->y)>18)continue;
 hover=d->type+10;
 if(hit&UP){
 if(d->type==12){
 if(save.powers&BIT(zone))loadRoom(zone-1,9,48);
 else hint("RING THE GOLD BELL FIRST",90);
 }else if(d->type==13)loadRoom(zone+1,5,48);
 else if(d->type==11){if(save.chimes&BIT(zone))loadRoom(zone+1,0,20);else hint("RING THE GREAT CHIME",90);}
 else loadRoom(zone,d->type,d->type==2?218:20);
 return;
 }}
 if(shrineX&&ABS(px()-shrineX)<28&&py()>94){
 hover=1;
 if(hit&UP){
 if(room==8){greatChime();return;}
 checkpoint();hint("SAVED   FULL RESONANCE",120);return;
 }}
 if(powerX&&!(save.powers&BIT(zone))&&strain(powerX,73)){
 hover=2;
 if(hit&B||hit&UP){
 save.powers|=BIT(zone);p.energy=8;
 ringAt(powerX,71);commit();playSfx(6);
 say(powerNames[zone],skills[zone],zone?"RIGHT RETURNS TO THE FORK.\nHIGH ON THE LEFT, A DOOR\nLEADS TO AN OLDER BELL.":"THE BRASS DOOR ON YOUR\nRIGHT LEADS BACK TO THE\nFORK. TRY YOUR NEW GIFT.",0);afterText=2;return;
 }}
 if(little>=0&&!(save.bells&BIT(little))&&strain(itemX,itemY)&&ABS(px()-itemX)<20&&ABS(py()-itemY-17)<20){
 save.bells|=BIT(little);commit();playSfx(2);ringAt(itemX,itemY);
 say(BellNames[little],memories[little],0,0);return;
 }
 if(room==0&&zone==0&&px()>128&&!save.first){
 save.first=1;commit();
 say("VESPER","THE CHIMES KEPT OUR\nMEMORIES SAFE. WHEN THE\nLAST ONE WENT UNRUNG...","...THE SILENCE CAME. I\nREMEMBER EVERY NAME. ONLY\nMINE SLIPPED AWAY.","GO RIGHT. ABOVE MARKET\nSQUARE IS MY OLD SCHOOL.\nYOUR FIRST LESSON AWAITS.");
 return;
 }
 if(room==2&&!(save.powers&BIT(zone))&&px()>86&&!(save.shortcuts&BIT(zone))){
 save.shortcuts|=BIT(zone);
 static const char*const advice[]={
 "THE SCHOOL IS ABOVE US.\nJUMP ONTO THE BALCONY.\nPRESS UP AT THE DOOR.",
 "THE BOILER IS ABOVE US.\nTHE OLD KEEPERS LEARNED\nTO JUMP ON STEAM THERE.",
 "CLIMB TO THE NURSERY.\nA SPORE CAN BE SENT BACK\nIF YOU KNOW HOW TO LISTEN.",
 "THE CLOCK IS STOPPED.\nABOVE US IS THE WEIGHT\nTHAT CAN START IT AGAIN.",
 "LOOK ABOVE THE GATE.\nHE LEFT SOMETHING IN\nHIS OLD ROOM."};
 say("VESPER",advice[zone],0,0);return;
 }
 if(p.ground&&(buttons&DOWN)&&(ground[p.ground-1].kind==THIN)&&(hit&A)){p.drop=10;p.vy=28;p.ground=0;}
 if(hover==0&&gateKind&&!opened&&ABS(px()-lockX)<94)hover=gateKind+30;
}
static void playTick(){
 if(freeze){freeze--;return;}
 nativeFrame++;if(!timer)clockT++;
 if(clueTime)clueTime--;if(fadeTime)fadeTime--;
 if(cameraKick)cameraKick--;if(echoAge)echoAge--;if(saveIcon)saveIcon--;if(bgSweep)bgSweep--;
 if(nativeFrame%60==0)save.seconds++;
 for(int i=0;i<LEN(dust);i++)if(dust[i].life){
 Particle*d=&dust[i];d->x+=d->vx;d->y+=d->vy;d->vy+=3;d->life--;}
 interact();if(mode!=GAME||nativeFrame==0)return;
 #define DEC(field) if(p.field>0)p.field--
 DEC(inv);DEC(land);DEC(hurt);DEC(chain);DEC(attack);DEC(dash);DEC(cool);DEC(drop);DEC(buffer);DEC(action);DEC(ring);DEC(skid);
 int dir=!!(buttons&RIGHT)-!!(buttons&LEFT);
 if(dir&&!p.dash&&!p.hurt){if(dir!=p.face&&p.ground)p.skid=4;p.face=dir;}
 p.guard=(buttons&L)&&(save.powers&SHIELD)&&!p.dash&&!p.hurt;
 if((hit&A)&&!p.drop)p.buffer=6;
 if(p.ground)p.coyote=5;else if(p.coyote)p.coyote--;
 if(p.buffer&&(p.coyote||((save.powers&ECHO)&&p.air))&&!p.hurt){
 if(!p.coyote){p.air=0;ringAt(px(),py());playSfx(6);}
 else playSfx(0);
 p.buffer=p.coyote=p.ground=p.slam=p.dash=0;p.vy=-64;
 }
 if(!(buttons&A)&&p.vy<-35)p.vy+=4;
 if((hit&R)&&!p.cool&&!p.hurt){
 if(save.powers&DASH){
 p.dash=11;p.cool=32;p.slam=0;p.vy=0;playSfx(7);sparks(px(),py()-6,4,GLINT);
 }else hint("SEEK THE RED LOOM",62);
 }
 if((hit&DOWN)&&!(buttons&B)&&!p.ground&&(save.powers&SLAM)&&!p.drop){p.slam=1;p.vy=110;p.dash=0;playSfx(7);}
 if((hit&B)&&!bossMute)p.action=6;
 if(!p.attack&&p.action&&!p.hurt){
 p.combo=p.chain?p.combo%3+1:1;p.attack=15;p.chain=38;p.action=0;p.down=(buttons&DOWN)&&!p.ground;damageID++;playSfx(1);
 }
 if((buttons&B)&&!bossMute){if(p.charge<80)p.charge++;if(p.charge==32)playSfx(3);}
 else{
 if(p.charge>=32&&!bossMute){
 if(p.energy>=2){p.ring=15;p.energy-=2;damageID++;ringAt(px(),py()-18);playSfx(2);cameraKick=3;}
 else hint("RECHARGE AT A SHRINE",65);
 }p.charge=0;
 }
 if(!p.hurt)p.vx=p.dash?p.face*83:dir*(p.guard?16:30);
 if(zone==4&&!p.ground&&!p.dash&&room!=7&&room!=8)p.vx+=wave(nativeFrame/5)/5;
 int lastX=px(),lastY=py();p.x+=p.vx;
 if(gateKind&&!opened&&!timer){
 if(gateKind==CROWN&&(save.powers&16))unlockGate();
 if(gateKind==HIGH&&(save.powers&ECHO)&&py()<=48&&px()>=lockX-7)unlockGate();
 if((gateKind==WALL||gateKind==FOG)&&p.dash&&ABS(px()-lockX-8)<20)unlockGate();
 if(!opened&&px()>lockX-7&&px()<lockX+23)p.x=(lastX<=lockX?lockX-7:lockX+23)*16;
 }
 if(px()<5){p.x=80;if(dir<0){changeRoom(-1);if(!nativeFrame||mode!=GAME)return;}}
 if(px()>wide-5){p.x=(wide-5)*16;if(dir>0){changeRoom(1);if(!nativeFrame||mode!=GAME)return;}}
 if(!p.dash){p.vy=MIN(112,p.vy+2);p.y+=p.vy;}
 if(py()<29){p.y=29*16;p.vy=0;}
 int was=p.ground;p.ground=0;int impact=0;
 for(int i=0;i<nplat;i++){
 Platform*b=ground+i;
 if(b->kind==GEAR){b->y=b->from+wave(clockT/3+i*18)/2;if(was==i+1&&p.vy>=0){p.y=b->y*16;lastY=b->y;}}
 if(!b->w||px()<b->x-4||px()>=b->x+b->w+4||lastY>b->y||py()<b->y||p.vy<0||(p.drop&&b->kind==THIN))continue;
 if(b->kind==CAP&&!p.slam){p.vy=-81;p.air=1;p.y=(b->y-2)*16;ringAt(px(),py());playSfx(6);break;}
 if(b->kind==ICE&&p.slam){b->w=0;unlockGate();sparks(px(),py(),14,GLINT);continue;}
 if(p.slam){impact=1;damageID++;p.ring=10;cameraKick=8;ringAt(px(),py());playSfx(4);}
 if(!was&&p.vy>27){p.land=p.slam?7:4;sparks(px(),py()-2,3,DOT);}
 p.y=b->y*16;p.vy=0;p.ground=i+1;p.air=1;p.slam=0;break;
 }
 if(p.ground&&ABS(p.vx)>16)p.run=(p.run+1)%20;else p.run=0;
 if(py()>186){p.inv=p.dash=0;hurt(0);p.x=32*16;p.y=136*16;p.vx=p.vy=p.slam=p.hurt=0;cam=0;}
 encounters(impact);if(mode!=GAME)return;
 int target=LIMIT(px()-108,0,wide-240);
 cam+=(target-cam)/4;
 if(ABS(target-cam)<4)cam=target;
 if(hit&START){navigate(MAP);playSfx(1);}else if(hit&SELECT)navigate(JOURNAL);
 #undef DEC
}
