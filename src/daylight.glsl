// Hardware depth comparison with a tent kernel. Both cascade cameras snap
// independently to their own texel grid. Pixel offsets are in light space.
uniform sampler2DShadow closeDepth;
uniform mat4 closeLight;
uniform float hasClose;
float filteredSun(sampler2DShadow map,vec3 uv,float stepWorld,float baseBias){
 vec2 size=vec2(textureSize(map,0));
 vec2 px=uv.xy*size;
 vec2 centre=floor(px+.5);
 vec2 delta=px+.5-centre;
 vec2 lo=3.-2.*delta,hi=1.+2.*delta;
 vec2 a=(centre-1.5+(2.-delta)/lo)/size;
 vec2 b=(centre+.5+delta/hi)/size;
 float z=uv.z-stepWorld*baseBias/145.;
 float row0=lo.x*texture(map,vec3(a,z))+hi.x*texture(map,vec3(b.x,a.y,z));
 float row1=lo.x*texture(map,vec3(a.x,b.y,z))+hi.x*texture(map,vec3(b,z));
 return .0625*dot(vec2(row0,row1),vec2(lo.y,hi.y));
}
float shade(){
 float nl=clamp(abs(dot(sun,normalize(N))),0.,1.);
 float slope=sqrt(max(.0,1.-nl*nl))/max(.17,nl);
 float bias=min(4.35,.26+1.46*slope);
 float fade=smoothstep(.46,.498,max(abs(S.x-.5),abs(S.y-.5)));
 float wide=1.;
 if(fade<1.&&S.z>.001&&S.z<.999){
  float gap=(zone>=5.?16.:84.)/3072.;
  wide=mix(filteredSun(shadows,S,gap,bias),1.,fade);
 }
 if(hasClose<.5||reflected>.5)return wide;
 vec3 q=(closeLight*vec4(P,1.)).xyz*.5+.5;
 float edge=max(abs(q.x-.5),abs(q.y-.5));
 if(edge>=.497||q.z<.001||q.z>.999)return wide;
 float tight=filteredSun(closeDepth,q,16./2048.,bias);
 return mix(tight,wide,smoothstep(.403,.497,edge));
}
