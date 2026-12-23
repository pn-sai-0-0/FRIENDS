# Fine detail for the original forward renderer.
c=c.replace('float n=noise(u)*.53+noise(2.37*u)*.28+noise(5.3*u)*.14+noise(u*11.)*.05;', '''float n=noise(u)*.48+noise(2.37*u)*.252+noise(5.3*u)*.144+noise(u*11.)*.078+noise(u*22.)*.032+noise(u*47.)*.014;
 vec2 ray=sun.xy*.071;
 float m=noise(u+ray)*.48+noise(2.37*(u+ray))*.252+noise(5.3*(u+ray))*.144+noise(11.*(u+ray))*.124;
 float billow=smoothstep(.394,.65,n+.073*storm)*smoothstep(.02,.18,h);
 float lightEdge=clamp(.65+(n-m)*3.3-(n-.48)*.83,0.,1.);
 vec3 soft=mix(vec3(.47,.55,.67),vec3(.997,.982,.947),lightEdge);
 soft=mix(soft,soft*vec3(1.,.759,.60),warm*.63);
 q=mix(q,soft*(.2+.8*day)*(1.-storm*.38),billow*.94);''').replace('smoothstep(.47,.76,n)*.58','smoothstep(.47,.76,n)*.093').replace('c+=.014*','c+=.003*')
f=f.replace('uniform float wet,reflected;', 'uniform float wet,reflected;uniform vec3 fleet[10];')
f=f.replace('S.z-.0014','S.z-.00061').replace('*.00052','*.000353')
f=f.replace('vec3(.64,.73,.78),env,.18+.66','vec3(.86,.91,.939),env,.102+.64').replace('*.035/max(1.,dist*.25)','*.008/max(1.,dist*.25)')
f=f.replace('vec3 env=mix(texture(mirrorTex,probe).rgb,sky(refl),.47);','''vec3 env=mix(texture(mirrorTex,probe).rgb,sky(refl),.64);
  vec2 paneUV=vec2(P.x*.7+P.y,P.z)*vec2(44.,30.);
  vec2 cell=floor(paneUV);
  vec2 drop=fract(paneUV)-.5;
  float wetDrop=(1.-smoothstep(.042,.111,length(drop)))*step(.765,hash(cell))*storm;
  glass+=wetDrop*vec3(.19,.215,.235);
  env*=.63+.37*smoothstep(-.15,.65,refl.z);''')
f=f.replace('vec3 clr=base*light*ao;', '''if(f==7.||f==14.){
  vec2 fabric=(f==7.?T:vec2(P.y+P.x*.27,P.z))*385.;
  float weave=sin(fabric.y*5.+sin(fabric.x*.35))*sin(fabric.x*4.);
  float folds=noise(vec2(fabric.x*.06,fabric.y*.13))-.5;
  base*=.986+.031*weave+.164*folds;
  light+=.109*pow(1.-abs(dot(n,dir)),2.);
 }
 if(f==6.){
  vec3 fill=vec3(1.,.79,.67)*(.13+.114*max(n.z,0.));
  light+=fill*(.44+.56*day);
  light+=vec3(.076,.02,.006)*pow(1.-abs(dot(dir,n)),2.);
  base*=.986+.028*hash(floor(T*623.));
 }
 if(f==15.){
  base*=.87+.286*noise(P.xy*8.);
  light+=vec3(.39,.43,.18)*max(dot(-n,sun),0.)*lit;
 }
 vec3 clr=base*light*ao;
 if(f==9.){
  float smoothLine=smoothstep(-.4,.9,n.z);
  clr*=.762+.349*smoothLine;
  clr+=vec3(.108,.124,.129)*smoothstep(.33,.64,n.z);
  clr+=.023*(hash(floor(gl_FragCoord.xy))-.5);
 }
 if(zone==0.&&f==0.&&abs(P.x)>7.3&&P.z>3.44){
  vec2 wall=vec2(P.y+P.x*.27,P.z);
  clr*=.93+.087*noise(wall*9.)+.076*noise(wall*2.)-.14*smoothstep(.82,1.,noise(wall*vec2(8.,.5)));
 }''')
f=f.replace('clr+=.062*grain','''vec2 tarmac=P.xy*vec2(6.,2.4);
   float variation=noise(tarmac*.24)*.48+noise(tarmac)*.32+noise(tarmac*4.2)*.2;
   float rubber=1.-smoothstep(.085,.295,abs(abs(abs(a.x)-1.55)-.69+variation*.073));
   clr*=.897+.167*variation-.106*rubber;
   clr+=.093*grain''')
f=f.replace('vec2 dd=a-hero.xy;', '''if(zone==0. && reflected<.5 && abs(a.x)<5.2){
   float cover=0.;
   for(int j=0;j<10;j++){
    vec2 rel=a-fleet[j].xy;
    if(dot(rel,rel)>10.)continue;
    float s=sin(fleet[j].z),c=cos(fleet[j].z);
    vec2 local=mat2(c,s,-s,c)*rel;
    vec2 gap=max(abs(local)-vec2(.62,1.46),0.);
    cover=max(cover,exp(-dot(gap,gap)*9.));
   }
   clr*=1.-.59*cover;
  }
  vec2 dd=a-hero.xy;''')
f=f.replace('.0052+.014*storm','.0036+.009*storm')
post=post.replace('uniform sampler2D scene;', '''uniform sampler2D scene,depthTap;
uniform float fine;
float distanceAt(vec2 p){return .100025/(1.0005-(texture(depthTap,p).r*2.-1.));}''')
post=post.replace('rgb=mix(rgb,.25*(A+B+C+D),edge);','''vec3 low=.25*(A+B+C+D);
 // Four real subpixels feed each high quality pixel through the linear sampler.
 vec3 detail=clamp(rgb-low,vec3(-.068),vec3(.068));
 rgb+=detail*mix(.11,.31,fine);
 float z=distanceAt(uv);
 if(z<28.){
  float occ=0.;
  for(int j=0;j<12;j++){
   float theta=2.39996*float(j);
   vec2 tap=vec2(cos(theta),sin(theta))*min(19.,(3.+float(j)*2.)/max(z*.46,1.));
   float dz=z-distanceAt(uv+tap*t);
   occ+=smoothstep(.013,.12,dz)*(1.-smoothstep(.145,.74,dz));
  }
  rgb*=1.-.033*occ;
 }''').replace('rgb+=b*.108','rgb+=b*.046').replace('rgb+=rain*.28','rgb+=rain*.177').replace('rgb=(rgb-.46)*1.067+.46','rgb=(rgb-.416)*1.034+.416').replace('rgb*=1.-.082','rgb*=1.-.052')
