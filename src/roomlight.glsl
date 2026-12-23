 if(zone>=5.){
  float flatScene=1.-step(5.5,zone);
  vec3 win=vec3(mix(-4.67,-2.83,flatScene),mix(.63,1.38,flatScene),1.82);
  vec3 w=win-P;
  float facing=.38+.62*max(0.,dot(n,normalize(w)));
  float fill=facing/(1.+dot(w,w)*.084);
  vec3 artificial=mix(vec3(.831,.857,.861),vec3(.878,.726,.582),flatScene);
  light=artificial*(.65+.175*n.z)+vec3(.526,.626,.89)*fill;
  light+=vec3(.14,.096,.051)*max(0.,-n.z);
  light+=mix(vec3(.92,.854,.687),vec3(1.12,.755,.413),flatScene)*diffuse;
  float wall=min(mix(4.83,2.97,flatScene)-abs(P.x),mix(5.42,3.24,flatScene)-abs(P.y));
  ao*=1.-.2*exp(-max(wall,0.)*3.6)*max(n.z,0.);
  if(f==0.&&abs(n.z)<.2)base*=.893+.125*noise(P.xz*23.+P.y)+.07*noise(P.yz*4.);
  if(f==28.){
   vec2 g=vec2(P.x+.79*P.y,P.z+.04*P.y);
   if(abs(n.z)>.65)g=P.xy;
   float rings=noise(g*vec2(2.,77.)+.87*noise(g*3.));
   base*=.814+.343*rings+.063*noise(g*43.);
  }
  if(f==29.){
   vec2 tiles=fract(P.xy*1.63);
   float grout=min(min(tiles.x,tiles.y),1.-max(tiles.x,tiles.y));
   base*=.704+.229*smoothstep(.0,.012,grout)+.12*noise(P.xy*24.);
   light+=vec3(.24,.19,.145)*pow(max(dot(reflect(dir,n),sun),0.),48.)*visibility;
  }
  if(f==30.||f==31.){
   base=texture(atlas,T).rgb;
   light=mix(light,vec3(.976,.97,.941),.57);
   if(f==31.)light=vec3(1.19,1.182,1.27);
  }
  if(f==18.&&zone==5.){
   float lower=(1.-smoothstep(1.59,1.609,J.z))*smoothstep(.066,.095,J.y);
   float lips=exp(-pow(abs(J.z-1.574)/.009,2.))*(1.-smoothstep(.016,.037,abs(J.x)));
   base=mix(base,skin,lower*(1.-lips)*.81);
  }
 }
