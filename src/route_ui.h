static const char *navName(void){
 int k=routeSelection();
 return k<0?runningJob()?"Meera's assignment":hasTarget()?"Story route":"Free roam":k<14?place[k]:k==14?"Auto-rickshaw":k==15?"Hatchback":"Blue roadster";
}
static void mapPath(float xm,float ym,float scale,float l,float r,float t,float b){
 if(!navPlan.active)return;
 if(navPlan.ok)for(int j=1;j<navPlan.n;j++){
  Waypoint u=navPlan.path[j-1],v=navPlan.path[j];
  float dx=(v.x-u.x)*scale,dy=(v.y-u.y)*scale;
  int n=(int)(maxf(ab(dx),ab(dy))*.5f)+1;
  for(int k=0;k<n;k++){
   float x=xm+u.x*scale+dx*k/n,y=ym-u.y*scale-dy*k/n;
   if(x>l+2&&x<r-2&&y>t+2&&y<b-2)rect(x-1.55f,y-1.55f,3.1f,3.1f,T,.97f);
  }
 }
 float x=bound(xm+navPlan.x*scale,l+9,r-9),y=bound(ym-navPlan.y*scale,t+9,b-9);
 mapdot(x,y,8,K);mapdot(x,y,6,O);mapdot(x,y,2,K);
}
static void mapControls(void){
 char txt[130];
 if(navPlan.active&&navPlan.ok)sprintf(txt,"%s    /    %d m",navName(),(int)(navPlan.metres+.5f));
 else sprintf(txt,"%s",navName());
 label(573,23,17,T,1,txt);
 center(683,15,W,1,runningJob()?"Mint   /   Your route            Gold   /   Job stop            P then J   /   Trip details":"Arrow keys    Choose a stop       ENTER    Set route       BACKSPACE    Follow story       M    Cancel");
}
static void guidanceUI(void){
 if(!navPlan.active)return;
 Person *p=player();char txt[128];
 int row=g.stage==4?168:(g.press.step==IN_CAR||g.last.part==2)?150:104;
 if(g.stage==19&&g.last.part==2){
  rect(27,104,408,42,K,.88f);
  if(g.last.remaining>0)sprintf(txt,"Power cut in %d s    /    Shift   Run",(int)(g.last.remaining+.99f));
  else sprintf(txt,"Power is out. They can still bind it by hand.");
  label(48,115,15,O,1,txt);
 }
 Waypoint u=lookAhead(g.drive?6:1.75f);
 float heading=g.drive?g.auto3.a:g.yaw;
 float angle=turn(heading,(float)atan2(u.x-p->x,u.y-p->y),PI)-heading;
 const char *hint=ab(angle)>2.45f?"Turn around":ab(angle)<.4f?"Ahead":angle<0?"Left":"Right";
 if(!navPlan.ok)hint="Step clear with U";
 else if(g.drive&&navPlan.close)hint=runningJob()&&inRoadster()&&g.press.step!=AT_SEA?"Brake near the pin":"Park and exit with F";
 else if(navPlan.close||navPlan.metres<.78f)hint="At the stop";
 sprintf(txt,"%s    /    %d m    /    %s",hint,(int)(navPlan.metres+.5f),navPlan.custom?navName():"M   Map     F2   Story");
 rect(27,row,408,42,K,.89f);label(48,row+11,label(0,0,15,0,1,txt)>369?13:15,T,1,txt);
 if(!navPlan.ok||navPlan.close||g.drive||closeLens||sitting>=0)return;
 // Project a short trail on the walkable floor, stopping at the next few metres.
 float *m=vp.v;
 float torso=p->z+1.06f;
 float w=m[3]*p->x+m[7]*p->y+m[11]*torso+m[15];
 float px=640+640*(m[0]*p->x+m[4]*p->y+m[8]*torso+m[12])/maxf(.1f,w);
 for(int i=2;i<navPlan.n&&i<22;i+=2){
  u=navPlan.path[i];
  float z=support(u.x,u.y)+.035f;
  float d=m[3]*u.x+m[7]*u.y+m[11]*z+m[15];
  if(d<.2f)continue;
  float x=640+640*(m[0]*u.x+m[4]*u.y+m[8]*z+m[12])/d;
  float y=360-360*(m[1]*u.x+m[5]*u.y+m[9]*z+m[13])/d;
  if(x>28&&x<1250&&y>210&&y<558&&(x<1020||y>365)&&!(ab(x-px)<bound(420/maxf(w,1),110,310)&&viewBlend<.65f)){
   float sz=bound(16/d,1.8f,4.7f);
   rect(x-sz-1,y-2,2*sz+2,5,K,.57f);rect(x-sz,y-1,sz*2,3,i+2>=navPlan.n?O:T,.91f);
  }
 }
}
