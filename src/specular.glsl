 if(f==46.){
  vec3 nn=faceforward(n,dir,n);
  vec3 r=reflect(dir,nn);
  vec3 surroundings=streetRadiance(P,r,1.2);
  float sheen=.18+.39*smoothstep(-.42,.28,r.z)+.31*pow(max(0.,1.-abs(dot(dir,nn))),3.);
  clr=mix(vec3(.027,.043,.038)*light,surroundings*vec3(.48,.78,.67),sheen);
  clr+=vec3(1.,.874,.651)*lit*visibility*pow(max(0.,dot(r,sun)),144.);
 }
 if(f==42.||f==47.||f==43.||f==45.||f==6.||f==18.||f==19.){
  float rim=pow(max(0.,1.-abs(dot(dir,n))),3.);
  float lobe=max(.0,dot(normalize(sun-dir),n));
  if(f==42.||f==47.){
   clr+=vec3(.267,.268,.29)*(.66*rim+.951*pow(lobe,28.)*lit*visibility);
   clr+=vec3(.055,.059,.069)*smoothstep(.0,.97,n.z)*day;
  }else if(f==19.){
   float strand=noise(vec2((J.x+J.y*.275+J.z*.16)*1330.,J.z*126.));
   clr+=vec3(.104,.071,.054)*(.34+.86*strand)*(.58+rim*1.22)*(.291+.71*smoothstep(.22,.79,n.z))*day;
  }else{
   float gloss=f==45.?.286:(f==18.?.112:.147);
   clr+=vec3(1.,.81,.73)*gloss*pow(lobe,22.)*lit*visibility;
   clr+=vec3(.17,.097,.071)*rim*(.26+.74*day);
  }
 }
