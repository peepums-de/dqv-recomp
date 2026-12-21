// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/furniture/TownFurnitureItem.cpp, changed to DQV's
// DQV: the mini medal is item 0xD1, item flags come from dq5ds_item_list.dat
#include "ov000/town/TownFurniture.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"

THUMB TownFurnitureItem::TownFurnitureItem()
{
}

THUMB TownFurnitureItem::~TownFurnitureItem()
{
}

THUMB void TownFurnitureItem::setSecondMessage()
{
    status::g_Party.setPlayerMode();
    if (data_ == 0xffff) {
        data_ = 0;
    }
    TextAPI::setMACRO0(0xa, 0x40000000, data_);
    addMessage(0xc44bd, true);
    int result = addPlayerItem();
    for (int i = 0; i < status::g_Party.getCarriageOutCount(); i++) {
        if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
            status::g_Party.getPlayerIndex(i);
            break;
        }
    }
    int item = data_;
    if (item != 0xd1) {
        if ((char)((ItemList::get(item)->flags27 & (1 << 3)) >> 3) || data_ == 0xd1) {
            TownWindowSystem::getSingleton()->waitCommonMessage();
        }
        TextAPI::setMACRO0(0xa, 0x40000000, data_);
        if (result > -1) {
            TextAPI::setMACRO0(0x12, 0x50000000, result);
            addMessage(0xc44c0, true);
            return;
        }
        TextAPI::setMACRO0(0xa, 0x40000000, data_);
        addMessage(0xc44c2, true);
        return;
    }
    if (item == 0xd1 && !data_020d4718.isMedalExplained()) {
        addMessage(0xc45c2, true);
        addMessage(0xc45c3, true);
        data_020d4718.setMedalExplained(1);
    }
}

THUMB void TownFurnitureItem::startRiseup()
{
    if (data_ == 0xd1) {
        index_ = TownRiseupManager::getSingleton()->setupMedal(getFurnPosition());
    } else {
        index_ = TownRiseupManager::getSingleton()->setup(data_, getFurnPosition());
    }
    counter_ = 0;
}

THUMB bool TownFurnitureItem::endRiseup()
{
    TownFurnitureObject::endRiseup();
    return false;
}

THUMB int TownFurnitureItem::addPlayerItem()
{
    status::g_Party.setPlayerMode();
    cmn::PartyTalk::getSingleton()->resetPartyTalk();
    cmn::PartyTalk::getSingleton()->setPreItem(data_);
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016f58(uid_);
    if (data_ == 0xd1) {
        status::g_Party.addPlayerMedalCoin(1);
        return status::g_Party.getPlayerIndex(0);
    }
    for (int i = 0; i < status::g_Party.getCount(); i++) {
        if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.getCount() < 12) {
            status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.add(data_);
            return status::g_Party.getPlayerIndex(i);
        }
    }
    status::g_Party.haveItemSack_.add(data_);
    return -1;
}

THUMB bool TownFurnitureItem::isRiseupEnd()
{
    return TownRiseupManager::getSingleton()->isFinish(index_);
}

THUMB bool TownFurnitureItem::soundStart()
{
    if (counter_ == 0) {
        if (data_ == 0xd1) {
            SoundManager::playRestart(0x2b, 5);
        } else {
            SoundManager::playRestart(0x2c, 10);
        }
    }
    if (counter_ == SOUND_WAIT) {
        TownWindowSystem::getSingleton()->clearCommonMessage();
        if (data_ == 0xd1) {
            data_020d4718.isMedalExplained();
        }
        return true;
    }
    counter_++;
    return false;
}
