/* The renderer and the mud simulation sample the same ankle path.
   World distances are metres. Local forward is +Y, up is +Z. */
static float modelScale(int face){
 // Correct for the 10 mm idle leg bend and 14 mm head pivot offset.
 return heights[face]/(crowns[face]-.024f);
}
static float cadence(int id,float speed){
 if(id>=50)return 4.72f;
 if(id>=3)return 4.85f;
 return mix(4.29f,2.21f,sat((speed-2.1f)/3.3f));
}
typedef struct {float forward,lift,pitch,arm;int contact;} StepPose;
static StepPose shoeStep(int id,int leg,float scale,float phase,float speed,float swing){
 float run=sat((speed-2.1f)/3.3f);
 float stride=TAU/(cadence(id,speed)*scale);
 float t=wrap(phase/TAU+(leg?-.06f:.44f),1);
 float stance=minf(.5f,(.735f+.088f*run)/stride);
 float reach=stride*stance*.5f;
 StepPose f={.contact=t<=stance};
 if(f.contact){
  f.forward=reach-t*stride;
 }else{
  float u=(t-stance)/(1-stance),lift=sn(PI*u);
  // Early knee flexion and heel lift, then approach flat at heel strike.
  f.forward=-reach*cs(PI*u)-(.071f+.049f*run)*sn(TAU*u);
  f.pitch=-(.435f+.43f*run)*lift*(1.125f-u*.67f);
  f.lift=(.135f+.203f*run)*lift*(1.211f-u*.55f);
 }
 f.arm=bound(f.forward/reach,-1,1);
 f.lift*=swing;f.forward*=swing;f.pitch*=swing;
 return f;
}
static inline float stepSupport(float x,float y,float z,float a,float size,int face,int leg,float along){
 float side=(leg?-.09f:.09f)*size*breadth[face];
 float u=x+side*cs(a)+along*sn(a),v=y-side*sn(a)+along*cs(a);
 float dz=support(u,v)-z;
 return ab(dz)<.201f?dz:0;
}
typedef struct {StepPose foot[2];float thigh[2],knee[2],bob;} Gait;
static inline Gait solveLegs(int id,float scale,float phase,float speed,float swing,float land,float left,float right){
 Gait g0={0};float drop=.01f+land*.235f;
 for(int j=0;j<2;j++){
  StepPose f=shoeStep(id,j,scale,phase,speed,swing);
  f.lift+=(j?left:right)/scale;
  g0.foot[j]=f;
  // The longest leg sets the minimum pelvis drop. Reserve a small bend.
  float limit=(float)sqrt(maxf(.01f,.769f*.769f-f.forward*f.forward));
  drop=maxf(drop,.776f-f.lift-limit+.006f*swing);
 }
 g0.bob=-drop;
 for(int j=0;j<2;j++){
  StepPose f=g0.foot[j];float y=f.forward,h=.776f+g0.bob-f.lift;
  float c=bound((y*y+h*h-.411f*.411f-.36f*.36f)/(2*.411f*.36f),-1,1);
  float s=-(float)sqrt(maxf(0,1-c*c));
  g0.knee[j]=(float)atan2(s,c);
  g0.thigh[j]=(float)(atan2(y,h)-atan2(.36f*s,.411f+.36f*c));
 }
 return g0;
}
