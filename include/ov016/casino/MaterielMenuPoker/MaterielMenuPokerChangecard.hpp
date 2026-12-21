#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"
#include "main/dss/DssUtils.hpp"

// DQV: the cards move through DqvPokerCardMotion (no hopCard), the winnings
// pay out on the screen (payoutUpdate) and the coins stop at 9999999
struct MaterielMenuPokerChangecard : menu::MenuBase {
    int reverse_;                               // 0x1C  DQV: DQIV's static in pokerChangeCard
    int blink_;                                 // 0x20
    int change_[5];                             // 0x24
    int isPlaySound_;                           // 0x38
    int betCoin_;                               // 0x3C
    int getCoin_;                               // 0x40
    int haveCoin_;                              // 0x44
    signed char gameMode_;                      // 0x48
    signed char combination_;                   // 0x49
    signed char effectCount_;                   // 0x4A
    dss::Fix32 distance_;                       // 0x4C
    int animation_;                             // 0x50
    int gyre_;                                  // 0x54
    int index_;                                 // 0x58
    unsigned short ang_;                        // 0x5C
    menu::MenuItem menuItem_;                   // 0x60
    menu::MenuItem menuItem2_;                  // 0xC4
    CursorMoveGridLoop cursor_;                 // 0x128
    CursorMoveGridLoop cursor2_;                // 0x134

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdata();
    void menuUpdata();
    void changeCard();
    void showMessage(int mes1, int mes2);
    void pokerDealCard();
    void pokerChangeCard();
    void pokerReverseCard(bool doubleupNext);
    void pokerGatherCard();                     // DQV (the name is ours): before the double-up
    void setSoundNo();
    void updateEffect();                        // DQV (the name is ours)
    void payoutUpdate();                        // DQV (the name is ours)
    void messageOkUpdate();                     // DQV (the name is ours)
    void messageCancelUpdate();                 // DQV (the name is ours)
};

extern MaterielMenuPokerChangecard gMaterielMenu_POKER_CHANGECARD;
extern MaterielMenuPokerChangecard data_ov019_021863c0;   // DQV: the change-card menu (ov019 bss)
