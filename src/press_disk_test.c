/* Run only in the scratch directory created by press_disk_test.sh.
   Share the desktop host's reader and writer. Stand in for Win32 file rename. */
#include <assert.h>
#include "win.c"
extern int rename(const char*,const char*),puts(const char*);
static int failReplace;
int MoveFileExA(const char *s,const char *d,U flags){
 assert(flags==9);
 return !failReplace&&!rename(s,d);
}
static void writePartial(U bytes){
 Handle f=fopen("Eight.sav","wb");assert(f);
 assert(fwrite(&g,1,sizeof(g),f)==sizeof(g));
 assert(fwrite(exposedPrint,1,bytes,f)==bytes);assert(!fclose(f));
}
int main(void){
 fresh();Car parked=g.auto3;g.auto3=g.roadster;g.roadster=parked;
 g.drive=1;g.index=2;player()->x=g.auto3.x;player()->y=g.auto3.y;
 g.press=(PressJob){IN_CAR,2,0,9.25f,0};assert(valid(&g));saveGame();assert(!dirty);
 fresh();loadGame();
 assert(valid(&g)&&g.drive&&g.auto3.type==5&&g.press.step==IN_CAR&&g.index==2&&g.press.seconds==9.25f);
 g.press.step=AT_SEA;g.press.onTime=1;g.drive=0;
 for(U i=0;i<sizeof exposedPrint;i++)exposedPrint[i]=(B)(11*i+(i/984));
 U checksum=proofSum();assert(checksum);
 exposePrint=1;finishPrint(checksum);assert(!dirty&&player()->money==2490);
 for(U i=0;i<sizeof exposedPrint;i++)exposedPrint[i]=0;
 fresh();loadGame();
 assert(valid(&g)&&g.index==2&&g.press.step==SIGNED&&g.press.proof==checksum&&checksum==proofSum());
 assert(!dirty&&player()->money==2490&&g.p[0].money==2250);
 for(U i=0;i<sizeof exposedPrint;i++)assert(exposedPrint[i]==(B)(11*i+(i/984)));
 failReplace=1;player()->money=7;dirty=1;saveGame();assert(dirty);
 failReplace=0;fresh();loadGame();assert(player()->money==2490&&g.press.proof==checksum);
 exposedPrint[137]^=2;writePartial(sizeof exposedPrint);fresh();loadGame();
 assert(valid(&g)&&!g.press.proof&&g.press.step==SIGNED&&player()->money==2490);
 exposedPrint[137]^=2;g.press.proof=checksum;writePartial(289);fresh();loadGame();
 assert(valid(&g)&&!g.press.proof&&g.press.step==SIGNED&&player()->money==2490);
 g.press=(PressJob){0};g.stage=19;g.wages[0]=g.wages[1]=g.wages[2]=450;
 for(int part=1;part<=3;part++){
  g.last=(Reunion){part,part==3?2:0,0,part==2?21.50f:0};
  assert(valid(&g));dirty=1;saveGame();fresh();loadGame();
  assert(g.stage==19&&g.last.part==part&&g.last.dedication==(part==3?2:0));
  if(part==2)assert(g.last.remaining==21.50f);
 }
 puts("PASS disk reload during book collection, timed run and return with dedication");
 puts("PASS real save file ride timer, driver identity, 960x540 RGB round trip, failed replacement, corrupt and truncated photos, protected payout");
}
