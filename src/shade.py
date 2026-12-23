from pathlib import Path
import json
read=lambda name:Path(name+'.glsl').read_text()
v=read('VERT')
c=read('common').replace('clock','seconds')
sky=read('skyF')
f=read('surface').replace('clock','seconds')
f=f.replace('uniform vec3 hero;','''uniform vec3 hero,dye,skin;
uniform float heat,inside;
uniform vec2 stateFX;
uniform sampler2D west,east,throughGlass;
uniform mat4 leftCam,rightCam;
vec3 pane(vec3 p,vec3 d,vec3 n){
 mat4 m=p.x<0.?leftCam:rightCam;
 vec4 tex=m*vec4(p,1.);
 vec2 uv=tex.xy/max(.001,tex.w)*.5+.5;
 vec2 flaws=vec2(noise(p.yz*3.),noise(p.zy*16.))-.5;
 uv=clamp(uv+flaws*.002,vec2(.002),vec2(.998));
 vec3 r=p.x<0.?texture(west,uv).rgb:texture(east,uv).rgb;
 return r;
}
''')
f=f.replace('if(reflected>.5&&(P.z<.012||f==1.))discard;', '''if(reflected==1.&&(P.z<.012||f==1.))discard;
 if(reflected==2.&&P.x< -7.45)discard;
 if(reflected==3.&&P.x>7.45)discard;''')
f=f.replace('vec3 n=normalize(N);','vec3 n=normalize(N);')
f=f.replace('vec3 base=C.rgb;', '''vec3 base=C.rgb;
 if(f==7.||f==9.)base=dye;
 if(f==6.||distance(base,vec3(.694,.42,.278))<.006)base=skin;
 if(f==11.){
  vec3 n1=faceforward(n,dir,n);
  float incidence=abs(dot(dir,n1));
  vec3 refr=refract(dir,n1,.664);
  vec3 refl=reflect(dir,n1);
  vec2 screen=gl_FragCoord.xy/resolution;
  vec2 offset=vec2(refr.x-dir.x,refr.z-dir.z)*.035/max(1.,dist*.25);
  vec3 glass=texture(throughGlass,clamp(screen+offset,vec2(.002),vec2(.998))).rgb;
  vec2 probe=clamp(vec2(screen.x+.14*refl.x,.5+.44*refl.z),vec2(.005),vec2(.995));
  vec3 env=mix(texture(mirrorTex,probe).rgb,sky(refl),.47);
  outC=finish(mix(glass*vec3(.41,.57,.65),env,.28+.66*pow(1.-incidence,3.)));
  return;
 }
 if(f==10.){
  // Air to glass to air. Approximate the exit offset of a thick pane in screen space.
  vec3 normGlass=faceforward(n,dir,n);
  float cosI=abs(dot(dir,normGlass));
  vec2 screen=gl_FragCoord.xy/resolution;
  vec3 bent=refract(dir,normGlass,1./1.51);
  vec2 shift=(bent-dir).yz*vec2(sign(P.x)*.032,.025)/max(1.,dist*.2);
  vec2 uv=clamp(screen+shift+(.5-noise(P.yz*38.))*.0014,vec2(.003),vec2(.997));
  vec3 transmitted=texture(throughGlass,uv).rgb*vec3(.81,.95,.96);
  vec3 r=pane(P,dir,n);
  float F=.17+.74*pow(1.-cosI,4.);
  outC=finish(mix(transmitted,inside>.5?sky(reflect(dir,n))*.5:r,F));
  return;
 }
 if(f==0.&&abs(n.z)<.55&&abs(P.x)>7.2){
  base*=.96+.069*noise(P.yz*vec2(1.,.32))+.041*(hash(floor(P.yz*119.))-.5);
 }
''')
f=f.replace('vec3 clr=base*light*ao;', '''float room=smoothstep(7.12,9.,abs(P.x))*(1.-step(3.1,P.z))*(1.-step(31.6,abs(P.y)));
 vec2 lightDist=vec2(min(abs(abs(P.x)-9.1),abs(abs(P.x)-12.5)),abs(abs(mod(P.y+4.5,9.)-4.5)-1.86));
 float litRoom=.33+.85*exp(-dot(lightDist,lightDist)*.26);
 light=mix(light,vec3(1.16,.866,.56)*litRoom+.21*ambient,room);
 vec3 clr=base*light*ao;
 if(f==6.||f==7.)clr+=.11*vec3(1.,.71,.39)*pow(1.-abs(dot(dir,n)),2.);
 if(f==9.||distance(base,vec3(.592,.584,.573))<.022||distance(base,vec3(.212,.259,.325))<.012){
  vec3 h=normalize(sun-dir);
  clr+=.55*vec3(1.,.85,.65)*pow(max(dot(h,n),0.),57.)*diffuse;
  vec3 refl=reflect(dir,n);
  vec3 environ=sky(refl)*(.43+.57*smoothstep(-.4,.1,refl.z));
  if(reflected<.5&&abs(n.x)>.8&&abs(P.x)>6.)environ=pane(P,dir,n);
  clr=mix(clr,environ,.13+.3*pow(1.-abs(dot(n,dir)),3.));
 }
''')
f=f.replace('else clr=mix(clr,sky(reflect(dir,n)),.25);','''else {
  vec3 r=sky(reflect(dir,n));
  if(reflected<.5&&abs(P.x)>6.&&abs(n.x)>.75)r=pane(P,dir,n);
  clr=mix(clr,r,.44+.3*pow(1.-abs(dot(n,dir)),3.));
 }''')
f=f.replace('if(f==1.){','if(f==1.&&reflected<.5){').replace('float mask=mix(.045,.19+.51*puddle,wet);','''float mask=mix(.018,.19+.51*puddle,wet);''')
f=f.replace('clr+=.145*vec3(1.,.647,.26)*pool;', '''clr+=.145*vec3(1.,.647,.26)*pool;
   float heatHaze=heat*smoothstep(8.,27.,dist)*(1.-wet*.78);
   vec2 shimmer=vec2(.003,.016)*(noise(vec2(P.x*2.6,P.y*2.4-seconds*4.5))-.5);
   vec3 image=texture(mirrorTex,vec2(uv.x,1.-uv.y)+shimmer).rgb;
   clr=mix(clr,image*vec3(1.05,1.,.93)+.19,heatHaze*(.47+.33*h));
''')
f=f.replace('else if(f==4.)clr=mix(base,sky(reflect(dir,n)),.61)+.09*noise(vec2(P.x,P.y*8.+seconds));', """
 else if(f==4.){
  vec2 ripples=vec2(noise(P.xy*1.7+seconds*.46),noise(vec2(P.x,P.y*7.+seconds)))-.5;
  vec3 waterN=normalize(n+vec3(ripples*.17,0.));
  vec3 r=sky(reflect(dir,waterN));
  vec3 bent=refract(dir,waterN,.751);
  vec3 sea=base*(.84+.17*noise(P.xy*.59+bent.xy*2.));
  if(reflected<.5)r=mix(r,texture(mirrorTex,vec2(gl_FragCoord.x/resolution.x,1.-gl_FragCoord.y/resolution.y)+ripples*.021).rgb,.43);
  clr=mix(sea,r,.21+.51*pow(1.-abs(dot(dir,waterN)),2.))+.08*ripples.y;
 }
 """)
f=f.replace('clr*=1.-.39*smoothstep(5.45,7.1,abs(a.x));','clr*=1.-.29*smoothstep(5.45,7.1,abs(a.x))*(1.-room);')
f=f.replace("clr=mix(clr,horizon()", """
 if(f==12.)clr=mix(base,horizon(),.37);
 if(stateFX.x>.001||stateFX.y>.001){
   float mask=stateFX.x;
   clr*=1.-mask*(f==6.?.105:.36);
   float glint=pow(max(0.,dot(reflect(dir,n),sun)),20.);
   float rim=pow(1.-abs(dot(n,dir)),3.);
   clr+=mask*(glint*vec3(.36,.34,.26)+rim*vec3(.18,.21,.23));
   vec2 texel=vec2(T.x*17.+T.y*4.,T.y*26.);
   float spots=noise(texel*1.8)*.54+noise(texel*5.)*.46;
   float dirt=stateFX.y*(1.-.50*smoothstep(.25,.45,T.y)-.42*smoothstep(.55,.8,T.y));
   clr=mix(clr,vec3(.235,.135,.071)*(.86+spots),smoothstep(.76-.37*dirt,.86-.33*dirt,spots)*min(1.,dirt*1.85));
 }
 clr=mix(clr,horizon()""")
f=f.replace("float mask=mix(.018,.19+.51*puddle,wet);","float channel=1.-smoothstep(.75,1.35,abs(mod(a.y+7.,14.)-7.));float mask=mix(.018,.19+.51*max(channel,puddle),wet);")
f=f.replace('uniform float heat,inside;', 'uniform float heat,inside,zone;')
f=f.replace("if(f==10.){","""if(f==10.&&zone>0.)discard;
 if(f==10.){""")
f=f.replace("vec3 clr=base*light*ao;","""
 if(zone>0.&&zone<3.){
  float pool=exp(-.12*pow(abs(mod(P.y+4.,4.)-2.),2.));
  light=mix(vec3(.51,.58,.69),vec3(1.02,1.01,.985),pool)*(.80+.23*n.z);
  light+=.12*vec3(.84,.96,1.)*abs(n.x);
 }
 if(zone==3.){
  vec2 rr=vec2(abs(P.x)-4.55,P.y-6.9);
  light=vec3(.72,.635,.575)*(.93+.12*n.z)+vec3(.84,.54,.21)*exp(-dot(rr,rr)*.245);
 }
 if(zone==4.)light=ambient+direct*max(0.,dot(n,sun));
 if(f==0.&&P.z>.14&&abs(P.x)>7.15&&zone==0.){
  vec2 uvWall=P.yz;
  float drip=noise(uvWall*vec2(14.,.26))*.3+noise(uvWall*vec2(4.,.77))*.7;
  base*=.92+.13*drip-.17*exp(-max(P.z-.13,0.)*2.4);
 }
 if(f==7.||f==6.)base*=.973+.044*hash(floor(T*480.));
 vec3 clr=base*light*ao;""")
f=f.replace("if(f==1.&&reflected<.5)","if(f==1.&&reflected<.5&&zone==0.)").replace("if(abs(a.x)>4.41)","if(abs(a.x)>4.41&&zone==0.)").replace("if(reflected<.5)r=mix", "if(reflected<.5&&zone==0.)r=mix")
f=f.replace("clr*=1.-.29*exp(-abs", "if(zone==0.)clr*=1.-.29*exp(-abs").replace("clr*=1.-.29*smoothstep","if(zone==0.)clr*=1.-.29*smoothstep")
f=f.replace("vec3(.41,.57,.65),env,.28","vec3(.64,.73,.78),env,.18")
f=f.replace("clr=mix(clr,horizon()", """
 if(zone==0. && abs(P.x)<4.3 && P.z<.031){
  float dirtyEdge=1.-smoothstep(.22,.55,abs(abs(P.x)-3.38)+.18*noise(P.xy*23.));
  float mud=dirtyEdge*(1.-smoothstep(.67,1.,abs(P.y+14.)));
  clr=mix(clr,vec3(.34,.19,.086)*(.72+.31*noise(P.xy*28.)),mud*.84);
 }
 if(zone==4.&&P.z<.31)clr*=.92+.12*noise(P.xy*.52);
 clr=mix(clr,horizon()""")
post=read('common').replace('clock','seconds')+"""
in vec2 pos;
uniform sampler2D scene;
uniform float heat,inside;
uniform vec2 stateFX;
uniform vec2 resolution;
void main(){
 vec2 uv=pos*.5+.5;
 float farBand=(1.-smoothstep(.035,.189,abs(pos.y+.13)))*heat*(1.-inside);
 uv.y+=farBand*.009*(noise(vec2(uv.x*117.,uv.y*88.-seconds*4.1))-.5);
 vec3 rgb=texture(scene,uv).rgb;
 vec2 t=1./resolution;
 vec3 A=texture(scene,uv+vec2(t.x,0)).rgb, B=texture(scene,uv-vec2(t.x,0)).rgb;
 vec3 C=texture(scene,uv+vec2(0,t.y)).rgb, D=texture(scene,uv-vec2(0,t.y)).rgb;
 float edge=clamp((length(A-B)+length(C-D))*.36,0.,.41);
 rgb=mix(rgb,.25*(A+B+C+D),edge);
 vec3 b=vec3(0.);
 for(int j=0;j<8;j++){
  float a=float(j)*.785398;
  vec3 c=texture(scene,uv+vec2(cos(a),sin(a))*7./resolution).rgb;
  b+=max(c-.778,vec3(0.));
 }
 rgb+=b*.108;
 float rain=0.;
 for(int k=1;k<=2;k++){
  vec2 xy=uv*vec2(124.,8.)*float(k);
  xy.x+=xy.y*1.62;
  xy.y+=seconds*(8.+3.*float(k))+hash(vec2(floor(xy.x),1.))*22.;
  float i=hash(floor(xy));
  rain+=step(.8,i)*smoothstep(.0,.48,fract(xy.y))*(1.-smoothstep(.48,.96,fract(xy.y)))*(1.-smoothstep(.01,.083,abs(fract(xy.x)-.5)));
 }
 rgb+=rain*.28*storm*(1.-inside);
 rgb=mix(rgb,vec3(1.,.825,.61),.065*heat);
 rgb=(rgb-.46)*1.067+.46;
 rgb+=vec3(.005,.011,.018);
 rgb=mix(rgb,vec3(dot(rgb,vec3(.24,.68,.08))),.062);
 rgb+=vec3(-.011,.011,.022)*(1.-rgb)*.74;
 rgb*=1.-.082*dot(pos,pos);
 outC=finish(rgb);
}
"""
exec(Path("lighting.py").read_text())
exec(Path("newshade.py").read_text())
exec(Path("physical.py").read_text())
exec(Path("radiance.py").read_text())
exec(Path("daylight.py").read_text())
revise("vec3 clr=base*light*ao;", read("complexion")+"\n vec3 clr=base*light*ao;")
revise("if(f==40.){\n  vec3 v=reflect", read("specular")+"\n if(f==40.){\n  vec3 v=reflect")
hv="""#version 330 core
layout(location=0) in vec2 xy;
layout(location=1) in vec2 st;
layout(location=2) in vec4 colour;
out vec2 coord;
out vec4 rgba;
void main(){gl_Position=vec4(xy,0.,1.);coord=st;rgba=colour;}"""
hf="""#version 330 core
in vec2 coord;
in vec4 rgba;
uniform sampler2D letters,photo;
out vec4 outputColour;
void main(){outputColour=rgba.a<0.?vec4(texture(photo,coord).rgb,1.):vec4(rgba.rgb,rgba.a*texture(letters,coord).r);}"""
with open('shaders.h','w') as out:
 for key,src in dict(vs=v,fs=c+f,fullVS=read('skyV'),skyFS=c+sky,postFS=post,depthFS=read('depthF'),uiVS=hv,uiFS=hf).items():
  src=src.replace('#version 300 es','#version 330 core').replace('precision highp float;','')
  out.write('static const char '+key+'[]='+json.dumps(src)+';\n')
