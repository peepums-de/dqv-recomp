// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_WHO_SELL.cpp, changed to DQV's
// (no extra shop, no cancel item; the member is DqvMaterielMenuState's)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/dss/Display.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getSackItemCount();                 // DQV: how many items the bag holds
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

THUMB void MaterielMenu_SHOP_WHO_SELL::menuSetup()
{
    setPartyMode(1);
    resetCaptureOffset();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = unkfunc_dqv_ov019_0217c5ac()->member_;
    navigator_.setupBase();
    message_ = 0;
    count_ = getPartyMemberCount(0) + 1;
}

THUMB void MaterielMenu_SHOP_WHO_SELL::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, count_);
}

THUMB void MaterielMenu_SHOP_WHO_SELL::menuDraw()
{
    if (!g_TownMenuMessage.isOpen()) {
        setPartyMode(1);
        drawShopWhoSellScreen();
        menuItem_.drawActive();
    }
}

THUMB void MaterielMenu_SHOP_WHO_SELL::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (message_ != 0) {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessageNOWAIT(message_);
                g_TownMenuMessage.addMessageWAITKEY();
                close();
                gMaterielMenu_SHOP_ROOT.open();
                gMaterielMenu_SHOP_ROOT.mode_ = 1;
            }
        }
        return;
    }
    navigator_.setup(5, 2, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        unkfunc_dqv_ov019_0217c5ac()->setMember(menuItem_.active_);
        if (result == 3) {
            close();
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessageNOWAIT(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->cancel());
            g_TownMenuMessage.addMessageWAITKEY();
            gMaterielMenu_SHOP_ROOT.open();
            gMaterielMenu_SHOP_ROOT.mode_ = 1;
        }
        if (result == 2) {
            cancel();
        }
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_SHOP_WHO_SELL::cancel()
{
    bool fromBag = false;
    int member = menuItem_.active_;
    if (member == getPartyMemberCount(0)) {
        fromBag = true;
    }
    int count;
    if (fromBag == true) {
        count = getSackItemCount();
    } else {
        count = getPartyMemberItemCount(menuItem_.active_);
    }
    if (count > 0) {
        close();
        if (fromBag == true) {
            gMaterielMenu_SHOP_SELL_SACK.open();
        } else {
            gMaterielMenu_SHOP_SELL_ITEM.open();
        }
        return;
    }
    int mes[2] = {0, 0};
    for (int i = 0; i < 2; i++) {
        mes[i] = 0;
    }
    g_TownMenuMessage.openMessageForTALK();
    if (fromBag == false) {
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(menuItem_.active_));
    }
    MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->haveNoItem(fromBag, mes);
    g_TownMenuMessage.addMessage(mes[0]);
    message_ = mes[1];
}
