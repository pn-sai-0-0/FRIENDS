#define main sharedChecks
#include "journey_test.c"
#undef main
static int separated(Car a,Car b){
 float dx=b.x-a.x,dy=b.y-a.y,co=ab(cs(a.a-b.a)),si=ab(sn(a.a-b.a));
 return (ab(dx*cs(a.a)-dy*sn(a.a))>halfWid[a.type]+co*halfWid[b.type]+si*halfLen[b.type]||
  ab(dx*sn(a.a)+dy*cs(a.a))>halfLen[a.type]+co*halfLen[b.type]+si*halfWid[b.type]);
}
int main(void){
 startTest();mode=0;
 assert(move('S',-33.8f));assert(move('D',4.72f));assert(move('S',-39.1f));assert(canDrive());
 press('F');assert(g.drive&&g.auto3.type==5&&valid(&g));key['W']=1;
 for(int i=0;i<2050&&g.auto3.y> -98;i++){
  float y=g.auto3.y,offset=g.auto3.x-coast(y);
  float angle=PI+(float)atan2(.011f*maxf(.0f,-y-45.65f)+.162f*(offset-1.64f),1.f);
  float a=turn(g.auto3.a,angle,4)-g.auto3.a;
  key['A']=a<-.01f;key['D']=a>.01f;steps(1);assert(valid(&g));
 }
 key['W']=key['D']=key['A']=0;key[32]=1;steps(79);key[32]=0;
 assert(g.auto3.y< -97&&ab(g.auto3.vel)<.15f&&valid(&g));press('F');assert(!g.drive);
 Save tmp=g;fresh();g=tmp;rejoinStreet();assert(valid(&g));assert(clear(player()->x,player()->y,player()));
 press('F');assert(g.drive&&g.auto3.type==5);
 puts("PASS walk from new game, enter roadster, steer south, brake, exit, reload and re-enter");
 startTest();
 for(int i=0;i<6000;i++){
  steps(1);
  for(int j=0;j<3;j++){Car c=shore[j];assert(ab(c.x-coast(c.y))<1.61f&&c.y< -42&&c.y> -110&&c.vel>.2f);}
 }
 puts("PASS 60s traffic and turning lanes");
 startTest();g.roadster=(Car){coast(-55)-1.56f,-55,0,0,0,0,5};
 for(int j=0;j<3500;j++){
  steps(1);
  for(int k=0;k<3;k++)assert(separated(shore[k],g.roadster)||separated(g.roadster,shore[k]));
 }
 puts("PASS forward braking before a parked car");
 for(int i=0;i<14;i++)if(i<8||i>=11){
  startTest();Car spawn=*streetCar(i);
  for(int test=0;test<2;test++){
   startTest();g.drive=test;Person* p=player();p->x=spawn.x;p->y=spawn.y;p->z=0;
   if(test){g.auto3.x=spawn.x;g.auto3.y=spawn.y;g.auto3.a=spawn.a;}
   Save before=g;assert(valid(&g));assert(!trafficSpace(spawn));
   rejoinStreet();assert(!memcmp(&g,&before,sizeof g));
   for(int j=0;j<14;j++)if(j<8||j>=11)assert(trafficSpace(*streetCar(j)));
   if(!test)assert(clear(p->x,p->y,p));
  }
 }
 puts("PASS reload into 11 traffic positions on foot and driving, no change to save state");
 for(int k=0;k<WALKERS;k++){
  startTest();Person*p=player();p->x=walkers[k].x;p->y=walkers[k].y;
  rejoinStreet();for(int n=0;n<WALKERS;n++)assert(dist(walkers+n,p->x,p->y)>.5f);
 }
 puts("PASS reload alongside all 22 pedestrians");
}
