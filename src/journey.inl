// The way through the land: a painted map, shown for a few seconds when the hero comes to a new part of the world for the
// first time. The game stands still meanwhile. And the menu that follows him: night, then snow, then dawn.
static int landOf(int p){ static const signed char L[58]={-1,0,0,0,0,0,1,1,1,1,1,1,2,2,2,2,3,3,3,3,3,3,4,4,4,4,4,4,4,4,4,4,4,5,5,5,5,5,5,5,6,6,6,6,6,6,7,7,7,7,8,8,8,8,9,9,9,9};return p==129?0:p>0&&p<58?L[p]:-1; }
struct Land{float x,y;const char*n;}; static const Land&land(int i){ static const Land L[10]={{222,492,"The Castle"},{300,342,"The Forest"},{497,350,"The Iron Gate"},{520,572,"The Red Plain"},{742,196,"The Snowy Mountains"},{1046,214,"The Black Fortress"},{1078,338,"The Dead Lands"},{812,574,"The Swamp"},{1140,588,"The Burning Plain"},{214,500,"The Castle by Night"}};return L[std::clamp(i,0,9)]; }
bool journeyOn=true,mapOn=false; int landTest=-1; int mapLast=-1,mapA=0,mapB=0; float mapT=0,mapCx=0,mapCy=0; std::vector<int> mapWay;
std::vector<int> landsSeen(){std::vector<int> v;for(int i=0;i<10;i++)for(auto&k:seen)if(k.first==-100-i)v.push_back(k.second);return v;}
void mapStep(float dt){ mapT+=dt;if(mapT>5.6f)mapStop(); }
void mapStop(){ if(!mapOn)return;mapOn=false;fade=0; }
void mapSkip(){ if(mapT>.25f&&mapT<5.f)mapT=5.f; }
void mapCheck(){ if(state!=1||!e||plusOn||!e->bg)return;int r=landTest>=0?landTest:landOf(e->pageLib());if(r<0||r==mapLast)return;auto v=landsSeen();const bool had=std::find(v.begin(),v.end(),r)!=v.end();const int from=mapLast>=0?mapLast:v.empty()?-1:v.back();mapLast=r;if(had)return;seen.insert({-100-(int)v.size(),r});if(from<0||!journeyOn||!stack.empty()||(testing&&!getenv("JOURNEY"))||!pLoaded||!pGet("journey.jpg"))return;
  auto&a=art("journey");if(!a.ok)return;g.setImage(163,a.px.data(),a.w,a.h);if(!g.has(164)){std::vector<u8> d(48*48*4);for(int y=0;y<48;y++)for(int x=0;x<48;x++){float q=hypotf(x-23.5f,y-23.5f)/23.5f;u8*p=&d[((size_t)y*48+x)*4];p[0]=p[1]=p[2]=255;p[3]=(u8)(255*std::clamp((1-q)*6,0.f,1.f));}g.setImage(164,d.data(),48,48);}
  mapWay=v;mapA=from;mapB=r;mapT=0;mapCx=-1;mapOn=true;au.ui(0); }
static void wayAt(int a,int b,float t,float&x,float&y){ const Land&A=land(a),&B=land(b);float dx=B.x-A.x,dy=B.y-A.y,l=hypotf(dx,dy),k=std::min(.16f*l,70.f)*(a>b?-1:1);if(b==9)k=-150;float mx=(A.x+B.x)/2-dy/l*k,my=(A.y+B.y)/2+dx/l*k,u=1-t;x=u*u*A.x+2*u*t*mx+t*t*B.x;y=u*u*A.y+2*u*t*my+t*t*B.y;float w=sinf(t*l*.035f)*7*sinf(t*3.1416f);x-=dy/l*w;y+=dx/l*w; }
void mapDraw(){ const float W=g.uw(),go=std::clamp((mapT-.8f)/2.4f,0.f,1.f),q=go*go*(3-2*go),a=std::clamp(mapT*2,0.f,1.f)*std::clamp((5.6f-mapT)*1.8f,0.f,1.f);float hx,hy;wayAt(mapA,mapB,q,hx,hy);
  const float z=1.5f*1.1f;float cx=std::clamp(hx*z,W/2,1280*z-W/2),cy=std::clamp(hy*z,540.f,720*z-540);if(mapCx<0){mapCx=cx;mapCy=cy;}float f=std::min(1.f,camT*2.2f);mapCx+=(cx-mapCx)*f;mapCy+=(cy-mapCy)*f;const float ox=W/2-mapCx,oy=540-mapCy;
  g.rect(0,0,W,1080,0x000000ff);g.image(163,ox,oy,1280*z,720*z,0xffffffff);
  auto dot=[&](float x,float y,float s,u32 c){g.image(164,ox+x*z-s/2,oy+y*z-s/2,s,s,c);};
  auto way=[&](int A,int B,float to,u32 ink,u32 edge,float s){float x0,y0;wayAt(A,B,0,x0,y0);float run=0,lx=x0,ly=y0;std::vector<std::pair<float,float>> P;for(int i=1;i<=400;i++){float t=i/400.f;if(t>to)break;float x,y;wayAt(A,B,t,x,y);run+=hypotf(x-lx,y-ly);lx=x;ly=y;if(run>=11.5f){run=0;P.push_back({x,y});}}for(auto&p:P)dot(p.first,p.second+1.2f,s*1.45f,edge);for(auto&p:P)dot(p.first,p.second,s,ink);};
  for(size_t i=1;i<mapWay.size();i++)way(mapWay[i-1],mapWay[i],1,0x6a2a18a0,0x1a0c0a60,8);
  way(mapA,mapB,q,0xd8401cff,0x200a08d0,12);
  auto mark=[&](float x,float y,float s,float al){for(int e=0;e<2;e++)for(int k=0;k<2;k++)for(int i=-6;i<=6;i++){float u=i/6.f*s;dot(x+(k?u:-u),y+u*.8f,e?8.f:12.f,mixc(e?0xd8401cff:0x200a08ff,al));}};
  {const Land&A=land(mapA);dot(A.x,A.y,19,0x200a08e0);dot(A.x,A.y,12,0xd8401cff);}
  if(go<1){float b=1+.12f*sinf(mapT*9);dot(hx,hy,25*b,0x200a08e0);dot(hx,hy,17*b,0xffb040ff);}else{float k=std::min(1.f,(mapT-3.2f)*4);mark(land(mapB).x,land(mapB).y,9*(1.5f-.5f*k),k);}
  if(mapT>2.9f){float k=std::min(1.f,(mapT-2.9f)*3);S n=land(mapB).n;float w=g.textW(0,46,n)+130,x=std::clamp(ox+land(mapB).x*z-w/2,30.f,W-w-30),up=oy+land(mapB).y*z-138,dn=oy+land(mapB).y*z+46,y=(land(mapA).y>land(mapB).y&&up>24)||dn>940?up:dn;paper(x,y,w,86,k);g.text(0,46,x+w/2,midY(0,46,y+43),n,mixc(0x3b1d0eff,k),1);}
  if(a<1)g.rect(0,0,W,1080,mixc(0x000000ff,1-a)); }
// ---- the menu
int menuLook=0; void menuLookNow(){ if(const char*x=getenv("MENULOOK")){menuLook=atoi(x);return;}int p=0;if(e&&!plusOn)p=e->pageLib();if(landOf(p)<0){p=0;scanSlots();for(int i=0;i<13&&!p;i++){std::vector<u8> d;if(!readFile(slotFile(i,".meta"),d))continue;S t(d.begin(),d.end());if(t.rfind("Location ",0)==0)p=atoi(t.c_str()+9);if(landOf(p)<0)p=0;}}int r=landOf(p);if(r>=0)menuLook=r>=6?2:r>=4?1:0;else menuLook=0; }
void menuSnow(bool front){ if(menuLook!=1)return;const float W=g.uw();for(int i=0;i<150;i++){float s=fmodf(i*.6180339f,1);if((s>.72f)!=front)continue;float v=.035f+.075f*s,q=fmodf((float)T*v+i*.7548f,1),x=fmodf(i*.5698f+(float)T*(-.006f-.012f*s)+4,1)*(W+120)-60+sinf((float)T*(.5f+s)+i)*(10+26*s),y=q*1140-30,r=(front?5.f:2.2f)+5*s*s;g.glow(x,y,r*1.5f,mixc(0xe8f0ffff,(front?.8f:.55f)+.2f*s));} }
