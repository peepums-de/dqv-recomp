#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town magic menu: caster and spell selection
// DQV (ov019 0x0217766C, vtable 0x02180220): the caster only; the spells
// are DqvMagicSpellMenu's
struct TownMenu_MAGIC_ROOT : menu::MenuBase
{
    menu::MenuItem charaItem_;              /* 0x1C */
    CursorMoveGridLoop charaNavigator_;     /* 0x80 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern TownMenu_MAGIC_ROOT gTownMenu_MAGIC_ROOT;
