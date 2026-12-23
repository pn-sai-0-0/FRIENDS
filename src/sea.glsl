 else if(f==4.){
  vec2 rel=P.xy-vessel.xy;
  vec2 axis=vec2(sin(vessel.z),cos(vessel.z));
  float along=-dot(rel,axis);
  float side=abs(dot(rel,vec2(axis.y,-axis.x)));
  vec2 uvw=P.xy;
  vec2 ripple=vec2(noise(uvw*vec2(.74,2.33)+seconds*.39),noise(uvw*vec2(.66,4.9)-seconds*.71))-.5;
  float crest=side-(.86+.237*(along+5.2));
  float arcs=sin(crest*8.2+along*.49-seconds*2.95);
  float wake=smoothstep(-6.,-1.,along)*(1.-smoothstep(7.,23.,along))*(1.-smoothstep(.12,1.75,abs(crest)));
  float churn=smoothstep(4.6,7.3,along)*(1.-smoothstep(8.,17.,along))*(1.-smoothstep(.35,1.93,side));
  float foam=noise(P.xy*6.+vec2(seconds*1.08,seconds*.961));
  vec2 waves=.174*ripple+.026*vec2(sin(P.y*2.14+seconds*1.13),sin(P.x*1.23-seconds*1.67));
  waves+=.043*wake*arcs;
  vec3 wn=normalize(vec3(waves,1.));
  vec3 ray=reflect(dir,wn),r=sky(ray);
  vec2 v=vec2(gl_FragCoord.x/resolution.x,1.-gl_FragCoord.y/resolution.y);
  if(reflected<.5 && harbourView>.5){
   vec2 where=clamp(v+waves*vec2(.086,.252),vec2(.001),vec2(.999));
   r=mix(r,texture(seaImage,where).rgb,.89);
  }
  float fresnel=.046+.91*pow(1.-abs(dot(dir,wn)),4.);
  vec3 deep=mix(vec3(.048,.187,.24),vec3(.135,.386,.416),.44+.41*noise(uvw*.2));
  clr=mix(deep*(.28+.82*day),r,fresnel);
  clr+=vec3(.96,.848,.582)*day*(1.-storm)*pow(max(0.,dot(ray,sun)),291.)*1.46;
  clr=mix(clr,vec3(.746,.842,.831)*(.26+.74*day),min(.85,(churn+.75*wake*(.64+.36*arcs))*foam));
 }
