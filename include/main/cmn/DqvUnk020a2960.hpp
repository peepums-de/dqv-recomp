#pragma once
#include <globaldefs.h>
#include "main/dss/Sprite2D.hpp"

// DQV: a singleton (a static in getSingleton, at 0x020A2960) holding one
// MenuSprite: FieldSystem::draw draws it, FieldSystem::terminate and
// TownSystem::terminate unload it; not named yet
struct DqvUnk020a2960 {
    MenuSprite sprite_;                         // 0x00

    static DqvUnk020a2960* getSingleton();
    DqvUnk020a2960();
    ~DqvUnk020a2960();
    void unload();                              // if loaded
    void draw();                                // if loaded
};
