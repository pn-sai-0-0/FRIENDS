// Evaluate nearby geometry against the receiver plane in eye space.
uniform vec2 viewExtent;
vec3 eyePoint(vec2 p,float z){return vec3((p*2.-1.)*viewExtent,1.)*z;}
vec3 offsetAt(vec2 pixel,vec3 centre,vec2 shift){
 vec2 p=pixel+shift;
 return eyePoint(p,distanceAt(p))-centre;
}
float indirectOcclusion(vec2 uv,float z){
 if(z>=38.)return 1.;
 vec2 stepUV=1./vec2(textureSize(depthTap,0));
 // Match the nearest depth texel, including at 2x render resolution.
 vec2 p=(floor(uv*vec2(textureSize(depthTap,0)))+.5)*stepUV;
 z=distanceAt(p);
 vec3 o=eyePoint(p,z);
 vec3 a=offsetAt(p,o,vec2(stepUV.x,0.)),b=-offsetAt(p,o,vec2(-stepUV.x,0.));
 vec3 c=offsetAt(p,o,vec2(0.,stepUV.y)),d=-offsetAt(p,o,vec2(0.,-stepUV.y));
 vec3 normal=cross(abs(a.z)<abs(b.z)?a:b,abs(c.z)<abs(d.z)?c:d);
 float n2=dot(normal,normal);
 if(n2<1.e-19)return 1.;
 normal*=inversesqrt(n2);
 if(dot(normal,o)>0.)normal*=-1.;
 float radius=clamp(.078*z,.078,.615);
 float px=min(.11,radius/(2.*z*viewExtent.y));
 float occ=0.;
 const mat2 spiral=mat2(-.737369,.675490,-.675490,-.737369);
 vec2 dir=vec2(.976,.217);
 for(int j=0;j<22;j++){
  float x=(float(j)+1.)/22.;
  vec2 p2=p+dir*vec2(viewExtent.y/viewExtent.x,1.)*(.87*stepUV.y+x*x*px);
  p2=(floor(p2/stepUV)+.5)*stepUV;
  vec3 delta=eyePoint(p2,distanceAt(p2))-o;
  float d2=dot(delta,delta);
  float alignment=max(0.,dot(delta,normal)*inversesqrt(max(1.e-10,d2))-.074);
  occ+=alignment*(1.-smoothstep(.002,.91,d2/(radius*radius)));
  dir=spiral*dir;
 }
 return 1.-min(.366,occ*.084)*(1.-smoothstep(22.,38.,z));
}
