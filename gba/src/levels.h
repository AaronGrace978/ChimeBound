// The map is made of two-way streets, side chapels and revisitable bell chambers.
// 0--1--2--3--6--7--8  (main road)
//    9  4--5 10        (the upper path returns to 2)
enum {WALL=1,HIGH,RETURN,FLOOR,CROWN,TIME,FOG};
static void block(int x,int y,int w,int kind){
 Platform *a=ground+nplat++;a->x=x;a->from=a->y=y;a->w=w;a->kind=kind;
}
static void slab(int x,int y,int w){block(x,y,w,ROCK);}
static void ledge(int x,int y,int w){block(x,y,w,THIN);}
static void linkTo(int x,int y,int dest){
 Link*l=doors+nlink++;l->x=x;l->y=y;l->type=dest;
}
static void enemy(int x,int y,int kind){
 Enemy*e=enemies+nenemy++;e->x=e->base=x;e->y=e->floor=y;e->kind=kind;e->hp=kind==SENTRY?4:kind==PIPE?3:2;
 e->clock=nenemy*19;e->last=-1;
}
static void trap(int x,int y,int kind){
 Trap*h=traps+ntrap++;h->x=x;h->y=y;h->kind=kind;
}
static void barrier(int x,int how){
 lockX=x;gateKind=how;gateY=how==HIGH?48:0;opened=(save.answers[zone]&BIT(room))!=0;
 if(how==TIME||how==RETURN){switchX=x-64;switchY=108;}
}
static void flat(){slab(0,136,wide);}
static void wallArt(int x,int y,int v){
 if(x>=0&&x<64&&y>=0&&y<20)terrain[(x&31)+(x>>5)*1024+y*32]=(TERR<<12)|v;
}
static void doorway(int x,int y,int big){
 int base=y/8,h=big?8:5,c=x/8;
 for(int i=-2;i<=1;i++){
 for(int j=base-h;j<base;j++){
 int id=i==-2?155:i==1?155|FLIP:156;
 if(j==base-h)id=i==-2?153:i==1?153|FLIP:154;
 if(j==base-h+1&&i>-2&&i<1)id=big?167:156;
 wallArt(c+i,j,id);
 }}
 wallArt(c-1,base-h-1,165);wallArt(c,base-h-1,165|FLIP);
 if(big)for(int z=-3;z<3;z+=5){
 for(int j=base-h+1;j<base;j++)wallArt(c+z,j,141);
 wallArt(c+z,base-h,152);
 }}
static void paint(){
 clear(terrain,sizeof terrain);
 if(room!=7){
  // Scenery is tiled behind the collision geometry, leaving the landing edge bright.
  for(int x=3+(room%4);x<wide/8-1;x+=13){
   int h=4+(x*5+room*3)%5;
   if(zone==0||zone==2){
    for(int j=0;j<h;j++)wallArt(x,j,zone==2?184:186);
    wallArt(x,h,zone==2?185:183);
    if(zone==2){
     for(int j=0;j<h-3;j++)wallArt(x+2,j,184|FLIP);
     wallArt(x+2,h-3,185);
    }
   }
   if(zone==1){
    for(int j=0;j<h;j++)wallArt(x,j,141);
    wallArt(x,h,178|DOWNFLIP);
    for(int j=x+1;j<x+6;j++)wallArt(j,h,179|DOWNFLIP);
    wallArt(x+6,h,178|DOWNFLIP|FLIP);
    for(int j=0;j<h;j++)wallArt(x+6,j,141);
   }
   if(zone==3){
    for(int j=0;j<h;j++)wallArt(x,j,186);
    wallArt(x,h,189);
   }
   if(zone==4){
    for(int j=0;j<h-2;j++)wallArt(x,j,181);
    wallArt(x,h-2,182);
   }
  }
  if(zone==0&&room==2){
   for(int j=4;j<37;j++){
    int h=4+ABS(wave(j*3))/10;
    wallArt(j,h,187);
    if(j%4==0)wallArt(j,h+1,183);
   }
  }
 }
 for(int i=0;i<nplat;i++){
 Platform b=ground[i];
 if(b.kind==GEAR||b.w==0)continue;
 int x=b.x/8,y=b.y/8,w=b.w/8;
 for(int j=0;j<w;j++){
 int col=j+x,seed=(col*19+zone*5+room*3)%17;
 if(b.kind==CAP){wallArt(col,y,161);continue;}
 if(b.kind==ICE){wallArt(col,y,160);continue;}
 if(b.kind==ROCK&&seed<6)wallArt(col,y-1,144+(seed+zone)%4);
 if(b.kind==ROCK&&seed==10&&j+4<w){
 wallArt(col,y-1,152);wallArt(col+3,y-1,152);
 for(int u=1;u<=2;u++)wallArt(col+u,y-1,175);
 }
 wallArt(col,y,(j==0||j==w-1||j%6==2)?130:(j&1)?128:129);
 if(b.kind==THIN){
 if(j==1||j==w-2)wallArt(col,y+1,148);continue;
 }
 for(int k=y+1;k<20;k++){
 int v=137+((col&1)+(k&1)*2);
 if(!j||j==w-1)v=136|(j?FLIP:0);
 else if(col%8==3&&zone!=2)v=141;
 wallArt(col,k,v);
 }
 }}
 for(int i=0;i<nlink;i++)doorway(doors[i].x,doors[i].y,doors[i].type==7);
 for(int i=0;i<ntrap;i++){
 Trap*b=traps+i;int x=b->x/8,y=b->y/8;
 if(b->kind==1){wallArt(x-1,y-1,164);wallArt(x,y-1,164);}
 if(b->kind==2)for(int a=-2;a<3;a++){wallArt(x+a,y-1,162);wallArt(x+a,y,163);}
 }
 if(zone==2&&room==10){
 for(int i=0;i<5;i++){wallArt(26,10+i,184);wallArt(27,10+i,184|FLIP);}
 }
 if(gateKind&&!opened&&!timer){
 int x=lockX/8;
 for(int k=gateY/8;k<17;k++){
 int a=gateKind==WALL||gateKind==FOG?(k%2?159:158):151;
 wallArt(x,k,a);wallArt(x+1,k,a|FLIP);
 }}
 if(wide>240&&room!=8&&room!=5&&room!=6&&room!=9&&room!=10&&room!=4)wallArt(wide/8-2,14,62);
 geoChanged=1;
}
static void stageBoss(){
 bossAge=0;bossLast=-1;bossFlash=bossMute=phase=bossLock=0;bossX=183;bossY=136;
 static const u8 health[]={0,18,20,18,32};
 bossMax=bossHP=(room==7&&!(save.boss&BIT(zone)))?health[zone]:0;
}
static void layout(){
 nplat=nenemy=nlink=ntrap=0;gateKind=opened=lockX=timer=plateDone=0;
 shrineX=powerX=spiritX=switchX=itemX=0;shrineY=136;little=-1;
 clear(enemies,sizeof enemies);clear(shots,sizeof shots);clear(dust,sizeof dust);
 wide=480;spiritY=96;
 switch(room){
 case 0:
  shrineX=80;
  if(zone==0){
   spiritX=125;spiritY=88;
   slab(0,136,216);slab(248,120,96);slab(368,136,112);
   ledge(152,96,56);enemy(418,136,MUTE);
  }else{
   if(zone==1){slab(0,136,160);slab(208,112,72);slab(328,136,152);trap(368,136,1);enemy(242,112,PIPE);}
   if(zone==2){slab(0,136,192);block(216,128,40,CAP);slab(304,80,64);slab(400,136,80);enemy(331,65,SPORE);}
   if(zone==3){slab(0,136,160);block(200,112,32,GEAR);slab(288,104,72);slab(400,136,80);trap(302,104,3);}
   if(zone==4){slab(0,136,144);ledge(192,96,48);ledge(280,64,48);slab(376,136,104);enemy(300,56,SPORE);}
  }
  break;
 case 1:
  slab(0,136,112);slab(392,136,88);linkTo(272,64,9);
  if(zone==0){slab(144,112,80);slab(264,136,96);enemy(186,112,MUTE);enemy(302,136,MUTE);ledge(204,88,40);}
  if(zone==1){slab(160,136,56);trap(187,136,1);slab(272,120,64);enemy(295,120,PIPE);ledge(184,96,48);}
  if(zone==2){block(144,120,40,CAP);slab(224,136,104);trap(288,136,2);enemy(338,86,SPORE);}
  if(zone==3){block(160,120,32,GEAR);block(240,96,32,GEAR);block(320,104,32,GEAR);trap(207,128,3);trap(380,132,3);}
  if(zone==4){ledge(160,88,48);slab(272,128,40);ledge(320,96,32);enemy(171,80,SPORE);enemy(432,136,SENTRY);}
  ledge(248,64,48);break;
 case 2:
  wide=336;flat();linkTo(160,96,4);ledge(128,96,64);spiritX=100;spiritY=82;
  if(zone==2)block(80,128,24,CAP);
  if(zone==3)trap(250,136,3);
  if(zone==4)enemy(259,136,MUTE);
  break;
 case 3:
  if(zone==0){flat();barrier(168,WALL);enemy(308,136,MUTE);enemy(396,136,MUTE);}
  if(zone==1){flat();barrier(152,HIGH);ledge(208,80,48);trap(312,136,1);enemy(378,136,PIPE);}
  if(zone==2){flat();barrier(208,RETURN);enemy(346,70,SPORE);trap(315,136,2);ledge(314,88,64);}
  if(zone==3){
   slab(0,136,480);ledge(80,96,64);block(152,72,72,ICE);ledge(232,96,48);
   barrier(288,FLOOR);enemy(368,136,SENTRY);
  }
  if(zone==4){
   flat();barrier(208,CROWN);trap(290,136,3);enemy(348,136,SENTRY);enemy(414,72,SPORE);
  }
  break;
 case 4:
  if(zone==0){slab(0,136,96);ledge(120,112,48);ledge(192,80,56);ledge(280,104,56);slab(368,136,112);enemy(222,80,MUTE);enemy(417,136,MUTE);}
  if(zone==1){slab(0,136,120);slab(160,112,48);slab(256,72,56);slab(352,96,48);slab(416,136,64);enemy(282,72,PIPE);trap(376,96,1);}
  if(zone==2){slab(0,136,104);block(128,128,40,CAP);ledge(232,56,48);block(304,120,40,CAP);slab(400,88,80);enemy(246,50,SPORE);}
  if(zone==3){slab(0,136,120);block(168,104,32,GEAR);block(240,88,32,GEAR);block(328,112,32,GEAR);slab(416,136,64);trap(245,136,3);}
  if(zone==4){slab(0,136,152);slab(224,112,80);slab(376,136,104);trap(280,112,3);enemy(406,136,SENTRY);enemy(248,96,PIPE);}
  break;
 case 5:
  wide=320;flat();ledge(112,96,80);powerX=152;linkTo(280,136,2);spiritX=214;spiritY=65;
  if(zone>0){
  enemy(79,136,zone==4?MUTE:zone-1);
  ledge(24,72,56);linkTo(48,72,12);
  }
  break;
 case 6:
  slab(0,136,96);slab(320,136,160);linkTo(448,136,7);shrineX=360;
  if(zone<3){ledge(152,88,56);linkTo(184,88,10);}
  if(zone==0){slab(136,136,64);ledge(232,112,56);enemy(171,136,MUTE);}
  if(zone==1){slab(152,136,88);trap(185,136,1);enemy(212,136,PIPE);ledge(248,80,40);}
  if(zone==2){block(144,136,32,CAP);ledge(242,72,48);enemy(250,64,SPORE);}
  if(zone==3){slab(96,136,224);barrier(272,TIME);trap(200,132,3);ledge(150,88,48);switchX=80;switchY=112;}
  if(zone==4){ledge(140,96,32);ledge(232,80,48);enemy(244,72,SPORE);trap(151,101,3);}
  break;
 case 7:
  wide=240;flat();
  if(zone==0){
   plate[0]=52;plate[1]=120;plate[2]=188;
   if(save.boss&1)plateDone=7;
   ledge(96,96,48);
  }
  if(zone==2){block(32,128,32,CAP);ledge(96,88,40);}
  break;
 case 8:
  wide=320;flat();shrineX=152;spiritX=96;spiritY=72;
  if(zone<4)linkTo(280,136,11);
  break;
 case 9:
  little=zone;itemX=426;itemY=80;
  if(zone<4&&(save.powers&BIT(zone+1)))linkTo(48,136,13);
  slab(0,136,104);slab(384,136,96);ledge(400,96,56);
  if(zone==0){slab(104,136,280);barrier(184,HIGH);ledge(240,80,56);enemy(312,136,MUTE);}
  if(zone==1){slab(104,136,280);barrier(200,RETURN);trap(300,136,1);enemy(337,136,PIPE);}
  if(zone==2){slab(104,136,280);barrier(256,FLOOR);block(136,80,80,ICE);trap(310,136,2);enemy(350,70,SPORE);}
  if(zone==3){block(144,104,32,GEAR);block(224,104,32,GEAR);block(304,88,32,GEAR);trap(188,136,3);trap(342,136,3);}
  if(zone==4){ledge(160,104,32);ledge(248,72,32);ledge(344,120,32);enemy(227,82,SPORE);enemy(320,96,SPORE);}
  break;
 case 10:
  little=5+zone;flat();barrier(208,zone==2?FOG:WALL);
  itemX=415;itemY=54;ledge(384,72,64);ledge(288,104,48);
  if(zone==1){trap(136,136,1);trap(294,136,1);enemy(351,136,PIPE);}
  if(zone==2){block(168,128,32,CAP);enemy(309,72,SPORE);trap(360,136,2);}
  if(zone==0)enemy(260,136,MUTE);
  break;
 }
 if(opened&&gateKind==FLOOR)for(int i=0;i<nplat;i++)if(ground[i].kind==ICE)ground[i].w=0;
 stageBoss();paint();
}
static void loadRoom(int z,int r,int spawn){
 int oldZ=zone,oldRoom=room;
 zone=z;room=r;save.seen[z]|=BIT(r);
 nativeFrame=freeze=cameraKick=echoAge=ghostCount=0;clockT=0;hover=0;
 tip=0;clueTime=0;layout();
 int life=p.hp,mana=p.energy;
 clear(&p,sizeof p);p.hp=life?life:8;p.energy=mana;
 p.x=spawn*16;p.y=136*16;p.face=oldZ==z&&oldRoom==r+1?-1:1;p.air=1;p.ground=1;
 if(r==5&&oldRoom==9){p.y=72*16;p.inv=75;} if(r==1&&oldRoom==9){p.y=64*16;p.inv=66;} if(r==6&&oldRoom==10){p.y=88*16;p.inv=66;} if(r==4&&z==2&&spawn>400)p.y=88*16;
 cam=LIMIT(spawn-112,0,wide-240);
 setBG(zone+1);fadeTime=10;bgSweep=0;navigate(GAME);
 if(room==7&&bossHP>0&&!(save.scenes&BIT(zone))){
 save.scenes|=BIT(zone);commit();
 if(zone==4)beginStory(THRONE);
 else if(zone==1)say("VESPER","THREE BELLS. ONE BREATH.\nDODGE THEIR CRY. STRIKE\nWHILE THEY DRAW AIR.",0,0);
 else if(zone==2)say("VESPER","THE CAP IS HARD AS IRON.\nBOUNCE UP TO HER EYES OR\nSEND A SPORE BACK WITH L.",0,0);
 else say("VESPER","WATCH HIS HAND. WHEN THE\nBELL STOPS, SLAM THE FLOOR\nTO CRACK HIS ARMOR.",0,0);
 }
 if(room==7&&zone==0&&!plateDone)say("VESPER","AT CLOSING TIME, THREE\nSTALLS WOULD ANSWER ME.\nRING EACH LIGHT WITH B.",0,0);
}
static void unlockGate(){
 opened=1;save.answers[zone]|=BIT(room);
 cameraKick=6;paint();playSfx(6);hint("THE WAY IS OPEN",80);
}
static void changeRoom(int dir){
 if(dir>0){
 if(room==0||room==1||room==2||room==3||room==4||room==7){
 int next=room==3?6:room+1;
 if(room==7&&(bossHP>0||(zone==0&&plateDone!=7))){hint(zone?"BREAK THE SEAL":"RING ALL THREE",50);return;}
 loadRoom(zone,next,20);return;
 }
 if(room==5){loadRoom(zone,2,208);return;}
 if(room>=9){loadRoom(zone,room==9?1:6,room==9?272:184);return;}
 if(room==6){loadRoom(zone,7,20);return;}
 if(room==8&&zone<4&&(save.chimes&BIT(zone))){loadRoom(zone+1,0,24);return;}
 }else{
 if(room==0&&zone>0){loadRoom(zone-1,8,256);return;}
 if(room==4){loadRoom(zone,2,133);return;}
 if(room==7&&bossHP>0)return;
 if(room>=9){loadRoom(zone,room==9?1:6,room==9?272:184);return;}
 if(room==7){loadRoom(zone,6,426);return;}
 if(room>0){int r=room==6?3:room-1;loadRoom(zone,r,r==2?312:r==7?215:456);return;}
 }}
