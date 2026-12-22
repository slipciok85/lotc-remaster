// Videos in HD while they play: a small network (16 channels, 6 layers) that learned to imitate the large one used for pictures.
#pragma once
struct VidNet{ bool init(); void run(unsigned src,int w,int h,unsigned fbo); private: int st=0; unsigned pc=0,pf=0,ubo=0,vao=0,tex[2]={},fb[2]={}; int W=0,H=0,stride=0,loc[8]={}; };
