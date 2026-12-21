#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQV: the double-up after a won hand; the cards move through
// DqvPokerCardMotion and the winnings pay out on the screen
struct MaterielMenuPokerHiandlow : menu::MenuBase {
    int moveMode_;                              // 0x1C  DQV: which cards move (0, 1, 2: both)
    int win_;                                   // 0x20
    int isPlaySound_;                           // 0x24  DQV
    int haveCoin_;                              // 0x28
    int getCoin_;                               // 0x2C
    short doubleupCount_;                       // 0x30
    signed char gameMode_;                      // 0x32
    menu::MenuItem menu_command_;               // 0x34
    CursorMoveGridLoop cursor_command_;         // 0x98

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void statusUpdate();
    void messageOkUpdate();                     // DQV (the name is ours)
    void messageCancelUpdate();                 // DQV (the name is ours)
    void judgementHiAndLow();
    void showMessage(int mes1, int mes2);       // DQV: no second message when mes2 is 0
    void payoutUpdate();                        // DQV (the name is ours)
    void gatherCardUpdate();                    // DQV (the name is ours): motion state 3
    void moveCardUpdate();                      // DQV (the name is ours): motion states 0 and 1
    void openCardUpdate();                      // DQV (the name is ours): motion state 2
    void setCard(int index, int card);          // DQV (the name is ours)
    void setSoundNo();                          // DQV
};

extern MaterielMenuPokerHiandlow gMaterielMenu_POKER_HIANDLOW;
extern MaterielMenuPokerHiandlow data_ov019_0218599c;  // DQV: the double-up menu (ov019 bss)
