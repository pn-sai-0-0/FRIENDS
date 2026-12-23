 // Detail is attached to the model so pores, stubble and the leather grain
 // stay fixed to the surface as the actor moves.
 if(f==18.||f==6.||f==43.||f==45.||f==44.){
  float closeDetail=1.-smoothstep(1.4,4.8,dist);
  vec2 sts=vec2(J.x+J.y*.713,J.z-.413*J.y);
  float pore=(noise(sts*689.)-.5)*closeDetail;
  float soft=(noise(sts*131.)-.5);
  float speck=(hash(floor(sts*736.))-.5)*closeDetail;
  if(f==43.||f==45.||f==44.){
   // Light falloff between adjacent knuckles and at the leather contact.
   float under=1.-smoothstep(.012,.034,abs(J.y));
   float flush=smoothstep(.009,.029,abs(J.x));
   base=skin*(1.-under*.157+soft*.08+pore*.096)+vec3(.048,-.012,-.02)*flush;
   if(f==45.)base=mix(base,vec3(.848,.586,.489),.536);
   if(f==44.)base*=.72;
   n=faceforward(n,dir,n);
  }
  if(f==6.)base*=vec3(.928,.945,.972);
  if(f==6.||f==43.||f==18.){
   n=normalize(n+vec3(pore,soft,speck)*vec3(.086,.053,.069));
   base*=1.+.062*pore+.034*soft+.058*speck;
  }
  if(f==18.){
   float ax=abs(J.x);
   float frontFace=smoothstep(.027,.073,J.y);
   float temples=1.-smoothstep(.039,.096,ax);
   float lid=exp(-pow(abs(ax-.037)/.0175,2.)-pow(abs(J.z-1.652)/.0076,2.))*frontFace;
   float lip=exp(-pow(abs(J.z-1.574)/.0078,2.)-pow(ax/.026,2.))*frontFace;
   float cheek=exp(-pow(abs(ax-.045)/.020,2.)-pow(abs(J.z-1.62)/.024,2.))*frontFace;
   float brow=exp(-pow(abs(J.z-1.673)/.0062,2.))*temples*frontFace;
   float nasolabial=exp(-pow(abs(ax-.027+.30*(J.z-1.579))/.0027,2.)-pow(abs(J.z-1.587)/.020,2.))*frontFace;
   float jaw=smoothstep(.0,.052,ax)*(1.-smoothstep(1.554,1.611,J.z-.46*max(0.,ax-.042)));
   jaw=max(jaw,(1.-smoothstep(1.536,1.567,J.z))*frontFace);
   jaw*=smoothstep(.002,.042,J.y)*(1.-lip);
   float cell=dot(floor(T*4.),vec2(1.,4.));
   float beard=(cell==0.||cell==5.||cell==10.||cell==13.)?1.:cell==2.?.29:0.;
   float wisps=smoothstep(.41,.72,noise(vec2(J.x*915.+J.y*193.,J.y*863.+J.z*539.)));
   base*=1.-beard*jaw*(.138+.187*wisps*closeDetail);
   base*=1.-nasolabial*(.051+.059*abs(acting.z))-.081*brow;
   base*=vec3(1.,.994,.987)+vec3(.04,-.006,-.009)*cheek;
   base*=1.-.16*(1.-smoothstep(1.54,1.593,J.z))*(1.-frontFace);
   base*=1.-.085*smoothstep(1.689,1.716,J.z)*frontFace;
   base*=1.-.079*max(0.,-n.z);
   // A slightly round corneal normal for view-dependent catchlights.
   vec2 socket=vec2((ax-.037)/.020,(J.z-1.652)/.008);
   float blink=1.-acting.x;
   vec3 h=normalize(sun-dir);
   float cornea=pow(max(0.,dot(normalize(n+vec3(.42*sign(J.x)*socket.x,0.,.46*socket.y)),h)),65.);
   base+=vec3(.61,.68,.72)*lid*blink*cornea*lit;
   base+=vec3(.035,.013,.009)*lip;
  }
 }
 if(f==42.||f==47.){
  n=faceforward(n,dir,n);
  float grit=noise(vec2(J.x*828.+J.y*219.,J.z*751.-J.y*383.))-.5;
  float coarse=noise(vec2(J.z-J.x,J.y+J.x*.49)*203.)-.5;
  n=normalize(n+vec3(grit,coarse,-grit)*.192);
  base*=1.+.25*grit+.19*coarse;
 }
