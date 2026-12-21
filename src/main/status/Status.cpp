// Dragon Quest V: DQIV's Status.cpp (main 0x0200A5E4-0x0200B4B0): the game's
// state at its start and at an event (the party, the bag, the flags). DQV
// takes an event's party from dq5ds_event_list.dat, its bag from the
// dq5ds_fukuro_*.dat tables and its flags from dq5ds_event_flag.dat.
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "main/status/Status.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/BaseItem.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/GameStatus.hpp"
#include "main/cmn/CommonCounterInfo.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/global/DqvUnk020d45f8.hpp"


int status::Status::flagShopIndex_ = -1;

// DQIV's Status::initialize
THUMB void initializeStatus()
{
    unkfunc_dqv_0203e4b4(0);
    status::g_Party.clear();
    status::g_Party.unkfunc_dqv_0200bc68();
    status::g_Party.unk_08 = 1;
    status::UseAction::initialize();
    status::HaveBattleStatus::initialize();
    status::UseItem::initialize();
    status::BaseItem::initialize();
    status::g_Shop.initialize();
    g_Stage.initialize();
    data_020d4478.initialize();
    data_020d4718.initialize();
    data_020d4274.initialize();
    status::g_BattleResult.initialize();
    g_Option.initialize();
    data_020d432c.initialize();
    data_020d42ac.initialize();
    data_020d43ac.initialize();
    status::g_Game.initialize();
    data_020ef2f0.clear();
    data_020f3348.unkfunc_dqv_02043a30();
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016ad8();
    data_020f0ed8.initialize();
}

THUMB void status::Status::initialize_character()
{
    g_Party.unkfunc_dqv_0200bc68();
    setEventParty(0x1c);
    g_Party.setBattleMode();
    g_Party.getCount();
}

THUMB void status::Status::setEventParty(unsigned int index)
{
    EventListRecord* event = 0;
    int found = 0;
    g_cmnPartyInfo.rideOnType_ = (cmn::PARTY_RIDE_ON_TYPE)0;
    EventListData::load();
    for (unsigned int i = 0; i < EventListData::s_table.count_; i++) {
        if (index == EventListData::get(i)->mapNo_) {
            event = EventListData::get(i);
            found = i;
            break;
        }
    }
    g_Party.clear();
    g_Party.unkfunc_dqv_0200bc68();
    if (index >= 0x1d) {
        g_Party.basha_ = 1;
    } else {
        g_Party.basha_ = 0;
    }
    g_Party.setGold(event->gold_);
    g_Party.unk_08 = 1;
    g_Party.getHaveItemSack()->clear();
    int period = (signed char)(event->period_ & 0xf);
    int member = 0;
    do {
        unsigned char chara = unkfunc_dqv_0200b11c(period, event->member_);
        g_Party.add(chara, 1);
        member++;
        event = EventListData::get(member + found);
    } while (event->mapNo_ == 0);
    EventListData::get(found);
    g_Party.setAllPlayerMode();
    data_020d4718.unkfunc_dqv_020326dc((signed char)(EventListData::get(found)->period_ & 0xf));
    if (index - 0x14d <= 2) {
        data_020d4718.unkfunc_dqv_020326dc(5);
    }
    data_020d445c = (signed char)(EventListData::get(found)->period_ & 0xf) - 1;
    HaveAction::learnedLevel81_ = 0;
    HaveAction::learnedLevel42_ = 0;
    member = 0;
    do {
        int chara = EventListData::get(member + found)->member_;
        chara = unkfunc_dqv_0200b11c(period, chara);
        PlayerStatus* player = g_Party.getPlayerStatus(member);
        player->setup(chara);
        player->levelup(EventListData::get(member + found)->level_);
        player->haveStatusInfo_.clearAllItem();
        player->haveStatusInfo_.setItemEquipment(EventListData::get(member + found)->equipment_[0]);
        player->haveStatusInfo_.setItemEquipment(EventListData::get(member + found)->equipment_[1]);
        player->haveStatusInfo_.setItemEquipment(EventListData::get(member + found)->equipment_[2]);
        player->haveStatusInfo_.setItemEquipment(EventListData::get(member + found)->equipment_[3]);
        player->haveStatusInfo_.setItemEquipment(EventListData::get(member + found)->equipment_[4]);
        if (member == 0) {
            FukuroWeaponData::load();
            FukuroArmorData::load();
            FukuroItemData::load();
            unkfunc_dqv_0200ab8c(index);
            unkfunc_dqv_0200abe8(index);
            unkfunc_dqv_0200acc0(index);
            FukuroWeaponData::unload();
            FukuroArmorData::unload();
            FukuroItemData::unload();
        }
        player->haveStatusInfo_.haveStatus_.battleCommand_ = 5;
        member++;
    } while (EventListData::get(member + found)->mapNo_ == 0);
    EventFlagData::load();
    if (EventFlagData::get(index)->member_) {
        g_Party.add(EventFlagData::get(index)->member_, 1);
    }
    EventFlagData::unload();
    int hero = g_Party.getSortIndex(1);
    if (index >= 0x34) {
        g_Party.getPlayerStatus(hero)->haveStatusInfo_.haveAction_.add(0, 0x81, 0);
    }
    if (index >= 0x108) {
        g_Party.getPlayerStatus(hero)->haveStatusInfo_.haveAction_.add(0x42, 0, 0);
    }
    setEventFlag(index);
    if (data_020d432c.check(0xd9)) {
        data_020d4718.unkfunc_dqv_0203262c(0, 1);
    } else {
        data_020d4718.unkfunc_dqv_0203262c(0, 0);
    }
    if (data_020d432c.check(0xef)) {
        data_020d4718.unkfunc_dqv_0203262c(1, 1);
    } else {
        data_020d4718.unkfunc_dqv_0203262c(1, 0);
    }
    if (data_020d432c.check(0x19a)) {
        data_020d4718.unkfunc_dqv_0203262c(3, 1);
    } else {
        data_020d4718.unkfunc_dqv_0203262c(3, 0);
    }
    if (data_020d432c.check(0x176)) {
        data_020d45f8.unk_5c = 1;
    } else {
        data_020d45f8.unk_5c = 0;
    }
    dss::Fix32Vector3 pos;
    EventListRecord* record = EventListData::get(found);
    char* name = record->mapName_;
    if (name[0] == 'M' && name[1] == 'I') {
        pos.vx.value = 0x13cb0c;
        pos.vy.value = 0x81cf84;
        pos.vz.value = 0;
        data_020d4608[0] = pos;
    } else {
        pos.vx = 578.5f;
        pos.vy = 2397.0f;
        pos.vz = 0L;
        data_020d4608[0] = pos;
    }
    if (index == 0x40) {
        g_cmnPartyInfo.rideOnType_ = (cmn::PARTY_RIDE_ON_TYPE)2;
    }
    EventListData::unload();
}

THUMB void status::Status::unkfunc_dqv_0200ab8c(int index)
{
    if (FukuroWeaponData::get(index)->item_[0]) {
        g_Party.getHaveItemSack()->add(FukuroWeaponData::get(index)->item_[0]);
    }
}

THUMB void status::Status::unkfunc_dqv_0200abe8(int index)
{
    if (!FukuroArmorData::get(index)->item_[0]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroArmorData::get(index)->item_[0]);
    if (!FukuroArmorData::get(index)->item_[2]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroArmorData::get(index)->item_[2]);
    if (!FukuroArmorData::get(index)->item_[1]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroArmorData::get(index)->item_[1]);
}

THUMB void status::Status::unkfunc_dqv_0200acc0(int index)
{
    if (!FukuroItemData::get(index)->item_[0]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[0]);
    if (!FukuroItemData::get(index)->item_[1]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[1]);
    if (!FukuroItemData::get(index)->item_[2]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[2]);
    if (!FukuroItemData::get(index)->item_[3]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[3]);
    if (!FukuroItemData::get(index)->item_[4]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[4]);
    if (!FukuroItemData::get(index)->item_[5]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[5]);
    if (!FukuroItemData::get(index)->item_[6]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[6]);
    if (!FukuroItemData::get(index)->item_[7]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[7]);
    if (!FukuroItemData::get(index)->item_[8]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[8]);
    if (!FukuroItemData::get(index)->item_[9]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[9]);
    if (!FukuroItemData::get(index)->item_[10]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[10]);
    if (!FukuroItemData::get(index)->item_[11]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[11]);
    if (!FukuroItemData::get(index)->item_[12]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[12]);
    if (!FukuroItemData::get(index)->item_[13]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[13]);
    if (!FukuroItemData::get(index)->item_[14]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[14]);
    if (!FukuroItemData::get(index)->item_[15]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[15]);
    if (!FukuroItemData::get(index)->item_[16]) {
        return;
    }
    g_Party.getHaveItemSack()->add(FukuroItemData::get(index)->item_[16]);
}

THUMB int status::Status::unkfunc_dqv_0200b11c(int period, int member)
{
    if (period >= 2 && (member == 3 || member == 6 || member == 0x10)) {
        return member + 1;
    }
    return member;
}

THUMB void status::Status::setEventFlag(unsigned int index)
{
    EventFlagData::load();
    data_020d432c.clear();
    for (unsigned int i = 0; i <= index; i++) {
        EventFlagRecord* record = EventFlagData::get(i);
        if (record->scenario_[0]) {
            data_020d432c.set(record->scenario_[0]);
        }
        if (record->scenario_[1]) {
            data_020d432c.set(record->scenario_[1]);
        }
        if (record->scenario_[2]) {
            data_020d432c.set(record->scenario_[2]);
        }
        if (record->scenario_[3]) {
            data_020d432c.set(record->scenario_[3]);
        }
        if (record->scenario_[4]) {
            data_020d432c.set(record->scenario_[4]);
        }
        if (record->scenario_[5]) {
            data_020d432c.set(record->scenario_[5]);
        }
        if (record->scenario_[6]) {
            data_020d432c.set(record->scenario_[6]);
        }
        if (record->scenario_[7]) {
            data_020d432c.set(record->scenario_[7]);
        }
        if (record->scenario_[8]) {
            data_020d432c.set(record->scenario_[8]);
        }
        if (record->scenario_[9]) {
            data_020d432c.set(record->scenario_[9]);
        }
        if (record->scenario_[10]) {
            data_020d432c.set(record->scenario_[10]);
        }
        if (record->scenario_[11]) {
            data_020d432c.set(record->scenario_[11]);
        }
    }
    EventFlagRecord* record = EventFlagData::get(index);
    if (record->flag_[0]) {
        data_020d432c.set(record->flag_[0]);
    }
    if (record->flag_[1]) {
        data_020d432c.set(record->flag_[1]);
    }
    if (record->flag_[2]) {
        data_020d432c.set(record->flag_[2]);
    }
    if (record->flag_[3]) {
        data_020d432c.set(record->flag_[3]);
    }
    if (record->flag_[4]) {
        data_020d432c.set(record->flag_[4]);
    }
    if (record->flag_[5]) {
        data_020d432c.set(record->flag_[5]);
    }
    if ((char)((record->byte_1 & (1 << 1)) >> 1)) {
        data_020d432c.set(1);
    }
    if ((char)((record->byte_1 & (1 << 2)) >> 2)) {
        data_020d432c.set(2);
    }
    if ((char)((record->byte_1 & (1 << 3)) >> 3)) {
        data_020d432c.set(3);
    }
    if ((char)((record->byte_1 & (1 << 4)) >> 4)) {
        data_020d432c.set(4);
    }
    if ((char)((record->byte_1 & (1 << 5)) >> 5)) {
        data_020d432c.set(5);
    }
    if ((char)((record->byte_1 & (1 << 6)) >> 6)) {
        data_020d432c.set(6);
    }
    if ((char)((record->byte_1 & (1 << 7)) >> 7)) {
        data_020d432c.set(7);
    }
    if ((char)((record->byte_2 & (1 << 0)) >> 0)) {
        data_020d432c.set(8);
    }
    if ((char)((record->byte_2 & (1 << 1)) >> 1)) {
        data_020d432c.set(9);
    }
    if ((char)((record->byte_2 & (1 << 2)) >> 2)) {
        data_020d432c.set(10);
    }
    if ((char)((record->byte_2 & (1 << 3)) >> 3)) {
        data_020d432c.set(11);
    }
    if ((char)((record->byte_2 & (1 << 4)) >> 4)) {
        data_020d432c.set(12);
    }
    if ((char)((record->byte_2 & (1 << 5)) >> 5)) {
        data_020d432c.set(13);
    }
    if ((char)((record->byte_2 & (1 << 6)) >> 6)) {
        data_020d432c.set(14);
    }
    if ((char)((record->byte_2 & (1 << 7)) >> 7)) {
        data_020d432c.set(15);
    }
    if ((char)((record->byte_3 & (1 << 0)) >> 0)) {
        data_020d432c.set(16);
    }
    if ((char)((record->byte_3 & (1 << 1)) >> 1)) {
        data_020d432c.set(17);
    }
    if ((char)((record->byte_3 & (1 << 2)) >> 2)) {
        data_020d432c.set(18);
    }
    if ((char)((record->byte_3 & (1 << 3)) >> 3)) {
        data_020d432c.set(19);
    }
    if ((char)((record->byte_1 & (1 << 0)) >> 0)) {
        data_020d432c.set(20);
    }
    g_Stage.unk_dqv_ac = 0;
    EventFlagData::unload();
}

THUMB void status::Status::setFlagShopIndex(int index)
{
    flagShopIndex_ = index;
}

THUMB void status::Status::setFlagShopExec()
{
    if (flagShopIndex_ != -1) {
        EventListData::load();
        char floor[10];
        dss::memset(floor, 0, 10);
        dss::strcpy_s(floor, 10, EventListData::get(flagShopIndex_)->mapName_);
        EventListData::unload();
        initializeStatus();
        setEventParty(flagShopIndex_);
        flagShopIndex_ = -1;
    }
}
