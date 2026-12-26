// Sounds for scenes of the game that were drawn but never recorded. Each line names an animation (file, number), the frame at
// which something is seen to happen, the recording, its volume and speed, and how many seconds must pass before it is heard
// again: gestures that go round and round are not underlined every time. The recordings are sfx_an_*.mp3.
#pragma once
struct Cue{short lib,id,at;const char*snd;float vol,rate,rest;};
static const Cue CUES[]={
 // the guard that lies in the cell: a kick, two slaps in the face
 {1,3569,6,"swish",.5f,.9f,0},{1,3569,9,"kick",.75f,1,0},{1,3621,10,"slap",.9f,1,0},{1,3621,21,"slap",1.f,.92f,0},
 // the pencil as a toothpick; the coat of arms torn in two
 {3,1565,18,"teeth",.35f,1.25f,0},{3,1565,27,"teeth",.35f,1.4f,0},{3,1565,36,"swish",.6f,1.15f,0},{3,1618,6,"rip",1.f,1,0},{3,1618,26,"rip",1.f,.92f,0},{3,1618,36,"search",.5f,1.1f,0},
 // the rat in its hole: it gnaws, listens, then jumps at the hand
 {130,28070,0,"gnaw",1.1f,1,0},{130,28070,33,"rat",.8f,1,0},
 // the prison
 {1,3683,9,"search",1.1f,1,0},{1,3568,8,"search",.55f,1.1f,0},{1,3525,4,"search",.55f,1.1f,0},
 // the pile of garbage in the cell: he digs in it and throws back what he has found
 {1,3889,9,"dig",1.2f,1.03f,0},{1,3889,12,"flies",.45f,1,0},{1,3889,60,"teeth",.75f,.8f,0},{1,1000,9,"dig",1.2f,1,0},{1,1000,12,"flies",.45f,1.05f,0},{1,1000,41,"thud",.4f,1.3f,0},{1,1000,46,"dig",.7f,1.08f,0},{1,1000,74,"teeth",.75f,.8f,0},{1,3980,9,"dig",1.2f,1,0},{1,3980,11,"flies",.45f,1.1f,0},{1,3980,44,"rip",1.2f,1,0},{1,3980,54,"swish",.63f,1,0},{1,4014,9,"dig",1.2f,.97f,0},{1,4014,11,"flies",.45f,1.1f,0},{1,4014,56,"glass",.7f,1,0},{1,4014,57,"teeth",.50f,.8f,0},{1,4031,9,"dig",1.2f,1,0},{1,4031,28,"flies",1.f,1,0},
 // the woods: snakes and a lizard
 {6,1760,3,"snake",1.60f,1,5},{6,2295,3,"snake",1.60f,.95f,5},{6,2242,3,"snake",1.60f,1.05f,5},{6,1883,4,"snake",1.28f,1.25f,6},{6,1840,8,"snake",1.28f,1.2f,6},
 // the hounds at the gate
 {10,1047,1,"hound",.55f,1,9},{10,1906,1,"hound",.5f,.94f,9},{10,1575,1,"hound",.5f,1.05f,9},{10,1579,1,"hound",.6f,.88f,9},
 // the poles that catch the lightning
 {11,1963,2,"zap",.45f,1,4},{11,1289,2,"zap",.45f,1.08f,4},{11,2037,4,"zap",.95f,.95f,0},{11,2037,15,"flame",.4f,1.1f,0},{11,1000,11,"glass",.8f,1,0},
 {12,2099,12,"pond",.8f,1,0},{12,2500,1,"swish",.70f,1,0},
 // the rope ladder of the zeppelin
 {15,1635,22,"rope",1.19f,1,0},{15,1635,29,"thud",.35f,1.1f,0},{15,1635,34,"rope",.94f,1.1f,0},
 {27,2302,9,"rope",1.19f,1,0},{27,2302,21,"thud",.75f,1,0},{27,2302,30,"rope",1.02f,1.1f,0},
 {27,2369,8,"rope",1.19f,1,0},{27,2369,17,"swish",.70f,.8f,0},{27,2183,8,"rope",1.19f,1,0},{27,2183,11,"thud",.4f,1.1f,0},{27,2183,15,"rope",.85f,1.1f,0},
 {22,3000,9,"rope",1.19f,1,0},{22,3000,13,"swish",.63f,.8f,0},{22,2940,4,"rope",1.19f,1,0},{22,2940,21,"thud",.3f,1.2f,0},
 // the ogres
 // small things that passed in silence: vermin on the walls, guards who shift their weight, a pig, men who drink, birds, ropes, lightning far away. The last number is the rest before the same sound comes again
 {1,2933,1,"skitter",.45f,1.1f,2},{1,2962,2,"skitter",.45f,1.2f,2},{2,1855,2,"skitter",.45f,1.1f,2},{20,1279,1,"skitter",.5f,1,2},{20,3711,1,"skitter",.5f,.95f,2},{20,3710,1,"skitter",.45f,1.15f,2},{25,2113,3,"skitter",.45f,.85f,3},{42,2463,3,"skitter",.45f,.9f,3},
 {1,4113,5,"swish",.8f,1,0},{5,2917,2,"armor",.4f,1,6},{5,2908,2,"armor",.35f,.92f,6},{5,2862,2,"armor",.25f,1.1f,8},{5,3005,2,"armor",.25f,1.05f,8},{34,2690,5,"armor",.55f,.95f,5},{34,2691,6,"swish",.8f,.9f,5},{34,2694,8,"armor",.6f,.85f,5},{34,2696,4,"armor",.4f,1,6},
 {19,1021,8,"pig",.55f,1,6},{19,3208,3,"pig",.5f,.9f,6},{19,3100,7,"gulp",.5f,1,8},{19,3110,9,"gulp",.45f,.88f,8},
 {7,1121,2,"zap",.35f,1.2f,3},{11,1319,2,"zap",.5f,1.05f,3},{10,1000,5,"hound",.55f,1.05f,5},{10,2364,5,"hound",.55f,.9f,5},{10,2357,7,"hound",.4f,.8f,6},{13,4847,2,"wings",1.4f,1.1f,2},
 {38,2522,4,"wings",1.6f,.9f,4},{46,3389,2,"wings",1.4f,1,4},{46,3220,14,"rope",1.2f,1,0},{46,3220,22,"swish",1.f,.85f,0},{47,1626,3,"rope",1.f,1,0},{47,2576,3,"rope",1.f,.95f,0},{47,2392,10,"bone",1.f,1.1f,0},{47,2392,26,"bone",1.f,1.f,0},{47,2370,6,"search",.9f,1,0},
 {44,2152,3,"eye",.7f,.9f,0},{53,1721,2,"splat",.5f,.9f,4},{53,1825,1,"splat",.4f,1.1f,4},
 // found by playing the whole way and listening for silence: the fall from the rope ladder, the chest dug out of the sand, gryphons, vultures, marsh gas, a scroll
 {15,1727,3,"rope",1.1f,1,0},{15,1727,8,"rope",.9f,1.12f,0},{15,1727,17,"swish",.8f,.85f,0},{15,1727,20,"thud",.75f,.85f,0},{15,1727,22,"dig",.5f,.9f,0},{15,1727,30,"rope",1.1f,.85f,0},{15,1727,45,"rope",1.f,1.05f,0},{15,1727,49,"swish",.6f,.95f,0},
 {15,2767,0,"skitter",.5f,1,0},{15,2411,6,"snake",.7f,1.1f,8},{15,2103,1,"wings",1.2f,.85f,5},{15,2104,1,"gryphon",.35f,1.45f,14},{46,3312,5,"wings",1.f,.8f,5},{46,3312,24,"gryphon",.4f,1.3f,10},{9,2271,2,"wings",.7f,1,4},{9,2324,2,"wings",.7f,1.05f,4},
 {47,2271,13,"sand",1.1f,1,0},{47,2271,17,"swish",.5f,1.1f,0},{47,2271,22,"sand",1.1f,.94f,0},{47,2271,26,"swish",.5f,1.05f,0},{47,2271,31,"sand",1.1f,1.05f,0},{47,2271,35,"swish",.5f,1.1f,0},{47,2271,38,"sand",.6f,1.2f,0},{47,2271,44,"thud",.45f,1.15f,0},
 {47,2574,6,"rope",1.f,.95f,0},{47,2574,11,"rope",1.1f,1.05f,0},{47,2574,23,"rope",.8f,.9f,0},{47,2574,50,"swish",.8f,.9f,0},{47,2574,53,"rope",1.f,1.1f,0},{47,2236,4,"dragon",.6f,1.08f,12},{47,2238,2,"dragon",.7f,.95f,12},
 {46,1727,6,"bubble",.75f,1,5},{46,1728,4,"bubble",.6f,1.15f,5},
 {38,2463,3,"gryphon",.8f,1,4},{38,2463,7,"wings",1.3f,.8f,0},{38,2553,4,"gryphon",.85f,.94f,4},{38,2539,4,"gryphon",.35f,.85f,12},{38,2505,4,"gryphon",.3f,1.1f,12},{38,2482,6,"gryphon",.3f,1.05f,12},
 {28,2183,6,"scroll",.6f,1,6},{28,1965,20,"scroll",.4f,1.05f,14},{31,2805,3,"icicle",1.6f,.95f,45},{31,2919,4,"swish",.6f,1,0},
 // five sounds that the scripts ask for and the files do not have: the spell of the ogre, and the beast that lies senseless in the ice tomb
 {17,3624,35,"zap",.75f,.9f,0},{17,3624,43,"slide",.45f,1.1f,0},{31,2972,2,"snore",.40f,1.f,0},{31,2936,2,"snore",.42f,.88f,0},{31,2923,2,"snore",.40f,1.07f,0},{31,2959,2,"snore",.42f,.94f,0},
 {17,2072,9,"thud",.5f,1,0},{17,3782,22,"flame",1.f,.72f,0},{17,3782,23,"clash",.5f,.7f,0},{17,3660,1,"eye",.96f,1,0},{17,3298,24,"bone",.45f,.85f,20},
 // snow
 {22,2698,12,"slide",.8f,1,0},{23,1124,1,"snow",.8f,1,0},{23,1124,14,"snow",.35f,1.2f,0},{23,1172,3,"snow",.4f,1.15f,0},
 // Drek'Thar stirs the fire, and a handful of powder flares up in it
 {28,1924,36,"flame",.25f,1.15f,0},{28,2229,14,"flame",.3f,1.1f,6},
 // the snow beasts
 {30,1891,2,"beast",.8f,1,0},{30,1891,8,"clash",.8f,1,0},{30,1891,10,"thud",.8f,.85f,0},{30,1891,13,"beast",.7f,.9f,0},
 {30,1957,1,"beast",.6f,1.06f,0},{30,1957,10,"clash",.9f,.95f,0},{30,2090,1,"beast",.7f,.94f,0},{30,2090,8,"clash",.8f,1,0},{30,2090,20,"beast",.7f,1.05f,0},
 {30,3299,8,"beast",.7f,1,0},{30,3299,27,"beast",.6f,.9f,0},{30,3299,50,"clash",.7f,1.05f,0},{30,3299,60,"beast",.6f,1.05f,0},{30,3299,63,"clash",.8f,1,0},{30,3299,77,"clash",.8f,.92f,0},{30,3299,86,"beast",.7f,.95f,0},
 {29,2695,8,"beast",.5f,.95f,0},{29,2695,16,"beast",.6f,1.06f,0},{29,2695,38,"beast",.45f,1.f,0},{29,2695,50,"clash",.45f,1.05f,0},{29,2695,52,"beast",.65f,.94f,0},{29,2695,62,"thud",.6f,.85f,0},{29,2695,64,"clash",.5f,.9f,0},{29,2695,74,"beast",.55f,1.05f,0},{29,2695,78,"thud",.5f,.95f,0},{29,2695,92,"beast",.6f,.98f,0},{29,2695,102,"clash",.4f,1.f,0},
 {29,3040,8,"beast",.5f,.95f,0},{29,3040,16,"beast",.6f,1.06f,0},{29,3040,38,"beast",.45f,1.f,0},{29,3040,50,"clash",.45f,1.05f,0},{29,3040,52,"beast",.65f,.94f,0},{29,3040,62,"thud",.6f,.85f,0},{29,3040,64,"clash",.5f,.9f,0},{29,3040,74,"beast",.55f,1.05f,0},{29,3040,78,"thud",.5f,.95f,0},{29,3040,92,"beast",.6f,.98f,0},{29,3040,102,"clash",.4f,1.f,0},
 {29,2061,2,"beast",.45f,.95f,0},{29,2061,21,"beast",.7f,1,0},{29,2061,28,"thud",.5f,1,0},{29,2061,31,"thud",.6f,.85f,0},{29,2061,37,"beast",.5f,1.06f,0},{29,2061,38,"clash",.8f,.95f,0},{29,2061,40,"thud",.55f,.9f,0},
 // The runaway flying chicken over the peak: the game has nine recordings of its cackle and plays two. Each flight now has the one
 // that was made to its length (@: a recording of the game itself, by number).
 {51,1572,0,"@1578",1,1,0},{51,1548,0,"@1579",1,1,0},{51,1549,0,"@1580",1,1,0},{51,1573,0,"@1581",1,1,0},{51,1550,0,"@1583",1,1,0},{51,1555,0,"@1584",1,1,0},{51,1553,0,"@1585",1,1,0},{51,1570,0,"@1584",1,1,0},{51,1571,0,"@1580",1,1,0},
 // Thrall turns away for a private matter (one of the gestures that were left out)
 {209,14629,18,"stream",.5f,1,0},{209,14630,18,"stream",.5f,1,0},{210,14629,18,"stream",.5f,1,0},{210,14630,18,"stream",.5f,1,0},
 {30,2194,1,"beast",.8f,.97f,4},
 // hot springs: the ice gives way
 {32,2347,0,"melt",1.26f,1,0},{32,1345,5,"steam",1.20f,1,7},{32,1415,5,"steam",.96f,1.1f,9},{32,1380,10,"steam",1.20f,.9f,8},
 {42,1129,19,"wings",.92f,1,8},
 // Deathwing's mountain and what is inside of him
 {47,2237,2,"dragon",.8f,1,12},{50,2446,4,"moo",.5f,1,25},{51,1454,7,"flame",.25f,.8f,7},
 {53,1369,3,"valve",.80f,.9f,6},{53,1206,17,"burst",.95f,1,0},{53,1206,28,"splat",.8f,1,0},{53,1206,35,"thud",.7f,1,0},{53,1206,39,"splat",.8f,.93f,0},{53,1206,49,"thud",.45f,1.1f,0},
 // things taken in close-ups
 {105,28138,8,"spring",.8f,1,0},{105,28138,32,"thud",.25f,1.4f,0},{105,28138,40,"hatch",.85f,1,0},{105,28190,5,"snake",1.60f,1.1f,0},{105,28190,23,"flame",.9f,1,0},
 {129,28149,13,"spear",.85f,1,0},{129,28184,12,"teeth",1.00f,1,0},{129,28232,14,"shield",.85f,1,0},
};
// The same for the three short films of the last shot, which are partly silent: film, second.
struct FilmCue{short film;float at;const char*snd;float vol,rate;};
static const FilmCue FILMCUES[]={{251,.35f,"rope",.35f,1.25f},{251,5.45f,"search",.5f,1},{251,5.9f,"shield",.35f,.9f},{251,7.35f,"thud",.45f,1.2f},{251,7.38f,"glass",.12f,.8f},
 {252,.35f,"rope",.35f,1.25f},{252,1.6f,"rope",.3f,1.4f},{252,3.9f,"stream",.35f,.8f},{252,5.4f,"stream",.25f,.7f},{253,.35f,"rope",.35f,1.25f}};
