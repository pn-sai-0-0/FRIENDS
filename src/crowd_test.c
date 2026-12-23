#define main otherTests
#include "journey_test.c"
#undef main
int main(void){
 startTest();
 float travelled[WALKERS]={0};
 for(int n=0;n<9000;n++){
  promenadeCrowd(.01f,0);
  for(int j=12;j<WALKERS;j++){
   Person*q=walkers+j;travelled[j]+=q->speed*.01f;
   assert(!inRect(q->x,q->y,.17f,.237f));
   for(int k=12;k<j;k++)assert(dist(walkers+k,q->x,q->y)>.52f);
  }
 }
 for(int j=12;j<WALKERS;j++){
  printf("%d %.2f m\n",j,travelled[j]);fflush(stdout);assert(travelled[j]>48);
  startTest();
  Person*q=walkers+j,*p=player();p->x=q->x+.67f;p->y=q->y;
  assert(npcNear()==j);press('E');assert(cooldown[j]>3&&noticeTime>0);
  assert(!clear(q->x,q->y,p));steps(220);assert(dist(p,q->x,q->y)>.47f);
 }
 puts("PASS 10 coastal pedestrians, 90 s of movement, obstacle clearance, player proximity, interactions");
}
