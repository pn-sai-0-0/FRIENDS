#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "sim.c"
static void sound(int k){(void)k;}
static void saveGame(void){}
static void steps(int n){while(n--)tick(.01f);}
static void pathCheck(void){
 guide();
 if(!navPlan.ok)fprintf(stderr,"No route from %.2f,%.2f to %.2f,%.2f at stage %d\n",player()->x,player()->y,navPlan.x,navPlan.y,g.stage);
 assert(navPlan.active&&navPlan.ok&&navPlan.metres<240);
 for(int j=1;j<navPlan.n;j++){
  Waypoint q=navPlan.path[j],a=navPlan.path[j-1];
  assert(openSquare(q.x,q.y));
  int n=8;
  for(int b=0;b<=n;b++){
   float x=mix(a.x,q.x,(float)b/n),y=mix(a.y,q.y,(float)b/n);
   if(g.zone)assert(!interiorSolid(x,y,.273f));
   else assert(!inRect(x,y,.17f,.273f));
  }
 }
}
int main(void){
 fresh();climate(0,-1,0);citizens(0);press(13);
 press('M');assert(mapOpen);for(int i=0;i<17;i++){
  press(40);assert(mapCursor==i);pathCheck();
  assert(navPlan.custom);
 }
 press(13);assert(pin==16&&!mapOpen);press('M');press(8);
 assert(!mapOpen&&pin==-1);
 puts("PASS all fourteen shop pins and three vehicles, map selection and reset");
 for(int i=0;i<18;i++){
  int zone=i<=4?STREET:i<=8?DEPARTURES:i<=10?ARRIVALS:i<=13?ROOM:WORK;
  if(g.zone!=zone)arrive(zone,0,zone==DEPARTURES?-17:zone==ARRIVALS?-15:-6.75f,0);
  g.stage=i;
  pathCheck();
  Waypoint end=navPlan.path[navPlan.n-1];
  player()->x=end.x;player()->y=end.y;
  if(!targetNear())fprintf(stderr,"Miss %d %.2f %.2f\n",i,end.x,end.y);
  assert(targetNear());
  if(i==10)assert(navPlan.metres>24);
 }
 puts("PASS doorways, deck via stairs, baggage belt detour, hotel and office route geometry for all 18 stops");
 fresh();g.stage=19;g.last.part=1;g.wages[0]=g.wages[1]=g.wages[2]=450;player()->x=10;player()->y=-27;
 press('E');assert(talk==21);press(115);steps(2450);
 assert(talk<0&&g.last.part==2&&g.last.remaining>0);
 player()->x=-10;player()->y=27;press('E');steps(2240);assert(choosingGift());
 press('K');press(13);assert(choosingGift());press('2');assert(g.last.part==3&&g.last.dedication==2);
 assert(valid(&g));press(113);Save hold=g;steps(45);assert(!memcmp(&hold,&g,sizeof g));press(27);
 puts("PASS automatic dialogue, protected dedication choice and story recap pause");
}
