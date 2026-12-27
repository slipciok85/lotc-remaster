// Message bus, stage, animation player and library management.
#include <cstdlib>
#ifdef __GLIBC__
#include <malloc.h>
#endif
#include "engine.h"
#include "beyond.h"
#include <cmath>
#include <ctime>
#include <algorithm>
#include <cstdio>
static std::string trim(std::string s){size_t a=s.find_first_not_of(" \t\r\n"),b=s.find_last_not_of(" \t\r\n");return a==std::string::npos?"":s.substr(a,b-a+1);}
static std::string low(std::string s){for(auto&c:s)c=(char)tolower((unsigned char)c);return s;}
bool Engine::init(const std::string&r,const std::string&saves,std::string&err){
  root=r;saveDir=saves; std::string p=findNoCase(root,"BOOK.INI"); std::vector<u8> d; if(p.empty()||!readFile(p,d)){err="BOOK.INI was not found in the selected folder.";return false;}
  std::string sec,ln; d.push_back('\n'); for(u8 c:d){ if(c!='\n'){ln+=(char)c;continue;} ln=trim(ln); if(!ln.empty()&&ln[0]=='['){sec=low(ln.substr(1,ln.find(']')-1));} else if(!ln.empty()&&ln[0]!=';'){size_t e=ln.find('='); if(e!=std::string::npos){auto k=low(trim(ln.substr(0,e))); if(!ini[sec].count(k))ini[sec][k]=trim(ln.substr(e+1));}} ln.clear(); }
  auto num=[&](const char*k,int def){auto&m=ini["common"];auto i=m.find(k);return i==m.end()?def:atoi(i->second.c_str());};
  fps=std::clamp(num("fps",8),1,60); mem.assign(num("scriptmem",65536)+32768,0); sp=bp=(int)mem.size(); str.clear();str.push_back(nullptr); rng=getenv("SEED")?(u32)atoi(getenv("SEED")):(u32)time(nullptr);
  if(!loadLib(num("startup",99))){err="The start-up library (warcr099.rsc) could not be loaded.";return false;} return true; }
Blob Engine::res(u32 t,int id,std::shared_ptr<Lib>*o){ if(!(id&0xffff))return {}; for(auto&l:libs){Blob b=l->get(t,id); if(b){if(o)*o=l;static const bool note=getenv("ANIMLOG")!=nullptr;if(note){static std::set<u64> S;if(S.insert((u64)t<<32^(u64)l->id<<17^(u64)(id&0xffff)).second)printf("USE %c%c%c%c %d %d\n",t&255,t>>8&255,t>>16&255,t>>24,l->id,id&0xffff);}return b;}} if(gest&&(t==T_ANIM||t==T_BMAP||t==T_WAVE)&&(id&0xffff)>=11039&&(id&0xffff)<=14999){Blob b=gest->get(t,id);if(b){if(o)*o=gest;return b;}} return {}; }
static std::map<const u8*,std::weak_ptr<Bitmap>> wc; static std::list<std::pair<const u8*,BitmapP>> lru; // unpacked pictures, known by their place in the library
BitmapP Engine::bitmap(int id){ Blob b=res(T_BMAP,id); if(!b)return nullptr;
  auto i=wc.find(b.p); if(i!=wc.end())if(auto s=i->second.lock())return s; auto r=decodeBitmap(b); if(r){wc[b.p]=r;lru.push_front({b.p,r}); if(lru.size()>400)lru.pop_back(); if(wc.size()>20000)wc.clear();} return r; }
bool Engine::hasLib(int id)const{for(auto&l:libs)if(l->id==id)return true;return false;}
int Engine::pageLib()const{ if(asPage)return asPage; for(auto&l:libs) if(l->id!=99&&(l->id<200||(l->id>=300&&l->id<400))&&l->id!=92) return l->id; return 0; } // 2xx: figures, 4xx: the sound of steps
std::shared_ptr<Lib> Engine::gestLib(int id){ if(!gest||gest->id!=id)gest=peek(id);return gest; }
// Two files of the game (209 and 210, one for each side of the light) hold more than thirty gestures of the waiting hero, made for the
// same script as the four that the game shows. Nothing in the game opens them. They take turns with the four here.
bool Engine::gesture(int hero){ auto l=gestLib(hero-2);if(!l)return false;auto M=[&](int a){return (s32)rd32(&mem[a]);};if(wk.moving||M(136)||M(144)||M(104)||M(100)>60||M(100)==40||M(100)==14)return false;const int d=M(1604);if(d!=2&&d!=4&&d!=6&&d!=8)return false;Blob b=l->get(T_DTAB,33003);if(!b||b.n<16)return false;const int c=(int)rd32(b.p+8),n=(int)rd32(b.p+12);if(c!=4||n<1||16+(u32)c*n*4>b.n)return false;
  static u32 r=0x5eed;static int last=-1;r=r*1664525u+now+1013904223u;static u32 when=0;if(gestTest<0&&((now>=when&&now-when<13000)||(r>>20)%5<2))return false; /* now and then, not all the time */for(int go=0;go<12;go++){r=r*1664525u+1013904223u;int k=gestTest>=0?gestTest%n:(int)((r>>16)%n);if(gestTest<0&&(k==last||k==34))continue; /* 34: nothing moves */
    int an=(int)rd32(b.p+16+(k*4+d/2-1)*4);if(!an||!l->get(T_ANIM,an)){if(gestTest>=0)return false;continue;}last=k;when=now;*(mem32*)&mem[168]=an;send(35032,{an,M(1612)-300,M(1616)-300,M(1620)});send(35048,{an,M(1608),300,300});return true;}
  return false; }
std::shared_ptr<Lib> Engine::peek(int id){ for(auto&l:libs)if(l->id==id)return l;auto c=cache.find(id);if(c!=cache.end())return c->second;auto&m=ini["libs"];auto i=m.find(std::to_string(id));if(i==m.end())return nullptr;std::string p=findNoCase(root,i->second);auto l=std::make_shared<Lib>();if(p.empty()||!l->load(p,id))return nullptr;return l; }
bool Engine::loadLib(int id,bool quiet){
  if(hasLib(id))return true; std::shared_ptr<Lib> l; auto c=cache.find(id); if(c!=cache.end())l=c->second; else { auto&m=ini["libs"];auto i=m.find(std::to_string(id)); if(i==m.end()){L("library %d is not listed",id);return false;}
    std::string p=findNoCase(root,i->second); l=std::make_shared<Lib>(); if(p.empty()||!l->load(p,id)){L("library %d is missing",id);return false;} cache[id]=l; size_t tot=0; for(auto&k:cache)tot+=k.second->data.size(); if(tot>(96u<<20)){for(auto k=cache.begin();k!=cache.end();)if(!hasLib(k->first)&&k->first!=id)k=cache.erase(k);else ++k;
      wc.clear();lru.clear(); /* the places are free for other libraries now: nothing may remember them */
#ifdef __GLIBC__
      malloc_trim(0);
#endif
    } }
  libs.push_front(l); L("+lib %d",id);
  for(auto&t:l->types)for(auto&r:t.second){ const u8*p=r.second.p;u32 n=r.second.n;
    if(t.first==T_VARI&&n>=12&&rd32(p+4)==8){ int k=rd32(p+8); for(int i=0;i<k&&12u+i*4+4<=n;i++){u32 a=rd32(p+12+i*4); if(a+4<=mem.size()){s32*h=(s32*)&mem[a]; if(!*h)*h=newStr();else if(*h>0&&*h<(int)str.size()&&str[*h])str[*h]->ref++;}} }
    else if(t.first==T_BUTN&&n>=16){ Button b;int ty=rd16(p);b.id=r.first;b.on=ty>>15;b.type=ty&0xfff;b.prio=rd16(p+2);b.lib=id;int k=rd16(p+14);for(int i=0;i<k&&16u+i*2+2<=n;i++)b.d.push_back(b.type==4?(int)rd16(p+16+i*2):(int)rs16(p+16+i*2)); if((b.type<2&&b.d.size()<4)||b.d.empty())continue;
      auto i=std::upper_bound(buttons.begin(),buttons.end(),b.prio,[](int v,const Button&q){return v<q.prio;}); buttons.insert(i,b); }
    else if(t.first==T_EVNT&&n>=24){ EvDef e;e.lib=id;u32 o=16,k=rd32(p+o);o+=4; if(k>20)continue; for(u32 i=0;i<k&&o+4<=n;i++,o+=4)e.flags.push_back(rd32(p+o)); if(o+4>n)continue; k=rd32(p+o);o+=4; for(u32 i=0;i<k&&o+4<=n;i++,o+=8)e.map.push_back({(int)rd32(p+o),o+8<=n?(int)rd32(p+o+4):0}); events[r.first].push_back(e); } }
  if(quiet)return true; if(host.libLoaded)host.libLoaded(id); send(3,{id}); return true; }
void Engine::unloadLib(int id){
  auto i=libs.begin(); while(i!=libs.end()&&(*i)->id!=id)++i; if(i==libs.end())return; auto l=*i;
  leaving=true;for(auto&a:l->types[T_ANIM])stopAnim(a.first);leaving=false; libs.erase(i); L("-lib %d",id);
  for(auto&r:l->types[T_VARI]){const u8*p=r.second.p;u32 n=r.second.n; if(n>=12&&rd32(p+4)==8){int k=rd32(p+8);for(int q=0;q<k&&12u+q*4+4<=n;q++){u32 a=rd32(p+12+q*4);if(a+4<=mem.size())strRel((s32*)&mem[a]);}}}
  buttons.erase(std::remove_if(buttons.begin(),buttons.end(),[&](const Button&b){return b.lib==id;}),buttons.end()); hover=0;
  for(auto e=events.begin();e!=events.end();){auto&v=e->second;v.erase(std::remove_if(v.begin(),v.end(),[&](const EvDef&d){return d.lib==id;}),v.end()); if(v.empty())e=events.erase(e);else ++e;}
  for(auto&t:timers)if(t.script&&!res(T_SCRP,t.script))t.count=t.script=0;
  send(4,{id}); }
void Engine::pumpQueue(){ int guard=0; while(!libQueue.empty()&&guard++<500){u32 v=libQueue.front();libQueue.pop_front(); if(v>>16){int id=v&0xffff;if(hasLib(id))send(3,{id}); /* already there: whoever asked waits for the answer all the same */ else loadLib(id);}else unloadLib(v&0xffff);} }
s32 Engine::dispatchEvent(int id,s32*a,int n,bool&h){ auto i=events.find(id); if(i==events.end()||i->second.empty())return 0; EvDef e=i->second.back(); int s=0; if(e.map.empty())return 0;
  if(e.flags.empty())s=e.map[0].first; else { int def=0;bool f=false; for(auto&m:e.map){ if(n>0&&m.second==a[0]){s=m.first;f=true;break;} if(m.second==0)def=m.first; } if(!f)s=def; }
  if(!s)return 0; std::vector<s32> v(a,a+n); v.resize(std::max<size_t>(n,e.flags.size())); for(size_t k=0;k<e.flags.size();k++)if((e.flags[k]&0x40)&&(u32)v[k]>=ABSP)v[k]-=ABSP; h=true; return callScript(s,v.data(),(int)v.size()); }
s32 Engine::send(int id,s32*a,int n){ if(id==224&&n>1)wkAsked(); /* the game goes to another place */ if(id==258&&n>0&&(a[0]&0xffff)>=14569&&(a[0]&0xffff)<=14694)for(auto&q:anims)if(q.rem>1&&(q.id&0xffff)==(u32)(a[0]&0xffff)){q.rem=1;return 1;} /* the scripts ask how long his gesture still takes before they obey a click: a long one ends at once */
 if(id==211&&n>0&&!a[0]){for(auto&q:anims)if(q.rem&&(q.id&0xffff)>=14569&&(q.id&0xffff)<=14694)return 0; /* one at a time */ auto i=events.find(211);int who=i==events.end()||i->second.empty()?0:i->second.back().lib;if(who>=211&&who<=214){const int w=walkLib();if((w&&w<200)||(pageLib()==5&&rd32(&mem[2328]))){static const bool note=getenv("ANIMLOG")!=nullptr;if(note)printf("idle left out: page %d steps %d\n",pageLib(),w);return 0;} /* he wears something that belongs to this place only: the usual gestures would show him without it, and at another size */
    if(gestures&&who<213&&gesture(who))return 0;}}
  if(trace&&id!=9&&id!=36014&&id!=37002&&id!=37001&&!(id>=35050&&id<=35055)){std::string t;for(int k=0;k<n&&k<6;k++)t+=" "+std::to_string(a[k]);L("  %*ssend %d(%s ) in %d",depth*2,"",id,t.c_str(),curScript);} bool h=false,h2=false; s32 r=native(id,a,n,h); s32 q=dispatchEvent(id,a,n,h2); if(id==2&&n>0&&wk.wait&&wk.wait==a[0]){wk.wait=0;wkTick();} /* a crossing says itself that it is done: from here on its drawings are gone, and he goes on at once */ if(h2)return q; if(!h&&id>1000&&!unknown[id]++)L("unhandled message %d (%d args) from script %d",id,n,curScript); return r; }
// ---------------------------------------------------------------- sprites
void Engine::insertSprite(Sprite s){ auto i=sprites.begin(); while(i!=sprites.end()&&s.z<=i->z)++i; sprites.insert(i,std::move(s)); }
static bool same(const Sprite&s,int id,u32 o){return s.id==id&&(s.owner>>16)==(o>>16)&&((s.owner&0xffff)==0||o==0||s.owner==o);}
bool Engine::showSprite(int id,u32 o,int z,int cx,int cy,int px,int py,float sc){
  if(!id)return false; auto i=sprites.begin(); while(i!=sprites.end()&&!same(*i,id,o))++i; bool nw=i==sprites.end(); Sprite s;
  if(nw){ s.bmp=bitmap(id); if(!s.bmp)return true; s.id=id;s.z=(u16)z; } else s=*i; s.owner=o;
  if(sc==0)sc=s.scale; sc=std::clamp(sc,5.f,500.f); s.scale=sc; if(sc==100){s.x=px;s.y=py;s.w=s.bmp->w;s.h=s.bmp->h;} else {float k=sc*.01f,fx=cx*(1-k),fy=cy*(1-k); s.x=(int)floorf(fx)+px;s.y=(int)floorf(fy)+py;s.w=(int)ceilf((s.bmp->w-1)*k+fx)+1+px-s.x;s.h=(int)ceilf((s.bmp->h-1)*k+fy)+1+py-s.y;}
  if(nw&&id>=11001&&id<=11008&&!(o>>16))for(auto k=sprites.begin();k!=sprites.end();)k=k->id>=11001&&k->id<=11008&&k->id!=id&&!k->owner?sprites.erase(k):std::next(k); /* he stands in one place only: a walk that was skipped before its first step left his old drawing behind */
  if(nw)insertSprite(s); else if((u16)z!=s.z){s.z=(u16)z;sprites.erase(i);insertSprite(s);} else *i=s; return nw; }
void Engine::hideSprite(int id,u32 o){ for(auto i=sprites.begin();i!=sprites.end();){ if((id==0||i->id==id)&&(o==0||o==i->owner||((o&0xffff)==0&&(o>>16)==(i->owner>>16)))){spriteText.erase(i->id);i=sprites.erase(i);}else ++i; } }
void Engine::moveSprite(int id,u32 o,int dx,int dy,int dz,float sc,bool){ if(!id)return; for(auto i=sprites.begin();i!=sprites.end();++i)if(same(*i,id,o)){ i->owner=o;i->x+=dx;i->y+=dy; if(sc>0){i->scale=std::clamp(sc,5.f,500.f);i->w=(int)ceilf((i->bmp->w-1)*i->scale*.01f)+1;i->h=(int)ceilf((i->bmp->h-1)*i->scale*.01f)+1;} if(dz){Sprite s=*i;s.z=(u16)(s.z+dz);sprites.erase(i);insertSprite(s);} return; } }
// The restored gestures have pictures of their own which no list of the game knows: to the pointer they are the waiting hero (33106 is one of his).
bool gesturing(const Sprite&s){const u32 a=s.owner&0xffff;return a>=14569&&a<=14694;}
int Engine::hitSprite(int x,int y){ for(auto i=sprites.rbegin();i!=sprites.rend();++i){ if(!i->z||!i->bmp||x<i->x||y<i->y||x>=i->x+i->w||y>=i->y+i->h||i->w<1||i->h<1)continue; int sx=(x-i->x)*i->bmp->w/i->w,sy=(y-i->y)*i->bmp->h/i->h; if(i->bmp->px[(size_t)sy*i->bmp->w+sx])return gesturing(*i)?33106:i->id; } return 0; }
int Engine::hitButton(int x,int y){ int s=hitSprite(x,y); for(auto&b:buttons){ if(!b.on)continue; auto&d=b.d; bool h=false;
    if(b.type==4)h=s&&std::find(d.begin(),d.end(),s)!=d.end(); else if(b.type==0)h=x>=d[0]&&x<d[2]&&y>=d[1]&&y<d[3];
    else if(b.type==1){float cx=(d[0]+d[2])*.5f,cy=(d[1]+d[3])*.5f,rx=std::max(1.f,(d[2]-d[0])*.5f),ry=std::max(1.f,(d[3]-d[1])*.5f),u=(x-cx)/rx,v=(y-cy)/ry;h=u*u+v*v<=1;}
    else if(b.type==3){int n=(int)d.size()/2;for(int i=0,j=n-1;i<n;j=i++){int xi=d[i*2],yi=d[i*2+1],xj=d[j*2],yj=d[j*2+1];if((yi>y)!=(yj>y)&&x<(float)(xj-xi)*(y-yi)/(yj-yi)+xi)h=!h;}}
    if(h)return b.id; } return 0; }
// A glint or a spark that flies over a thing for a moment does not take it away from the pointer.
int Engine::aim(int x,int y){ int b=hitButton(x,y);if(b){aimB=b;aimT=now;aimX=x;aimY=y;return b;}if(!aimB||now-aimT>220||abs(x-aimX)>3||abs(y-aimY)>3)return 0;
  for(auto&q:buttons)if(q.id==aimB&&q.on&&q.type==4)for(auto&s:sprites)if(s.z&&s.bmp&&s.w>0&&s.h>0&&x>=s.x&&y>=s.y&&x<s.x+s.w&&y<s.y+s.h&&std::find(q.d.begin(),q.d.end(),gesturing(s)?33106:s.id)!=q.d.end()&&s.bmp->px[(size_t)((y-s.y)*s.bmp->h/s.h)*s.bmp->w+(x-s.x)*s.bmp->w/s.w])return aimB;return 0; }
void Engine::hoverAt(int x,int y){ if(mouseActive){ int b=aim(x,y); if(b!=hover){int o=hover;hover=b; if(o)send(15,{o}); if(b)send(14,{b}); send(16,{b,x,y});} else if(x!=mx||y!=my)send(16,{b,x,y}); } mx=x;my=y; }
void Engine::mouseMove(int x,int y){hoverAt(x,y);}
void Engine::click(int m){ if(wk.leave){leaveNow();return;} if(!cursorShown)return; int b=aim(mx,my),s=hitSprite(mx,my); send(m,{b,s}); }
void Engine::setPalette(const u8*rgb,int f,int n,int b){ if(b==-1)b=bright; bright=std::clamp(b,0,100); if(rgb)for(int i=0;i<n&&f+i<256;i++)if(f+i>=0)memcpy(pal[f+i],rgb+i*3,3); memset(pal[0],0,3);memset(pal[255],255,3); for(int i=0;i<256;i++)for(int k=0;k<3;k++)eff[i][k]=(u8)(pal[i][k]*bright/100); palRev++; }
// ---------------------------------------------------------------- animations
// A close-up whose opening animation never made it into the game files would wait for its end for ever: give the pointer back instead.
// Others were left out as well, and the story waits for them. A stand-in without pictures says what they would have said:
// 101 the hero is in the animation, 103 the thing is his now, 102 the hero stands there again.
// The scripts leave the number of the thing at 1472 before he reaches for it.
static const u8*standIn(){ static const u16 F[12]={101,0,0,103,0,0,0,102,0,0,0,0};static u8 d[24];for(int i=0;i<12;i++){d[i*2]=(u8)F[i];d[i*2+1]=(u8)(F[i]>>8);}return d; }
// The snow beasts on the pass fight in rounds that begin and end alike. One of them, in which they leap and crack their heads together in the air,
// is complete in the files but was left out of the list the game chooses from: now it takes its turn.
// Lines that the game holds but never says. Each takes turns with the line that is heard at the same spot; the usual one always comes first.
// Two of them were recorded and have a scene of their own (other), three were written only: they have a voice recorded for this project.
static const struct{short lib,anim,other,text,with;}kSpare[]={{12,2193,2160,0,0},{12,1612,2219,0,0},{47,1280,0,1183,1184},{54,1709,0,1610,1611},{57,1289,0,1022,1021}};
int Engine::spare(int id){ const int p=pageLib();if(id==muteAnim||p!=mutePage){muteAnim=0;sayInstead={0,0};} if(!gestures)return id;for(auto&q:kSpare)if(q.lib==p&&q.anim==id){if(++spareTurn[p<<16|id]%2)return id;
    if(q.other){if(!res(T_ANIM,q.other))return id;if((int)rd32(&mem[136])==id)*(mem32*)&mem[136]=q.other;return q.other;}
    if(res(T_STR,q.with)){muteAnim=id;mutePage=p;sayInstead={q.text,q.with};}return id;}return id; }
int Engine::startAnim(int id,int x,int y,int z,u32 o){ if(!id)return 1; if(!o)id=spare(id); if(gestures&&!o&&(id==2256||id==2068||id==2695||id==2167||id==2609||id==2101||id==3040||id==2168)&&pageLib()==29){static u32 turn=1;if(res(T_ANIM,2061)&&++turn%3==0)id=2061;} u32 k=((id^o)&0xffff)^o; stopAnim(k); std::shared_ptr<Lib> l; Blob b=res(T_ANIM,id,&l); if(!b||b.n<12){if(!unknown[-id]++)L("missing animation %d",id);s32 thing=0;memcpy(&thing,&mem[1472],4);if(pageLib()<100)gap=id;if(!o&&pageLib()<100&&(thing>0||id==1537)){const u8*d=standIn();Anim a;a.id=k;a.alias=0;a.x=x;a.y=y;a.z=z;a.total=a.rem=12;a.tr.push_back({1,0,0,0,0,0,0});a.base=a.p=d;a.end=d+24;anims.push_back(std::move(a));send(1,{(s32)k,0});return 1;}if(pageLib()>=100){lost=id;if(!cursorShown)send(35008,{});}return 0;}
  bool wide=false;if(l&&!l->path.empty()){int sl,sr;besides(sl,sr);if(sl||sr)if(Blob w=beyond(*l,id,b)){b=w;wide=true;}}
  Anim a;a.wide=wide;a.lib=l;a.id=k;a.alias=o;a.x=x;a.y=y;a.z=z; u32 n=rd32(b.p); a.total=a.rem=(int)rd32(b.p+4)+1; if(n>64||12+n*6>b.n)return 0;
  for(u32 i=0;i<n;i++){const u8*q=b.p+12+i*6;a.tr.push_back({rd16(q),rd16(q+2),rd16(q+4),0,0,0,0});if(wide&&a.tr.back().type==5){a.tr.back().type=4;a.tr.back().end=0xffff|(u32)rd16(q+4)<<16;}} /* drawings with a size of their own */ if(getenv("ANIMLOG")){int w=0,sp=0,sb=0;for(auto&t:a.tr){w+=t.type==2;sp+=t.type==4;sb+=t.type==3;}printf("ANIM lib %d id %d page %d ticks %d sound %d sprites %d sub %d parent %d at %u\n",l?l->id:0,id,pageLib(),a.total,w,sp,sb,(int)(o&0xffff),now);} a.p=b.p+12+n*6;a.base=b.p;a.end=b.p+b.n; anims.push_back(std::move(a)); send(1,{(s32)k,o!=0}); return 1; }
// A scene in which he goes through a door or over a wall takes the door itself with it and hands it back in its last pictures. When it is cut short
// (a double click, another order), all that it would have left in the place is put there at once: without sound, and without him.
bool Engine::crossing(int id)const{ id&=0xffff;if(!id||id<9)return false;for(auto&l:wk.links)if(l.v[12]==id||l.v[13]==id)return true;return false; }
void Engine::settle(Anim&a){ while(a.rem>1){a.rem--;std::set<int> old,nw;for(auto&t:a.tr){if(t.delay){t.delay--;continue;}if(a.p+2>a.end)continue;const u16 v=rd16(a.p);a.p+=2;if(v==0xffff){if(a.p+2>a.end)continue;t.delay=(s16)(rd16(a.p)-1);a.p+=2;continue;}
      if(t.type==4){if(!v){if(t.cur)old.insert(t.cur);}else{if(a.p+4>a.end)continue;t.ox=rs16(a.p);t.oy=rs16(a.p+2);a.p+=4;if(t.cur&&t.cur!=v)old.insert(t.cur);nw.insert(v);u32 o=a.id;if((int)(t.end&0xffff)==a.rem)o&=0xffff0000u;const int own=(int)(t.end>>16);if(own)showSprite(v,o,t.z+a.z,0,0,t.ox+a.x,t.oy+a.y,(float)own);else showSprite(v,o,t.z+a.z,a.cx-t.ox,a.cy-t.oy,t.ox+a.x,t.oy+a.y,a.scale);}t.cur=v;}}
    for(int v:old)if(!nw.count(v))hideSprite(v,a.id);}
  for(auto&t:a.tr)if(t.type==4)t.cur=0;for(auto i=sprites.begin();i!=sprites.end();)if(i->owner==a.id)i=sprites.erase(i);else ++i; }
bool Engine::stopAnim(u32 id){ bool r=false; for(auto&a:anims)if(!id||((id>>16)==(a.id>>16)&&(!(id&0xffff)||(id&0xffff)==(a.id&0xffff)||(id&0xffff)==(a.alias&0xffff)))){if(a.rem>1&&!leaving&&!noSettle&&!a.alias&&crossing((int)a.id))settle(a);a.rem=0;r=true;for(auto&t:a.tr)if(t.type==2&&t.cur&&host.stopSound){host.stopSound(t.cur,0);}} return r; }
void Engine::dropAnim(Anim&a,bool hide){ for(auto&t:a.tr)if(t.type==2&&t.cur){if(host.stopSound)host.stopSound(t.cur,0);}else if(t.type==4&&hide&&t.cur)hideSprite(t.cur,a.id); }
// How many ticks ago the sound that is now on a track began: the animation is read again from its start, without doing anything. -1: not found.
int Engine::waveAge(const Anim&a,size_t n)const{ const u8*p=a.p?a.base+12+a.tr.size()*6:nullptr;if(!p||n>=a.tr.size())return -1;std::vector<int> dl(a.tr.size(),0);int t=0,from=-1,cur=0,T=a.total-a.rem;for(;t<T&&t<200000;t++)for(size_t i=0;i<a.tr.size();i++){if(dl[i]){dl[i]--;continue;}if(p+2>a.end)return from<0||!cur?-1:T-from;u16 v=rd16(p);p+=2;if(v==0xffff){if(p+2>a.end)continue;dl[i]=(s16)(rd16(p)-1);p+=2;continue;}if(a.tr[i].type==4&&v)p+=4;if(i==n){cur=v;if(v)from=t;}}return from<0||!cur?-1:T-from; }
// Things that are drawn and scripted in the files, but that the finished game never puts on the stage: the pile of garbage in the
// first cell, which Thrall can search (five scenes and two buttons, all switched off), and the flies about the orc who drinks.
void Engine::lostThings(){ const int p=pageLib();Sprite*q=nullptr;for(auto&s:sprites)if(s.id==3890&&(s.owner>>16)==0)q=&s;const bool cell=gestures&&p==1&&bg&&bg->w>=1280;
  if(cell!=pileOn||(cell&&!q)){for(auto&b:buttons)if(b.lib==1&&(b.id==3843||b.id==3847))b.on=cell;}pileOn=cell;if(cell&&!q)showSprite(3890,0,655,0,0,0,257,100);else if(!cell&&q&&!(q->owner&0xffff))hideSprite(3890,0);
  if(gestures&&p==18){if(!flyAt||now+60000<flyAt)flyAt=now+9000;if(now>=flyAt){flyAt=now+17000+(now*7919u>>3)%21000;bool on=false;for(auto&a:anims)if(a.rem&&((a.id&0xffff)==2874||(a.id&0xffff)==1796))on=true;if(!on)send(35032,{2874,0,0,0});}}else flyAt=0; }
// Some scenes run by the clock and show Thrall at a certain moment in a place to which he is still on his way (the ogre's cave: the spell goes off while he walks to the fire).
// When does he appear in one of the running scenes? In ticks from now, or -1. In the first pictures of a scene, or of one that it starts.
int Engine::heroDue(int far){ if(!host.isHero)return -1;auto first=[&](int id){auto i=dueSeen.find(pageLib()<<16|id);if(i!=dueSeen.end())return i->second;int r=-1;Blob b=res(T_ANIM,id);if(b&&b.n>=12){const u32 n=rd32(b.p);if(n<=64&&12+n*6<=b.n){std::vector<int> dl(n,0);const u8*p=b.p+12+n*6,*e=b.p+b.n;for(int t=0,T=(int)rd32(b.p+4);t<=T&&t<4&&r<0&&p+2<=e;t++)for(u32 k=0;k<n&&p+2<=e;k++){if(dl[k]){dl[k]--;continue;}const u16 v=rd16(p);p+=2;if(v==0xffff){if(p+2<=e)dl[k]=(s16)(rd16(p)-1);p+=2;}else if(rd16(b.p+12+k*6)==4&&v){p+=4;if(auto d=bitmap(v))if(host.isHero(*d)){r=t;break;}}}}}return dueSeen[pageLib()<<16|id]=r;};
  int best=-1;for(auto&a:anims){if(a.rem<2||a.paused||(int)a.id==wk.cur)continue;std::vector<int> dl;bool sub=false;for(auto&t:a.tr){dl.push_back(t.delay);sub|=t.type==3;}if(!sub)continue;const u8*p=a.p;for(int k=0;k<a.rem-1&&k<far&&p<a.end;k++)for(size_t i=0;i<a.tr.size();i++){if(dl[i]){dl[i]--;continue;}if(p+2>a.end)break;const u16 v=rd16(p);p+=2;if(v==0xffff){if(p+2<=a.end)dl[i]=(s16)(rd16(p)-1);p+=2;continue;}if(a.tr[i].type==4&&v)p+=4;else if(a.tr[i].type==3&&v){const int f=first(v);if(f>=0&&(best<0||k+f<best))best=k+f;}}}
  return best; }
void Engine::tick(){ onlyHero=false;
  if(wk.moving&&!wk.wait&&!wk.paused&&!cursorShown&&wk.cur&&!wk.path.empty()&&!wk.leave&&!wk.gone&&wk.path.front().code!=-999){const int left=(int)wk.path.size()+2,due=heroDue(left);if(due>=0&&left>due){onlyHero=true;if(host.log&&getenv("HURRY"))L("he hurries: %d steps left, wanted in %d ticks",left,due);tickOnce();onlyHero=false;}}
  tickOnce(); }
void Engine::tickOnce(){
  wkTick(); if(!onlyHero){bool h=false;dispatchEvent(9,nullptr,0,h);}
  for(auto i=anims.begin();i!=anims.end();){
    if(onlyHero&&(int)i->id!=wk.cur){++i;continue;}
    if(i->rem==0){Anim a=std::move(*i);i=anims.erase(i);dropAnim(a,true);continue;} if(i->paused){++i;continue;}
    if(i->rem==1){ Anim a=std::move(*i); auto pv=i==anims.begin()?anims.end():std::prev(i); i=anims.erase(i); bool tail=i==anims.end(); dropAnim(a,false); s32 v[2]={(s32)a.id,a.alias!=0}; bool h=false; if(wk.wait&&wk.wait==(int)a.id){wk.wait=0;wkTick();} dispatchEvent(2,v,2,h); if(tail)i=pv==anims.end()?anims.begin():std::next(pv); continue; }
    const u8*p=i->p; for(auto&t:i->tr){ if(t.delay)continue; if(p+2>i->end)break; u16 v=rd16(p);p+=2; if(v==0xffff){p+=2;continue;} if(t.type==1){send(v,{(s32)i->id,i->total-i->rem+1});} else if(t.type==3)startAnim(v,i->x,i->y,i->z,i->id); else if(t.type==4&&v)p+=4; }
    if((i->id&0xffff)==2160&&i->lib&&i->lib->id==12&&i->total-i->rem==1)send(112,{(s32)i->id,2}); /* this scene was left without the signal that shows its words */
    ++i; }
  for(auto i=anims.begin();i!=anims.end();){ if(onlyHero&&(int)i->id!=wk.cur){++i;continue;} if(i->rem==0){Anim a=std::move(*i);i=anims.erase(i);dropAnim(a,true);continue;} if(i->paused){++i;continue;} Anim&a=*i; a.rem--; std::set<int> old,nw; const int tk=a.total-1-a.rem;
    for(auto&t:a.tr){ if(t.delay){t.delay--;continue;} if(a.p+2>a.end)continue; u16 v=rd16(a.p);a.p+=2; if(v==0xffff){ if(a.p+2>a.end)continue; t.delay=(s16)(rd16(a.p)-1);a.p+=2;continue; }
      if(t.type==2){ if(v&&muteAnim&&(int)(a.id&0xffff)==muteAnim){if(host.spareLine)host.spareLine(mutePage);}else if(v&&host.playSound){soundX=-1;for(auto&s:sprites)if(s.owner==a.id&&s.w>4&&s.w<400){soundX=s.x+s.w/2-scrollX;break;}host.playSound(res(T_WAVE,v),v,t.z);} }
      else if(t.type==4){ if(!v){if(t.cur)old.insert(t.cur);} else { if(a.p+4>a.end)continue; t.ox=rs16(a.p);t.oy=rs16(a.p+2);a.p+=4; if(t.cur&&t.cur!=v)old.insert(t.cur); nw.insert(v); u32 o=a.id; if((int)(t.end&0xffff)==a.rem)o&=0xffff0000u; const int own=(int)(t.end>>16);if(!(own?showSprite(v,o,t.z+a.z,0,0,t.ox+a.x,t.oy+a.y,(float)own):showSprite(v,o,t.z+a.z,a.cx-t.ox,a.cy-t.oy,t.ox+a.x,t.oy+a.y,a.scale)))for(auto&q:a.tr)if(q.type==4&&q.cur==v)q.cur=1; } }
      t.cur=v; }
    for(int v:old)if(!nw.count(v))hideSprite(v,a.id);
    if(host.animTick&&a.lib){soundX=-1;for(auto&s:sprites)if(s.owner==a.id&&s.w>4&&s.w<400){soundX=s.x+s.w/2-scrollX;break;}host.animTick(a.lib->id,(int)(a.id&0xffff),tk);} ++i; }
  if(onlyHero)return;
  lostThings();
  hoverAt(mx,my); }
void Engine::frame(u32 ms){ if(wk.leave){for(auto&t:timers)t.start+=ms-now;now=ms;return;} now=ms; for(int i=0;i<16;i++){Timer&t=timers[i]; if(!t.count||now<t.start+t.interval)continue; if(t.count!=-1)t.count--; t.start=now; if(t.script){s32 v=i;callScript(t.script,&v,1);} else send(17,{i});} }
// ---------------------------------------------------------------- text
Font*Engine::font(int id){ auto i=fonts.find(id); if(i!=fonts.end())return &i->second; Blob b=res(T_UFI1,id); if(!b||b.n<14||memcmp(b.p,"AMIF1.0",7))return nullptr; Font f; int n=rd16(b.p+8); f.height=b.p[10]; const u8*p=b.p+13,*e=b.p+b.n;
  for(int k=0;k<n&&p+12<=e;k++){ FontGlyph g;int c=rd16(p);g.w=p[2];g.h=p[3];g.a=(int8_t)p[4];g.b=(int8_t)p[5];g.c=(int8_t)p[6];u32 z=rd32(p+8);p+=12; if(p+z>e)break; g.px.assign((size_t)g.w*g.h,0); if(z>3&&g.w&&g.h)rleDecode(p,z,g.px.data(),g.w,g.h); p+=z; for(int y=0;y<g.h/2;y++)std::swap_ranges(g.px.begin()+y*g.w,g.px.begin()+(y+1)*g.w,g.px.begin()+(g.h-1-y)*g.w); if(c>='A'&&c<='z')for(u8 v:g.px)f.hist[v]++; if(c>='A'&&c<='z'&&!f.color)for(u8 v:g.px)if(v)f.color=v; f.g[c]=std::move(g);} return &(fonts[id]=std::move(f)); }
// The old texts use a few signs of the Windows character set (dots, quotes); the new fonts want UTF-8.
std::string Engine::plain(const std::string&s){ bool ok=true;for(size_t i=0;i<s.size();){u8 c=s[i];int n=c<128?1:c>=0xC2&&c<0xE0?2:c>=0xE0&&c<0xF0?3:c>=0xF0&&c<0xF5?4:0;if(!n||i+n>s.size()){ok=false;break;}for(int k=1;k<n;k++)if(((u8)s[i+k]&0xC0)!=0x80)ok=false;if(!ok)break;i+=n;}
  std::string r;if(ok){for(size_t i=0;i<s.size();i++){if((u8)s[i]==0xE2&&i+2<s.size()&&(u8)s[i+1]==0x80){u8 q=s[i+2];const char*t=q==0x98||q==0x99?"'":q==0x9C||q==0x9D?"\"":q==0x93||q==0x94?"-":q==0xA6?"...":nullptr;if(t){r+=t;i+=2;continue;}}r+=s[i];}return r;}
  for(char ch:s){u8 c=ch;if(c<128)r+=ch;else if(c==0x85)r+="...";else if(c==0x91||c==0x92||c==0xB4)r+='\'';else if(c==0x93||c==0x94)r+='"';else if(c==0x96||c==0x97)r+='-';else if(c>=0xA0){r+=(char)(0xC0|c>>6);r+=(char)(0x80|(c&63));}}return r; }
int Engine::drawText(int spr,int sid,int l,int t,int r,int b){ Font*f=font(textFont); std::string s=text(sid); if(!f)return 0; bool full=!l&&!r&&!t&&!b; Sprite*S=nullptr; for(auto&q:sprites)if(q.id==spr&&spr&&(q.owner>>16)==0)S=&q;
  if(S&&full){r=S->w;b=S->h;} if(b==0)b=0x8000; int W=r-l,y=0; struct Ln{std::string s;int w;}; std::vector<Ln> v; auto adv=[&](u8 c){auto i=f->g.find(c);return i==f->g.end()?0:i->second.w+i->second.a+i->second.b;}; std::string cur; int cw=0; size_t sp=std::string::npos;int spw=0;
  for(size_t i=0;i<=s.size();i++){ if(i==s.size()||s[i]=='\r'){ if(!cur.empty()||i<s.size())v.push_back({cur,cw});cur.clear();cw=0;sp=std::string::npos;continue; } u8 c=s[i]; if(c=='\n')continue; if(c=='\\'){size_t e=s.find('\\',i+1); if(e!=std::string::npos){i=e-1;if(s[e]=='\\'&&e+1<s.size()&&!strchr("fFdDhH",s[e+1]))i=e;continue;}} if(c==' '){sp=cur.size();spw=cw;} cur+=(char)c;cw+=adv(c);
    if(cw>W&&c!=' '&&textWrap&&sp!=std::string::npos){v.push_back({cur.substr(0,sp),spw});cur=cur.substr(sp+1);cw=0;for(u8 q:cur)cw+=adv(q);sp=std::string::npos;} }
  y=(int)v.size()*f->height+8; if(!spr)return y-8; if(!S){ Sprite q;q.id=spr;q.z=0;q.x=l;q.y=t;q.w=W;q.h=y;q.bmp=std::make_shared<Bitmap>();q.bmp->w=W;q.bmp->h=y;q.bmp->px.assign((size_t)W*y,0);q.textOnly=true;insertSprite(q); for(auto&k:sprites)if(k.id==spr)S=&k; r-=l;l=0;b-=t;t=0;y=S->h; }
  auto bm=std::make_shared<Bitmap>(*S->bmp);S->bmp=bm;S->textFont=textFont; int ty=t; auto&tl=spriteText[spr];
  for(auto&q:v){ int x=l+(textAlign==0?0:textAlign==2?W-q.w:(W-q.w)/2); for(size_t k=tl.size();k--;)if(tl[k].x==x&&tl[k].y==ty)tl.erase(tl.begin()+k); /* drawn again in the same place */ tl.push_back({plain(q.s),textFont,x,ty,q.w,f->height,textAlign}); for(u8 c:q.s){auto i=f->g.find(c); if(i==f->g.end())continue; auto&g=i->second; int gx=x+g.a,gy=ty+f->height-g.h+g.c; for(int yy=0;yy<g.h;yy++)for(int xx=0;xx<g.w;xx++){u8 p=g.px[yy*g.w+xx];int X=gx+xx,Y=gy+yy;if(p&&X>=0&&Y>=0&&X<bm->w&&Y<bm->h)bm->px[(size_t)Y*bm->w+X]=p;} x+=g.w+g.a+g.b;} ty+=f->height; }
  return ty-t; }
// ---------------------------------------------------------------- native messages
s32 Engine::native(int id,s32*a,int n,bool&h){
  s32 z[24]={}; if(n<20){if(n>0)memcpy(z,a,n*4);a=z;} h=true; auto put=[&](s32 p,s32 v){if(mem32*q=ptr(p))memcpy(q,&v,4);};
  auto fname=[&](int s){std::string t=text(s);size_t k=t.find_last_of("\\/:");if(k!=std::string::npos)t=t.substr(k+1);for(auto&c:t)if(!isalnum((u8)c)&&c!='.'&&c!='_'&&c!='-')c='_';return saveDir+"/script_"+low(t);};
  if(id>=36001&&id<=36018){ switch(id){ case 36003:walkMap(a[0]);return 0; case 36004:walkMsg(id,a);return 0; case 36005:wk.stepA=a[0];wk.stepB=a[1];wk.stepC=a[2];return 0; case 36007:wkDone();return 0; case 36008:return wkS(a[0]); case 36009:return wkZ(a[0]);
      case 36010:wk.x=a[0];wk.y=a[1];wk.zone=wkZone(a[0],a[1]);return 0; case 36011:wk.dir=a[0];return 0; case 36012:return wkGo(wk.x,wk.y,a[0],a[1],a[2],a[3]); case 36001:return wkGo(a[0],a[1],a[2],a[3],a[4],a[5]); case 36014:put(a[0],wk.x);put(a[1],wk.y);put(a[2],wk.dir);return wk.moving; case 36015:return wkZone(a[0],a[1]); case 36016:wk.paused=a[0]!=0;return 0; case 36017:wkSkip();return 0; } return 0; }
  switch(id){
   case 35002:return stopAnim(a[0]);
   case 35004:case 35019: if(a[0]>=0&&a[0]<16)timers[a[0]]={now,a[1]*10,id==35019?1:-1,a[2]&0xffff,0};return 0; case 35005:if(a[0]>=0&&a[0]<16)timers[a[0]].count=timers[a[0]].script=0;return 0;
   case 35006:{int o=cursor;cursor=a[0]&0xffff;curHX=a[1];curHY=a[2];return o;} case 35007:return cursor;
   case 35008:if(wk.gone)wkDone();cursorShown=true;mouseActive=true;hover=0;hoverAt(mx,my);return 0; case 35009:cursorShown=false;mouseActive=false;if(hover){int o=hover;hover=0;send(15,{o});}return 0;
   case 35011:case 35012:for(auto&b:buttons)if(b.id==a[0])b.on=id==35011;hoverAt(mx,my);return 0;
   case 35013:libQueue.push_back(a[0]&0xffff);libQueue.push_back((a[1]&0xffff)|0x10000);if(!depth)pumpQueue();return a[1];
   case 35014:if((u32)a[1]<5)return loadLib(a[0]&0xffff);libQueue.push_back((a[0]&0xffff)|0x10000);if(!depth)pumpQueue();return a[0]; case 35015:libQueue.push_back(a[0]&0xffff);if(!depth)pumpQueue();return 0;
   case 35016:{ if(!(a[0]&0xffff)){setPalette(nullptr,0,0,a[1]);return 1;} Blob b=res(T_CTBL,a[0]);if(!b)return 0;setPalette(b.p+2,0,std::min<int>(rd16(b.p),(b.n-2)/3),a[1]);return 1;}
   case 35020:put(a[0],mx);put(a[1],my);return 0;
   case 35021:{auto b=bitmap(a[0]);bgId=a[0];scrollX=scrollY=0;bg=b?std::make_shared<Bitmap>(*b):nullptr;bgLib=pageLib();bgRev++;return 1;} case 35022:return 0;
   case 35023:sprites.clear();spriteText.clear();return 0; case 35024:showSprite(a[0],a[1],a[4],0,0,a[2],a[3],100);return 0; case 35025:hideSprite(a[0],a[1]);return 0;
   case 35026:quitting=true;if(host.quit)host.quit();return 0;
   case 35027:case 35028:{ mem32*p=ptr(a[1],std::max(a[3],0)); if(!p||a[3]<=0)return 0; std::string f=fname(a[0]); if(id==35028){FILE*q=fopen(f.c_str(),"rb");if(!q)return 0;fseek(q,a[2],SEEK_SET);bool ok=fread(p,1,a[3],q)==(size_t)a[3];fclose(q);return ok;} FILE*q=fopen(f.c_str(),"r+b");if(!q)q=fopen(f.c_str(),"w+b");if(!q)return 0;fseek(q,a[2],SEEK_SET);bool ok=fwrite(p,1,a[3],q)==(size_t)a[3];fclose(q);return ok; }
   case 35029:{BitmapP b;for(auto&s:sprites)if(s.id==a[0]&&!(s.owner>>16)){b=s.bmp;break;} if(!b)b=bitmap(a[0]);put(a[1],b?b->w:0);put(a[2],b?b->h:0);return b!=nullptr;}
   case 35031:return showSprite(a[0],a[1],a[2],a[3],a[4],a[5],a[6],*(float*)&a[7]);
   case 35032:return startAnim(a[0]&0xffff,a[1],a[2],a[3],a[0]&0xffff0000);
   case 35033:{mem32*p=ptr(a[0]);Blob b;int s=a[1]; if(muteAnim&&s==sayInstead.first)s=sayInstead.second; b=res(T_STR,s);if(!b||!p)return 0;int k=std::min<int>(rd16(b.p),b.n-2);if(!strCow(p))return 0;auto&q=str[*p]->s;q.assign(k,0);for(int i=0;i<k;i++)q[i]=b.p[2+i];return k;}
   case 35035:return 0;
   case 35036:return 0;
   case 35037:textAlign=a[0];textWrap=a[1]==0;return 1; case 37501:textFont=a[0];return font(a[0])!=nullptr; case 37500:return drawText(a[0],a[1],a[2],a[3],a[4],a[5]);
   case 35043:{int c=0;for(auto&q:anims)if(!a[0]||q.id==(u32)a[0]||(q.alias&0xffff)==(u32)(a[0]&0xffff)){q.paused=a[1]!=0;c++;}return c;}
   case 35044:{int dx=a[0]-scrollX,dy=a[1]-scrollY;scrollX=a[0];scrollY=a[1];hoverAt(mx+dx,my+dy);return 1;}
   case 35045:return 1; case 35046:{ if(!a[1]){tables.erase(a[0]);return 1;} Blob b=res(T_STBL,a[1]);if(b&&b.n>12&&!memcmp(b.p,"TBL1",4))tables[a[0]].assign(b.p,b.p+b.n);return 1;}
   case 35047:for(auto&q:anims)if(q.rem&&(u32)(a[0]>>16)==(q.id>>16)&&(!(a[0]&0xffff)||(a[0]&0xffff)==(int)(q.id&0xffff))){q.x+=a[1];q.y+=a[2];q.z+=a[3];for(auto&t:q.tr)if(t.type==4&&t.cur)moveSprite(t.cur,q.id,a[1],a[2],a[3],0,true);}return 1;
   case 35048:{int c=0;for(auto&q:anims)if(q.rem&&(u32)(a[0]>>16)==(q.id>>16)&&(!(a[0]&0xffff)||(a[0]&0xffff)==(int)(q.id&0xffff))){c=1;if((int)q.scale==a[1])continue;q.cx=a[2];q.cy=a[3];q.scale=(float)a[1];for(auto&t:q.tr)if(t.type==4&&t.cur)showSprite(t.cur,q.id,t.z+q.z,q.cx-t.ox,q.cy-t.oy,t.ox+q.x,t.oy+q.y,(float)a[1]);}return c;}
   case 35049:{ if(!a[0]||a[2]<1||a[3]<1||a[2]>4096||a[3]>4096)return 0;Sprite s;s.id=a[0];s.w=a[2];s.h=a[3];s.bmp=std::make_shared<Bitmap>();s.bmp->w=a[2];s.bmp->h=a[3];s.bmp->type=a[1];s.bmp->px.assign((size_t)a[2]*a[3],(u8)a[4]);insertSprite(s);return 1;}
   case 35050:moveSprite(a[0],0,a[1],a[2],a[3],(float)a[4],false);return 1; case 35055:moveSprite(a[0],a[1],a[2],a[3],a[4],(float)a[5],true);return 1;
   case 35051:return 0; case 35052:{Timer&t=timers[a[0]&15];if(a[1]==0){if(!t.count){t.count=t.paused;t.start+=now;t.paused=0;}}else if(t.count){t.paused=t.count;t.start-=now;t.count=0;}return 0;} case 35053:return 1;
   case 35054:if(host.soundVolume)host.soundVolume(a[0],a[1]);return 1;
   case 35056:{if(!a[0]){setPalette(nullptr,0,0,a[3]);return 1;}mem32*p=ptr(a[0],std::max(a[2],1)*3);if(p)setPalette((u8*)p,a[1],a[2],a[3]);return 1;}
   case 35057:{int k=std::clamp(a[2],0,256-std::clamp(a[1],0,256));if(u8*p=(u8*)ptr(a[0],k*3+1))for(int i=0;i<k;i++)memcpy(p+i*3,pal[a[1]+i],3);return 1;}
   case 35058:{Blob b=res(T_CTBL,a[0]);if(!b)return 0;int c=rd16(b.p),f=std::clamp(a[2],0,std::max(0,c-1)),k=std::min(a[3],c-f);if(u8*p=(u8*)ptr(a[1],std::max(1,k*3)))if(k>0&&2u+(f+k)*3<=b.n)memcpy(p,b.p+2+f*3,k*3);return 1;}
   case 35060:{auto&m=ini["smacks"];auto i=m.find(std::to_string(a[0]));std::string f=i==m.end()?"":findNoCase(root,i->second);if(f.empty())L("missing video %d",a[0]);bool ok=!f.empty()&&host.videoStart&&host.videoStart(a[0],f,a[2],a[3],a[4]);return ok;}
   case 35061:if(host.videoStop)host.videoStop(a[0]);return 1; case 35062:if(host.videoPause)host.videoPause(a[0],a[1]);return 1; case 35063:if(host.videoVolume)host.videoVolume(a[0],0,a[1]);return 1;
   case 35070:for(auto&q:anims)if(q.id==(u32)a[0]&&q.rem){put(a[1],q.x);put(a[2],q.y);put(a[3],q.z);put(a[4],(s32)q.scale);put(a[5],q.cx);put(a[6],q.cy);put(a[7],q.rem);put(a[8],0);return 1;}return 0;
   case 35071:return hitButton(a[0],a[1]);
   case 35072:return 1; case 35073:case 35076:return 1;
   case 35074:{time_t t=time(nullptr);tm*k=localtime(&t);int v[7]={k->tm_hour,k->tm_min,k->tm_sec,k->tm_mday,k->tm_mon+1,k->tm_year+1900,k->tm_wday?k->tm_wday:7};for(int i=0;i<7;i++)put(a[i],v[i]);float f=now*.001f;s32 r;memcpy(&r,&f,4);return r;}
   case 35077:{int c=0;for(auto&q:anims)if(q.rem){if(c>=a[2]&&c-a[2]<a[1])put(a[0]+4*(c-a[2]),q.id);c++;}return c;}
   case 35090:case 35091:return 0; case 35100:return 1;
   case 37001:{Blob b=res(T_DTAB,a[0]);bool ok=b&&b.n>=16;put(a[1],ok?rd32(b.p+8):0);put(a[2],ok?rd32(b.p+12):0);return ok;}
   case 37002:{Blob b=res(T_DTAB,a[0]);if(!b||b.n<16)return 0;u32 c=rd32(b.p+8),r=rd32(b.p+12);if((u32)a[1]>=c||(u32)a[2]>=r)return 0x44454144;u32 o=16+(a[2]*c+a[1])*4;return o+4<=b.n?(s32)rd32(b.p+o):0;}
   case 37999:return 0; case 2:return 0; }
  h=false; return 0; }
