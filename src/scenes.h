#pragma once
#include <vector>
#include <utility>
enum{FX_SNOW=1,FX_EMBER=2,FX_FOG=4,FX_RAYS=8,FX_DUST=16,FX_FLIES=32,FX_HEAT=64,FX_LEAVES=128,FX_STARS=256};
struct SceneFx{int lib,flags,room;float wind,drip,fire,water;std::vector<std::vector<int>> pools;};  // pools: polygons in world pixels
const SceneFx&sceneFx(int lib);
int panelStyle(int lib); // how strictly each side panel avoids repeating objects (right*10+left)
bool sheetPage(int lib); /* a sheet to be read: always shown whole */ int sceneAnchor(int lib); int fillTop(int lib,int most); /* where the camera stands at first when a picture fills the width */ const char*sceneName(int lib);
const std::vector<std::pair<int,std::vector<short>>>&sceneWet();
int sceneGround(int lib); // what the hero walks on: 0 stone, 1 grass, 2 gravel, 3 wood, 4 snow, 5 ice, 6 water, 7 coins
struct ScenePlace{float birds,crickets,rumble,camp;}; ScenePlace scenePlace(int lib);
struct SceneLight{int lib,x,y;float power;int radius;float rgb[3];int fire;};
int figureLights(int l,const SceneLight**o); int sceneLights(int lib,const SceneLight**out); // at most 4
// The ground of a place, outlined by hand in world pixels: shadows lie only here. add 1 ground, 0 a thing standing on it.
struct SceneFloor{int lib,add;std::vector<int> poly;}; const std::vector<SceneFloor>&sceneFloor(); bool sceneClimb(int lib); // whether shadows climb what rises behind the ground (a wall), or end there (a cliff, the sky)
const std::vector<int>&sceneWall(int lib); bool sceneSteps(int lib,float*six);

// Parts of a picture that lie in front (they pass by faster when the camera moves) or that the wind moves. Marked by hand, in world pixels.
struct ScenePart{int lib;float front,sway;std::vector<int> poly;}; // front 0..1, sway in pixels
const std::vector<ScenePart>&sceneParts(); int sceneSky(int lib); // bit 1: it can rain here, bit 2: the light of the day changes
