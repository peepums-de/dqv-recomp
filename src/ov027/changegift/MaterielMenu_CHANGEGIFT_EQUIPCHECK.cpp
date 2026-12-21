// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT_EQUIPCHECK.cpp, changed to DQV's
// (the gift is the shop manager's, paid in casino coins; the messages are the root's)
#include "ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/status/UseItem.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" unsigned int getPartyCasinoCoins();        // DQV: the party's casino coins
extern "C" void setPartyCasinoCoins(unsigned int);    // DQV: sets the party's casino coins
extern "C" int checkPartyMemberCarriage(int member, int);
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int canPartyMemberEquip(int member, int item);     // DQV: 1 if the member takes the item as it is
extern "C" int getPartyMemberEquipItem(int member, int type, int);        // DQV: the member's equipment of the type
extern "C" void addPartyMemberItem(int member, int item);    // DQV: gives the member an item
extern "C" void equipPartyMemberItem(int member, int slot, int type);  // DQV: equips the member's item
extern "C" int isPartyMemberInState(int member, int);  // DQV: 1 if the member is alive
extern "C" int partyMemberHasItemRoom(int member);       // DQV: 1 if the member's items can make room
extern "C" void sortOutSackWithMember(int member);      // DQV: makes room in the member's items
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::menuSetup()
{
    setPartyMode(1);
    mode_ = 0;
    fromBag_ = 0;
    activeChara_ = unkfunc_dqv_ov019_0217c5ac()->member_;
    if (activeChara_ == getPartyMemberCount(0)) {
        fromBag_ = 1;
    }
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    itemID_ = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(state->index_);
}

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::menuDraw()
{
    drawChangeGiftScreen();
}

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            equipYesMessage();
        } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            equipNoMessage();
        }
        return;
    }
    if (mode_ == 0) {
        equipCheck();
    }
}

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::equipCheck()
{
    setPartyMode(1);
    unkfunc_dqv_ov019_0217c5ac();
    if (fromBag_ == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(activeChara_));
    }
    if (fromBag_ == 1) {
        getGift();
        showMessage(7, 0);
        mode_ = 7;
        return;
    }
    if (getPartyMemberItemCount(activeChara_) == 12) {
        showMessage(8, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 1;
        return;
    }
    setMessage();
}

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::equipYesMessage()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        // the member's items are full
        if (partyMemberHasItemRoom(activeChara_) == 1) {
            sortOutSackWithMember(activeChara_);
            showMessage(11, 0);
            mode_ = 4;
            return;
        }
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(activeChara_));
        showMessage(9, 10);
        g_TownMenuMessage.setYesNo();
        mode_ = 5;
        break;
    case 2: {
        // equipped at once
        int type = status::UseItem::getItemType(itemID_);
        getPartyMemberEquipItem(activeChara_, type, 0);
        getGift();
        int slot = getPartyMemberItemCount(activeChara_) - 1;
        equipPartyMemberItem(activeChara_, slot, type);
        if (fromBag_ == 0) {
            TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(activeChara_));
        }
        TextAPI::setMACRO0(0xa, 0x40000000, itemID_);
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_HIGH);
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_NONE);
        cmn::g_talkSound.setMessageSound(2, -1);
        showMessage(14, 15);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(g_cmnPartyInfo.unk_c0[0]));
        mode_ = 7;
        break;
    }
    case 3:
        aliveCheck();
        break;
    case 4:
        setMessage();
        break;
    case 5:
        close();
        gMaterielMenu_CHANGEGIFT_SELECTCHARA.open();
        break;
    case 6:
        showMessage(3, 0);
        unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
        close();
        gMaterielMenu_CHANGEGIFT_SELECTGIFT.open();
        break;
    case 7:
        if (getPartyCasinoCoins() >= MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(0)) {
            showMessage(19, 0);
            g_TownMenuMessage.setYesNo();
            mode_ = 6;
        } else {
            showMessage(20, 0);
            mode_ = 8;
        }
        break;
    case 8:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::equipNoMessage()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        showMessage(10, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 5;
        break;
    case 2:
        aliveCheck();
        break;
    case 3:
    case 5:
        showMessage(19, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 6;
        break;
    case 4:
        break;
    case 6:
        showMessage(20, 0);
        mode_ = 8;
        break;
    }
}

// handed over: what the member says
THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::aliveCheck()
{
    getGift();
    g_TownMenuMessage.openMessageForTALK();
    if (fromBag_ == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(activeChara_));
    }
    if (checkPartyMemberCarriage(activeChara_, 0) == 1) {
        g_TownMenuMessage.addMessage(gMaterielMenu_CHANGEGIFT_ROOT.getMessage(16));
    } else if (isPartyMemberInState(activeChara_, 1) == 0) {
        g_TownMenuMessage.addMessage(gMaterielMenu_CHANGEGIFT_ROOT.getMessage(17));
    } else {
        g_TownMenuMessage.addMessage(gMaterielMenu_CHANGEGIFT_ROOT.getMessage(18));
    }
    mode_ = 7;
}

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::getGift()
{
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    int price = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(state->index_);
    if (fromBag_ == 1) {
        addSackItems(itemID_, 1);
    } else {
        addPartyMemberItem(activeChara_, itemID_);
    }
    setPartyCasinoCoins(getPartyCasinoCoins() - price);
}

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::setMessage()
{
    if (status::UseItem::getItemType(itemID_) > 4) {
        aliveCheck();
        return;
    }
    if (canPartyMemberEquip(activeChara_, itemID_) == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(activeChara_));
        TextAPI::setMACRO0(0xa, 0x40000000, itemID_);
        showMessage(12, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 3;
        return;
    }
    TextAPI::setMACRO0(0xa, 0x40000000, itemID_);
    showMessage(13, 0);
    g_TownMenuMessage.setYesNo();
    mode_ = 2;
}

THUMB void MaterielMenu_CHANGEGIFT_EQUIPCHECK::showMessage(int message1, int message2)
{
    int first = gMaterielMenu_CHANGEGIFT_ROOT.getMessage(message1);
    int second = gMaterielMenu_CHANGEGIFT_ROOT.getMessage(message2);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(first);
    if (second != 0) {
        g_TownMenuMessage.addMessage(second);
    }
}

ARM void MaterielMenu_CHANGEGIFT_EQUIPCHECK::menuExecute()
{
}
