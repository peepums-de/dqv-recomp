#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQV: the casino's coin counter (overlay 29). ROOT picks how many coins,
// BUY asks and pays. DQV dropped DQIV's per-chapter price (a coin is 20
// gold) and raised the limit to 9999999 coins (99999 a purchase). The
// messages are records of the coin_message table (CoinMessageData), 0 for
// none.

struct MaterielMenu_COINSALEROOM_ROOT : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;      /* 0x80 */
    int blink_;                         /* 0x8C */
    int coin_;                          /* 0x90 */
    unsigned char blinkCount_;          /* 0x94 */
    unsigned char mode_;                /* 0x95 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdata();
    void buyCoinUpdata();
    void showMessage(int message1, int message2, int message3);
};

struct MaterielMenu_COINSALEROOM_BUY : menu::MenuBase
{
    int coin_;                          /* 0x1C */
    unsigned char mode_;                /* 0x20 */

    virtual void menuSetup();
    virtual void menuExecute() {}
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdata();
    void buyCoinMessage();
    void yesMessage();
    void getCasinoCoin();
    void showMessage(int message1, int message2);
};

// both live in ov019 with the other materiel menus
extern MaterielMenu_COINSALEROOM_BUY gMaterielMenu_COINSALEROOM_BUY;
extern MaterielMenu_COINSALEROOM_ROOT gMaterielMenu_COINSALEROOM_ROOT;
