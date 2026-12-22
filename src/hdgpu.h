// The HD network on the graphics card: 64 channels are kept as a 4 x 4 sheet of RGBA tiles and every output tile is one draw call.
#pragma once
#include "hd.h"
struct HdGpu{ bool init(Hd&hd,bool force); void step(Hd&hd,int draws); bool ok()const{return on;} int done=0; std::string name;
 private: bool on=false,busy=false; Hd::Tile t; int layer=0,tile=0,cw=0,ch=0; unsigned tex[4]={},fb[2]={},ubo=0,vao=0,pc=0,pf=0; int stride=0; std::vector<int> first[2]; int loc[8]={}; bool start(Hd&hd); void finish(Hd&hd); };
