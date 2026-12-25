// The hero in motion: when he climbs, jumps, falls or lies down, the game hides the standing figure and plays a drawing of its own (included in struct App).
// He is known by his colours: his skin, vest and trousers have places of their own in every palette.
std::vector<float> hInk; bool hInkFull=false;
float heroLike(Bitmap&b){ if(b.type&0x7000)return 0;if(hInk.empty()){hInk.assign(256,0);double n=0;for(int id=11001;id<=11038;id++)if(id!=11009)if(auto h=e->bitmap(id))if(!(h->type&0x7000))for(u8 v:h->px)if(v&&v!=255){hInk[v]++;n++;}if(n<1){hInk.clear();return 0;}for(auto&v:hInk)v=(float)(v/n);if(getenv("SHLOG")){printf("ink:");for(int i=0;i<256;i++)if(hInk[i]>.002f)printf(" %d:%.3f",i,hInk[i]);printf("\n");}}
  size_t n=0,m=0;for(u8 v:b.px)if(v&&v!=255){n++;m+=hInk[v]>.004f;}return n<40?0:(float)m/n; }
// The lowest row in which a drawing has something, as a part of its height.
static float lowest(Bitmap&b){ if(b.low<0){b.low=b.h;for(int y=b.h-1;y>=0;y--){int n=0;for(int x=0;x<b.w;x++){u8 v=b.px[(size_t)y*b.w+x];n+=v&&v!=255;}if(n>1){b.low=y+1;break;}}}return b.h?(float)b.low/b.h:1; }
bool heroStands(){ if(e->wk.gw>0&&playing())for(auto&s:e->sprites){int id=s.id,ow=(int)(s.owner&0xffff);if(!s.bmp||!((id>=11001&&id<=11038&&id!=11009)||(ow>=33000&&ow<=33700)))continue;if(s.x-24<=e->wk.x&&s.x+s.w+24>=e->wk.x&&abs(s.y+s.h-e->wk.y)<40)return true;}return false; }
// Everybody who moves in a drawing of his own. The game drew a flat patch under most of them: it tells where the ground is, also while somebody is in the air.
// They get the same shadow as those who stand, and the patch goes. Places are those of the world.
struct Moved{float x,g,hw,h,touch,air;}; std::vector<Moved> poseV; std::set<std::pair<int,u32>> poseHide;
void moving(){ poseV.clear();poseHide.clear();if(plusOn||!e->bg||e->pageLib()>=100||e->wk.gw<=0||!playing()||!vids.empty()||getenv("NOPOSE"))return;const bool stands=heroStands();const Sprite*H=nullptr;std::vector<const Sprite*> F;
  for(auto&s:e->sprites){if(!s.bmp||s.w*s.h<1200||uiSprite(s)||(s.bmp->type&0x7000)||s.id==10904||s.id==10858)continue;const int ow=(int)(s.owner&0xffff);if((ow>=33000&&ow<=33700)||(s.id>=11001&&s.id<=11039))continue;
    if(!stands&&ow&&heroLike(*s.bmp)>.62f){if(!H||s.w*s.h>H->w*H->h)H=&s;}else if(ow&&s.h>90*e->interpScale(std::min(s.y+s.h,470))*.01f&&s.w<s.h*1.4f&&figure(s))F.push_back(&s);}
  if(H)F.insert(F.begin(),H);const bool map=fr.floorKey&&fr.floorW==world().w&&fr.floorH==e->bg->h;
  for(auto*s:F){const bool me=s==H;const float top=(float)s->y,B=s->y+s->h*lowest(*s->bmp),cx=s->x+s->w*.5f;const float size=235*e->interpScale((int)std::clamp(B,0.f,(float)e->bg->h-1))*.01f;const Sprite*sh=nullptr;float best=1e9f;
    for(auto&q:e->sprites)if(q.bmp&&(q.bmp->type&0x7000)==0x2000&&q.owner==s->owner&&!poseHide.count({q.id,q.owner})&&q.x<s->x+s->w+16&&q.x+q.w>s->x-16){float sy=q.y+q.h*.5f,d=fabsf(sy-B)+fabsf(q.x+q.w*.5f-cx)*.25f;if(sy>top+s->h*.5f&&d<best){best=d;sh=&q;}}
    const bool wide=sh&&(sh->w>s->w*2.4f+40||sh->h>90);if(!me&&(!sh||wide||sh->y+sh->h*.5f-B>size*.25f))continue;float g=B,air=0,touch=s->w*.42f;
    if(sh&&!wide){air=sh->y+sh->h*.5f-B;if(air<size*.07f)air=0;else g=B+air;touch=std::min(s->w*.5f,sh->w*.42f);}
    else if(!sh){bool on=B>e->wk.y-size*.12f;if(!on&&map){int X=std::clamp((int)cx+fr.floorX,0,fr.floorW-1),Y=std::clamp((int)B-2,0,fr.floorH-1);on=fr.floor[((size_t)Y*fr.floorW+X)*2]>.5f;}if(!on)continue;} /* he hangs or climbs: there is no ground that we know of */
    if(sh&&!wide)for(auto&q:e->sprites)if(q.bmp&&(q.bmp->type&0x7000)==0x2000&&q.owner==s->owner&&q.w<s->w*2.4f+40&&q.h<=90&&q.x+q.w*.5f>s->x-12&&q.x+q.w*.5f<s->x+s->w+12&&fabsf(q.y+q.h*.5f-g)<size*.16f)poseHide.insert({q.id,q.owner});
    if(wide)continue;poseV.push_back({cx,g,std::max(s->w*.5f,size*.16f),g-top,std::max(touch,size*.08f),air});if(poseV.size()>=5)break;} }
