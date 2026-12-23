typedef struct {float x,y,u,v,r,g,b,a;} Glyph;
static Glyph points[42000];static int pointsN=0;
static void quad(float x,float y,float w,float h,float u,float v,float du,float dv,U c,float a){
 if(pointsN>41990)return;
 V col=rgb(c);
 for(int j=0;j<6;j++){
  int b=j==1||j==2||j==4,t=j==2||j==4||j==5;
  Glyph pt={(x+w*b)/640-1,1-(y+h*t)/360,(u+du*b)/1024,(v+dv*t)/512,col.x,col.y,col.z,a};
  points[pointsN++]=pt;
 }
}
#define O 0xffbb64
#define W 0xfff5db
#define K 0x0a1721
#define T 0x72d5bd
static void rect(float x,float y,float w,float h,U c,float alpha){quad(x,y,w,h,2,480,1,1,c,alpha);}
static float label(float x,float y,float size,U col,int bold,const char *s){
 float z=size/28;
 while(*s){
  int j=*s++-32;if(j<0||j>=96)continue;
  if(col)quad(x-z*2,y-4*z,42*z,56*z,(j%24)*42,(j/24+bold*4)*56,42,56,col,1);
  x+=advance[j+bold*96]*z;
 }
 return x;
}
static void center(float y,float size,U c,int bold,const char*s){label(640-label(0,0,size,0,bold,s)/2,y,size,c,bold,s);}
static void block(float y,float size,U col,const char*s){
 float w=label(0,0,size,0,1,s);
 rect(618-w*.5f,y-11,w+44,size+24,K,.93f);center(y,size,col,1,s);
}
#include "map.h"
#include "press_ui.h"
#include "table.h"
#include "opening_ui.h"
#include "story_ui.h"
static void hud(void){
 pointsN=0;char b[300];Person*p=player();int sh=shop(p->x,p->y);
 if(!pauseGame&&!g.begin.step&&talk<0&&!journal&&!g.flight&&(mapOpen||!hideHUD))guide();
 if(journal)journalUI();
 else if(viewfinder&&!pauseGame){viewfinderUI();}
 else if(phone&&jobCard&&!pauseGame){pressCard();}
 else if(inspectCar>=0&&!pauseGame){
  if(!hideHUD){
   block(43,16,T,((const char*[]){"Passenger side","Front seats","Driver view","Cutaway   /   Body panels hidden"})[inspectView]);
   block(651,17,W,"V    Camera      Tab    Next car      F6    Hide labels      I    Return");
  }
 }else if(decision){
  rect(0,0,1280,720,K,.93f);
  label(98,97,20,T,1,jobs[g.index]);label(97,143,31,W,1,"What will you tell your lead?");
  label(98,222,19,W,0,records[g.index]);label(98,260,19,W,0,dispatch[g.index]);
  for(int j=0;j<3;j++){
   rect(98,337+73*j,1078,62,0x223a49,1);rect(98,337+73*j,58,62,O,1);
   label(119,355+73*j,20,K,1,((const char*[]){"1","2","3"})[j]);label(182,355+73*j,20,W,0,choices[g.index][j]);
  }
  label(98,599,15,T,1,"1 / 2 / 3    Answer      ESC    Look again");
 }else if(boardOpen)tableUI();
 else if(pauseGame){
  for(int j=0;j<160;j++)rect(j*6,0,6,720,K,.978f*(1-sat(j/159.f)));
  rect(62,111,37,4,O,1);label(62,134,15,O,1,"CHENNAI     /     A STORY IN FIVE CHAPTERS");
  label(56,171,78,W,1,confirmStory?"RESTART?":started?"PAUSED":"FRIENDS");
  label(64,267,29,W,0,"Sunday at Eight");
  label(64,329,17,W,0,g.begin.step?chapter():started?districtName():"Three jobs. Three flights. One evening left.");
  label(64,356,17,W,0,g.begin.step?"Three friends. One board. The lives they imagine.":objective());
  rect(64,416,273,51,O,1);label(88,430,18,K,1,confirmStory?"N     Replace save":started?"ENTER     Resume":"ENTER     Play");
  label(65,490,15,W,1,confirmStory?"ESC    Cancel and keep this story":"N   New story       F2   Story      X   Save and exit");
  label(64,558,15,T,1,"WASD   Move    Shift   Run    Space   Jump or climb");
  label(64,585,15,W,0,"E   Interact    V   Camera    F   Drive    M   Map    P   Phone");
  label(64,612,15,W,0,"1 / 2 / 3   Switch friend     R   Weather     T   Time");
  sprintf(b,"%d x %d     %s     F11  %s",scrW,scrH,superSample?"4x supersampling":"Native",borderless?"Windowed":"Full screen");
  label(64,668,14,T,1,b);
  label(64,639,15,W,0,"H   Tips     I   Inspect car     F6   Clean view     F8   Quality");
 }else if(g.begin.step)openingUI();
 else if(phone){
  rect(0,0,1280,720,K,.42f);rect(421,54,438,610,0x071522,1);
  rect(435,69,410,578,0x122732,1);rect(435,69,410,100,0x15595b,1);
  label(455,85,13,W,1,g.stage>=19?"MESSAGES     /     BACK HOME":g.stage>=14?"MESSAGES     /     MONDAY":"MESSAGES     /     SUNDAY");
  label(455,116,24,W,1,"Same table");
  if(g.stage>=18){
   label(459,188,14,T,1,"FIRST SHIFTS    /    THREE CITIES");
   for(int j=0;j<3;j++){
    sprintf(b,"%s    /    %s",names[j],cities[j]);label(459,222+j*75,16,W,1,b);
    if(!g.wages[j])sprintf(b,"%d    Play this flight next",j+1);
    else sprintf(b,"Rs %d earned   /   %s   /   %s",g.wages[j],g.rooms[j]==580?"Private":g.rooms[j]?"Shared":"Credit",g.calls[j]>0?"Answered":"Missed");
    label(459,248+j*75,13,O,0,b);
   }
  }else if(g.zone==WORK){
   label(459,190,14,T,1,"MONDAY    /    SAVED NOTES");
   if(g.stage>=16)label(454,226,9,W,0,records[g.index]);
   if(g.stage>=17)label(454,277,9,W,0,dispatch[g.index]);
   if(g.stage>=18)label(454,334,10,O,1,outcomeText());
  }else{
  label(459,195,14,T,1,"GOPAL");
  label(459,220,16,W,0,"Don't leave without the photograph.");
  label(459,258,14,T,1,"AMAL");
  label(459,283,16,W,0,g.stage<3?"Keep Rs 1,500 each for the flight.":"All three transfers came through.");
  if(g.stage>=5){
   label(459,325,14,O,1,"MANI");label(459,350,16,W,0,g.photoLost?"The ink's run. I'll keep it anyway.":"Best photo in the shop. Come see it.");
  }
  if(g.stage>=9){
   label(459,390,14,O,1,"GOPAL");label(459,415,16,W,0,g.missed?"The board is still out. Call us.":"Eight o'clock. All three of us.");
  }
  }
  if(g.promise)label(459,438,14,T,1,g.promise==1?"Gopal    Dinner after this turn!":"Amal    Sunday, eight. Places saved.");
  rect(455,466,370,1,T,.5f);
  sprintf(b,"%s     /     Rs %d",names[g.index],p->money);label(459,483,16,W,1,b);
  label(459,514,14,O,1,g.stage>=3?"Tickets paid    /    Rs 1,500 each":"Tickets pending");
  int paid=g.stage>=18?g.rooms[g.index]:g.rent;
  if(g.stage>=12)label(459,539,14,O,1,paid==350?"Shared room    /    Rs 350":paid==580?"Private room    /    Rs 580":"One night on credit    /    Rs 350");
  if(!g.drive&&!g.flight)label(459,575,14,T,1,"O    Play the board with friends");
  if(jobAvailable()||g.press.step==SIGNED)label(459,604,14,O,1,g.press.step==SIGNED?"J    Your photograph":runningJob()?"J    Trip details":"J    New job from Madras Press");
  label(459,628,12,W,0,"P    or    ESC     Close");
 }else if(g.flight>0){
  if(!hideHUD){
   rect(0,0,1280,54,0x07111c,1);rect(0,653,1280,67,0x07111c,1);
   label(36,18,15,T,1,"AIRBORNE    /    SATURDAY");label(36,675,18,W,1,cities[g.index]);
   center(676,16,W,0,g.flight>13?"Chennai falls away below the wings.":g.flight>5?"Same table. Sunday. Eight.":"The cabin lights come back on.");
   label(1012,677,14,O,1,"V   View      E   Skip flight");
  }
 }else if(mapOpen){
  if(!g.zone)streetmap(1);
  else{
   rect(0,0,1280,720,K,.973f);
   label(50,48,19,T,1,districtName());label(50,98,24,W,1,objective());label(1060,48,16,O,1,"M     Close");
   float z=g.zone>=ROOM?30:13;
   rect(640-(g.zone>=ROOM?7.3f:11)*z,360-(g.zone>=ROOM?9:21)*z,(g.zone>=ROOM?14.6f:22)*z,(g.zone>=ROOM?18:42)*z,0x425560,1);
   for(int j=-42;j<=42;j++)for(int k=-22;k<=22;k++){
    float x=k*.5f,y=j*.5f;
    if(g.zone>=ROOM&&(ab(x)>7.3f||ab(y)>9))continue;
    if(interiorSolid(x,y,.2f))rect(640+x*z-z*.25f,360-y*z-z*.25f,z*.51f,z*.51f,0x273847,1);
   }
   mapPath(640,360,z,350,930,75,640);
   if(g.stage==11)mapdot(640-navPlan.x*z,360-navPlan.y*z,7,O);
   mapdot(640+p->x*z,360-p->y*z,7,T);
   label(50,568,15,T,1,"Mint     /     You");label(50,597,15,O,1,"Gold     /     Current stop");
   if(g.stage==10)label(50,236,16,W,0,"Walk around either end of the baggage belt.");
   if(g.stage==11){label(50,266,16,W,0,"Left    /    Shared room    Rs 350");label(50,298,16,W,0,"Right    /    Private room    Rs 580");}
  }
 }else if(talk>=0){
  rect(0,0,1280,61,0x050b14,.94f);rect(0,558,1280,162,K,.95f);
  center(582,15,O,1,talk==21?"The old ledger":talk==22?"The dedication":talk==19?"Mani's last shift":tasks[talk]);
  const char *line=dialogue(talk,lineNo);
  center(617,label(0,0,21,0,0,line)>1190?17:21,W,0,line);
  sprintf(b,"%d / 3          E    Continue       F4    Auto %s       K    Skip",lineNo+1,autoLines?"on":"off");
  center(674,15,T,1,choosingGift()?"1    Thank you for keeping our seats          2    Four cups next Sunday":b);
 }else if(!hideHUD){
  rect(27,26,408,74,K,.85f);rect(27,26,4,74,O,1);
  label(49,39,14,O,1,g.zone||sh<0?districtName():place[sh]);
  label(49,63,label(0,0,18,0,1,objective())>372?16:18,W,1,objective());
  rect(1001,26,251,74,K,.84f);
  int minutes=(int)(wrap(g.time,24)*60);
  sprintf(b,"%02d:%02d     %d C    %s",minutes/60,minutes%60,(int)(26+heat*8-storm*3+(g.weather==3?7:0)),g.zone?"Inside":storm>.5?"Rain":g.weather==3?"Heatwave":"Clear");
  label(1018,40,16,W,1,b);
  sprintf(b,"%s    /    Rs %d",names[g.index],p->money);label(1018,67,15,O,1,b);
  guidanceUI();
  rect(26,608,264,87,K,.86f);label(43,620,14,T,1,p->coat?"RAINCOAT":"CONDITION");
  float stats[]={p->health,p->energy,p->food,p->water};
  const char *titles[]={"Health","Energy","Food","Water"};
  for(int j=0;j<4;j++){int x=43+60*j;label(x,646,13,W,0,titles[j]);rect(x,671,48,4,0x6a767c,1);rect(x,671,stats[j]*.48f,4,stats[j]>25?T:O,1);}
  if(noticeTime>0)block(g.stage==4?231:g.press.step==IN_CAR||g.last.part==2?216:166,16,O,notice);
  const char*s=0;
  if(g.drive){sprintf(b,"F   Exit    /    Space   Brake    /    Y   Wipers %s    /    %d km/h",bladeSetting==RAPID?"high":bladeSetting==PARK?"off":"auto",(int)(ab(g.auto3.vel)*3.6f));s=b;}
  else if(sitting>=0)s="E   Stand up";
  else if(nearGuest())s="E   Speak to Meera     /     P then J   Photo";
  else if(targetNear())s=g.stage==2?"E   Pay Rs 1,500 each":g.stage==4?"E   Pick up photo":g.stage==5?"E   Check in":g.stage==6?"E   Show passes":g.stage==8?"E   Board flight":g.stage==9?"E   Collect suitcase":g.stage==10?"E   Take company cab":g.stage==11?(p->x<0?"E   Shared room   /   Rs 350":"E   Private room   /   Rs 580"):g.stage==12?"E   Answer group call       G   Let it ring":"E   Talk";
  else if(g.zone)s=g.stage==11?"Shared room on the left   /   Private room on the right":g.stage==8?"Switch with 1, 2 or 3 to choose whose arrival you play":g.stage==10?"Walk around the end of the belt to reach the exit":0;
  else if(sh>=0){sprintf(b,"E   %s",action[sh]);s=b;}
  else if(canDrive())s=nearestCar()->type==5?"F   Drive the roadster":nearestCar()->type?"F   Drive the hatchback":"F   Drive the auto";
  else if(npcNear()>=0)s="E   Talk to passer-by";
  else if(benchNear()>=0)s="E   Sit and rest";
  if(g.stage==13&&g.zone==ROOM&&targetNear())s="E    Sleep and go to work";
  if(!g.drive&&g.stage==19&&targetNear())s=g.last.part==1?"E    Collect the ledger":g.last.part==2?"E    Bind the book":"E    Give Mani his book";
  if(g.stage==17&&targetNear())s="E    Present findings";
  if(runningJob()){
   if(g.press.step==IN_CAR){
    if(g.press.seconds>0)sprintf(b,"Evening edition    /    %d s",(int)(g.press.seconds+.999f));
    else sprintf(b,"Regular edition    /    Rs 160");
    rect(27,104,408,42,K,.86f);label(49,116,16,T,1,b);
    s=parkedForJob()?"E    Let Meera out":"Drive south    /    Space   Brake by the gold marker";
   }else if(g.press.step==PICKUP&&inRoadster())s=parkedForJob()?"E    Pick up Meera":"Stop beside Meera at the gold pin";
   else if(g.press.step==AT_SEA)s=g.drive?"F    Leave the car":"E    Camera    /    Face Meera with the sea behind her";
  }
  if(g.drive&&!runningJob())s="F   Exit";
  if(s){
   if(g.drive&&!runningJob()){
    int speed=(int)(ab(g.auto3.vel)*3.6f+.5f);
    rect(1000,502,250,73,K,.88f);rect(1000,502,4,73,T,1);
    sprintf(b,"%d",speed);label(1021,516,35,W,1,b);
    label(1083,535,14,T,1,"km/h");
    label(1141,515,14,W,1,g.auto3.vel<-.2f?"R":speed?"D":"N");
    label(1141,540,13,T,0,bladeSetting==RAPID?"Wipers high":bladeSetting==PARK?"Wipers off":"Wipers auto");
   }else block(547,17,W,s);
  }
  if(!g.zone)streetmap(0);
  if(g.stage==4){

   rect(26,104,409,60,K,.9f);
   label(49,114,15,T,1,"Space   Climb the deck   /   Stairs on right");
   if(g.timer>0){sprintf(b,"Rain in %d s",(int)(g.timer+1));label(49,138,14,O,1,b);}
   else label(49,138,14,W,1,"The print is wet. You can still save it.");
  }
  if(g.stage==13&&g.zone){
   block(174,18,W,morningPlan[g.index]);
   block(219,16,T,g.missed?"Missed call. Your friends are waiting.":"Promise kept. The board is open.");
   if(!targetNear())block(524,16,O,"O   Board   /   E at the front door for your first shift");
  }
  if(g.stage==18){
   if(g.zone==WORK){
    block(160,20,W,outcomeText());sprintf(b,"Rs %d paid    /    %d of 3 shifts complete",g.bonus,completed());block(207,17,T,b);
   }
   if(completed()<3){
    sprintf(b,"Other flights    %s    %s    %s",g.wages[0]?"":"1  Rohit",g.wages[1]?"":"2  Amal",g.wages[2]?"":"3  Gopal");
    if(!g.drive)block(479,17,T,b);
    if(g.zone==WORK)block(528,15,W,"J   Free roam     /     P   Group record     /     O   Board");
   }else block(515,18,O,"J    Six months later   /   Meet at Mani's");
  }
  if(g.stage==20&&!runningJob()&&cutTime<=0&&sh==3)block(490,15,T,"Story complete     /     P   Group record     /     O   Play together");
  if(cutTime>0){
   rect(0,273,1280,138,K,sat(cutTime*3)*.87f);
   center(300,15,T,1,g.stage==19?"SIX MONTHS LATER":g.stage==20?"FRIENDS":g.stage==14?"MONDAY   /   FIRST SHIFT":g.stage==13?"CALL ENDED":g.zone==ROOM?(g.stage==11?"SATURDAY   /   FIRST NIGHT":"SUNDAY   /   THE PROMISE"):g.zone==ARRIVALS?"ARRIVALS":"CHENNAI");
   center(333,31,W,1,g.stage==20?"Same table. Sunday. Eight.":g.stage==19?"Chennai   /   Mani's last shift":g.stage==13?"Sunday at Eight":g.stage==5?"One hour later   /   Departures":g.stage==12?"The next evening   /   20:00":g.zone?cities[g.index]:"Beach Road");
  }
  if(p->mud>.05f||p->soaked>.08f){
   sprintf(b,"Wet %d%%    Dirt %d%%",(int)(p->soaked*100),(int)(p->mud*100));
   rect(26,576,264,32,K,.88f);label(43,584,14,O,1,b);
  }
  if(help&&g.drive){
   rect(828,586,423,108,K,.86f);
   label(843,599,14,W,0,"W  Accelerate     S  Reverse     A / D  Steer");
   label(843,621,14,W,0,"Space  Brake     V  View     Y  Wipers     F9  Camera");
   label(843,643,14,W,0,g.press.step==IN_CAR?"E  Drop off    P then J  Trip details":"F  Exit when stopped     P  Phone");
   label(843,666,13,O,1,"H Tips    F6 HUD    F7 Portrait    Esc Pause");
  }else if(help){
   rect(828,586,423,108,K,.86f);
   label(843,599,14,W,0,"Shift  Run     Space  Jump or climb     V  View     Q  Side");
   label(843,621,14,W,0,"E  Use   1-3  Friends   P  Phone   F  Drive   M  Map");
   label(843,643,14,W,0,"I  Car    R  Weather    C  Coat    U  Step clear");
   label(843,666,12,O,1,"O Board    H Tips    F6 HUD    F7 Portrait    Esc Pause");
  }
 }
 if(boardingCut>0&&!pauseGame)rect(0,0,1280,720,K,sat(boardingCut*3.4f));
 BindVertexArray(uiVao);BindBuffer(34962,uiBuf);BufferData(34962,(Q)pointsN*sizeof(Glyph),points,35040);
 useProgram(ui);Uniform1i(loc("photo"),5);if(phone&&jobCard)bindProof();Enable(3042);DrawArrays(4,0,pointsN);Disable(3042);
}
