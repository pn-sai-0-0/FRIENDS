c=c[:c.index('vec3 sky(')]+read('dome')+c[c.index('vec4 finish'):]
f=f.replace('float shade(){',read('finish')+'float shade(){')
f=f.replace(' float diffuse=max(dot(n,sun),0.)*shade();',read('materials')+'''
 float visibility=shade();
 float diffuse=max(dot(n,sun),0.)*visibility;''')
f=f.replace('if(f==6.){','if(f==6.||f==18.){').replace('float room=smoothstep','float room=smoothstep')
f=f.replace('vec3(.79,.87,1.),day)*(.76+.19*n.z)','vec3(.688,.768,.916),day)*(.812+.166*n.z)')
f=f.replace('warm)*lit*.72;', 'warm)*lit*.873;')
f=f.replace(' vec3 clr=base*light*ao;', ''' if(f==18.||f==6.){
  light=mix(light,light*.73+.27*vec3(1.031,.99,.96)*(.61+.39*day),.82);
 }
 vec3 clr=base*light*ao;
 if(f==18.){
  float sheen=pow(max(0.,dot(normalize(sun-dir),n)),26.);
  clr+=vec3(.113,.089,.081)*sheen*lit*visibility;
 }
 if(f==19.||f==20.)clr+=vec3(.118,.128,.141)*pow(1.-abs(dot(dir,n)),3.)*(.37+.63*day);
''')
f=f.replace('if(P.z<.17&&n.z>.9)', 'if(P.z<.17&&(n.z>.75||asphalt>0.))')
f=f.replace('clr+=.093*grain','clr+=.035*grain').replace('float mask=mix(.018,.19+.51*max(channel,puddle),wet);','float mask=.016+wet*.092+.669*max(channel*wet,puddleDepth);')
f=f.replace('vec2(.002*(grain+h),.01*grain+.026*(h-.5))','vec2(.002*(grain+h),.005*grain+.012*(h-.5))+bump*.113')
f=f.replace('clr=mix(clr*(1.-.27*wet),r,mask*(1.-abs(dir.z)*.62));','''clr=mix(clr*(1.-.236*wet),r,mask*(1.-abs(dir.z)*.66));
   float gleam=pow(max(dot(reflect(dir,n),sun),0.),mix(21.,122.,wet));
   clr+=gleam*visibility*lit*vec3(.83,.61,.398)*(.076+.65*wet);''')
f=f.replace('float shade(){','float shade(){')
f=f.replace('clr*=.93+.09*hash(floor(a*vec2(1.1,.78)))-.18*step(min(tile.x,tile.y),.022);','clr*=.97+.049*noise(a*.77);')
f=f.replace(' vec3 clr=base*light*ao;',read('lighting07')+'\n vec3 clr=base*light*ao;')
f=f.replace('float litRoom=.33+.85','float litRoom=.426+.905')
f=f.replace('vec3(.688,.768,.916)','vec3(.657,.727,.843)')
f=f.replace('if(f==18.||f==6.)','if(f==18.||f==6.)')
f=f.replace('float mask=stateFX.x;', 'float mask=stateFX.x; if(f==18.)mask*=.31;')
f=f.replace('vec3 env=mix(texture(mirrorTex,probe).rgb,sky(refl),.64);','vec3 env=mix(texture(mirrorTex,probe).rgb,sky(refl),.69);')
f=f.replace('vec3(.86,.91,.939),env,.102+.64','vec3(.94,.962,.983),env,.098+.64')
f=f.replace('float d=length', 'float d=length')
post=post.replace('uniform float fine;', 'uniform float fine,focusRange; uniform vec3 solar;')
post=post.replace(' float rain=0.;',read('lens')+'\n float rain=0.;')
post=post.replace('rgb+=b*.046','rgb+=b*.064').replace('rgb=(rgb-.416)*1.034+.416;','''rgb=max(vec3(0.),(rgb-.392)*1.078+.392);
 // Soft shoulder for bright colours, leaving the midtones intact.
 vec3 over=max(vec3(0.),rgb-.752);
 rgb=min(rgb,.752)+over/(1.+over*3.61);
 rgb*=vec3(1.023,1.006,.985);''')
post=post.replace('rgb*=1.-.052','rgb*=1.-.083')
f=f.replace('uniform vec3 fleet[10];','uniform vec3 fleet[10],people[15];')
f=f.replace('clr*=1.-.65*exp(-dot(dd,dd)*6.);','''if(zone==0. && reflected==0.){
   float occ=0.;
   for(int i=0;i<15;i++){
    vec2 dp=a-people[i].xy;
    float rr=dot(dp,dp);
    if(rr<1.2)occ=max(occ,people[i].z*(.463*exp(-rr*6.)+.31*exp(-rr*41.)));
   }
   clr*=1.-occ;
  }else if(zone>0.)clr*=1.-.65*exp(-dot(dd,dd)*6.);''')
# Ensure the aperture pass sees through vehicle glass during inspection.
post=post.replace('float amount=smoothstep(focusRange,focusRange*2.72,z);','float amount=smoothstep(focusRange,focusRange*2.96,z);')
