// Finite room boxes behind the waterfront windows, in window-local space.
// Every room stays put when the viewer moves and when the camera is mirrored.
vec3 apartment(vec3 ray,vec3 n,float id,vec2 uv,float distanceToPane){
 vec3 xaxis=normalize(vec3(-n.y,n.x,0.));
 vec3 d=vec3(dot(ray,xaxis),ray.z,max(.015,-dot(ray,n)));
 vec2 randomRoom=vec2(hash(vec2(id,.82)),hash(vec2(id,17.3)));
 float depth=1.2+randomRoom.x*1.2;
 vec2 opening=vec2(.42,.33);
 vec2 origin=(uv-.5)*opening+vec2(.5,.49);
 vec2 edge=mix(vec2(.0),vec2(1.),step(vec2(0.),d.xy));
 vec2 hitWall=(edge-origin)/vec2(abs(d.x)<.00001?.00001:d.x,abs(d.y)<.00001?.00001:d.y);
 hitWall=mix(hitWall,vec2(2000.),lessThan(abs(d.xy),vec2(.00001)));
 float farEnd=depth/d.z;
 float hit=min(min(hitWall.x,hitWall.y),farEnd);
 vec3 p=vec3(origin,0.)+d*hit;
 bool side=hitWall.x<min(hitWall.y,farEnd);
 float along=side?p.z/depth:p.x;
 float corner=min(min(p.y,1.-p.y),min(along,1.-along));
 float lamps=step(.31,randomRoom.x)*smoothstep(.24,.83,1.-day+warm*.6);
 vec3 lampColor=mix(vec3(.96,.57,.24),vec3(.99,.817,.55),randomRoom.y);
 vec3 wall=mix(vec3(.52,.415,.323),vec3(.48,.58,.61),randomRoom.x);
 vec3 light=vec3(.53,.61,.77)*(.06+.58*day)+lampColor*lamps*(.68+.46*p.y);
 if(hit==hitWall.y){
  if(d.y>0.){
   wall=vec3(.81,.78,.68);
   vec2 q=vec2(p.x-.5,p.z/depth-.46);
   wall+=lampColor*(.3+lamps*2.)*exp(-78.*dot(q,q));
  }else{
   wall=vec3(.277,.179,.115);
   wall*=.71+.29*smoothstep(0.,.057,fract(p.x*13.));
  }
 }else{
  // Skirting, a doorway, framed pictures and timber shelving.
  wall*=.64+.36*smoothstep(.0,.12,max(0.,corner));
  if(p.y<.056||p.y>.944)wall*=.41;
  if(abs(along-(.19+randomRoom.x*.12))<.094&&p.y<.76)wall*=.246;
  vec2 art=abs(vec2(along-.584,p.y-.605));
  if(art.x<.127&&art.y<.102)wall=art.x<.109&&art.y<.083?vec3(.233,.37,.399):vec3(.125,.077,.041);
  if(along>.757&&along<.957&&p.y<.67)wall=mix(vec3(.136,.081,.053),vec3(.26,.188,.104),smoothstep(.08,.22,fract(p.y*8.)));
  if(side)light*=.79;
 }
 vec3 inner=wall*light;
 vec2 shade=uv-.5;
 float lace=smoothstep(.285+.133*randomRoom.y,.298+.133*randomRoom.y,abs(shade.x+.008*sin(shade.y*9.)));
 float blind=.15*step(.66,randomRoom.y)*step(.57,uv.y)*step(.23,fract(uv.y*32.));
 inner=mix(inner,light*vec3(.54,.44,.36)*(.87+.13*cos(uv.x*126.)),max(lace*.94,blind));
 float fres=pow(1.-clamp(abs(dot(n,ray)),0.,1.),5.);
 vec3 r=reflect(ray,n);
 vec3 see=streetRadiance(P,r,.91);
 see*=.52+.48*smoothstep(-.42,.08,r.z);
 float clean=.88+.12*noise(P.yz*11.);
 return mix(inner*clean,see*vec3(.748,.858,.947),.18+.72*fres);
}
