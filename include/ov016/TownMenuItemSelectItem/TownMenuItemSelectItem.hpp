#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town item menu: item list of the selected character / bag
// DQV (ov019 0x021784DC, vtable 0x02180290): one list for the member or the
// bag. Opened from a counter (fromMateriel_ 1: the specialty desk), an item
// chosen is offered to the town as its specialty (a yes/no first).
struct TownMenuItemSelectItem : menu::MenuBase
{
    int fukuro_;                            /* 0x1C */ // the bag's list (the player control's activeFukuro_)
    int fromMateriel_;                      /* 0x20 */
    int message_;                           /* 0x24 */ // said by the talker before the next step (0: none)
    short specialty_;                       /* 0x28 */ // the town's specialty
    short itemID_;                          /* 0x2A */
    char mode_;                             /* 0x2C */ // 1: the yes/no to give, 2: the message before the window closes
    menu::MenuItem menuItem_;               /* 0x30 */
    CursorMoveGridLoop navigator_;          /* 0x94 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void giveSpecialty();
    void messageOk();
    void messageCancel();
};

extern TownMenuItemSelectItem gTownMenuItemSelectItem;
