#include "beyond.h"
#include <map>
#include <mutex>
#include <algorithm>
// ---- what lies in front on the painted sides. The game has such pieces for its own picture; here they go on, outlined by hand along the painting.
struct CoverLine{short lib,z;std::vector<short> p;};
static const std::vector<CoverLine> LINES={
 {3,660,{638,40,748,40,748,400,638,400}},{4,100,{638,30,748,30,748,480,638,480}},
 {8,100,{637,395,640,395,652,400,664,406,674,404,690,408,704,418,714,424,730,418,748,420,748,480,637,480}},
 {9,820,{638,133,650,131,662,129,675,130,675,184,638,184}},
 {11,600,{-108,0,4,0,5,40,2,62,6,84,2,101,7,118,4,139,9,152,5,170,10,186,6,203,8,221,3,240,7,262,2,280,5,300,-108,300}},
 {15,500,{3,434,0,432,-7,428,-17,420,-27,416,-37,414,-47,411,-57,408,-65,406,-68,408,-68,418,-64,425,-60,428,-58,434,-57,440,-52,446,-55,449,-61,449,-66,446,-71,444,-80,447,-83,451,-98,453,-108,458,-108,480,3,480}},
 {15,500,{637,414,640,416,645,427,652,443,660,446,668,440,680,437,690,447,703,445,716,438,727,447,748,446,748,480,637,480}},
 {18,100,{638,0,748,0,748,330,638,330}},
 {24,250,{636,363,640,363,648,366,655,362,661,352,665,343,670,327,680,312,690,306,699,302,705,288,712,283,725,280,748,277,748,480,636,480}},
 {25,500,{636,181,640,181,646,171,652,161,664,157,672,152,680,146,688,137,696,130,706,123,716,118,726,113,736,109,748,105,748,480,636,480}},
 {25,400,{664,157,672,152,680,146,688,137,696,130,706,123,716,118,726,113,736,109,748,105,748,480,660,480,652,260,664,235,668,200}},
 {32,500,{3,313,0,314,-30,318,-60,316,-108,318,-108,480,3,480}},
 {35,540,{-108,0,2,0,2,480,-108,480}},{35,620,{638,60,748,60,748,410,638,410}},
 {36,552,{-215,0,2,0,2,450,-215,450}},
 {37,721,{638,60,855,60,855,290,638,290}},
 {39,680,{638,10,748,10,748,345,638,345}},
 {42,98,{637,386,640,383,655,379,670,380,690,386,715,392,748,392,748,480,637,480}},
 {43,11,{-108,0,2,0,2,480,-108,480}},
 {43,545,{638,262,640,261,648,250,660,236,676,216,692,200,712,186,730,174,748,165,748,480,638,480}},
 {45,100,{638,0,855,0,855,480,638,480}},
 {46,500,{2,357,0,353,-20,351,-40,355,-60,361,-80,366,-100,371,-120,377,-145,382,-160,384,-160,480,2,480}},
};
const std::vector<Cover>&covers(int lib){ static std::mutex mx;static std::map<int,std::vector<Cover>> made;std::lock_guard<std::mutex> g(mx);auto i=made.find(lib);if(i!=made.end())return i->second;auto&o=made[lib];
  for(auto&l:LINES)if(l.lib==lib){int x0=9999,y0=9999,x1=-9999,y1=-9999;const size_t n=l.p.size()/2;for(size_t k=0;k<n;k++){x0=std::min<int>(x0,l.p[k*2]);x1=std::max<int>(x1,l.p[k*2]);y0=std::min<int>(y0,l.p[k*2+1]);y1=std::max<int>(y1,l.p[k*2+1]);}
    auto b=std::make_shared<Bitmap>();b->w=x1-x0;b->h=y1-y0;b->px.assign((size_t)b->w*b->h,0);for(int y=0;y<b->h;y++){std::vector<float> c;const float Y=y+y0+.5f;for(size_t k=0;k<n;k++){const short*a=&l.p[k*2],*d=&l.p[(k+1)%n*2];if((a[1]>Y)!=(d[1]>Y))c.push_back(a[0]+(Y-a[1])*(d[0]-a[0])/(d[1]-a[1]));}std::sort(c.begin(),c.end());for(size_t k=0;k+1<c.size();k+=2)for(int x=std::max(0,(int)(c[k]-x0+.5f));x<b->w&&x+.5f<c[k+1]-x0+.01f;x++)b->px[(size_t)y*b->w+x]=255;}
    o.push_back({lib,l.z,x0,y0,b});}
  return o; }
// ---- the ways out of the narrow places and into them, by the points the game has for them
static const Way WAYS[]={
 {8,-1,2,420,false,0},{8,-1,2,420,true,0},{9,-1,13,470,false,0},{9,-1,70,415,true,0},{24,-1,-20,430,false,0},{24,-1,1,430,true,0},{24,1,660,350,false,0},{24,1,639,350,true,0},{25,1,639,360,false,76},{25,1,639,360,true,76},
 {29,-1,-50,365,false,0},{29,-1,-50,365,true,0},{30,1,707,435,false,0},{30,1,625,435,true,0},{34,1,700,455,false,0},{34,1,700,455,true,0},{35,1,600,345,false,-40},{37,1,623,263,false,10},{42,1,680,360,false,0},{42,1,600,360,true,0},{46,-1,1,350,false,0},{46,-1,1,350,true,0},{51,-1,-40,380,true,0},
};
const Way*wayAt(int lib,int x,int y,bool in){for(auto&w:WAYS)if(w.lib==lib&&w.x==x&&w.y==y&&w.in==in)return &w;return nullptr;}
// ---- animations: what the game had cut off at the edge of its picture goes on, with whole drawings of the same scene in other places or with the hero's own steps
// PUT: drawing a at x,y from moment at on, for n moments, moving by vx,vy each time. COPY: the same track as a moments before (or after: a<0), moved by x,y. NONE: nothing on the track.
// WAIT: n more moments before moment at, in which everything else stays as it is. STEPS: the hero walks, from x,y (his feet) by vx a moment, vy percent of his size, first step a (0..7, from 8 on to the left).
// A track that the animation does not have is added, at depth z. The moments count from 0; those after a WAIT are the new ones.
enum{PUT,COPY,NONE,WAIT,STEPS};
struct Act{short lib,anim,kind,track,at,n,a,x,y,vx,vy,z;};
static const Act ACTS[]={
#include "beyond.inc"
};
struct StepPic{short body,bx,by,shade,sx,sy;};
static const StepPic STEP[16]={{33423,280,89,33424,271,288},{33425,266,90,33426,260,290},{33427,276,92,33428,253,289},{33429,296,88,33430,269,287},{33511,279,87,33512,277,287},{33513,264,92,33514,266,287},{33515,274,92,33516,254,287},{33517,297,89,33518,290,287},
 {33441,234,89,33442,228,287},{33443,223,90,33444,222,290},{33445,236,92,33446,235,290},{33447,244,88,33448,243,287},{33529,235,86,33530,235,286},{33531,226,92,33532,219,287},{33533,238,92,33534,228,287},{33535,240,89,33536,239,287}};
Blob beyond(const Lib&l,int id,const Blob&b){ static std::mutex mx;static std::map<int,std::vector<u8>> made;const Act*first=nullptr;for(auto&q:ACTS)if(q.lib==l.id&&q.anim==id){first=&q;break;}if(!first||!b||b.n<12)return {};std::lock_guard<std::mutex> g(mx);auto f=made.find(l.id<<16|id);if(f!=made.end())return f->second.empty()?Blob{}:Blob{f->second.data(),(u32)f->second.size()};
  auto&out=made[l.id<<16|id];struct Ev{bool on=false;int v=0,x=0,y=0;};struct Tr{int type,z,end;bool stays=false;std::vector<Ev> e;};std::vector<Tr> tr;const u32 n=rd32(b.p);int T=(int)rd32(b.p+4);if(n>60||12+n*6>b.n||T<1||T>2000)return {};
  {std::vector<int> dl(n);const u8*p=b.p+12+n*6,*e=b.p+b.n;for(u32 i=0;i<n;i++){const u8*q=b.p+12+i*6;tr.push_back({rd16(q),rd16(q+2),rd16(q+4),false,std::vector<Ev>(T)});}
    for(int t=0;t<T;t++)for(u32 i=0;i<n;i++){if(dl[i]){dl[i]--;continue;}if(p+2>e)continue;const int v=rd16(p);p+=2;if(v==0xffff){if(p+2>e)continue;dl[i]=(s16)rd16(p)-1;p+=2;continue;}Ev&k=tr[i].e[t];k.on=true;k.v=v;if(tr[i].type==4&&v){if(p+4>e)return {};k.x=rs16(p);k.y=rs16(p+2);p+=4;}}
    for(auto&q:tr)for(int t=T-1;t>=0;t--)if(q.e[t].on){q.stays=q.type==4&&q.e[t].v&&T-t==q.end;break;}} // its last drawing remains on the stage
  auto at=[&](int k,int t)->Ev{for(;t>=0&&t<T;t--)if(tr[k].e[t].on)return tr[k].e[t];return Ev{true};};
  for(auto&q:ACTS)if(q.lib==l.id&&q.anim==id){ auto need=[&](int k,int type,int z,int end){while((int)tr.size()<=k)tr.push_back({type,z,end,false,std::vector<Ev>(T)});};
    if(q.at<0||q.at>T||(q.kind!=WAIT&&q.kind!=COPY&&q.at+q.n>T))continue;
    if(q.kind==WAIT){for(auto&k:tr)k.e.insert(k.e.begin()+q.at,q.n,Ev{});T+=q.n;}
    else if(q.kind==PUT){need(q.track,4,q.z,0);for(int k=0;k<q.n;k++)tr[q.track].e[q.at+k]={true,q.a,q.x+q.vx*k,q.y+q.vy*k};}
    else if(q.kind==NONE){if(q.track<(int)tr.size())for(int k=0;k<q.n;k++)tr[q.track].e[q.at+k]=Ev{k==0};}
    else if(q.kind==COPY){for(int k=0;k<q.n;k++){const int t=q.a>0?q.at+k:q.at-k;if(t<0||t>=T||t-q.a<0||t-q.a>=T||q.track>=(int)tr.size())break;Ev v=at(q.track,t-q.a);v.on=true;if(v.v){v.x+=q.x;v.y+=q.y;}tr[q.track].e[t]=v;}}
    else if(q.kind==STEPS){const int c=(int)tr.size();need(c+1,5,q.z,q.vy);tr[c+1].z=q.z;tr[c].z=q.z+3;for(int k=0;k<q.n;k++){const StepPic&s=STEP[(q.a&8)|((q.a+k)&7)];const int X=q.x+q.vx*k;tr[c].e[q.at+k]={true,s.shade,X+(s.sx-300)*q.vy/100,q.y+(s.sy-300)*q.vy/100};tr[c+1].e[q.at+k]={true,s.body,X+(s.bx-300)*q.vy/100,q.y+(s.by-300)*q.vy/100};}if(q.at+q.n<T)tr[c].e[q.at+q.n]=tr[c+1].e[q.at+q.n]=Ev{true};} }
  {bool more=false;for(auto&q:tr)more|=q.type>=4&&!q.stays&&q.e[T-1].on&&q.e[T-1].v;if(more){T++;for(auto&q:tr)q.e.resize(T);}} /* room to take the last drawing away */
  auto w16=[&](int v){out.push_back((u8)v);out.push_back((u8)(v>>8));};auto w32=[&](u32 v){w16((int)(v&0xffff));w16((int)(v>>16));};w32((u32)tr.size());w32((u32)T);out.insert(out.end(),b.p+8,b.p+12);
  for(auto&q:tr){int last=-1;for(int t=0;t<T;t++)if(q.e[t].on)last=t;if(q.type>=4&&last>=0&&q.e[last].v&&!q.stays){if(last+1<T)q.e[last+1]=Ev{true};last=std::min(last+1,T-1);}w16(q.type);w16(q.z);w16(q.type==5?q.end:last<0?0xffff:q.type==4&&q.e[last].v&&!q.stays?0xffff:T-last);}
  std::vector<int> dl(tr.size());for(int t=0;t<T;t++)for(size_t i=0;i<tr.size();i++){auto&q=tr[i];if(dl[i]){dl[i]--;continue;}const Ev&k=q.e[t];if(k.on){w16(k.v);if(q.type>=4&&k.v){w16(k.x);w16(k.y);}continue;}int u=t+1;while(u<T&&!q.e[u].on)u++;w16(0xffff);w16(u<T?u-t:T-t+1);dl[i]=(u<T?u-t:T-t+1)-1;}
  return {out.data(),(u32)out.size()}; }
