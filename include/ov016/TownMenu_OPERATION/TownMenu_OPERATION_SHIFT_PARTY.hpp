#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// party order page of the town operation menu
// DQV (ov019 0x021768A4, vtable 0x021801B0): the members that can move are
// listed first (list_); one that cannot (fixedMember_) takes the first free
// place; no cancel button
struct TownMenu_OPERATION_SHIFT_PARTY : menu::MenuBase
{
    int carriageEnable_;                    /* 0x1C */
    int enableEnter_;                       /* 0x20 */
    char list_[8];                          /* 0x24 */
    char selectCharaAllocation_[4];         /* 0x2C */
    char fixedMember_;                      /* 0x30 */
    unsigned char listCount_;               /* 0x31 */
    unsigned char selectCharaMaxCount_;     /* 0x32 */
    menu::MenuItem menuItem_;               /* 0x34 */
    CursorMoveGridLoop navigator_;          /* 0x98 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectMember();
    void applyNewOrder();
};

extern TownMenu_OPERATION_SHIFT_PARTY gTownMenu_OPERATION_SHIFT_PARTY;
