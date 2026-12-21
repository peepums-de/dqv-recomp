#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town magic menu: rura destination selection
// DQV (ov019 0x021772F8, vtable 0x02180204): the destinations are the
// places 1-20 whose flag is set; the spell is cast by main's usePartyMemberAction
struct TownMenu_MAGIC_MOVE : menu::MenuBase
{
    menu::MenuItem menuItem_;               /* 0x1C */
    CursorMoveGridLoop navigator_;          /* 0x80 */
    int isResult_;                          /* 0x8C */
    short moveTown_[20];                    /* 0x90 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void moveTown();
};

extern TownMenu_MAGIC_MOVE gTownMenu_MAGIC_MOVE;
