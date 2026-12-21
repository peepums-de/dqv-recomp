// The names of the game's 3D textures, from its loaded models (texnames.cpp)
#pragma once
#include "rt.h"

namespace texnames {
enum Kind { UNKNOWN, OTHER, WATER, WATER_SPARKLE, BRIDGE };  // BRIDGE: hashi (hsi01..)
void rescan();  // reads every model set in main RAM again
Kind kind(u32 texparam, u32 pltt);  // UNKNOWN: in no model set as of the last scan
const char* name(u32 texparam, u32 pltt);   // "" when unknown
const char* model(u32 texparam, u32 pltt);  // the model that uses it
}  // namespace texnames
