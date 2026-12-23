/* Body sweep resolution, low obstacle traversal and ballistic jump. */
static void escape(Person*p,int forced){
 if(p->climb>0||g.drive||sitting>=0)return;
 if(clear(p->x,p->y,p)&&!forced)return;
 /* Search outward, refusing corrections that cross a building or change floor. */
 for(int ring=1;ring<=29;ring++){
  for(int j=0;j<24;j++){
   float a=(j%2?1.f:-1.f)*((j+1)/2)*TAU/24+p->a;
   float dx=.093f*sn(a),dy=.093f*cs(a),x=p->x+ring*dx,y=p->y+ring*dy;
   if(!clear(x,y,p)||ab(support(x,y)-support(p->x,p->y))>.28f)continue;
   int safe=1;
   for(int k=1;k<ring;k++){
    float u=p->x+k*dx,v=p->y+k*dy;
    if(g.zone?interiorSolid(u,v,.205f):inRect(u,v,.68f,.203f)){safe=0;break;}
   }
   if(!safe)continue;
   p->x=x;p->y=y;vx=vy=0;p->speed=0;
   if(forced)notify("Stepped clear");
   return;
  }
 }
 if(forced)notify("No safe step here");
}
static int findLedge(Person*p,float angle){
 if(g.zone)return 0;
 for(int j=2;j<=11;j++){
  float x=p->x+.105f*j*sn(angle),y=p->y+.105f*j*cs(angle);
  float z=support(x,y);
  if(inRect(x,y,.68f,.174f))break;
  if(z<p->z+.325f||z>p->z+1.14f)continue;
  float tx=x+.195f*sn(angle),ty=y+.195f*cs(angle);
  if(support(tx,ty)<z-.03f)continue;
  float old=p->z;p->z=z;
  int ok=clear(tx,ty,p);p->z=old;
  if(!ok)break;
  p->ox=p->x;p->oy=p->y;p->oz=old;p->tx=tx;p->ty=ty;p->tz=support(tx,ty);
  p->a=angle;p->climb=.66f;vx=vy=p->speed=0;p->swing=0;return 1;
 }
 return 0;
}
static void jump(void){
 Person*p=player();
 if(g.drive||sitting>=0||p->climb>0||p->vz!=0)return;
 if(p->energy<3){notify("Sit or sleep to recover");return;}
 float f=key['W']-key['S'],r=key['D']-key['A'];
 float a=(f||r)?g.yaw+(float)atan2(r,f):g.yaw;
 p->energy-=2.1f;
 if(findLedge(p,a)){notify("Climbing");return;}
 p->vz=3.62f;
}
static void mantleStep(Person*p,float dt){
 p->climb=maxf(0,p->climb-dt);
 float t=1-p->climb/.66f,k=sat((t-.31f)*1.65f);k=k*k*(3-2*k);
 p->x=mix(p->ox,p->tx,k);p->y=mix(p->oy,p->ty,k);
 p->z=mix(p->oz,p->tz,sat(t*1.39f))+.088f*sn(t*PI);
 if(!p->climb){p->land=.16f;p->z=p->tz;sound(1);}
}
static void vertical(Person*p,float dt){
 float h=support(p->x,p->y);
 p->land=maxf(0,p->land-dt);
 if(p->vz!=0||p->z>h+.025f){
  p->vz-=9.81f*dt;p->z+=dt*p->vz;
  if(p->z<=h){if(p->vz< -2.1f){p->land=.225f;sound(1);}p->z=h;p->vz=0;}
 }else p->z=h;
}

// At a turning bumper, project the blocked input onto the nearby edge.
// The same clearance query checks the new position, so this cannot cross it.
static void slideOnCar(Person *p,float dx,float dy){
 if(g.zone)return;
 for(int j=0;j<14;j++){
  Car*c=streetCar(j);
  float margin=j<8||j>=11?.23f:.27f;
  if(!carAt(p->x+dx,p->y+dy,c,margin))continue;
  float s=sn(c->a),b=cs(c->a);
  float side=ab((p->x-c->x)*b-(p->y-c->y)*s)-halfWid[c->type];
  float along=ab((p->x-c->x)*s+(p->y-c->y)*b)-halfLen[c->type];
  float tx=side>=along?s:b,ty=side>=along?b:-s;
  float projection=dx*tx+dy*ty;
  float x=p->x+projection*tx,y=p->y+projection*ty;
  if(clear(x,y,p)){p->x=x;p->y=y;}
  return;
 }
}
/* Round a small obstacle when only the edge of the capsule meets it. */
static void clearCorner(Person*p,float dx,float dy){
 if(g.zone||length2(dx,dy)<.001f)return;
 int y=ab(dy)>ab(dx);
 for(int i=0;i<COUNT(barriers);i++){
  const float*b=barriers[i];
  if(b[4]<.17f||b[2]-b[0]>1.29f||b[3]-b[1]>2.01f)continue;
  float nx=p->x+dx,ny=p->y+dy;
  if(nx<=b[0]-.273f||ny<=b[1]-.273f||nx>=b[2]+.273f||ny>=b[3]+.273f)continue;
  float cross=y?p->x:p->y;
  float turn=cross<b[!y]?-1:cross>b[2+!y]?1:0;
  float step=turn*length2(dx,dy)*.87f;
  nx=p->x+(y?step:0);ny=p->y+(y?0:step);
  if(clear(nx,ny,p)){p->x=nx;p->y=ny;}return;
 }
}
