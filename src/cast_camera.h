/* Live close shots. Work from seat data or the animated character's standing
   height. Any blocked sightline falls through to the usual chase view. */
static void castShot(void){
 if(!closeLens||viewBlend>.04f||g.view||inspectCar>=0||g.zone||g.flight>0||
    talk>=0||viewfinder||sitting>=0||exposePrint)return;
 V p,target;
 int side=g.shoulder<0?-1:1;
 if(g.drive){
  Car r=g.auto3;
  const float *seat=seats[r.type];
  M placement=pose(r.x,r.y,0,r.a,1);
  float k=bound(heights[g.index]/1.813f,.905f,.987f);
  if(!r.type)k=minf(k,.936f);
  float x=seat[0],y=seat[1],z=seat[2]+.752f*k;
  // In the open roadster switch between the right window and the passenger dash.
  // Closed cabins keep the lens on the passenger side of the dashboard.
  if(r.type==5){
   p=point(placement,xyz(x+side*(side>0?.632f:.302f),y+(side>0?.448f:.429f),z-(side>0?.038f:.047f)));
   target=point(placement,xyz(x,y+(side>0?.089f:.029f),z-(side>0?.061f:.028f)));
  }else{
   p=point(placement,xyz(x-(r.type?.475f:.392f),y+.428f,z-.014f));
   target=point(placement,xyz(x,y+.053f,z-.047f));
  }
 }else{
  Person *r=player();
  float k=modelScale(g.index);
  M placement=pose(r->x,r->y,ground,r->a,1);
  p=point(placement,xyz(side*.331f,.968f,1.616f*k));
  target=point(placement,xyz(0,.065f,1.562f*k));
 }
 for(int i=0;i<15;i++){
  float t=i/15.f;
  V probe=add(mul(p,1-t),mul(target,t));
  if(inRect(probe.x,probe.y,probe.z,.061f))return;
  for(int j=0;j<14;j++)if(!(j==8&&g.drive)&&carAt(probe.x,probe.y,streetCar(j),.049f))return;
  for(int j=0;j<3+WALKERS;j++){
   Person* r=j<3?g.p+j:walkers+j-3;
   if(j!=g.index&&dist(r,probe.x,probe.y)<.26f)return;
  }
 }
 V d=minus(p,target);
 castFocus=(float)sqrt(dot(d,d))+.214f;
 shot(p,target,g.drive?(g.auto3.type==5?(side>0?67.f:74.f):69.f):47.f);
}
