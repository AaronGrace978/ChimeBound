#include <mgba/flags.h>
#include <mgba/core/core.h>
#include <mgba/core/blip_buf.h>
#include <stdio.h>
#include <stdlib.h>
static unsigned buffer[240*160];
static struct mCore*c;
static short audio[4096];
static FILE*aud,*vid;
static int record=1;
static unsigned frameAddr=0;
static unsigned elapsed=0;
static void run(int duration,int keys){
 c->setKeys(c,keys);
 for(int i=0;i<duration;i++){
 unsigned before=frameAddr?c->busRead32(c,frameAddr):0;
 c->runFrame(c);elapsed++;
 if(frameAddr&&before==c->busRead32(c,frameAddr)){
 if(elapsed>100000)exit(99);
 i--;
 }
 int n=blip_read_samples(c->getAudioChannel(c,0),audio,4096,0);
 if(aud&&record)fwrite(audio,2,n,aud);
 blip_read_samples(c->getAudioChannel(c,1),audio,4096,0);
 if(vid&&record)fwrite(buffer,4,240*160,vid);
 }
}
static void snap(char* path){
 FILE*f=fopen(path,"wb");fprintf(f,"P6\n240 160\n255\n");for(int i=0;i<240*160;i++)fwrite(&buffer[i],1,3,f);fclose(f);
}
int main(int argc,char**argv){
 if(getenv("FRAME"))frameAddr=strtoul(getenv("FRAME"),0,16);
 c=mCoreFind(argv[1]);if(!c||!c->init(c))return 1;
 mCoreInitConfig(c,0);c->setVideoBuffer(c,buffer,240);if(!mCoreLoadFile(c,argv[1]))return 2;
 if(argc>2)aud=fopen(argv[2],"wb");if(argc>3)vid=fopen(argv[3],"wb");
 c->reset(c);
 for(int i=0;i<2;i++)blip_set_rates(c->getAudioChannel(c,i),c->frequency(c),32768);
 char line[200];int n,k;unsigned addr;
 while(fgets(line,sizeof line,stdin)){
 if(*line=='v'){record=atoi(line+1);continue;}
 if(sscanf(line,"%d %d",&n,&k)==2)run(n,k);
 else if(*line=='/'){line[strcspn(line,"\n")]=0;snap(line);}
 else if(sscanf(line,"? %x",&addr)==1)printf("%08x=%08x\n",addr,c->busRead32(c,addr));
 else if(*line=='!')printf("total %d\n",elapsed);else if(*line=='r'){c->reset(c);}
 else if(*line=='s'){void* sav;size_t size=c->savedataClone(c,&sav);printf("save %zu bytes\n",size);if(size){FILE*f=fopen("/tmp/check.sav","wb");fwrite(sav,1,size,f);fclose(f);free(sav);}}
 }
 if(vid)fclose(vid);if(aud)fclose(aud);c->deinit(c);
}
