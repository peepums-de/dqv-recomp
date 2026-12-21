#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// tactics page of the town operation menu
// DQV (ov019 0x0217700C, vtable 0x021801E8): the cursors are the items'
// own (no activeChara_ or activeTactics_), one navigator, no cancel button
struct TownMenu_OPERATION_TACTICS : menu::MenuBase
{
    char chara_[10];                        /* 0x1C */
    unsigned char mode_;                    /* 0x26 */
    unsigned char prevMode_;                /* 0x27 */
    unsigned char charaCount_;              /* 0x28 */
    menu::MenuItem tacticsItem_;            /* 0x2C */
    menu::MenuItem charaItem_;              /* 0x90 */
    CursorMoveGridLoop navigator_;          /* 0xF4 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void loadActiveTactics();
    void applyTactics();
};

extern TownMenu_OPERATION_TACTICS gTownMenu_OPERATION_TACTICS;
