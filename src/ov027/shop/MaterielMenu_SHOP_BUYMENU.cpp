// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_BUYMENU.cpp, changed to DQV's
// (no cancel item and no bag counts; the cursor goes to DqvMaterielMenuState)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/dss/Display.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/UseItem.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyGold();        // DQV: the party's gold

THUMB void MaterielMenu_SHOP_BUYMENU::menuSetup()
{
    setPartyMode(1);
    setCaptureOffset(-4, 0);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = unkfunc_dqv_ov019_0217c5ac()->index_;
    navigator_.setupBase();
    mode_ = 0;
}

THUMB void MaterielMenu_SHOP_BUYMENU::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_CELECT_BUY(&menuItem_, menuItem_.active_, MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount());
}

THUMB void MaterielMenu_SHOP_BUYMENU::menuDraw()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1 && mode_ != 2) {
        drawShopScreen();
        return;
    }
    if (mode_ != 2) {
        drawShopBuyScreen(0);
        menuItem_.drawActive();
    }
}

THUMB void MaterielMenu_SHOP_BUYMENU::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 1) {
                resetCaptureOffset();
                close();
                gMaterielMenu_SHOP_WHOSE.open();
            }
            if (mode_ == 2) {
                int mes[2] = {0, 0};
                for (int i = 0; i < 2; i++) {
                    mes[i] = 0;
                }
                MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->noMoney(mes);
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessageNOWAIT(mes[1]);
                g_TownMenuMessage.addMessageWAITKEY();
                close();
                gMaterielMenu_SHOP_ROOT.open();
                gMaterielMenu_SHOP_ROOT.mode_ = 1;
            }
        }
        return;
    }
    navigator_.setup(1, 6, MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount());
    int prevActive = menuItem_.active_;
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        unkfunc_dqv_ov019_0217c5ac()->setIndex(menuItem_.active_);
        if (result == 3) {
            close();
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessageNOWAIT(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->cancel());
            g_TownMenuMessage.addMessageWAITKEY();
            gMaterielMenu_SHOP_ROOT.open();
            gMaterielMenu_SHOP_ROOT.mode_ = 1;
        }
        if (result == 2) {
            checkBuy();
        } else if (result == 6) {
            changeQuantity(false);
        } else if (result == 7) {
            changeQuantity(true);
        } else {
            // another item: the one left goes back to one
            MaterielMenu_SHOP_MANAGER::getSingleton()->setItemQuantity(prevActive, 1);
        }
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_SHOP_BUYMENU::checkBuy()
{
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    g_TownMenuMessage.openMessageForTALK();
    int active = menuItem_.active_;
    if (getPartyGold() < manager->getItemPriceSum(active)) {
        int mes[2] = {0, 0};
        for (int i = 0; i < 2; i++) {
            mes[i] = 0;
        }
        MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->noMoney(mes);
        g_TownMenuMessage.addMessage(mes[0]);
        g_TownMenuMessage.setMessageLastCursor(true);
        mode_ = 2;
        return;
    }
    int plural = 0;
    int battleUse = 0;
    int mes[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        mes[i] = 0;
    }
    int index = menuItem_.active_;
    int item = manager->getItem(index);
    if (manager->getItemQuantity(index) > 1) {
        plural = 1;
    }
    if (status::UseItem::isUsuallyUse(item) == true && status::UseItem::getItemType(item) <= 4) {
        battleUse = 1;
    }
    MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->buyItem(plural, battleUse, mes);
    TextAPI::setMACRO0(0xa, 0x40000000, item);
    TextAPI::setMACRO0(0x54, 0xf0000000, manager->getItemQuantity(index));
    if (mes[2] == 0) {
        g_TownMenuMessage.addMessage(mes[0], mes[1]);
    } else {
        g_TownMenuMessage.addMessage(mes[0], mes[1], mes[2]);
    }
    g_TownMenuMessage.setMessageLastCursor(true);
    mode_ = 1;
}

THUMB void MaterielMenu_SHOP_BUYMENU::changeQuantity(bool add)
{
    int active = menuItem_.active_;
    if (add == true) {
        MaterielMenu_SHOP_MANAGER::getSingleton()->addItem(active);
    } else {
        MaterielMenu_SHOP_MANAGER::getSingleton()->subItem(active);
    }
}
