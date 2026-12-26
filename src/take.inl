// Part of App (main.cpp). In the original a thing that is picked up is gone from one drawing to the next, while the hand is still on it. Here it goes with him:
// the same drawing is lifted a little and drawn in behind Thrall, where he puts it away. Only things that come into the bag at that very moment move like this.
struct Taken{Sprite s;double t0=0;int page=0,hx=0,hy=0,hz=0;}; std::vector<Taken> taken; std::vector<Sprite> stood; std::vector<int> bagWas; int stoodPage=-1; std::set<u64> lay; /* what has lain or stood in a place by itself, and where */
static constexpr double TAKE=.34;
std::vector<int> bagNow(){std::vector<int> v;for(int k=1;k<=16;k++)if(int i=gm(1120+4*k);i>0&&i<900)v.push_back(i);std::sort(v.begin(),v.end());return v;}
bool thrall(const Sprite&s){ return s.bmp&&!uiSprite(s)&&!hiddenSprite(s)&&!(s.bmp->type&0x7000)&&(heroPart(s)||((s.owner&0xffff)&&s.h>50&&s.w*s.h>3000&&heroLike(*s.bmp)>.62f)); }
u64 layKey(const Sprite&s)const{return (u64)(e->pageLib()<<16|(s.id&0xffff))<<24|(u64)(s.x&0xfff)<<12|(u64)(s.y&0xfff);}
void beforeTick(){ stood.clear();if(plusOn||!walk60||!vids.empty()||e->pageLib()>=100)return;stoodPage=e->pageLib();bagWas=bagNow();stood=e->sprites.size()<400?std::vector<Sprite>(e->sprites.begin(),e->sprites.end()):std::vector<Sprite>(); for(auto&s:stood)if(s.bmp&&!(s.owner&0xffff)&&s.w<=160&&s.h<=240)lay.insert(layKey(s)); }
void afterTick(){ for(size_t i=taken.size();i--;)if(taken[i].page!=e->pageLib()||T-taken[i].t0>TAKE+.3)taken.erase(taken.begin()+(long)i);if(stood.empty()||stoodPage!=e->pageLib())return;
  const auto now=bagNow();if(now.size()<=bagWas.size())return;const Sprite*H=nullptr;for(auto&s:e->sprites)if(thrall(s)&&(!H||s.w*s.h>H->w*H->h))H=&s;if(!H)return;
  for(auto&s:stood){if(!s.bmp||s.textOnly||s.w<4||s.h<4||s.w>130||s.h>230||uiSprite(s)||hiddenSprite(s)||(s.bmp->type&0x7000)||((s.id&0xffff)>=11001&&(s.id&0xffff)<=11039)||!lay.count(layKey(s))||s.x>H->x+H->w+60||s.x+s.w<H->x-60||thrall(s)||charIds.count(s.id)||orcIn(s))continue;bool on=false;for(auto&q:e->sprites)on|=q.bmp&&(q.id==s.id||q.bmp==s.bmp);if(on)continue;
    taken.push_back({s,T,stoodPage,H->x+H->w/2,H->y+H->h/2,H->z});const Taken&t=taken.back();if(testing&&getenv("TAKELOG"))printf("TAKEN page %d id %d %dx%d at %d,%d z %d own %u, he %d,%d z %d at %.2f\n",t.page,s.id&0xffff,s.w,s.h,s.x,s.y,s.z,s.owner&0xffff,t.hx,t.hy,t.hz,T);} }
// The drawing on its way, to be set among the things of the place. False: it is over.
bool takenAt(const Taken&t,Sprite&o)const{ const double u=(T-t.t0)/TAKE;if(u>=1||t.page!=e->pageLib())return false;const float v=(float)std::clamp(u,0.,1.),q=v*v*(3-2*v),k=1-.45f*q,cx=t.s.x+t.s.w*.5f,cy=t.s.y+t.s.h*.5f;o=t.s;o.owner=65534;o.w=std::max(2,(int)lroundf(t.s.w*k));o.h=std::max(2,(int)lroundf(t.s.h*k));
  o.x=(int)lroundf(cx+(t.hx-cx)*q-o.w*.5f);o.y=(int)lroundf(cy+(t.hy-cy)*q-9*sinf(3.1416f*v)-o.h*.5f);o.z=(u16)std::max<int>(t.s.z,t.hz+1);return true; }
