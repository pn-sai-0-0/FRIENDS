uniform vec3 footprint[14];
float skySlice(vec2 xy,float layer){
 vec2 base=vec2(mod(layer,4.)*1024.,floor(layer*.25)*128.);
 return textureLod(cloudField,(base+xy)/vec2(4096.,1152.),0.).a;
}
float openSkyAt(vec3 p){
 float offset=p.x+.0055*pow(max(0.,-p.y-46.),2.);
 vec2 xy=vec2((p.y+122.)*6.4,64.+offset/.171875);
 float w=(1.-smoothstep(9.25,10.91,abs(offset)))*(1.-smoothstep(7.5,9.,p.z));
 w*=smoothstep(.4,3.,xy.x)*(1.-smoothstep(1021.,1023.6,xy.x));
 if(w<=0.)return 1.;
 float h=clamp((p.z-.152)*4.-.5,0.,34.999);
 float a=skySlice(xy,floor(h));
 float b=skySlice(xy,floor(h)+1.);
 return mix(1.,mix(a,b,fract(h)),w);
}
// Keep the darkest patch underneath the wheel that touches the road.
// The reduced front track of an auto gives it a single central front pad.
float chassis(vec2 d,vec3 car){
 vec2 local=abs(d);
 float track=d.y>0.&&car.y<1.55?0.:car.x-.10;
 vec2 tyre=(local-vec2(track,car.z))*vec2(4.82,4.26);
 float contact=exp(-dot(tyre,tyre));
 vec2 edge=max(local-car.xy+vec2(.081,.169),0.);
 float belly=exp(-dot(edge,edge)*10.1);
 float ambient=exp(-dot(edge,edge)*1.25);
 return min(.991,.626*belly+.211*ambient+.85*contact);
}
