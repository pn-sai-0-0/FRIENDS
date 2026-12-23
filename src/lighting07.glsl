 // Separate warm ground bounce and cool skylight. The awnings and
 // balcony recesses reduce sky visibility, without changing collision.
 if(zone==0.){
  float street=smoothstep(.1,2.25,7.65-abs(P.x));
  float low=1.-smoothstep(2.72,3.25,P.z);
  float store=low*(1.-smoothstep(31.,33.,abs(P.y)));
  float soffit=store*(1.-street)*smoothstep(4.25,6.82,abs(P.x));
  float deck=mod(P.z-3.82,3.1);
  float reveal=smoothstep(5.42,7.45,abs(P.x))*(1.-low);
  float floorOcclusion=reveal*(.51*exp(-deck*5.)+.34*exp((deck-3.1)*2.3));
  ao*=1.-.27*soffit-.28*floorOcclusion;
  float warmSky=smoothstep(.04,.62,warm)*day*(1.-storm);
  light+=vec3(.231,.129,.056)*warmSky*(.42+.58*max(-n.z,0.));
  light+=vec3(.099,.076,.059)*max(-n.z,0.)*day;
  float back=pow(1.-abs(dot(dir,n)),3.)*max(.12,dot(-dir,sun));
  if(f==38.||f==7.||f==18.||f==6.||f==19.||f==20.||f==22.||f==15.)
   light+=vec3(1.,.733,.354)*back*.59*day*(1.-storm);
  float windowLight=store*exp(-.49*pow(abs(abs(P.x)-7.65),2.))*(1.-smoothstep(.1,4.4,abs(mod(P.y+4.5,9.)-4.5)));
  light+=vec3(.525,.291,.096)*(.23+.77*glow)*windowLight;
  if(f==15.){
   base*=.85+.34*noise(J.xy*11.);
   light+=vec3(.41,.502,.142)*day*(.69+.47*abs(dot(n,sun)))*visibility;
   light+=vec3(.18,.202,.085)*day;
  }
  if(f==23.){
   float strip=noise(vec2(P.x+P.y,P.z*33.));
   float bark=noise(vec2((P.x-P.y)*41.,P.z*2.8));
   base*=.49+.48*strip+.58*bark;
   base=mix(base,vec3(.568,.483,.364),.135*smoothstep(.384,.51,bark));
  }
 }
 // Clothing seams and woven texture anchored in object space
 if(f==7.||f==20.||f==22.){
  float skinFold=noise(vec2(J.x*31.+J.y*19.,J.z*32.));
  float tension=sin((J.z+skinFold*.009)*101.+J.x*13.+J.y*8.);
  float crinkle=smoothstep(.66,.97,tension);
  if(f==20.)base*=.951+.13*skinFold-crinkle*.17;
  if(f==7.){
   base*=.925+.13*skinFold-.12*crinkle;
   if(dye.g>dye.r*1.39&&dye.g>.26){
    vec2 cloth=vec2((J.x+J.y*.52)*14.,(J.z+.004*skinFold)*14.);
    vec2 band=abs(fract(cloth)-.5);
    base*=1.-.151*smoothstep(.233,.245,band.x)-.153*smoothstep(.213,.226,band.y);
    base*=1.-.091*step(.428,band.y)-.056*step(.466,band.x);
    vec2 stitch=abs(fract(cloth*27.)-.5);
    float weave=smoothstep(.019,.23,min(stitch.x,stitch.y))-.60;
    base*=1.+.124*weave*(1.-smoothstep(.07,.28,length(fwidth(cloth*27.))));
    base+=vec3(.12,.11,.068)*(1.-smoothstep(.011,.024,min(band.x,band.y)));
   }
  }
 }
 if(f==6. && J.z>1.39 && J.z<1.602){
  light*=.94-.22*smoothstep(1.44,1.548,J.z);
 }
