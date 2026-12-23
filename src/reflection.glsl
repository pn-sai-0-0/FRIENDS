// Two off-screen side elevations preserve window, balcony and tree silhouettes.
// Map a world-space ray to the road's tangent and then into an elevation.
uniform sampler2D facadeL,facadeR;
uniform float facadeCentre;
vec3 streetRadiance(vec3 p,vec3 v,float blur){
 vec3 skyLit=sky(v);
 if(reflected>0. || zone!=0.)return skyLit*(.29+.71*smoothstep(-.45,.18,v.z));
 float slope=.011*max(0.,-p.y-46.);
 float offset=p.x+.0055*pow(max(0.,-p.y-46.),2.);
 float directX=v.x-v.y*slope;
 float signX=directX>.0?1.:-1.;
 float run=max(.01,(6.91-offset*signX)/max(.0001,abs(directX)));
 vec3 hit=p+v*run;hit.y-=facadeCentre;
 vec2 uv=vec2(.5-signX*hit.y/80.,hit.z/19.);
 float span=(1.-smoothstep(36.,40.,abs(hit.y)))*(1.-smoothstep(17.7,19.,hit.z));
 vec4 facade=signX<0.?textureLod(facadeL,uv,blur):textureLod(facadeR,uv,blur);
 vec3 L=mix(skyLit,facade.rgb/max(.035,facade.a),clamp(span*facade.a,0.,1.));
 float groundZ=p.z/max(.0001,-v.z);
 vec2 q=p.xy+v.xy*groundZ;q.x+=.0055*pow(max(0.,-q.y-46.),2.);
 float pavement=smoothstep(4.18,4.39,abs(q.x));
 float lum=mix(.24,.36,pavement)+.06*noise(q*.72);
 vec3 road=lum*mix(vec3(.32,.42,.58),vec3(.96,.932,.89),day)*(1.-.38*wet);
 return mix(road,L,smoothstep(-.034,.034,v.z+max(.01,p.z)/min(run,50.)));
}
vec3 lacquer(vec3 c,vec3 v,vec3 n,vec3 illumination,float litSun,float specVisibility,float visibility){
 vec3 outward=faceforward(n,v,n);
 vec3 r=reflect(v,outward),H=normalize(sun-v);
 float nv=clamp(dot(outward,-v),0.,1.),ndh=clamp(dot(outward,H),0.,1.), nl=max(.0,dot(outward,sun)), vh=clamp(dot(-v,H),0.,1.), edge=pow(1.-nv,5.);
 float rough=.132+.09*(1.-wet), alpha2=pow(rough,4.),a=1.-ndh*ndh*(1.-alpha2);
 float spec=alpha2/(3.14159*a*a);
 float brdf=spec*(.043+.957*pow(1.-vh,5.))/(4.*(.935*nv+.065)*(.935*nl+.065));
 vec3 e=streetRadiance(P,r,1.07+rough*2.);
 vec3 tint=pow(max(c,vec3(.001)),vec3(2.2));
 vec3 pigment=tint*illumination*illumination*.62*(.66+.34*nv);
 vec3 flake=tint*(.21+.45*(1.-nv))*e*e;
 vec3 specular=e*e*((.12+.19*(1.-nv)+.675*edge)*(.66+.39*nv));
 vec3 glint=mix(vec3(1.,.985,.952),vec3(1.21,.692,.33),warm)*litSun*specVisibility*nl;
 vec3 finishColor=(pigment*(.96-.95*edge)+flake+specular)*(.83+.17*max(0.,n.z))*visibility;
 finishColor+=glint*(brdf*.27+pow(ndh,105.)*.112*tint);
 return sqrt(max(finishColor,vec3(0.)));
}
