// Dragon Quest V: not in DQIV. The town's trigger for the church after a wipe-out
// (include/ov000/town/DqvTownTriggers.hpp): the party revived and sorted, the priest's
// or the sister's words, the vehicles put back on the world map.
#pragma ipa file
#include "ov000/town/DqvTownTriggers.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"


THUMB DqvTownTrigger0212c004::DqvTownTrigger0212c004()
{
    count_ = 30;
}

THUMB DqvTownTrigger0212c004::~DqvTownTrigger0212c004()
{
}

THUMB int DqvTownTrigger0212c004::check()
{
    if (status::g_BattleResult.playerDemolitionMessage_ != 2) {
    if (count_ == 30) {
        status::g_Party.setAllPlayerMode();
        int index = status::g_Party.getSortIndex(0xf);
        if (index != -1) {
            status::g_Party.del(index);
        }
        int hero = status::g_Party.getSortIndex(1);
        if (status::g_Party.getPlayerStatus(hero)->haveStatusInfo_.isDeath()) {
            status::g_Party.getPlayerStatus(hero)->haveStatusInfo_.revival();
        }
        status::g_Party.setAllPlayerMode();
        int wagon[4] = { -1 };
        for (int i = 0; i < 4; i++) {
            wagon[i] = -1;
        }
        int members[10] = { -1 };
        for (int i = 0; i < 10; i++) {
            members[i] = -1;
        }
        int monsters[10] = { -1 };
        for (int i = 0; i < 10; i++) {
            monsters[i] = -1;
        }
        int others[2] = { -1 };
        for (int i = 0; i < 2; i++) {
            others[i] = -1;
        }
        int memberCount = 0;
        int monsterCount = 0;
        int otherCount = 0;
        unsigned short icon = 0;
        int count = status::g_Party.getCount();
        int outCount = status::g_Party.getCarriageOutCount();
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo& info = status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
            if (info.haveStatus_.type_ == 5) {
                monsters[monsterCount] = info.haveStatus_.playerIndex_;
                monsterCount++;
            } else {
                int record = info.haveStatus_.playerIndex_;
                if (info.haveStatus_.type_ == 4) {
                    if (otherCount == 0) {
                        icon = info.haveStatus_.getIconIndex();
                    }
                    others[otherCount] = record;
                    otherCount++;
                } else {
                    members[memberCount] = record;
                    memberCount++;
                }
            }
        }
        for (int i = 0; i < memberCount; i++) {
            if (members[i] == 1) {
                for (; i > 0; i--) {
                    members[i] = members[i - 1];
                }
                members[0] = 1;
                break;
            }
        }
        for (int i = 0; i < monsterCount; i++) {
            members[memberCount + i] = monsters[i];
        }
        for (int i = 0; i < otherCount; i++) {
            members[monsterCount + memberCount + i] = others[i];
        }
        status::g_Party.unkfunc_dqv_0200bc68();
        for (int i = 0; i < count; i++) {
            status::g_Party.add(members[i], 1);
        }
        status::g_Party.unkfunc_dqv_0200c004();
        for (int i = 0; i < outCount - otherCount; i++) {
            wagon[i] = i;
        }
        status::g_Party.reorder(wagon[0], wagon[1], wagon[2], wagon[3]);
        if (icon != 0) {
            status::g_Party.setAllPlayerMode();
            status::g_Party.getPlayerStatus(count - 1)->haveStatusInfo_.haveStatus_.setIconIndex(icon);
        }
        TownPlayerManager::getSingleton()->resetParty();
        data_020d4678.unk_7c = 0;
        unkfunc_dqv_02034660();
        dss::Fix32Vector3 place = data_020d462c;
        data_020d4638 = place;
        TownPlayerManager::getSingleton()->setLock(1);
        data_020d4678.unk_7c = 1;
    }
    if (count_ <= 0) {
        MapChurchData::load();
        ChurchMessageData::load();
        if (!(char)(MapChurchData::get(data_020d45f8.unk_54)->flags_ & 1)) {
            if ((char)(ChurchMessageData::get(0x2b)->flags_ & 1)) {
                ui_MsgSndSet(0x32);
            } else {
                status::g_BattleResult.playerDemolitionMessage_ = 2;
            }
            TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(ChurchMessageData::get(0x2b)->priest_, 1);
        } else {
            if ((char)(ChurchMessageData::get(0x2b)->flags_ & 1)) {
                if (data_020d45f8.unk_58 == 0x20) {
                    ui_MsgSndSet(0x31);
                } else {
                    ui_MsgSndSet(0x32);
                }
            } else {
                status::g_BattleResult.playerDemolitionMessage_ = 2;
            }
            TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(ChurchMessageData::get(0x2b)->sister_, 1);
        }
        TownPlayerManager::getSingleton()->setLock(0);
        status::g_BattleResult.playerDemolitionMessage_ = 2;
        count_ = 30;
        int vehicle;
        if (data_020d4718.unk_04 == 2) {
            vehicle = MapChurchData::get(data_020d45f8.unk_54)->vehicle2_;
        } else {
            vehicle = MapChurchData::get(data_020d45f8.unk_54)->vehicle_;
        }
        dss::Fix32Vector3 pos;
        pos.vx.value = VehiclesData::get(vehicle)->x_;
        pos.vy.value = VehiclesData::get(vehicle)->y_;
        data_020d4608[1] = pos;
        if (vehicle != 0x1c) {
            pos.vx = 578.5f;
            pos.vy = 2397.0f;
        }
        data_020d4608[0] = pos;
        data_020d4478.unkfunc_dqv_02032438(MapChurchData::get(data_020d45f8.unk_54)->flag_);
        data_020d45f8.unk_74 = 0x70001;
        ChurchMessageData::unload();
        MapChurchData::unload();
    } else {
        count_--;
    }
    return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger0212c004::isEnd()
{
    return 1;
}

THUMB void DqvTownTrigger0212c004::start()
{
    unkfunc_dqv_02044670();
}
