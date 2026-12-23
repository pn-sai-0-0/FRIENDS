in vec3 J;
uniform vec3 acting,sculpt,gazeDrive;
uniform sampler2D portrait,detailMap;
vec4 detail(vec2 uv,vec2 tile){
 vec2 a=dFdx(uv)*.5,b=dFdy(uv)*.5;
 vec2 sampleUV=(tile+.007+.986*fract(uv))*.5;
 return textureGrad(detailMap,sampleUV,a,b);
}
vec3 headSurface(vec3 skin0){
 float x=abs(J.x), z=J.z;
 float front=smoothstep(.024,.098,J.y);
 vec3 pigment=texture(portrait,T).rgb;
 float sides=(1.-smoothstep(.063,.087,x))*smoothstep(.018,.071,J.y);
 float fade=smoothstep(1.516,1.532,z)*(1.-smoothstep(1.729,1.754,z));
 float patch=fade*sides;
 float eye=pow(abs((x-.037)/.021),2.)+pow(abs((z-1.652)/.008),2.);
 float eyelid=1.-smoothstep(.71,1.36,eye);
 float close=smoothstep(-.003,.006,z-1.663+.023*acting.x);
 float edge=1.-smoothstep(.0004,.0019,abs(z-1.663+.023*acting.x));
 float squint=min(1.,acting.x+.082*abs(acting.z)+.087*gazeDrive.z);
 float arc=1.-min(1.,pow(abs(x-.037)/.021,2.));
 float mask=smoothstep(-.001,.00075,z-1.652-arc*(.0088-.013*squint));
 float low=1.-smoothstep(-.0007,.001,z-1.652+arc*(.0088-.005*squint));
 vec3 lidColour=skin0*vec3(.887,.797,.762)*(1.-.36*edge);
 pigment=mix(pigment,lidColour,front*eyelid*max(max(mask,low)*smoothstep(.1,.57,squint),smoothstep(.8,.98,squint)));
 vec3 base=mix(skin0,pigment*vec3(.99,.982,.98),patch);
 return base;
}
