#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQV (ov019 0x021777E8, vtable 0x0218023C; the name is ours): the caster's
// spells in town (DQIV's TownMenu_MAGIC_ROOT did the caster and the spells)
struct DqvMagicSpellMenu : menu::MenuBase
{
    int isResult_;                          /* 0x1C */
    short magicID_;                         /* 0x20 */
    char targetCount_;                      /* 0x22 */
    char soundCount_;                       /* 0x23 */
    menu::MenuItem magicItem_;              /* 0x24 */
    CursorMoveGridLoop magicNavigator_;     /* 0x88 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void judgeMagic();
    void openWarpTownSelect();
    void useMagicNoTarget();
    int applyFieldMagicEffect();
    void startScriptAction();               // a script takes the spell over (inline)
};

extern DqvMagicSpellMenu data_ov019_02183490;
