// All backgrounds of the game as pictures and one page to look through them: lotc-remaster --backgrounds <folder>.
#pragma once
#include "res.h"
#include <functional>
struct GalleryOwn{std::string file,name,group;}; // a painting of New Game+: its name in plus.dat, what it shows, the heading it belongs under
struct GallerySum{int places=0,widened=0,closeups=0,drafts=0,own=0;std::string page;}; // page: empty when nothing could be written
GallerySum saveBackgrounds(const std::string&game,const std::string&out,const std::vector<GalleryOwn>&own,const std::function<const std::vector<u8>*(const std::string&)>&get,const std::function<std::string(const std::string&)>&tr,const std::function<void(const std::string&)>&told);
