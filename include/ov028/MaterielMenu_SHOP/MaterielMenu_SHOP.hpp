#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/dss/BgBuffer.hpp"
#include "main/menu/MaterielMenu_SlotEnter.hpp"
#include "main/menu/MaterielMenuPlayerControl.hpp"

// DQV: the shops' messages, from ShopMessageData (overlay 27, 0x0218A834)
struct MaterielMenu_SHOP_MESSAGE_MANAGER
{
    int shopType_;                      /* 0x00  2, 3, 4 or 33 */

    static MaterielMenu_SHOP_MESSAGE_MANAGER* getSingleton();
    int idle();
    int buy();
    int sell();
    int yameru();
    int cancel();
    void noMoney(int* mes);
    void buyItem(int plural, int battleUse, int* mes);
    int haveItemMax();
    void buyToSack(bool haveMoney, int* mes);
    int getItem(int isBasha, int isDeath);
    int checkMoney(int overItem, int haveNoMoney, int* mes);
    int haveOther();
    int haveWhose();
    int haveSomething();
    int sortEnd();
    int checkEquip(int equip);
    void equipCurseItem(int* mes);
    int equipItem();
    void haveNoItem(bool fukuro, int* mes);
    int sellOK();
    int sellHowMany();
    int sellPluralSellOK();
    void sellNG(bool sellYet, int* mes);
    int sellDifficult();
    void celectNo(bool sellYet, int* mes);
    void sellCurse(bool sellYet, int* mes);
    void sellEnd(int* mes);
    int getMessage(int index);          // DQV: the shop's message of the record
};

// DQV: the shop's goods (overlay 27; one object, 0x0218A800). Type 14 is
// the medal king (MedalPrizeData); the others come from status::g_Shop.
struct MaterielMenu_SHOP_MANAGER
{
    int shopType_;                      /* 0x00 */
    int itemPrice_[6];                  /* 0x04 */
    short item_[6];                     /* 0x1C */
    signed char itemQuantity_[6];       /* 0x28 */
    signed char sellItemCount_;         /* 0x2E */
    signed char shopAction_;            /* 0x2F */
    signed char sellQuantity_;          /* 0x30 */

    static MaterielMenu_SHOP_MANAGER* getSingleton();
    void allClear();
    void openShopMenu(int type);
    void initializeShopItem();
    void setShopType(int type);
    int getShopType();
    void setShopAction(signed char action);
    int getShopAction();
    int getItem(int index);
    int getItemPrice(int index);
    int getItemPriceSum(int index);
    int getItemQuantity(int index);
    int getSellItemCount();
    int getMinPrice();                  // DQV: the cheapest item's price
    void setSellQuantity(int quantity);
    int getSellQuantity();
    bool buyItem(int index, int activeChara);
    bool sellItem(int activeItem, int activeChara, int page);
    void resetItemQuantity();
    void addItem(int index);
    void subItem(int index);
    void setItemQuantity(int index, int quantity);
    bool sellOK();
    int getShopKind();                  // DQV: the list in status::g_Shop
    void payOut(int index);
    bool sellOut(int price);
};

struct MaterielMenu_SHOP_ROOT : menu::MenuBase
{
    signed char mode_;                  /* 0x1C */
    menu::MenuItem menuItem_;           /* 0x20 */
    CursorMoveGridLoop navigator_;     /* 0x84 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void execConduct();
    void showMessage(int mes);
};

// DQV: the goods (the cursor goes to DqvMaterielMenuState)
struct MaterielMenu_SHOP_BUYMENU : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    int message_;                       /* 0x80  (WHOSE sets it, nothing reads it) */
    signed char mode_;                  /* 0x84  1: bought, 2: too little gold */
    CursorMoveGridLoop navigator_;     /* 0x88 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void checkBuy();
    void changeQuantity(bool add);
};

// DQV: equip what was bought at once? (MenuBase's execute and draw)
struct MaterielMenu_SHOP_EQUIPCHECK : menu::MenuBase
{
    int haveItemOver_;                  /* 0x1C */
    int bought_;                        /* 0x20  1: bought (the bonus item may come) */
    signed char mode_;                  /* 0x24 */
    signed char ctrlID_;                /* 0x25  the voice, -1: none (shop 33) */

    virtual void menuSetup();
    virtual void menuUpdate();
    void yesAdmin();
    void noAdmin();
    void giveItem();
    void messageSetup();
    void showMessage(int mes);
    void rerurnRoot();
    void checkMoneyMessage(int* mes, int mesCount, int haveNoMoney);
};

// DQV: whose bag gets the goods (the members, then the bag)
struct MaterielMenu_SHOP_WHOSE : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    int message_;                       /* 0x80  shown when the window closes (mode 8) */
    signed char activeItem_;            /* 0x84 */
    signed char mode_;                  /* 0x85 */
    CursorMoveGridLoop navigator_;     /* 0x88 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void haveMaxCheck();
    void selectYes();
    void selectNo();
    void yesSort();
    void checkMoney();
    void giveBuyItem();
    void showMessage(int mes1, int mes2);
    int getBonus();                     // DQV: one map now and then gives an item 0xB3 too
};

// DQV: who sells (the members, then the bag)
struct MaterielMenu_SHOP_WHO_SELL : menu::MenuBase
{
    int message_;                       /* 0x1C  shown after the window closes, 0 none */
    signed char count_;                 /* 0x20  the members and the bag */
    menu::MenuItem menuItem_;           /* 0x24 */
    CursorMoveGridLoop navigator_;     /* 0x88 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void cancel();                      // (DQIV's name) the one chosen sells
};

// DQV: the sale's price and the answer (the item is DqvMaterielMenuState's)
struct MaterielMenu_SHOP_VALUE : menu::MenuBase
{
    int fromBag_;                       /* 0x1C  1: the item is in the bag */
    int done_;                          /* 0x20  1: message_ ends the sale */
    int message_;                       /* 0x24 */
    short activeItem_;                  /* 0x28 */
    signed char activeChara_;           /* 0x2A */
    signed char sellType_;              /* 0x2B */
    signed char page_;                  /* 0x2C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
    void checkHaveMoney();
    void showMessage(int mes1, int mes2, int mes3);
};

// DQV: selling a member's item (the member and cursor are DqvMaterielMenuState's)
struct MaterielMenu_SHOP_SELL_ITEM : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;     /* 0x80 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// DQV: selling from the bag (the cursor is DqvMaterielMenuState's)
struct MaterielMenu_SHOP_SELL_SACK : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;     /* 0x80 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectItem();
};

struct MaterielMenu_SHOP_SELL_QUANTITY : menu::MenuBase
{
    int listShown_;                     /* 0x1C */
    signed char quantity_;              /* 0x20 */
    menu::MenuItem menuItem_;           /* 0x24 */
    CursorMoveGridLoop navigator_;     /* 0x88 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void changeQuantity(bool add);
};

extern MaterielMenu_SHOP_VALUE gMaterielMenu_SHOP_VALUE;
extern MaterielMenu_SHOP_EQUIPCHECK gMaterielMenu_SHOP_EQUIPCHECK;
extern MaterielMenu_SHOP_ROOT gMaterielMenu_SHOP_ROOT;
extern MaterielMenu_SHOP_WHOSE gMaterielMenu_SHOP_WHOSE;
extern MaterielMenu_SHOP_WHO_SELL gMaterielMenu_SHOP_WHO_SELL;
extern MaterielMenu_SHOP_SELL_SACK gMaterielMenu_SHOP_SELL_SACK;
extern MaterielMenu_SHOP_SELL_ITEM gMaterielMenu_SHOP_SELL_ITEM;
extern MaterielMenu_SHOP_SELL_QUANTITY gMaterielMenu_SHOP_SELL_QUANTITY;
extern MaterielMenu_SHOP_BUYMENU gMaterielMenu_SHOP_BUYMENU;

