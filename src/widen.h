#pragma once
#include "res.h"
#include <functional>
#include <atomic>
#include <string>
// Missing side panels for a 640-wide scene. A plan says which piece of the picture (shifted or mirrored) goes where, in 2x2 cells
// counted from the edge; plans for the game's scenes are computed offline (tools/panels.cpp) and hold no picture data.
struct PanelLab{int sx,sy;bool mir;};
struct PanelRect{int x0,y0,x1,y1;}; // counted from the edge being extended
constexpr int PANEL_OV=48; // a woven side may replace so many columns of the old picture beside its edge, where that hides the seam
struct PanelMap{int m=0,h=0,donor=0;bool woven(int M)const{return m==(M+1)/2+PANEL_OV/2;}std::vector<PanelLab> L;std::vector<u8> lab;};
PanelMap planPanel(const std::vector<u8>&px,int w,int h,const u8 pal[256][3],int margin,int side,int style,const std::vector<u8>*donor=nullptr,const std::vector<PanelRect>*avoid=nullptr); // slow
std::vector<u8> paintPanels(const std::vector<u8>&px,int w,int h,const u8 pal[256][3],int margin,const PanelMap*side[2],const std::vector<u8>*donor=nullptr); // (margin*2+w) x h
u64 sceneKey(const std::vector<u8>&px,int w,int h);
const PanelMap*storedPanel(u64 key,int side);
void readPlans(const u8*p,u32 n,const std::function<void(int lib,int side,u64 key,PanelMap&)>&f);
// A place of 640 columns together with its painted sides, always in the measures of 16:9 (107 columns on each side, or 214 on one). Its number for the store of HD pictures
// comes from the painting and the plan, not from the finished dots. l and r: how many columns were added.
// Whether the places are shown with their painted sides now; the store of HD pictures makes ahead what will be seen. A narrower screen than 840 columns has no room for the castle yard, whose ram stands at the far edge.
extern std::atomic<int> sidesW; bool sidesSeen(int lib);
BitmapP wideScene(const BitmapP&b,int lib,const u8 pal[256][3],int&l,int&r);
std::vector<u8> sheetSides(const std::vector<u8>&px,int w,int h,int margin,const u8 pal[256][3],bool rough); // the same layout: the plain ground beside a sheet goes on
u8 noteDot(const Bitmap&poster,int x,int y); // the lower half of the long poster as a sheet of its own, 276 columns wide
inline bool sheetPlain(int lib){return lib==14||(lib>=104&&lib<=120);} // of the sheets, those that lie on such a ground
// The same with own paintings instead of a plan (sides.cpp). null: there is none for this place. an: see sceneAnchor.
void sidesLoad(const std::function<const std::vector<u8>*(const std::string&)>&get);
BitmapP paintedScene(const BitmapP&b,u64 key,int lib,const u8 pal[256][3],int an);
BitmapP wideSheet(const BitmapP&b,int lib,const u8 pal[256][3],int&l); // a sheet or a board that has painted sides, together with them
std::vector<u8> paintedSheet(const BitmapP&b,int lib,const u8 pal[256][3],int margin); // the same layout: a sheet or a board with its own painted sides; empty when there are none
BitmapP edgeMend(const BitmapP&b,int lib,int&dx,int&dy);
