#include "crew.h"
static float timeFlight(void){return 20-g.flight;}
static float takeoffZ(float t){return 3.72f+minf(1,sat((t-3)/3))*minf(1,sat((19-t)/3))*minf(29,maxf(0,minf(t-3,19-t))*5);}
static float takeoffY(float t){return t*17-146;}
static void airportWorld(int pass){
 if(g.flight>0){
  float t=timeFlight();
  draw(TERRAIN,pose(0,0,0,0,1));
  M m=pose(0,takeoffY(t),takeoffZ(t),0,1);
  m=joint(m,.133f*sat(1-ab(t-5)/2.7f)+.056f*sat(1-ab(t-18.21f)/1.77f),0);
  if(t<6||t>15)draw(GEAR,m);
  draw(FLIGHT,m);return;
 }
 if(g.zone==WORK){
  draw(OFFICE,pose(0,0,0,0,1));
  body(0,7.7f,0,PI,1,19+g.index,0,0,0,0,0,0,0,talk==14,0);
  body(-4,2.87f,0,PI,1,23,0,0,0,0,0,0,0,talk==15,0);
  body(4,2.87f,0,PI,1,29,0,0,0,0,0,0,0,talk==16,0);
 }else if(g.zone==ROOM)draw(HOME,pose(0,0,0,0,1));
 else{
  M root=pose(0,0,0,0,1);
  draw(HALL,root);draw(g.zone==ARRIVALS?ARRIVE:DEPART,root);
  for(int j=-1;j<=1;j+=2){
   M m=pose(j*39,2+j*3,3.71f,j*-.12f,1);
   draw(FLIGHT,m);draw(GEAR,m);
  }
  if(g.zone==ARRIVALS&&g.stage==9)draw(CASE,pose(.3f,-.13f,.734f,.27f,1));
  if(g.zone==DEPARTURES){
   for(int d=-1;d<=1;d+=2){
    body(d*5.52f,-7.94f,0,PI,1,d<0?22:24,0,0,0,0,0,0,0,talk==5,0);
    for(int j=0;j<3;j++)body(d*(4.06f+2*j),4,.017f,PI,1,18+j+(d==1?4:0),0,0,0,0,0,1,0,0,0);
    body(d*1.842f,-1.31f,0,PI,1,39+d,0,0,0,0,0,0,0,talk==6,0);
   }
   if(g.stage==5)draw(CASE,pose(-4.12f,-9,1.165f,.1f,1));
  }
  for(int j=0;j<6;j++){
   int d=j%2?1:-1;float a=clockT*.29f+j*2;
   float y=-14+3.8f*sn(a),x=d*(7.91f+(j/2)*.72f);
   body(x,y,0,cs(a)>0?0:PI,1,17+j,clockT*5,.76f,1,0,0,0,0,0,0);
   draw(CASE,pose(x-.419f,y,0,.12f,1));
  }
 }
 for(int i=0;i<3;i++){
  if(i!=g.index&&g.zone!=DEPARTURES)continue;
  if(i==g.index&&pass==0&&((talk<0&&(viewBlend>.82f||followDist<.45f))||talk==5||talk==6||talk==9||talk==11||talk>=12))continue;
  Person*q=g.p+i;
  body(q->x,q->y,q->z,(talk==7||talk==8)?(i==g.index?0:q->x>0?-2.25f:2.25f):q->a,1,i,q->gait,q->swing,q->speed,q->lean,g.zone!=ROOM,0,0,0,q->outfit);
 }
}
