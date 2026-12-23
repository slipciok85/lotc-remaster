// OpenGL presentation: native-resolution effects, upscaling, particles and the vector UI layer.
#pragma once
#include "res.h"
#include <SDL.h>
struct Op{u64 tex;float x,y,w,h;int kind;float mk;u64 flow=0;float fr[4]={},ft=0;}; // HD drawing: 0 picture, 1 background seen through a hole, 2 translucent
struct Frame{int w=0,h=480;std::vector<u8> rgba;std::vector<u8> water;bool waterOn=false;float left=0;int flags=0;float hero[4]={-999,0,0,0};bool video=false,fill=false;float top=0;float vx=0;int cell=2,nPal=0;float pal[64][3]={};float time=0,fade=1;int nl=0,nc=0;float light[4][4]={},lcol[4][4]={},cast[6][4]={},foot[6][4]={},amb=1;bool ice=false;int nw=0,np=0;float wall[10][2]={},steps[6]={},prints[24][4]={};bool hd=false,vnet=false; u64 maskKey=0;int maskW=0,maskH=0,worldW=640;std::vector<u8> mask;float par[2]={},rain=0,snow=0,grade[3]={1,1,1}; // near parts and swaying parts, weather, light of the day
 int hdScale=3;std::vector<Op> ops;u64 bgTex=0;float bgRect[4]={},gain=1;}; // rgba alpha: 0 scenery, 64 interface, 128 blended, 160 scenery sprite, 255 character
struct Opts{int mode=0;bool wide=true,depth=false,alive=true,weather=true,soft=true,fx=true,shadows=true,reflect=true,parts=true,bloom=true,crt=false,smooth=true;float bright=1;};  // mode 0 original art, 1 pixel art, 2 HD
struct Gfx{ SDL_Window*win=nullptr;void*ctx=nullptr;int W=0,H=0,DW=0,ox=0;float vx=0,vy=0,vw=0,vh=0,scale=1; bool init(std::string&err,bool hidden,int w,int h); void size(); void present(const Frame&f,const Opts&o); void keep(); void still(bool last); /* a frame without the scene: black, or the kept picture */ void held(float a,float zoom=1,float cx=0,float cy=0); // the last scene, for soft changes
  void swap(); void quit();
  // UI in virtual 1080-line units
  float uix=0,uiy=0,uis=1; // drawing moved and scaled: x about uix, y*uis+uiy
  float uw()const{return W*1080.f/H;} void rect(float x,float y,float w,float h,u32 rgba,float r=0); float text(int font,float size,float x,float y,const std::string&s,u32 rgba,int align=0); float textW(int font,float size,const std::string&s); void image(int slot,float x,float y,float w,float h,u32 rgba=0xffffffff,bool smooth=true); void imageUV(int slot,float x,float y,float w,float h,float u0,float v0,float u1,float v1,u32 rgba=0xffffffff); void setImage(int slot,const u8*rgba,int w,int h); bool hasTex(u64 k);void putFlow(u64 k,int w,int h,const float*xy);void putTex(u64 k,int w,int h,const u8*rgba); void glow(float x,float y,float r,u32 rgba); void flush(); bool grab(std::vector<u8>&rgb); };
