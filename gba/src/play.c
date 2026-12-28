#include "system.h"

enum {TITLE,CONFIRM,STORY,GAME,TALK,MAP,JOURNAL,ITEMS,GUIDE,TRAVEL,FAINT,CHOICE,CREDITS};
enum {DASH=1,ECHO=2,SHIELD=4,SLAM=8};
enum {ROCK,THIN,CAP,ICE,GEAR};
enum {MUTE,PIPE,SPORE,SENTRY};
enum {PROLOGUE,THRONE,CHORUS,SOLO};
typedef struct {
 u32 signature,counter;
 u16 seen[5],answers[5];
 u8 region,checkpoint,powers,bells,chimes,boss,shrines,shortcuts,scenes,health,ending,first;
 u32 seconds,check;
} Progress;
typedef struct {int x,y,w,kind,from;} Platform;
typedef struct {int x,y,base,floor,kind,hp,stun,flash,last,clock;} Enemy;
typedef struct {int x,y,vx,vy,age,reflected;} Shot;
typedef struct {int x,y,vx,vy,life,id;} Particle;
typedef struct {int x,y,kind,amp;} Trap;
typedef struct {int x,y,w,type;} Link;
typedef struct {int x,y,vx,vy,face,ground,air,coyote,buffer,action,inv,hitlag,land,hurt,charge,combo,chain,attack,dash,cool,guard,slam,fall,ring,energy,hp,drop,pose,run,skid,drift,down;} Player;
static Progress save;
static Player p;
static int mode,zone,room,nativeFrame,wide,cam,clockT,hasSave,choice,since,sceneType,sceneStep;
static int bgSweep,freeze,lockX,gateY,gateKind,switchX,switchY,timer,opened,clueTime;
static int nplat,nenemy,ntrap,nlink,cameraKick,ghostCount,saveIcon,echoAge,echoX,echoY;
static Platform ground[22];
static Enemy enemies[8];
static Shot shots[14];
static Particle dust[30];
static Trap traps[8];
static Link doors[6];
static int bossHP,bossMax,bossX,bossY,bossAge,bossFlash,bossLast,bossMute,bossLock,pendX,pendY,phase,damageID,resID;
static int shrineX,shrineY,itemX,itemY,little,powerX,spiritX,spiritY,plate[3],plateDone,hover;
static const char *words[6],*voice,*tip;
static int numWords,lineNo,afterText,returnTo,readTicks,fadeTime;
static int randN=0;
static int randomN(){randN=(int)((u32)randN*1664525u+1013904223u);return (randN>>17)&32767;}
static const char*const regions[]={"THE UNDERBELL","THE PIPEWORKS","MYCELIUM VAULT","CLOCKTOWER ATRIUM","SURFACE RUINS"};
static const char*const powerNames[]={"RESONANT DASH","ECHO JUMP","BELL SHIELD","SUBSONIC SLAM","FINAL CHIME"};
static const char*const bossNames[]={"THE MUTE","THE RUST CHOIR","SPORE MATRIARCH","PENDULUM WARDEN","THE HOLLOW KING"};
static const char*const names[5][11]={
 {"THE LAST HEARTH","MOSS BALCONIES","MARKET SQUARE","THE CRACKED ARCH","THE BELL SCHOOL","THE RED LOOM","LOWER CLOISTER","THE EMPTY NAVE","THE MARKET CHIME","THE TOY SHOP","LOST PROPERTY"},
 {"INTAKE STATION","COPPER VEINS","VALVE HALL","PRESSURE LOCK","UPDRAFT","THE BOILER","BRASS VESTRY","THE RUST CHOIR","THE SHIFT CHIME","DROWNED WORKSHOP","LUNCH WHISTLE"},
 {"THE ROOT CELLAR","VIOLET GARDEN","SPORE EXCHANGE","THE FUNGAL EYE","GLOWCAP NURSERY","SPORE MIRROR","POLLEN CHAPEL","SPORE MATRIARCH","THE SEED CHIME","THE OLD GRAVE","WILD HONEY"},
 {"STILL MIDNIGHT","THE HOUR HAND","GEAR CROSSING","FROZEN MINUTE","COUNTERWEIGHT","THE FALLING HOUR","THE LAST SECOND","PENDULUM WARDEN","THE HOUR CHIME","THE FIRST TICK",""},
 {"BREACH","WIND BRIDGE","CITY GATE","CROWN ROAD","THE LOST GUARD","THE KING'S ROOM","THE LAST WATCH","THE HOLLOW KING","THE FINAL CHIME","THE ROOFTOP",""}};
static const char*const BellNames[]={"TIN SPARROW","NIGHT SHIFT","GRAVESONG","FIRST TICK","OPEN SKY","MARKET DAY","TEA BREAK","WILD HONEY"};
static const char*const memories[]={
 "A BIRD MADE OF TIN.\nIT SANG WHEN ITS WHEELS\nTURNED. HE MADE IT FOR ME.",
 "AFTER THE NIGHT SHIFT,\nSOMEONE ALWAYS STAYED TO\nWALK THE YOUNGEST HOME.",
 "HE PLANTED A SEED FOR\nEVERY KEEPER HE LOST.\nLOOK HOW THEY GREW.",
 "WE WERE LATE THAT NIGHT.\nHE HELD THE HOUR HAND\nSO I COULD SAY GOODBYE.",
 "HE CAME UP HERE TO HEAR\nTHE WIND. EVEN KINGS\nNEED QUIET SOMETIMES.",
 "THE BAKER RANG THIS WHEN\nTHE BREAD WAS READY.\nI CAN SMELL IT AGAIN.",
 "THE PIPE FITTERS HAD A\nSECRET SIGNAL FOR TEA.\nTWO QUICK RINGS.",
 "THE BEES FOLLOWED THE\nBELL. FOR A WHOLE SUMMER\nWE WORE FLOWERS AS HATS."};
static const char*const skills[]={
 "PRESS R TO DASH. BREAK\nCRACKED STONE AND PASS\nTHROUGH PIPE WRAITHS.",
 "PRESS A AGAIN IN THE AIR.\nYOUR ECHO LIFTS YOU TO\nTHE HIGH BALCONIES.",
 "HOLD L TO REFLECT SPORES\nAND SONIC NOTES. AIM AT\nTHE EYE IN THE GATE.",
 "TAP DOWN IN THE AIR TO\nSLAM. SHATTER CRYSTAL OR\nSTUN AN ARMORED GUARD.",
 "THE FINAL CHIME COSTS A\nLIFE. FIND EIGHT BELLS\nTO SHARE THE LAST NOTE."};
static const char*const revelations[]={
 "THAT WAS THE MARKET CALL.\nNOW LISTEN. SOMEONE IS\nANSWERING IN THE PIPES.",
 "THE KING WORKED HERE.\nTHAT DENT IN THE BRASS?\nHIS FIRST DAY ON SHIFT.",
 "THE KING WAS A TOLLER\nTOO. EACH CHIME CARRIED\nTHE NAMES OF OUR DEAD.",
 "HE COULD NOT BEAR TO HEAR\nONE MORE NAME. HE TOOK\nTHE LAST NOTE INTO HIM."};
static const char*const replies[]={
 "THE HOLLOW KING TOOK OUR\nLAST CHIME. GO RIGHT TO\nTHE PIPEWORKS. FIND HIM.",
 "WE TOOK TURNS RINGING\nTHE NIGHT BELL. HE NEVER\nLET ME TAKE TWO IN A ROW.",
 "HE WANTED THE GRIEF TO\nSTOP. THE SILENCE TOOK\nTHE JOY ALONG WITH IT.",
 "I THOUGHT HE WANTED TO\nLIVE FOREVER. HE WANTED\nONE QUIET HOUR."};
static void loadRoom(int,int,int);
static void beginStory(int);
static void startGame(int);


static void navigate(int m){mode=m;since=0;choice=0;}
static void say(const char*who,const char*a,const char*b,const char*c){
 voice=who;words[0]=a;words[1]=b;words[2]=c;numWords=c?3:b?2:1;afterText=0;lineNo=readTicks=0;returnTo=GAME;navigate(TALK);
}
static void hint(const char*s,int n){tip=s;clueTime=n;}
static u32 stamp(Progress*v){
 const u8*q=(const u8*)v;u32 k=0x415324u;
 for(unsigned i=0;i<sizeof(*v)-4;i++)k=(k*33)^q[i];
 return k;
}
static void readSave(){
 hasSave=0;clear(&save,sizeof save);
 for(int j=0;j<2;j++){
 Progress test;u8*b=(u8*)&test;
 for(int i=0;i<(int)sizeof save;i++)b[i]=nvram[j*128+i];
 if(test.signature==0x43484232&&test.region<5&&test.check==stamp(&test)&&(!hasSave||test.counter>save.counter)){
 for(int i=0;i<(int)sizeof save;i++)((u8*)&save)[i]=b[i];
 hasSave=1;
 }}
}
static void commit(){
 save.signature=0x43484232;save.counter++;save.check=stamp(&save);
 int j=(save.counter&1)*128;
 nvram[j]=0;
 for(int i=1;i<(int)sizeof save;i++)nvram[i+j]=((u8*)&save)[i];
 nvram[j]=((u8*)&save)[0];hasSave=1;saveIcon=70;
}
static void playSfx(int id){
 static const short pitch[]={1710,1849,1949,1964,1530,1800,1983,1560,1921,1998};
 if(id==4||id==7)tone(3,id==4?0x53:0x36,9,4);
 tone(1,pitch[id],id==0?4:9,id==2||id==6?15:6);
}
static void ambient(){
 // The two pulses, wavetable and noise channel are driven by the GBA PSG.
 // World state brings layers in. Ch. 2 is also reserved for inputs and impacts.
 static const s16 frequencies[]={1047,1103,1156,1206,1253,1298,1340,1380,1417,1452,1486,1517,1547,1575,1602,1627,1650,1673,1694,1714,1733,1750,1767,1783,1798,1812,1825,1838,1849,1860,1871,1881,1890,1899,1907,1915,1923,1930,1937,1943,1949,1954,1960,1965,1969,1974,1978,1982};
 static const s8 arp[6][16]={{12,-1,19,22,26,-1,19,-1,15,22,-1,24,19,-1,14,-1},{0,12,7,15,-1,19,14,10,0,15,12,19,-1,14,10,7},{24,19,22,14,12,-1,26,19,15,24,19,14,10,15,-1,19},{12,7,19,12,20,14,19,7,12,5,15,7,17,10,19,12},{19,-1,-1,14,15,-1,19,-1,22,-1,26,-1,24,19,-1,-1},{0,7,12,15,19,12,8,7,0,12,19,24,22,15,14,7}};
 int danger=room==7&&zone>0&&bossHP>0,index=danger?5:zone;
 int tempo=danger?6:(zone==1?9:12);
 if(mode==STORY||mode==TALK){if(since%54==16)tone(0,frequencies[32+(since/54%3)*3],4,16);return;}
 if(mode!=GAME||bossMute>0||frame%tempo)return;
 if(zone==4&&!danger){if(frame%90==0)tone(3,0x64,3,17);return;}
 if(!danger&&!(save.chimes&BIT(zone))&&!(save.powers&BIT(zone)))return;
 int n=(frame/tempo)&63,j=n&15;
 static const int roots[]={2,5,0,7};int root=roots[n/16],a=arp[index][j];
 if(a>=0)tone(0,frequencies[root+a+9],danger?6:4,9);
 if(!danger&&!(save.chimes&BIT(zone)))return;
 if(n%4==0)tone(2,frequencies[root+12+(j==12?7:0)],4,12);
 if(j==2||j==10)tone(1,frequencies[root+26],4,9);
 if(n%2==0)tone(3,n%4?0x26:0x51,danger?6:3,3);
}
#include "levels.h"
#include "combat.h"
#include "story.h"
#include "draw.h"
static void logic(int keys){
 frame++;since++;
 buttons=keys;hit=buttons&~oldKeys;oldKeys=keys;
 if(mode==GAME)playTick();else doMenu();
 ambient();
}
static void bootGame(){
 screenID=oldHero=-1;randN=71;title();
}
#ifdef WEB
void initGame(){bootGame();}
u32*step(int keys){logic(keys);display();render();return pixels;}
void advanceGame(int keys){logic(keys);}
int inspect(int k){
 int v[]={mode,zone,room,px(),py(),p.hp,p.energy,save.powers,save.bells,save.boss,bossHP,save.chimes,opened,nativeFrame,p.ground,p.vy,hover,save.counter,sceneStep,choice,gateKind,plateDone,bossAge,bossMute,p.inv,save.shrines,save.ending,save.first,bossX,bossY};
 return v[k];
}
#else
int main(){
 videoInit();bootGame();
 while(1){
 logic((~REG(0x130))&1023);
 streamTitle(mode==TITLE||mode==CONFIRM);
 display();present();
 }}
#endif
