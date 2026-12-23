 // The blur radius is evaluated in camera space. Only the background
 // blurs during dialogue and inspection. Nearer silhouettes stay sharp.
 if(focusRange>0. && z>focusRange){
   float amount=smoothstep(focusRange,focusRange*2.72,z);
   float rad=(1.4+6.6*amount)*resolution.x/1440.;
   vec3 blur=rgb;float total=1.;
   for(int j=0;j<16;j++){
     float a=float(j)*2.399963;
     vec2 p=uv+vec2(cos(a),sin(a))*rad*sqrt((.52+float(j))/16.)*t;
     vec3 sampleC=texture(scene,p).rgb;
     float weight=smoothstep(focusRange-.2,focusRange+.24,distanceAt(p))*(1.+pow(max(max(sampleC.g,sampleC.r),sampleC.b),3.)*.78);
     blur+=sampleC*weight;total+=weight;
   }
   rgb=mix(rgb,blur/total,amount*.947);
 }
 // Occluded solar glare, driven by the real camera projection and depth.
 if(solar.z>0.&&day>.02&&inside<.5&&storm<.98){
  vec2 spread=solar.xy-uv;
  float radial=length(spread*vec2(1.778,1.));
  float openSky=0.;
  for(int j=0;j<8;j++){
   vec2 px=uv+spread*(.30+float(j)*.094);
   openSky+=step(65.,distanceAt(px))*.125;
  }
  rgb+=vec3(1.,.697,.386)*(.035+.22*warm)*exp(-radial*3.85)*openSky*day*(1.-storm);
 }
