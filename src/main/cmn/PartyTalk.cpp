// Dragon Quest V: DQIV's PartyTalk.cpp (what the party says when asked),
// rewritten: the lines come from the period's table for the map, with
// conditions, priorities, yes/no lines and the speakers' voices; a kept
// monster talks when no line is found.
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Random.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/HaveItemSack.hpp"

cmn::PartyTalk cmn::PartyTalk::s_partyTalk;

THUMB cmn::PartyTalk* cmn::PartyTalk::getSingleton()
{
    return &s_partyTalk;
}

THUMB void cmn::PartyTalk::unkfunc_dqv_02016ad8()
{
    for (int i = 0; i < 50; i++) {
        partyTalkMessage_[i].clear();
    }
    for (int i = 0; i < 20; i++) {
        saveMessage_[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        unk_1254[i] = 0;
    }
    partyTalkNo_ = 0;
    mesCount_ = 0;
    saveMessageCount_ = 0;
    floor_ = 0;
    unk_1253 = 0;
    prevItem_ = 0;
    saveMessageFlag_ = 0;
    findPriorityMessage_ = 0;
    size_ = 0;
    preMessage_ = 0;
    period_ = 0;
    unk_1268 = 0;
    unk_1260 = 0;
    unk_126a = 0;
}

THUMB void cmn::PartyTalk::setPartyTalkMessage()
{
    status::g_Party.setDisplayMode();
    for (int i = 0; i < 50; i++) {
        partyTalkMessage_[i].clear();
    }
    partyTalkNo_ = 0;
    mesCount_ = 0;
    saveMessageFlag_ = 0;
    findPriorityMessage_ = 0;
    size_ = 0;
    period_ = data_020d4718.unk_04;
    carriageOutCount_ = status::g_Party.getCarriageOutCount();
    floor_ = data_0209d6cc.mapNo_;
    if (floor_ == 999) {
        switch (data_0209d6cc.getFieldType()) {
        case 0:
            floor_ = 0x385;
            break;
        case 1:
            floor_ = 0x387;
            break;
        case 2:
            floor_ = 0x386;
            break;
        case 3:
            floor_ = 0x388;
            break;
        }
    }
    int hero = status::g_Party.getSortIndex(1);
    if (hero == -1) {
        partyTalkMessage_[0].message[0] = 0xc428a;
        partyTalkMessage_[0].count = 1;
        return;
    }
    if (status::g_Party.getPlayerStatus(hero)->haveStatusInfo_.isDeath() == 1) {
        partyTalkMessage_[0].message[0] = 0xc428a;
        partyTalkMessage_[0].count = 1;
        return;
    }
    int alive = 0;
    for (int i = 0; i < carriageOutCount_; i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (!info->isDeath() || info->haveStatus_.type_ == 4) {
            alive++;
        }
    }
    if (alive <= 1) {
        partyTalkMessage_[0].message[0] = 0xc4288;
        partyTalkMessage_[0].count = 1;
        return;
    }
    if (data_0209d6cc.mapType_ == 0x5d) {
        period_ = 2;
    }
    switch (period_) {
    case 1:
        PartyTalkYounen::load();
        PartyTalkYounenIndexData::load();
        size_ = PartyTalkYounenIndexData::s_table.count_;
        break;
    case 2:
        PartyTalkSeinen::load();
        PartyTalkSeinenIndexData::load();
        size_ = PartyTalkSeinenIndexData::s_table.count_;
        break;
    case 3:
        PartyTalkSounen::load();
        PartyTalkSounenIndexData::load();
        size_ = PartyTalkSounenIndexData::s_table.count_;
        break;
    case 5:
        PartyTalkEnding::load();
        PartyTalkEndingIndexData::load();
        size_ = PartyTalkEndingIndexData::s_table.count_;
        break;
    }
    unkfunc_dqv_02016f84();
    if (mesCount_ != 0) {
        partyTalkNo_ = dssrand::rand(mesCount_);
        if (saveMessageFlag_ == 1) {
            unkfunc_dqv_02018114();
            unk_1253++;
            PartyTalkRecord* record = unkfunc_dqv_020173d0(partyTalkMessage_[partyTalkNo_].record);
            unkfunc_dqv_020180ac(record->kind, record->flag);
        }
    }
    switch (period_) {
    case 1:
        PartyTalkYounen::unload();
        PartyTalkYounenIndexData::unload();
        break;
    case 2:
        PartyTalkSeinen::unload();
        PartyTalkSeinenIndexData::unload();
        break;
    case 3:
        PartyTalkSounen::unload();
        PartyTalkSounenIndexData::unload();
        break;
    case 5:
        PartyTalkEnding::unload();
        PartyTalkEndingIndexData::unload();
        break;
    }
}

THUMB void cmn::PartyTalk::resetPartyTalk()
{
    preMessage_ = 0;
    unk_1253 = 0;
    prevItem_ = 0;
    unk_1268 = 0;
    unk_1260 = 0;
    unk_1258 = 0;
    for (int i = 0; i < 4; i++) {
        unk_1254[i] = 0;
    }
    unk_126a = 0;
    cmn::GameManager::getSingleton()->playerManager_->unk_a0 = 0;
}

THUMB void cmn::PartyTalk::unkfunc_dqv_02016ea8()
{
    preMessage_ = 0;
    unk_1253 = 0;
    unk_1258 = 0;
    for (int i = 0; i < 4; i++) {
        unk_1254[i] = 0;
    }
    unk_126a = 0;
}

THUMB void cmn::PartyTalk::setExitNo(int exitNo)
{
    if (data_020d4678.returnBookFlag_ == 1) {
        data_020d4678.returnBookFlag_ = 0;
        return;
    }
    lastExit_ = exitNo;
    prevItem_ = 0;
    unk_1268 = 0;
    unk_1260 = 0;
    unk_1253 = 0;
    unk_1258 = 1;
    for (int i = 0; i < 4; i++) {
        unk_1254[i] = 0;
    }
    unk_126a = 0;
    status::g_BattleResult.playerFirstAttack_ = 0;
}

THUMB void cmn::PartyTalk::setPreItem(int itemId)
{
    prevItem_ = itemId;
}

THUMB void cmn::PartyTalk::unkfunc_dqv_02016f4c(int item)
{
    unk_1268 = item;
}

THUMB void cmn::PartyTalk::unkfunc_dqv_02016f58(int uid)
{
    unk_1260 = uid;
}

THUMB void cmn::PartyTalk::unkfunc_dqv_02016f64(int monster)
{
    if (unk_126a != 4) {
        unk_1254[unk_126a] = monster;
        unk_126a++;
    }
}
THUMB void cmn::PartyTalk::unkfunc_dqv_02016f84()
{
    int zone = 2;
    if (data_020d4478.unkfunc_dqv_02031f2c() == 2) {
        zone = 4;
    }
    int level = 0;
    int start = 0;
    int end = 0;
    unkfunc_dqv_0201818c(&start, &end);
    for (; level < 10 && findPriorityMessage_ == 0; level++) {
        for (int i = start; i < end; i++) {
            PartyTalkRecord* record = unkfunc_dqv_020173d0(i);
            if ((signed char)(record->flags & 1) == 1) {
                continue;
            }
            if (level != record->level) {
                continue;
            }
            if (record->onFlag && !data_020d432c.check(record->onFlag)) {
                continue;
            }
            if (record->offFlag && data_020d432c.check(record->offFlag) == 1) {
                continue;
            }
            if (record->zone && zone != record->zone) {
                continue;
            }
            if (record->preMessage && preMessage_ != record->preMessage) {
                continue;
            }
            if (record->cond1) {
                if (!unkfunc_dqv_02017568(record->cond1, record->arg1)) {
                    continue;
                }
                if (record->cond2 && !unkfunc_dqv_02017568(record->cond2, record->arg2)) {
                    continue;
                }
            }
            if (record->member) {
                int chara = unkfunc_dqv_02017940(record->member);
                int found = 0;
                for (int j = 0; j < carriageOutCount_; j++) {
                    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(j)->haveStatusInfo_;
                    int index = info->haveStatus_.playerIndex_;
                    if (info->haveStatus_.type_ == 4) {
                        index = status::g_Party.unkfunc_dqv_0200bce8();
                    }
                    if (index == chara && (!info->isDeath() || info->haveStatus_.type_ == 4)) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    continue;
                }
            }
            if (record->message) {
                unkfunc_dqv_02017a5c(record->message, i);
                if (mesCount_ == 50) {
                    level = 10;
                    break;
                }
            }
        }
    }
    if (mesCount_ != 0) {
        return;
    }
    // no line: a kept monster talks
    int count = 0;
    signed char kinds[4] = {0};
    for (int i = 0; i < 4; i++) {
        kinds[i] = 0;
    }
    partyTalkMessage_[0].count = 1;
    for (int i = 0; i < carriageOutCount_; i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (info->haveStatus_.type_ == 5 && !info->isDeath()) {
            kinds[count] = info->haveStatus_.charaIndex_;
            count++;
        }
    }
    if (status::g_Party.unkfunc_dqv_0200bce8() == 0x10 && data_020d432c.check(0x35f) == 1) {
        kinds[count] = 0x10;
        count++;
    }
    if (count == 0) {
        if (status::g_Party.unkfunc_dqv_02033030() == 1) {
            partyTalkMessage_[0].message[0] = 0xc428d;
            partyTalkMessage_[0].sound[0] = 0x32;
            return;
        }
        partyTalkMessage_[0].message[0] = 0xc4292;
        return;
    }
    int r = dssrand::rand(count + 1);
    if (r == count) {
        if (status::g_Party.unkfunc_dqv_02033030() == 1) {
            partyTalkMessage_[0].message[0] = 0xc428d;
            partyTalkMessage_[0].sound[0] = 0x32;
            return;
        }
        for (int i = 0; i < carriageOutCount_; i++) {
            status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
            if (info->haveStatus_.playerIndex_ != 1 && info->haveStatus_.type_ != 5 && !info->isDeath()) {
                partyTalkMessage_[0].message[0] = 0xc4292;
                return;
            }
        }
    }
    int pick = dssrand::rand(count);
    PartyTalkMonsterData::load();
    int kind = kinds[pick];
    int offset = 0;
    if (!g_Stage.isEncount()) {
        offset = 0x46;
    }
    int index = kind + offset - 0x10;
    int monster;
    PartyTalkMonsterRecord* record;
    if (kind == 0x56) {
        monster = 0x56;
        if (offset == 0x46) {
            record = PartyTalkMonsterData::get(0x8e);
        } else {
            record = PartyTalkMonsterData::get(0x8c);
        }
    } else if (kind == 0x57) {
        monster = 0x57;
        if (offset == 0x46) {
            record = PartyTalkMonsterData::get(0x8f);
        } else {
            record = PartyTalkMonsterData::get(0x8d);
        }
    } else {
        record = PartyTalkMonsterData::get(index);
        monster = record->kind_;
    }
    partyTalkMessage_[0].message[0] = record->message_;
    int members[3] = {0};
    for (int i = 0; i < 3; i++) {
        members[i] = 0;
    }
    int found = 0;
    for (int i = 0; i < carriageOutCount_; i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (info->haveStatus_.type_ == 5 && !info->isDeath()) {
            int player = info->haveStatus_.playerIndex_;
            if (monster == g_MemberStore[player].charaIndex_) {
                members[found] = player;
                found++;
            }
        }
    }
    int member;
    if (found <= 1) {
        member = members[0];
    } else {
        member = members[dssrand::rand(found)];
    }
    partyTalkMessage_[0].unk_56 = member;
    int sound = 0x30;
    switch (record->sound_) {
    case 0x13:
        sound = 0x33;
        break;
    case 0x14:
        sound = 0x32;
        break;
    case 0x15:
        sound = 0x31;
        break;
    }
    partyTalkMessage_[0].sound[0] = sound;
    PartyTalkMonsterData::unload();
}

THUMB cmn::PartyTalkRecord* cmn::PartyTalk::unkfunc_dqv_020173d0(int index)
{
    PartyTalkRecord* record = 0;
    switch (period_) {
    case 1:
        record = (PartyTalkRecord*)PartyTalkYounen::s_table.get(index, PartyTalkYounen::s_buffer, PartyTalkYounen::s_file, PartyTalkYounen::s_arg);
        break;
    case 2:
        record = (PartyTalkRecord*)PartyTalkSeinen::s_table.get(index, PartyTalkSeinen::s_buffer, PartyTalkSeinen::s_file, PartyTalkSeinen::s_arg);
        break;
    case 3:
        record = (PartyTalkRecord*)PartyTalkSounen::s_table.get(index, PartyTalkSounen::s_buffer, PartyTalkSounen::s_file, PartyTalkSounen::s_arg);
        break;
    case 5:
        record = (PartyTalkRecord*)PartyTalkEnding::s_table.get(index, PartyTalkEnding::s_buffer, PartyTalkEnding::s_file, PartyTalkEnding::s_arg);
        break;
    }
    return record;
}

THUMB cmn::PartyTalkIndexRecord* cmn::PartyTalk::unkfunc_dqv_0201749c(int index)
{
    PartyTalkIndexRecord* record = 0;
    switch (period_) {
    case 1:
        record = (PartyTalkIndexRecord*)PartyTalkYounenIndexData::s_table.get(index, PartyTalkYounenIndexData::s_buffer, PartyTalkYounenIndexData::s_file, PartyTalkYounenIndexData::s_arg);
        break;
    case 2:
        record = (PartyTalkIndexRecord*)PartyTalkSeinenIndexData::s_table.get(index, PartyTalkSeinenIndexData::s_buffer, PartyTalkSeinenIndexData::s_file, PartyTalkSeinenIndexData::s_arg);
        break;
    case 3:
        record = (PartyTalkIndexRecord*)PartyTalkSounenIndexData::s_table.get(index, PartyTalkSounenIndexData::s_buffer, PartyTalkSounenIndexData::s_file, PartyTalkSounenIndexData::s_arg);
        break;
    case 5:
        record = (PartyTalkIndexRecord*)PartyTalkEndingIndexData::s_table.get(index, PartyTalkEndingIndexData::s_buffer, PartyTalkEndingIndexData::s_file, PartyTalkEndingIndexData::s_arg);
        break;
    }
    return record;
}

THUMB int cmn::PartyTalk::unkfunc_dqv_02017568(int kind, int arg)
{
    int ret = 0;
    switch (kind) {
    case 1:
        if (data_020d432c.check(arg) == 1) {
            ret = 1;
        }
        break;
    case 2:
        if (!data_020d432c.check(arg)) {
            ret = 1;
        }
        break;
    case 3:
        if (data_020d42ac.check(arg) == 1) {
            ret = 1;
        }
        break;
    case 4:
        if (!data_020d42ac.check(arg)) {
            ret = 1;
        }
        break;
    case 5:
        if (data_020d43ac.check(arg) == 1) {
            ret = 1;
        }
        break;
    case 6:
        if (!data_020d43ac.check(arg)) {
            ret = 1;
        }
        break;
    case 7:
        if (!unkfunc_dqv_020179fc(arg)) {
            ret = 1;
        }
        break;
    case 8:
        ret = unkfunc_dqv_020179fc(arg);
        break;
    case 9:
        if (prevItem_ == arg) {
            ret = 1;
        }
        break;
    case 10: {
        int index = status::g_Party.getSortIndex(unkfunc_dqv_02017940(arg));
        if (index != -1 && index < status::g_Party.getCarriageOutCount() && !status::g_Party.getPlayerStatus(index)->haveStatusInfo_.isDeath()) {
            ret = 1;
        }
        break;
    }
    case 11:
        if (status::g_Party.getSortIndex(unkfunc_dqv_02017940(arg)) == 0) {
            ret = 1;
        }
        break;
    case 12:
        if (arg == 0x10 && period_ > 1) {
            arg = 0x11;
        }
        ret = 0;
        for (int i = 0; i < 4; i++) {
            if (arg == unk_1254[i]) {
                ret = 1;
            }
        }
        break;
    case 14:
        if (unk_1258 == 1) {
            ret = 1;
        }
        break;
    case 15:
        if (unk_1260 == arg) {
            ret = 1;
        }
        break;
    case 16:
        ret = status::g_BattleResult.playerFirstAttack_;
        break;
    case 19: {
        char utf[25];
        char name[25] = "\x83\x70\x83\x93\x83\x63";
        convertSjisToUtf8(utf, 25, name);
        if (dss::strcmp(g_MemberStore[13].name_, utf)) {
            ret = 1;
        }
        break;
    }
    case 20:
        if (unkfunc_dqv_020179fc(0xd8) == 1 || unkfunc_dqv_020179fc(0xd9) == 1 || unkfunc_dqv_020179fc(0xda) == 1) {
            ret = 1;
        }
        break;
    case 21: {
        int digit = data_020f0ed8.unkfunc_dqv_02042640();
        if (digit == 5) {
            switch (data_020f0ed8.unkfunc_dqv_02042928()) {
            case 2:
                digit = 5;
                break;
            case 1:
                digit = 6;
                break;
            case 0:
                digit = 7;
                break;
            }
        }
        if (arg / 1000000 == digit) {
            ret = 1;
        }
        if (arg % 1000000 / 100000 == digit) {
            ret = 1;
        }
        if (arg % 100000 / 10000 == digit) {
            ret = 1;
        }
        if (arg % 10000 / 1000 == digit) {
            ret = 1;
        }
        if (arg % 1000 / 100 == digit) {
            ret = 1;
        }
        if (arg % 100 / 10 == digit) {
            ret = 1;
        }
        if (arg % 10 == digit) {
            ret = 1;
        }
    }
    case 22: {
        status::g_Party.unkfunc_dqv_0200c004();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ == 5) {
                ret = 1;
                break;
            }
        }
        status::g_Party.setDisplayMode();
        break;
    }
    case 23:
        if (unk_1268 == arg) {
            ret = 1;
        }
        break;
    case 24: {
        int first = ret;
        int second = ret;
        unkfunc_dqv_020181d8(&first, &second);
        if (!first && !second) {
            ret = 1;
        }
        break;
    }
    case 25:
        if (lastExit_ == arg) {
            ret = 1;
        }
        break;
    case 26:
        ret = g_Stage.isEncount();
        break;
    case 27:
        if (!g_Stage.isEncount()) {
            ret = 1;
        }
        break;
    case 28: {
        int index = status::g_Party.getSortIndex(unkfunc_dqv_02017940(arg));
        if (index == -1 || index >= status::g_Party.getCarriageOutCount()) {
            ret = 1;
        } else if (status::g_Party.getPlayerStatus(index)->haveStatusInfo_.isDeath() == 1) {
            ret = 1;
        }
        break;
    }
    case 29: {
        int first = status::g_Party.getSortIndex(0xd);
        int second = status::g_Party.getSortIndex(0xe);
        if (first != -1 && second != -1 && !status::g_Party.getPlayerStatus(first)->haveStatusInfo_.isDeath()
            && !status::g_Party.getPlayerStatus(second)->haveStatusInfo_.isDeath()) {
            ret = 1;
        }
        break;
    }
    }
    return ret;
}

THUMB int cmn::PartyTalk::unkfunc_dqv_02017940(int member)
{
    switch (member) {
    case 1:
        return 2;
    case 2:
        if (period_ == 1) {
            return 3;
        }
        return 4;
    case 3:
        return 5;
    case 4:
        if (period_ == 1) {
            return 6;
        }
        return 7;
    case 5:
        return 8;
    case 6:
        return 9;
    case 7:
        return 0xa;
    case 8:
        return 0xb;
    case 9:
        return 0xc;
    case 10:
        return 0xf;
    case 12:
        if (data_020d432c.check(0xeb) == 1) {
            return 4;
        }
        if (data_020d432c.check(0xec) == 1) {
            return 9;
        }
        return 0xa;
    case 13:
        return 0xd;
    case 14:
        return 0xe;
    }
    if (member == 0x10 && period_ > 1) {
        member = 0x11;
    }
    return getMemberStoreBase(member);
}

THUMB int cmn::PartyTalk::unkfunc_dqv_020179fc(int item)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int found = 0;
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.isItem(item)) {
            found = 1;
            break;
        }
    }
    if (!found) {
        found = status::g_Party.getHaveItemSack()->isItem(item);
    }
    status::g_Party.setDisplayMode();
    return found;
}

THUMB void cmn::PartyTalk::unkfunc_dqv_02017a5c(int message, int index)
{
    if (unk_1253 == 3) {
        return;
    }
    for (int i = 0; i < saveMessageCount_; i++) {
        if (message == saveMessage_[i]) {
            return;
        }
    }
    PartyTalkRecord* record = unkfunc_dqv_020173d0(index);
    int count = 0;
    int sound = record->sound;
    int flag = record->flag;
    switch (record->kind) {
    case 10:
        if (data_020d432c.check(flag) == 1) {
            count = sound % 10;
        }
        break;
    case 11:
        if (!data_020d432c.check(flag)) {
            count = sound % 10;
        }
        break;
    case 12:
        if (unkfunc_dqv_020179fc(flag) == 1) {
            count = sound % 10;
        }
        break;
    case 13:
        if (!unkfunc_dqv_020179fc(flag)) {
            count = sound % 10;
        }
        break;
    case 14: {
        int who = status::g_Party.getSortIndex(unkfunc_dqv_02017940(flag));
        if (who < carriageOutCount_ && who != -1 && !status::g_Party.getPlayerStatus(who)->haveStatusInfo_.isDeath()) {
            count = sound % 10;
        }
        break;
    }
    case 15:
        for (int i = count; i < carriageOutCount_; i++) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ == 5) {
                count = sound % 10;
                break;
            }
        }
        break;
    case 16: {
        int first = status::g_Party.getSortIndex(0xd);
        int second = status::g_Party.getSortIndex(0xe);
        if ((first != -1 && first < carriageOutCount_) || (second != -1 && second < carriageOutCount_)) {
            count = sound % 10;
        }
        break;
    }
    case 17: {
        int first = count;
        int second = count;
        unkfunc_dqv_020181d8(&first, &second);
        if (first == 1 || second == 1) {
            count = sound % 10;
        }
        break;
    }
    }
    unkfunc_dqv_02017e2c(record, count);
    int speaker = sound / 10000;
    int voice = sound % 10000 / 1000;
    if (speaker) {
        if (speaker == 9) {
            partyTalkMessage_[mesCount_].sound[6] = 0x31;
        } else {
            partyTalkMessage_[mesCount_].sound[speaker - 1] = 0x30;
        }
    }
    if (voice) {
        signed char who = status::g_Party.getSortIndex(unkfunc_dqv_02017940(record->flag));
        if (who == -1) {
            partyTalkMessage_[mesCount_].record = index;
            mesCount_++;
            saveMessageFlag_ = 1;
            findPriorityMessage_ = 1;
            return;
        }
        int talk = cmn::g_talkSound.getPlayerVoice(status::g_Party.getPlayerStatus(who)->haveStatusInfo_.getIconIndex());
        switch (voice) {
        case 1:
        case 2:
        case 3:
            partyTalkMessage_[mesCount_].sound[voice] = talk;
            break;
        case 4:
            if (who == 1) {
                signed char last = partyTalkMessage_[mesCount_].count - 1;
                for (int i = 1; i < last; i++) {
                    partyTalkMessage_[mesCount_].message[i] = partyTalkMessage_[mesCount_].message[i + 1];
                }
                partyTalkMessage_[mesCount_].count = last;
            } else {
                partyTalkMessage_[mesCount_].sound[4] = talk;
            }
            break;
        case 5:
            partyTalkMessage_[mesCount_].sound[1] = talk;
            partyTalkMessage_[mesCount_].sound[3] = talk;
            break;
        case 6: {
            signed char last = partyTalkMessage_[mesCount_].count - 1;
            for (int i = 1; i < last; i++) {
                partyTalkMessage_[mesCount_].message[i] = partyTalkMessage_[mesCount_].message[i + 1];
            }
            partyTalkMessage_[mesCount_].count = last;
            partyTalkMessage_[mesCount_].sound[1] = talk;
            break;
        }
        case 7:
            partyTalkMessage_[mesCount_].sound[1] = talk;
            partyTalkMessage_[mesCount_].sound[2] = talk;
            break;
        case 8:
            partyTalkMessage_[mesCount_].sound[2] = talk;
            partyTalkMessage_[mesCount_].sound[4] = talk;
            break;
        case 9:
            partyTalkMessage_[mesCount_].sound[2] = talk;
            partyTalkMessage_[mesCount_].sound[3] = talk;
            break;
        }
    }
    partyTalkMessage_[mesCount_].record = index;
    mesCount_++;
    saveMessageFlag_ = 1;
    findPriorityMessage_ = 1;
}

THUMB void cmn::PartyTalk::unkfunc_dqv_02017e2c(cmn::PartyTalkRecord* record, int count)
{
    int code = record->sound % 1000;
    int message = record->message;
    int chara = unkfunc_dqv_02017940(record->member);
    int before;
    int rest = code % 100;
    int middle = rest / 10;
    if (record->kind == 9 || record->kind == 0x16) {
        before = code / 100;
        int no = rest % 10;
        partyTalkMessage_[mesCount_].count += before;
        partyTalkMessage_[mesCount_].counts[0] = before;
        for (int i = 0; i < before; i++) {
            partyTalkMessage_[mesCount_].message[i] = message + i;
        }
        message += before;
        partyTalkMessage_[mesCount_].count += middle;
        partyTalkMessage_[mesCount_].counts[1] = middle;
        for (int i = 0; i < middle; i++) {
            partyTalkMessage_[mesCount_].message[before + i] = message + i;
        }
        message += middle;
        partyTalkMessage_[mesCount_].count += no;
        partyTalkMessage_[mesCount_].counts[2] = no;
        for (int i = 0; i < no; i++) {
            partyTalkMessage_[mesCount_].message[before + middle + i] = message + i;
        }
        partyTalkMessage_[mesCount_].yesno = 1;
    } else {
        for (int i = 0; i < middle; i++) {
            partyTalkMessage_[mesCount_].message[i] = message + i;
        }
        if (middle == 0) {
            count = rest % 10;
        }
        for (int i = 0; i < count; i++) {
            partyTalkMessage_[mesCount_].message[middle + i] = message + middle + i;
        }
        partyTalkMessage_[mesCount_].count = middle + count;
    }
    if (record->kind == 0x12) {
        partyTalkMessage_[mesCount_].yesno = 2;
    }
    int who;
    if (chara == 0xf) {
        who = status::g_Party.getSortIndex(1);
    } else if (chara == status::g_Party.unkfunc_dqv_0200bce8()) {
        who = status::g_Party.getSortIndex(8);
    } else {
        who = status::g_Party.getSortIndex(chara);
    }
    int icon = status::g_Party.getPlayerStatus(who)->haveStatusInfo_.getIconIndex();
    for (int i = 0; i < partyTalkMessage_[mesCount_].count; i++) {
        partyTalkMessage_[mesCount_].sound[i] = cmn::g_talkSound.getPlayerVoice(icon);
    }
}

THUMB void cmn::PartyTalk::unkfunc_dqv_020180ac(int kind, int flag)
{
    switch (kind) {
    case 1:
        data_020d432c.set(flag);
        break;
    case 2:
        data_020d432c.remove(flag);
        break;
    case 3:
        data_020d42ac.set(flag);
        break;
    case 4:
        data_020d42ac.remove(flag);
        break;
    case 5:
        data_020d43ac.set(flag);
        break;
    case 6:
        data_020d43ac.remove(flag);
        break;
    }
}

THUMB void cmn::PartyTalk::unkfunc_dqv_02018114()
{
    if (saveMessageCount_ == 20) {
        for (int i = 0; i < 19; i++) {
            saveMessage_[i] = saveMessage_[i + 1];
        }
        saveMessage_[saveMessageCount_ - 1] = partyTalkMessage_[partyTalkNo_].message[0];
    } else {
        saveMessage_[saveMessageCount_] = partyTalkMessage_[partyTalkNo_].message[0];
        saveMessageCount_++;
    }
}

THUMB void cmn::PartyTalk::setPreMessageNo(int mesNo)
{
    preMessage_ = mesNo;
    unk_1253 = 0;
}

THUMB void cmn::PartyTalk::unkfunc_dqv_0201818c(int* start, int* end)
{
    for (unsigned int i = 0; i < size_; i++) {
        PartyTalkIndexRecord* record = unkfunc_dqv_0201749c(i);
        if (floor_ == record->floor) {
            int first = record->start;
            *start = first;
            *end = first + record->count;
            return;
        }
    }
}

THUMB void cmn::PartyTalk::unkfunc_dqv_020181d8(int* first, int* second)
{
    char utf1[25];
    char utf2[25];
    char name1[25] = "\x83\x53\x83\x8d\x83\x58\x83\x65";
    char name2[25] = "\x82\xb2\x82\xeb\x82\xb7\x82\xc4";
    convertSjisToUtf8(utf1, 25, name1);
    convertSjisToUtf8(utf2, 25, name2);
    if (dss::strcmp(g_MemberStore[13].name_, utf1) == 0 || dss::strcmp(g_MemberStore[13].name_, utf2) == 0) {
        *first = 1;
    }
    if (dss::strcmp(g_MemberStore[14].name_, utf1) == 0 || dss::strcmp(g_MemberStore[14].name_, utf2) == 0) {
        *second = 1;
    }
}
