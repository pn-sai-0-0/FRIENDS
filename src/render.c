#include "api.h"
#include "shaders.h"
typedef struct {float x,y,z;} V;
typedef struct {float v[16];} M;
static V xyz(float x,float y,float z){V a={x,y,z};return a;}
static V mul(V a,float f){return xyz(a.x*f,a.y*f,a.z*f);}
static V add(V a,V b){return xyz(a.x+b.x,a.y+b.y,a.z+b.z);}
static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static M camera(V eye,V d,float width,float height,int o,V *R,V *Up){
 float l=length2(d.x,d.y);
 V r=xyz(d.y/l,-d.x/l,0),u=xyz(-d.x*d.z/l,-d.y*d.z/l,l);
 if(R)*R=mul(r,width);
 if(Up)*Up=mul(u,height);
 V a=mul(r,1/width),b=mul(u,1/height),c=mul(d,o?2.f/145:1.0005f),e=mul(d,o?0:1);
 M m={{a.x,b.x,c.x,e.x,a.y,b.y,c.y,e.y,a.z,b.z,c.z,e.z,-dot(a,eye),-dot(b,eye),-dot(c,eye)-(o?1:.100025f),o?1:-dot(e,eye)}};
 return m;
}
static M pose(float x,float y,float z,float a,float scale){
 float c=cs(a)*scale,s=sn(a)*scale;M m={{c,-s,0,0,s,c,0,0,0,0,scale,0,x,y,z,1}};return m;
}
static M bend(M m,int j,int k,float a,float y,float z){
 float c=cs(a),s=sn(a);
 for(int i=0;i<3;i++){
  float t=m.v[j*4+i],q=m.v[k*4+i],u=t*c+q*s,v=q*c-t*s;
  m.v[12+i]+=(t-u)*y+(q-v)*z;
  m.v[j*4+i]=u;m.v[k*4+i]=v;
 }
 return m;
}
static M joint(M m,float a,float z){return bend(m,1,2,a,0,z);}
static V rgb(U c){return xyz((c>>16)/255.f,((c>>8)&255)/255.f,(c&255)/255.f);}
static char logmsg[4096];static U vao,uiVao,uiBuf,active,sky,scene,depth,ui,post;
static int scrW=1280,scrH=720,modLoc,colourLoc,skinLoc;
static U program(const char *v,const char *f){
 U id=CreateProgram();int ok;
 for(int i=0;i<2;i++){
  U sh=CreateShader(i?35632:35633);const char* s=i?f:v;
  ShaderSource(sh,1,&s,0);CompileShader(sh);GetShaderiv(sh,35713,&ok);
  if(!ok){GetShaderInfoLog(sh,4095,0,logmsg);fail(logmsg);}
  AttachShader(id,sh);
 }
 LinkProgram(id);GetProgramiv(id,35714,&ok);if(!ok){GetProgramInfoLog(id,4095,0,logmsg);fail(logmsg);}
 return id;
}
static int loc(const char *n){return GetUniformLocation(active,n);}
static void mat(const char *n,M m){UniformMatrix4fv(loc(n),1,0,m.v);}
static void scalar(const char*n,float x){Uniform1f(loc(n),x);}
static void vector(const char*n,V u){Uniform3f(loc(n),u.x,u.y,u.z);}
static void useProgram(U id){UseProgram(id);active=id;}
static void bind(int n,U t){ActiveTexture(33984+n);BindTexture(3553,t);}
static U tex(int unit,int w,int h,int kind,B *data){
 U t;GenTextures(1,&t);bind(unit,t);
 TexParameteri(3553,10242,33071);TexParameteri(3553,10243,33071);
 TexParameteri(3553,10241,kind==6402?9728:9729);TexParameteri(3553,10240,kind==6402?9728:9729);
 TexImage2D(3553,0,kind==6402?33190:unit==6?34842:kind,w,h,0,kind,kind==6402?5125:5121,data);
 return t;
}
typedef struct {U fb,col,depthID;int w,h;} Target;
static Target closeT,sunT,streetT,westT,eastT,mainT,highT;
static Target facade[2],waterT;
static U refractT,highGlass;
static void initT(Target *t,int unit,int w,int h,int shadow){
 t->w=w;t->h=h;GenFramebuffers(1,&t->fb);BindFramebuffer(36160,t->fb);
 t->col=tex(unit,w,h,shadow?6402:6408,0);
 FramebufferTexture2D(36160,shadow?36096:36064,3553,t->col,0);
 if(shadow){
  DrawBuffer(0);ReadBuffer(0);
  TexParameteri(3553,34892,34894);TexParameteri(3553,34893,515);
  TexParameteri(3553,10241,9729);TexParameteri(3553,10240,9729);
 }
 else if(unit==6){
  t->depthID=tex(8,w,h,6402,0);
  FramebufferTexture2D(36160,36096,3553,t->depthID,0);
 }
 else{U rb;GenRenderbuffers(1,&rb);BindRenderbuffer(36161,rb);RenderbufferStorage(36161,33190,w,h);FramebufferRenderbuffer(36160,36096,36161,rb);}
 if(CheckFramebufferStatus(36160)!=36053)fail("Render target creation failed.");
}
#include "display.h"
static void initGL(B* data){
 loadapi();
 sky=program(fullVS,skyFS);scene=program(vs,fs);depth=program(vs,depthFS);post=program(fullVS,postFS);ui=program(uiVS,uiFS);
 useProgram(scene);
 Uniform1i(loc("atlas"),0);Uniform1i(loc("shadows"),1);Uniform1i(loc("closeDepth"),15);Uniform1i(loc("mirrorTex"),2);Uniform1i(loc("west"),3);Uniform1i(loc("east"),4);Uniform1i(loc("throughGlass"),5);
 Uniform1i(loc("facadeL"),12);Uniform1i(loc("facadeR"),13);Uniform1i(loc("detailMap"),9);Uniform1i(loc("cloudField"),10);Uniform1i(loc("portrait"),11);Uniform1i(loc("seaImage"),14);
 useProgram(sky);Uniform1i(loc("cloudField"),10);useProgram(scene);
 colourLoc=loc("dye");skinLoc=loc("skin");
 useProgram(ui);Uniform1i(loc("letters"),7);useProgram(post);Uniform1i(loc("scene"),6);Uniform1i(loc("depthTap"),8);
 GenVertexArrays(1,&vao);BindVertexArray(vao);U buf;GenBuffers(1,&buf);BindBuffer(34962,buf);
 BufferData(34962,VERTS*24,data,35044);
 for(int k=0;k<4;k++)EnableVertexAttribArray(k);
 VertexAttribPointer(0,3,5126,0,24,0);VertexAttribPointer(1,3,5120,1,24,(void*)12);
 VertexAttribPointer(2,4,5121,0,24,(void*)16);VertexAttribPointer(3,2,5123,1,24,(void*)20);
 tex(0,2048,4096,6407,data+VERTS*24);GenerateMipmap(3553);TexParameteri(3553,10241,9987);
 tex(7,1024,512,6403,data+VERTS*24+2048*4096*3);
 B* extra=data+VERTS*24+2048*4096*3+1024*512;
 tex(9,2048,2048,6408,extra);GenerateMipmap(3553);TexParameteri(3553,10241,9987);
 extra+=2048*2048*4;
 tex(10,4096,1152,6408,extra);TexParameteri(3553,10242,10497);GenerateMipmap(3553);TexParameteri(3553,10241,9987);
 extra+=4096*1152*4;
 tex(11,1254,1254,6408,extra);GenerateMipmap(3553);TexParameteri(3553,10241,9987);
 initT(&closeT,15,2048,2048,1);initT(&sunT,1,3072,3072,1);initT(&streetT,2,1024,576,0);initT(&westT,3,832,468,0);initT(&eastT,4,832,468,0);
 initT(&waterT,14,960,540,0);
 initT(&facade[0],12,2048,512,0);initT(&facade[1],13,2048,512,0);
 refractT=tex(5,scrW,scrH,6408,0);initT(&mainT,6,scrW,scrH,0);
 highGlass=tex(5,1,1,6408,0);initT(&highT,6,1,1,0);
 GenVertexArrays(1,&uiVao);BindVertexArray(uiVao);GenBuffers(1,&uiBuf);BindBuffer(34962,uiBuf);
 for(int i=0;i<3;i++) {EnableVertexAttribArray(i);VertexAttribPointer(i,i==2?4:2,5126,0,32,(void*)(Q)(i*8));}
 BindVertexArray(vao);DepthFunc(515);BlendFunc(770,771);
 if(GetError())fail("OpenGL setup returned an error.");
}
static void begin(Target t){
 BindFramebuffer(36160,t.fb);Viewport(0,0,t.w,t.h);Clear(0x4100);
}
static void draw(int part,M m){UniformMatrix4fv(modLoc,1,0,m.v);DrawArrays(4,meshes[part][0],meshes[part][1]);}
static const U shirts[]={0x2c776f,0xb04f32,0xcf8325,0x284c78,0x614065,0xefe5cd,0x76844d,0x783436};
static const U complexions[]={0xad704e,0x985d40,0xae7051,0xc88866,0x995e42,0xb87a58,0xc98e69,0x985c40,0xb87e59,0xa96b4b,0x975f42,0xa0694c,0xba8055,0xad714f,0xc78963,0xa06a4e};
static void tint(U col,U skin){
 if(active!=scene)return;
 V v=rgb(col),s=rgb(skin);Uniform3f(colourLoc,v.x,v.y,v.z);Uniform3f(skinLoc,s.x,s.y,s.z);
}
/* Conservative sphere checks. Shadow buffers still receive all casters.
   Each mirror uses its own camera. */
static V passEye,passDir;
static float castFocus;
static float cone;
static int outside(V pos,float radius){
 if(active!=scene||cone<.01f)return 0;
 V d=add(pos,mul(passEye,-1));
 float along=dot(d,passDir);
 if(along < -radius)return 1;
 float lim=cone*maxf(0,along)+radius*(1+cone);
 return dot(d,d)-along*along>lim*lim;
}
#include "casting.h"
static void portraitDraw(int role,int faceID,M head,float blink,float mouth,float mood){
 if(active==scene||active==depth){
  vector("acting",xyz(blink,mouth,mood));
  vector("sculpt",faceShape(role));
  vector("gazeDrive",xyz(g.drive&&role==g.index?handTurn:0,g.drive&&role==g.index?1:0,role==g.index?storm:0));
 }
 V delta=xyz(head.v[12]+head.v[8]*1.63f-passEye.x,head.v[13]+head.v[9]*1.63f-passEye.y,head.v[14]+head.v[10]*1.63f-passEye.z);
 int distant=active==depth||dot(delta,delta)>196.f;
 draw((distant?LOFACE0:FACE0)+faceID,head);
 if(role>=0&&role<3&&shades[role]&&!g.begin.step&&!physicalBoard()&&!g.zone)draw(EYEWEAR,head);
 if(!g.begin.step&&!physicalBoard()&&!g.zone&&(role==7||role==26||role==34||role==52||role==58||role==106))draw(PEAKCAP,head);
}
#include "acting.h"
static M concat(M,M),fitBone(V,V,float,float,float,float);
static V kneeOrElbow(V,V,V,float,float);
#include "shelter_pose.h"
static void portraitArm(float t,float blend,V shoulder,V *elbow,V *palm){
 float wave=sn(6.6f*t);
 *palm=xyz(mix(.135f,.435f+.056f*wave,blend),
           .187f+.121f*sn(PI*blend)+.014f*blend,
           mix(1.144f+.004f*sn(t*1.4f),1.52f+.015f*wave,blend));
 *elbow=kneeOrElbow(shoulder,*palm,xyz(.58f,-.26f,-1),.302f,.28f);
}
static void body(float x,float y,float z,float a,float sc,int id,float phase,float swing,float speed,float lean,int pack,int seat,int coat,int wave,int style){
 if(outside(xyz(x,y,z+.95f),1.57f))return;
 int faceID=roleFace(id);
 int guest=id==62&&!g.zone&&!g.begin.step&&!physicalBoard()&&g.press.step>=AT_SEA;
 sc=modelScale(faceID);if(inFlat()&&id<3)sc*=.943f;
 Person* state=id>=60?0:id>=50?walkers+12+id-50:(id<3)?g.p+id:(id<15?walkers+id-3:0);
 if(inFlat()||g.begin.step)state=0;
 int standing=state&&!g.zone&&!seat&&!physicalBoard()&&!g.begin.step;
 int index=id<3?id:id>=50?id-35:id;
 float reach=standing&&!wave&&index>=0&&index<3+WALKERS?guardPose[index]:0;
 reach=reach*reach*(3-2*reach);
 float hunch=standing&&index>=3&&index%3!=0?storm*.91f*(.81f+.19f*sn(clockT*1.01f+id)):0;
 float cover=index>=3&&index%3==0?reach:0;
 if(cover>0)reach=0;
 float idle=standing?(1-sat(swing*1.45f))*(1-reach)*sat(1-ab(state->vz)):0;
 float balance=idle*(.046f*sn(clockT*.84f+id*3.1f)+.027f*sn(clockT*.47f+id));
 lean+=balance+.063f*reach;
 if(active==scene)Uniform2f(loc("stateFX"),state?state->soaked:0,0);
 U col=shirts[(id+style*2)%8];tint(coat?0xd98d30:col,complexions[faceID]);
 float run=sat((speed-2)/3);
 float air=state?sat(ab(state->vz)*.34f):0,grip=state?sn(PI*state->climb/.66f):0;
 float floorAt[2]={0};
 if(!g.begin.step&&!physicalBoard()&&!seat&&!air&&!grip&&!g.zone&&state){
  for(int j=0;j<2;j++){
   float along=shoeStep(id,j,sc,phase,speed,swing).forward*sc;
   floorAt[j]=stepSupport(x,y,z,a,sc,faceID,j,along);
  }
 }
 Gait legs=solveLegs(id,sc,phase,speed,swing,state?state->land:0,floorAt[1],floorAt[0]);
 M base=pose(x,y,z+sc*(seat?-.407f:legs.bob),a,sc);
 for(int i=0;i<3;i++)base.v[i]*=breadth[faceID];
 float move=legs.foot[0].arm*swing;
 int annoyed=(speaker>=0&&speaker+3==(id>=50?id-35:id))||(id==g.index&&playerFace>0);
 int saying=talk>=0?id==performer(talk,lineNo):wave||annoyed;
 if(g.begin.step)saying=(id==2&&(g.begin.step==BACK_HOME||g.begin.step==DECIDE_HOME))||(id==1&&g.begin.step==REMEMBER)||(id==30&&g.begin.step==ANSWER&&g.begin.peek&&!g.begin.tries)||(g.begin.step==OFFER_A&&id==1)||(g.begin.step==OFFER_G&&id==2)||(g.begin.step==EXAM&&id==2)||(g.begin.step==BUY_IN&&id==1)||(g.begin.step==TO_TABLE&&id==2);
 float age=g.begin.step?g.begin.elapsed:clockT-lineBegan,beat=saying?sat(age*6)*sat((3.45f-age)*2):0;
 float shift=talk==7?(id==0?.122f:id==1?-.191f:.157f):0;
 int tea=talk==19&&id<3&&lineNo>0;
 float response=tea?sat((age-.10f*id)*2.8f):0;
 float glance=tea?(id==0?.41f:id==2?-.47f:lineNo==2?.67f:-.38f):0;
 if(tea)shift=glance*.27f;
 else if(standing)shift+=balance*1.48f-.146f*reach;
 if(guest){
  shift=.145f+.18f*guestPose;
  lean=.052f*guestPose-.022f+.013f*sn(clockT*1.47f);
  saying=guestThanks>.64f;
 }
 float breath=sn(clockT*1.97f+id)*.0035f*(1-swing);
 M pelvis=base;
 M spine=bend(base,0,2,-lean,.0f,.89f);
 for(int k=0;k<3;k++)spine.v[12+k]+=base.v[k]*.012f*move;
 spine=bend(spine,0,1,.135f*move+shift+.035f*beat*sn(age*3.1f),0,0);
 for(int k=0;k<3;k++){spine.v[12+k]-=.88f*breath*spine.v[k+8];spine.v[8+k]*=1+breath;}
 spine=joint(spine,-.042f*swing-.145f*run-.05f*seat-.22f*grip-.103f*reach-.109f*hunch+.008f*sn(2.55f*clockT+id),.937f);
 if(active==scene)Uniform2f(loc("stateFX"),state?state->wetPart[6]:0,state?state->stains[6]:0);
 draw(TOP,spine);
 if(faceID==3||faceID==6||faceID==9||faceID==14||faceID==15){draw(TUNIC,spine);if(!seat)draw(KURTAHEM,spine);}
 else if(faceID==0||faceID==2||faceID==4||faceID==7||faceID==8)draw(COLLAR,spine);
 if((faceID==9||faceID==6)&&!accessory(id))draw(SCARF,spine);
 if(!pack&&!seat&&!coat&&!physicalBoard())wear(id,spine);
 if(active==scene)Uniform2f(loc("stateFX"),state?state->soaked:0,0);
 M head=bend(spine,0,1,-.085f*move+.068f*sn(clockT*.78f+id)-.42f*shift+.058f*beat*sn(age*3.1f+id),0,0);
 for(int k=0;k<3;k++)head.v[12+k]-=.014f*head.v[8+k];
 head=joint(head,.12f*run+.024f*sn(clockT*1.5f+id)+beat*(.051f*sn(age*6.3f)-.027f),1.49f);
 if(tea){
  head=bend(head,0,1,glance*(.67f+.22f*response),0,0);
  head=joint(head,(saying?0:.041f)*sn(6*age+id)*response-.019f,1.55f);
 }
 head=bend(head,0,2,shift*.2f+beat*.036f*cs(age*3.7f),0,1.5f);
 if(guest){
  head=bend(head,0,1,-.59f*shift-.048f*sn(clockT*.78f+id),0,0);
  head=bend(head,0,2,-.117f*guestPose,0,1.52f);
  head=joint(head,.062f*guestPose+.046f*sn(guestThanks*6.1f)*sat(guestThanks),1.49f);
 }
 if(standing){
  head=bend(head,0,1,1.42f*balance+.123f*reach,0,0);
  head=joint(head,-.093f*reach-.094f*hunch-.052f*idle,1.525f);
 }
 if(talk==8||talk==4)annoyed=1;
 float blink=wrap(clockT+id*.87f,3.31f+.137f*(id%5));
 float mouth=saying?lipMotion(id):0;if(g.begin.step)mouth*=beat;
 float mood=annoyed?-.84f:talk==7?(id==1?-.62f:id==0?.25f:.85f):saying?.56f:.08f;
 if(tea)mood=.52f+.42f*response;
 if(standing)mood-=.48f*reach;
 if(guest){
  mood=.16f+.80f*guestPose;
  if(viewfinder){blink=1;mouth=.087f*guestPose;}
 }
 portraitDraw(id,faceID,head,sat(1-ab(blink-.073f)/.073f),mouth,mood);
 if(coat)draw(COAT,spine);
 if(pack)draw(PACK,spine);
 for(int j=0;j<2;j++){
  float sw=legs.foot[j].arm;
  float thigh=legs.thigh[j],knee=legs.knee[j];
  thigh+=(j?.8f:.35f)*air+(j?1.17f:.3f)*grip;
  knee-=.87f*air+.67f*grip;
  if(seat){thigh=1.54f;knee=-1.49f;}
  M hip=joint(pelvis,thigh,.886f),shin=joint(hip,knee,.475f);
  if(active==scene)Uniform2f(loc("stateFX"),state?state->wetPart[1-j+4]:0,state?state->stains[1-j+4]:0);
  draw(j?THIGHL:THIGHR,hip);
  if(active==scene)Uniform2f(loc("stateFX"),state?state->wetPart[1-j+2]:0,state?state->stains[1-j+2]:0);
  draw(j?SHINL:SHINR,shin);
  if(active==scene)Uniform2f(loc("stateFX"),state?state->wetPart[1-j]:0,state?state->stains[1-j]:0);
  draw(j?SHOEL:SHOER,joint(shin,(seat?0:legs.foot[j].pitch)-thigh-knee,.115f));
  if(active==scene)Uniform2f(loc("stateFX"),state?state->soaked:0,0);
  if(!j&&cover>.001f){canopyRig(spine,cover);continue;}
  if(!j&&reach>.001f){visorRig(spine,clockT+.76f*id,reach);continue;}
  if(guest&&!j){
   // One hand rests against the bag strap. Move the wrist outward
   // before the greeting so it never cuts through the shoulder.
   V shoulder=xyz(.201f,0,1.365f),elbow,palm;
   portraitArm(clockT,guestWave,shoulder,&elbow,&palm);
   draw(BICEPR,concat(spine,fitBone(shoulder,elbow,.218f,1.365f,1.063f,1)));
   M fore=concat(spine,fitBone(elbow,palm,.218f,1.063f,.783f,1));
   draw(ARMR,fore);
   M wrist=pose(palm.x,palm.y,palm.z,0,1);
   wrist=bend(wrist,0,2,mix(1.69f,.21f*sn(6.6f*clockT),guestWave),0,0);
   wrist=joint(wrist,mix(-.045f,.084f,guestWave),0);
   draw(GREETING,concat(spine,wrist));continue;
  }
  float upper=-(.37f+.22f*run)*sw*swing-.12f-run*.23f,elbow=.23f+swing*(.23f+run*.83f);
  upper+=grip*2.22f+(j?-.48f:.75f)*air;elbow+=grip*.49f;
  if((talk==19||talk==7)&&id<3&&saying){
   int lead=j==id%2;
   upper+=beat*(lead?.32f:.06f);elbow+=beat*(lead?.94f+.21f*sn(age*4.3f):.14f);
  }
  if(tea){
   float fold=(id==0?j==1:id==1?j==0:j==1)?.68f:.09f;
   upper+=.09f+fold*.16f;elbow+=fold*(.77f+.068f*sn(clockT*2.1f+id));
  }
  if(seat){upper=.43f;elbow=.86f;
   if(g.begin.step||physicalBoard()){
    upper=.734f+.045f*sn(clockT*1.89f+id);elbow=.824f+.087f*sn(4.12f*clockT+id+3.15f*j);
   }
  }
  if(guest&&j){upper=-.16f;elbow=.38f+.21f*guestPose;}
  if(j==0&&wave){upper=.99f;elbow=1.42f+.34f*sn(clockT*5);}
  if(standing){
   upper+=balance*(j?.8f:-.6f)-reach*.089f;
   elbow+=idle*(j?.175f:.089f)+.187f*reach+hunch*(j?.276f:.15f);
  }
  float rest=(1.f-swing)*sn(clockT*1.73f+id+j*2.32f);
  upper+=rest*.035f;elbow+=.083f+.036f*rest;
  M pivot=spine;
  for(int l=0;l<3;l++)pivot.v[12+l]+=spine.v[l]*(j?.027f:-.027f);
  M arm=joint(pivot,upper,1.365f);
  if(standing)arm=bend(arm,0,2,(j?-.081f:.063f)*idle,j?-.218f:.218f,1.365f);
  draw(j?BICEPL:BICEPR,arm);M fore=joint(arm,elbow,1.063f);draw(j?ARML:ARMR,fore);draw(j?HANDL:HANDR,fore);
 }
 if(cover>.001f)canopyProp(spine,cover,id);
}
#include "scenes.h"
#include "opening_stage.h"
static M trawler(float);
static void world(int pass){
 modLoc=loc("model");M id=pose(0,0,0,0,1);
 if(active==scene)Uniform2f(loc("stateFX"),0,0);
 if(g.begin.step||physicalBoard()){openingStage();return;}
 if(g.zone){airportWorld(pass);return;}
 UniformMatrix4fv(modLoc,1,0,id.v);DrawArrays(4,0,meshes[Sealine][0]);
 if(pass==9||!outside(xyz(-12,-90,5),76))draw(Sealine,id);
 draw(TRAWLER,trawler(clockT));
 if((g.stage==19&&g.last.part)||g.stage==20){
  int atBooks=g.stage==19&&g.last.part==1,atPress=g.stage==19&&g.last.part==2;
  float dirBook=atBooks?1:-1,by=atBooks?-27:atPress?27:.72f;
  if(ab(player()->y-by)<14){
   M book=pose(dirBook*12.18f,by,1.114f,dirBook*PI*.5f+.042f,1);
   draw(REGISTER,book);
   if(g.last.dedication)draw(g.last.dedication==1?INSCRIBE0:INSCRIBE1,book);
  }
 }
 for(int j=0;j<8;j++)car(traffic[j],j,pass);
 car(g.auto3,8,pass);
 car(g.parked,9,pass);
 for(int j=10;j<14;j++)car(*streetCar(j),j,pass);
 for(int i=0;i<3+WALKERS;i++){
  Person* q=i<3?&g.p[i]:&walkers[i-3];
  if(inspectCar>=0&&dist(q,traffic[inspectCar].x,traffic[inspectCar].y)<4.25f)continue;
  if(talk==19&&i<3){
   float atTable=i==0?.64f:i==2?2.38f:1.49f;
   body(-10.28f+(i==0?.39f:i==2?.294f:0),(i-1)*.87f,.137f,atTable,1,i,0,0,0,i==0?.045f:i==2?-.03f:.018f,0,0,0,0,q->outfit);
   continue;
  }
  if(i==g.index&&((pass==0&&(talk>=0||viewfinder))||(pass==0&&(viewBlend>.82f||(followDist<.45f&&!castFocus)))||g.drive))continue;
  int rest=i==g.index&&sitting>=0;
  float x=rest?benches[sitting][0]:q->x,y=rest?benches[sitting][1]:q->y;
  body(x,y,i==g.index?ground:floorZ(x,y),q->a,i==0?1.f:.91f+.037f*(i%4),i<15?i:50+i-15,q->gait,q->swing,q->speed,q->lean,i<3,rest,q->coat,i>=3&&cooldown[i-3]>2.4f,q->outfit);
 }
 for(int i=0;i<14;i++){
  float y=(i%7)*9-27,x=i<7?-13.31f:13.31f;
  if(talk==19&&lineNo>0&&i==3)continue;
  if(length2(player()->x-x,player()->y-y)<19)body(x,y,.138f,i<7?PI/2:-PI/2,.97f,i+15,0,0,0,0,0,0,0,talk<0&&shop(player()->x,player()->y)==i,0);
 }
 if(active==scene)Uniform2f(loc("stateFX"),0,0);
 if(pass==0)for(int j=0;j<12;j++)if(splash[j].life>0){
  Plume h=splash[j];float t=1-h.life/.6f;
  for(int k=-1;k<=1;k+=2){
   float angle=j<8?traffic[j].a:j==8?g.auto3.a:shore[j-9].a;
   M water=pose(h.x+.7f*k*cs(angle),h.y-.7f*k*sn(angle),.111f,angle,1);
   for(int n=0;n<2;n++){water.v[n]*=k*(.22f+t*minf(4.4f,h.speed*.78f));water.v[4+n]*=.466f+t;}
   water.v[10]=(.037f+sn(t*PI))*minf(.925f,h.speed*.139f);
   draw(SPRAY,water);
  }
 }
 if(g.stage==4){
  float t=sat((23-g.timer)*.66f);
  draw(PRINT,pose(mix(2.45f,-4.3f,t),mix(32,35.31f,t),1.03f+sn(t*PI)*1.29f,t*7.38f,1.1f));
 }
 float xGuest,yGuest;
 if(pressSubject(&xGuest,&yGuest)){
  float angle=guestFacing;
  body(xGuest,yGuest,.137f,angle,1,62,0,0,0,0,0,0,0,g.press.step==PICKUP&&dist(player(),xGuest,yGuest)<8,1);
 }
 body(2.85f,32,.0f,3.42f,.99f,34,0,0,0,0,0,0,0,targetNear()&&g.stage==3,0);
}
static M vp;
static V eye,front,sun;
static float halfW,halfH;
#include "film.h"
#include "opening_lens.h"
#include "follow.h"
#include "cast_camera.h"
static void view(float dt){
 castFocus=0;
 if(viewfinder){
  float a=g.yaw,b=g.pitch;
  V at=xyz(player()->x,player()->y,ground+heights[g.index]-.117f);
  shot(at,add(at,xyz(sn(a)*cs(b),cs(a)*cs(b),sn(b))),56);
  float alt=bound(sn((g.time-6)*PI/12)*1.06f,.105f,1.2f),az=1.41f-2.64f*sat((wrap(g.time,24)-6.3f)/11.55f);
  sun=xyz(sn(az)*cs(alt),cs(az)*cs(alt),sn(alt));return;
 }
 if(g.begin.step||physicalBoard()){openingLens();return;}
 Person*p=player();
 float a=g.yaw,b=g.pitch;
 if(g.drive){a+=carLook;b=bound(b-.082f,-.75f,.31f);}
 front=xyz(sn(a)*cs(b),cs(a)*cs(b),sn(b));
 float v=viewBlend,dist=(g.drive?maxf(5.21f,g.zoom+3.01f):g.zoom)*(1-v),side=g.shoulder*(g.drive?.43f:1.f)*(1-v);
 float h=ground+1.362f+v*(heights[g.index]-1.532f)+g.drive*(-.102f+(g.auto3.type?-.17f:.096f)*v)-(sitting>=0?.42f:0);
 V pivot=xyz(sitting>=0?benches[sitting][0]:p->x,sitting>=0?benches[sitting][1]:p->y,h);
 if(g.drive)pivot=add(pivot,mul(xyz(sn(g.auto3.a),cs(g.auto3.a),0),.69f*v));
 V offset=add(mul(front,-dist),xyz(cs(a)*side,-sn(a)*side,0));
 float frac=1;
 for(int k=1;k<=72;k++){
  V q=add(pivot,mul(offset,k/72.f));
  if(g.zone?(q.z<.33f||q.z>(g.zone>=ROOM?3.08f:5.85f)||interiorSolid(q.x,q.y,.105f)):(q.z<.35f||(q.z>2.75f&&ab(q.x-coast(q.y))>5.9f&&q.y>-32)||inRect(q.x,q.y,q.z,.141f)||(!g.drive&&(carAt(q.x,q.y,&g.auto3,.14f)||carAt(q.x,q.y,&g.parked,.14f)||carAt(q.x,q.y,&g.roadster,.14f))&&q.z<2.12f))){frac=(k-1)/72.f;break;}
 }
 float allowed=dist*frac;followDist=minf(allowed,mix(followDist,allowed,sat(dt*12)));
 eye=add(pivot,mul(offset,dist>.01f?followDist/dist:0));
 halfW=(float)tan((g.fov+(g.drive?6:0))*PI/360);halfH=halfW*.5625f;
 direction();
 roadLens();
 if(inspectCar>=0||(g.drive&&v>.8f)){
  Car ride=inspectCar<0?g.auto3:traffic[inspectCar];
  M ref=pose(ride.x,ride.y,0,ride.a,1);
  const float*d=seats[ride.type];
  V at=xyz(0,d[1]+.11f,d[2]+.56f);
  if(inspectCar>=0&&inspectView==0)shot(point(ref,xyz(-2.41f,d[1]+.729f,d[2]+.748f)),point(ref,xyz(0,d[1]+.139f,d[2]+.64f)),55);
  else if(inspectCar>=0&&inspectView==1)shot(point(ref,xyz(-.35f,d[1]+2.79f,d[2]+.91f)),point(ref,at),47);
  else if(inspectCar>=0&&inspectView==3)shot(point(ref,xyz(-2.39f,d[1]+1.786f,d[2]+1.139f)),point(ref,xyz(0,d[1]+.124f,d[2]+.165f)),56);
  else{
   float angle=inspectCar<0?carLook:0,look=inspectCar<0?bound(b-(ride.type?.021f:.035f),-.68f,.36f):-.342f;
   V seatEye=xyz(d[0],d[1]+(ride.type?.096f:.064f),d[2]+(ride.type?.698f:.737f));
   shot(point(ref,seatEye),point(ref,add(seatEye,xyz(sn(angle)*cs(look),cs(angle)*cs(look),sn(look)))),ride.type?85:93);
  }
 }
 castShot();
 float alt=bound(sn((g.time-6)*PI/12)*1.06f,.105f,1.2f),az=1.41f-2.64f*sat((wrap(g.time,24)-6.3f)/11.55f);
 sun=xyz(sn(az)*cs(alt),cs(az)*cs(alt),sn(alt));if(g.flight>0)sun=xyz(.18f,.94f,.29f);
}
static void common(U id){
 useProgram(id);vector("sun",sun);scalar("day",g.begin.step||physicalBoard()?1:g.flight>0?.77f:skyDay);scalar("warm",sat((.58f-sun.z)*2.3f));
 scalar("storm",g.zone||inFlat()?0:storm);scalar("zone",(g.begin.step||physicalBoard())?(inFlat()?5:6):g.flight>0?4:g.zone);scalar("wet",g.wet);scalar("seconds",clockT);
 scalar("heat",g.weather==3?1.f:sat((heat-.74f)*4));
 scalar("inside",g.begin.step||physicalBoard()||g.zone||shop(player()->x,player()->y)>=0?1.f:0);
 Uniform2f(loc("resolution"),(float)scrW,(float)scrH);
}
static float facadeCentre;
static void frontages(M light){
 static V prev;
 static float dayAt=-1,stormAt=-1,wetAt=-1;
 V change=minus(sun,prev);
 if(g.zone||(ab(eye.y-facadeCentre)<14 && dot(change,change)<.0000625f&&ab(dayAt-skyDay)<.025f&&ab(stormAt-storm)<.04f&&ab(wetAt-g.wet)<.05f))return;
 facadeCentre=eye.y;prev=sun;dayAt=skyDay;stormAt=storm;wetAt=g.wet;
 for(int i=0;i<2;i++){
  V e=xyz(coast(facadeCentre),facadeCentre,9.5f),d=xyz(i?1:-1,0,0);
  M proj=camera(e,d,40,9.5f,1,0,0);
  bind(12+i,0);begin(facade[i]);common(scene);modLoc=loc("model");
  mat("view",proj);mat("light",light);
  vector("eye",e);scalar("reflected",4);Uniform2f(loc("stateFX"),0,0);
  UniformMatrix4fv(modLoc,1,0,pose(0,0,0,0,1).v);
  DrawArrays(4,meshes[Block_00][0],meshes[RICK][0]-meshes[Block_00][0]);
  BindFramebuffer(36160,0);bind(12+i,facade[i].col);GenerateMipmap(3553);TexParameteri(3553,10241,9987);
 }
}
#include "harbour.h"
#include "sunlight.h"
#include "print_camera.h"
static void render(float dt){
 view(dt);
 int ss=superSample?2:1;
 sizeSurface(superSample?&highT:&mainT,superSample?highGlass:refractT,scrW*ss,scrH*ss);
 Target frame=superSample?highT:mainT;
 bind(6,frame.col);bind(8,frame.depthID);
 BindVertexArray(vao);Enable(2929);Disable(3042);
 float ay=(g.begin.step||physicalBoard())?0:g.zone?2:bound(eye.y,-108.f,27.f);
 int stageRoom=g.begin.step||physicalBoard();
 M light=stageRoom?sunMatrix(xyz(0,0,0),8,3072):sunMatrix(xyz(coast(ay),ay,0),42,3072);
 int closeSun=!stageRoom&&!g.zone&&skyDay>.05f;
 M tight=sunMatrix(add(eye,mul(front,4.3f)),8,2048);
 sunPass(sunT,light,1);
 if(closeSun)sunPass(closeT,tight,15);
 useProgram(scene);mat("closeLight",tight);scalar("hasClose",closeSun);
 if(!stageRoom)frontages(light);
 int harbourView=(!g.begin.step&&!physicalBoard()&&!g.zone&&eye.y< -25.f);
 if(harbourView){common(scene);mat("light",light);seaReflection();}
 M left=camera(xyz(-14.94f-eye.x,eye.y,eye.z),xyz(-front.x,front.y,front.z),halfW,halfH,0,0,0);
 M right=camera(xyz(14.94f-eye.x,eye.y,eye.z),xyz(-front.x,front.y,front.z),halfW,halfH,0,0,0);
 for(int k=(g.begin.step||physicalBoard()||g.zone)?0:eye.y< -37.f&&front.y<-.77f?1:3;k>=0;k--){
  V e=eye,d=front,R,Up;
  if(k==1){e.z=-e.z;d.z=-d.z;}
  if(k==2||k==3){e.x=(k==2?-14.94f:14.94f)-eye.x;d.x=-d.x;}
  passEye=e;passDir=d;cone=length2(halfW,halfH);
  M m=camera(e,d,halfW,halfH,0,&R,&Up);
  if(!k)vp=m;
  Target t=k==0?frame:k==1?streetT:k==2?westT:eastT;
  if(k)bind(k+1,0);
  begin(t);common(sky);vector("front",d);vector("upV",Up);vector("rightV",R);DrawArrays(4,0,3);
  common(scene);Uniform2f(loc("resolution"),(float)t.w,(float)t.h);mat("view",m);mat("light",light);mat("leftCam",left);mat("rightCam",right);
  scalar("harbourView",harbourView);vector("vessel",trawlerPose(clockT));
  scalar("facadeCentre",facadeCentre);vector("eye",e);vector("hero",xyz(player()->x,player()->y,0));scalar("headlamps",g.drive?1:0);scalar("reflected",(float)k);
  if(!k&&!g.zone&&!g.begin.step&&!physicalBoard()){
   static const char* at[]={"people[0]","people[1]","people[2]","people[3]","people[4]","people[5]","people[6]","people[7]","people[8]","people[9]","people[10]","people[11]","people[12]","people[13]","people[14]","people[15]","people[16]","people[17]","people[18]","people[19]","people[20]","people[21]","people[22]","people[23]","people[24]"};
   for(int n=0;n<3+WALKERS;n++){
    Person* person=n<3?&g.p[n]:walkers+n-3;
    int seen=!(n==g.index&&g.drive)&&!(inspectCar>=0&&dist(person,traffic[inspectCar].x,traffic[inspectCar].y)<4.25f);
    vector(at[n],xyz(person->x,person->y,seen?sat(1.f-maxf(0,person->z-.14f)*1.5f):0));
   }
   static const char* dims[]={"footprint[0]","footprint[1]","footprint[2]","footprint[3]","footprint[4]","footprint[5]","footprint[6]","footprint[7]","footprint[8]","footprint[9]","footprint[10]","footprint[11]","footprint[12]","footprint[13]"};
   static const char* tags[]={"fleet[0]","fleet[1]","fleet[2]","fleet[3]","fleet[4]","fleet[5]","fleet[6]","fleet[7]","fleet[8]","fleet[9]","fleet[10]","fleet[11]","fleet[12]","fleet[13]"};
   for(int n=0;n<14;n++){
    Car v=*streetCar(n);
    vector(dims[n],xyz(halfWid[v.type],halfLen[v.type],v.type?axle[v.type]:.991f));
    vector(tags[n],xyz(blocksInspection(n)?999.f:v.x,v.y,v.a));
   }
  }
  world(k);
  if(k)bind(k+1,t.col);
  if(!k&&!g.zone&&!g.begin.step&&!physicalBoard()){bind(5,superSample?highGlass:refractT);CopyTexSubImage2D(3553,0,0,0,0,0,frame.w,frame.h);draw(PANES,pose(0,0,0,0,1));
    for(int j=0;j<14;j++){
     Car car0=*streetCar(j);if(stripped(j)||blocksInspection(j))continue;
     M glazing=pose(car0.x,car0.y,0,car0.a+PI,1);
     int operated=j<8||j>=11;
     int ours=j==8&&g.drive;
     float speed=ours?bladeHz:operated&&storm>.11f?.67f+storm*.27f:0;
     float cycle=ours?stroke:speed>0?wrap(clockT*.94f+.217f*j,1):0;
     vector("blade",xyz(cycle,speed,(float)plateID(j,car0.type)));
     draw(RICKGLASS+car0.type,glazing);
     if(car0.type==5&&j==3)draw(HARDGLASS,glazing);
    }
   }
 }
 BindFramebuffer(36160,0);Clear(0x4000);Viewport(screenX,screenY,scrW,scrH);Disable(2929);
 common(post);scalar("inCabin",(inspectCar>=0?inspectView==2:g.drive&&viewBlend>.80f)?1.f:0.f);scalar("fine",superSample);Uniform2f(loc("viewExtent"),halfW,halfH);
 float focus=castFocus;
 if(inspectCar>=0&&inspectView!=2)focus=inspectView==3?4.15f:3.81f;
 else if(talk>=0&&talk!=4&&talk!=6&&talk!=10&&talk!=11&&talk!=13&&talk!=19)focus=talk==7?2.10f:3.22f;
 if(talk==21||talk==22)focus=lineNo==1?0:2.53f;
 if(viewfinder)focus=dist(player(),portraitX(),-90.2f)+.54f;
 if(g.begin.step)focus=g.begin.step==ANSWER||g.begin.step==HAND_IN?.94f:g.begin.step==OFFER_A||g.begin.step==OFFER_G?2.13f:0;
 scalar("focusRange",focus);
 V distant=add(eye,mul(sun,580));
 V clip=point(vp,distant);float w=dot(front,sun)*580;
 if(w>24&&!g.zone&&!g.begin.step&&!physicalBoard())vector("solar",xyz(.5f+.5f*clip.x/w,.5f+.5f*clip.y/w,1));
 else vector("solar",xyz(0,0,0));
 DrawArrays(4,0,3);
 if(exposePrint)developPrint();
}
