/* +X is the seated person's right side, +Y forward and +Z up. */
#include "seat_dims.h"
static V minus(V a,V b){return add(a,mul(b,-1));}
static V cross3(V a,V b){return xyz(a.y*b.z-b.y*a.z,a.z*b.x-a.x*b.z,a.x*b.y-b.x*a.y);}
static V norm3(V v){return mul(v,1.f/maxf(.00001f,(float)sqrt(dot(v,v))));}
static V point(M m,V p){
 return xyz(m.v[12]+m.v[0]*p.x+m.v[4]*p.y+m.v[8]*p.z,
            m.v[13]+m.v[1]*p.x+m.v[5]*p.y+m.v[9]*p.z,
            m.v[14]+m.v[2]*p.x+m.v[6]*p.y+m.v[10]*p.z);
}
static M concat(M a,M b){
 M out=b;
 for(int k=0;k<4;k++)for(int i=0;i<3;i++)
  out.v[4*k+i]=a.v[i]*b.v[4*k]+a.v[i+4]*b.v[4*k+1]+a.v[i+8]*b.v[4*k+2]+(k==3?a.v[12+i]:0);
 return out;
}
/* Fit each existing limb from one anatomical attachment point to the next.
   A long axis in the original mesh goes from z0 to z1. */
static M fitBone(V a,V b,float x,float z0,float z1,float girth){
 V z=mul(minus(b,a),1.f/(z1-z0)),up=norm3(z);
 V y=norm3(cross3(up,ab(up.x)<.95f?xyz(1,0,0):xyz(0,1,0)));
 V X=mul(cross3(y,up),girth);y=mul(y,girth);
 V o=minus(minus(a,mul(X,x)),mul(z,z0));
 M m={{X.x,X.y,X.z,0,y.x,y.y,y.z,0,z.x,z.y,z.z,0,o.x,o.y,o.z,1}};
 return m;
}
static V kneeOrElbow(V a,V b,V pole,float upper,float lower){
 V d=minus(b,a);float len=maxf(.0001f,(float)sqrt(dot(d,d)));
 V n=mul(d,1/len);
 V side=norm3(minus(pole,mul(n,dot(n,pole))));
 float along=bound((len*len+upper*upper-lower*lower)/(2*len),0,len);
 float out=(float)sqrt(maxf(0,upper*upper-along*along));
 return add(a,add(mul(n,along),mul(side,out)));
}
typedef struct {V shoulder,elbow,palm,wrist,hip,knee,ankle;} Chain;
static M barLocal(float steer){return pose(0,.468f,0,-.67f*steer,1);}
static M wheelLocal(float steer){return bend(joint(pose(0,.489f,.310f,0,1),-.346f,0),0,2,steer,0,0);}
static V handRoot(int sign){return xyz(sign*.01498f,-.056f,-.02177f);}
static M holdWheel(int sign,float steer){
 return concat(wheelLocal(steer),pose(.144424f*sign,0,.09156f,0,1));
}
static Chain chainFor(int type,int drives,int sign,float size,float steer){
 Chain p;
 p.shoulder=xyz(sign*.212f*size,-.016f,.474f*size);
 if(drives){
  p.palm=type?point(wheelLocal(steer),xyz(sign*.144424f,0,.09156f)):point(barLocal(steer),xyz(sign*.211f,0,.308f));
 }else if(type==3&&sign==1)p.palm=xyz(.061f,.313f,.302f);
 else p.palm=xyz(sign*.091f,sign==1?.305f:.238f,.137f);
 // The hand root is behind the wheel. Only the fingers reach the far side.
 p.wrist=type&&drives?point(holdWheel(sign,steer),handRoot(sign)):p.palm;
 p.elbow=kneeOrElbow(p.shoulder,p.wrist,xyz(sign*.32f,-.51f,-1),.3f*size,.294f*size);
 p.hip=xyz(.09f*sign,0,0);
 float drop=type?minf(.44f,seats[type][2]-.121f)-.132f:.043f;
 p.ankle=xyz(.115f*sign,drives?.586f+.014f*sign:.516f,-drop);
 if(!type)p.ankle=xyz(sign*.131f,.493f,-.036f);
 p.knee=kneeOrElbow(p.hip,p.ankle,xyz(.07f*sign,.75f,1),.41f*size,.36f*size);
 // Low-slung cars use a forward footwell. Keep the knees below the wheel.
 p.knee.z=bound(p.knee.z,-.023f,type?.057f:.105f);
 p.knee.y=type?.391f*size:.343f;
 return p;
}
static void harness(M base,int side,float size){
 V dots[]={xyz(.204f*side,-.022f,.522f*size),xyz(.156f*side,.108f,.491f*size),xyz(.066f*side,.158f,.391f*size),xyz(-.041f*side,.148f,.245f*size),xyz(-.154f*side,.119f,.096f*size),xyz(-.191f*side,.065f,.032f),xyz(0,.169f,.078f),xyz(.191f*side,.047f,.015f)};
 for(int k=0;k<7;k++){
  V a=dots[k],b=dots[k+1];M m=fitBone(a,b,0,0,1,1);
  if(k>=5)m=bend(m,0,1,PI/2,0,0);
  draw(RESTRAINT,concat(base,m));
 }
 draw(BUCKLE,concat(base,pose(-.187f*side,.078f,.036f,0,1)));
}
static void riderFabric(int id,int zone){
 if(active!=scene||id>=3)return;
 Person*p=&g.p[id];
 Uniform2f(loc("stateFX"),zone<0?p->soaked:p->wetPart[zone],zone<0?0:p->stains[zone]);
}
static void seatedHuman(M vehicle,int type,int id,int drives,float steer,int cockpit){
 int faceID=roleFace(id);
 int side=drives?1:-1;
 float size=bound(heights[faceID]/1.813f,.905f,.987f);
 if(!type)size=minf(size,.936f);
 const float *d=seats[type];
 M base=concat(vehicle,pose(d[0]*side,d[1]-(drives?0:.125f),d[2],0,1));
 M torso=joint(pose(0,0,-.886f*size,0,size),.037f,.886f);
 M root=concat(base,torso);
 riderFabric(id,6);
 tint(id<3&&g.p[id].coat?0xd98d30:id<3?shirts[(id+g.p[id].outfit*2)%8]:drives?shirts[id%8]:id==62?shirts[0]:0xc49553,complexions[faceID]);
 if(!cockpit){
  draw(TOP,root);
  if(id==62)draw(TUNIC,root);else draw(COLLAR,root);
  float scan=drives?-.22f*steer+.039f*sn(clockT*.75f+id):type==3?-.115f:-.43f+.124f*sn(.93f*clockT+id);
  M head=bend(root,0,1,scan,0,0);
  for(int k=0;k<3;k++)head.v[12+k]-=.012f*head.v[8+k];
  head=joint(head,drives?-.032f:type==3?-.342f:-.117f+.021f*sn(clockT*1.67f),1.5f);
  float blink=wrap(clockT+id*.87f,3.31f);
  riderFabric(id,-1);
  portraitDraw(id,faceID,head,sat(1-ab(blink-.07f)/.07f),0,drives?-.15f:.15f);
  if(type)harness(base,side,size);
 }
 for(int k=-1;k<=1;k+=2){
  Chain p=chainFor(type,drives,k,size,steer);
  riderFabric(id,-1);
  draw(k>0?BICEPR:BICEPL,concat(base,fitBone(p.shoulder,p.elbow,k*.218f,1.365f,1.063f,size)));
  M fore=concat(base,fitBone(p.elbow,p.wrist,k*.218f,1.063f,.783f,size));
  draw(k>0?ARMR:ARML,fore);
  if(!drives)draw(k>0?HANDR:HANDL,fore);
  else if(!type)draw(k>0?BARR:BARL,concat(base,concat(barLocal(steer),pose(k*.211f,0,.308f,0,1))));
  if(drives&&type)draw(k>0?GRIPR:GRIPL,concat(base,holdWheel(k,steer)));
  if(!drives&&type==3&&k>0)draw(HANDSET,concat(base,joint(pose(.049f,.316f,.351f,.05f,1),-.351f,0)));
  riderFabric(id,k>0?5:4);
  draw(k>0?THIGHR:THIGHL,concat(base,fitBone(p.hip,p.knee,k*.09f,.886f,.475f,size)));
  riderFabric(id,k>0?3:2);
  draw(k>0?SHINR:SHINL,concat(base,fitBone(p.knee,p.ankle,k*.09f,.475f,.115f,size)));
  riderFabric(id,k>0?1:0);
  draw(k>0?SHOER:SHOEL,concat(base,pose(p.ankle.x-k*.09f,p.ankle.y,p.ankle.z-.115f,0,1)));
 }
 if(active==scene&&id<3)Uniform2f(loc("stateFX"),0,0);
}
static float turnWheel(Car c,int i){
 if(i==8)return g.drive?handTurn:0;
 if(i>=11)return -.42f*sat((ab(c.y+76)-31.5f)*1.34f);
 return i<8?-.42f*sat((ab(c.y-.5f)-28.1f)*.91f):0;
}
static int stripped(int i){return inspectCar==i&&inspectView==3;}
/* Isolate close vehicles in the inspection cameras only. Draw and glass passes agree. */
static int blocksInspection(int i){
 if(inspectCar<0||inspectCar==i)return 0;
 Car c=*streetCar(i),subject=traffic[inspectCar];
 return length2(c.x-subject.x,c.y-subject.y)<4.4f;
}
static int plateID(int i,int type){
 return i<8||i>=11?i:type==5?10:type==2?9:8;
}
static void car(Car c,int i,int pass){
 if(blocksInspection(i)||outside(xyz(c.x,c.y,.9f),3.f))return;
 static const U paint[]={0x9b4234,0x244654,0xb5853f,0x315e7c,0xd8d7d1,0xc5c9bf,0x747569,0x582636,0x365346};
 int t=c.type;
 M m=pose(c.x,c.y,0,c.a+PI,1),frame=pose(c.x,c.y,0,c.a,1);
 int cabin=pass==0&&((i==8&&g.drive&&viewBlend>.8f&&inspectCar<0)||(inspectCar==i&&inspectView==2));
 float steer=turnWheel(c,i);
 tint(t==5?(i==3?0x772921:i==12?0x893417:0x153960):paint[i%9],complexions[3+i%8]);
 if(active==scene)scalar("registration",(float)(FIRST_REGISTRATION+plateID(i,t)));
 if(active==scene)scalar("braking",i==8&&g.drive&&(key[32]||brakeLamp>0));
 if(!stripped(i)){
  draw(RICK+t,m);
  if(t==5&&i==3)draw(HARDTOP,m);
  if(t==5&&i==12)draw(AEROFOIL,m);
 }
 if(active==scene&&i==8)scalar("braking",0);
 draw(INSIDERICK+t,m);
 if(t){
  M driver=concat(frame,pose(seats[t][0],seats[t][1],seats[t][2],0,1));
  draw(STEER,concat(driver,wheelLocal(steer)));
  if(pass==0&&!stripped(i)){
   float top=minf(seats[t][2]+.381f,seats[t][3]+.017f);
   float kmh=3.6f*ab(c.vel);
   for(int hand=-1;hand<=1;hand+=2){
    float q=hand>0?sat(kmh/120.f):sat(.114f+kmh/91.f);
    M needle=pose(seats[t][0]+.068f*hand,seats[t][1]+.592f,top-.015f,0,1);
    draw(SPEEDARM,concat(frame,bend(needle,0,2,-4.26f*q,0,0)));
   }
   int display=(int)minf(99.f,kmh+.5f);
   for(int n=0;n<2;n++){
    M digits=pose(.021f+.036f*n,seats[t][1]+.576f,top-.032f,0,.89f);
    draw(DIAL0+(n?display%10:display/10),concat(frame,digits));
   }
  }
 }else{
  M rider=concat(frame,pose(0,seats[0][1],seats[0][2],0,1));
  M bars=concat(rider,barLocal(steer));
  draw(HANDLEBAR,bars);
  float kph=minf(99.f,3.6f*ab(c.vel));
  draw(SPEEDARM,concat(bars,bend(pose(0,-.04f,.351f,0,1),0,2,-4.2f*sat(kph/60.f),0,0)));
  if(!stripped(i)){
   int shown=(int)(kph+.5f);
   draw(DIAL0+shown/10,concat(frame,pose(-.412f,.991f,1.235f,0,1)));
   draw(DIAL0+shown%10,concat(frame,pose(-.369f,.991f,1.235f,0,1)));
  }
 }
 if(i<8||i>=11||(i==8&&g.drive))seatedHuman(frame,t,i==8?g.index:100+i,1,steer,cabin);
 if(i==8&&g.drive&&g.press.step==IN_CAR&&t==5)seatedHuman(frame,t,62,0,steer,0);
 if((t==3||t==4)&&(i<8||i>=11))seatedHuman(frame,t,200+i,0,steer,0);
 if(stripped(i))return;
 // Rims and tread share the axle transform. The caliper stays on the upright.
 float rad=radiusWheel[t],scale=rad/.316f;
 float curve=steeringCurve(t,steer,i==8?c.vel:3.9f);
 float track=t?halfWid[t]-.103f*scale:.674f;
 float wheelbase=t?2*axle[t]:1.982f;
 int rim=t==5?BLADE:(t==0||t==2||t==4)?UTILITY:WHEEL;
 for(int k=0;k<2;k++)for(int j=-1;j<=1;j+=2){
  float x=track*j,y=k?axle[t]:-axle[t];
  if(!t&&!k){if(j==1)continue;x=0;y=-1.132f;}
  float angle=k?0:(float)atan2(curve*wheelbase,1+x*curve);
  M w=pose(c.x+m.v[0]*x+m.v[4]*y,c.y+m.v[1]*x+m.v[5]*y,rad,c.a+PI+angle,scale);
  M roll=joint(w,c.spin,0);draw(TYRE,roll);
  if(!k&&!t)draw(FORK,w);
  for(int side=-1;side<=1;side+=2){
   if(x!=0&&side!=j)continue;
   M outer=pose(side*.116f,0,0,0,1);
   draw(rim,concat(roll,outer));
   if(t==5)draw(BRAKE,concat(w,outer));
  }
 }
}
