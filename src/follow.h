/* Low follow and lead cameras. These only call shot() and never change
   vehicle steering, pose, speed, simulation time or the saved viewpoint. */
static int trackingSpace(V p,Car *ride){
 if(p.z<.36f||p.y < -118.0f||p.y>36.f||inRect(p.x,p.y,p.z,.215f))return 0;
 if(p.z<2.21f){
  for(int i=0;i<14;i++){
   if(i==8)continue;
   if(carAt(p.x,p.y,streetCar(i),.24f))return 0;
  }
  for(int j=0;j<3+WALKERS;j++){
   if(j==g.index)continue;
   Person *who=j<3?g.p+j:walkers+j-3;
   if(dist(who,p.x,p.y)<.42f)return 0;
  }
  float x,y;if(pressSubject(&x,&y)&&length2(p.x-x,p.y-y)<.45f)return 0;
 }
 return !carAt(p.x,p.y,ride,.27f);
}
static int roadLens(void){
 if(!g.drive||g.view||tracking==0||viewBlend>.04f||talk>=0||inspectCar>=0)return 0;
 Car *r=&g.auto3;
 float speed=sat(ab(r->vel)*.091f);
 int lead=tracking==2;
 float f=lead?1.f:-1.f,side=g.shoulder<0?-1.f:1.f;
 float direction=lead?-.68f*side:.315f*side;
 float ang=r->a+direction+carLook*.76f;
 float baseZ=!r->type?1.06f:r->type==5?.899f:.97f;
 float height=(lead?1.34f:2.01f)+speed*.183f+bound(-g.pitch-.104f,-.46f,1.94f);
 float distance=bound(1.78f+g.zoom,4.65f,7.6f)+.33f*speed;
 for(int j=0;j<4;j++){
  float reach=distance*(1-j*.078f);
  float a=ang-(direction*.27f*j);
  V p=xyz(r->x+sn(a)*f*reach,r->y+cs(a)*f*reach,height+j*.41f);
  V target=xyz(r->x+cs(r->a)*side*(lead?1.03f:-.61f),r->y-sn(r->a)*side*(lead?1.03f:-.61f),baseZ+.1f);
  if(!trackingSpace(p,r))continue;
  int ok=1;
  for(int n=1;n<18;n++){
   float t=n/18.f;
   V q=add(mul(p,1-t),mul(xyz(r->x,r->y,baseZ),t));
   if(carAt(q.x,q.y,r,.32f))break;
   if(!trackingSpace(q,r)){ok=0;break;}
  }
  if(!ok)continue;
  shot(p,target,lead?65.f:71.f+speed*3.3f);
  return 1;
 }
 return 0;
}
