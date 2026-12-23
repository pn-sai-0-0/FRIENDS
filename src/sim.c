/* FRIENDS, Sunday at Eight development build. Shared game simulation, metres and seconds. */
#include "assets.h"
typedef unsigned int U;
typedef unsigned char B;
typedef unsigned long long Q;
#define PI 3.14159265f
#define TAU 6.28318531f
#define COUNT(x) ((int)(sizeof(x)/sizeof((x)[0])))
extern double sin(double),cos(double),sqrt(double),exp(double),atan2(double,double),floor(double),tan(double);
extern int sprintf(char*,const char*,...);
static float sn(float t){return (float)sin(t);}
static float cs(float t){return (float)cos(t);}
static float ab(float t){return t<0?-t:t;}
static float minf(float a,float b){return a<b?a:b;}
static float maxf(float a,float b){return a>b?a:b;}
static float bound(float a,float b,float c){return minf(c,maxf(a,b));}
static float mix(float a,float b,float k){return a+(b-a)*k;}
static float sat(float a){return bound(a,0,1);}
static float length2(float x,float y){return (float)sqrt(x*x+y*y);}
static float wrap(float a,float b){return a-(float)floor(a/b)*b;}
static float turn(float a,float b,float cap){return a+bound(wrap(b-a+PI,TAU)-PI,-cap,cap);}
static float coast(float y){float h=maxf(0,-y-46);return -.0055f*h*h;}
static float coastSlope(float y){return .011f*maxf(0,-y-46);}
static int inRect(float x,float y,float z,float r){
 if(y< -32&&(x-coast(y)< -7.01f+r||x-coast(y)>8.24f-r||y< -118.21f+r))return 1;
 for(int i=0;i<COUNT(barriers);i++){
  const float* b=barriers[i];
  if(x>b[0]-r&&x<b[2]+r&&y>b[1]-r&&y<b[3]+r&&z<b[4])return 1;
 }
 return 0;
}
static int shop(float x,float y){
 if(ab(x)<7.46f||ab(y)>31.5f)return -1;
 return (int)minf(6,(float)floor((y+31.5f)/9))+(x>0?7:0);
}
static float floorZ(float x,float y){return y>=34?.09f:ab(x-coast(y))>4.28f?.137f:0;}
static const char* names[]={"Rohit","Amal","Gopal"};
static const char* place[]={"Anbu Stores","Kavi Cinemas","The clinic","Mani's tea stall","Lotus Pharmacy","Flower Market","Madras Press","The Book Club","Little Tailors","Idli & Dosa","Sea View Lodge","Cycle Works","Fruit Market","Sunrise Travels"};
static const char* action[]={"Buy water  /  Rs 15","Buy a cinema ticket  /  Rs 80","Consult the doctor  /  Rs 200","Order filter coffee  /  Rs 25","Fill a prescription  /  Rs 80","Buy jasmine  /  Rs 30","Print a photo  /  Rs 10","Read the visitors' book","Change shirt  /  Rs 90","Eat a dosa  /  Rs 60","Sleep and shower  /  Rs 180","Ask about the street","Buy fresh fruit  /  Rs 30","Ask about flights"};
static int cost[]={15,80,200,25,80,30,10,0,90,60,180,0,30,0};
static const char* result[]={"Cold water. Just what you needed.","An hour at the movies. Your friends saved you a seat.","Prescription ready. Take it to Lotus Pharmacy.","Two sugars, as usual. A little energy restored.","Treatment collected. Take it easy in the heat.","Jasmine for the rear-view mirror.","One more print for the wall at home.","Someone wrote: Same table. Next Sunday. No excuses.","Fresh shirt. New colour, same old backpack.","Crisp dosa and chutney. Ready to go.","Eight hours later. Rested, clean and ready.","Try the parked auto outside the clinic. Press F.","Mangoes for the walk to the beach.","Check-in closes 45 minutes before your flight."};
static const char* chat[]={"The tea stall is opposite Sea View Lodge.","Look both ways. The autos turn back by the sea.","The cook down at Idli & Dosa knows my order by heart.","The pharmacy is just north of the tea stall.","Walk all the way north for the sea breeze.","My last day of college was ten years ago. Feels like yesterday."};
typedef struct {float x,y,a,speed,gait,swing,lean,energy,water,food,health,clean,stress;int money,coat,rx,outfit;float soaked,mud;float stains[7],wetPart[7],z,vz,climb,tx,ty,tz,ox,oy,oz,land;} Person;
typedef struct {float x,y,a,vel,spin,path;int type;} Car;
typedef struct {U seed;int owner[36],at[3],cash[3],turn,decision,d1,d2,income,rent,bonus;} Board;
typedef struct {int step,peek,tries;float elapsed,x,y,yaw,pitch;} Beginning;
typedef struct {int step,owner,onTime;float seconds;U proof;} PressJob;
typedef struct {int part,dedication,late;float remaining;} Reunion;
typedef struct {
 Board board;
 int wages[3],rooms[3],calls[3];
 float gateTime,gateHours;
 int success,bonus,zone,rent,missed,trust,photoLost;float timer,flight;
 int magic,index,stage,view,weather,drive;
 Person p[3];Car auto3,parked;
 float time,hours,wet,zoom,yaw,pitch,fov,shoulder;
 Car roadster;Beginning begin;int playedOpening,promise;PressJob press;Reunion last;
} Save;
static Save g;
enum {WALKERS=22};
static Person walkers[WALKERS];
static Car traffic[8],shore[3];
static Car* streetCar(int n){
 if(n<8)return &traffic[n];
 return n==8?&g.auto3:n==9?&g.parked:n==10?&g.roadster:shore+n-11;
}
static int goodVehicle(const Car*c){
 return (c->type==0||c->type==2||c->type==5)&&c->y> -118&&c->y<35&&ab(c->x-coast(c->y))<5;
}
static void seasidePlace(Car*);
static int dir[WALKERS],talk=-1,lineNo,pauseGame=1,started,help=1,muted,sitting=-1,quitFlag,dirty;
static float cooldown[WALKERS],followDist=3.8f,viewBlend=0,clockT,noticeTime,carLook,ground,skyDay,storm,heat;
static float benches[][2]={{-5,12},{5,-5},{5,21},{-5,-17},{5,3}};
static const char *notice="";
static B key[256];
static void saveGame(void);
static void sound(int);
static Person* player(void){return &g.p[g.index];}
static void notify(const char *s){notice=s;noticeTime=3.6f;}
static float gaze[WALKERS],memory[WALKERS],silence;
static int reactions[WALKERS],speaker=-1,mapOpen,complaints;
static float vx,vy,lineBegan;
static int superSample=1,tracking,closeLens;
static int shades[3];
static int journal,autoLines,confirmStory;
static int pin=-1,mapCursor=-1;
static int choosingGift(void){return talk==22&&lineNo==2;}
static float lineTime(void);

static int facingMode,inspectCar=-1,inspectView;
static float handTurn;
static float viewTurn,viewLift,mouseGain=.00238f,playerFace,stainTimer;
typedef struct {float x,y,life,speed;int muddy;} Plume;
static Plume splash[12];
static void district(void);
enum {TV=1,TO_TABLE,BUY_IN,ROLL_ONE,ROLL_TWO,ROLL_THREE,IMAGINE,EXAM,ANSWER,HAND_IN,MARKS,OFFER_R,OFFER_A,OFFER_G,LEAVE,BACK_HOME,REMEMBER,DECIDE_HOME,ANSWER_HOME};
static float dist(Person*,float,float);
#include "monsoon.h"
#include "work.h"
#include "journey.h"
#include "rain_posture.h"
#include "business.h"
#include "stride.h"
static float poolAt(float y){return ab(wrap(y+7.f,14.f)-7.f);}
/* Regions: left/right shoe, left/right shin, left/right thigh, torso. */
static void stain(Person *p,int region,float amount){p->stains[region]=sat(p->stains[region]+amount);p->mud=maxf(p->mud,p->stains[region]);}
static void rinse(Person *p,float amount){for(int k=0;k<7;k++)p->stains[k]=maxf(0,p->stains[k]-amount);p->mud=maxf(0,p->mud-amount);}
static void clearStains(Person *p){p->mud=0;for(int k=0;k<7;k++)p->stains[k]=p->wetPart[k]=0;}
/* Existing street is paved; only designated exposed soil beds collect mud. */
static int soilAt(float x,float y){return ab(x)>6.7f&&ab(x)<7.1f&&ab(y+18)<1.4f;}
static void wetLimb(Person*p,int k,float amount){p->wetPart[k]=sat(p->wetPart[k]+amount);}
static void footContact(Person *p,float distance){
 if(g.zone||distance<=0||g.wet<=.4f||p->vz!=0||p->climb>0||p->z>.2f)return;
 int id=p==&g.p[1]?1:p==&g.p[2]?2:0;
 float scale=modelScale(id),s=sn(p->a),c=cs(p->a);
 for(int j=0;j<2;j++){
  StepPose f=shoeStep(id,j,scale,p->gait,p->speed,p->swing);
  if(!f.contact)continue;
  int foot=1-j;
  float side=(foot?.09f:-.09f)*scale*breadth[id];
  float along=(f.forward+.057f)*scale;
  float x=p->x+side*c+along*s,y=p->y-side*s+along*c;
  if(soilAt(x,y)||(ab(ab(x)-3.38f)<.44f&&ab(y+14)<1)){
   stain(p,foot,distance*1.9f*g.wet);wetLimb(p,foot,distance*1.65f);
   if(p->speed>3.15f)stain(p,foot+2,distance*.47f*g.wet);
  }else if(ab(x-coast(y))<4.16f&&poolAt(y)<.92f)wetLimb(p,foot,distance*1.2f);
 }
}
static void spray(int which,Car* c,float dt){
 Plume* plume=&splash[which];plume->life=maxf(0,plume->life-dt);
 if(ab(c->vel)<3.18f||g.wet<.39f||poolAt(c->y)>.9f||plume->life>0)return;
 *plume=(Plume){c->x,c->y,.6f,ab(c->vel),soilAt(c->x,c->y) || (ab(c->x)>2.85f && ab(c->y+14)<1.0f)};
 for(int j=0;j<3+WALKERS;j++){
  if(j==g.index&&g.drive)continue;
  Person* q=j<3?g.p+j:walkers+j-3;
  float dx=ab(q->x-c->x),dy=ab(q->y-c->y);
  if(shop(q->x,q->y)>=0||dx<.72f||dx>.98f+minf(4.72f,ab(c->vel)*.82f)||dy>1.58f)continue;
  q->soaked=sat(q->soaked+.64f);int side=(c->x-q->x)*cs(q->a)-(c->y-q->y)*sn(q->a)>0?1:0;
  wetLimb(q,side,.83f);wetLimb(q,side+2,.64f);
  if(ab(c->vel)>5)wetLimb(q,side+4,.44f);
  if(ab(c->vel)>7.25f&&dx<2.4f)wetLimb(q,6,.25f);
  if(plume->muddy){stain(q,side,.66f);stain(q,side+2,.32f);if(ab(c->vel)>5)stain(q,side+4,.18f);if(ab(c->vel)>7.25f&&dx<2.4f)stain(q,6,.12f);}
  if(j<3)q->clean=maxf(0,q->clean-(plume->muddy?15:6));
  if(j==g.index&&stainTimer<0){
   playerFace=3;stainTimer=6;notify("Splashed! Wash up at Sea View Lodge.");sound(3);
  }else if(j>=3&&silence<=0&&dist(player(),q->x,q->y)<8.4f&&memory[j-3]<=0){
   int n=j-3;speaker=n;cooldown[n]=3.4f;silence=3.8f;memory[n]=8;complaints++;
   notify(which==8?"Hey! Slow down! You soaked my shirt!":"Ayyo, my clean clothes! Watch those puddles!");sound(3);
  }
 }
}
#include "promenade.h"
static void district(void){
 bladeSetting=SENSE_RAIN;bladeHz=stroke=0;
 promenadeCrowd(0,1);
 for(int j=0;j<3;j++){
  Car c={0};c.path=23.4f+j*46.f;c.type=((int[]){1,5,3})[j];c.vel=4.62f;seasidePlace(&c);shore[j]=c;
 }
 silence=0;speaker=-1;noticeTime=0;viewTurn=viewLift=playerFace=stainTimer=vx=vy=0;
 for(int i=0;i<12;i++)splash[i].life=0;
 for(int i=0;i<WALKERS;i++){reactions[i]=0;memory[i]=gaze[i]=0;}
 for(int i=0;i<12;i++){
  Person p={0};dir[i]=(i%2?1:-1);p.x=(i<6?-1:1)*(dir[i]==1?5.74f:6.52f);p.y=-25+(i%6)*10+(i>=6?3:0);
  p.a=dir[i]==1?0:PI;walkers[i]=p;cooldown[i]=0;
 }
 for(int i=0;i<8;i++){Car c={0};c.path=16.2f*i+7;c.vel=4.1f;c.type=((int[]){2,3,0,5,1,4,2,0})[i];traffic[i]=c;}
}
static void fresh(void){
 Save a={0};g=a;g.magic=0x5150534;g.roadster=(Car){3.23f,-39,PI,0,0,0,5};g.time=16.87f;g.zoom=3.84f;g.pitch=-.105f;g.fov=66;g.shoulder=.49f;g.wet=.76f;
 for(int i=0;i<3;i++){
  Person *p=&g.p[i];p->energy=90-i*6;p->water=87;p->food=89;p->health=100;p->clean=97;p->money=2250;
  p->x=i?-9.4f:-5.465f;p->z=.137f;p->y=i?(i==1?1.22f:-1.22f):-10;p->a=i?1.58f:0;
 }
 g.auto3.x=-3.32f;g.auto3.y=-6.2f;g.auto3.a=0;g.parked=(Car){3.32f,8.25f,PI,0,0,0,2};
 for(int j=0;j<3+WALKERS;j++)guardPose[j]=0;
 journal=confirmStory=0;pin=mapCursor=-1;mapOpen=0;closeLens=shades[0]=shades[1]=shades[2]=0;tracking=0;handTurn=0;inspectCar=-1;inspectView=0;
 decision=boardOpen=phone=hideHUD=facingMode=0;boardingCut=0;resetGuest();viewfinder=exposePrint=jobCard=0;cutTime=0;district();talk=sitting=-1;ground=player()->z;started=0;dirty=1;viewBlend=0;followDist=3.86f;storm=0;
}
#include "opening.h"
static int valid(Save *s){
 Reunion l=s->last;
 if(l.part<0||l.part>3||l.late<0||l.late>1||l.dedication<0||l.dedication>2||!(l.remaining>=0&&l.remaining<=42.01f))return 0;
 if((l.part&&s->stage<19)||(s->stage==20&&l.part&&l.part!=3)||(l.part==3)!=(l.dedication>0))return 0;
 PressJob job=s->press;
 if(job.step<0||job.step>SIGNED||job.owner<0||job.owner>=3||job.onTime<0||job.onTime>1||!(job.seconds>=0&&job.seconds<=24.01f))return 0;
 if(job.step>=PICKUP&&job.step<SIGNED&&(s->index!=job.owner||s->zone||s->begin.step||(s->stage>3&&s->stage!=20)))return 0;
 if(job.step==IN_CAR&&(!s->drive||s->auto3.type!=5))return 0;
 if(job.step!=SIGNED&&job.proof)return 0;
 Beginning b=s->begin;
 if(s->playedOpening<0||s->playedOpening>1||s->promise<0||s->promise>2)return 0;
 if(s->promise&&(!s->playedOpening||s->stage!=20))return 0;
 if(b.step>=BACK_HOME&&(s->stage!=20||!s->playedOpening||s->drive||s->zone))return 0;
 if(b.step==ANSWER_HOME&&!s->promise)return 0;
 if(b.step<0||b.step>ANSWER_HOME||b.peek<0||b.peek>1||b.tries<0||b.tries>1)return 0;
 if(b.step&&b.step<=LEAVE&&(!(ab(b.x)<2.6f&&ab(b.y)<3.f&&ab(b.pitch)<1.3f&&ab(b.yaw)<4&&b.elapsed>=0&&b.elapsed<=120)||s->zone||s->stage||s->drive))return 0;
 if(b.step&&!(b.elapsed>=0&&b.elapsed<=120))return 0;
 if(s->board.decision&&(s->board.turn>=36||!s->board.seed))return 0;
 if((s->board.turn||s->board.decision)&&!(s->board.d1>=1&&s->board.d1<=6&&s->board.d2>=1&&s->board.d2<=6))return 0;
 if(b.step>=ROLL_ONE&&b.step<=LEAVE&&(!s->board.seed||s->board.turn!=(b.step<=IMAGINE?b.step-ROLL_ONE:3)))return 0;
 if(s->board.turn<0||s->board.turn>36||s->board.decision<0||s->board.decision>2)return 0;
 for(int i=0;i<36;i++)if(s->board.owner[i]<0||s->board.owner[i]>3)return 0;
 for(int i=0;i<3;i++)if(s->board.at[i]<0||s->board.at[i]>=36||s->board.cash[i]< -100000||s->board.cash[i]>1000000)return 0;
 if(!goodVehicle(&s->auto3)||!goodVehicle(&s->parked)||!goodVehicle(&s->roadster)||s->auto3.type==s->parked.type||s->auto3.type==s->roadster.type||s->parked.type==s->roadster.type)return 0;
 if(s->zone<0||s->zone>4||s->flight<0||s->flight>20||s->magic!=0x5150534||s->index<0||s->index>2||s->stage<0||s->stage>20||s->weather<0||s->weather>3||s->drive<0||s->drive>1)return 0;
 for(int i=0;i<3;i++){
  if(s->wages[i]!=0&&s->wages[i]!=200&&s->wages[i]!=450)return 0;
  if(s->rooms[i]!=0&&s->rooms[i]!=350&&s->rooms[i]!=580)return 0;
  if(s->calls[i]<-1||s->calls[i]>1)return 0;
 }
 if(s->stage>=19&&(s->zone!=STREET||!s->wages[0]||!s->wages[1]||!s->wages[2]))return 0;
 if(s->stage==18&&!s->wages[s->index])return 0;
 if(s->stage>=9&&s->stage<=17&&s->wages[s->index])return 0;
 if(s->board.rent&&s->board.decision&&s->board.owner[s->board.at[s->board.turn%3]]==0)return 0;
 if(s->stage>=14&&s->stage<=17&&s->zone!=WORK)return 0;
 if((s->stage==13&&s->zone!=ROOM)||(s->stage==18&&s->zone!=WORK&&s->zone!=STREET))return 0;
 if((s->flight>0&&s->stage!=9)||s->view<0||s->view>1||(s->drive&&s->zone))return 0;
 if((s->stage<=4&&s->zone!=STREET)||(s->stage>=5&&s->stage<=8&&s->zone!=DEPARTURES)||(s->stage>=9&&s->stage<=10&&s->zone!=ARRIVALS)||(s->stage>=11&&s->stage<=12&&s->zone!=ROOM))return 0;
 if(!(s->zoom>=1.45f&&s->zoom<=6&&s->time>0&&s->time<1e7f&&ab(s->pitch)<1.31f&&ab(s->yaw)<1000&&s->fov>=60&&s->fov<=108))return 0;
 for(int j=0;j<3;j++){Person p=s->p[j];if(!(ab(p.x-coast(p.y))<15&&p.y> -119&&p.y<38&&p.z>=-.1f&&p.z<4&&p.money>=0&&p.money<=3000&&ab(p.a)<1000&&p.outfit>=0&&p.outfit<4))return 0;}
 return 1;
}
static void climate(float dt,int sleeping,int run){
 float e=sn((g.time-6)*PI/12);skyDay=sat((e+.16f)*3.3f);
 float target=g.weather==2?1:g.weather==0?sat((g.hours-.52f)*3)*sat((3.1f-g.hours)*2):0;
 if(g.weather==0&&g.hours>=3.1f)target=sat((sn(g.time*1.54f)-.43f)*2.2f);
 storm=mix(storm,target,sat(116*dt));heat=sat(e*.66f+(g.weather==3?1.f:0)-storm*.5f);
 g.wet=sat(g.wet+(storm*2.8f-.27f)*dt);g.time+=dt;g.hours+=dt;
 for(int i=0;i<3;i++){
  if(g.zone>=ARRIVALS&&g.index!=i)continue;
  Person *p=&g.p[i];int rest=sleeping==i,inside=g.zone||rest||shop(p->x,p->y)>=0;
  float effort=(i==g.index&&run?1:0),hot=inside?0:heat*(1+p->coat*.86f);
  int cover=inside||rainExposure(i,6)==0;
  p->soaked=bound(p->soaked+dt*(cover?-1.9f:storm*(p->coat?.86f:4.4f)-.52f-hot),0,1);
  for(int j=0;j<7;j++){
   float shelter=inside?0:rainExposure(i,j);
   float exposed=shelter*storm*(p->coat&&j>=4?.03f:1.f);
   p->wetPart[j]=bound(p->wetPart[j]+dt*(exposed*4-(shelter==0?1.7f:.47f+hot)),0,1);
   p->stains[j]=maxf(0,p->stains[j]-exposed*dt*2.4f);
  }
  if(!cover){p->mud=maxf(0,p->mud-dt*storm*2.4f);for(int j=0;j<7;j++)p->mud=maxf(p->mud,p->stains[j]);}
  p->water=bound(p->water-dt*(rest?1:3.5f+hot*7+effort*8),0,100);
  p->food=bound(p->food-dt*(rest?1.5f:3.9f+effort*5),0,100);
  p->energy=bound(p->energy+dt*(rest?12:-(4+hot*3+effort*10+(p->water<25?4:0))),0,100);
  p->clean=bound(p->clean-dt*(1+hot+3*effort),0,100);
  p->stress=bound(p->stress+dt*(rest?-18:(storm>.45f&&!p->coat&&!cover?15:-6)+hot*9+(p->food<20?8:0)+(p->water<20?16:0)+(p->energy<20?13:0)+(p->clean<25?6:0)),0,100);
  p->health=bound(p->health-dt*(p->stress>60?9:0),10,100);
 }
}
static void later(int n,int sleep){
 for(int j=0;j<12*n;j++)climate(1.f/12,sleep?g.index:-1,0);
 if(sleep){player()->clean=100;player()->soaked=0;clearStains(player());}
}
static float dist(Person *p,float x,float y){return length2(p->x-x,p->y-y);}
static int benchNear(void){
 for(int i=0;i<5;i++)if(dist(player(),benches[i][0],benches[i][1])<1.62f)return i;
 return -1;
}
static int npcNear(void){
 if(g.zone)return -1;
 for(int i=0;i<WALKERS;i++)if(dist(player(),walkers[i].x,walkers[i].y)<1.7f)return i;
 return -1;
}
static int targetNear(void){if(runningJob())return parkedForJob();float x,y;goal(&x,&y);if(g.stage==4)return deck(player()->x,player()->y)>.99f&&dist(player(),x,y)<1.52f&&player()->climb<=0;
 return hasTarget()&&dist(player(),x,y)<(g.stage==6?1.27f:1.97f);}
static Car *nearestCar(void){
 Car*a=&g.auto3;
 for(int i=9;i<=10;i++){
  Car*b=streetCar(i);if(dist(player(),b->x,b->y)<dist(player(),a->x,a->y))a=b;
 }
 return a;
}
static int canDrive(void){Car*a=nearestCar();return !g.zone&&dist(player(),a->x,a->y)<2.65f;}
static float lineTime(void){
 if(talk<0)return 0;
 int n=0;const char*s=dialogue(talk,lineNo);while(s[n])n++;
 return 1.42f+.063f*n;
}
static void use(void){
 Person *p=player();
 if(talk>=0){
  if(choosingGift())return;
  lineBegan=clockT;if(++lineNo>=3){
   if(talk==21){
    talk=-1;g.last.part=2;g.last.remaining=42;pin=-1;g.weather=2;
    notify("The rain is coming. Get to Madras Press.");dirty=1;saveGame();sound(2);
   }else{talk=-1;nextScene();}
  }
  return;
 }
 if(sitting>=0){sitting=-1;notify("Back on your feet");return;}
 if(pressStop())return;
 if(g.drive){notify("Stop and press F to get out");return;}
 if(p->climb>0||p->vz!=0){notify("Land first");return;}
 if(!runningJob()&&targetNear()){
  if(g.stage==17){decision=1;return;}
  if(g.stage==4&&g.timer<=0)g.photoLost=1;
  if(g.stage==11&&g.rent==0){
   int price=p->x<0?350:580;
   if(price>p->money&&p->x>0){notify("Try the shared room on the left");return;}
   g.rent=price<=p->money?price:0;p->money-=g.rent;
  }
  pin=-1;closeLens=0;
  if(g.stage==19&&g.last.part==2)g.last.late=g.last.remaining<=0;
  talk=g.stage==19&&g.last.part==1?21:g.stage==19&&g.last.part==2?22:g.stage;lineBegan=clockT;lineNo=0;sound(2);return;}
 if(g.zone){notify(g.stage==18?"P  Group chat    J  Revisit Beach Road":"Follow the gold marker");return;}
 int k=shop(p->x,p->y);
 if(k>=0){
  if(ab(p->x)<8.08f){notify("Walk inside to the counter");return;}
  if(k==4&&!p->rx){notify("Visit the clinic for a prescription first");return;}
  if(k==2&&p->rx){notify("Take the prescription to Lotus Pharmacy");return;}
  if(k==2&&p->health>=100){notify("No treatment needed today");return;}
  if(p->money-cost[k]<(g.stage<3?1500:0)){notify(g.stage<3?"Keep Rs 1,500 for your ticket":"Not enough cash");return;}
  p->money-=cost[k];
  if(k==0)p->water=100;
  if(k==1){later(1,0);p->energy=minf(100,p->energy+15);}
  if(k==2)p->rx=1;
  if(k==3){p->energy=minf(100,p->energy+9);p->water=minf(100,p->water+15);}
  if(k==4){p->health=100;p->stress=0;p->rx=0;}
  if(k==8){p->outfit=(p->outfit+1)%4;p->stains[6]=p->wetPart[6]=0;p->mud=0;for(int j=0;j<6;j++)p->mud=maxf(p->mud,p->stains[j]);}
  if(k==9)p->food=100;
  if(k==10)later(8,1);
  if(k==12){p->food=minf(100,p->food+36);p->water=minf(100,p->water+12);}
  sound(2);notify(result[k]);saveGame();return;
 }
 int i=npcNear();if(i>=0){
  static const char *portTalk[]={"Looking for Mani? Head north past the market.","They bring the boats in before the wind changes.","Watch for the bend after the press.","I come here every evening after work.","The shops by the market are still open.","That is the harbour. You can see the cranes from here."};
  cooldown[i]=4;notify(i<12?chat[i%6]:storm>.6f?"Mind the puddles. Last bus soaked me.":portTalk[(i-12)%6]);return;}
 sitting=benchNear();if(sitting>=0){p->speed=0;notify("Resting. Press E to stand.");return;}
 notify("Follow the gold marker or enter a shop");
}
static int carAt(float x,float y,Car *c,float radius){
 float dx=x-c->x,dy=y-c->y;
 return ab(dx*cs(c->a)-dy*sn(c->a))<halfWid[c->type]+radius&&ab(dy*cs(c->a)+dx*sn(c->a))<halfLen[c->type]+radius;
}
static int clear(float x,float y,Person *self){
 if(g.zone){
  if(interiorSolid(x,y,.273f))return 0;
  if(g.zone==DEPARTURES)for(int j=0;j<3;j++)if(self!=g.p+j&&dist(g.p+j,x,y)<.5f)return 0;
  return 1;
 }
 float rx,ry;if(pressSubject(&rx,&ry)&&length2(rx-x,ry-y)<.51f)return 0;
 if(self&&support(x,y)>self->z+.265f)return 0;
 if(ab(x-coast(y))>14.63f||y>36.38f||carAt(x,y,&g.roadster,.27f)||inRect(x,y,self&&self->z>.39f?.64f:.17f,.273f)||carAt(x,y,&g.parked,.27f)||carAt(x,y,&g.auto3,.27f))return 0;
 for(int j=0;j<3;j++)if(self!=g.p+j&&dist(g.p+j,x,y)<.50f)return 0;
 for(int j=0;j<WALKERS;j++)if(dist(walkers+j,x,y)<.45f)return 0;
 for(int j=0;j<8;j++)if(carAt(x,y,traffic+j,.23f))return 0;
 for(int j=0;j<3;j++)if(carAt(x,y,shore+j,.23f))return 0;
 if(length2(x-2.85f,y-32)<.5f)return 0;
 if(y>-32&&ab(ab(x)-13.31f)<.33f&&ab(wrap(y+4.5f,9)-4.5f)<.46f)return 0;
 return 1;
}
#include "pedestrian.h"
#include "merge.h"
static void vehicle(void){
 if(g.zone||player()->climb>0||player()->vz!=0)return;
 Person *p=player();Car *a=&g.auto3;
 if(talk>=0||sitting>=0)return;
 if(!g.drive){
  if(!canDrive()){notify("Auto at clinic, hatchback at Cycle Works, roadster on the coast");return;}
  Car*other=nearestCar();if(other!=a){Car c=*a;*a=*other;*other=c;}
  closeLens=tracking=0;bladeSetting=SENSE_RAIN;stroke=bladeHz=brakeLamp=0;g.drive=1;g.yaw=a->a;carLook=0;p->speed=0;p->x=a->x;p->y=a->y;
  notify("W / S   drive and reverse     A / D   steer     F   get out");
 }else{
  if(g.press.step==IN_CAR){notify("Drop Meera off with E first. P then J opens the trip.");return;}
  if(ab(a->vel)>.52f){notify("Release the controls to stop first");return;}
  for(int j=0;j<14;j++){
   float t=a->a+(j%2?1:-1)*(1.57f+.36f*(j/2)),d=j<4?1.27f:2.07f;
   float x=a->x+d*sn(t),y=a->y+d*cs(t);
   if(clear(x,y,p)){closeLens=tracking=0;g.drive=0;p->x=x;p->y=y;p->a=a->a;a->vel=0;stepMotionOff();notify("On foot");return;}
  }notify("Move to a clear spot");
 }
}
static float steeringCurve(int t,float steering,float speed){
 // Signed path curvature at the rear axle. Limit high-speed yaw and lateral load.
 float rack=t==5?.263f:t?.315f:.517f;
 float grip=mix(10.4f,7.85f,g.wet);
 return -steering/.53f*minf(rack,minf(1.66f/maxf(.1f,ab(speed)),grip/maxf(.1f,speed*speed)));
}
static void drive(float dt,float f){
 Car *c=&g.auto3;float old=c->a;
 c->vel=mix(c->vel,f*(f<0?3.9f:c->type==5?15.54f:c->type?10.4f:8.f),sat(dt*(f?2.1f:4.2f)*(1-.21f*g.wet)));
 if(c->vel>0){
  float dx=sn(c->a),dy=cs(c->a);
  for(int i=0;i<14;i++){
   if(i==8)continue;
   Car*b=streetCar(i);float u=b->x-c->x,v=b->y-c->y;
   float ahead=u*dx+v*dy,sideGap=ab(u*dy-v*dx);
   if(sideGap>halfWid[c->type]+halfWid[b->type]-.091f||ahead<0||ahead>19)continue;
   float gap=ahead-halfLen[c->type]-halfLen[b->type],cosine=cs(c->a-b->a);
   if(cosine>.73f){
    // Give a moving lead vehicle extra space. The following distance
    // grows on wet pavement, but leaves room to restart in a queue.
    float interval=mix(.97f,1.39f,g.wet);
    float leader=maxf(0,b->vel*cosine);
    float desired=1.38f+interval*minf(leader,c->vel);
    float allowed=maxf(0,leader+(gap-desired)*1.31f);
    if(allowed<c->vel)c->vel=mix(c->vel,allowed,sat(dt*13));
   }
  }
 }
 float entering=mergeLimit(c,c->vel);if(entering<c->vel){c->vel=entering;brakeLamp=.4f;}
 stopBeforeFoot(c,dt);
 if(key[32])c->vel*=maxf(0,1-dt*14);
 c->a+=dt*c->vel*steeringCurve(c->type,handTurn,c->vel);c->a=turn(0,c->a,4);
 float x=c->x+dt*c->vel*sn(c->a),y=c->y+dt*c->vel*cs(c->a);
 if(c->type){
  x+=axle[c->type]*(sn(c->a)-sn(old));y+=axle[c->type]*(cs(c->a)-cs(old));
 }
 float reach=halfLen[c->type]-halfWid[c->type];
 int safe=(y> -115.5f&&y<32.32f);
 for(int j=-1;j<=1;j++){
  float u=x+j*reach*sn(c->a),v=y+j*reach*cs(c->a);
  float slope=coastSlope(v);
  if(ab(u-coast(v))+halfWid[c->type]*(float)sqrt(1+slope*slope)>=4.22f)safe=0;
  if(carAt(u,v,&g.parked,halfWid[c->type])||carAt(u,v,&g.roadster,halfWid[c->type]))safe=0;
  for(int i=0;i<3;i++)if(carAt(u,v,shore+i,halfWid[c->type]-.036f))safe=0;
  for(int i=0;i<8;i++)if(carAt(u,v,traffic+i,halfWid[c->type]-.036f))safe=0;
 }
 if(!sweptSafe(c,x,y,old))safe=0;
 if(!safe){c->a=old;c->vel=0;}else{c->x=x;c->y=y;c->spin=wrap(c->spin+dt*c->vel/radiusWheel[c->type],TAU);}
 g.yaw=turn(g.yaw,c->a,dt*2.7f);player()->x=c->x;player()->y=c->y;
}
#define RADIUS 1.55f
#define STRAIGHT 59.f
#define TRACK (2*(STRAIGHT+PI*RADIUS))
static void route(Car *c){
 float path=wrap(c->path,TRACK),t=path;
 int back=t>=STRAIGHT+PI*RADIUS;
 if(back)t-=STRAIGHT+PI*RADIUS;
 if(t<STRAIGHT){c->x=-RADIUS;c->y=-29+t;c->a=0;}
 else{float a=(t-STRAIGHT)/RADIUS;c->x=-RADIUS*cs(a);c->y=30+RADIUS*sn(a);c->a=a;}
 if(back){c->x=-c->x;c->y=1-c->y;c->a+=PI;}
}
#include "shore.h"
#include "restore.h"
static void citizens(float dt){
 if(g.zone)return;
 coastalTraffic(dt);promenadeCrowd(dt,0);
 Person* p=player();
 for(int i=0;i<8;i++){
  Car *c=&traffic[i];route(c);
  float gap=wrap(traffic[(i+1)%8].path-c->path,TRACK)-5.4f;
  float want=minf(4.6f,maxf(0,gap*1.6f));
  if(ab(c->y-0.5f)>27)want=minf(want,2.42f);
  for(int k=0;k<3;k++){
   Person *q=&g.p[k];float dx=q->x-c->x,dy=q->y-c->y,along=sn(c->a)*dx+cs(c->a)*dy;
   // A person beside the door must not pin the entire queue. The body
   // sweep reserves .23 m on each side. Brake for the lane ahead.
   if(ab(dx*cs(c->a)-dy*sn(c->a))<halfWid[c->type]+.214f&&along>0&&along<6)want=minf(want,maxf(0,(along-3.3f)*1.7f));
  }
  for(int j=1;j<=6;j++){
   Car ahead=*c;ahead.path+=j*.65f;route(&ahead);
   if(carAt(ahead.x,ahead.y,&g.auto3,.79f)||carAt(ahead.x,ahead.y,&g.parked,.79f)||carAt(ahead.x,ahead.y,&g.roadster,.79f))want=minf(want,maxf(0,(j-3)*.93f));
   if(length2(ahead.x-2.85f,ahead.y-32)<.98f)want=0;
  }
  c->vel=mix(c->vel,want,sat(dt*(want<c->vel?11:2)));c->spin=wrap(c->spin+dt*c->vel/radiusWheel[c->type],TAU);
  c->path=wrap(c->path+dt*c->vel,TRACK);route(c);
 }
 for(int i=0;i<12;i++){
  Person *q=&walkers[i];float target=dir[i]>0?0:PI,step=1.05f+.09f*(i%4);
  if(cooldown[i]>0){cooldown[i]-=dt;step=0;target=(float)atan2(p->x-q->x,p->y-q->y);}
  else if((q->y>30&&dir[i]>0)||(q->y< -29&&dir[i]<0)){dir[i]*=-1;cooldown[i]=.6f;}
  for(int j=0;j<3;j++)if(dist(&g.p[j],q->x,q->y+dir[i]*.46f)<.58f)step=0;
  q->a=turn(q->a,target,dt*4.4f);
  if(cs(q->a-target)<.55f)step=0;
  float lane=(i<6?-1:1)*(dir[i]==1?5.79f:6.53f);
  float oldX=q->x,oldY=q->y;
  float ddx=q->x-p->x,ddy=q->y-p->y;
  float gap=length2(ddx,ddy);
  int moving=(key['W']||key['S']||key['A']||key['D'])&&talk<0&&!g.drive;
  int yield=moving&&gap<.932f&&shop(p->x,p->y)<0;
  if(yield){
   // Give a crossing player room, even during the greeting cooldown.
   float scale=(1-sat((gap-.65f)/.29f));
   if(ab(vx)>=ab(vy)){
    float up=ddy>=0?1:-1;
    if(ab(ddy)<.002f)up=dir[i];
    q->y+=up*dt*1.16f*scale;
   }else{
    float across=q->x>0?1:-1;
    lane=across*(ab(p->x)>6.15f?5.54f:6.82f);
   }
   step=0;
  }
  q->x=mix(q->x,lane,dt*3);
  q->speed=mix(q->speed,step,dt*6);
  if(!yield)q->y+=dir[i]*q->speed*dt;
  q->y=bound(q->y,-30.5f,31.3f);
  if(yield&&inRect(q->x,q->y,.17f,.206f))q->x=oldX;
  for(int j=0;j<3;j++)if(dist(&g.p[j],q->x,q->y)<.47f&&dist(&g.p[j],q->x,q->y)<dist(&g.p[j],oldX,oldY)){
   q->x=oldX;q->y=oldY;q->speed=0;if(cooldown[i]<=0){dir[i]*=-1;cooldown[i]=.59f;}
  }
  if(yield&&dt>0)q->speed=minf(1.68f,length2(q->x-oldX,q->y-oldY)/dt);
  q->swing=mix(q->swing,sat(q->speed/.98f),dt*6);q->gait=wrap(q->gait+length2(q->x-oldX,q->y-oldY)*cadence(i+3,q->speed),TAU);
 }
}
#include "movement.h"
static void press(int k){
 if(journal){
  if(k==113||k==27||k==13||k=='J')journal=0;
  return;
 }
 if(k==113&&!confirmStory&&!phone&&!boardOpen&&!decision&&inspectCar<0&&!viewfinder&&!mapOpen&&!exposePrint){
  journal=1;return;
 }
 if(talk>=0&&!pauseGame){
  if(k==115){autoLines^=1;lineBegan=clockT;return;}
  if(choosingGift()){
   if(k=='1'||k=='2'){
    g.last.part=3;g.last.dedication=k-'0';pin=-1;talk=-1;
    dirty=1;saveGame();sound(2);notify("The ledger is wrapped. Bring it to Mani.");
   }
   if(k!=27)return;
  }else if(k=='K'){
   if(talk==22){lineNo=2;lineBegan=clockT;}else{lineNo=2;use();}
   return;
  }
 }
 if(k==119){superSample^=1;notify(superSample?"4x supersampling":"Native resolution");return;}
 if(exposePrint&&k!=27)return;
 if(g.begin.step&&!pauseGame&&k!=27){openingKey(k);return;}
 if(inspectCar>=0&&!pauseGame){
  if(k==27||k=='I'){inspectCar=-1;inspectView=0;return;}
  if(k=='V')inspectView=(inspectView+1)%4;
  if(k==9)inspectCar=(inspectCar+1)%8;
  if(k==117)hideHUD=!hideHUD;
  return;
 }
 if(viewfinder&&!pauseGame){
  if(k==32){waveRequest=!waveRequest;return;}
  if(k=='E'||k==13){
   if(jobAim()==1)exposePrint=1;
   else notify("Step onto the promenade, face Meera and keep her face inside the box.");
  }
  if(k==27||k=='P')viewfinder=exposePrint=0;
  return;
 }
 if(k=='I'&&!g.zone&&talk<0&&!phone&&!mapOpen&&!pauseGame&&!boardOpen&&!g.drive){
  inspectCar=1;inspectView=0;viewTurn=viewLift=0;return;
 }
 if(decision){submitWork(k);return;}
 if(boardOpen){boardInput(k);return;}
 if(k=='O'&&talk<0&&!phone&&!mapOpen&&!pauseGame&&!g.drive&&!g.flight){
  prepareTable();return;
 }
 if(!pauseGame&&g.flight>0&&k!=27){
  if(k==13||k=='E'){g.flight=0;cutTime=1.5f;dirty=1;saveGame();}
  if(k=='V')g.view=!g.view;
  return;
 }
 if(phone){
  if(k=='J'&&(jobAvailable()||g.press.step==SIGNED)){jobCard^=1;return;}
  if(jobCard){
   if(k=='E'&&g.press.step==OFFERED){acceptJob();return;}
   if(k=='G'&&runningJob()){acceptJob();return;}
   if(k=='P'||k==27||k==13)jobCard=phone=0;
   return;
  }
  if(k=='O'&&!g.drive&&!g.flight){phone=0;prepareTable();return;}
  if(k=='P'||k==27||k==13)phone=0;
  return;
 }
 if(mapOpen){
  if(!g.zone&&!runningJob()&&(k==38||k==40||k==37||k==39)){
   int dir0=(k==38||k==37)?-1:1;
   mapCursor=(mapCursor+1+dir0+18)%18-1;
  }
  if(!g.zone&&!runningJob()&&(k==13||k==8)){
   pin=k==8?-1:mapCursor;mapOpen=0;notify(pin<0?"Story route restored":"Custom route active. M then Backspace to clear.");
  }
  if(k=='M'||k==27||k==9)mapOpen=0;
  return;
 }
 if(k==27){if(confirmStory){confirmStory=0;return;}pauseGame=!pauseGame;started=1;if(pauseGame)saveGame();return;}
 if(pauseGame){
  if(confirmStory&&k!='N')return;
  if(k==13||k==' '){confirmStory=0;pauseGame=0;started=1;}
  if(k=='N'){if(started&&!confirmStory){confirmStory=1;return;}startOpening();pauseGame=0;started=1;saveGame();}
  if(k=='X'){saveGame();quitFlag=1;}
  return;
 }
 if(k=='G'&&talk<0&&g.stage==12&&targetNear()){g.missed=1;use();return;}
 if(k=='E'||k==13){cutTime=0;use();return;}
 if(talk>=0)return;
 if(k=='P'){jobCard=0;phone=1;return;}
 if(runningJob()&&k>='1'&&k<='3'){notify("Finish or cancel the assignment before switching friends.");return;}
 if(g.stage==18&&k>='1'&&k<='3'){
  if(g.drive||sitting>=0||player()->climb>0||player()->vz!=0){notify("Stand on foot to change routes");return;}
  otherFlight(k-'1');return;
 }
 if(k=='J'&&g.zone==WORK&&g.stage==18){homecoming();return;}
 if(k=='F'){vehicle();return;}
 if(k==32){jump();return;}
 if(k==117){hideHUD=!hideHUD;return;}
 if(k=='U'){if(!g.drive)escape(player(),1);return;}
 if(g.drive&&k=='Y'){selectBlade();return;}
 if(k=='L')muted=!muted;
 if(k=='M'||k==9){mapCursor=pin;mapOpen=1;viewTurn=viewLift=0;}
 if(k==219||k==221){mouseGain=bound(mouseGain+(k==221?.00028f:-.00028f),.00085f,.004f);notify(k==219?"Lower look sensitivity":"Higher look sensitivity");}
 if(k=='H')help=!help;
 if(k=='B'){facingMode=!facingMode;notify(facingMode?"Facing mode: strafe and backpedal":"Free movement: turn and walk");}
 if(k=='Z'){
  shades[g.index]^=1;notify(shades[g.index]?"Sunglasses on":"Sunglasses off");return;
 }
 if(k==118){
  if(g.view||g.zone||sitting>=0){notify("Use the outside street view first.");return;}
  closeLens^=1;notify(closeLens?"Portrait camera    Q  Side     F7  Return":"Normal camera");return;
 }
 if(k==120&&g.drive){
  closeLens=0;
  if(g.view){notify("V returns to the outside camera first.");return;}
  tracking=(tracking+1)%3;carLook=0;
  notify(tracking==1?"Low chase camera":tracking==2?"Front tracking camera":"Standard camera");
 }
 if(k=='V'){closeLens=tracking=0;g.view=!g.view;}
 if(k=='Q')g.shoulder=-g.shoulder;
 if(k==187||k==107)g.fov=minf(108,g.fov+3);
 if(k==189||k==109)g.fov=maxf(60,g.fov-3);
 if(k=='T'&&g.press.step==IN_CAR){notify("Time passes normally during a fare.");return;}
 if(k=='T'){later(1,0);notify("One hour later");}
 if(k=='R'){g.weather=(g.weather+1)%4;notify(g.weather==0?"Automatic weather":g.weather==1?"Clear skies":g.weather==2?"Monsoon rain":"Heatwave");}
 if(k=='C'){player()->coat^=1;notify(player()->coat?"Raincoat on":"Raincoat off");}
 if(k>='1'&&k<='3'&&!g.drive&&g.zone<ARRIVALS&&g.stage!=18&&player()->climb<=0&&player()->vz==0){sitting=-1;vx=vy=viewTurn=viewLift=0;g.index=k-'1';g.yaw=player()->a;ground=player()->z;notify(names[g.index]);}
}

static void react(int i,int hit){
 static const char* bump[]={"Ayyo! Slow down a little.","Easy, friend. Watch the shoulder.","Hey! I nearly dropped my phone.","Careful! The street is wide enough for two."};
 static const char* stare[]={"Have we met somewhere?","Looking for directions?","Something on my face?","Need a hand finding the station?"};
 if(memory[i]>0||silence>0)return;
 speaker=i;
 notify(hit?(reactions[i]?"Again? Give me some space, please.":bump[i%4]):stare[i%4]);
 reactions[i]+=hit;gaze[i]=0;memory[i]=8;cooldown[i]=3.6f;silence=3.9f;
 sound(3);
}
static void tick(float dt){
 if(journal)return;
 if(boardOpen&&!pauseGame){boardSeconds=minf(5,boardSeconds+dt);return;}
 if(pauseGame||mapOpen||phone||decision||inspectCar>=0||exposePrint)return;
 advanceJob(dt);rainResponse(dt);
 if(g.begin.step){openingTick(dt);return;}
 handTurn=mix(handTurn,g.drive?.53f*(key['A']-key['D']):0,sat(dt*9));
 cutTime=maxf(0,cutTime-dt);
 if(g.flight>0){g.flight=maxf(0,g.flight-dt);dirty=1;clockT+=dt;if(g.flight==0){cutTime=2;saveGame();}return;}
 if(g.stage==4&&talk<0){g.timer=maxf(0,g.timer-dt);if(g.timer<=0)g.weather=2;}
 clockT+=dt;noticeTime-=dt;dirty=1;
 Person *p=player();citizens(dt);
 if(talk>=0){if(autoLines&&!choosingGift()&&clockT-lineBegan>=lineTime())use();return;}
 if(g.stage==19&&g.last.part==2)g.last.remaining=maxf(0,g.last.remaining-dt);
 silence-=dt;if(silence<=0)speaker=-1;
 playerFace-=dt;stainTimer-=dt;
 if(!g.zone){
 for(int i=0;i<WALKERS;i++){
  Person*q=walkers+i;
  float above=i%3==0?1-.91f*guardPose[i+3]:1;
  float rainfall=shop(q->x,q->y)<0?storm*above:0;
  q->soaked=sat(q->soaked+dt*(rainfall*.098f-.013f-.017f*heat));rinse(q,dt*rainfall*.05f);
 }
 for(int j=0;j<8;j++)spray(j,traffic+j,dt);
 if(g.drive)spray(8,&g.auto3,dt);
 for(int j=0;j<3;j++)spray(9+j,shore+j,dt);
 for(int i=0;i<WALKERS;i++){
  memory[i]-=dt;
  Person* q=walkers+i;float dx=q->x-p->x,dy=q->y-p->y,d=length2(dx,dy);
  float dot=(dx*sn(g.yaw)+dy*cs(g.yaw))/maxf(.01f,d);
  int seeing=d<4.35f&&dot>.96f&&ab(g.pitch)<.51f&&shop(p->x,p->y)<0&&!g.drive;
  gaze[i]=seeing?gaze[i]+dt:0;
  if(gaze[i]>1.85f)react(i,0);
 }
 }
 float f=key['W']-key['S'],side=key['D']-key['A'];
 float turnNow=viewTurn*sat(dt*29),liftNow=viewLift*sat(dt*29);
 viewTurn-=turnNow;viewLift-=liftNow;
 g.yaw=turn(0,g.yaw+turnNow+dt*1.91f*(key[39]-key[37]),4);
 g.pitch=bound(g.pitch+liftNow+dt*1.32f*(key[38]-key[40]),g.view?-1.12f:-.72f,g.view?.96f:.32f);
 int run=key[16]&&p->energy>17&&p->water>12;
 viewBlend=mix(viewBlend,(float)g.view,dt*13);
 for(int i=0;i<3;i++)if(i!=g.index){g.p[i].swing*=1-8*dt;g.p[i].speed=0;}
 if(g.drive){drive(dt,boardingCut>0?0:f);p->speed=0;}
 else if(p->climb>0){mantleStep(p,dt);}
 else if(sitting>=0){p->energy=bound(p->energy+dt*1.1f,0,100);p->swing=0;p->a=turn(p->a,benches[sitting][0]<0?PI/2:-PI/2,dt*4);g.yaw=turn(p->a,g.yaw,.73f);}
 else{
  escape(p,0);
  float want=(f||side)?(run?5.28f:2.14f)*(.56f+.44f*sat(minf(p->health,p->energy)/45)):0;
  float direction=want?g.yaw+(float)atan2(side,f):g.yaw;
  float target=want?(facingMode?g.yaw:direction):p->a;
  float old=p->a;
  p->a=turn(p->a,target,dt*(run?5.65f:6.68f));
  p->lean=mix(p->lean,bound((p->a-old)/dt,-4,4)*.038f,dt*6);

  want*=sat((cs(target-p->a)-.07f)*1.11f);
  p->a=turn(0,p->a,4);
  p->speed+=bound(want-p->speed,-dt*13,dt*(run?8.2f:6.9f));

  float blend=sat(dt*(want>0?11:18));
  if(p->speed<.02f){vx=0;vy=0;}
  vx=mix(vx,p->speed*sn(direction),blend);vy=mix(vy,p->speed*cs(direction),blend);
  float dx=vx*dt,dy=vy*dt,ox=p->x,oy=p->y;
  if(!g.zone)for(int i=0;i<WALKERS;i++)if(want>.8f&&dist(walkers+i,ox+dx,oy+dy)<.57f)react(i,1);
  if(clear(ox+dx,oy,p))p->x+=dx;
  if(clear(p->x,oy+dy,p))p->y+=dy;
  if(ox==p->x&&oy==p->y&&(dx||dy))slideOnCar(p,dx,dy);
  if(length2(p->x-ox,p->y-oy)<.00005f)clearCorner(p,dx,dy);
  float walked=length2(p->x-ox,p->y-oy),amount=sat(walked/(dt*1.45f)+ab(p->lean)*2);
  vertical(p,dt);
  p->swing=mix(p->swing,amount,dt*11);
  float phase=p->gait;
  float change=(facingMode&&f<0?-1:1)*walked*cadence(g.index,p->speed)+ab(p->lean)*dt*28;
  p->gait=wrap(phase+change,TAU);
  footContact(p,walked);
  float strike=phase/PI-.12f;
  if(walked>.001f&&p->vz==0&&floor(strike)!=floor(strike+change/PI))sound(1);
 }
 ground=mix(ground,g.drive?0:p->z,sat(dt*25));
 float r=storm;climate(dt/48,-1,p->speed>3&&!g.drive);
 sweep(dt);
 if(r<.52f&&storm>=.52f&&!g.zone&&!p->coat&&rainExposure(g.index,6)>0&&shop(p->x,p->y)<0)notify("Rain incoming. C puts on your raincoat.");
}
#include "guide.h"
