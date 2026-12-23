/* This test holds key and traffic input constant. The optional camera
   and glasses may never change an avatar's state or vehicle physics. */
static void castControls(void){
 fresh();climate(0,-1,0);citizens(0);press(13);
 for(int i=0;i<3;i++){
  press('1'+i);
  assert(g.index==i&&!shades[i]);
  Save freshFrame=g;
  press('Z');assert(shades[i]);press(118);assert(closeLens);
  assert(!memcmp(&g,&freshFrame,sizeof g));
  press(118);assert(!closeLens);press('Z');assert(!shades[i]);
 }
 press('1');press(118);press('V');assert(g.view&&!closeLens);
 press(118);assert(!closeLens);press('V');
 assert(move('S',-33.8f));assert(move('D',4.72f));assert(move('S',-39.1f));
 press(118);press('F');assert(g.drive&&!closeLens);
 press(118);assert(closeLens);press(120);assert(!closeLens&&tracking==1);
 press(118);press('F');assert(!g.drive&&!closeLens);
 for(int i=0;i<3;i++)for(int j=-1;j<=1;j+=2)for(int k=-100;k<=100;k++){
  float steer=k*.0054f;
  Chain chain=chainFor(5,1,j,bound(heights[i]/1.813f,.905f,.987f),steer);
  M wheel=wheelLocal(steer);
  float size=bound(heights[i]/1.813f,.905f,.987f);
  V u=minus(chain.elbow,chain.shoulder),v0=minus(chain.wrist,chain.elbow);
  assert(ab((float)sqrt(dot(u,u))-.300f*size)<.0001f);
  assert(ab((float)sqrt(dot(v0,v0))-.294f*size)<.0001f);
  V v=minus(chain.palm,point(wheel,xyz(0,0,0)));
  assert(ab((float)sqrt(dot(v,v))-.171f)<.00008f);
  assert(ab(dot(v,xyz(wheel.v[4],wheel.v[5],wheel.v[6])))<.00003f);
 }
 puts("PASS 1206 on-rim grip targets, HUD-independent camera controls, glasses isolation and seat transitions");
}
