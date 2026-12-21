#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town item menu: selection of the item slot of the receiving character
// DQV (ov019 0x0217117C, vtable 0x0217F020): no cancel or page buttons, one
// navigator (the bag is not a target here), the page passed to
// isEmptySlotSelected
struct TownMenuItemSelectTargetItem : menu::MenuBase
{
    menu::MenuItem menuItem_;               /* 0x1C */
    CursorMoveGridLoop navigator_;          /* 0x80 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int isEmptySlotSelected(int page);
};

extern TownMenuItemSelectTargetItem gTownMenuItemSelectTargetItem;
