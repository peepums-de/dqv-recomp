// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_WHOSE.cpp, changed to DQV's
// (no cancel item; the member is DqvMaterielMenuState's; a full member can
// make room; one map gives a bonus item now and then)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/UseItem.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/Random.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" unsigned int getPartyGold();        // DQV: the party's gold
extern "C" int checkPartyMemberCarriage(int member, int);
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int isPartyMemberInState(int member, int);  // DQV: 1 if the member is alive
extern "C" int partyMemberHasItemRoom(int member);       // DQV: 1 if the member's items can make room
extern "C" void sortOutSackWithMember(int member);      // DQV: makes room in the member's items
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
void unkfunc_dqv_ov019_0217be90(int a, int b);  // draws the members

THUMB void MaterielMenu_SHOP_WHOSE::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = unkfunc_dqv_ov019_0217c5ac()->member_;
    mode_ = 0;
    message_ = 0;
    activeItem_ = unkfunc_dqv_ov019_0217c5ac()->index_;
    navigator_.setupBase();
}

THUMB void MaterielMenu_SHOP_WHOSE::menuExecute()
{
    setPartyMode(1);
    MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, getPartyMemberCount(0) + 1);
}

THUMB void MaterielMenu_SHOP_WHOSE::menuDraw()
{
    if (!g_TownMenuMessage.isOpen()) {
        setPartyMode(1);
        unkfunc_dqv_ov019_0217be90(0, 0);
        menuItem_.drawActive();
    }
}

THUMB void MaterielMenu_SHOP_WHOSE::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
        return;
    }
    navigator_.setup(5, 2, getPartyMemberCount(0) + 1);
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
            haveMaxCheck();
        }
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_SHOP_WHOSE::haveMaxCheck()
{
    int member = menuItem_.active_;
    if (member == getPartyMemberCount(0)) {
        // to the bag
        MaterielMenu_SHOP_MANAGER::getSingleton()->buyItem(activeItem_, member);
        TextAPI::setMACRO0(0x54, 0xf0000000, MaterielMenu_SHOP_MANAGER::getSingleton()->getItemQuantity(activeItem_));
        TextAPI::setMACRO0(0xa, 0x40000000, MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(activeItem_));
        int mes[2] = {0, 0};
        for (int i = 0; i < 2; i++) {
            mes[i] = 0;
        }
        int bonus = getBonus();
        if (getPartyGold() < MaterielMenu_SHOP_MANAGER::getSingleton()->getMinPrice()) {
            MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->buyToSack(false, mes);
            showMessage(mes[0], bonus);
            message_ = mes[1];
            mode_ = 8;
            return;
        }
        MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->buyToSack(true, mes);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(mes[0]);
        if (bonus != 0) {
            g_TownMenuMessage.addMessage(bonus);
        }
        g_TownMenuMessage.addMessage(mes[1]);
        g_TownMenuMessage.setMessageLastCursor(true);
        MaterielMenu_SHOP_MANAGER::getSingleton()->resetItemQuantity();
        mode_ = 7;
        return;
    }
    if (getPartyMemberItemCount(member) == 12) {
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(member));
        showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->haveItemMax(), 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 1;
        return;
    }
    if (status::UseItem::getItemType(MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(activeItem_)) <= 4) {
        close();
        gMaterielMenu_SHOP_EQUIPCHECK.open();
        mode_ = 0;
        return;
    }
    g_TownMenuMessage.openMessageForTALK();
    giveBuyItem();
}

THUMB void MaterielMenu_SHOP_WHOSE::selectYes()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        yesSort();
        break;
    case 2:
        showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->haveWhose(), 0);
        g_TownMenuMessage.setMessageLastCursor(true);
        mode_ = 5;
        break;
    case 3:
        checkMoney();
        break;
    case 4:
        break;
    case 5:
        menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        mode_ = -1;
        break;
    case 6:
        close();
        gMaterielMenu_SHOP_EQUIPCHECK.open();
        break;
    case 7:
        close();
        gMaterielMenu_SHOP_BUYMENU.open();
        break;
    case 8:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(message_);
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        gMaterielMenu_SHOP_ROOT.open();
        gMaterielMenu_SHOP_ROOT.mode_ = 1;
        break;
    }
}

THUMB void MaterielMenu_SHOP_WHOSE::selectNo()
{
    switch (mode_) {
    case 1:
        showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->haveOther(), 0);
        menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        break;
    case 2:
        close();
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->cancel());
        g_TownMenuMessage.addMessageWAITKEY();
        gMaterielMenu_SHOP_ROOT.open();
        gMaterielMenu_SHOP_ROOT.mode_ = 1;
        mode_ = 0;
        break;
    case 3:
        checkMoney();
        break;
    }
}

// the member's items are full: make room?
THUMB void MaterielMenu_SHOP_WHOSE::yesSort()
{
    int member = menuItem_.active_;
    TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(member));
    if (partyMemberHasItemRoom(member) == 0) {
        showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->haveSomething(), MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->haveOther());
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        return;
    }
    sortOutSackWithMember(member);
    showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sortEnd(), 0);
    g_TownMenuMessage.setMessageLastCursor(true);
    if (status::UseItem::getItemType(MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(activeItem_)) <= 4) {
        mode_ = 6;
        return;
    }
    giveBuyItem();
}

THUMB void MaterielMenu_SHOP_WHOSE::checkMoney()
{
    int overItem = 0;
    int haveNoMoney = 0;
    int mes[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        mes[i] = 0;
    }
    int bonus = getBonus();
    if (MaterielMenu_SHOP_MANAGER::getSingleton()->buyItem(activeItem_, menuItem_.active_) == false) {
        overItem = 1;
    }
    if (getPartyGold() < MaterielMenu_SHOP_MANAGER::getSingleton()->getMinPrice()) {
        haveNoMoney = 1;
    }
    int mesCount = MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->checkMoney(overItem, haveNoMoney, mes);
    g_TownMenuMessage.openMessageForTALK();
    if (haveNoMoney) {
        if (mesCount == 1) {
            if (bonus != 0) {
                g_TownMenuMessage.addMessage(bonus);
            }
            g_TownMenuMessage.addMessageNOWAIT(mes[0]);
        } else {
            g_TownMenuMessage.addMessage(mes[0]);
            if (bonus != 0) {
                g_TownMenuMessage.addMessage(bonus);
            }
            g_TownMenuMessage.addMessageNOWAIT(mes[1]);
        }
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        gMaterielMenu_SHOP_ROOT.open();
        gMaterielMenu_SHOP_ROOT.mode_ = 1;
        return;
    }
    if (mesCount == 1) {
        if (bonus != 0) {
            g_TownMenuMessage.addMessage(bonus);
        }
        g_TownMenuMessage.addMessage(mes[0]);
    } else {
        g_TownMenuMessage.addMessage(mes[0]);
        if (bonus != 0) {
            g_TownMenuMessage.addMessage(bonus);
        }
        g_TownMenuMessage.addMessage(mes[1]);
    }
    g_TownMenuMessage.setMessageLastCursor(true);
    for (int i = 0; i < MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount(); i++) {
        MaterielMenu_SHOP_MANAGER::getSingleton()->setItemQuantity(i, 1);
    }
    close();
    gMaterielMenu_SHOP_BUYMENU.open();
    gMaterielMenu_SHOP_BUYMENU.message_ = 1;
}

THUMB void MaterielMenu_SHOP_WHOSE::giveBuyItem()
{
    int member = menuItem_.active_;
    int isBasha = checkPartyMemberCarriage(member, 0);
    int isDeath = isPartyMemberInState(member, 1);
    TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(member));
    g_TownMenuMessage.addMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->getItem(isBasha, isDeath));
    g_TownMenuMessage.setMessageLastCursor(true);
    mode_ = 3;
}

THUMB void MaterielMenu_SHOP_WHOSE::showMessage(int mes1, int mes2)
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(mes1);
    if (mes2 != 0) {
        g_TownMenuMessage.addMessage(mes2);
    }
}

// DQV: on map 155, a third of the purchases come with item 0xB3 in the bag
THUMB int MaterielMenu_SHOP_WHOSE::getBonus()
{
    int message = 0;
    if (data_0209d6cc.mapNo_ == 155 && dssrand::rand(3) == 0) {
        message = MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->equipItem();
        addSackItems(0xb3, 1);
    }
    return message;
}
