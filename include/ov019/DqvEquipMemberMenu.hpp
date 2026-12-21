#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQV (ov019 0x02175D10, vtable 0x02180114; the name is ours): picks the
// member whose equipment the operation menu's equip command changes
struct DqvEquipMemberMenu : menu::MenuBase
{
    menu::MenuItem menuItem_;               /* 0x1C */
    CursorMoveGridLoop navigator_;          /* 0x80 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern DqvEquipMemberMenu data_ov019_021831c0;
