#pragma once
#include "res.h"
#include <functional>
// Missing side panels for a 640-wide scene. A plan says which piece of the picture (shifted or mirrored) goes where, in 2x2 cells
// counted from the edge; plans for the game's scenes are computed offline (tools/panels.cpp) and hold no picture data.
struct PanelLab{int sx,sy;bool mir;};
struct PanelRect{int x0,y0,x1,y1;}; // counted from the edge being extended
struct PanelMap{int m=0,h=0,donor=0;std::vector<PanelLab> L;std::vector<u8> lab;};
PanelMap planPanel(const std::vector<u8>&px,int w,int h,const u8 pal[256][3],int margin,int side,int style,const std::vector<u8>*donor=nullptr,const std::vector<PanelRect>*avoid=nullptr); // slow
std::vector<u8> paintPanels(const std::vector<u8>&px,int w,int h,const u8 pal[256][3],int margin,const PanelMap*side[2],const std::vector<u8>*donor=nullptr); // (margin*2+w) x h
u64 sceneKey(const std::vector<u8>&px,int w,int h);
const PanelMap*storedPanel(u64 key,int side);
void readPlans(const u8*p,u32 n,const std::function<void(int lib,int side,u64 key,PanelMap&)>&f);
std::vector<u8> sheetSides(const std::vector<u8>&px,int w,int h,int margin); // the same layout: the plain ground beside a sheet goes on
