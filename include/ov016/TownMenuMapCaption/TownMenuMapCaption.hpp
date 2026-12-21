#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

struct TownMenuMapCaption : menu::MenuBase {
    int captionType_;     /* 0 = hidden, 1/2 = shown message */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void unkfunc_02178aa8(int flag);
};

extern TownMenuMapCaption gUnkTownMenu_02178a58;
extern TownMenuMapCaption data_ov019_02182f0c;   // ov019's (the world map's Y shows it)
