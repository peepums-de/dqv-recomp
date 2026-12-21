#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// settings page of the town operation menu (bgm volume, se volume, battle speed)
// DQV (ov019): the rows share one update function, the cursor moves on a grid
struct TownMenu_OPERATION_SETTING : menu::MenuBase
{
    unsigned char prevMode_;            /* 0x1C */
    unsigned char mode_;                /* 0x1D  DQV: 0 battle speed, 1 music, 2 sounds */
    menu::MenuItem bgmItem_;            /* 0x20 */
    menu::MenuItem seItem_;             /* 0x84 */
    menu::MenuItem speedItem_;          /* 0xE8 */
    CursorMoveGridLoop cursor_;         /* 0x14C  DQV */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void loadOptionValues();
    int updateItem(menu::MenuItem& item, int row);  // DQV
    void drawSettingCursors();
};

extern TownMenu_OPERATION_SETTING gTownMenu_OPERATION_SETTING;
