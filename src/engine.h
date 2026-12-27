// Game runtime: script VM, message bus, sprites, animations, buttons, timers, walking.
#pragma once
#include "res.h"
#include <list>
#include <set>
#include <deque>
#include <functional>
constexpr int GW=640,GH=480;
constexpr u32 ABSP=0x40000000;          // tag for script-memory pointers handed to native calls
struct Sprite{int id=0;u32 owner=0;u16 z=0;int x=0,y=0,w=0,h=0;float scale=100;BitmapP bmp;int textFont=0;bool textOnly=false;};
struct Track{u16 type,z;u32 end;s16 delay;u16 cur;s16 ox,oy;};
struct Anim{bool wide=false;/* with what happens beside the old picture */std::shared_ptr<Lib> lib;u32 id=0,alias=0;int x=0,y=0,z=0,cx=0,cy=0;bool paused=false;int total=0,rem=0;float scale=100;std::vector<Track> tr;const u8*p=nullptr,*base=nullptr,*end=nullptr;};
struct Button{int id,prio;bool on;int type,lib;std::vector<int> d;};
struct EvDef{int lib;std::vector<int> flags;std::vector<std::pair<int,int>> map;};   // (script,key)
struct Timer{u32 start=0;int interval=0,count=0,script=0;int paused=0;};
struct TextLine{std::string text;int font=0,x=0,y=0,w=0,h=0,align=0;};
struct FontGlyph{int w=0,h=0,a=0,b=0,c=0;std::vector<u8> px;};
struct Font{int height=0;std::map<int,FontGlyph> g;u8 color=0;int hist[256]={};};
struct WalkStep{int ax,ay,x,y,code,anim,frame,scale,z;bool gap=false;};
struct WalkLink{int v[14];int za=0,zb=0;bool rev=false,vis=false;};
struct Walk{
  int cell=10,gw=0,gh=0,mapId=0;std::vector<u8> grid;std::vector<int> ly{480,200},lz{100,100},ls{100,100};std::vector<WalkLink> links;
  int animId[68]={},hx[68]={},hy[68]={},nf[68]={};int stepA=90,stepB=15,stepC=52;
  std::deque<WalkStep> path;int x=0,y=0,ax=0,ay=0,dir=4,cur=0,wait=0,zone=0,code=0,lx=0,ly_=0,lzv=0;bool moving=false,paused=false,zoneChg=false;
  // His way goes on beside the old picture (way: -1 left, 1 right) from the point tx,ty, where the game believes him to end up looking to tdir. leave: the game has already asked for the next place
  // and waits until he is out of sight; gone: he is, and keep is where he was when it asked.
  // brink: the side on which he last did so in this place.
  int way=0,brink=0,tx=0,ty=0,tdir=0;int keep[6]={};bool leave=false,gone=false,asked=false;
};
struct Host{ // implemented by the application
  std::function<void(Blob,int id,int ch)> playSound; std::function<void(int id,int ch)> stopSound; std::function<void(int ch,int vol)> soundVolume;
  std::function<bool(int handle,const std::string&file,int x,int y,int flags)> videoStart; std::function<void(int)> videoStop; std::function<void(int,int)> videoPause; std::function<void(int,int,int)> videoVolume;
  std::function<void()> quit; std::function<bool(Bitmap&)> isHero; std::function<void(int page)> spareLine; std::function<void(const std::string&)> log; std::function<void(int lib)> libLoaded; std::function<void(int lib,int id,int tick)> animTick;
};
bool gesturing(const Sprite&s);
struct Engine{
  std::string root,saveDir; Host host; std::map<std::string,std::map<std::string,std::string>> ini;
  u32 now=0; int fps=8; u32 rng=1;
  // --- libraries
  std::list<std::shared_ptr<Lib>> libs; std::deque<u32> libQueue; std::map<int,std::shared_ptr<Lib>> cache;
  // --- vm
  std::vector<u8> mem; int bp=0,sp=0,depth=0; struct Str{std::vector<u16> s;int ref=0;}; std::vector<std::unique_ptr<Str>> str; int curScript=0;
  // --- stage
  std::list<Sprite> sprites; // back to front
  BitmapP bg; int bgId=0; int scrollX=0,scrollY=0; std::map<int,std::vector<u8>> tables; u8 pal[256][3]={},eff[256][3]={}; int bright=100; u32 palRev=0,bgRev=0;
  std::list<Anim> anims; std::vector<Button> buttons; std::map<int,std::vector<EvDef>> events; Timer timers[16];
  int aimB=0,aimX=0,aimY=0; u32 aimT=0; int aim(int x,int y); int soundX=-1; int mx=0,my=0,hover=0,cursor=0,curHX=0,curHY=0; bool cursorShown=false,mouseActive=false,quitting=false;
  int textFont=0,textAlign=0; bool textWrap=true; std::map<int,Font> fonts; std::map<int,std::vector<TextLine>> spriteText;
  Walk wk; int seenW=640; void besides(int&l,int&r)const; /* the columns of the painted sides that are seen now beside this place */ bool heroShown()const; void leaveNow(); // he need not be waited for
  // --- api
  bool init(const std::string&root,const std::string&saves,std::string&err);
  void frame(u32 ms);                     // timers
  void tick();                            // one animation frame
  void tickOnce(); bool onlyHero=false; int heroDue(int far); std::map<int,int> dueSeen; // he hurries when a scene is about to show him elsewhere
  s32 send(int id,std::initializer_list<s32> a){std::vector<s32> v(a);return send(id,v.data(),(int)v.size());}
  s32 send(int id,s32*a,int n);
  void mouseMove(int x,int y); void click(int msg); int hitButton(int x,int y); int hitSprite(int x,int y);
  std::shared_ptr<Lib> gest; bool gestures=true; int gestTest=-1; std::shared_ptr<Lib> gestLib(int id); bool gesture(int hero); void lostThings(); bool pileOn=false; int spare(int id); std::map<int,int> spareTurn; int muteAnim=0,mutePage=0; std::pair<int,int> sayInstead{0,0}; u32 flyAt=0; int walkLib(); /* the hero's movements that the finished game left unused */ std::shared_ptr<Lib> peek(int id); /* a file to look into, without opening its page */ bool loadLib(int id,bool quiet=false); int wkZ(int y); int wkS(int y); int wkZone(int x,int y); int interpScale(int y){return wkS(y);} void wkTest(int x0,int y0,int x1,int y1,int end){wkSeg(x0,y0,x1,y1,0,0);if(end)wkTurn(x1,y1,wk.dir>8?wk.dir*wk.code:wk.dir,end);} void loadQuiet(int id){loadLib(id,true);} void unloadLib(int id); bool hasLib(int id)const; int pageLib()const; int bgLib=0,asPage=0; /* the place whose picture is shown; while a frame is drawn, the place that it belongs to */
  Blob res(u32 type,int id,std::shared_ptr<Lib>*owner=nullptr); BitmapP bitmap(int id);
  int waveAge(const Anim&a,size_t track)const; bool save(std::vector<u8>&out); bool restore(const std::vector<u8>&in); void mendCross();
  bool noSettle=false; /* tests: as it was before */ int lost=0,gap=0; /* animations that are not in the files: in a close-up, on a board */ std::string text(int sid)const; static std::string plain(const std::string&s); void L(const char*fmt,...); mem32*ptr(s32 v,int bytes=4); void setPalette(const u8*rgb,int first,int n,int b);
  std::map<int,int> unknown; bool trace=false;
 private:
  s32 run(int script,int nargs); s32 callScript(int script,const s32*a,int n); s32 native(int id,s32*a,int n,bool&handled); s32 dispatchEvent(int id,s32*a,int n,bool&handled);
  void pumpQueue(); int newStr(); int strCow(mem32*h); void strRel(mem32*h); void insertSprite(Sprite s);
  bool showSprite(int id,u32 owner,int z,int cx,int cy,int px,int py,float scale); void hideSprite(int id,u32 owner); void moveSprite(int id,u32 owner,int dx,int dy,int dz,float sc,bool matchLo);
  int startAnim(int id,int x,int y,int z,u32 owner); bool stopAnim(u32 id); void settle(Anim&a); bool crossing(int id)const; bool leaving=false; /* a file is being closed: nothing stays of its scenes */ void dropAnim(Anim&a,bool hide); void hoverAt(int x,int y);
  int drawText(int sprite,int sid,int l,int t,int r,int b); Font*font(int id);
  void walkMap(int id); int wkCell(int cx,int cy); int wkOpen(int cx,int cy); void wkSeg(int ax,int ay,int bx,int by,int d0,int d1); void wkAdd(int x,int y,int code,int frame); void wkTurn1(int x,int y,int from,int to); bool wkTurn(int x,int y,int from,int to); int wkGo(int x0,int y0,int x1,int y1,int d0,int d1); void wkTick(); void wkEnd(); void wkSkip(); void wkDone(); void wkOut(int x); void wkAsked(); void wkLeft(); std::vector<std::pair<int,int>> wkLinks(int za,int zb,int x,int y);
  void walkMsg(int id,s32*a);
};
