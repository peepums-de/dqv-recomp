#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town magic menu: target selection of a healing spell
// DQV (ov019 0x02177DE0, vtable 0x02180258): the caster, the spell and the
// target come from the player control; no cancel button
struct TownMenu_MAGIC_CHARSELECT : menu::MenuBase
{
    int isResult_;                          /* 0x1C */
    int openMessage_;                       /* 0x20 */
    int resultMes_[4];                      /* 0x24 */
    short magicID_;                         /* 0x34 */
    unsigned short updateHP_;               /* 0x36 */
    menu::MenuItem charaItem_;              /* 0x38 */
    CursorMoveGridLoop navigator_;          /* 0x9C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void useMagic();
    int unkfunc_dqv_ov019_02178234();       // the result of spells 0x7F and 0x80 (they close the menus)
};

extern TownMenu_MAGIC_CHARSELECT gTownMenu_MAGIC_CHARSELECT;
