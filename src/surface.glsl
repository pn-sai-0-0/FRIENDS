
in vec3 P,N,S;flat in vec4 C;in vec2 T;
uniform sampler2D atlas,mirrorTex,shadows;
uniform vec2 resolution;
uniform float wet,reflected;
uniform vec3 hero;
float shade(){
 if(any(greaterThan(abs(S-.5),vec3(.498))))return 1.;
 float res=0.;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)
 res+=step(S.z-.0014,texture(shadows,S.xy+vec2(float(i),float(j))*.00052).r);
 return res/9.;
}
void main(){
 float f=C.a;
 if(reflected>.5&&(P.z<.012||f==1.))discard;
 vec3 n=normalize(N);
 vec3 dir=P-eye;float dist=length(dir);dir/=max(.00001,dist);
 vec3 base=C.rgb;
 if(f==3.)base=texture(atlas,T).rgb;
 float diffuse=max(dot(n,sun),0.)*shade();
 float lit=day*(1.-storm*.85);
 vec3 ambient=mix(vec3(.253,.319,.528),vec3(.79,.87,1.),day)*(.76+.19*n.z);
 vec3 direct=mix(vec3(.92,.94,.94),vec3(1.21,.73,.38),warm)*lit*.72;
 float glow=1.-day*.84+warm*.33;
 vec2 lamp=vec2(abs(P.x)-3.18,mod(P.y+3.,12.)-6.);
 float pool=exp(-.166*dot(lamp,lamp))*glow;
 vec3 light=ambient+direct*diffuse+vec3(.94,.59,.26)*pool;
 float ao=1.-.31*exp(-max(0.,P.z)*1.9)*(1.-abs(n.z));
 vec3 clr=base*light*ao;
 if(f==2.){
  if(base.r>.65)clr+=vec3(1.,.625,.242)*glow*.9;
  else clr=mix(clr,sky(reflect(dir,n)),.25);
 }else if(f==3.)clr=base*(.86+.18*day);
 else if(f==5.)clr=base*1.6;
 else if(f==4.)clr=mix(base,sky(reflect(dir,n)),.61)+.09*noise(vec2(P.x,P.y*8.+clock));
 if(P.z<.17&&n.z>.9){
  vec2 a=P.xy;float h=noise(a*vec2(1.2,2.6));float grain=hash(floor(a*92.))-.5;
  if(f==1.){
   clr+=.062*grain+.028*(h-.5)+.035*(noise(a*20.)-.5);
   float puddle=smoothstep(.458,.589,mix(h,noise(a*10.),.17)+.13*wet);
   float mask=mix(.045,.19+.51*puddle,wet);
   vec2 uv=gl_FragCoord.xy/resolution;
   vec3 r=texture(mirrorTex,vec2(uv.x,1.-uv.y)+vec2(.002*(grain+h),.01*grain+.026*(h-.5))).rgb;
   clr=mix(clr*(1.-.27*wet),r,mask*(1.-abs(dir.z)*.62));
   clr+=.145*vec3(1.,.647,.26)*pool;
  }else if(abs(a.x)>4.41){
   vec2 tile=fract(a*vec2(1.1,.78));
   clr*=.93+.09*hash(floor(a*vec2(1.1,.78)))-.18*step(min(tile.x,tile.y),.022);
  }
  vec2 dd=a-hero.xy;
  clr*=1.-.65*exp(-dot(dd,dd)*6.);
  clr*=1.-.29*exp(-abs(abs(a.x)-4.25)*3.);
  clr*=1.-.39*smoothstep(5.45,7.1,abs(a.x));
 }
 clr=mix(clr,horizon(),1.-exp(-dist*(.0052+.014*storm)));
 outC=finish(clr);
}