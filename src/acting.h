/* Match the visible speaker to the written line. -1 is off camera or silent. */
static int performer(int sceneID,int line){
 if(line<0||line>2)return -1;
 static const int cast[][3]={
  {18,2,1},{21,0,2},{28,1,0},{34,2,1},{0,34,2},{22,0,2},{38,1,38},
  {1,0,2},{-1,0,2},{-1,-1,-1},{-1,-1,-1},{-1,-1,-1},{2,1,0}
 };
 if(sceneID==4&&g.photoLost)return ((int[]){-1,1,34})[line];
 if(sceneID>=0&&sceneID<COUNT(cast))return cast[sceneID][line];
 if(sceneID==21||sceneID==22)return sceneID==21?22:21;
 if(sceneID==19)return line?line:18;
 if(sceneID==14)return 19+g.index;
 if(sceneID==16&&line<2)return 29;
 return -1;
}
static float lipMotion(int actor){
 float t=clockT-lineBegan;
 if(talk<0)return .51f*ab(sn(13.4f*clockT));
 const char* text=dialogue(talk,lineNo);
 int n=0;while(text[n]&&text[n]!=':')n++;
 text+=text[n]?n+1:0;
 int beat=(int)(t*14.3f);
 int i=0;while(i<beat&&text[i])i++;
 char c=text[i];if(!c||c==' '||c=='.'||c==',')return 0;
 int vowel=c=='a'||c=='e'||c=='i'||c=='o'||c=='u'||c=='I';
 float pulse=.42f+.58f*ab(sn((t+.05f)*(12.3f+.13f*(actor%7))));
 return pulse*(vowel?.98f:c=='m'||c=='b'||c=='p'?.068f:.49f);
}
