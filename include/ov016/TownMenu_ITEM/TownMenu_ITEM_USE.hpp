#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"
#include "main/status/UseActionParam.hpp"

// town item menu: target selection of a used item
// DQV (ov019 0x02174DAC, vtable 0x021800DC): four members a page, the
// target kept in the player control (targetMember_, unk_08 the page); the
// item is used by main's functions; no cancel or page buttons
struct TownMenu_ITEM_USE : menu::MenuBase
{
    int fromBag_;                           /* 0x1C */
    int itemsGone_;                         /* 0x20  1: nothing left to use, back to the member list */
    int isResult_;                          /* 0x24 */
    int openMessage_;                       /* 0x28 */
    int resultMes_[4];                      /* 0x2C */
    short itemID_;                          /* 0x3C */
    short itemIndex_;                       /* 0x3E */
    unsigned short updateHP_;               /* 0x40 */
    unsigned short updateMP_;               /* 0x42 */
    char activeChara_;                      /* 0x44 */
    menu::MenuItem charaItem_;              /* 0x48 */
    CursorMoveGridLoop navigator_;          /* 0xAC */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void initActiveChara();
    void itemUse();
    int checkUseCharaAlive(int target);
    int useHealItem();
    void openHealMessage();
    void setUseMessages(status::UseActionParam* param, int* execMessage, int* resultMessage, int item);
};

extern TownMenu_ITEM_USE gTownMenu_ITEM_USE;
