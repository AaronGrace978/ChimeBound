typedef struct {int bg;const char*who,*line;} Card;
static const Card prologue[]={
 {6,"THE UNDERBELL","ON MARKET DAYS, WE LET\nTHE CHILDREN RING THE\nLITTLE BELLS FIRST."},
 {6,"THE UNDERBELL","I USED TO COVER MY EARS.\nEIGHT BELLS, ALL AT ONCE.\nWHAT A LOVELY RACKET."},
 {7,"THE LAST MARKET","ONE NIGHT THE GREAT CHIME\nNEVER ANSWERED. A GREY FOG\nROLLED IN FROM THE PIPES."},
 {7,"THE SILENCE","FIRST I LOST THE SOUND\nOF THEIR VOICES. THEN\nI LOST THEIR NAMES."},
 {8,"CENTURIES LATER","SOMETHING COLD IS CHAINED\nTO YOUR WRIST. THE BRASS\nIS CRACKED. IT STILL FITS."},
 {8,"THE LAST TOLLER","THE CITY HOLDS ITS BREATH.\n\n[B] RING THE CRACKED BELL"},
 {9,"...","OH.\n\nI REMEMBER THAT SOUND."},
 {9,"VESPER","VESPER. THAT WAS MY NAME.\nI WAS THE HEAD TOLLER.\nYOU ARE THE LAST OF US."},
 {9,"VESPER","THE OLD MARKET IS EAST.\nWILL YOU WALK WITH ME?\nI AM AFRAID TO GO ALONE."}};
static const Card throne[]={
 {10,"THE HOLLOW KING","SHE BROUGHT YOU ALL THIS\nWAY TO RING A FUNERAL\nBELL. DID SHE TELL YOU?"},
 {9,"VESPER","HE WAS MY BROTHER.\nWE CARRIED THE NAMES OF\nEVERYONE WE HAD LOST."},
 {10,"THE HOLLOW KING","I SWALLOWED THE CHIME.\nA SINGLE HOUR WITHOUT\nTHEIR VOICES. PLEASE."},
 {9,"VESPER","IT HAS BEEN CENTURIES.\nLET ME CARRY SOME OF IT."}};
static const Card chorus[]={
 {11,"THE CHORUS","THE FRACTURE IN YOUR BELL\nOPENS LIKE A MOUTH. EIGHT\nSMALL VOICES ANSWER."},
 {6,"THE MARKET","A BAKER'S BELL. A TIN BIRD\nSOMEONE CALLING THE NIGHT\nSHIFT IN FOR TEA."},
 {9,"VESPER","I REMEMBER HIS NAME NOW.\n\nIT WAS IVO."},
 {5,"THE FIRST MORNING","YOU AND VESPER WALK EAST.\nTHE WORLD SOUNDS NOTHING\nLIKE IT DID BEFORE."},
 {5,"THE FIRST MORNING","IT IS LOUD.\nIT IS NEW.\nIT IS ALIVE."}};
static const Card alone[]={
 {11,"THE FINAL CHIME","THE NOTE PASSES THROUGH\nEVERY PIPE, EVERY DOOR,\nEVERY SLEEPING HOUSE."},
 {8,"THE FINAL CHIME","WHEN THE ECHO FADES,\nONLY A CRACKED BELL AND\nA RED SCARF REMAIN."},
 {6,"ONE YEAR LATER","ON MARKET DAYS, VESPER\nLETS THE CHILDREN BEGIN."},
 {9,"VESPER","THEN I RING YOUR BELL.\nEVERY YEAR. SO THE CITY\nWILL NEVER FORGET YOU."}};
static const Card*card(){
 return (sceneType==0?prologue:sceneType==1?throne:sceneType==2?chorus:alone)+sceneStep;
}
static int totalCards(){return sceneType==0?LEN(prologue):sceneType==1?LEN(throne):sceneType==2?LEN(chorus):LEN(alone);}
static void beginStory(int s){sceneType=s;sceneStep=0;readTicks=0;navigate(STORY);setBG(card()->bg);}
static void nextPage(){
 int old=card()->bg;
 if(++sceneStep==totalCards()){
 if(sceneType==PROLOGUE){loadRoom(0,0,34);p.energy=8;hint("RIGHT TO MARKET SQUARE",146);}
 else if(sceneType==THRONE){setBG(5);navigate(GAME);fadeTime=12;}
 else{save.ending|=sceneType==CHORUS?2:1;commit();navigate(CREDITS);setBG(5);}
 return;
 }
 readTicks=0;since=old==card()->bg?14:0;
 if(sceneType==PROLOGUE&&sceneStep==6){setBG(1);since=0;}
 else setBG(card()->bg);playSfx(sceneStep==6?2:0);
}
static void startGame(int resume){
 clear(&p,sizeof p);p.energy=p.hp=8;saveIcon=0;
 if(resume){loadRoom(save.region,save.checkpoint,save.checkpoint==6?339:save.checkpoint==8?124:38);p.inv=60;return;}
 u32 ct=save.counter;clear(&save,sizeof save);save.counter=ct;
 save.shrines=1;commit();zone=room=0;beginStory(PROLOGUE);
}
static void title(){
 navigate(TITLE);readSave();setBG(0);zone=room=0;bossHP=bossMute=0;
}
static void doMenu(){
 if(mode==TITLE){
 if(hasSave&&(hit&(DOWN|UP|SELECT))){choice^=1;playSfx(1);}
 if(hit&(A|START)){
 if(hasSave&&choice)navigate(CONFIRM);else startGame(hasSave);
 }return;
 }
 if(mode==CONFIRM){
 if(hit&(UP|DOWN))choice^=1;
 if(hit&B)title();else if(hit&(A|START)){if(choice)startGame(0);else title();}return;
 }
 if(mode==STORY){
 readTicks++;
 if(sceneType==PROLOGUE&&sceneStep==6&&since==32)playSfx(6);
 if(hit&START){sceneStep=totalCards()-1;nextPage();}
 else if(sceneType==PROLOGUE&&sceneStep==5){if(hit&B)nextPage();}
 else if(hit&(A|B|RIGHT))nextPage();return;
 }
 if(mode==TALK){
 readTicks++;if(bgSweep>0)bgSweep--;
 if(hit&(A|B|START|UP)){
 if(++lineNo>=numWords||hit&START){
 navigate(GAME);p.inv=MAX(p.inv,45);
 if(afterText==1)hint("SOUND RESTORED",120);
 if(afterText==2)hint(powerNames[zone],120);
 }else {readTicks=0;playSfx(0);}
 }return;
 }
 if(mode==FAINT){
 if(hit&(A|START)){
 p.hp=p.energy=8;
 if(room==7)loadRoom(zone,7,24);
 else loadRoom(zone,room,22);
 p.inv=76;
 }else if(hit&B)startGame(1);
 return;
 }
 if(mode==CREDITS){if(hit&(A|B|START))title();return;}
 if(mode==CHOICE){
 if(hit&(UP|DOWN))choice^=1;
 if(hit&B)navigate(GAME);
 else if(hit&(A|START)){
 if(choice)navigate(TRAVEL);
 else{save.chimes|=16;commit();playSfx(2);beginStory(save.bells==255?CHORUS:SOLO);}
 }return;
 }
 if(hit&(B|START)){navigate(GAME);playSfx(0);return;}
 if(mode==TRAVEL){
 if(hit&UP)choice=(choice+4)%5;
 if(hit&DOWN)choice=(choice+1)%5;
 if((hit&A)&&(save.shrines&BIT(choice))){loadRoom(choice,0,60);checkpoint();}
 return;
 }
 if((hit&SELECT)&&mode==JOURNAL){navigate(GAME);return;}
 if(hit&(LEFT|L)){navigate(mode==MAP?GUIDE:mode-1);playSfx(1);return;}
 if(hit&(RIGHT|R|SELECT)){navigate(mode==GUIDE?MAP:mode+1);playSfx(1);return;}
 if(mode==MAP&&(hit&A)&&!bossHP){navigate(TRAVEL);choice=zone;}
 else if(mode==JOURNAL){
 if(hit&UP)choice=(choice+7)%8;
 if(hit&DOWN)choice=(choice+1)%8;
 }
}
static const char*goal(){
 if(room>=9){
 if(save.bells&BIT(little))return "THE BELL IS SAFE. RETURN\nTO THE LEFT OR RIGHT EDGE.";
 if(gateKind==HIGH)return "ECHO JUMP OVER THE WALL.\nFIND IT IN THE PIPEWORKS.";
 if(gateKind==RETURN)return "BRING THE SHIELD FROM THE\nVAULT. REFLECT THE NOTE.";
 if(gateKind==FLOOR)return "SLAM THE GLASS FROM ABOVE.\nLEARN IT IN THE ATRIUM.";
 if(gateKind==FOG)return "THE MUSHROOM HIDES A SEAM.\nDASH THROUGH IT WITH R.";
 return "FOLLOW THE GOLDEN MOTES.\nTHE LITTLE BELL IS EAST.";
 }
 if(room==7){
 if(!zone)return "STRIKE THE THREE BELLS\nWITH B, THEN LEAVE RIGHT.";
 if(!bossHP)return "THE SEAL IS OPEN. GO EAST.";
 if(zone==1)return "JUMP AND STRIKE THE BELLS\nBETWEEN NOTES.";
 if(zone==2)return "HOLD L TO REFLECT SPORES.\nHIT THE FACE FROM ABOVE.";
 if(zone==3)return "WHEN THE HAND STOPS, SLAM\nTHEN STRIKE THE ARMOR.";
 return "HOLD L TO REFLECT. DODGE\nWHEN YOUR BELL GOES QUIET.";
 }
 if(room==8)return "UP AT THE GREAT CHIME.\nCHECK YOUR JOURNAL FIRST.";
 if(room==3&&gateKind&&!opened&&save.powers&BIT(zone)){
 if(zone==0)return "R TO DASH THROUGH THE\nCRACKED ARCH.";
 if(zone==1)return "JUMP AGAIN AT THE APEX\nTO CLEAR THE BRASS WALL.";
 if(zone==2)return "FACE THE GATE AND HOLD L.\nLET IT HEAR ITS OWN VOICE.";
 if(zone==3)return "JUMP ABOVE THE CRYSTAL.\nTAP DOWN IN THE AIR.";
 }
 if(room==6&&zone==3&&!opened)return "HIT THE CLOCK WITH B.\nDASH EAST BEFORE IT TICKS.";
 if(room==6)return "UP AT THE SHRINE TO SAVE.\nUP AT THE TALL DOOR.";
 if(room==5&&zone&&(save.powers&BIT(zone)))return "THE HIGH DOOR LEADS TO A\nBELL YOU CAN NOW REACH.\nTHE LOW DOOR LEADS HOME.";
 if(room==5&&!(save.powers&BIT(zone)))return "RING THE GOLD BELL ON\nTHE BALCONY WITH B.";
 if(room==4)return "GO EAST TO FIND THE GIFT.\nB CAN RING WHILE YOU JUMP.";
 if(!(save.powers&BIT(zone)))return "GO TO THE FORK. PRESS UP\nAT ITS HIGH DOOR, THEN GO\nRIGHT TO FIND A NEW POWER.";
 return "TAKE THE LOWER ROAD EAST\nFROM THE FORK. FIND THE\nGREAT CHIME.";
}
