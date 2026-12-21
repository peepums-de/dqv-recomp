#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MaterielMenu_SlotEnter.hpp"
#include "main/menu/MaterielMenuPlayerControl.hpp"
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"

// DQV: handing over the gift (equipped at once if asked)
struct MaterielMenu_CHANGEGIFT_EQUIPCHECK : menu::MenuBase
{
    int fromBag_;                       /* 0x1C  1: for the bag */
    signed char activeChara_;           /* 0x20 */
    short itemID_;                      /* 0x22 */
    signed char mode_;                  /* 0x24 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void equipCheck();
    void equipYesMessage();
    void equipNoMessage();
    void aliveCheck();
    void getGift();
    void setMessage();
    void showMessage(int message1, int message2);   // DQV: the root's messages, 0 none
};

// DQV: the gift exchange (casino coins for gifts); its messages are
// GiftMessageData's
struct MaterielMenu_CHANGEGIFT_ROOT : menu::MenuBase
{
    signed char mode_;                  /* 0x1C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getMessage(int index);          // DQV
    void selectYes();
    void checkCoin();
};

// DQV: who gets the gift (the members and the bag)
struct MaterielMenu_CHANGEGIFT_SELECTCHARA : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;     /* 0x80 */
    signed char count_;                 /* 0x8C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void cancelChange();
};

// DQV: choosing the gift (the shop manager holds the gifts and prices)
struct MaterielMenu_CHANGEGIFT_SELECTGIFT : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;     /* 0x80 */
    signed char count_;                 /* 0x8C */
    signed char mode_;                  /* 0x8D  0: too few coins, 1: chosen, 2: choosing */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void checkAmount();
    void cancelChange();
};

extern MaterielMenu_CHANGEGIFT_ROOT gMaterielMenu_CHANGEGIFT_ROOT;
extern MaterielMenu_CHANGEGIFT_EQUIPCHECK gMaterielMenu_CHANGEGIFT_EQUIPCHECK;
extern MaterielMenu_CHANGEGIFT_SELECTCHARA gMaterielMenu_CHANGEGIFT_SELECTCHARA;
extern MaterielMenu_CHANGEGIFT_SELECTGIFT gMaterielMenu_CHANGEGIFT_SELECTGIFT;

