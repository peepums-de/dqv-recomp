#pragma once
#include <globaldefs.h>

extern int g_gameRegion;                       // language

int getGameRegion();                         // language
int unkfunc_dqv_020464e8();                  // DQV: the ROM's region: 1 Japan, 2 America, 3 Europe
void getDefaultTownName(char* dst, int size, int id);     // system name 1-3

// DQV: the ROM's region and its wireless game name and GGID (src/main/dss/GameRegion.cpp)
struct GameRegion {
    static const char* s_gameName;              // "yv5p" in Europe
    static int s_ggid;
    static int s_region;                        // 1 Japan, 2 America, 3 Europe

    GameRegion();
    static void setup();
    static int getGGID();
};
extern GameRegion g_GameRegion;
