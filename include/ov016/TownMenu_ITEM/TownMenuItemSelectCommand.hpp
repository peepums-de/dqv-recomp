#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town item menu: command selection for an item (use, give, throw, equip, show)
// DQV (ov019 0x0216F494, vtable 0x0217EF94): no cancel button; using an
// item with no target opens its own menu (DqvItemUseMenu), equipping
// equips at once, throwing asks here (mode_); useTarotCards and the
// result messages are gone
struct TownMenuItemSelectCommand : menu::MenuBase
{
    short itemID_;                          /* 0x1C */
    short activeChara_;                     /* 0x1E */
    char commandFlag_;                      /* 0x20 */
    char mode_;                             /* 0x21  the throw question: 0 throw, 1 ask again, 2 no, 3 none */
    menu::MenuItem menuItem_;               /* 0x24 */
    CursorMoveGridLoop navigator_;          /* 0x88 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void judgeUseItem();
    void judgeEquipItem();
    void setItemShowAction();
    void judgeThrowItem();
    int getCommandCount();
    void openItemListOrCharaSelect();
    int unkfunc_dqv_ov019_0216fba8();       // 1 (and a message) while 0x020D432C's flag 0x82 is set without 0x84
};

extern TownMenuItemSelectCommand gTownMenuItemSelectCommand;
