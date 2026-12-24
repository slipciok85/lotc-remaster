// Width for a recording that has one channel only: a second signal, made of the same sound scattered by three all-pass delays
// and without its low notes, is added to the left ear and taken away from the right one. Both ears together give the old
// recording again, note for note.
#pragma once
#include <vector>
struct Wide{ struct AP{std::vector<float> b;int i=0;float g;AP(int n,float g_):b(n,0.f),g(g_){}float run(float x){float d=b[i],y=d-g*x;b[i]=x+g*y;if(++i>=(int)b.size())i=0;return y;}};
  AP a{353,.58f},b{907,.55f},c{1499,.5f};std::vector<float> d=std::vector<float>(311,0.f);int di=0;float lo=0,lo2=0,amt=0;
  float run(float x,bool on){ amt+=((on?1.f:0.f)-amt)*.00015f;float y=d[di];d[di]=x;if(++di>=(int)d.size())di=0;y=c.run(b.run(a.run(y)));lo+=(y-lo)*.017f;y-=lo;lo2+=(y-lo2)*.017f;y-=lo2;return y*1.05f*amt; } };
