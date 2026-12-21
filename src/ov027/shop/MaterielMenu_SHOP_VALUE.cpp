// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_VALUE.cpp, changed to DQV's
// (the item is DqvMaterielMenuState's; a sale that ends keeps its last
// message in message_ for the answer)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/UseItem.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int isPartyMemberInState(int member, int);  // DQV: 1 if the member is alive
extern "C" int getSackItemCount();                 // DQV: how many items the bag holds
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item

THUMB void MaterielMenu_SHOP_VALUE::menuSetup()
{
    setPartyMode(1);
    message_ = 0;
    done_ = 0;
    activeChara_ = unkfunc_dqv_ov019_0217c5ac()->member_;
    activeItem_ = unkfunc_dqv_ov019_0217c5ac()->index_;
    page_ = unkfunc_dqv_ov019_0217c5ac()->page_;
    int iname;
    if (activeChara_ == getPartyMemberCount(0)) {
        fromBag_ = 1;
        iname = getSackItem(activeItem_, page_);
    } else {
        fromBag_ = 0;
        iname = getPartyMemberItem(activeChara_, unkfunc_dqv_ov019_0217c5ac()->getItemIndex());
    }
    int price = status::UseItem::getBuyPrice(iname) * MaterielMenu_SHOP_MANAGER::getSingleton()->getSellQuantity();
    int xunit = MaterielMenu_SHOP_MANAGER::getSingleton()->getSellQuantity();
    sellType_ = status::UseItem::getSellType(iname);
    switch (sellType_) {
    case 0:
        TextAPI::setMACRO0(0xa, 0x40000000, iname);
        TextAPI::setMACRO0(0x3e, 0xf0000000, price);
        TextAPI::setMACRO0(0x54, 0xf0000000, xunit);
        if (xunit != 1) {
            showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellPluralSellOK(), 0, 0);
        } else {
            showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellOK(), 0, 0);
        }
        g_TownMenuMessage.setYesNo();
        break;
    case 1: {
        int mes[3] = {0, 0, 0};
        for (int i = 0; i < 3; i++) {
            mes[i] = 0;
        }
        TextAPI::setMACRO0(0xa, 0x40000000, iname);
        if (MaterielMenu_SHOP_MANAGER::getSingleton()->sellOK() == false) {
            MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellNG(true, mes);
            showMessage(mes[0], mes[1], 0);
            message_ = mes[2];
            done_ = 1;
        } else {
            MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellNG(false, mes);
            showMessage(mes[0], mes[1], mes[2]);
            g_TownMenuMessage.setMessageLastCursor(true);
            unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
            unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
        }
        break;
    }
    case 2:
        TextAPI::setMACRO0(0xa, 0x40000000, iname);
        TextAPI::setMACRO0(0x54, 0xf0000000, xunit);
        showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellDifficult(), 0, 0);
        g_TownMenuMessage.setYesNo();
        break;
    }
}

THUMB void MaterielMenu_SHOP_VALUE::menuUpdate()
{
    if (g_TownMenuMessage.isOpen()) {
        setPartyMode(1);
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
    }
}

THUMB void MaterielMenu_SHOP_VALUE::selectYes()
{
    if (done_ == 1) {
        unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
        unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(message_);
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        gMaterielMenu_SHOP_ROOT.open();
        gMaterielMenu_SHOP_ROOT.mode_ = 1;
        return;
    }
    int iname;
    if (fromBag_ == 1) {
        iname = getSackItem(activeItem_, page_);
    } else {
        iname = getPartyMemberItem(activeChara_, unkfunc_dqv_ov019_0217c5ac()->getItemIndex());
    }
    int price = status::UseItem::getBuyPrice(iname) * MaterielMenu_SHOP_MANAGER::getSingleton()->getSellQuantity();
    switch (sellType_) {
    case 0:
        checkHaveMoney();
        break;
    case 1:
        break;
    case 2: {
        TextAPI::setMACRO0(0xa, 0x40000000, iname);
        TextAPI::setMACRO0(0x3e, 0xf0000000, price);
        int xunit = MaterielMenu_SHOP_MANAGER::getSingleton()->getSellQuantity();
        TextAPI::setMACRO0(0x54, 0xf0000000, xunit);
        if (xunit != 1) {
            showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellPluralSellOK(), 0, 0);
        } else {
            showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellOK(), 0, 0);
        }
        g_TownMenuMessage.setYesNo();
        sellType_ = 0;
        break;
    }
    }
}

THUMB void MaterielMenu_SHOP_VALUE::selectNo()
{
    switch (sellType_) {
    case 0: {
        int mes[2] = {0, 0};
        for (int i = 0; i < 2; i++) {
            mes[i] = 0;
        }
        if (MaterielMenu_SHOP_MANAGER::getSingleton()->sellOK() == false) {
            MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->celectNo(true, mes);
            showMessage(mes[0], 0, 0);
            message_ = mes[1];
            done_ = 1;
        } else {
            MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->celectNo(false, mes);
            showMessage(mes[0], mes[1], 0);
            g_TownMenuMessage.setMessageLastCursor(true);
            unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
            unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
        }
        break;
    }
    case 1:
        break;
    case 2:
        unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
        unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
        close();
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->cancel());
        gMaterielMenu_SHOP_ROOT.open();
        gMaterielMenu_SHOP_ROOT.mode_ = 1;
        g_TownMenuMessage.addMessageWAITKEY();
        break;
    }
}

THUMB void MaterielMenu_SHOP_VALUE::checkHaveMoney()
{
    int mes[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        mes[i] = 0;
    }
    int playerMax = getPartyMemberCount(0);
    if (MaterielMenu_SHOP_MANAGER::getSingleton()->sellItem(activeItem_, activeChara_, page_) == true) {
        if (MaterielMenu_SHOP_MANAGER::getSingleton()->sellOK() == false) {
            MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellCurse(true, mes);
            showMessage(mes[0], 0, 0);
            message_ = mes[1];
            done_ = 1;
        } else {
            MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellCurse(false, mes);
            showMessage(mes[0], mes[1], 0);
            g_TownMenuMessage.setMessageLastCursor(true);
            unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
            unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
        }
    } else {
        // too much gold: the first member standing (or the seller) says so
        int target;
        if (activeChara_ == playerMax) {
            int count = 0;
            while (isPartyMemberInState(count, 1) == 1) {
                count++;
                if (count > playerMax) {
                    count = 0;
                    break;
                }
            }
            target = getPartyMemberIndex(count);
        } else {
            target = getPartyMemberIndex(activeChara_);
        }
        TextAPI::setMACRO0(0x12, 0x50000000, target);
        MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellEnd(mes);
        showMessage(mes[0], mes[1], 0);
        message_ = mes[2];
        done_ = 1;
    }
    // the item sold was the last: back to the one before
    int index = activeItem_ + page_ * 6;
    int last = 0;
    if (activeChara_ == playerMax) {
        if (index >= getSackItemCount()) {
            last = 1;
        }
    } else {
        if (index >= getPartyMemberItemCount(activeChara_)) {
            last = 1;
        }
    }
    if (last == 1) {
        activeItem_--;
        if (activeItem_ < 0) {
            activeItem_ = 0;
            page_--;
        }
        if (page_ < 0) {
            page_ = 0;
        }
    }
    unkfunc_dqv_ov019_0217c5ac()->setIndex(activeItem_);
    unkfunc_dqv_ov019_0217c5ac()->setPage(page_);
}

THUMB void MaterielMenu_SHOP_VALUE::showMessage(int mes1, int mes2, int mes3)
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(mes1);
    if (mes2 != 0) {
        g_TownMenuMessage.addMessage(mes2);
    }
    if (mes3 != 0) {
        g_TownMenuMessage.addMessage(mes3);
    }
}

ARM void MaterielMenu_SHOP_VALUE::menuDraw()
{
}

ARM void MaterielMenu_SHOP_VALUE::menuExecute()
{
}
