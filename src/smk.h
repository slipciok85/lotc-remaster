// Smacker video decoder (SMK2/SMK4) written from the public format description.
#pragma once
#include "res.h"
struct Smk{
  int w=0,h=0,frames=0,cur=0; double fps=10; std::vector<u8> px; u8 pal[256][3]={}; bool palChanged=false;
  int aRate[7]={},aFlags[7]={}; std::vector<s16> audio; int audioTrackRate=0; // interleaved stereo s16 for the frame just decoded (all tracks mixed)
  bool open(const std::string&f); bool next(); bool done()const{return cur>=frames;}
 private:
  struct Bits{const u8*p,*e;int b=0;int bit(){if(p>=e)return 0;int v=*p>>b&1;if(++b==8){b=0;p++;}return v;}u32 get(int n){u32 v=0;for(int i=0;i<n;i++)v|=(u32)bit()<<i;return v;}bool end()const{return p>=e;}};
  struct Small{std::vector<int> v;int cur=0;}; struct Big{std::vector<u32> v;int last[3]={-1,-1,-1};};
  std::vector<u8> d; std::vector<u32> sz; std::vector<u8> ty; size_t pos=0; Big mm,mc,fu,tp; bool v4=false;
  static bool rdSmall(Bits&b,Small&t,int dep); static int walk(Bits&b,const Small&t); bool rdBig(Bits&b,Big&t,u32 size); int bigRec(Bits&b,Big&t,Small&lo,Small&hi,u32*esc,size_t cap,int dep); static u32 code(Bits&b,Big&t); void video(Bits b); void sound(const u8*p,u32 n,int tr); bool dct(const u8*p,u32 n,int k,bool st,std::vector<s16>&o); std::vector<float> prev[2]; bool dctFirst=true;
};
