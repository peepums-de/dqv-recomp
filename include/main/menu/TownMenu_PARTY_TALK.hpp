#pragma once
#include "main/text/TextAPI.hpp"
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"

struct TownStageManager;

// DQV (ov019 0x02174334, vtable 0x021800A4)
struct TownMenu_PARTY_TALK : menu::MenuBase
{
    char talkState_;                            /* 0x1C */

    virtual void menuSetup();
    virtual void menuDraw() {}
    virtual void menuExecute() {}
    virtual void menuUpdate();
    void setItemMacro();                        // DQV: in DQIV's setLeaderMacro's place
};

extern TownMenu_PARTY_TALK gTownMenu_PARTY_TALK;

extern "C" {
}
