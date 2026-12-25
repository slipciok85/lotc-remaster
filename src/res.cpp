#include "res.h"
#include <cstdio>
#include <filesystem>
#include <algorithm>
namespace fs=std::filesystem;
bool readFile(const std::string&p,std::vector<u8>&out){
  FILE*f=fopen(p.c_str(),"rb"); if(!f) return false; fseek(f,0,SEEK_END); long n=ftell(f); fseek(f,0,SEEK_SET);
  if(n<0){fclose(f);return false;} out.resize(n); bool ok=n==0||fread(out.data(),1,n,f)==(size_t)n; fclose(f); return ok;}
static std::string lower(std::string s){for(auto&c:s) c=(char)tolower((unsigned char)c);return s;}
std::string findNoCase(const std::string&base,const std::string&rel){
  fs::path cur(base); std::string part; std::vector<std::string> parts;
  for(char c:rel){ if(c=='\\'||c=='/'){ if(!part.empty()) parts.push_back(part); part.clear(); } else part+=c; } if(!part.empty()) parts.push_back(part);
  std::error_code ec;
  for(auto&s:parts){ fs::path t=cur/s; if(fs::exists(t,ec)){cur=t;continue;} bool ok=false; std::string l=lower(s);
    for(fs::directory_iterator i(cur,ec),e;!ec&&i!=e;i.increment(ec)) if(lower(i->path().filename().string())==l){cur=i->path();ok=true;break;}
    if(!ok) return ""; }
  return cur.string(); }
// Spoken animations are small libraries of their own: animation, frames, and a recording cut into pieces.
// Everything inside is added to the library's index; the animation itself is returned.
Blob Lib::unbundle(Blob b){ Blob an; u32 first=b.n; for(u32 o=0;o+8<=first&&o+8<=b.n;o+=8){ u32 t=rd32(b.p+o),q=rd32(b.p+o+4); first=std::min(first,q); std::vector<std::pair<u16,std::vector<Blob>>> g;
    for(;q<=b.n&&b.n-q>=20;q+=20){ u32 off=rd32(b.p+q),sz=rd32(b.p+q+4),id=rd32(b.p+q+12)&0xffff; if(!off&&!sz)break; if(off<16||(off-=16)>b.n||sz>b.n-off)continue; auto i=std::find_if(g.begin(),g.end(),[&](auto&x){return x.first==id;}); if(i==g.end()){g.push_back({(u16)id,{}});i=g.end()-1;} i->second.push_back({b.p+off,sz}); }
    for(size_t k=0;k<g.size();k++){ auto&v=g[k].second; Blob r=v[0]; if(t==T_ANIM&&!k){an=r;continue;} if(v.size()>1&&t==T_WAVE){ joined.emplace_back(); auto&j=joined.back(); for(auto&c:v)j.insert(j.end(),c.p,c.p+c.n); r={j.data(),(u32)j.size()}; } index.emplace((u64)t<<32|g[k].first,r); } }
  return an; }
bool Lib::load(const std::string&pa,int i){
  if(!readFile(pa,data)||data.size()<32||memcmp(data.data(),"LBRC",4)) return false; id=i; path=pa;
  const u8*d=data.data(); u32 N=(u32)data.size(),hs=rd32(d+4),n=rd32(d+16); if(n>64||hs>N) return false;
  std::vector<std::pair<u32,u32>> t; for(u32 k=0;k<n;k++) t.push_back({rd32(d+32+k*8),rd32(d+36+k*8)+32});
  for(u32 k=0;k<n;k++){ u32 o=t[k].second,e=k+1<n?t[k+1].second:hs+16; auto&L=types[t[k].first];
    for(;o+20<=e&&o+20<=N;o+=20){ u32 off=rd32(d+o),sz=rd32(d+o+4),id=rd32(d+o+12)&0xffff; if(!off&&!sz) continue; off+=16;
      if(rd32(d+o+16)||off<hs||off>=N) continue; if(sz>N-off){if(sz-(N-off)>16)continue;sz=N-off;} /* a spoken animation counts its own head of 16 bytes too: the last one of a file seems to go beyond the end */
      Blob b{d+off,sz}; if(t[k].first==T_ANIM&&sz>24&&rd32(b.p)==T_ANIM){b=unbundle(b);if(!b)continue;} L.push_back({(u16)id,b}); index.emplace((u64)t[k].first<<32|id,b);} }
  return true;}
int lzUnpack(const u8*s,u32 n,u8*o,u32 cap){
  if(n<3) return 0; const u8*p=s+2,*e=s+n; u32 t=rd16(s); int c=16; u8*d=o,*de=o+cap; bool eof=false;
  auto bit=[&]()->int{ if(!c){ if(p+2>e){eof=true;return 0;} t=rd16(p);p+=2;c=16;} int v=t&1;t>>=1;c--;return v;};
  for(;;){ if(bit()){ if(p>=e||d>=de) break; *d++=*p++; continue;} if(eof) break;
    int off,len; if(!bit()){ if(eof) break; int h=bit(),l=bit(); if(p>=e) break; len=h*2+l; off=*p++; }
    else { if(p+2>e) break; int lo=p[0],hi=p[1]; p+=2; off=((hi&0xf8)<<5)|lo; len=hi&7; if(!len){ if(p>=e) break; int k=*p++; if(!k) break; len=k-2;} }
    off++; len+=2; if(d-o<off) break; while(len-->0){ if(d>=de) return (int)(d-o); *d=d[-off]; d++; } }
  return (int)(d-o); }
bool rleDecode(const u8*b,u32 n,u8*o,int w,int h){
  const u8*e=b+n; int k=b[0]; const u8*pal=b+1; if((u32)k+3>n) return false; const u8*q=b+1+k; int first=rd16(q); q+=2; const u8*data=q+first;
  for(int y=0;y<h;y++){ if(q+2*y+2>e||data>=e) return y>0; int ln=rd16(q+2*y); const u8*i=data; int x=0; u8*r=o+(h-1-y)*w;
    while(x<w&&i<e){ u8 c=*i++; if(c&0x80){ if(i>=e) break; int m=*i++; if(!m){ if(c!=0xff) memset(r+x,pal[c&0x7f],w-x); break;} int mm=std::min(m,w-x);
        if(c==0xff){ if(i+m>e) break; memcpy(r+x,i,mm); i+=m;} else memset(r+x,pal[c&0x7f],mm); x+=m; } else r[x++]=pal[c]; }
    data+=ln; }
  return true; }
static void mendArt(Bitmap&b);
static BitmapP decodeRaw(Blob b){
  if(b.n<11) return nullptr; auto r=std::make_shared<Bitmap>(); int ty=rd16(b.p); r->h=rs16(b.p+2); r->w=rs16(b.p+4); r->type=ty; int k=ty&0xff;
  if(r->w<=0||r->h<=0) return nullptr; size_t A=(size_t)r->w*r->h; r->px.assign(A,0);
  std::vector<u8> raw;
  if(k==0){ raw.assign(A,0); memcpy(raw.data(),b.p+10,std::min<size_t>(A,b.n-10)); }
  else if(k==5){ raw.assign(A+16,0); lzUnpack(b.p+10,b.n-10,raw.data(),(u32)raw.size()); }
  else if(k==4){ u32 cap=rd32(b.p+10); if(cap>(64u<<20)) return nullptr; std::vector<u8> t(cap+16); int n=lzUnpack(b.p+14,b.n-14,t.data(),(u32)t.size()); if(n<4) return nullptr; rleDecode(t.data(),n,r->px.data(),r->w,r->h); return r; }
  else return nullptr;
  for(int y=0;y<r->h;y++) memcpy(&r->px[(size_t)y*r->w],&raw[(size_t)(r->h-1-y)*r->w],r->w);
  return r; }
// Two small faults of the original drawings, known by their contents.
static void mendArt(Bitmap&b){ const bool cell=b.w==1280&&b.h==480,rock=b.w==37&&b.h==27;if(!cell&&!rock)return;uint64_t k=1469598103934665603ull;for(u8 v:b.px)k=(k^v)*1099511628211ull;
  if(cell&&k==0xb923900be6c0bd89ull){std::vector<u8> o=b.px;auto at=[&](int x,int y)->u8&{return b.px[(size_t)y*1280+x];};for(int y=395;y<=403;y++)for(int x=932;x<=944;x++){const float e=394+(x-934)*.95f;if(x>=934&&x<=938&&y>e+1)at(x,y)=o[(size_t)(y+9)*1280+x+2];else if(y<=e+1&&x>=933&&(y<=399||x>=943))at(x,y)=o[(size_t)(y+3)*1280+x+13];}} /* glaring dots on the edge of the lowest step */
  if(rock&&k==0x905cca414e2fa749ull){const u8 slab=b.px[(size_t)25*37+18];for(int x=0;x<37;x++)for(int y=26;y>=20;y--){u8&v=b.px[(size_t)y*37+x];if(!v||v==255)continue;if(v!=slab)break;v=0;}} } // the stone of the first cell stood on a flat slab of its own colour
BitmapP decodeBitmap(Blob b){ auto r=decodeRaw(b);if(r)mendArt(*r);return r; }
static const int kIdx[16]={-1,-1,-1,-1,2,4,6,8,-1,-1,-1,-1,2,4,6,8};
static const int kStep[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
std::vector<s16> decodeADP(Blob b,int&ch){
  std::vector<s16> o; ch=1; if(b.n<24||memcmp(b.p,"ADP1",4)||memcmp(b.p+8,"hdr ",4)) return o;
  u32 total=rd32(b.p+4),hl=rd32(b.p+12); ch=rs16(b.p+20); if(ch<1||ch>2) ch=1; const u8*p=b.p+hl+16; if(p>=b.p+b.n) return o; u32 n=std::min<u32>(total-hl-8,(u32)(b.p+b.n-p));
  int pr[2]={rs16(b.p+22),ch>1?rs16(b.p+26):0},ix[2]={rs16(b.p+24),ch>1?rs16(b.p+28):0};
  for(int c=0;c<2;c++) ix[c]=std::clamp(ix[c],0,88);
  o.reserve((size_t)n*2);
  auto dec=[&](int c,int v){int st=kStep[ix[c]],d=st>>3; if(v&4)d+=st; if(v&2)d+=st>>1; if(v&1)d+=st>>2; pr[c]=std::clamp(pr[c]+((v&8)?-d:d),-32768,32767); ix[c]=std::clamp(ix[c]+kIdx[v],0,88); o.push_back((s16)pr[c]);};
  for(u32 i=0;i<n;i++){ dec(0,p[i]&15); dec(ch>1?1:0,p[i]>>4); }
  return o; }
