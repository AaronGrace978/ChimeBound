#include "gfx.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed short s16;
typedef signed char s8;
#define ABS(x) ((x)<0?-(x):(x))
#define MIN(x,y) ((x)<(y)?(x):(y))
#define MAX(x,y) ((x)>(y)?(x):(y))
#define LIMIT(x,a,b) (MIN(b,MAX(a,x)))
#define BIT(n) (1u<<(n))
#define LEN(a) ((int)(sizeof(a)/sizeof(a[0])))
#define ALIGN __attribute__((aligned(4)))
#define RGB(x) ((((x)>>19)&31)|(((x)>>6)&992)|(((x)<<7)&31744))
#define FLIP 1024
#define DOWNFLIP 2048
#define GOLD 11
#define AQUA 12
#define ROSE 13
#define PAPER 14
#define DIM 15
#define TERR 10
#define REG(x) (*(volatile u16*)(0x04000000+(x)))
enum {A=1,B=2,SELECT=4,START=8,RIGHT=16,LEFT=32,UP=64,DOWN=128,R=256,L=512};
static int buttons,hit,oldKeys,frame,screenID,bgChanged,geoChanged,heroID,oldHero,scroll,para,exposure,gray,hideGeo;
static u16 ALIGN ui[32*20],terrain[2048],obj[512],colors[256];
static int no;
static inline void clear(void* ptr,int len){
 u32*p=ptr;for(int i=0;i<len/4;i++)p[i]=0;
}
static int length(const char*s){int i=0;while(s[i])i++;return i;}
static int bits(unsigned v){int n=0;for(;v;v&=v-1)n++;return n;}
static const s8 curve[64]={0,3,6,9,12,15,18,20,23,25,27,28,30,31,31,32,32,32,31,31,30,28,27,25,23,20,18,15,12,9,6,3,0,-3,-6,-9,-12,-15,-18,-20,-23,-25,-27,-28,-30,-31,-31,-32,-32,-32,-31,-31,-30,-28,-27,-25,-23,-20,-18,-15,-12,-9,-6,-3};
static int wave(int v){return curve[v&63];}
static void setBG(int n){if(n!=screenID){screenID=n;bgChanged=1;}}
static void put(int x,int y,int tile,int pal){if((unsigned)x<30&&(unsigned)y<20)ui[x+y*32]=tile|(pal<<12);}
static void text(int x,int y,const char*s,int pal){
 int start=x;
 for(;*s;s++){
 if(*s=='\n'){x=start;y++;continue;}
 if(*s!=' '){
 int glyph=*s;
 if(x>=0&&y>=0&&x<30&&y<20&&(ui[x+y*32]&1023)==1)glyph+=160;
 put(x,y,glyph,pal);
 }
 x++;
 }}
static void center(int y,const char*s,int pal){text((30-length(s))/2,y,s,pal);}
static void num(int x,int y,int n,int pal){if(n>=10)put(x-1,y,208+n/10,pal);put(x,y,208+n%10,pal);}
static void panel(int x,int y,int w,int h,int pal){
 for(int i=0;i<h;i++)for(int j=0;j<w;j++){
 int v=1;
 if(!i||i==h-1)v=j==0||j==w-1?166:168;
 else if(j==0||j==w-1)v=169;
 put(x+j,y+i,v,pal);
 }}
static void caption(int y,const char*s,int pal){
 int len=length(s),x=(30-len)/2;
 for(int i=x-1;i<=x+len;i++)put(i,y,1,pal);text(x,y,s,pal);
}
static void draw(int x,int y,int size,int tile,int pal,int flip){
 if(x>=240||x<=-(8<<size)||y>=160||y<=-(8<<size)||no>=120)return;
 u16*o=obj+no*4;o[0]=y&255;o[1]=(x&511)|(size<<14)|(flip<<12);o[2]=tile|(pal<<12)|(1<<10);no++;
}
static void fx(int x,int y,int sz,int id){draw(x,y,sz,id,10,0);}
static void blitHero(int x,int y,int dir,int id,int bright){
 heroID=id;draw(x-(dir<0?38:26),y-51,3,0,bright?FLASH:0,dir<0);
}
static void startDraw(){
 no=0;clear(ui,sizeof ui);hideGeo=1;scroll=para=0;gray=0;exposure=0;
}
static void preparePalette(int region){
 static const u32 tc[5][6]={
 {0x081223,0x172136,0x30394b,0x925437,0xdc903b,0xffde86},
 {0x140d20,0x281929,0x4b2730,0x965237,0xe27c3c,0xffc679},
 {0x0b0e22,0x221935,0x3d2959,0x714880,0xc478ea,0xf5c1ff},
 {0x0b1127,0x17223c,0x324673,0x885537,0xd59a4b,0xffdd8b},
 {0x0a1026,0x282441,0x4a4062,0x936274,0xe79973,0xffe1a5}};
 static const u32 accents[5]={0xffd779,0x6ef7ed,0xff7866,0xfff4cc,0x91abc4};
 static const u32 field[16]={0,0x040b17,0x172b42,0x384c62,0x976937,0xe0a345,0xffdf85,0x931937,0xf0384b,0xff9677,0x2185ad,0x6deeff,0x63f3c0,0x82459f,0xe091ec,0xffedd7};
 const u16*base=(const u16*)(scenePal+320*screenID);
 for(int i=0;i<160;i++){
 int c=base[i];
 if(gray){
 int r=c&31,g=(c>>5)&31,b=c>>10,k=(r+g+g+b)>>2;
 r=(r*(16-gray)+k*gray)>>4;g=(g*(16-gray)+k*gray)>>4;b=(b*(16-gray)+(k+2)*gray)>>4;
 c=r+(g<<5)+(MIN(b,31)<<10);
 }
 colors[i]=c;
 }
 for(int i=0;i<6;i++){
 u16*bank=colors+160+16*i;
 for(int k=0;k<16;k++)bank[k]=RGB(field[k]);
 if(i==0){
 for(int k=0;k<6;k++)bank[1+k]=RGB(tc[region][k]);
 bank[10]=region==2?RGB(0x9746c2):region==1?RGB(0xb94b39):RGB(0x357354);
 bank[11]=region==2?RGB(0x9fffff):region==1?RGB(0xffcb61):RGB(0x96ee79);
 }else{
 bank[15]=RGB(accents[i-1]);bank[6]=bank[15];
 if(i==2)bank[4]=RGB(0x287b90);
 if(i==3)bank[4]=RGB(0xb83c46);
 }}
}
#ifdef WEB
static u8 nvram[512];
static u32 pixels[240*160];
static void tone(int ch,int pitch,int vol,int duration);
extern void sound(int,int,int,int);
static void tone(int ch,int pitch,int vol,int duration){sound(ch,pitch,vol,duration);}
unsigned char* battery(void){return nvram;}
static u32 color32(int c){
 int r=c&31,g=c>>5&31,b=c>>10;
 if(exposure){int q=16-exposure;r=r*q/16;g=g*q/16;b=b*q/16;}
 return 0xff000000|(r*255/31)|(g*255/31<<8)|(b*255/31<<16);
}
static void plane(u16*map,int offset,int fg,u32*pal){
 for(int y=0;y<160;y++){
 for(int x=0;x<240;x++){
 int u=x+offset;
 int cell=map[((u>>3)&31)+(y>>3)*32+(u>>8)*1024];if(!(cell&1023))continue;
 int sx=(u&7)^((cell&FLIP)?7:0),sy=(y&7)^((cell&DOWNFLIP)?7:0);
 int k=(tileArt[(cell&1023)*32+sy*4+sx/2]>>(4*(sx&1)))&15;
 if(k)pixels[y*240+x]=pal[(cell>>12)*16+k];
 }}}
static void render(){
 u32 pal[256],sp[256];
 for(int j=0;j<256;j++){pal[j]=color32(colors[j]);sp[j]=j<PAL_LEN?color32(((u16*)objPalette)[j]):0;}
 const u8*bg=scenes+40960*screenID;
 for(int y=0;y<160;y++)for(int x=0;x<240;x++){
 int u=x+para;pixels[y*240+x]=pal[bg[((y>>3)*32+(u>>3))*64+8*(y&7)+(u&7)]];
 }
 if(!hideGeo)plane(terrain,scroll,1,pal);
 for(int i=no-1;i>=0;i--){
 u16*o=obj+4*i;int x=o[1]&511,y=o[0]&255;if(x>255)x-=512;if(y>=160)y-=256;
 int w=8<<(o[1]>>14),tile=o[2]&1023;
 const u8*s=tile==0?heroFrames+2048*heroID:tile==64?heroFrames+2048*16:objects+(tile-128)*32;
 for(int v=MAX(-y,0);v<MIN(w,160-y);v++)for(int u=MAX(-x,0);u<MIN(w,240-x);u++){
 int a=o[1]&4096?w-1-u:u,b=o[1]&8192?w-1-v:v;
 int idx=((b>>3)*(w>>3)+(a>>3))*32+(b&7)*4+(a&7)/2;
 int c=s[idx]>>(4*(a&1))&15;
 if(c)pixels[(y+v)*240+x+u]=sp[c+16*(o[2]>>12)];
 }}
 plane(ui,0,0,pal);
}
#else
#define nvram ((volatile u8*)0x0e000000)
static inline void copy(const void*src,void*dst,unsigned bytes){
 volatile u32*dma=(volatile u32*)0x040000d4;
 dma[0]=(u32)src;dma[1]=(u32)dst;dma[2]=0x84000000u|(bytes>>2);
 __asm__ volatile("nop\nnop":::"memory");
}
static void videoInit(){
 REG(0)=0x80;
 REG(0x08)=(3<<2)|(20<<8);
 REG(0x0a)=(3<<2)|(22<<8)|0x4002;
 REG(0x0c)=(21<<8)|0x0083;
 volatile u16*m=(volatile u16*)0x0600a800;
 for(int i=0;i<640;i++)m[i]=i;
 copy(tileArt,(void*)0x0600c000,8192);copy(objects,(void*)0x06011000,OBLEN);
 copy(heroFrames+16*2048,(void*)0x06010800,2048);
 copy(objPalette,(void*)0x05000200,PAL_LEN*2);
 REG(0x84)=0x80;REG(0x80)=0xff55;REG(0x82)=0x0002;
 REG(0x70)=0x40;REG(0x90)=0x1234;REG(0x92)=0x5678;REG(0x94)=0x9abc;REG(0x96)=0xdefe;
 REG(0x98)=0xdcba;REG(0x9a)=0x9876;REG(0x9c)=0x5432;REG(0x9e)=0x1012;REG(0x70)=0x80;
}
static void tone(int ch,int pitch,int vol,int duration){
 int env=(vol<<12)|((duration>12?3:1)<<8)|0x80;
 if(ch==0){REG(0x60)=0;REG(0x62)=env;REG(0x64)=0x8000|pitch;}
 if(ch==1){REG(0x68)=env-0x40;REG(0x6c)=0x8000|pitch;}
 if(ch==2){REG(0x72)=vol?0x60b0:0;REG(0x74)=0xc000|pitch;}
 if(ch==3){REG(0x78)=env&0xff00;REG(0x7c)=0x8000|pitch;}
}
static void present(){
 for(int i=no;i<128;i++)obj[i*4]=0x200;
 while(REG(6)>=160){}while(REG(6)<160){}
 if(bgChanged){
 REG(0)=0x80;
 copy(scenes+screenID*40960,(void*)0x06000000,40960);
 bgChanged=0;
 }
 if(geoChanged){copy(terrain,(void*)0x0600b000,4096);geoChanged=0;}
 if(oldHero!=heroID){copy(heroFrames+heroID*2048,(void*)0x06010000,2048);oldHero=heroID;}
 copy(colors,(void*)0x05000000,512);
 copy(obj,(void*)0x07000000,1024);
 copy(ui,(void*)0x0600a000,1280);
 REG(0x14)=scroll;REG(0x18)=para;REG(0x50)=0xff;REG(0x54)=exposure;
 REG(0)=hideGeo?0x1540:0x1740;
}
#endif
#ifndef WEB
extern const s8 theme_pcm[];
static int streaming;
static unsigned sampleCount,previousSample;
static void streamTitle(int on){
 if(streaming){
 u16 now=REG(0x104);
 sampleCount+=(u16)(now-previousSample);previousSample=now;
 if(on&&sampleCount<1616000)return;
 REG(0x102)=0;REG(0x106)=0;REG(0xc6)=0;REG(0x82)=0x802;
 streaming=0;
 }
 if(on){
 sampleCount=previousSample=0;streaming=1;
 REG(0x82)=0x0b06;
 *(volatile u32*)0x040000bc=(u32)theme_pcm;
 *(volatile u32*)0x040000c0=0x040000a0;
 REG(0xc4)=4;REG(0xc6)=0xb640;
 REG(0x104)=0;REG(0x106)=0x84;
 REG(0x100)=65536-768;REG(0x102)=0x80;
 }
}
#endif
