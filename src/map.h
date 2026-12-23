static void mapdot(float x,float y,float size,U c){
 for(int j=(int)-size;j<=size;j++){
  float w=(float)sqrt(maxf(0,size*size-j*j));
  rect(x-w,y+j,w*2,1.25f,c,1);
 }
}
#include "route_ui.h"
#include "coast_map.h"
static void streetmap(int big){
 if(player()->y< -31.f||runningJob()||(navPlan.active&&navPlan.y< -31.f)){coastMap(big);return;}
 Person *p=player();
 float scale=big?8.12f:5.84f,cx=big?640:1145,cy=big?378:222;
 float along=big?2:bound(p->y,-21.f,20.45f),h=big?285:99,w=big?135:105;
 float ym=cy+along*scale;
 if(big){
  rect(0,0,1280,720,0x081620,.99f);
  rect(0,0,1280,68,0x122432,1);
  label(38,17,28,W,1,"BEACH ROAD");label(288,28,13,O,1,"CHENNAI   /   DISTRICT  01");
  label(1019,24,16,T,1,"M  or  ESC    Close map");
  label(52,139,13,T,1,"WEST SIDE");label(887,139,13,T,1,"EAST SIDE");
  label(52,101,15,O,1,objective());
  mapControls();
 }else{
  rect(cx-w-3,cy-h-3,w*2+6,h*2+6,K,.91f);
  rect(cx-w-3,cy+h+3,w*2+6,28,K,.95f);
  label(cx-w+8,cy+h+9,13,T,1,"M   Map      F2   Story");
 }
 rect(cx-w,cy-h,w*2,h*2,0x374550,1);
 float top=cy-h,bot=cy+h;
 float sea=bound(ym-36.8f*scale,top,bot);
 rect(cx-w,top,2*w,sea-top,0x166580,1);
 if(big)center(72,13,T,1,"N     /     SEAFRONT");
 if(big)center(664,11,T,1,"S   /   COAST AND ROADSTER");
 rect(cx-scale*4.25f,sea,scale*8.5f,bot-sea,0x172431,1);
 for(int j=-30;j<=32;j+=3){
  float y=ym-j*scale;
  if(y>top+4&&y<bot-4)rect(cx-.8f,y-3,1.6f,6,0x768285,.86f);
 }
 int activeShop=navPlan.active?shop(navPlan.x,navPlan.y):-1;
 for(int k=0;k<14;k++){
  float side=k>=7?1:-1,x=cx+side*scale*11.36f,y=ym-((k%7)*9-27)*scale;
  float t=bound(y-4.2f*scale,top,bot),b=bound(y+4.2f*scale,top,bot);
  if(b-t<1)continue;
  U col=k==activeShop?0x995b2f:shop(p->x,p->y)==k?0x277467:0x52677a;
  rect(x-scale*3.88f,t,7.76f*scale,b-t,col,1);
  if(y>top+5&&y<bot-5)rect(cx+(side>0?7.3f:-8.18f)*scale,y-1.1f*scale,.88f*scale,2.2f*scale,0x9bafae,1);
  if(big){
   float xL=k>=7?889:52;
   label(xL,y-14,18,k==activeShop?O:W,1,place[k]);
   label(xL,y+10,13,0xbbc9cc,0,action[k]);
   rect(k>=7?776:397,y,106,1,col,1);
  }
 }
 for(int j=0;j<8;j++){
  float x=cx+traffic[j].x*scale,y=ym-traffic[j].y*scale;
  if(y>=top+6&&y<bot-6)rect(x-2.4f,y-5,5,10,0x9baab4,1);
 }
 for(int j=0;j<12;j++){
  float x=cx+walkers[j].x*scale,y=ym-walkers[j].y*scale;
  if(y>=top+4&&y<bot-4)mapdot(x,y,2.1f,W);
 }
 for(int j=0;j<3;j++){
  float x=cx+g.p[j].x*scale,y=ym-g.p[j].y*scale;
  if(j!=g.index&&y>=top+6&&y<bot-6)mapdot(x,y,4.8f,0x58b6ff);
 }
 float ax=cx+g.auto3.x*scale,ay=ym-g.auto3.y*scale;
 if(ay>=top+7&&ay<=bot-7)rect(ax-3,ay-6,7,12,0xffd34f,1);
 ay=ym-g.parked.y*scale;ax=cx+g.parked.x*scale;
 if(ay>=top+7&&ay<=bot-7)rect(ax-3,ay-6,7,12,0xffd34f,1);
 mapPath(cx,ym,scale,cx-w,cx+w,top,bot);
 float x=cx+p->x*scale,y=ym-p->y*scale;
 mapdot(x,y,7.2f,K);mapdot(x,y,4.8f,T);
 for(int j=0;j<8;j++)mapdot(x+sn(g.yaw)*(6+j),y-cs(g.yaw)*(6+j),3.6f-.4f*j,T);
 if(!big)label(cx+w-21,top+6,13,W,1,"N");
}
