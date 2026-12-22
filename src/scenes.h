#pragma once
#include <vector>
enum{FX_SNOW=1,FX_EMBER=2,FX_FOG=4,FX_RAYS=8,FX_DUST=16,FX_FLIES=32,FX_HEAT=64,FX_LEAVES=128,FX_STARS=256};
struct SceneFx{int lib,flags,room;float wind,drip,fire,water;std::vector<std::vector<int>> pools;};  // pools: polygons in world pixels
const SceneFx&sceneFx(int lib);
int panelStyle(int lib); // how strictly each side panel avoids repeating objects (right*10+left)
int sceneAnchor(int lib);
struct SceneLight{int lib,x,y;float power;int radius;float rgb[3];int fire;};
int sceneLights(int lib,const SceneLight**out); // at most 4
const std::vector<int>&sceneWall(int lib); bool sceneSteps(int lib,float*six);
