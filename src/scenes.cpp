#include "scenes.h"
static const SceneFx T[]={
 {1,FX_FOG|FX_DUST,2,.1f,.8f,0,0},{2,FX_DUST|FX_RAYS,2,.2f,.5f,0,0},{3,FX_DUST,1,0,.1f,.1f,0},{4,FX_DUST,1,0,0,.6f,0},{5,FX_FOG,1,.5f,0,0,0},{6,FX_RAYS|FX_LEAVES,0,.35f,0,0,0},{7,FX_LEAVES,0,.4f,0,0,0},{8,FX_LEAVES|FX_RAYS,0,.4f,0,0,0},{9,FX_FOG,0,.8f,0,0,.1f},{10,FX_LEAVES,0,.5f,0,0,0},{11,FX_FOG,0,.9f,0,0,0},
 {12,FX_DUST,0,.5f,0,0,.2f,{{-13,440,10,420,47,416,90,424,107,440,90,456,47,464,0,460},{488,413,510,396,560,388,610,396,632,413,610,430,560,438,510,430},{463,296,480,286,513,282,545,287,563,296,545,306,513,310,480,306}}},
 {13,FX_DUST,1,.3f,0,0,0},{15,FX_DUST,0,.8f,0,0,0},{16,FX_DUST,0,.9f,0,0,0},{17,FX_EMBER|FX_HEAT,3,.1f,.2f,.8f,0},{18,FX_DUST,0,.6f,0,0,0},{19,FX_DUST|FX_EMBER,0,.7f,0,.3f,0},{20,FX_DUST|FX_RAYS,1,.2f,0,0,0},{21,FX_DUST,2,.4f,0,0,0},
 {22,FX_SNOW|FX_FOG,0,1,0,0,0},{23,FX_SNOW,0,1,0,0,0},{24,FX_SNOW,0,.9f,0,0,0},{25,FX_SNOW,0,.8f,0,0,0},{26,FX_SNOW,0,.8f,0,0,0},{27,FX_SNOW,0,.8f,0,0,0},{28,FX_EMBER,3,.2f,0,.9f,0},{29,FX_SNOW|FX_FOG,0,1,0,0,0},{30,FX_SNOW,1,.9f,0,0,0},
 {31,FX_FOG,4,.2f,1,0,.2f,{{173,150,430,150,420,230,300,262,160,240}}},{32,FX_FOG,4,.2f,1,0,.4f,{{173,240,320,245,440,262,430,310,455,360,500,420,470,480,200,480,190,420,250,350,170,310}}},
 {33,FX_RAYS|FX_LEAVES,0,.4f,0,0,0},{34,FX_LEAVES,0,.4f,0,0,0},{35,FX_DUST,3,.1f,.1f,.3f,0},{36,FX_DUST,2,0,0,.2f,0},{37,FX_EMBER|FX_HEAT,2,0,0,1,0},{38,FX_RAYS|FX_DUST,3,.3f,0,0,0},{39,FX_DUST,2,.1f,.2f,0,0},{40,0,0,.6f,0,0,.2f},
 {41,FX_EMBER|FX_HEAT,1,.4f,0,1,0},{42,FX_FOG|FX_FLIES,1,.5f,.2f,0,0},{43,FX_FOG|FX_FLIES,4,.1f,.6f,0,0},{44,FX_FOG,3,.1f,.6f,0,0},{45,FX_DUST|FX_FOG,3,.1f,.5f,0,0},{46,FX_FOG|FX_FLIES,0,.4f,.2f,0,.4f,{{330,240,620,245,560,420,430,450,330,400}}},
 {47,FX_FOG,0,.6f,0,0,.8f,{{300,60,560,45,700,110,860,150,820,200,560,230,330,235,290,150}}},{48,FX_EMBER|FX_HEAT,2,.4f,0,.4f,0},{49,FX_EMBER|FX_HEAT,3,.2f,0,.6f,0},{50,FX_EMBER|FX_HEAT,0,.6f,0,.6f,0},{51,FX_EMBER|FX_HEAT,0,.6f,0,.6f,0},{52,FX_EMBER|FX_DUST,3,.1f,0,.3f,0},
 {53,FX_FOG|FX_FLIES,4,.1f,.9f,0,.4f,{{0,420,270,400,600,330,1280,330,1280,470,200,480}}},{54,FX_FOG|FX_STARS,0,.7f,0,0,0},{55,FX_FOG,1,.4f,0,0,0},{56,FX_FOG,0,.6f,0,0,0},{57,FX_DUST|FX_EMBER,2,0,0,.4f,0}};
const SceneFx&sceneFx(int l){static const SceneFx z{};for(auto&s:T)if(s.lib==l)return s;return z;}
// Chosen by eye for each edge: 0-2 how strictly objects are left out, +4 no mirroring of distinct shapes, 9 leave dark.
int panelStyle(int l){ static const unsigned char S[58]={44,44,45,55,44,44,44,55,54,44,44,64,55,44,44,66,55,55,46,55,55,45,44,56,55,55,55,54,55,54,45,45,45,45,56,15,54,66,65,55,55,0,55,55,55,55,64,44,45,44,44,55,65,44,51,51,44,45};return l>0&&l<58?S[l]:44; }
// 0 both sides grow, -1 the left picture edge stays on the screen edge, 1 the right one does.
int sceneAnchor(int l){ switch(l){case 2:case 20:case 21:case 26:case 34:case 37:case 40:case 44:case 45:case 55:return -1;case 36:case 46:case 48:case 54:case 57:return 1;} return 0; }
