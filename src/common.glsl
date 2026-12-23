#version 300 es
precision highp float;
uniform vec3 eye,sun;
uniform float day,warm,storm,clock;
out vec4 outC;
float hash(vec2 p){
 vec3 p3=fract(vec3(p.xyx)*vec3(.1031,.103,.0973));
 p3+=dot(p3,p3.yzx+33.33);return fract((p3.x+p3.y)*p3.z);
}
float noise(vec2 p){
 vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
vec3 horizon(){
 return mix(mix(vec3(.14,.19,.33),mix(vec3(.86,.924,.962),vec3(1.,.638,.398),warm),day),mix(vec3(.16,.23,.35),vec3(.69,.76,.79),day),storm*.9);
}
vec3 sky(vec3 v){
 float d=length(sun-v);float h=max(v.z,0.);
 vec3 top=mix(vec3(.014,.027,.084),mix(vec3(.158,.461,.75),vec3(.21,.305,.57),warm),day);
 top=mix(top,vec3(.25,.358,.446)*(.42+day*.58),storm*.8);
 vec3 q=mix(horizon(),top,smoothstep(.01,.8,h));
 vec2 u=v.xy/(.11+h)*vec2(1.4,2.7)+clock*.003;
 float n=noise(u)*.53+noise(2.37*u)*.28+noise(5.3*u)*.14+noise(u*11.)*.05;
 q=mix(q,mix(vec3(.24,.28,.42),vec3(.99,.79,.69),day),smoothstep(.47,.76,n)*.58*(1.-storm));
 q+=vec3(1.,.71,.34)*day*(.75*exp(-d*5.)+.46*exp(-d*16.))*(1.-storm);
 q+=vec3(1.,.94,.74)*(1.-smoothstep(.044,.048,d))*(1.-storm);
 q+=vec3(.72,.84,1.)*step(.9987,hash(floor(v.xy/max(.16,h)*268.)))*(1.-day)*h;
 return q;
}
vec4 finish(vec3 c){
 c+=.014*(hash(gl_FragCoord.xy)-.5);
 return vec4(c,1.);
}
