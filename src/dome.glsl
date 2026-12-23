uniform sampler2D cloudField;
vec3 sky(vec3 v){
 // The baked cloud layer has squared angular elevation. Its horizontal
 // seam wraps, and the zenith tapers into a single point.
 float e=max(v.z,0.),d=length(sun-v);
 float a=atan(v.y,v.x)*.159154943;
 float h=sqrt(asin(clamp(e,0.,1.))*.63661977);
 vec2 uv=vec2(a+seconds*.000218,h);
 vec3 layer=textureLod(cloudField,uv,.08).rgb;
 float air=pow(1.-e,5.4);
 vec3 haze=mix(vec3(.765,.862,.954),vec3(1.10,.602,.338),warm);
 vec3 zenith=mix(vec3(.067,.388,.781),vec3(.12,.234,.347),warm);
 vec3 q=mix(zenith,haze,air);
 q+=vec3(.178,.147,.11)*exp(-2.47*d);
 q=mix(q,vec3(.544,.629,.685)*(.69+.31*air),storm);
 float opacity=layer.x*smoothstep(.044,.167,e);
 vec2 exposure=layer.yz/max(.002,layer.x);
 vec3 grey=vec3(.217,.309,.428)+vec3(.748,.74,.7)*exposure.x;
 vec3 white=vec3(1.128,1.114,1.095);
 vec3 sunlit=mix(grey,white,smoothstep(.069,.733,exposure.y)*.734);
 sunlit*=mix(vec3(1.),vec3(.986,.686,.503),warm);
 sunlit*=mix(vec3(1.),vec3(.574,.632,.705),storm);
 q=mix(q,sunlit,opacity);
 float corona=(1.-.884*opacity)*(1.-storm);
 q+=vec3(1.,.822,.584)*(.62*exp(-d*4.8)+.59*exp(-d*21.))*corona;
 q+=vec3(1.,.91,.75)*(1.67*exp(-d*58.)+2.-2.*smoothstep(.007,.010,d))*corona;
 vec3 night=mix(vec3(.017,.037,.083),vec3(.176,.221,.289),air)+layer.y*.07;
 q=mix(night,q,day);
 q+=vec3(.69,.81,1.)*step(.9993,hash(floor(v.xy/max(.16,e)*268.)))*(1.-day)*e*(1.-opacity)*(1.-storm);
 return mix(horizon()*.96,q,smoothstep(-.04,.055,v.z));
}
