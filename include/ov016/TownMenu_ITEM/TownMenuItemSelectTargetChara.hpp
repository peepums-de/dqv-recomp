#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town item menu: selection of the character an item is given to
// DQV (ov019 0x02170FF0, vtable 0x0217F004): no cancel button, the screen
// reads the player control itself
struct TownMenuItemSelectTargetChara : menu::MenuBase
{
    unsigned char charaCount_;              /* 0x1C */
    menu::MenuItem menuItem_;               /* 0x20 */
    CursorMoveGridLoop navigator_;          /* 0x84 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern TownMenuItemSelectTargetChara gTownMenuItemSelectTargetChara;
