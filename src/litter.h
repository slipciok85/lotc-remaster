// Small things that lie about in a place and give way under the hero's feet: what lies where, how each kind behaves, and its picture (drawn here, no art files).
#pragma once
#include <cstdint>
#include <string>
#include <vector>
struct LitterKind{ char k; float r,light,bounce,drag; int snd; bool round; float mat[3]; }; // size, 0 falls like a stone .. 1 flutters, how much of a fall comes back, how fast it stops, its sound (Audio::tone), rolls, colour in plain light
const LitterKind&litterKind(char k);
const char*litterAt(int place); // one letter for each kind that lies there; empty: nothing
const char*litterAt(const std::string&scene); // the places of New Game+
struct LitterPic{ int w=0,h=0; float half=0; std::vector<uint8_t> px; }; // a square of 2*half dots, straight alpha
LitterPic litterPic(char k,uint32_t seed,float angle,float flip,float size,int res,const float*rgb); // res: pixels for one dot of the game
