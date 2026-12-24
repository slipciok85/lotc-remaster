// Sounds for scenes of the game that were drawn but never recorded. Each line names an animation (file, number), the frame at
// which something is seen to happen, the recording, its volume and speed, and how many seconds must pass before it is heard
// again: gestures that go round and round are not underlined every time. The recordings are sfx_an_*.mp3.
#pragma once
struct Cue{short lib,id,at;const char*snd;float vol,rate,rest;};
static const Cue CUES[]={
 // the rat in its hole: it gnaws, listens, then jumps at the hand
 {130,28070,0,"gnaw",.75f,1,0},{130,28070,33,"rat",.95f,1,0},
 // the prison
 {1,3683,9,"search",.7f,1,0},{1,3568,8,"search",.35f,1.1f,0},{1,3525,4,"search",.35f,1.1f,0},
 // the woods: snakes and a lizard
 {6,1760,3,"snake",.5f,1,5},{6,2295,3,"snake",.5f,.95f,5},{6,2242,3,"snake",.5f,1.05f,5},{6,1883,4,"snake",.4f,1.25f,6},{6,1840,8,"snake",.4f,1.2f,6},
 // the hounds at the gate
 {10,1047,1,"hound",.55f,1,9},{10,1906,1,"hound",.5f,.94f,9},{10,1575,1,"hound",.5f,1.05f,9},{10,1579,1,"hound",.6f,.88f,9},
 // the poles that catch the lightning
 {11,1963,2,"zap",.45f,1,4},{11,1289,2,"zap",.45f,1.08f,4},{11,2037,4,"zap",.95f,.95f,0},{11,2037,15,"flame",.4f,1.1f,0},{11,1000,11,"glass",.8f,1,0},
 {12,2099,12,"pond",.8f,1,0},{12,2500,1,"swish",.5f,1,0},
 // the rope ladder of the zeppelin
 {15,1635,22,"rope",.7f,1,0},{15,1635,29,"thud",.35f,1.1f,0},{15,1635,34,"rope",.55f,1.1f,0},
 {27,2302,9,"rope",.7f,1,0},{27,2302,21,"thud",.75f,1,0},{27,2302,30,"rope",.6f,1.1f,0},
 {27,2369,8,"rope",.7f,1,0},{27,2369,17,"swish",.5f,.8f,0},{27,2183,8,"rope",.7f,1,0},{27,2183,11,"thud",.4f,1.1f,0},{27,2183,15,"rope",.5f,1.1f,0},
 {22,3000,9,"rope",.7f,1,0},{22,3000,13,"swish",.45f,.8f,0},{22,2940,4,"rope",.7f,1,0},{22,2940,21,"thud",.3f,1.2f,0},
 // the ogres
 {17,2072,9,"thud",.5f,1,0},{17,3782,22,"flame",1.f,.72f,0},{17,3782,23,"clash",.5f,.7f,0},{17,3660,1,"eye",.8f,1,0},{17,3298,24,"bone",.3f,.85f,20},
 // snow
 {22,2698,12,"slide",.8f,1,0},{23,1124,1,"snow",.8f,1,0},{23,1124,14,"snow",.35f,1.2f,0},{23,1172,3,"snow",.4f,1.15f,0},
 // Drek'Thar stirs the fire, and a handful of powder flares up in it
 {28,1924,36,"flame",.25f,1.15f,0},{28,2229,14,"flame",.3f,1.1f,6},
 // the snow beasts
 {30,1891,2,"beast",.8f,1,0},{30,1891,8,"clash",.8f,1,0},{30,1891,10,"thud",.8f,.85f,0},{30,1891,13,"beast",.7f,.9f,0},
 {30,1957,1,"beast",.6f,1.06f,0},{30,1957,10,"clash",.9f,.95f,0},{30,2090,1,"beast",.7f,.94f,0},{30,2090,8,"clash",.8f,1,0},{30,2090,20,"beast",.7f,1.05f,0},
 {30,3299,8,"beast",.7f,1,0},{30,3299,27,"beast",.6f,.9f,0},{30,3299,50,"clash",.7f,1.05f,0},{30,3299,60,"beast",.6f,1.05f,0},{30,3299,63,"clash",.8f,1,0},{30,3299,77,"clash",.8f,.92f,0},{30,3299,86,"beast",.7f,.95f,0},
 {30,2194,1,"beast",.8f,.97f,4},
 // hot springs: the ice gives way
 {32,2347,0,"melt",.9f,1,0},{32,1345,5,"steam",.5f,1,7},{32,1415,5,"steam",.4f,1.1f,9},{32,1380,10,"steam",.5f,.9f,8},
 {42,1129,19,"wings",.4f,1,8},
 // Deathwing's mountain and what is inside of him
 {47,2237,2,"dragon",.8f,1,12},{50,2446,4,"moo",.5f,1,25},{51,1454,7,"flame",.25f,.8f,7},
 {53,1369,3,"valve",.4f,.9f,6},{53,1206,17,"burst",.95f,1,0},{53,1206,28,"splat",.8f,1,0},{53,1206,35,"thud",.7f,1,0},{53,1206,39,"splat",.8f,.93f,0},{53,1206,49,"thud",.45f,1.1f,0},
 // things taken in close-ups
 {105,28138,8,"spring",.8f,1,0},{105,28138,32,"thud",.25f,1.4f,0},{105,28138,40,"hatch",.85f,1,0},{105,28190,5,"snake",.5f,1.1f,0},{105,28190,23,"flame",.9f,1,0},
 {129,28149,13,"spear",.85f,1,0},{129,28184,12,"teeth",.8f,1,0},{129,28232,14,"shield",.85f,1,0},
};
