// Local coordinates stay fixed to the glass as the vehicle turns.
// The front panes store distance up the rake, in metres, in T.y.
uniform vec3 blade; // phase, cycles per second, car identity
float bladePass(vec2 p, float reach, float arc, inout float film){
 float phase=blade.x;
 float angle=.056+arc*(.5-.5*cos(phase*6.2831853));
 vec2 ax=vec2(cos(angle),sin(angle));
 vec2 arm=vec2(dot(p,ax),dot(p,vec2(-ax.y,ax.x)));
 float radius=length(p);
 float aa=min(.012,max(.0008,.59*fwidth(arm.y)));
 float rubber=length(arm-vec2(clamp(arm.x,.119,reach),0.));
 float shank=length(arm-vec2(clamp(arm.x,0.,reach*.54),-.009));
 float solid=1.-smoothstep(-aa,aa,min(min(rubber-.008,shank-.005),radius-.017));
 float theta=atan(p.y,p.x);
 if(blade.y>0.&&radius>.115&&radius<reach+.006&&theta>.055&&theta<arc+.056){
  // Invert both halves of the cosine stroke to find the time of last contact.
  float hit=acos(clamp(1.-2.*(theta-.056)/arc,-1.,1.))/6.2831853;
  float age=min(fract(phase-hit),fract(phase+hit))/blade.y;
  film=min(film,smoothstep(.064,1.34,age));
 }
 return solid;
}
vec4 bead(vec2 uv,float freq,float water){
 vec2 cell=floor(uv*freq);
 float seed=hash(cell);
 vec2 offset=vec2(hash(cell+.57),hash(cell-.83))-.5;
 float t=fract(seed+seconds*(.057+.128*seed));
 float life=smoothstep(0.,.083,t)*(1.-smoothstep(.82,1.,t));
 vec2 q=fract(uv*freq)-.5-offset*.42;
 q.y+=.107*(t*t*t-.5);
 q.y*=.93-.27*smoothstep(.61,.96,t);
 float r=.074+.109*seed;
 float aa=clamp(.45*fwidth(q.x)+.45*fwidth(q.y),.014,.17);
 float weight=life*(1.-smoothstep(r-aa,r+aa,length(q)))*smoothstep(.08,.34,water-seed*.53);
 float glint=1.-smoothstep(.014,r*.64,length(q-vec2(.3,.48)*r));
 return vec4(q*weight/r,glint*weight,weight);
}
vec3 monsoonGlass(vec3 surface,vec2 sampleAt,float dist){
 bool autoGlass=T.x>.1&&T.x<.36;
 bool frontPane=T.x>.1;
 vec2 u=frontPane?vec2(J.x,T.y):vec2(J.y+.86*J.x,J.z);
 float film=1.,mask=0.;
 if(frontPane&&dist<24.){
  if(autoGlass)mask=bladePass(u-vec2(-.070,.024),.55,2.78,film);
  else{
   float a=bladePass(u-vec2(-.504,.024),.646,1.77,film);
   float b=bladePass(u-vec2(.101,.024),.56,1.77,film);
   mask=max(a,b);
  }
 }
 float water=storm*film*(1.-smoothstep(3.,9.,dist));
 if(storm>.001 && dist<9.){
  u.x+=1.742*blade.z;
  vec4 rain=bead(u,37.,water)+.65*bead(u.yx*vec2(1.,1.14)+.713,83.,water).yxzw;
  vec2 samplePoint=clamp(sampleAt+rain.xy*.023/max(1.,dist),vec2(.007),vec2(.993));
  vec3 scatter=textureLod(throughGlass,samplePoint,0.).rgb;
  surface=mix(surface,scatter.rgb*vec3(1.,1.01,1.08),.72*clamp(rain.a,0.,1.));
  surface+=vec3(.72,.84,.93)*(.18+.41*day)*rain.z-.081*rain.a;
 }
 return mix(surface,vec3(.043,.054,.061)*(.63+.56*day),mask);
}
