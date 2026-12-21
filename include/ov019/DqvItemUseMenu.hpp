#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/status/UseActionParam.hpp"

// DQV (ov019 0x0216FBE4, vtable 0x0217EFB0; the name is ours): uses an item
// that needs no target and shows what happened (DQIV did it in
// TownMenuItemSelectCommand: useItemNoTarget, resultItem and their helpers)
struct DqvItemUseMenu : menu::MenuBase
{
    int isResult_;                          /* 0x1C */
    int jinglePlayed_;                      /* 0x20 */
    int openMessage_;                       /* 0x24 */
    int resultMes_[8];                      /* 0x28 */
    short updataHP_[4];                     /* 0x48 */
    short itemID_;                          /* 0x50 */
    short updataMP_;                        /* 0x52 */
    short useItemPlayer_;                   /* 0x54 */
    short bgm_;                             /* 0x56  the music when the item was used */
    short subBgm_;                          /* 0x58 */
    char frame_;                            /* 0x5A  counts up after the music came back (-1: off) */

    virtual void menuSetup();
    virtual void menuExecute() {}
    virtual void menuDraw();
    virtual void menuUpdate();
    void useItemNoTarget();
    void openItemListOrCharaSelect();
    void resultItem();
    void setSpecialResultMessages();
    void setUseMessages(status::UseActionParam* param, int* execMessage, int* resultMessage);
    void openUseItemMessage();
    int unkfunc_dqv_ov019_02170890();       // 1 for items 0xA4 and 0x90 when Rula is not allowed yet
};

extern DqvItemUseMenu data_ov019_02182fc0;
