#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQV: the bet stays in PokerManager (betCoin_), the coins with the party
struct MaterielMenuPokerBetcoin : menu::MenuBase {
    int blink_;                                 // 0x1C  DQV: 1 while the bet blinks off
    signed char messageMode_;                   // 0x20
    signed char blinkCount_;                    // 0x21
    menu::MenuItem menuItem_;                   // 0x24
    CursorMoveGridLoop cursor_;                 // 0x88

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool updateBetInput();
    void updateMessage();
    void updateBlink();                         // DQV
};

extern MaterielMenuPokerBetcoin gMaterielMenu_POKER_BETCOIN;
extern MaterielMenuPokerBetcoin data_ov019_02184de0;  // DQV: the bet menu (ov019 bss)
