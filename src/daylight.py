def revise(old,new):
 global f
 assert f.count(old)==1,old
 f=f.replace(old,new)
revise('float shade(){',read('skylight')+'\nfloat shade(){')
revise('vec3 light=ambient+direct*diffuse+vec3(.94,.59,.26)*pool;', '''float skyFactor=1.;
 if(zone==0.&&reflected!=4.&&f!=4.){
  skyFactor=openSkyAt(P+faceforward(n,dir,n)*.131);
  float skylight=clamp(1.41*skyFactor-.416,0.,1.);
  float shadeTint=day*(1.-.74*storm)*(1.-.52*warm);
  ambient*=mix(vec3(1.),vec3(.846,.905,.957),shadeTint);
  ambient*=mix(vec3(.52,.447,.407),vec3(1.),skylight);
  ambient+=vec3(.048,.025,.013)*day*(1.-skylight);
 }
 vec3 light=ambient+direct*diffuse+vec3(.94,.59,.26)*pool;''')
revise('vec2 gap=max(abs(local)-vec2(.62,1.46),0.);\n    cover=max(cover,exp(-dot(gap,gap)*9.));','cover=max(cover,chassis(local,footprint[j]));')
revise('clr*=1.-.61*cover;', 'clr*=1.-cover;')
revise('clr=mix(clr,horizon(),1.-exp(-dist*(.0036+.009*storm)));','''vec3 mist=mix(horizon(),vec3(.657,.783,.902),day*(1.-warm)*(1.-storm)*.59);
 clr=mix(clr,mist,1.-exp(-dist*(.00253+.0107*storm)));''')
revise('vec3 base=C.rgb;','''vec3 base=C.rgb;
 if(f==15.){
  base*=vec3(.95,1.075,.846);
  // Sunlight transmitted through the lamina, with shaded midrib.
  float rib=1.-smoothstep(.015,.069,abs(T.x-.5));
  base*=1.-.155*rib;
 }''')
revise('if(f==18.||f==6.){\n  light=mix(light,light*.73+.27*vec3(1.031,.99,.96)*(.61+.39*day),.82);','''if(f==18.||f==6.){
  // Soft red wrap at the terminator and cool up-facing skin highlights.
  float l=dot(n,sun);
  float bleed=max(0.,(l+.33)/1.33)-max(0.,l);
  light+=vec3(.441,.198,.108)*bleed*visibility*lit;
  light=mix(light,light*.79+.21*vec3(1.031,.99,.96)*(.61+.39*day),.81);
  if(f==18.){
   float cheek=exp(-pow(abs(abs(J.x)-.045)/.029,2.)-pow(abs(J.z-1.614)/.026,2.));
   base*=1.+cheek*vec3(.042,-.023,-.019);
  }''')
revise('vec3(.34,.19,.086)','vec3(.273,.163,.074)')
revise('base*=P.y < -33.97 ? vec3(1.19,1.15,1.11):vec3(1.322,1.253,1.024)','base*=P.y < -33.97 ? vec3(1.066,1.09,1.104):vec3(1.209,1.179,1.016)')
revise('bump=(q.gb-.5)*(1.-puddleDepth*.963);','''float grit2=detail(P.xy*.987,vec2(0.)).r;
  base*=1.+(grit2-.52)*.36*(1.-puddleDepth);
  bump=(q.gb-.5)*(1.-puddleDepth*.963);''')
revise('float rough=.132+.09*(1.-wet)','float rough=.105+.077*(1.-wet)')
revise('vec3 pigment=tint*illumination*illumination*.62','vec3 pigment=tint*illumination*illumination*.465')
revise('(.042+.058*(1.-nv)+.88*edge)*(.94+.09*nv)','(.024+.063*(1.-nv)+.905*edge)*(.98+.04*nv)')
revise('e*=.71+.29*smoothstep(-.21,.53,r.z);','''e*=.58+.42*smoothstep(-.21,.53,r.z);
 e=mix(e,vec3(.0),.14*(1.-smoothstep(.32,.68,J.z)));''')
post=post.replace('rgb=min(rgb,.752)+over/(1.+over*3.61);','rgb=min(rgb,.752)+over/(1.+over*2.89);')
post=post.replace('rgb*=1.-.083*dot(pos,pos);','rgb*=1.-.049*dot(pos,pos);')
post=post.replace('rgb+=detail*mix(.11,.31,fine);','rgb+=detail*mix(.159,.424,fine);')
revise('vec3 clr=base*light*ao;', '''vec3 clr=base*light*ao;
 if(f==39. && abs(n.z)<.54){
  vec2 uv=vec2((abs(n.x)>.61?P.y:P.x)/1.765,P.z/3.06);
  vec2 cell=fract(uv);
  float id=hash(floor(uv));
  float casing=smoothstep(.08,.119,cell.x)*(1.-smoothstep(.892,.93,cell.x))*
   smoothstep(.179,.206,cell.y)*(1.-smoothstep(.74,.76,cell.y));
  float pane=step(.15,cell.x)*step(cell.x,.866)*step(.236,cell.y)*step(cell.y,.703);
  float glow=smoothstep(.58,.593,id)*(1.-day*.975);
  vec3 glass=mix(vec3(.132,.19,.203),vec3(.303,.364,.384),id)*(.21+.78*day);
  glass+=vec3(.96,.693,.294)*glow;
  glass*=.67+.33*smoothstep(.01,.027,abs(cell.x-.5));
  clr=mix(clr,clr*.435,casing);
  clr=mix(clr,glass,pane);
  clr*=.66+.34*smoothstep(.03,.46,1.-cell.y);
 }''')
revise('if(f==7.||f==9.)base=dye;', '''if(f==7.||f==9.)base=dye;
 if(f==40.){
  base=dye*(.89+.08*noise(J.xy*104.));
  n=faceforward(n,dir,n);
 }''')
revise('if(f==39. && abs(n.z)<.54){','''if(f==40.){
  vec3 v=reflect(dir,n);
  float lobe=pow(max(0.,dot(v,sun)),21.);
  clr+=vec3(.214,.239,.268)*(.21+.78*day)*(lobe*visibility+.54*pow(1.-abs(dot(dir,n)),3.));
 }
 if(f==39. && abs(n.z)<.54){''')
