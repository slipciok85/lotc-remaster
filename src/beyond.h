// What happens beside the old picture. The narrow places go on to both sides in 16:9, so nobody may stop, vanish or turn up any more where they used to end.
#pragma once
#include "res.h"
// A part of a painted side that lies in front of whoever walks behind it: a wall beside a door, a rock. b: 255 where the painting is shown again, x and y in the measures of the old picture.
struct Cover{int lib,z,x,y;BitmapP b;};
const std::vector<Cover>&covers(int lib);
// A walk that begins (in) or ends at the old edge of a place and goes on beside it. side: -1 left, 1 right; most: so many columns from the old edge something hides him, 0: he goes on until he has left the screen.
struct Way{short lib,side,x,y;bool in;short most;};
const Way*wayAt(int lib,int x,int y,bool in);
// An animation in which somebody leaves the old picture, comes into it or is cut off at its edge, with the part that was missing. Nothing for all others.
Blob beyond(const Lib&l,int id,const Blob&b);
