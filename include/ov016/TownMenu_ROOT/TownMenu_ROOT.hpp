#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town menu root
// DQV (ov019 0x02174B68, vtable 0x021800C0): no cancel button (the pad's
// cancel closes the menu), the talk command first, no abort
struct TownMenu_ROOT : menu::MenuBase
{
    enum MENU_LIST {
        ROOT_TALK = 0,
        ROOT_MAGIC = 1,
        ROOT_ITEM = 2,
        ROOT_SEARCH = 3,
        ROOT_STATUS = 4,
        ROOT_OPERATION = 5,
    };

    menu::MenuItem menuItem_;               /* 0x1C */
    CursorMoveGridLoop navigator_;          /* 0x80 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void executeCommand();
    void openMagicMenu();
};

extern TownMenu_ROOT gTownMenu_ROOT;
