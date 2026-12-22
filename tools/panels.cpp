// Offline planner for the side panels: panels <game folder> <margin> <out.dat> [lib,lib,...]. The output holds only cell offsets.
#include "../src/widen.h"
#include "../src/scenes.h"
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <mutex>
#include <atomic>
#include <set>
extern const u8 panelData[]={0};extern const u32 panelDataN=0;
struct Pic{int lib,id,pal,l,r,donor;};
// Close-up pages: picture, palette number, left and right style (see planPanel).
static const Pic CLOSE[]={
#include "closeups.inc"
};
struct Mark{int lib,side,style;std::vector<PanelRect> no;};
static const std::vector<Mark> MARKS={
#include "marks.inc"
};
static bool scene(const char*root,int n,int id,int pn,BitmapP&bb,u8 pal[256][3]){ char p[64];snprintf(p,64,"W4/Warcr%03d/warcr%03d.rsc",n,n);std::string f=findNoCase(root,p);Lib l;if(f.empty()||!l.load(f,n))return false;bb=nullptr;for(auto&e:l.types[T_BMAP]){if(e.second.n<8||(id&&e.first!=id)||rd16(e.second.p+2)<480)continue;auto b=decodeBitmap(e.second);if(b&&b->h==480&&b->w>=600&&(!bb||b->w>bb->w))bb=b;}auto&ct=l.types[T_CTBL];if(!bb||ct.empty())return false;Blob c=ct[std::min<size_t>(pn,ct.size()-1)].second;memset(pal,0,768);memcpy(pal,c.p+2,std::min(768u,c.n-2));return true; }
int main(int c,char**v){ if(c<4)return 1;int M=atoi(v[2]);const char*var=c>4?v[4]:nullptr; // with a 4th argument: only locations, all in that style (for comparing)
  std::vector<Pic> todo;for(int n=1;n<=57;n++)if(n!=14)todo.push_back({n,n==7?1215:n==17?3849:n==33?1183:n==40?1119:0,0,-1,-1,0});for(auto&p:CLOSE){todo.push_back(p);}if(var){todo.resize(todo.size()-sizeof(CLOSE)/sizeof*CLOSE);for(auto&p:todo)p.l=p.r=atoi(var);}
  std::atomic<int> next{0};std::mutex mu;std::vector<u8> out;u32 count=0;auto work=[&]{for(int i;(i=next++)<(int)todo.size();){Pic P=todo[i];BitmapP bb;u8 pal[256][3];if(!scene(v[1],P.lib,P.id,P.pal,bb,pal)||bb->w>=1136)continue;int n=P.lib,mg=std::min(M,(1136-bb->w)/2);u64 k=sceneKey(bb->px,bb->w,bb->h);
      const Mark*mk=nullptr;if(!P.id||n<100)for(auto&q:MARKS)if(q.lib==n&&!(q.side==2&&getenv("PLAIN")))mk=&q;for(int s=0;s<2;s++){if(mk&&mk->side<2&&s!=mk->side)continue;int st=P.l>=0?(s?P.r:P.l):s?panelStyle(n)/10:panelStyle(n)%10;if(mg>140&&(st==0||st==4))st++;std::vector<u8> dn;if(P.donor&&st>=1000){BitmapP d;u8 dp[256][3];if(scene(v[1],P.lib,P.donor,P.pal,d,dp)&&d->w==bb->w)dn=d->px;}PanelMap q;if(mk){std::vector<PanelRect> no=mk->no;if(s)for(auto&r:no){int a=639-r.x1,b=639-r.x0;r.x0=a;r.x1=b;}q=planPanel(bb->px,bb->w,480,pal,mk->side<2?mg*2:mg,s,mk->style,nullptr,&no);}else q=planPanel(bb->px,bb->w,480,pal,mg,s,st,dn.empty()?nullptr:&dn);if(!dn.empty())q.donor=P.donor;std::vector<u8> o={(u8)n,(u8)(n>>8),(u8)s};for(int j=0;j<8;j++)o.push_back((u8)(k>>(8*j)));o.push_back((u8)q.m);o.push_back((u8)q.h);o.push_back((u8)(q.h>>8));o.push_back((u8)q.donor);o.push_back((u8)(q.donor>>8));o.push_back((u8)std::min<size_t>(q.L.size(),254));for(size_t j=0;j<q.L.size()&&j<254;j++){auto&a=q.L[j];o.push_back((u8)a.sx);o.push_back((u8)(a.sx>>8));o.push_back((u8)(signed char)a.sy);o.push_back(a.mir);}
        for(int y=0;y<q.h;y++){const u8*r=&q.lab[y*q.m];if(y&&!memcmp(r,r-q.m,q.m)){o.push_back(255);continue;}for(int x=0;x<q.m;){int e=x;while(e<q.m&&r[e]==r[x])e++;o.push_back(std::min<u8>(r[x],253));o.push_back((u8)(e-x));x=e;}}std::lock_guard<std::mutex> g(mu);out.insert(out.end(),o.begin(),o.end());count++;fprintf(stderr,"%d/%d %zu bytes, %zu pieces\n",n,s,o.size(),q.L.size());}}};
  std::vector<std::thread> t;for(unsigned i=0;i<std::max(1u,std::thread::hardware_concurrency());i++)t.emplace_back(work);for(auto&x:t)x.join();FILE*g=fopen(v[3],"wb");if(!g)return 1;fwrite("PNL2",1,4,g);fwrite(&count,4,1,g);fwrite(out.data(),1,out.size(),g);fclose(g);printf("%u sides, %zu bytes\n",count,out.size()); }
