// The closing titles, included inside struct App. The screenplay asks for them after the last film, over the sign of the clan and with
// drums; the game never got them. The picture behind them is a moment of the last film, taken from the player's own file at run time.
struct CredLine{int k;const char*a;const char*b;}; // 0 space, 1 title, 2 heading, 3 name, 4 small text, 5 role and name
static constexpr CredLine CRED[]={{1,"Lord of the Clans",nullptr},{4,"1996 - 1998",nullptr},{0,nullptr,nullptr},{2,"A game by",nullptr},{3,"Blizzard Entertainment",nullptr},{3,"Animation Magic",nullptr},{0,nullptr,nullptr},
 {2,"Design",nullptr},{3,"Bill Roper",nullptr},{3,"Chris Metzen",nullptr},{0,nullptr,nullptr},{2,"Design revision",nullptr},{3,"Steve Meretzky",nullptr},{0,nullptr,nullptr},
 {2,"Voices",nullptr},{5,"Thrall","Clancy Brown"},{5,"Orgrim Doomhammer","Peter Cullen"},{5,"Drek'Thar","Tony Jay"},{0,nullptr,nullptr},
 {4,"and everyone who drew, painted, wrote, played and spoke for this game,",nullptr},{4,"and whose names its files do not tell.",nullptr},{0,nullptr,nullptr},
 {4,"The game was cancelled on 22 May 1998, when it was nearly finished.",nullptr},{4,"It was never released.",nullptr},{0,nullptr,nullptr},{0,nullptr,nullptr},
 {1,"Remaster",nullptr},{0,nullptr,nullptr},{3,"slipciok85",nullptr},{0,nullptr,nullptr},{2,"The second story",nullptr},{3,"The Drum of Names",nullptr},{0,nullptr,nullptr},
 {2,"New voices, sounds and music made with",nullptr},{3,"ElevenLabs",nullptr},{3,"PixelLab",nullptr},{0,nullptr,nullptr},
 {2,"Restoration of the films, in copies that have it",nullptr},{3,"DerSilver83",nullptr},{4,"Warcraft Adventures Cutscenes Remaster Project",nullptr},{0,nullptr,nullptr},{0,nullptr,nullptr},
 {4,"Unofficial fan remaster. Not affiliated with or endorsed by Blizzard Entertainment.",nullptr},{0,nullptr,nullptr},{0,nullptr,nullptr},{1,"Thank you for playing",nullptr}};
bool credOn=false,credDone=false,credPic=false; float credT=0,credH=0; std::future<std::vector<u8>> credBg;
static float credStepH(int k){return k==0?46.f:k==1?96.f:k==2?50.f:k==4?46.f:62.f;}
// Looked up while the last film runs, in a thread of its own.
void credFind(const S&f){ if(credBg.valid())return;credBg=std::async(std::launch::async,[f]{std::vector<u8> o;Smk s;if(!s.open(f)||s.w!=640||s.h!=480)return o;const int at=(int)(155*s.fps);if(s.frames<=at)return o;while(s.cur<=at&&!s.done())s.next();o.resize(640*480*4);for(size_t i=0;i<640*480;i++){const u8*p=s.pal[s.px[i]];o[i*4]=p[0];o[i*4+1]=p[1];o[i*4+2]=p[2];o[i*4+3]=255;}return o;}); }
void credStart(){ credOn=true;credPic=false;credT=0;credH=0;for(auto&l:CRED)credH+=credStepH(l.k);au.stopAll();if(auto d=pGet("m_menu.mp3")){au.chanVol(3,0);au.mp3(990002,3,*d,1,true);}if(credBg.valid()){auto v=credBg.get();if(!v.empty()){g.setImage(170,v.data(),640,480);credPic=true;}} }
static constexpr float CREDV=62; float credLen()const{return (1080+credH-540)/CREDV+5.5f;}
void credEnd(){ if(!credOn||credT<.6f)return;credT=std::max(credT,credLen()-1.f); }
void credStep(float dt){ credT+=dt;if(credT>=credLen()){credOn=false;credDone=true;} }
void credDraw(){ const float W=g.uw(),L=credLen();g.rect(0,0,W,1080,0x04060cff);const float in=std::min(1.f,credT/2.5f),out=std::clamp((L-credT)/1.f,0.f,1.f),A=in*out;
  if(credPic){const float z=1.02f+.1f*credT/L,vw=1/z,vh=std::min(1.f,1080/W*640/480*1.f)/z;g.imageUV(170,0,0,W,1080,.5f-vw/2,.5f-vh/2,.5f+vw/2,.5f+vh/2,mixc(0xffffffff,A));g.rect(0,0,W,1080,0x04060cb8);for(int i=0;i<12;i++){g.rect(0,i*20.f,W,20,mixc(0x04060cff,.5f*(1-i/12.f)));g.rect(0,1060-i*20.f,W,20,mixc(0x04060cff,.5f*(1-i/12.f)));}}
  float y=1080-credT*CREDV;const float stop=540-48;float last=y;for(auto&l:CRED)last+=credStepH(l.k);last-=96;if(last<stop)y+=stop-last; // the last line stays in the middle
  for(auto&l:CRED){const float h=credStepH(l.k);if(l.k&&y>-90&&y<1090){const float f=std::clamp(std::min((y+20)/120,(1040-y)/120),0.f,1.f)*A;auto put=[&](int font,float z,const char*s,u32 c,float x,int al){g.text(font,z,x+2,y+3,s,mixc(0x000000d0,f),al);g.text(font,z,x,y,s,mixc(c,f),al);};
      if(l.k==1)put(0,78,l.a,0xffdda8ff,W/2,1);else if(l.k==2)put(1,37,l.a,0xff9a4aff,W/2,1);else if(l.k==3)put(0,50,l.a,0xf4e6ccff,W/2,1);else if(l.k==4)put(1,37,l.a,0xd8c3a5ff,W/2,1);else{put(1,40,l.a,0xff9a4aff,W/2-28,2);put(0,48,l.b,0xf4e6ccff,W/2+28,0);}}y+=h;} }
