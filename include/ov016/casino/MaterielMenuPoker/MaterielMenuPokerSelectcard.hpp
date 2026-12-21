#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/dss/DssUtils.hpp"

// DQV: ov012 0x0212C548 (not decompiled), 0x104 bytes; its static initializer builds
// no cursor and no Fix32, so DQIV's members are not kept.
struct MaterielMenuPokerSelectcard : menu::MenuBase {
    unsigned char unk_1c[0xE4];
    int gameKind_;                              // 0x100  the casino game's kind (CommonCommand)

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void statusUpdate();
    void doubleupUpdate();
    bool startDoubleup();
    void showMessage(int mes1, int mes2);
    void pokerOpenCard(bool first);
    void pokerReverseCard();
    void hopCard(int index);
    void setSoundNo();
};

extern MaterielMenuPokerSelectcard gMaterielMenu_POKER_SELECTCARD;
extern MaterielMenuPokerSelectcard data_ov019_02185d44;
