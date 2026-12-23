 float asphalt=0.,puddleDepth=0.;
 vec2 bump=vec2(0.);
 float micro=1.;
 if(f==18.)base=headSurface(skin);
 if(f==19.){
  float strand=.52*noise(vec2((J.x+J.y)*1400.,J.z*73.))+.48*noise(vec2((J.x+J.y)*345.,J.z*35.));
  base*=.61+.75*strand;
 }
 if(f==38.){
  // Warp and weft run down the garment even as the wearer turns.
  base=dye;
  float wave=noise(vec2(J.z*31.,J.x*22.));
  vec2 uv=vec2(atan(J.x,J.y)*.166,J.z+.003*wave);
  float edge=abs(J.x)+.05*max(0.,J.z-1.25);
  float placket=step(0.,J.y)*smoothstep(1.205,1.217,J.z)*(1.-smoothstep(.021,.025,edge));
  float trim=max(placket,1.-smoothstep(.016,.023,abs(J.z-.691)));
  vec2 z=uv*vec2(16.,14.);
  z.x+=mod(floor(z.y),2.)*.5;
  vec2 q=abs(fract(z)-.5);
  float flower=1.-smoothstep(.089,.121,q.x+q.y);
  float petals=1.-smoothstep(.081,.128,min(length(q-vec2(.112,.021)),length(q-vec2(.018,.123))));
  float nearLimit=1.-smoothstep(.17,.58,length(fwidth(z)));
  base=mix(base,vec3(.78,.67,.43),nearLimit*(flower*.38+.44*petals));
  base=mix(base,vec3(.18,.256,.222),trim*.8);
  float threads=abs(fract((uv.y+uv.x)*120.)-.5);
  base=mix(base,vec3(.86,.621,.311),trim*(.31+.48*nearLimit*threads));
 }
 if(f==38.||f==7.||f==14.||f==20.||f==21.||f==22.){
  vec2 uv=vec2(J.x+J.y*.593,J.z+J.y*.18);
  vec4 s=detail(uv*2.96,vec2(1.,1.));
  float fold=noise(uv*vec2(14.,7.))-.5;
  base*=.902+.195*s.r+.17*fold;
  if(f==20.)base+=.027*s.r;
  n=normalize(n+vec3(s.g-.5,s.b-.5,fold)*.146);
 }
 if(zone==0. && f==1. && P.z<.032 && abs(P.x)<4.29){
  vec4 s=detail(P.xy*.304,vec2(0.));
  vec4 j=detail(P.yx*.617+vec2(.316,.277),vec2(0.));
  vec4 q=mix(s,j,.26);
  vec2 u=P.xy;
  asphalt=1.;
  float flood=noise(u*.73)*.68+noise(u*2.66)*.24+noise(u*12.)*.08;
  float rut=1.-smoothstep(.06,.43,abs(abs(abs(u.x)-1.54)-.692+flood*.091));
  puddleDepth=wet*smoothstep(.374,.633,flood+.073*wet-.056*q.a-.104*rut);
  float grit=q.r*.74+q.a*.26;
  micro=mix(.53+.91*grit,1.,puddleDepth)-.084*rut;
  if(base.r>.58){
   float paint=smoothstep(.21,.35,grit+noise(u*9.)*.103-.047*noise(u*3.6));
   float scuff=(1.-smoothstep(.78,.97,noise(u*vec2(8.,1.35))));
   paint*=mix(.63,1.,scuff);
   base=mix(vec3(.245,.236,.237),base,paint*.86);
  }else base*=vec3(.932,.985,.922);
  base*=micro;
  bump=(q.gb-.5)*(1.-puddleDepth*.963);
  n=normalize(n+vec3(bump,0.)*.795);
 }else if(zone==0. && f==0. && abs(P.x)>4.39&&abs(P.x)<7.55&&P.z<.143&&n.z>.82){
  vec4 q=detail(P.xy*.396,vec2(0.,1.));
  base*=.218+q.r*1.51;
  bump=q.gb-.5;
  n=normalize(n+vec3(bump,0.)*1.12);
 }else if(f==0.&&P.z>.151 && (abs(P.x)>6.43||zone>0.) && abs(n.z)<.47){
  vec2 u=abs(n.x)>.61?P.yz:P.xz;
  vec4 s=detail(u*.291,vec2(1,0));
  vec4 j=detail(u*.94,vec2(1,0));
  vec2 grain=(.64*s.gb+.36*j.gb-.5);
  base*=.36+.896*s.r+.32*j.r;
  base=mix(base,vec3(.292,.259,.203),.48*(1.-smoothstep(.25,.66,s.a)));
  n=normalize(n+vec3(grain.x*abs(n.y),grain.x*abs(n.x),grain.y)*.54);
 }
