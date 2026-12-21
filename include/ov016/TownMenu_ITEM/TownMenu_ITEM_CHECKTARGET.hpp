#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// town item menu: checks of an item exchange between two characters
// DQV (ov019 0x021708CC, vtable 0x0217EFCC): no curse checks or sound,
// the bag flags kept from the player control, a draw step
struct TownMenu_ITEM_CHECKTARGET : menu::MenuBase
{
    int isSpace_;                           /* 0x1C */
    int activeFukuro_;                      /* 0x20 */
    int targetFukuro_;                      /* 0x24 */
    short targetItem_;                      /* 0x28 */
    short curseItemID_;                     /* 0x2A */
    short activeItem_;                      /* 0x2C */
    unsigned char toActiveChara_;           /* 0x2E */
    unsigned char fromActiveChara_;         /* 0x2F */

    virtual void menuSetup();
    virtual void menuExecute() {}
    virtual void menuDraw();
    virtual void menuUpdate();
    unsigned int checkGiveFlag();
    void changeItem(unsigned int flag);
    void setTargetItem();
    void returnToItemList();
};

extern TownMenu_ITEM_CHECKTARGET gTownMenu_ITEM_CHECKTARGET;
