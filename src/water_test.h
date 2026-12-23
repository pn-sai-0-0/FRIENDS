static void harbourTest(void){
 for(int j=0;j<=3600;j++){
  float t=j*.016f;V b=trawlerPose(t),next=trawlerPose(t+.01f);
  V v=minus(next,b);float speed=length2(v.x,v.y)*100;
  assert(speed>.97f&&speed<2.29f);
  assert((v.x*sn(b.z)+v.y*cs(b.z))*100/speed>.999f);
  M m=trawler(t);
  for(int k=-1;k<=1;k+=2)for(int h=-1;h<=1;h+=2){
   V p=point(m,xyz(k*1.75f,h*6.14f,0));
   assert(p.y> -146&&p.x>coast(p.y)+8.84f&&p.x<18.f);
  }
 }
 puts("PASS full trawler circuit, steering tangent, breakwater and quay clearance");
}
static void inspectHarbour(void){
 press(13);g.weather=1;g.time=9.12f;g.wet=0;g.view=1;viewBlend=1;hideHUD=1;
 player()->y=-93;player()->x=coast(-93)+7.85f;player()->z=.137f;
 climate(0,-1,0);ground=.137f;
 for(int k=0;k<2;k++){
  clockT=k?43:0;
  V at=trawlerPose(clockT);
  g.pitch=-.18f;g.yaw=(float)atan2(at.x-player()->x,at.y-player()->y);
  screenshot(k?"sea2.ppm":"sea1.ppm");
 }
}
