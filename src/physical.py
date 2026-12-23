f=f.replace('float shade(){',read('reflection')+'float shade(){')
f=f.replace('vec3 env=mix(texture(mirrorTex,probe).rgb,sky(refl),.69);','vec3 env=streetRadiance(P,refl,.84);').replace('env*=.63+.37','env*=.87+.13').replace('glass*vec3(.94,.962,.983),env,.098+.64','glass*vec3(.884,.937,.959),env,.136+.71')
f=f.replace('if(f==9.||distance', '''if(f==9.)clr=lacquer(base,dir,n,light,lit,visibility,ao);
 else if(f==26.){vec3 r=reflect(dir,n);clr=mix(clr,streetRadiance(P,r,1.77),.68)+vec3(.9,.88,.859)*pow(max(dot(r,sun),0.),120.)*lit*visibility;}
 else if(distance''')
f=f.replace('vec3(.657,.727,.843),day)*(.812+.166*n.z)','vec3(.539,.607,.735),day)*(.87+.139*n.z)').replace('warm)*lit*.873;', 'warm)*lit*.904;')
f=f.replace('float res=0.;','float res=0.;float nl=clamp(abs(dot(sun,normalize(N))),0.,1.);float bias=min(.0012,.000116+.000403*sqrt(max(.0,1.-nl*nl))/max(.18,nl));').replace('S.z-.00061','S.z-bias').replace('*.000353','*.000313')
f=f.replace('base*=.87+.286*noise(P.xy*8.);','base*=.739+.276*noise(P.xy*8.);').replace('vec3(.41,.502,.142)','vec3(.32,.226,.079)').replace('vec3(.18,.202,.085)','vec3(.112,.112,.071)')
f=f.replace('base*=vec3(.932,.985,.922)','base*=P.y < -33.97 ? vec3(1.19,1.15,1.11):vec3(1.322,1.253,1.024)').replace('micro=mix(.53+.91*grit,1.,puddleDepth)-.084*rut;', 'micro=mix(.63+.962*grit,1.,puddleDepth)-.031*rut;micro*=.84+.30*noise(u*.36+noise(u*2.75)*.51);').replace('-.106*rubber','-.058*rubber')
f=f.replace('uniform vec3 fleet[10]','uniform vec3 fleet[14]').replace('for(int j=0;j<10;j++){','for(int j=0;j<14;j++){')
f=f.replace('vec3 base=C.rgb;', 'float roadX=P.x+.0055*pow(max(.0,-P.y-46.),2.); vec3 base=C.rgb;')
f=f.replace('abs(P.x)<4.29','abs(roadX)<4.29').replace('abs(P.x)>4.39&&abs(P.x)<7.55','abs(roadX)>4.39&&abs(roadX)<8.41').replace('vec2 u=P.xy;', 'vec2 u=vec2(roadX,P.y);')
f=f.replace('abs(a.x)>4.41','abs(roadX)>4.41').replace('abs(a.x)<5.2','abs(roadX)<5.2').replace('abs(abs(a.x)-4.25)','abs(abs(roadX)-4.25)').replace('5.45,7.1,abs(a.x)','5.45,7.1,abs(roadX)').replace('abs(abs(abs(a.x)-1.55)','abs(abs(abs(roadX)-1.55)').replace('7.65-abs(P.x)','7.65-abs(roadX)')
f=f.replace('abs(P.x)>6.&&abs(n.x)>.75)','abs(P.x)>6.&&abs(n.x)>.75&&abs(P.y)<32.)').replace('abs(n.x)>.8&&abs(P.x)>6.)','abs(n.x)>.8&&abs(P.x)>6.&&abs(P.y)<32.)')
f=f.replace('if(P.z<.17&&(n.z>.75||asphalt>0.))','if(P.z<.17&&f!=4.&&(n.z>.75||asphalt>0.))')
c=c.replace('vec3(.114,.378,.653)','vec3(.135,.444,.775)').replace('float air=pow(1.-e,4.);','float air=pow(1.-e,5.7);').replace('float spread=smoothstep(.048,.207,e);','float spread=smoothstep(.078,.246,e)*mix(.598,1.,storm);')
f=f.replace('else if(f==5.)clr=base*1.6;', 'else if(f==5.)clr=base*((P.y< -33.&&P.z>4.4&&zone==0.)?mix(1.6,.646,day):1.6);')
f=f.replace('if(f==12.)clr=', '''if(zone==0.&&P.y< -32. && f==2. && roadX< -6.8){vec3 ray=reflect(dir,n);clr=mix(base*(.58+.42*day),sky(ray)*(.24+.76*smoothstep(-.28,.39,ray.z)),.225+.48*pow(max(0.,1.-abs(dot(n,dir))),4.));}
if(f==12.)clr=''')
assert all(t in f for t in ('clr=lacquer','fleet[14]','facadeL','S.z-bias','float roadX','env=streetRadiance'))

f=f.replace("people[15]","people[25]").replace("i<15;i++","i<25;i++")
# A small saccade is constrained to the orbital opening. The edge of the
# eyelid is evaluated after the gaze, keeping highlights under the lid.
f=f.replace('float eyelid=1.-smoothstep(.71,1.36,eye);', '''float eyelid=1.-smoothstep(.71,1.36,eye);
 // Atlas cell, not shared emotion, determines the timing of each gaze.
 vec2 identity=floor(T*4.);
 float phase=hash(identity+vec2(.54,.26));
 float beat=seconds*(.59+.39*phase)+phase*17.;
 float gaze=mix(hash(identity+floor(beat)),hash(identity+floor(beat)+1.),
                smoothstep(.86,1.,fract(beat)))*2.-1.;
 gaze+=.06*sin(7.84*seconds+phase*43.);
 gaze=mix(gaze,.22*gaze+1.96*gazeDrive.x,gazeDrive.y);
 vec2 offset=vec2(.00194*gaze,.00066*cos(seconds*1.16+phase*13.))*eyelid*front;
 vec3 look=texture(portrait,T+offset).rgb;
 pigment=mix(pigment,look,front*eyelid);
 vec2 glintUV=vec2((x-.037+sign(J.x)*(.002+offset.x))/.0016,(z-1.654-offset.y)/.00135);
 pigment+=vec3(.24,.262,.28)*exp(-dot(glintUV,glintUV))*eyelid*front*(1.-acting.x);
 pigment*=1.-.077*eyelid*smoothstep(1.65,1.66,z);''')
f=f.replace('vec3 base=mix(skin0,pigment*vec3(.99,.982,.98),patch);','''float cheek=exp(-pow(abs(x-.041)/.023,2.)-pow(abs(z-1.62)/.026,2.));
 pigment*=vec3(1.,.984,.968)+cheek*vec3(.049,.007,.003);
 vec3 base=mix(skin0,pigment,patch);
 float hairline=smoothstep(1.686,1.739,z);
 base*=1.-.232*hairline-.092*(1.-front);
 base*=1.-.166*(1.-smoothstep(1.511,1.548,z));''')
f=f.replace('vec3 clr=base*light*ao;', '''if(f==6.){
  light=mix(light,vec3(.911,.9,.883)*(.52+.48*day),.16);
  if(J.z>.83&&J.z<1.21)light*=.975-.14*smoothstep(1.089,1.178,J.z);
 }
 if(f==18.){
  float normalLight=max(.0,dot(n,sun)*.64+.36);
  light+=vec3(.181,.079,.046)*max(0.,normalLight-diffuse)*lit;
  light=light*.86+.14*vec3(1.,.94,.90)*(.43+.57*day);
 }
 vec3 clr=base*light*ao;
 if(f==25.){
   float tooth=smoothstep(1.573992,1.574063,J.z)*smoothstep(.36,.79,acting.y)*(1.-smoothstep(.009,.023,abs(J.x)));
   clr=mix(vec3(.111,.041,.038),vec3(.542,.434,.372),tooth)*light;
 }
 if(f==19.){
   float streak=noise(vec2((J.x-J.y)*824.+J.z*141.,J.z*60.));
   clr*=.799+.351*streak;
   float lobe=pow(clamp(dot(n,normalize(sun-dir)),0.,1.),16.);
   clr+=vec3(.089,.071,.054)*streak*lobe*lit;
 }''')
f=f.replace('uniform vec3 fleet[14]', 'uniform float registration,headlamps;uniform vec3 fleet[14]').replace('if(f==3.)base=texture(atlas,T).rgb;', '''if(f==27.){
  vec2 cell=vec2(mod(registration,4.),floor(registration*.25));
  vec2 uv=T+cell/vec2(4.,32.);
  base=texture(atlas,uv).rgb;
  f=3.;
 }else if(f==3.)base=texture(atlas,T).rgb;''')
f=f.replace('float strip=noise(vec2(P.x+P.y,P.z*33.));', '''float scar=P.z*10.2+.11*sin(P.z*13.+P.x*4.)+.08*noise(P.xy*17.);
   float ridge=abs(fract(scar)-.44);
   float strip=.28*noise(vec2(P.x+P.y,P.z*42.))+.68*smoothstep(.02,.21,ridge);
   strip+=.25*smoothstep(.4,.5,ridge);
   strip=mix(strip,.53,smoothstep(14.,30.,dist));''').replace('base*=.49+.48*strip+.58*bark;', 'base*=.43+.43*strip+.48*bark+.37*noise(P.xy*49.+P.z*.3);')
f=f.replace('float cover=0.;','float cover=0.;vec2 pools=vec2(0.);')
f=f.replace('if(dot(rel,rel)>10.)continue;', '''if(dot(rel,rel)>180.)continue;
    if((day<.97||storm>.1)&&(j<8||j>=11||(j==8&&headlamps>.5))){
     vec2 fwd=vec2(sin(fleet[j].z),cos(fleet[j].z));
     float ahead=dot(rel,fwd),across=abs(dot(rel,vec2(fwd.y,-fwd.x)));
     float shape=abs(across-.69)/(.16+.214*max(0.,ahead));
     float cone=(1.-smoothstep(.73,1.4,shape))*smoothstep(2.05,3.2,ahead)*(1.-smoothstep(4.3,12.9,ahead));
     pools.x+=cone*.36;
     vec2 rear=vec2((across-.61)*3.,(ahead+2.5)*1.7);
     pools.y+=exp(-dot(rear,rear))*.34;
    }
    if(dot(rel,rel)>10.)continue;''')
f=f.replace('clr*=1.-.59*cover;', '''clr+=min(1.,1.-day+storm*.44)*(vec3(1.,.93,.779)*pools.x+vec3(.79,.056,.021)*pools.y)*(.59+.58*wet);
   clr*=1.-.61*cover;''')
assert 'f==27.' in f and 'registration,headlamps' in f and 'pools.x+=' in f
f=f.replace('vec3 clr=base*light*ao;',read('roomlight')+'\n vec3 clr=base*light*ao;')
assert 'float flatScene=' in f

f=f.replace('uniform float registration,headlamps;', 'uniform float registration,headlamps,harbourView;uniform vec3 vessel;uniform sampler2D seaImage;')
f=f.replace('if(reflected==1.', 'if(reflected==5.&&(P.z< -1.847||f==4.))discard;\n if(reflected==1.')
a=f.index(' else if(f==4.){')
b=f.index(' if(P.z<.17&&',a)
f=f[:a]+read('sea')+f[b:]
assert 'float fresnel=' in f and 'harbourView' in f and 'wetDrop' in f
f=f.replace(' float visibility=shade();',read('shore')+'\n float visibility=shade();')
assert 'float mineral=' in f
a=post.index(' if(z<28.)')
b=post.index(' vec3 b=vec3(0.);',a)
post=post[:a]+' rgb*=indirectOcclusion(uv,z);\n'+post[b:]
post=post.replace('void main(){',read('occlusion')+'\nvoid main(){')

f=f.replace('float hairline=smoothstep(1.686,1.739,z);','''float hairline=smoothstep(1.686,1.739,z);
 float crease=1.-smoothstep(.0,.0011,abs(x-.020-(1.61-z)*.37-.002*sculpt.x));
 float lipFold=crease*smoothstep(1.566,1.581,z)*(1.-smoothstep(1.598,1.612,z));
 base*=1.-.095*lipFold*front;
 float pore=noise(vec2(J.x+J.y*.31,J.z)*655.);
 base*=1.+(pore-.5)*.069*front;
 float lidBand=exp(-pow(abs((z-1.641)/.0063),2.)-pow(abs((x-.036)/.019),2.));
 base*=1.-front*lidBand*(.068+.041*sculpt.y);''')
f=f.replace('uniform float registration,headlamps,harbourView;', 'uniform float registration,headlamps,harbourView,braking;')
f=f.replace('if(f==12.)clr=', ''' if(braking>.5&&J.y>1.&&base.r>base.g*2.1&&base.r>.37&&J.z<1.61){
  if(f==5.)clr=vec3(2.41,.276,.159);
  if(f==0.&&base.g<.22)clr+=vec3(.69,.046,.037);
 }
 if(f==12.)clr=''')
assert 'if(braking>' in f

# V is physical height along the glass. J and T are in vehicle space.
f=f.replace('float shade(){', read('windscreen')+'\nfloat shade(){')
a=f.index('  vec2 paneUV=')
b=f.index('  env*=',a)
f=f[:a]+f[b:]
old='  outC=finish(mix(glass*vec3(.884,.937,.959),env,.136+.71*pow(1.-incidence,3.)));'
assert old in f
f=f.replace(old,'''  vec3 viewGlass=mix(glass*vec3(.884,.937,.959),env,.136+.71*pow(1.-incidence,3.));
  outC=finish(monsoonGlass(viewGlass,screen+offset,dist));''')
post=post.replace('uniform float fine,focusRange;', 'uniform float fine,focusRange,inCabin;')
post=post.replace('rgb+=rain*.177*storm*(1.-inside);','rgb+=rain*.177*storm*(1.-inside)*mix(1.,smoothstep(.95,2.51,z),inCabin);')
assert '2.51,z),inCabin' in post
