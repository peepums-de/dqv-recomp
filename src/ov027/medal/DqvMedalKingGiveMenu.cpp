// Dragon Quest V: the medal king hands over a prize (overlay 27, DQV's own; the names are ours)
#include "ov027/DqvMedalKing.hpp"
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/status/UseItem.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" unsigned int func_0201cb0c();        // DQV: the party's mini medals
extern "C" void func_0201cb18(unsigned int);    // DQV: sets the party's mini medals
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int canPartyMemberEquip(int member, int item);     // DQV: 1 if the member takes the item as it is
extern "C" void addPartyMemberItem(int member, int item);    // DQV: gives the member an item
extern "C" void equipPartyMemberItem(int member, int slot, int type);  // DQV: equips the member's item
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag

THUMB void DqvMedalKingGiveMenu::menuSetup()
{
    setPartyMode(1);
    mode_ = 0;
    item_ = 0;
}

THUMB void DqvMedalKingGiveMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            selectYes();
        }
        if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            selectNo();
        }
        return;
    }
    if (mode_ == 0) {
        int member = unkfunc_dqv_ov019_0217c5ac()->member_;
        int prize = DqvMedalKing::getPrizeItem();
        TextAPI::setMACRO0(0xa, 0x40000000, prize);
        if (canPartyMemberEquip(member, prize) == 1) {
            DqvMedalKing::showMessage(14, 0, 0);
            mode_ = 1;
        } else {
            TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(member));
            DqvMedalKing::showMessage(13, 0, 0);
            mode_ = 2;
        }
        g_TownMenuMessage.setYesNo();
    }
}

THUMB void DqvMedalKingGiveMenu::selectYes()
{
    g_TownMenuMessage.close();
    switch (mode_) {
    case 0:
        break;
    case 1: {
        // given and equipped
        DqvMedalKing::givePrize();
        int member = unkfunc_dqv_ov019_0217c5ac()->member_;
        int slot = getPartyMemberItemCount(member) - 1;
        item_ = getPartyMemberItem(member, slot);
        equipPartyMemberItem(member, slot, status::UseItem::getItemType(getPartyMemberItem(member, slot)));
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_MIDDLE);
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_NONE);
        cmn::g_talkSound.setMessageSound(2, -1);
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(member));
        TextAPI::setMACRO0(0xa, 0x40000000, item_);
        if (func_0201cb0c() < DqvMedalKing::getPrizePrice(0)) {
            DqvMedalKing::showMessage(15, 16, 19);
            mode_ = 5;
            return;
        }
        DqvMedalKing::showMessage(15, 16, 18);
        g_TownMenuMessage.setYesNo();
        mode_ = 4;
        break;
    }
    case 2:
        DqvMedalKing::givePrize();
        askMore();
        break;
    case 3:
        askMore();
        break;
    case 4:
        unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
        close();
        data_ov019_021848cc.open();
        break;
    case 5:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvMedalKingGiveMenu::selectNo()
{
    g_TownMenuMessage.close();
    switch (mode_) {
    case 0:
        break;
    case 1:
        DqvMedalKing::givePrize();
        askMore();
        break;
    case 2:
        DqvMedalKing::showMessage(18, 0, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 4;
        break;
    case 3:
        break;
    case 4:
        DqvMedalKing::showMessage(19, 0, 0);
        mode_ = 5;
        break;
    case 5:
        break;
    }
}

// another prize, if the medals are enough for one
THUMB void DqvMedalKingGiveMenu::askMore()
{
    if (func_0201cb0c() < DqvMedalKing::getPrizePrice(0)) {
        DqvMedalKing::showMessage(17, 19, 0);
        mode_ = 5;
        return;
    }
    DqvMedalKing::showMessage(17, 18, 0);
    g_TownMenuMessage.setYesNo();
    mode_ = 4;
}

ARM void DqvMedalKingGiveMenu::menuDraw()
{
}

ARM void DqvMedalKingGiveMenu::menuExecute()
{
}

THUMB int DqvMedalKing::getPrizeItem()
{
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    return MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(state->index_);
}

THUMB int DqvMedalKing::getPrizePrice(int index)
{
    return MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(index);
}

THUMB bool DqvMedalKing::canAfford()
{
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    unsigned int price = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(state->index_);
    if (func_0201cb0c() >= price) {
        return true;
    }
    return false;
}

THUMB void DqvMedalKing::givePrize()
{
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    int index = unkfunc_dqv_ov019_0217c5ac()->index_;
    int item = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(index);
    int price = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(index);
    if (member == getPartyMemberCount(0)) {
        addSackItems(item, 1);
    } else {
        addPartyMemberItem(member, item);
    }
    func_0201cb18(func_0201cb0c() - price);
}

THUMB void DqvMedalKing::showMessage(int message1, int message2, int message3)
{
    MedalMessageRecord* record = MedalMessageData::get(message1);
    if ((char)(record->flags & 1) == 1) {
        g_TownMenuMessage.openMessageForTALK();
    } else {
        g_TownMenuMessage.openMessageForMENU();
    }
    g_TownMenuMessage.addMessage(record->message);
    if (message2 != 0) {
        g_TownMenuMessage.addMessage(MedalMessageData::get(message2)->message);
    }
    if (message3 != 0) {
        g_TownMenuMessage.addMessage(MedalMessageData::get(message3)->message);
    }
    ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(g_cmnPartyInfo.unk_c0[0]));
}
