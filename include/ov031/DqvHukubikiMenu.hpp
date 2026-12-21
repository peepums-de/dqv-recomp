#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// Dragon Quest V (overlay 31, DQV's own; the names are ours): the lottery
// (fukubiki). A draw takes a lottery ticket (item 0xB3) from the party or
// the bag; prizes 1-4 come from the hukubiki_prize table and are handed to
// a member or the bag by the prize menu. Messages are records of the
// hukubiki_message table, 0 for none.

struct DqvHukubikiMenu : menu::MenuBase {
    int unk_1c;                                 // 0x1C  1: back from the prize menu
    short tickets_;                             // 0x20
    short prize_;                               // 0x22  0 (the best) to 6 (none)
    signed char mode_;                          // 0x24

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();

    void selectYes();
    void selectNo();
    void execMode();
    short countTickets(int take);               // take: use one up
    void drawLottery();
    void showMessage(int message1, int message2, int message3);
};

struct DqvHukubikiPrizeMenu : menu::MenuBase {
    short item_;                                // 0x1C
    short tickets_;                             // 0x1E
    signed char mode_;                          // 0x20
    signed char count_;                         // 0x21  the party and the bag
    unsigned char unk_22[2];
    menu::MenuItem menuItem_;                   // 0x24  (active_ at 0x5C: the member, or the bag)
    CursorMoveGridLoop navigator_;              // 0x88

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();

    void selectYes();
    void selectNo();
    void giveItem();
    void swapItem();
    void giveToMember(int message);
    void showResult(int message1, int message2);
    void showMessage(int message1, int message2, int message3, int message4);
};

// both live in ov019 with the other materiel menus
extern DqvHukubikiMenu data_ov019_02183fd8;
extern DqvHukubikiPrizeMenu data_ov019_02185030;
