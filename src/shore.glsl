 if(f==32.){
  vec2 drift=vec2(P.x+P.z*.326,P.y-P.z*.69);
  vec2 seam=vec2(P.y-P.x*.94,P.z+.24*P.x);
  vec4 m=detail(drift*.51,vec2(1.,0.));
  vec4 grit=detail(seam*.64,vec2(0.,0.));
  float mineral=noise(drift*2.2)*.77+.23*noise(seam*9.);
  float split=abs(fract(.89*P.z-P.x*.58+.16*mineral+.129*noise(seam*5.))-.47);
  float salt=smoothstep(.46,.63,mineral)*(.12+.34*grit.r);
  float tide=1.-smoothstep(-1.8,-.72,P.z+.36*mineral);
  base*=.268+grit.r*.77+.522*m.r;
  base=mix(base,vec3(.578,.55,.496),salt*(.33+.64*abs(n.z)));
  base*=1.-.37*(1.-smoothstep(.003,.021,split));
  base=mix(base,base*vec3(.43,.622,.447),tide);
  n=normalize(n+vec3(grit.g-.5,m.g-.5,m.b-.5)*.76);
 }
 if(zone==0.&&P.y< -151.&&P.z>0.&&f==0.){
  vec2 uv=vec2(P.x+P.y*.27,P.z);
  float soot=noise(uv*vec2(1.12,.134))+.28*noise(uv*1.64);
  base*=.787+.224*soot+.162*noise(uv*4.1);
  base*=1.-.18*(1.-smoothstep(.1,1.21,P.z));
 }
