// Dragon Quest V: script commands of main on the party's members (who
// walks, who is in the wagon, kinds, states and stats, the bar's members).
// DQIV has none of them; named by address (cmd_dqv_<address>).
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "main/Commands/CommonCommand.hpp"
#include "main/CommandParameter/CommandParameter.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov005/fld/FieldParts.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/text/DqvNameCheck.hpp"
#include "main/text/TextAPI.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/HaveItemSack.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/StatusChangeOne.hpp"

#include "ov000/town/TownCharacterManager.hpp"

int unkfunc_dqv_0202d404(int index, int kind);
int unkfunc_dqv_0202d458(int index, int kind);
void unkfunc_dqv_0202daf0(int index, int* found, int* item);
int unkfunc_dqv_0202ddb0(int index, int kind, int state);
void unkfunc_dqv_0202dfe8(int index, int type, int kind);

// DQV: a member or the bag (when there is one) has the item param[0]
THUMB int cmd_dqv_0202d1ac(int* param)
{
    for (int i = 0; i < status::g_Party.getCount(); i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.isItem(param[0])) {
            return 1;
        }
    }
    if (status::g_Party.unk_08 != 0 && status::g_Party.getHaveItemSack()->isItem(param[0])) {
        return 1;
    }
    return 0;
}

// DQV: the first living walking member is one of param[3..7] (when given), of
// the kind param[0] and the type param[1] (when given)
THUMB int cmd_dqv_0202d208(int* param)
{
    status::g_Party.setMemberShiftMode();
    status::PlayerStatus* first = status::g_Party.getPlayerStatus(0);
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(0)->haveStatusInfo_;
    int i;
    for (i = 0; i < status::g_Party.getCarriageOutCount(); i++) {
        info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (!info->isDeath()) {
            break;
        }
    }
    int member[5];
    member[0] = param[3];
    member[1] = param[4];
    member[2] = param[5];
    member[3] = param[6];
    member[4] = param[7];
    int found = 0;
    for (int j = 0; j < 5; j++) {
        int m = member[j];
        if (m == info->haveStatus_.playerIndex_) {

            found = 1;
        }
    }
    if (found == 0 && param[3] != 0) {
        return 0;
    }
    if (param[0] != 0 && !unkfunc_dqv_0202d458(i, param[0])) {
        return 0;
    }
    if (param[1] != 0 && !unkfunc_dqv_0202d404(i, param[1])) {
        return 0;
    }
    return 1;
}

THUMB int cmd_dqv_0202d2d0(int* param)
{
    if (cmd_dqv_0202d208(param) == 0) {
        return 1;
    }
    return 0;
}

// DQV: a full carriage-out party (4) reordered, the living first
THUMB int cmd_dqv_0202d2e4(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int count = status::g_Party.getCarriageOutCount();
    if (count < 4) {
        return 1;
    }
    int alive[4] = {-1};
    for (int i = 0; i < 4; i++) {
        alive[i] = -1;
    }
    int dead[4] = {-1};
    for (int i = 0; i < 4; i++) {
        dead[i] = -1;
    }
    int aliveCount = 0;
    int deadCount = 0;
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 1) {
            dead[deadCount] = i;
            deadCount++;
        } else {
            alive[aliveCount] = i;
            aliveCount++;
        }
    }
    for (int i = 0; i < deadCount; i++) {
        alive[aliveCount + i] = dead[i];
    }
    alive[3] = -1;
    status::g_Party.reorder(alive[0], alive[1], alive[2], alive[3]);
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

// DQV: the placement character param[1] takes the pose of the member param[0]
// (two later when the wagon is out)
THUMB int cmd_dqv_0202d3b8(int* param)
{
    int ctrl = getPlacementCtrlId(param[1]);
    status::g_Party.setDisplayMode();
    int member = param[0];
    if (status::g_Party.unkfunc_dqv_02033008() && (unsigned int)param[0] >= 1) {
        member += 2;
    }
    TownPlayerManager* player = TownPlayerManager::getSingleton();
    TownCharacterManager::getSingleton()->setPosing(ctrl, player->partyDraw_.charaIndex_[member]);
    return 1;
}

// DQV: the member's kind (unkfunc_dqv_0200d5f8: 0 for kind 1, 1 for kind 2)
THUMB int unkfunc_dqv_0202d404(int index, int kind)
{
    status::g_Party.setMemberShiftMode();
    status::PlayerStatus* player = status::g_Party.getPlayerStatus(index);
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    if (info->haveStatus_.unkfunc_dqv_0200d5f8() == 0) {
        if (kind != 1) {
            return 0;
        }
    } else if (info->haveStatus_.unkfunc_dqv_0200d5f8() == 1) {
        if (kind != 2) {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

// DQV: the member's type (kind 2: type 3; kind 1: one that grows, not the hero)
THUMB int unkfunc_dqv_0202d458(int index, int kind)
{
    status::g_Party.setMemberShiftMode();
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    if (info->haveStatus_.type_ == 3) {
        if (kind != 2) {
            return 0;
        }
    } else if (info->isGrowType()) {
        if (kind == 2) {
            return 0;
        }
        if (info->haveStatus_.playerIndex_ == 1 && kind == 1) {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

// DQV: a member (param[1]: his player index, 0 any) of the walking party
// (param[0] 0), the carriage (1) or all has room in his bag
THUMB int cmd_dqv_0202d4c4(int* param)
{
    status::g_Party.setPlayerMode();
    int start = 0;
    int end;
    if (param[0] == 0) {
        end = status::g_Party.getCarriageOutCount();
    } else if (param[0] == 1) {
        start = status::g_Party.getCarriageOutCount();
        end = status::g_Party.getCount();
    } else {
        end = status::g_Party.getCount();
    }
    for (int i = start; i < end; i++) {
        if (param[1] == 0) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.getCount() < 0xc) {
                return 1;
            }
        } else if (param[1] == status::g_Party.getPlayerIndex(i)) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.getCount() < 0xc) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

THUMB int cmd_is_party_ride_carriage(int* param)
{
    if (status::PartyStatus::isInsideCarriageForPlayerIndex(param[0])) {
        return 1;
    }
    return 0;
}

// DQV: the member param[0] (a player index, or 0x10 and up a monster's
// character) is in the party
THUMB int cmd_dqv_0202d56c(int* param)
{
    status::g_Party.setAllPlayerMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        int monster;
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ == 5) {
            monster = 1;
        } else {
            monster = 0;
        }
        int index = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
        if ((unsigned int)param[0] >= 0x10) {
            if (monster != 0 && param[0] == g_MemberStore[index].charaIndex_) {
                return 1;
            }
        } else {
            if (monster != 1 && index == param[0]) {
                return 1;
            }
        }
    }
    return 0;
}

// DQV: the member param[0]'s HP (param[1]: 1 full, 2 none, 3 hurt) and MP
// (param[2], the same; it decides when both are given)
THUMB int cmd_dqv_0202d5e4(int* param)
{
    int result = 0;
    status::g_Party.setPlayerMode();
    int index = status::g_Party.getSortIndex(param[0]);
    if (index == -1) {
        return result;
    }
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    if (param[1] != 0) {
        int hp = info->getHp();
        int hpMax = info->getHpMax();
        switch (param[1]) {
        case 1:
            if (hp == hpMax) {
                result = 1;
            }
            break;
        case 2:
            if (hp == 0) {
                result = 1;
            }
            break;
        case 3:
            if (hp != hpMax && hp > 0) {
                result = 1;
            }
            break;
        }
    }
    if (param[2] != 0) {
        int mp = info->getMp();
        int mpMax = info->getMpMax();
        switch (param[2]) {
        case 1:
            if (mp == mpMax) {
                result = 1;
            } else {
                result = 0;
            }
            break;
        case 2:
            if (mp == 0) {
                result = 1;
            } else {
                result = 0;
            }
            break;
        case 3:
            if (mp != mpMax && mp > 0) {
                result = 1;
            }
            break;
        }
    }
    return result;
}

// DQV: as 0x0202D5E4 with two more kinds (4: the percentage, 5: the value,
// at least (sign 0) or below param[3] / param[6]); HP param[1..3], MP param[4..6]
THUMB int cmd_dqv_0202d69c(int* param)
{
    int result = 0;
    status::g_Party.setPlayerMode();
    int index = status::g_Party.getSortIndex(param[0]);
    if (index == -1) {
        return result;
    }
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    if (param[1] != 0) {
        int hp = info->getHp();
        int hpMax = info->getHpMax();
        switch (param[1]) {
        case 1:
            if (hp == hpMax) {
                result = 1;
            }
            break;
        case 2:
            if (hp == 0) {
                result = 1;
            }
            break;
        case 3:
            if (hp != hpMax && hp > 0) {
                result = 1;
            }
            break;
        case 4: {
            unsigned int rate = hp / hpMax * 100;
            if (param[2] == 0) {
                if (rate >= (unsigned int)param[3]) {
                    result = 1;
                }
            } else {
                if (rate < (unsigned int)param[3]) {
                    result = 1;
                }
            }
            break;
        }
        case 5:
            if (param[2] == 0) {
                if ((unsigned int)hp >= (unsigned int)param[3]) {
                    result = 1;
                }
            } else {
                if ((unsigned int)hp < (unsigned int)param[3]) {
                    result = 1;
                }
            }
            break;
        }
    }
    if (param[4] != 0) {
        int mp = info->getMp();
        int mpMax = info->getMpMax();
        switch (param[4]) {
        case 1:
            if (mp == mpMax) {
                result = 1;
            } else {
                result = 0;
            }
            break;
        case 2:
            if (mp == 0) {
                result = 1;
            } else {
                result = 0;
            }
            break;
        case 3:
            if (mp != mpMax && mp > 0) {
                result = 1;
            }
            break;
        case 4: {
            unsigned int rate = mp / mpMax * 100;
            if (param[5] == 0) {
                if (rate >= (unsigned int)param[6]) {
                    result = 1;
                }
            } else {
                if (rate < (unsigned int)param[6]) {
                    result = 1;
                }
            }
            break;
        }
        case 5:
            if (param[5] == 0) {
                if ((unsigned int)mp >= (unsigned int)param[6]) {
                    result = 1;
                }
            } else {
                if ((unsigned int)mp < (unsigned int)param[6]) {
                    result = 1;
                }
            }
            break;
        }
    }
    return result;
}

// DQV: sets the member param[0]'s HP (param[1]: 0 as it is, 1 full, 2 none,
// 3 one, 4 param[3] percent) and MP (param[2]: 0 as it is, 1 full, 2 none,
// 3 param[4] percent)
THUMB int cmd_dqv_0202d7e8(int* param)
{
    status::g_Party.setPlayerMode();
    int index = status::g_Party.getSortIndex(param[0]);
    unsigned short mp;
    unsigned short hp;
    hp = 0;
    mp = 0;

    if (index == -1) {
        return 1;
    }
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    switch (param[1]) {
    case 0:
        hp = info->getHp();
        break;
    case 1:
        hp = info->getHpMax();
        break;
    case 2:
        hp = 0;
        break;

    case 3:
        hp = 1;
        break;
    case 4:
        hp = (unsigned int)(info->getHpMax() * param[3]) / 100;
        break;
    }
    switch (param[2]) {
    case 0:
        mp = info->getMp();
        break;
    case 1:
        mp = info->getMpMax();
        break;
    case 2:
        mp = 0;
        break;
    case 3:
        mp = (unsigned int)(info->getMpMax() * param[4]) / 100;
        break;
    }
    info->setHp(hp);
    info->setMp(mp);
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

// DQV: the members (param[0]: 0 all, 1 walking, 2 in the carriage) or the
// bag (param[1] 0) have one (param[2] 0) or all of the items param[3..6]
THUMB int cmd_dqv_0202d8c4(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int found[4] = {0};
    for (int i = 0; i < 4; i++) {
        found[i] = 0;
    }
    int item[4];
    item[0] = param[3];
    item[1] = param[4];
    item[2] = param[5];
    item[3] = param[6];
    int count = status::g_Party.getCount();
    int out = status::g_Party.getCarriageOutCount();
    switch (param[0]) {
    case 0:
        for (int i = 0; i < count; i++) {
            unkfunc_dqv_0202daf0(i, found, item);
        }
        break;
    case 1:
        for (int i = 0; i < out; i++) {
            unkfunc_dqv_0202daf0(i, found, item);
        }
        break;
    case 2:
        for (int i = out; i < count; i++) {
            unkfunc_dqv_0202daf0(i, found, item);
        }
        break;
    }
    if (param[1] == 0) {
        for (int i = 0; i < status::g_Party.getHaveItemSack()->getCount(); i++) {
            for (int j = 0; j < 4; j++) {
                if (item[j] == status::g_Party.getHaveItemSack()->getItem(i)) {
                    found[j] = 1;
                }
            }
        }
    }
    if (param[2] == 0) {
        if (found[0] == 1 || found[1] == 1 || found[2] == 1 || found[3] == 1) {
            return 1;
        }
    } else {
        if (found[0] == 1 && found[1] == 1 && found[2] == 1 && found[3] == 1) {
            return 1;
        }
    }
    return 0;
}

THUMB int cmd_dqv_0202da04(int* param)
{
    if (cmd_dqv_0202d8c4(param) == 0) {
        return 1;
    }
    return 0;
}

// DQV: the member (param[0] 0: player index param[1], else the param[1]th)
// has one (param[2] 0) or all of the items param[3..6] (0: none asked)
THUMB int cmd_dqv_0202da18(int* param)
{
    status::g_Party.setPlayerMode();
    int found[4] = {0, 0, 0, 0};
    int item[4];
    item[0] = param[3];
    item[1] = param[4];
    item[2] = param[5];
    item[3] = param[6];
    int index;
    if (param[0] == 0) {
        index = status::g_Party.getSortIndex(param[1]);
        if (index == -1) {
            return 0;
        }
    } else {
        index = param[1];
        if ((unsigned int)index >= (unsigned int)status::g_Party.getCount()) {
            return 0;
        }
    }
    unkfunc_dqv_0202daf0(index, found, item);
    if (param[2] == 0) {
        for (int j = 0; j < 4; j++) {
            if (found[j] == 1) {
                return 1;
            }
        }
    } else {
        if ((found[0] == 1 || item[0] == 0) && (found[1] == 1 || item[1] == 0)
            && (found[2] == 1 || item[2] == 0) && (found[3] == 1 || item[3] == 0)) {
            return 1;
        }
    }
    return 0;
}

THUMB int cmd_dqv_0202dadc(int* param)
{
    if (cmd_dqv_0202da18(param) == 0) {
        return 1;
    }
    return 0;
}

// DQV: marks which of the items the member (one that grows) carries
THUMB void unkfunc_dqv_0202daf0(int index, int* found, int* item)
{
    int count;
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    if (info->isGrowType() != 0) {
        count = info->haveItem_.getCount();
        for (int i = 0; i < count; i++) {
            for (int j = 0; j < 4; j++) {
                if (item[j] == info->haveItem_.getItem(i)) {
                    found[j] = 1;
                }
            }
        }
    }
}

// DQV: counts the members of a kind (param[0]) and state (param[2]) among
// all (param[1] 0), the walking party (1) or those in the wagon (2), and
// compares the count with param[4] (param[3]: 0 equal, 1 at most, 2 at least).
// n first counts the members put into wagon[] (nothing reads that count; DQV
// keeps it because it is the same variable as the count compared at the end)
THUMB int cmd_dqv_0202db80(int* param)
{
    status::g_Party.setAllPlayerMode();
    int walking[4] = {-1};
    for (int i = 0; i < 4; i++) {
        walking[i] = -1;
    }
    int wagon[8] = {-1};
    for (int i = 0; i < 8; i++) {
        wagon[i] = -1;
    }
    int count = status::g_Party.getCount();
    status::g_Party.setPlayerMode();
    int out = status::g_Party.getCarriageOutCount();
    int in = count - out;
    int n = 0;
    for (int i = 0; i < out; i++) {
        walking[i] = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
    }
    status::g_Party.setAllPlayerMode();
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        int found;
        int j;
        int player = info->haveStatus_.playerIndex_;
        found = 0;
        for (j = 0; j < out; j++) {
            if (player == walking[j]) {
                found = 1;
                break;
            }
        }
        if (found == 0 && info->haveStatus_.type_ != 4) {
            wagon[n] = player;
            n++;
        }
    }
    n = 0;
    switch (param[1]) {
    case 0:
        for (int i = 0; i < count; i++) {
            if (unkfunc_dqv_0202ddb0(i, param[0], param[2]) == 1) {
                n++;
            }
        }
        break;
    case 1:
        for (int k = 0; k < out; k++) {
            for (int j = 0; j < count; j++) {
                if (walking[k] == status::g_Party.getPlayerStatus(j)->haveStatusInfo_.haveStatus_.playerIndex_) {
                    if (unkfunc_dqv_0202ddb0(j, param[0], param[2]) == 1) {
                        n++;
                    }
                    break;
                }
            }
        }
        break;
    case 2:
        if (status::g_Party.basha_ != 0) {
            for (int k = 0; k < in; k++) {
                for (int j = 0; j < count; j++) {
                    if (wagon[k] == status::g_Party.getPlayerStatus(j)->haveStatusInfo_.haveStatus_.playerIndex_) {
                        // DQV passes k here
                        if (unkfunc_dqv_0202ddb0(k, param[0], param[2]) == 1) {
                            n++;
                        }
                        break;
                    }
                }
            }
        }
        break;
    }
    int ret = 0;
    switch (param[3]) {
    case 0:
        if ((unsigned int)n == param[4]) {
            ret = 1;
        }
        break;
    case 1:
        if ((unsigned int)n <= param[4]) {
            ret = 1;
        }
        break;
    case 2:
        if ((unsigned int)n >= param[4]) {
            ret = 1;
        }
        break;
    }
    return ret;
}

THUMB int cmd_dqv_0202dd9c(int* param)
{
    if (cmd_dqv_0202db80(param) == 0) {
        return 1;
    }
    return 0;
}

// DQV: the member is of the kind (1 not a monster, 2 a monster) and state (1 alive, 2 dead)
THUMB int unkfunc_dqv_0202ddb0(int index, int kind, int state)
{
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    if (kind == 1 && info->haveStatus_.type_ == 5) {
        return 0;
    }
    if (kind == 2 && info->haveStatus_.type_ != 5) {
        return 0;
    }
    if (state == 1) {
        if (!info->isDeath()) {
            return 1;
        }
        return 0;
    }
    if (state == 2) {
        return info->isDeath();
    }
    return 1;
}

// DQV: adds param[3] (subtracts when param[2] is 1) to the member param[0]'s
// stat param[1] (strength, agility, protection, wisdom, luck, HP and MP max)
THUMB int cmd_dqv_0202de08(int* param)
{
    status::g_Party.setPlayerMode();
    int index = status::g_Party.getSortIndex(param[0]);
    if (index == -1) {
        return 1;
    }
    signed char value = param[3];
    if (param[2] == 1) {
        value *= -1;
    }
    status::HaveStatus* status = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_;
    switch (param[1]) {
    case 0:
        status->addStrength(value);
        break;
    case 1:
        status->AddAgility(value);
        break;
    case 2:
        status->addProtection(value);
        break;
    case 3:
        status->addWisdom(value);
        break;
    case 4:
        status->addLuck(value);
        break;
    case 5:
        status->addHpMax(value);
        break;
    case 6:
        status->addMpMax(value);
        break;
    }
    return 1;
}

// DQV: unkfunc_dqv_0202dfe8 (param[2], param[3]) on the member param[1]
// (param[0]: 0 by player index, 1 the nth), the walking party (2), those in
// the wagon (3) or all (4)
THUMB int cmd_dqv_0202dea4(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int walking[4] = {0};
    for (int i = 0; i < 4; i++) {
        walking[i] = 0;
    }
    int wagon[8] = {0};
    for (int i = 0; i < 8; i++) {
        wagon[i] = 0;
    }
    int count = status::g_Party.getCount();
    int out = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < out; i++) {
        walking[i] = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
    }
    int n = 0;
    for (int i = out; i < count; i++) {
        wagon[n] = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
        n++;
    }
    switch (param[0]) {
    case 0: {
        int index = status::g_Party.getSortIndex(param[1]);
        if (index != -1) {
            unkfunc_dqv_0202dfe8(index, param[2], param[3]);
        }
        break;
    }
    case 1: {
        int index = param[1] - 1;
        if (index < count) {
            unkfunc_dqv_0202dfe8(index, param[2], param[3]);
        }
        break;
    }
    case 2:
        for (int i = 0; i < out; i++) {
            unkfunc_dqv_0202dfe8(status::g_Party.getSortIndex(walking[i]), param[2], param[3]);
        }
        break;
    case 3:
        for (int i = 0; i < count - out; i++) {
            unkfunc_dqv_0202dfe8(status::g_Party.getSortIndex(wagon[i]), param[2], param[3]);
        }
        break;
    case 4:
        for (int i = 0; i < count; i++) {
            unkfunc_dqv_0202dfe8(i, param[2], param[3]);
        }
        break;
    }
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

// DQV: on a member: 0 HP 0, 1 HP 1, 2 poisoned, 3 a status by kind (0x24,
// 0x25, 0x26, 0x2D, 0x2E), 4 the statuses cleared
THUMB void unkfunc_dqv_0202dfe8(int index, int type, int kind)
{
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    switch (type) {
    case 0:
        info->setHp(0);
        break;
    case 1:
        info->setHp(1);
        break;
    case 2:
        if (info->isDeath() == 1) {
            break;
        }
        info->statusChange_.setup2((status::StatusChange::Status)0x21, 0);
        break;
    case 3: {
        if (info->isDeath() == 1) {
            break;
        }
        int status = 0;
        switch (kind) {
        case 0:
            status = 0x24;
            break;
        case 1:
            status = 0x25;
            break;
        case 2:
            status = 0x26;
            break;
        case 3:
            status = 0x2d;
            break;
        case 4:
            status = 0x2e;
            break;
        }
        info->statusChange_.setup2((status::StatusChange::Status)status, 0);
        break;
    }
    case 4:
        info->statusChange_.unkfunc_dqv_02012c98();
        break;
    }
}

// DQV: the bar holds all the members it can (0x4C), the four special ones aside
THUMB int cmd_dqv_0202e09c(int* param)
{
    int count = countMemberStoreAtJisan();
    int special = 0;
    if (countMemberStoreKindInUse(0x11)) {
        special++;
    }
    if (countMemberStoreKindInUse(0x3a)) {
        special++;
    }
    if (countMemberStoreKindInUse(0x3b)) {
        special++;
    }
    if (countMemberStoreKindInUse(0x52)) {
        special++;
    }
    if (count - special == 0x4c) {
        return 1;
    }
    return 0;
}

// DQV: a member (below 0xF) or one of a kept monster's three records has bit 2
THUMB int cmd_dqv_0202e0e4(int* param)
{
    if ((unsigned int)param[0] < 0xf) {
        return isMemberStoreAtLuida(param[0]);
    }
    int store = getMemberStoreBase(param[0]);
    for (int i = 0; i < 3; i++) {
        if (isMemberStoreAtJisan(store + i) == 1) {
            return 1;
        }
    }
    return 0;
}

THUMB int cmd_dqv_0202e114(int* param)
{
    data_020d45f8.unk_54 = (unsigned short)param[0];
    return 1;
}

// DQV: the sepia tone, a town request
THUMB int cmd_dqv_0202e128()
{
    DSSAObject::unkfunc_dqv_02053a08(1);
    data_020d46f8[1] = 1;
    return 1;
}
