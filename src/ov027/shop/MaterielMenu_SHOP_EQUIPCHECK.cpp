// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_EQUIPCHECK.cpp, changed to DQV's
// (the member and item are DqvMaterielMenuState's; MenuBase's execute and
// draw; the bonus item of WHOSE comes here too)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/status/UseItem.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/Random.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyGold();        // DQV: the party's gold
extern "C" int checkPartyMemberCarriage(int member, int);
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int canPartyMemberEquip(int member, int item);     // DQV: 1 if the member takes the item as it is
extern "C" int getPartyMemberEquipItem(int member, int type, int);        // DQV: the member's equipment of the type
extern "C" void equipPartyMemberItem(int member, int slot, int type);  // DQV: equips the member's item
extern "C" int isPartyMemberInState(int member, int);  // DQV: 1 if the member is alive
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag

THUMB void MaterielMenu_SHOP_EQUIPCHECK::menuSetup()
{
    setPartyMode(1);
    mode_ = 0;
    haveItemOver_ = 0;
    bought_ = 0;
    ctrlID_ = g_cmnPartyInfo.unk_c0[0];
    if (MaterielMenu_SHOP_MANAGER::getSingleton()->getShopType() == 33) {
        ctrlID_ = -1;
    }
}

THUMB void MaterielMenu_SHOP_EQUIPCHECK::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            yesAdmin();
        } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            noAdmin();
        }
        return;
    }
    if (mode_ == 0) {
        messageSetup();
    }
}

THUMB void MaterielMenu_SHOP_EQUIPCHECK::yesAdmin()
{
    int haveNoMoney = 0;
    if (getPartyGold() == 0) {
        haveNoMoney = 1;
    }
    switch (mode_) {
    case 0:
        messageSetup();
        break;
    case 1:
        break;
    case 2: {
        // bought and equipped
        int activeItem = unkfunc_dqv_ov019_0217c5ac()->index_;
        int activeChara = unkfunc_dqv_ov019_0217c5ac()->member_;
        int mes[2] = {0, 0};
        for (int i = 0; i < 2; i++) {
            mes[i] = 0;
        }
        int equipType = status::UseItem::getItemType(MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(activeItem));
        if (MaterielMenu_SHOP_MANAGER::getSingleton()->buyItem(activeItem, activeChara) == false) {
            haveItemOver_ = 1;
        }
        int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(activeItem);
        int slot = getPartyMemberItemCount(activeChara) - 1;
        equipPartyMemberItem(activeChara, slot, equipType);
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(activeChara));
        TextAPI::setMACRO0(0xa, 0x40000000, itemID);
        MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->equipCurseItem(mes);
        if (ctrlID_ == -1) {
            cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_MIDDLE);
        } else {
            cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)cmn::g_talkSound.getCharacterVoice(ctrlID_));
        }
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_NONE);
        cmn::g_talkSound.setMessageSound(2, ctrlID_);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(mes[0], mes[1]);
        g_TownMenuMessage.setMessageLastCursor(true);
        if (ctrlID_ == -1) {
            ui_MsgSndSet(cmn::TalkSoundManager::MESSAGESOUND_MIDDLE);
        } else {
            ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID_));
        }
        bought_ = 1;
        mode_ = 5;
        break;
    }
    case 3:
        giveItem();
        break;
    case 4:
        break;
    case 5: {
        int mes[3] = {0, 0, 0};
        for (int i = 0; i < 3; i++) {
            mes[i] = 0;
        }
        int mesCount = MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->checkMoney(haveItemOver_, haveNoMoney, mes);
        checkMoneyMessage(mes, mesCount, haveNoMoney);
        if (haveNoMoney == 1) {
            rerurnRoot();
        } else {
            mode_ = 6;
        }
        break;
    }
    case 6:
        for (int i = 0; i < MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount(); i++) {
            MaterielMenu_SHOP_MANAGER::getSingleton()->setItemQuantity(i, 1);
        }
        if (haveNoMoney == 1) {
            rerurnRoot();
        } else {
            close();
            g_TownMenuMessage.setMessageLastCursor(true);
            unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
            gMaterielMenu_SHOP_BUYMENU.open();
        }
        break;
    }
}

THUMB void MaterielMenu_SHOP_EQUIPCHECK::noAdmin()
{
    int activeChara = unkfunc_dqv_ov019_0217c5ac()->member_;
    int activeItem = unkfunc_dqv_ov019_0217c5ac()->index_;
    int mes[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        mes[i] = 0;
    }
    switch (mode_) {
    case 0:
        messageSetup();
        break;
    case 1:
        break;
    case 2:
        giveItem();
        break;
    case 3: {
        int mesCount = MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->checkMoney(haveItemOver_, 0, mes);
        checkMoneyMessage(mes, mesCount, 0);
        if (status::UseItem::isCurse(getPartyMemberEquipItem(activeChara, status::UseItem::getItemType(MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(activeItem)), 0)) == true) {
            mode_ = 6;
            return;
        }
        for (int i = 0; i < MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount(); i++) {
            MaterielMenu_SHOP_MANAGER::getSingleton()->setItemQuantity(i, 1);
        }
        close();
        gMaterielMenu_SHOP_BUYMENU.open();
        break;
    }
    case 4: {
        if (MaterielMenu_SHOP_MANAGER::getSingleton()->buyItem(activeItem, activeChara) == false) {
            haveItemOver_ = 1;
        }
        int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(activeItem);
        int slot = getPartyMemberItemCount(activeChara) - 1;
        equipPartyMemberItem(activeChara, slot, status::UseItem::getItemType(itemID));
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(activeChara));
        TextAPI::setMACRO0(0xa, 0x40000000, itemID);
        MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->equipCurseItem(mes);
        if (ctrlID_ == -1) {
            cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_MIDDLE);
        } else {
            cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)cmn::g_talkSound.getCharacterVoice(ctrlID_));
        }
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_NONE);
        cmn::g_talkSound.setMessageSound(2, ctrlID_);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(mes[0], mes[1]);
        close();
        gMaterielMenu_SHOP_WHOSE.open();
        gMaterielMenu_SHOP_WHOSE.mode_ = 4;
        break;
    }
    case 5:
        break;
    case 6:
        for (int i = 0; i < MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount(); i++) {
            MaterielMenu_SHOP_MANAGER::getSingleton()->setItemQuantity(i, 1);
        }
        close();
        gMaterielMenu_SHOP_BUYMENU.open();
        break;
    }
}

THUMB void MaterielMenu_SHOP_EQUIPCHECK::giveItem()
{
    int activeChara = unkfunc_dqv_ov019_0217c5ac()->member_;
    int activeItem = unkfunc_dqv_ov019_0217c5ac()->index_;
    int playerIndex = getPartyMemberIndex(activeChara);
    g_TownMenuMessage.close();
    if (MaterielMenu_SHOP_MANAGER::getSingleton()->buyItem(activeItem, activeChara) == false) {
        haveItemOver_ = 1;
    }
    int isBasha = checkPartyMemberCarriage(activeChara, 0);
    int isDeath = isPartyMemberInState(activeChara, 1);
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex);
    showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->getItem(isBasha, isDeath));
    g_TownMenuMessage.setMessageLastCursor(true);
    bought_ = 1;
    mode_ = 5;
}

THUMB void MaterielMenu_SHOP_EQUIPCHECK::messageSetup()
{
    int activeChara = unkfunc_dqv_ov019_0217c5ac()->member_;
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(state->index_);
    int equip = canPartyMemberEquip(activeChara, itemID);
    if (equip == 1) {
        mode_ = 2;
    } else {
        mode_ = 3;
    }
    TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(activeChara));
    TextAPI::setMACRO0(0xa, 0x40000000, itemID);
    showMessage(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->checkEquip(equip));
    g_TownMenuMessage.setYesNo();
}

THUMB void MaterielMenu_SHOP_EQUIPCHECK::showMessage(int mes)
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(mes);
}

THUMB void MaterielMenu_SHOP_EQUIPCHECK::rerurnRoot()
{
    g_TownMenuMessage.addMessageWAITKEY();
    close();
    gMaterielMenu_SHOP_ROOT.open();
    gMaterielMenu_SHOP_ROOT.mode_ = 1;
}

THUMB void MaterielMenu_SHOP_EQUIPCHECK::checkMoneyMessage(int* mes, int mesCount, int haveNoMoney)
{
    // DQV: on map 155, a third of the purchases come with item 0xB3 in the bag
    int bonus = 0;
    if (bought_ == 1 && data_0209d6cc.mapNo_ == 155 && dssrand::rand(3) == 0) {
        bonus = MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->equipItem();
        addSackItems(0xb3, 1);
    }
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
}
