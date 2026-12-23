
in vec2 pos;uniform vec3 front,rightV,upV;
void main(){ outC=finish(sky(normalize(front+pos.x*rightV+pos.y*upV))); }