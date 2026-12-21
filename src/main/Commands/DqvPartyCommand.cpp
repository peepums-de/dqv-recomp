// Dragon Quest V: not in DQIV: DQV's party script commands of main (members
// joining, leaving for the bar or the monster keeper, the party's order,
// members by kind or state). Named by address (cmd_dqv_<address>).
#pragma ipa file
#pragma thumb on
#include "main/Commands/CommonCommand.hpp"
#include "main/Commands/DqvScriptCommand.hpp"
#include "main/Commands/CommonScriptCommand.hpp"
#include "main/dss/Random.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MessageWindow.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/UseItem.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "ov001/window/FieldWindowSystem.hpp"
#include "main/CommandParameter/CommandParameter.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/text/TextAPI.hpp"

// DQV: whether the party members param[4..7] (player indexes, or 0x10 and up a
// member's character) are in the party (param[0]: 0 one of them, 1 all of
// them, 2 all of them in the carriage-out party), then whether param[1] holds
// for their state (param[2]: 1 or 2 the member kind, param[3]: 1 alive, 2 dead)
THUMB int cmd_dqv_0202b8b0(int* param)
{
    status::g_Party.setPlayerMode();
    unsigned int member[4];
    member[0] = param[4];
    member[1] = param[5];
    member[2] = param[6];
    member[3] = param[7];
    int match[4] = {1};
    for (int i = 0; i < 4; i++) {
        match[i] = 1;
    }
    int found = 0;
    int count = status::g_Party.getCarriageOutCount();
    int memberCount = 0;
    for (int i = 0; i < 4; i++) {
        if (member[i] != 0) {
            memberCount++;
        }
    }
    if (memberCount == 0) {
        for (int i = 0; i < count; i++) {
            member[i] = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
        }
        memberCount = count;
    }
    switch (param[0]) {
    case 0:
        for (int k = 0; k < memberCount; k++) {
            if (member[k] < 0x10) {
                int index = status::g_Party.getSortIndex(member[k]);
                if (index != -1 && index < count) {
                    found = 1;
                    break;
                }
            } else {
                for (int j = 0; j < count; j++) {
                    if (member[k] == g_MemberStore[status::g_Party.getPlayerStatus(j)->haveStatusInfo_.haveStatus_.playerIndex_].charaIndex_) {
                        found = 1;
                        break;
                    }
                }
            }
            if (found == 1) {
                break;
            }
        }
        break;
    case 1:
        found = 1;
        for (int k = 0; k < memberCount; k++) {
            if (member[k] < 0x10) {
                int index = status::g_Party.getSortIndex(member[k]);
                if (index == -1 || index >= count) {
                    found = 0;
                    break;
                }
            } else {
                int hit = 0;
                for (int j = 0; j < count; j++) {
                    if (member[k] == g_MemberStore[status::g_Party.getPlayerStatus(j)->haveStatusInfo_.haveStatus_.playerIndex_].charaIndex_) {
                        hit = 1;
                        break;
                    }
                }
                if (hit == 0) {
                    found = 0;
                    break;
                }
            }
        }
        break;
    case 2: {
        int hits = 0;
        for (int k = 0; k < memberCount; k++) {
            for (int j = 0; j < count; j++) {
                if (member[k] < 0x10) {
                    if (member[k] == status::g_Party.getPlayerStatus(j)->haveStatusInfo_.haveStatus_.playerIndex_) {
                        hits++;
                        break;
                    }
                } else {
                    if (member[k] == g_MemberStore[status::g_Party.getPlayerStatus(j)->haveStatusInfo_.haveStatus_.playerIndex_].charaIndex_) {
                        hits++;
                        break;
                    }
                }
            }
        }
        if (memberCount == hits) {
            found = 1;
        }
        break;
    }
    }
    if (found == 0) {
        return 0;
    }
    if (param[2] == 0 && param[3] == 0) {
        return 1;
    }
    for (int k = 0; k < memberCount; k++) {
        status::HaveStatusInfo* info = NULL;
        if (member[k] < 0x10) {
            info = &status::g_Party.getPlayerStatusForPlayerIndex(member[k])->haveStatusInfo_;
        } else {
            for (int j = 0; j < count; j++) {
                if (member[k] == g_MemberStore[status::g_Party.getPlayerStatus(j)->haveStatusInfo_.haveStatus_.playerIndex_].charaIndex_) {
                    info = &status::g_Party.getPlayerStatusForPlayerIndex(j)->haveStatusInfo_;
                    break;
                }
            }
        }
        if (param[2] != 0) {
            int kind = 0;
            if (param[2] == 2) {
                kind = 1;
            }
            if (kind == info->haveStatus_.unkfunc_dqv_0200d5f8()) {
                match[k] = 1;
            } else {
                match[k] = 0;
            }
        }
        if (param[3] != 0) {
            if (param[3] == 1) {
                match[k] = !info->isDeath() ? 1 : 0;
            }
            if (param[3] == 2) {
                match[k] = info->isDeath();
            }
        }
    }
    for (int k = 0; k < memberCount; k++) {
        if (match[k] == 1 && param[1] == 1) {
            return 1;
        }
        if (match[k] == 0 && param[1] == 0) {
            return 0;
        }
    }
    if (param[1] == 0) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0202bc04(int* param)
{
    if (cmd_dqv_0202b8b0(param) == 0) {
        return 1;
    }
    return 0;
}

// DQV: data_020ef2f0.unk_40.unk_16 compared with param[1] (param[0] 1: at least, else at most)
THUMB int cmd_dqv_0202bc18(int* param)
{
    int value = data_020ef2f0.unk_40.unk_16;
    if (param[0] == 1) {
        if (value >= (unsigned int)param[1]) {
            return 1;
        }
    } else {
        if (value <= (unsigned int)param[1]) {
            return 1;
        }
    }
    return 0;
}

// DQV: a guest joins the party with the icon param[0]
THUMB int cmd_dqv_0202bc40(int* param)
{
    status::g_Party.unkfunc_dqv_0200bbf0(param[0]);
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

// DQV: the member with the icon param[0] leaves the party
THUMB int cmd_dqv_0202bc5c(int* param)
{
    status::g_Party.setAllPlayerMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (param[0] == status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.getIconIndex()) {
            status::g_Party.del(i);
            break;
        }
    }
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

// DQV: the party is full (8) and so is the bar (0x50)
THUMB int cmd_dqv_0202bcac(int* param)
{
    status::g_Party.setPlayerMode();
    if (status::g_Party.getCount() < 8) {
        return 0;
    }
    if (countMemberStoreAtJisan() >= 0x50) {
        return 1;
    }
    return 0;
}

// DQV: a member leaves for the bar or the keeper (param[0] 0: by player
// index param[1], else the param[1]th member), the bag gets his items
THUMB int cmd_dqv_0202bcd8(int* param)
{
    status::g_Party.setAllPlayerMode();
    int index;
    int player;
    if (param[0] == 0) {
        index = status::g_Party.getSortIndex(param[1]);
        if (index == -1) {
            return 1;
        }
        player = param[1];
    } else {
        player = param[1];
        unsigned int count = status::g_Party.getCount();
        index = player - 1;
        if (count < (unsigned int)index) {
            return 1;
        }
        player = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.playerIndex_;
    }
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    if (info->haveStatus_.type_ == 5) {
        setMemberStoreAtJisan(player, 1);
    } else {
        setMemberStoreAtLuida(player, 1);
    }
    int count = info->haveItem_.getCount();
    int equipped = 0;
    for (int i = 0; i < count; i++) {
        if (info->haveItem_.isEquipment(i) == 1) {
            equipped++;
        }
    }
    for (int i = 0; i < count - equipped; i++) {
        status::g_Party.getHaveItemSack()->add(info->haveItem_.getItem(equipped));
        info->execThrow(equipped);
    }
    TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.playerIndex_);
    status::g_Party.del(index);
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

// DQV: the member param[0] goes first in the carriage-out party
THUMB int cmd_dqv_0202bddc(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int order[4] = {-1};
    for (int i = 0; i < 4; i++) {
        order[i] = -1;
    }
    int count = status::g_Party.getCarriageOutCount();
    int first = status::g_Party.getSortIndex(param[0]);
    if (first == -1) {
        return 1;
    }
    int n = 1;
    order[0] = first;
    for (int i = 0; i < count; i++) {
        if (order[0] != i) {
            order[n] = i;
            n++;
            if (n >= count) {
                break;
            }
        }
    }
    status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

// DQV: the carriage-out party reordered (param[0]: 0 without the member
// param[1], 1 without the param[1]th member, 2 monsters and the hero, 3 no
// monsters); the hero first when nobody is left
THUMB int cmd_dqv_0202be68(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int order[4] = {-1};
    for (int i = 0; i < 4; i++) {
        order[i] = -1;
    }
    int count = status::g_Party.getCarriageOutCount();
    int n = 0;
    switch (param[0]) {
    case 0:
        if (param[1] == 1) {
            return 1;
        }
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
            if (info->haveStatus_.type_ == 5) {
                if (param[1] != g_MemberStore[info->haveStatus_.playerIndex_].charaIndex_) {
                    order[n] = i;
                    n++;
                }
            } else {
                if (param[1] != info->haveStatus_.playerIndex_) {
                    order[n] = i;
                    n++;
                }
            }
        }
        break;
    case 1: {
        int skip = param[1] - 1;
        if (skip >= count) {
            return 1;
        }
        for (int i = 0; i < count; i++) {
            if (i != skip) {
                order[n] = i;
                n++;
            }
        }
        break;
    }
    case 2:
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
            if (info->haveStatus_.type_ == 5 || info->haveStatus_.playerIndex_ == 1) {
                order[n] = i;
                n++;
            }
        }
        break;
    case 3:
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ != 5) {
                order[n] = i;
                n++;
            }
        }
        break;
    }
    if (order[0] == -1) {
        order[0] = status::g_Party.getSortIndex(1);
    }
    status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

// DQV: the hero first, then three humans (param[0] 0) or monsters, the
// living before the dead. The two counts of the first sort are reset and
// count the second (the living and the dead): a counter dropped as unread
// otherwise (docs/DECOMP.md).
THUMB int cmd_dqv_0202bfc4(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int count = status::g_Party.getCount();
    status::g_Party.getCarriageOutCount();
    int humans[8] = {-1};
    for (int i = 0; i < 8; i++) {
        humans[i] = -1;
    }
    int monsters[8] = {-1};
    for (int i = 0; i < 8; i++) {
        monsters[i] = -1;
    }
    int order[4] = {-1};
    for (int i = 0; i < 4; i++) {
        order[i] = -1;
    }
    int humanCount = 0;
    int monsterCount = 0;
    int n = 0;
    int hero = status::g_Party.getSortIndex(1);
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (info->haveStatus_.playerIndex_ != 1) {
            if (info->haveStatus_.type_ == 5) {
                monsters[monsterCount] = i;
                monsterCount++;
            } else {
                humans[humanCount] = i;
                humanCount++;
            }
        }
    }
    order[n++] = hero;
    if (param[0] == 0) {
        for (int i = 0; i < 3; i++) {
            if (humans[i] == -1) {
                break;
            }
            order[n] = humans[i];
            n++;
        }
    } else {
        for (int i = 0; i < 3; i++) {
            if (monsters[i] == -1) {
                break;
            }
            order[n] = monsters[i];
            n++;
        }
    }
    for (int i = 0; i < 8; i++) {
        humans[i] = -1;
        monsters[i] = -1;
    }
    humanCount = 0;
    monsterCount = 0;
    for (int i = 0; i < n; i++) {
        if (status::g_Party.getPlayerStatus(order[i])->haveStatusInfo_.isDeath() == 1) {
            monsters[monsterCount] = order[i];
            monsterCount++;
        } else {
            humans[humanCount] = order[i];
            humanCount++;
        }
    }
    for (int i = 0; i < humanCount; i++) {
        order[i] = humans[i];
    }
    for (int i = 0; i < monsterCount; i++) {
        order[humanCount + i] = monsters[i];
    }
    status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    cmn::GameManager::getSingleton()->resetParty();
    unkfunc_dqv_02034660();
    return 1;
}

THUMB int cmd_dqv_0202c194(int* param)
{
    return 1;
}

