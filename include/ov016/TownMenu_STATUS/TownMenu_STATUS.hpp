#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// character status pages of the town menu
// DQV (ov019 0x021789CC, vtable 0x021802AC): one page number for a member
// (0 status, 1 spells) and for the bag's entry (2 gold, 3 and 4 the
// party); the member is the player control's; no cancel button
struct TownMenu_STATUS : menu::MenuBase
{
    char page_;                         /* 0x1C */
    CursorMoveGridLoop navigator_;      /* 0x20 */
    menu::MenuItem menuItem_;           /* 0x2C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void updateSelectSound();
};

extern TownMenu_STATUS gTownMenu_STATUS;
