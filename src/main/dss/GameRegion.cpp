// Dragon Quest V: not in DQIV. The ROM's region (3, Europe) and, from it, the
// wireless game name and GGID
#include "main/dss/UnkLanguage.hpp"

#pragma dont_reuse_strings on

GameRegion g_GameRegion;
const char* GameRegion::s_gameName = "----";
int GameRegion::s_ggid;
int GameRegion::s_region;

ARM GameRegion::GameRegion()
{
    s_region = 3;
    setup();
}

ARM int unkfunc_dqv_020464e8()
{
    return GameRegion::s_region;
}

ARM void GameRegion::setup()
{
    switch (s_region) {
    case 1:
        s_gameName = "yv5j";
        s_ggid = 0x998;
        break;
    case 2:
        s_gameName = "yv5e";
        s_ggid = 0x400779;
        break;
    case 3:
        s_gameName = "yv5p";
        s_ggid = 0x8002ac;
        break;
    default:
        s_gameName = "----";
        s_ggid = 0;
        break;
    }
}

ARM int GameRegion::getGGID()
{
    return s_ggid;
}
