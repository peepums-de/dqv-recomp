// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT_SELECTGIFT.cpp, changed to DQV's
// (the gifts and their prices are the shop manager's)
#include "ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT.hpp"
#include "main/dss/Display.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyCasinoCoins();        // DQV: the party's casino coins

THUMB void MaterielMenu_CHANGEGIFT_SELECTGIFT::menuSetup()
{
    setPartyMode(1);
    setCaptureOffset(-4, 0);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    count_ = MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount();
    unkfunc_dqv_ov019_0217c5ac()->setMember(0);
    mode_ = 2;
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTGIFT::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_CELECT_BUY(&menuItem_, menuItem_.active_, count_);
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTGIFT::menuDraw()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        drawChangeGiftScreen();
        return;
    }
    drawShopBuyScreen(1);
    menuItem_.drawActive();
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTGIFT::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 0) {
                cancelChange();
            }
            if (mode_ == 1) {
                close();
                gMaterielMenu_CHANGEGIFT_SELECTCHARA.open();
                resetCaptureOffset();
            }
        }
        return;
    }
    navigator_.setup(1, 6, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        unkfunc_dqv_ov019_0217c5ac()->setIndex((signed char)menuItem_.active_);
        if (result == 3) {
            cancelChange();
        }
        if (result == 2) {
            checkAmount();
        }
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTGIFT::checkAmount()
{
    int active = menuItem_.active_;
    int item = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(active);
    unsigned int price = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(active);
    g_TownMenuMessage.openMessageForTALK();
    TextAPI::setMACRO0(0xa, 0x40000000, item);
    if (getPartyCasinoCoins() < price) {
        g_TownMenuMessage.addMessage(gMaterielMenu_CHANGEGIFT_ROOT.getMessage(6));
        mode_ = 0;
        return;
    }
    g_TownMenuMessage.addMessage(gMaterielMenu_CHANGEGIFT_ROOT.getMessage(4), gMaterielMenu_CHANGEGIFT_ROOT.getMessage(5));
    mode_ = 1;
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTGIFT::cancelChange()
{
    close();
    gMaterielMenu_CHANGEGIFT_ROOT.open();
    gMaterielMenu_CHANGEGIFT_ROOT.mode_ = 3;
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(gMaterielMenu_CHANGEGIFT_ROOT.getMessage(19));
    g_TownMenuMessage.setYesNo();
}
