// The filmed clouds of the old game. Its 256 colours could not hold thin smoke: a cloud has a hard rim there, dark where the background showed through it, and falls apart into loose dots at the end.
// Here each drawing gets back what it was made from: the smoke alone, and how much of the background is seen through it. Its shape, its colours and its place stay as they are.
#pragma once
#include "res.h"
struct SmokeShot{BitmapP b;int x=0,y=0;bool busy=false;/* somebody stands in it: the drawing stays as it is and only the cloud on top is made soft */bool flat=false;/* a mark on the ground, no cloud */};
struct SmokePic{int x=0,y=0,w=0,h=0;/* in the dots of the game */std::vector<u8> R;/* three times as large, RGBA */std::vector<u8> shell;/* the dots of the drawing that are no smoke */};
// reach: middle and half axes of the place where the cloud can be, when other things fly about as well; late: the moment it begins to fade; since: the moment from which its mark is on the ground.
std::vector<SmokePic> smokeOf(const std::vector<SmokeShot>&v,const SmokeShot&rest,const Bitmap&bg,const u8 pal[256][3],const float reach[4],int late,int since);
