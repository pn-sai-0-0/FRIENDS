# Independent short-range sun projection. The far field remains active at
# the edge of the near map, including behind the player.
f=f.replace('uniform sampler2D atlas,mirrorTex,shadows;', 'uniform sampler2D atlas,mirrorTex;uniform sampler2DShadow shadows;')
i=f.index('float shade(){')
j=f.index('void main(){',i)
f=f[:i]+read('daylight')+'\n'+f[j:]
assert 'sampler2DShadow shadows;' in f
# Sensor response to strong light. Preserve warm stone and bright clouds.
f=f.replace('vec3(.539,.607,.735),day)*(.87+.139*n.z)','vec3(.493,.57,.698),day)*(.875+.15*n.z)')
f=f.replace('warm)*lit*.904;', 'warm)*lit*1.006;')
f=f.replace('float glow=1.-day*.84+warm*.33;', '''float glow=1.-day*.84+warm*.33;
 if(zone==0.){
  // Sunlit road and pale plaster provide warm indirect light.
  float urban=1.-smoothstep(5.,12.,abs(roadX));
  float fill=urban*day*(1.-storm*.76);
  ambient+=vec3(.127,.092,.053)*fill*(1.-max(.0,n.z))*(.42+.58*max(0.,-n.z));
  ambient*=1.-.105*fill*(1.-visibility);
 }''')
f=f.replace('vec3(.19,.215,.235)','vec3(.19,.215,.235)')
f=f.replace('float shade(){',read('windows')+'\nfloat shade(){')
f=f.replace('if(f==12.)clr=', '''if(f==36.)clr=mix(base*.46,streetRadiance(P,reflect(dir,n),.42),.57)+vec3(.08,.115,.258);
 if(f==37.)clr=apartment(dir,n,C.r*255.,T,dist);
 if(f==12.)clr=''')
f=f.replace('vec3 e=streetRadiance(P,r,1.07+rough*2.);','''vec3 e=streetRadiance(P,r,.56+rough*2.);
 e*=mix(vec3(.87,.92,.976),vec3(1.028),smoothstep(.25,.81,e.b));
 e*=.71+.29*smoothstep(-.21,.53,r.z);''')
f=f.replace('(.12+.19*(1.-nv)+.675*edge)*(.66+.39*nv)', '(.042+.058*(1.-nv)+.88*edge)*(.94+.09*nv)')
f=f.replace('finishColor+=glint*(brdf*.27+pow(ndh,105.)*.112*tint);','''finishColor+=glint*(brdf*.37+pow(ndh,105.)*.122*tint);
 float metal=hash(floor(vec2(J.x+J.z*.68,J.y+.25*J.z)*1380.));
 finishColor+=(metal-.5)*.0032*nl*tint;
 finishColor+=vec3(.055,.082,.113)*pow(1.-nv,3.)*litSun*specVisibility*nl;''')
f=f.replace('return sqrt(max(finishColor,vec3(0.)));','return sqrt(max(finishColor,vec3(0.)));')
assert 'apartment(dir' in f and '1.028' in f
