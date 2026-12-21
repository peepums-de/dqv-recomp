#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town item menu: selection of the character whose items are shown
// DQV (ov019 0x02178250, vtable 0x02180274): no cancel button; also opened
// from a shop or counter (fromMateriel_ 1: cancel closes the materiel
// window); the bag's cursor is kept in data_020ef2f0.unk_40
struct TownMenuItemSelectChara : menu::MenuBase
{
    int fromMateriel_;                      /* 0x1C */
    int closeMenuMessage_;                  /* 0x20 */
    unsigned char charaCount_;              /* 0x24 */
    menu::MenuItem menuItem_;               /* 0x28 */
    CursorMoveGridLoop navigator_;          /* 0x8C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void unkfunc_dqv_ov019_02178480();      // the cursor on the member's first item that is not equipped
};

extern TownMenuItemSelectChara gTownMenuItemSelectChara;
