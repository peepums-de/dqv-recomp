#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// Dragon Quest V (overlay 34, DQV's own; the names are ours): the slime
// race's betting menus. The race's menu opens the bet grid, follows the race
// (overlay 3) and shows the result; the bet is kept in data_020f2f24
// (DqvTally). All live in ov019.

// the race's menu
struct DqvSlimeRaceMenu : menu::MenuBase {
    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void showResult();
};

// the bet grid: coins on pairs of slimes
struct DqvSlimeRaceBetMenu : menu::MenuBase {
    int count_;                                 // 0x1C  the pairs (10 or 15)
    int rows_;                                  // 0x20
    int unk_24;                                 // 0x24
    int holdMode_;                              // 0x28  1 adding, 2 removing while a button is held
    int holdCount_;                             // 0x2C
    menu::MenuItem menuItem_;                   // 0x30
    CursorMoveGridLoop navigator_;              // 0x94
    int state_;                                 // 0xA0  1 racing, 2 the race is over, 3 the result is shown, 4 done
    int unk_a4;                                 // 0xA4

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void updateInput();
    void skipCursor(int active, int result);
    int updateHold();
    int addCoin();
    int removeCoin();
    int isConfirm();
};

// the race's counter: bet, race your own slime, the rules, quit
struct DqvSlimeRaceCounterMenu : menu::MenuBase {
    int mode_;                                  // 0x1C
    menu::MenuItem menuItem_;                   // 0x20

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int messageUpdate();
    void commandUpdate();
    void selectCommand();
    void startRace();
    int hasSlime();
};

// racing one of your own slimes: choose it, pay, race
struct DqvSlimeRaceEntryMenu : menu::MenuBase {
    int mode_;                                  // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    int yesNo_;                                 // 0x84
    int member_;                                // 0x88

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int messageUpdate();
    void commandUpdate();
    void selectMember();
    void checkMember();
    void startRace();
    void showMessage(int message1, int message2);
    void askMessage(int message1, int message2);
};

// after the race: the winnings, the prizes and another round
struct DqvSlimeRaceResultMenu : menu::MenuBase {
    int mode_;                                  // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    int coins_;                                 // 0x84  the coins won
    int gold_;                                  // 0x88  the gold won (or the fee)
    int prize_;                                 // 0x8C  your slime came in 1st or 2nd
    int yesNo_;                                 // 0x90
    int own_;                                   // 0x94  1: another round with your own slime

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int messageUpdate();
    void commandUpdate();
    void start();
    void setPrize();
    void afterFee();
    void showMessage(int message1, int message2);
    void askMessage(int message1, int message2);
    void countDown(int* value, int* rest, int add);
};

extern DqvSlimeRaceBetMenu data_ov019_02185a40;
extern DqvSlimeRaceEntryMenu data_ov019_02184334;
extern DqvSlimeRaceCounterMenu data_ov019_02184088;   // ov019 MaterielMenuInstances.cpp
extern DqvSlimeRaceResultMenu data_ov019_0218556c;
