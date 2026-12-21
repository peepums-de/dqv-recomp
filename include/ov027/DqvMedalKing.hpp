#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// Dragon Quest V (overlay 27, DQV's own; the names are ours): the medal
// king, who trades mini medals for prizes. The prizes are the shop
// manager's (shop type 14), the messages MedalMessageData's.
struct DqvMedalKing {
    static int getPrizeItem();                  // the chosen prize (DqvMaterielMenuState's index_)
    static int getPrizePrice(int index);
    static bool canAfford();                    // enough medals for the chosen prize
    static void givePrize();                    // to the chosen member or the bag, for medals
    static void showMessage(int message1, int message2, int message3);  // records, 0 none
};

// handing over the prize, then another?
struct DqvMedalKingGiveMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    short item_;                                // 0x1E  the prize equipped

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
    void askMore();
};

// the medal king's greeting: the medals counted, then the prizes
struct DqvMedalKingMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// who gets the prize (the members, then the bag)
struct DqvMedalKingMemberMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop navigator_;              // 0x84

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
    void giveToBag();
};

// the prizes, six on one page
struct DqvMedalKingListMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop navigator_;              // 0x84

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// their objects in ov019
extern DqvMedalKingGiveMenu data_ov019_02183eb4;
extern DqvMedalKingMemberMenu data_ov019_0218444c;
extern DqvMedalKingListMenu data_ov019_021848cc;
