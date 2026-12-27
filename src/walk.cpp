// Free walking: zone grid, A* routing, turn/step sequencing with perspective scale.
#include "engine.h"
#include "scenes.h"
#include "beyond.h"
#include <cmath>
#include <algorithm>
#include <queue>
static const int kCodes[68]={2,4,6,8,9,-9,11,-11,13,-13,15,-15,10,-10,12,-12,14,-14,16,-16,146,-146,152,-152,162,-162,178,-178,180,-180,196,-196,212,-212,214,-214,230,-230,246,-246,248,-248,264,-264,41,43,42,75,77,76,109,111,110,137,143,2064,36,38,40,66,70,72,98,100,104,130,132,134};
static int slot(int c){for(int i=0;i<68;i++)if(kCodes[i]==c)return i;return -1;}
static int hi8(int d){while(d<9)d+=8;while(d>16)d-=8;return d;}     // walking directions 9..16
static int lo8(int d){while(d<1)d+=8;while(d>8)d-=8;return d;}      // standing directions 1..8
static int interp(const std::vector<int>&y,const std::vector<int>&v,int q){ int n=(int)y.size(); if(q>=y[0])return v[0]; if(q<=y[n-1])return v[n-1]; for(int i=1;i<n;i++)if(y[i]<=q){int a=y[i-1]-q,b=q-y[i];return a+b?(v[i-1]*b+v[i]*a)/(a+b):v[i];} return v[n-1]; }
int Engine::wkZ(int y){return interp(wk.ly,wk.lz,y);} int Engine::wkS(int y){return interp(wk.ly,wk.ls,y);}
int Engine::wkCell(int cx,int cy){ if(cx<0||cy<0||cx>=wk.gw)return 0; int y=wk.ly[0]-wk.cell*cy; if(y<0)return 0; if(y<=wk.ly.back()||cy>=wk.gh)return 0xff; int c=wk.grid.empty()?1:wk.grid[(size_t)cy*wk.gw+cx]; return c?c:0xff; }
int Engine::wkOpen(int cx,int cy){ if(cx<0||cx>=wk.gw||cy<0)return -1; int y=wk.ly[0]-wk.cell*cy; if(wk.ly.back()<y){ if(wk.grid.empty())return 1; return cy<wk.gh&&wk.grid[(size_t)cy*wk.gw+cx]!=0; } return y>=0?0:-1; }
static int fdiv(int a,int b){int q=a/b;return (a%b&&(a<0)!=(b<0))?q-1:q;}
#define CX(x) fdiv((x),wk.cell)
#define CY(y) fdiv(wk.ly[0]-(y),wk.cell)
int Engine::wkZone(int x,int y){ int cx=CX(x),cy=CY(y); if(wk.grid.empty()||cx<0||cy<0||cx>=wk.gw||cy>=wk.gh||wk.ly.back()>=wk.ly[0]-wk.cell*cy)return 0; int c=wk.grid[(size_t)cy*wk.gw+cx]; return c?c:-1; }
void Engine::walkMap(int id){ wk.way=wk.brink=0;wk.leave=wk.gone=false;wk.mapId=id;wk.grid.clear();wk.links.clear();wk.gw=wk.gh=0; Blob b=res(T_WMAP,id); if(!b)return; u32 o=0; auto I=[&]()->int{ if(o+4>b.n)return 0;int v=(int)rd32(b.p+o);o+=4;return v;}; int ver=I();
  if(ver>=10000){int n=I();for(int i=0;i<n&&i<200;i++){WalkLink l;for(int k=0;k<14;k++)l.v[k]=I();wk.links.push_back(l);} o+=4;}
  // header: 3 unused, cell size, level count
  if(ver<10000)o=4; I();I();I(); wk.cell=I();int n=I(); if(wk.cell<1||wk.cell>200||n<1||n>32){L("walk map %d: bad header cell %d levels %d ver %d",id,wk.cell,n,ver);wk.cell=10;return;}
  wk.ly.clear();wk.lz.clear();wk.ls.clear();for(int i=0;i<n;i++){wk.ly.push_back(I());wk.lz.push_back(I());wk.ls.push_back(I());} o+=0x90*4; wk.gw=I();wk.gh=I(); if(wk.gw<1||wk.gh<1||wk.gw>4000||wk.gh>4000){wk.gw=wk.gh=0;return;}
  wk.grid.assign((size_t)wk.gw*wk.gh,0); for(int y=0;y<wk.gh;y++){int x=0;while(x<wk.gw&&o+2<=b.n){u8 v=b.p[o],c=b.p[o+1];o+=2;for(int i=0;i<c&&x<wk.gw;i++)wk.grid[(size_t)y*wk.gw+x++]=v; if(!c&&!v&&o>=b.n)break;}}
  if(ver<10001){u8 m=0;for(u8 v:wk.grid)m|=v;if(!m)m=1;for(u8&v:wk.grid){u8 q=v^m;int k=1;for(;k<9&&!(q&1);k++)q>>=1;v=k==9?0:k;}}
  for(auto&l:wk.links){l.za=wkCell(CX(l.v[0]),CY(l.v[1]));l.zb=wkCell(CX(l.v[2]),CY(l.v[3]));} wk.zone=wkZone(wk.x,wk.y); }
int Engine::walkLib(){std::shared_ptr<Lib> l;for(int c:{13,11,15,9}){int i=slot(c);if(i>=0&&wk.nf[i]&&wk.animId[i]&&res(T_ANIM,wk.animId[i],&l))return l->id;}return 0;} // the file that draws his steps
void Engine::walkMsg(int,s32*a){int i=slot(a[0]);if(i>=0){wk.animId[i]=a[1];wk.hx[i]=a[2];wk.hy[i]=a[3];wk.nf[i]=a[4];}}
void Engine::wkAdd(int x,int y,int code,int fr){int i=slot(code);WalkStep s{};s.x=x;s.y=y;s.ax=x-(i<0?0:wk.hx[i]);s.ay=y-(i<0?0:wk.hy[i]);s.code=code;s.anim=i<0||!wk.nf[i]?0:wk.animId[i];s.frame=fr;s.scale=wkS(y);s.z=wkZ(y);wk.path.push_back(s);}
void Engine::wkTurn1(int x,int y,int f,int t){ if(f==t)return; int sg=f<0?-1:1,c=(sg*f*(t<16?16:256)+t)*sg,i=slot(c),n=i<0?0:wk.nf[i]; if(n<1)wkAdd(x,y,c,1);else for(int k=1;k<=n;k++)wkAdd(x,y,c,k); }
bool Engine::wkTurn(int x,int y,int from,int to){ if(!to||from==to)return false; int sg=1,f=from; if(f<0){f=-f;sg=-1;} if(f>16||to<0||to>16)return false; if(!f)f=wk.dir; if(to==f)return false; wk.dir=to; int nf;
  if(!(f&1)){ nf=f; if(f>8){int k=lo8(f);wkTurn1(x,y,sg*f,k);nf=k;sg=1;} } else { bool up=false;for(int k=1;k<=4;k++)if(to==hi8(f+k)||to==lo8(f+k))up=true; nf=lo8(up?f+1:f-1);wkTurn1(x,y,sg*f,nf);sg=1; }
  f=nf; if(f==to)return true; if((to&1)&&to!=hi8(f+1)&&to!=hi8(f-1)){int m=to==hi8(f+3)?lo8(f+2):lo8(f-2);wkTurn1(x,y,f*sg,m);wkTurn1(x,y,m,to);return true;}
  if(to>8&&!(to&1)){int m=lo8(to);wkTurn1(x,y,f*sg,m);wkTurn1(x,y,m,to);return true;} wkTurn1(x,y,f*sg,to); return true; }
// A straight leg from a to b; dir/phase state is kept in wk.dir / wk.code.
void Engine::wkSeg(int ax,int ay,int bx,int by,int,int){ float dx=(float)(bx-ax),dy=(float)(by-ay); if(!dx&&!dy)return; int d; if(fabsf(dx)<.01f)d=dy>0?13:9; else {float r=fabsf(dy/dx); if(r>=2.4142f)d=dy>0?13:9; else if(r>=.4142f)d=dx>0?(dy>0?12:10):(dy>0?14:16); else d=dx>0?11:15;}
  int&sg=wk.code; int c=wk.dir; if(d!=c&&!(c>=9&&(d==hi8(c+1)||d==hi8(c-1)))){ if(c>=9){ if(!(c&1)){wkTurn1(ax,ay,c*sg,lo8(c));c=lo8(c);} else {int m=d==hi8(c+2)?lo8(c+1):lo8(c-1);wkTurn1(ax,ay,c*sg,m);c=m;} }
      if(!(c&1)&&d!=hi8(c+1)&&d!=hi8(c-1)){ int m=-99; if(d==hi8(c+2)||d==hi8(c+3))m=c+2;else if(d==hi8(c-2)||d==hi8(c-3))m=c-2;else if(d==hi8(c+4))m=c+4; if(m!=-99){wkTurn1(ax,ay,c,lo8(m));c=lo8(m);} } if(!(c&1))wkTurn1(ax,ay,c,d); sg=-1; }
  wk.dir=d; int i=slot(d),nf=i<0?1:std::max(1,wk.nf[i]); float dist=sqrtf(dx*dx+dy*dy),sc=(wkS(ay)+wkS(by))*.005f,st=((d==9||d==13)?wk.stepB:(d==11||d==15)?wk.stepA:wk.stepC)*sc; if(st<1)st=1; if(dist<st)st=dist; int n=std::max(1,(int)floorf(dist/st+.5f))*nf;
  for(int k=1;k<=n;k++){int fr=(k-1)%nf+1;wkAdd(ax+(int)(dx*k/n),ay+(int)(dy*k/n),d*sg,fr);if(fr==nf)sg=-sg;} }
std::vector<std::pair<int,int>> Engine::wkLinks(int za,int zb,int x,int y){ // cheapest chain of links from zone za to zb: (index,reversed)
  struct N{double c;int z,x,y,from,li;bool rv;}; std::vector<N> all; typedef std::pair<double,int> P; std::priority_queue<P,std::vector<P>,std::greater<P>> q; std::set<int> done; all.push_back({0,za,x,y,-1,-1,false}); q.push({0,0});
  while(!q.empty()){int k=q.top().second;q.pop();N a=all[k]; if(a.z==zb){std::vector<std::pair<int,int>> r;while(k>0){r.insert(r.begin(),{all[k].li,all[k].rv});k=all[k].from;}return r;} if(!done.insert(a.z).second)continue;
    for(size_t i=0;i<wk.links.size();i++){auto&l=wk.links[i];for(int rv=0;rv<2;rv++){ int s=rv?l.zb:l.za,t=rv?l.za:l.zb; if(s!=a.z)continue; if(rv?(!l.v[13]&&l.v[12]):(!l.v[12]&&l.v[13]))continue; double c=a.c+hypot(a.x-l.v[rv*2],a.y-l.v[rv*2+1])+hypot(l.v[0]-l.v[2],l.v[1]-l.v[3]); all.push_back({c,t,l.v[2-rv*2],l.v[3-rv*2],k,(int)i,rv!=0});q.push({c,(int)all.size()-1});}} }
  return {}; }
// ---- the ways out of a narrow place: the game lets him stop or vanish where its picture ended, the painted side goes on there
void Engine::besides(int&l,int&r)const{ l=r=0;const int p=pageLib(),x=std::min(seenW,854)-640;if(x<=0||p<1||p>57||(p==55&&seenW<840)||wk.gw<1||wk.gw*wk.cell>700)return;const int a=sceneAnchor(p);l=a<0?0:a>0?x:x/2;r=a<0?x:a>0?0:x/2; }
bool Engine::heroShown()const{for(auto&s:sprites){const int i=s.id,w=(int)(s.owner&0xffff);if(s.bmp&&((i>=11001&&i<=11038&&i!=11009&&!w)||(w>=33000&&w<=33700)))return true;}return false;}
// He has arrived where the game sent him, although his steps went on from there (to column x, out of sight). If nobody takes him to another place now, he stands there after all.
void Engine::wkOut(int x){ wk.way=0;wk.asked=false;wk.x=wk.tx;wk.y=wk.ty;wk.dir=wk.tdir;wk.zone=wkZone(wk.x,wk.y);wk.ax=x-300;wk.ay=wk.y-300;const int ax=wk.ax,ay=wk.ay;s32 v[7]={wk.x,wk.y,ax,ay,wk.dir,wkS(wk.y),wkZ(wk.y)};const int at=wk.tx-300;send(18,v,7);const int to=wk.asked?ax:at;if(wk.ax==ax)wk.ax=to;for(auto&a:anims){const int i=(int)(a.id&0xffff);if(i>=3901&&i<=3908&&a.y==ay&&(a.x==ax||a.x==at))a.x=to;} }
// The game asks for the next place while he is still on his way out: it has to wait until nobody sees him any more. A click makes it short.
void Engine::wkAsked(){ wk.asked=true;if(!wk.moving||!wk.way||wk.path.empty()||wk.leave||wk.gone||wk.paused)return;wk.leave=true;const int k[6]={wk.x,wk.y,wk.ax,wk.ay,wk.dir,wk.zone};std::copy(k,k+6,wk.keep); }
void Engine::wkLeft(){ wk.leave=false;wk.gone=true;const int*k=wk.keep;wk.x=k[0];wk.y=k[1];wk.ax=k[2];wk.ay=k[3];wk.dir=k[4];wk.zone=k[5];wk.zoneChg=false;WalkStep s{};s.ax=wk.ax;s.ay=wk.ay;s.x=wk.x;s.y=wk.y;s.code=-1;s.scale=wkS(wk.y);s.z=wkZ(wk.y);wk.path.assign(1,s); }
void Engine::leaveNow(){ if(!wk.leave)return;if(wk.cur)stopAnim(wk.cur);wkLeft(); }
int Engine::wkGo(int x0,int y0,int x1,int y1,int d0,int d1){
  wk.path.clear();wk.code=-1; if(wk.gw<1)return 0; if(d0>0&&d0<17)wk.dir=d0;
  int sideL,sideR;besides(sideL,sideR);const int page=pageLib();const bool onStage=heroShown();auto way=[&](int x,int y,bool in){auto w=sideL||sideR?wayAt(page,x,y,in):nullptr;return w&&(w->side<0?sideL:sideR)?w:nullptr;};const Way*in=onStage?nullptr:way(x0,y0,true),*out=way(x1,y1,false);
  auto unseen=[&](const Way*w,int y,int half){const int far=(w->side<0?sideL:sideR)+half*wkS(y)/100,d=w->most?std::min<int>(w->most,far):far;return w->side<0?-d:640+d;}; // the column where nobody sees him any more
  const bool back=onStage&&wk.brink&&(wk.brink<0?x0<std::min(0,wk.tx):x0>std::max(639,wk.tx));/* he is out there already */wk.way=0;wk.leave=wk.gone=false;static const int kEnd[17]={4,2,2,4,4,4,6,6,8,2,2,4,4,4,6,6,8};
  auto goOut=[&](int ax,int ay){wk.way=wk.brink=out->side;wk.tx=x1;wk.ty=y1;wk.tdir=d1?d1:kEnd[std::clamp(wk.dir,0,16)];wkSeg(ax,ay,unseen(out,y1,50),y1,0,0);wk.dir=d0>0&&d0<17?d0:wk.dir;return 1;};
  auto arrive=[&](){wk.moving=false;if(wk.cur&&!wk.wait){stopAnim(wk.cur);wk.cur=0;}if(wk.dir>8||wk.dir&1)wk.dir=kEnd[std::clamp(wk.dir,0,16)]; /* caught in the middle of a step: he stands in a direction in which he can stand, or nobody is there */s32 v[7]={x0,y0,0,0,wk.dir,wkS(y0),wkZ(y0)};send(18,v,7);return 0;};
  auto route=[&](int ax,int ay,int bx,int by){ int sx=CX(ax),sy=CY(ay),ex=CX(bx),ey=CY(by),W=wk.gw,H=std::max(wk.gh,1); int off=wkOpen(sx,sy)<=0||wkOpen(ex,ey)<=0; int zone=wkCell(sx,sy); auto open=[&](int x,int y){ if(x<0||y<0||x>=W||y>=H)return false; int o=wkOpen(x,y); return o>0||(off&&((x==sx&&y==sy)||(x==ex&&y==ey)||o<0)); };
    std::vector<std::pair<int,int>> pts; if(sx>=0&&sy>=0&&sx<W&&sy<H&&ex>=0&&ey>=0&&ex<W&&ey<H){ std::vector<int> g((size_t)W*H,1<<29),fr((size_t)W*H,-1); typedef std::pair<int,int> P;std::priority_queue<P,std::vector<P>,std::greater<P>> q; g[sy*W+sx]=0;q.push({0,sy*W+sx}); int goal=ey*W+ex;
      static const int D[8][3]={{1,0,10},{-1,0,10},{0,1,10},{0,-1,10},{1,1,14},{1,-1,14},{-1,1,14},{-1,-1,14}};
      while(!q.empty()){int k=q.top().second;q.pop();if(k==goal)break;int x=k%W,y=k/W;for(auto&d:D){int nx=x+d[0],ny=y+d[1];if(!open(nx,ny)||(d[0]&&d[1]&&(!open(x+d[0],y)||!open(x,y+d[1]))))continue;int c=g[k]+d[2],m=ny*W+nx;if(c<g[m]){g[m]=c;fr[m]=k;int ax=abs(nx-ex),ay=abs(ny-ey);q.push({c+10*std::max(ax,ay)+4*std::min(ax,ay),m});}}}
      if(g[goal]<(1<<29))for(int k=goal;k>=0;k=fr[k])pts.push_back({k%W,k/W}); std::reverse(pts.begin(),pts.end()); }
    if(pts.empty()){ if(off){wkSeg(ax,ay,bx,by,0,0);return true;} return false; }
    auto los=[&](std::pair<int,int> a,std::pair<int,int> b){int n=std::max(abs(a.first-b.first),abs(a.second-b.second))*2;for(int i=0;i<=n;i++){float t=n?(float)i/n:0;if(!open((int)floorf(a.first+.5f+(b.first-a.first)*t),(int)floorf(a.second+.5f+(b.second-a.second)*t)))return false;}return true;};
    int px=ax,py=ay; for(size_t i=0;i+1<pts.size();){size_t j=pts.size()-1;while(j>i+1&&!los(pts[i],pts[j]))j--;int qx=j+1==pts.size()?bx:pts[j].first*wk.cell+wk.cell/2,qy=j+1==pts.size()?by:wk.ly[0]-pts[j].second*wk.cell-wk.cell/2;wkSeg(px,py,qx,qy,0,0);px=qx;py=qy;i=j;} if(pts.size()==1)wkSeg(ax,ay,bx,by,0,0); (void)zone; return true; };
  auto nearest=[&](int&tx,int&ty,int z){ int ex=CX(tx),ey=CY(ty); if(wkOpen(ex,ey)>0&&(!z||wkCell(ex,ey)==z))return; double best=1e18;int bx=-1,by=0; for(int y=0;y<wk.gh;y++)for(int x=0;x<wk.gw;x++)if(wkOpen(x,y)>0&&(!z||wkCell(x,y)==z)){double d=hypot((double)(x-ex),(double)(y-ey));if(d<best){best=d;bx=x;by=y;}} if(bx>=0){tx=bx*wk.cell+wk.cell/2;ty=wk.ly[0]-by*wk.cell-wk.cell/2;} };
  bool sIn=wkOpen(CX(x0),CY(y0))>0,eOut=wkOpen(CX(x1),CY(y1))<0; int za=wkCell(CX(x0),CY(y0)); if(sIn&&!eOut)nearest(x1,y1,0); int zb=wkCell(CX(x1),CY(y1));
  if(back&&out&&out->side==wk.brink)return goOut(x0,y0);
  if(in){for(int k=3901;k<=3908;k++)stopAnim(k); /* he was to stand there first */const int X=unseen(in,y0,84);wk.dir=in->side<0?11:15;wk.brink=in->side;wk.tx=x0;wk.ty=y0;wkSeg(X,y0,x0,y0,0,0);}else if(back){const int X=x0,Y=y0;x0=wk.tx;y0=wk.ty;wkSeg(X,Y,x0,y0,0,0);}
  if(abs(x0-x1)<wk.cell&&abs(y0-y1)<wk.cell){ if(out)return goOut(x0,y0); if(!wkTurn(x0,y0,wk.dir>8?wk.dir*wk.code:wk.dir,d1)&&wk.path.empty())return arrive(); wk.dir=d1; return 1; }
  int cx=x0,cy=y0; if(sIn&&!eOut&&za!=zb&&!wk.links.empty()){ auto ch=wkLinks(za,zb,x0,y0);
    { // in a doorway the way over the passages can be a detour (out to the side and back in): a short way goes straight
      double go=hypot(x0-x1,y0-y1),all=0;int px=x0,py=y0;bool plain=!ch.empty();for(auto&c:ch){auto&l=wk.links[c.first];int r=c.second;plain&=!l.v[12+r];all+=hypot(px-l.v[r*2],py-l.v[r*2+1])+hypot(l.v[0]-l.v[2],l.v[1]-l.v[3]);px=l.v[2-r*2];py=l.v[3-r*2];}all+=hypot(px-x1,py-y1);
      if(plain&&go<=70&&all>1.8*go){wkSeg(x0,y0,x1,y1,0,0);for(auto&s:wk.path)s.gap=true;cx=x1;cy=y1;ch.clear();}}
    if(ch.empty()&&wk.path.empty()){int tx=x1,ty=y1;nearest(tx,ty,za);x1=tx;y1=ty;} for(auto&c:ch){auto&l=wk.links[c.first];int r=c.second; if(!l.v[12+r]||hypot(cx-l.v[r*2],cy-l.v[r*2+1])>5)route(cx,cy,l.v[r*2],l.v[r*2+1]); /* no whole stride for a dot or two before a door */ if(!l.v[12+r]){ // two parts of the floor with nothing drawn for the way between them (a doorway, a step): he used to be on the other side at once, now he walks
          size_t n=wk.path.size();wkSeg(l.v[r*2],l.v[r*2+1],l.v[2-r*2],l.v[3-r*2],0,0);for(;n<wk.path.size();n++)wk.path[n].gap=true;cx=l.v[2-r*2];cy=l.v[3-r*2];continue;}
        int in=l.v[4+r*2]; if(in)wkTurn(l.v[r*2],l.v[r*2+1],wk.dir*(wk.dir>8?wk.code:1),in);
        cx=l.v[2-r*2];cy=l.v[3-r*2]; WalkStep s{};s.ax=l.v[8+r*2];s.ay=l.v[9+r*2];s.x=cx;s.y=cy;s.code=-999;s.anim=l.v[12+r];s.frame=1;s.scale=100;s.z=wkZ(cy);wk.path.push_back(s); int o=l.v[5+r*2]; if(o>0&&o<17)wk.dir=o; wk.code=-1; } }
  if(abs(cx-x1)>=wk.cell||abs(cy-y1)>=wk.cell)if(!route(cx,cy,x1,y1)&&wk.path.empty())return arrive();
  if(out)return goOut(x1,y1);
  int e=d1?d1:kEnd[std::clamp(wk.dir,0,16)]; wkTurn(x1,y1,wk.dir>8?wk.dir*wk.code:wk.dir,e); wk.dir=wk.path.empty()?wk.dir:(d0>0&&d0<17?d0:wk.dir); if(wk.path.empty())return arrive(); return 1; }
void Engine::wkDone(){ const bool out=wk.way&&wk.path.empty();const int X=wk.x; wk.path.clear(); if(wk.cur)stopAnim(wk.cur); bool m=wk.moving; wk.moving=false;wk.cur=0;wk.wait=0;wk.way=0;wk.leave=wk.gone=false; if(m&&out)wkOut(X);else if(m){s32 v[7]={wk.x,wk.y,wk.ax,wk.ay,wk.dir,wkS(wk.y),wkZ(wk.y)};send(18,v,7);} }
void Engine::wkSkip(){ if(wk.leave||wk.gone){leaveNow();return;} std::deque<WalkStep> p;p.swap(wk.path);if(!noSettle&&wk.wait&&wk.cur)stopAnim(wk.cur);if(wk.wait)send(19,{wk.wait}); if(wk.cur)stopAnim(wk.cur); for(auto&s:p)if(s.code==-999&&s.frame==1){struct Say{Engine*e;int a;~Say(){e->send(19,{a});}} say{this,s.anim};if(noSettle)continue;/* doors that he would still have come to: they end up as if he had gone through */std::shared_ptr<Lib> l;Blob b=res(T_ANIM,s.anim,&l);if(!b||b.n<12)continue;const u32 n=rd32(b.p);if(n>64||12+n*6>b.n)continue;Anim a;a.lib=l;a.id=(u32)(s.anim&0xffff);a.x=s.ax;a.y=s.ay;a.z=0;a.total=a.rem=(int)rd32(b.p+4)+1;for(u32 i=0;i<n;i++){const u8*q=b.p+12+i*6;a.tr.push_back({rd16(q),rd16(q+2),rd16(q+4),0,0,0,0});}a.base=b.p;a.p=b.p+12+n*6;a.end=b.p+b.n;settle(a);} if(!p.empty()){auto&s=p.back();if(s.code!=-999){int c=abs(s.code);wk.dir=c<17?c:c<0x801?c%16?c%16:16:c%256;}wk.x=s.x;wk.y=s.y;wk.ax=s.ax;wk.ay=s.ay;wk.zone=wkZone(wk.x,wk.y);} wk.moving=false;wk.cur=0;wk.wait=0; if(wk.way){wkOut(wk.x);return;} s32 v[7]={wk.x,wk.y,wk.ax,wk.ay,wk.dir,wkS(wk.y),wkZ(wk.y)};send(18,v,7); }
void Engine::wkTick(){ if(wk.gone||((wk.paused||wk.wait)&&!wk.leave))return; if(wk.zoneChg){wk.zoneChg=false;if(!wk.leave)send(20,{wk.zone});if(wk.gone)return;} if(wk.path.empty()){ if(wk.leave)wkLeft();else if(wk.moving)wkDone(); return; }
  while(!wk.path.empty()){ WalkStep s=wk.path.front();wk.path.pop_front(); wk.x=s.x;wk.y=s.y;wk.ax=s.ax;wk.ay=s.ay;wk.moving=true; int z=wkZone(s.x,s.y); if(z!=wk.zone&&(z>0||!s.gap)){wk.zone=z;wk.zoneChg=true;}
    if(s.code!=-999){int c=abs(s.code);wk.dir=c<17?c:c<0x801?(c&15?c&15:16):c&255;} if(!s.anim){wk.lx=s.ax;wk.ly_=s.ay;wk.lzv=s.z;continue;}
    if(s.frame==1){ /* sent another way in the middle of a step: the old step ends where the new one begins, or there are two of him */for(auto&q:anims)if(q.rem>1&&(int)q.id!=s.anim&&(int)q.id!=wk.wait&&std::find(std::begin(wk.animId),std::end(wk.animId),(int)q.id)!=std::end(wk.animId))q.rem=0;
      startAnim(s.anim,s.ax,s.ay,s.code==-999?0:s.z,0);if(s.code==-999)wk.wait=s.anim;} /* the drawings of a crossing (a door and its wall, a leap) carry their own depth */ else send(35047,{s.anim,s.ax-wk.lx,s.ay-wk.ly_,s.z-wk.lzv}); wk.cur=s.anim; int i=slot(s.code); if(s.code!=-999&&i>=0)send(35048,{s.anim,s.scale,wk.hx[i],wk.hy[i]}); wk.lx=s.ax;wk.ly_=s.ay;wk.lzv=s.z; return; } }
// Saves of older versions: there the depth of the hero had been added to that of a crossing, and the door and the wall that it left behind stood behind him.
void Engine::mendCross(){ for(auto&l:wk.links)for(int r=0;r<2;r++){ Blob b=l.v[12+r]?res(T_ANIM,l.v[12+r]):Blob();if(b.n<12)continue;const u32 n=rd32(b.p);if(n>64||12+n*6>b.n)continue;const int off=wkZ(l.v[3-r*2]);std::map<int,int> at;std::vector<int> dl(n,0);const u8*p=b.p+12+n*6,*e=b.p+b.n;
    for(int t=(int)rd32(b.p+4)+1;t>0&&p+2<=e;t--)for(u32 i=0;i<n&&p+2<=e;i++){if(dl[i]){dl[i]--;continue;}const u16 v=rd16(p);p+=2;const u8*q=b.p+12+i*6;if(v==0xffff){if(p+2<=e)dl[i]=(s16)(rd16(p)-1);p+=2;}else if(rd16(q)==4&&v){p+=4;at[v]=rd16(q+2);}}
    for(auto&q:at)for(auto i=sprites.begin();i!=sprites.end();++i)if(i->id==q.first&&!(i->owner&0xffff)&&i->z==q.second+off&&off>0){Sprite s=*i;s.z=(u16)q.second;sprites.erase(i);insertSprite(s);break;} } }
void Engine::wkEnd(){}
