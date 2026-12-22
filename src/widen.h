#pragma once
#include "res.h"
// Paints missing side panels for a 640-wide scene: returns indices of size (margin*2+w) x h, centre untouched.
std::vector<u8> widenScene(const std::vector<u8>&px,int w,int h,const u8 pal[256][3],int margin,int style=11);
