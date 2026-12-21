// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenuPlayerControl.cpp, changed to DQV's
// (Ov018Singleton_02173f9c: the history and status per member in records; the members through
// DQV's accessors; disguised monsters' names written into buffers; the history sorted when the
// members' order changed; condition messages from tables, another set for some members)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuDrawCommon.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int canPartyMemberTakeOrders(int member);       // DQV: the member takes part
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" status::HaveBattleStatus* getPartyMemberBattleStatus(int index);  // DQV: the member's battle status

const int AUTO_COMMAND_NAME_TABLE[6] = {
    0x90000001, 0x90000002, 0x90000005,
    0x90000003, 0x90000004, 0x90000006,
};

Ov018Singleton_02173f9c gOv018Singleton_02173f9c;

THUMB Ov018Singleton_02173f9c* Ov018Singleton_02173f9c::getSingleton()
{
    return &gOv018Singleton_02173f9c;
}

THUMB int Ov018Singleton_02173f9c::getPlayerItemId()
{
    return getPartyMemberItem(activeChara_, activeItem_);
}

THUMB void Ov018Singleton_02173f9c::clear()
{
    setPartyMode(2);
    activeChara_ = -1;
    activeItem_ = -1;
    activeMagic_ = -1;
    targetChara_ = -1;
    for (int i = 0; i < 4; i++) {
        records_[i].second = -1;
        records_[i].first = -1;
        status_[i].hp = 0;
        status_[i].mp = 0;
        status_[i].lv = 1;
        status_[i].hpColor = 0;
        status_[i].condition = 0;
        records_[i].itemId = 0;
        status_[i].conditionChange = 0;
        records_[i].flag = 0;
        records_[i].chara = 0;
    }
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        setNoSelectHistory(i);
        flashStatus(i);
        setMonsterFlag(i);
        records_[i].chara = getPartyMemberIndex(i);
    }
}

THUMB void Ov018Singleton_02173f9c::setup()
{
    clear();
}

THUMB int Ov018Singleton_02173f9c::makePlayerHistory()
{
    int chara = activeChara_;
    if (chara < 0 || chara >= getPartyMemberCount(2)) {
        return 0;
    }
    int oldFirst = records_[chara].first;
    int oldSecond = records_[chara].second;
    status::HaveBattleStatus* hbs = getPartyMemberBattleStatus(chara);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    records_[chara].chara = info->haveStatus_.playerIndex_;
    if (info->haveStatus_.battleCommand_ == COMMAND_DEBUG) {
        records_[chara].second = -1;
        records_[chara].first = -1;
        return 0;
    }
    switch (hbs->getSelectCommand()) {
    case status::HaveBattleStatus::NoSelect:
        getPartyMemberIndex(chara);
        setNoSelectHistory(chara);
        break;
    case status::HaveBattleStatus::Attack:
        setAttackHistory();
        break;
    case status::HaveBattleStatus::Defence:
        setDefenceHistory();
        break;
    case status::HaveBattleStatus::UseAction:
        setUseActionHistory();
        break;
    case status::HaveBattleStatus::UseItem:
        setUseItemHistory();
        break;
    }
    if (oldFirst == records_[chara].first && oldSecond == records_[chara].second) {
        return 0;
    }
    return 1;
}

THUMB int Ov018Singleton_02173f9c::resetPlayerHistory(int playerNum)
{
    status::HaveBattleStatus* hbs = getPartyMemberBattleStatus(playerNum);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(playerNum);
    int oldFirst = records_[playerNum].first;
    int oldSecond = records_[playerNum].second;
    int result = 0;
    setPartyMode(2);
    if (records_[playerNum].chara != getPartyMemberIndex(playerNum)) {
        if (sortHistory()) {
            result = 1;
        }
    }
    if (!canPartyMemberTakeOrders(playerNum)) {
        return 0;
    }
    getPartyMemberIndex(playerNum);
    if (!info->haveStatus_.isGrowType() || info->haveStatus_.battleCommand_ == COMMAND_DEBUG) {
        records_[playerNum].second = -1;
        records_[playerNum].first = -1;
        if (oldFirst == records_[playerNum].first && oldSecond == records_[playerNum].second) {
            return result;
        }
        return 1;
    }
    if (info->haveStatus_.battleCommand_ != COMMAND_MEIREISASERO) {
        setNoSelectHistory(playerNum);
        if (oldFirst == records_[playerNum].first && oldSecond == records_[playerNum].second) {
            return result;
        }
        return 1;
    }
    switch (hbs->getSelectCommand()) {
    case status::HaveBattleStatus::NoSelect:
        setNoSelectHistory(playerNum);
        break;
    case status::HaveBattleStatus::Attack: {
        int group = hbs->selectedGroup_;
        int i;
        for (i = 0; i < g_monster.getCount(); i++) {
            if (group == g_monster.getMonsterGroup(i)) {
                break;
            }
        }
        int monsterIndex = g_monster.getMonsterIndex(i);
        char* name = groupName_;
        if (group != 0) {
            name = otherGroupName_;
        }
        if (i < g_monster.getCount()) {
            records_[playerNum].second = monsterIndex + 0x60000000;
            records_[playerNum].first = 0xe0000005;
            status::MonsterStatus* ms = g_monster.getMonsterStatus(i);
            if (ms->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
                TextAPI::getPlayerNamePlateTextImitation(name, ms->mosyasIndex_, 1);
                records_[playerNum].second = (int)name;
            }
        }
        break;
    }
    case status::HaveBattleStatus::Defence:
        records_[playerNum].second = -1;
        records_[playerNum].first = 0xe0000008;
        break;
    case status::HaveBattleStatus::UseAction: {
        int sel = hbs->selectIndex_;
        records_[playerNum].second = sel + 0x70000000;
        records_[playerNum].first = 0xe0000006;
        if (records_[playerNum].flag != 0) {
            records_[playerNum].first = 0xe000000d;
        }
        if (sel == 0) {
            setNoSelectHistory(playerNum);
        }
        break;
    }
    case status::HaveBattleStatus::UseItem: {
        int item = records_[playerNum].itemId;
        if (item != 0) {
            records_[playerNum].second = item + 0x40000000;
            records_[playerNum].first = 0xe0000007;
        } else {
            setNoSelectHistory(playerNum);
        }
        break;
    }
    }
    if (oldFirst == records_[playerNum].first && oldSecond == records_[playerNum].second) {
        return result;
    }
    return 1;
}

THUMB void Ov018Singleton_02173f9c::setNoSelectHistory(int index)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(index);
    unsigned short player = info->haveStatus_.playerIndex_;
    records_[index].second = -1;
    records_[index].first = -1;
    records_[index].first = AUTO_COMMAND_NAME_TABLE[info->haveStatus_.battleCommand_];
    if (player == 1 || !info->haveStatus_.isGrowType()) {
        records_[index].first = -1;
    }
}

THUMB void Ov018Singleton_02173f9c::setAttackHistory()
{
    status::HaveBattleStatus* hbs = getPartyMemberBattleStatus(activeChara_);
    getPartyMemberStatusInfo(activeChara_);
    int group = hbs->selectedGroup_;
    if (group < 0) {
        status::MonsterStatus* ms = g_monster.getMonsterInGroup(targetChara_, 0);
        records_[activeChara_].second = ms->characterIndex_ + 0x60000000;
        records_[activeChara_].first = 0xe0000005;
        if (ms->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
            TextAPI::getPlayerNamePlateTextImitation(targetName_, ms->mosyasIndex_, 1);
            records_[activeChara_].second = (int)targetName_;
        }
        return;
    }
    int i;
    for (i = 0; i < g_monster.getCount(); i++) {
        if (group == g_monster.getMonsterGroup(i)) {
            break;
        }
    }
    int monsterIndex = g_monster.getMonsterIndex(i);
    char* name = groupName_;
    if (group != 0) {
        name = otherGroupName_;
    }
    if (i < g_monster.getCount()) {
        records_[activeChara_].second = monsterIndex + 0x60000000;
        records_[activeChara_].first = 0xe0000005;
        status::MonsterStatus* ms = g_monster.getMonsterStatus(i);
        if (ms->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
            TextAPI::getPlayerNamePlateTextImitation(name, ms->mosyasIndex_, 1);
            records_[activeChara_].second = (int)name;
        }
    }
}

THUMB void Ov018Singleton_02173f9c::setDefenceHistory()
{
    getPartyMemberBattleStatus(activeChara_);
    getPartyMemberStatusInfo(activeChara_);
    records_[activeChara_].second = -1;
    records_[activeChara_].first = 0xe0000008;
}

THUMB void Ov018Singleton_02173f9c::setUseItemHistory()
{
    status::HaveBattleStatus* hbs = getPartyMemberBattleStatus(activeChara_);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(activeChara_);
    int sel = hbs->selectIndex_;
    if (sel < 0) {
        records_[activeChara_].second = info->haveItem_.getItem(activeItem_) + 0x40000000;
        records_[activeChara_].first = 0xe0000007;
    } else {
        records_[activeChara_].second = info->haveItem_.getItem(sel) + 0x40000000;
        records_[activeChara_].first = 0xe0000007;
    }
    records_[activeChara_].itemId = records_[activeChara_].second;
}

THUMB void Ov018Singleton_02173f9c::setUseActionHistory()
{
    status::HaveBattleStatus* hbs = getPartyMemberBattleStatus(activeChara_);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(activeChara_);
    int sel = hbs->selectIndex_;
    if (sel < 0) {
        int magic = activeMagic_;
        records_[activeChara_].second = info->haveAction_.getAction(magic) + 0x70000000;
        records_[activeChara_].first = 0xe0000006;
        if (records_[activeChara_].flag != 0) {
            records_[activeChara_].first = 0xe000000d;
        }
        if (info->haveAction_.getAction(magic) == 0) {
            setNoSelectHistory(activeChara_);
        }
        return;
    }
    records_[activeChara_].second = sel + 0x70000000;
    records_[activeChara_].first = 0xe0000006;
    if (records_[activeChara_].flag != 0) {
        records_[activeChara_].first = 0xe000000d;
    }
}

THUMB bool Ov018Singleton_02173f9c::flashStatus(int memberNum)
{
    bool changed = false;
    getPartyMemberCount(2);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(memberNum);
    if (flashHP(memberNum)) {
        changed = true;
    }
    if (flashMP(memberNum)) {
        changed = true;
    }
    if (flashCondition(memberNum)) {
        changed = true;
    }
    if (flashHPColor(memberNum)) {
        changed = true;
    }
    status_[memberNum].lv = info->haveStatus_.level_;
    return changed;
}

THUMB bool Ov018Singleton_02173f9c::flashHP(int memberNum)
{
    getPartyMemberCount(2);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(memberNum);
    int old = status_[memberNum].hp;
    status_[memberNum].hp = info->getHp();
    if (old != status_[memberNum].hp) {
        return true;
    }
    return false;
}

THUMB bool Ov018Singleton_02173f9c::flashMP(int memberNum)
{
    getPartyMemberCount(2);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(memberNum);
    int old = status_[memberNum].mp;
    status_[memberNum].mp = info->getMp();
    if (old != status_[memberNum].mp) {
        return true;
    }
    return false;
}

THUMB bool Ov018Singleton_02173f9c::flashHPColor(int memberNum)
{
    getPartyMemberCount(2);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(memberNum);
    int old = status_[memberNum].hpColor;
    status_[memberNum].hpColor = getBattleHpColorIndex(info);
    if (old != status_[memberNum].hpColor) {
        return true;
    }
    return false;
}

THUMB int Ov018Singleton_02173f9c::flashCondition(int memberNum)
{
    getPartyMemberCount(2);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(memberNum);
    int old = status_[memberNum].condition;
    int checks[8] = {5, 7, 1, 0, 6, 3, 2, 4};
    int messages[9] = {
        (int)0xe0000027, (int)0xe000002b, (int)0xe0000029, (int)0xe0000028,
        (int)0xe000002a, (int)0xe0000026, (int)0xe0000025, (int)0xe0000024, 0,
    };
    int otherMessages[9] = {
        (int)0xe0000031, (int)0xe0000035, (int)0xe0000033, (int)0xe0000032,
        (int)0xe0000034, (int)0xe0000030, (int)0xe000002f, (int)0xe000002e, 0,
    };
    int* message = messages;
    if (info->haveStatus_.unkfunc_dqv_0200d5f8() == 1) {
        message = otherMessages;
    }
    if (info->haveStatus_.unkfunc_dqv_0200d5f8() == 2 && unkfunc_dqv_0203f064(info->haveStatus_.playerIndex_) == 2) {
        message = otherMessages;
    }
    status_[memberNum].condition = 0xe0000016;
    status_[memberNum].conditionChange = 0;
    for (int i = 0; messages[i] != 0; i++) {
        if (isFlashCondition(memberNum, checks[i])) {
            status_[memberNum].conditionChange = 1;
            status_[memberNum].condition = message[i];
        }
    }
    if (status_[memberNum].hp == 0) {
        status_[memberNum].conditionChange = 1;
        status_[memberNum].condition = 0xe0000023;
        if (info->haveStatus_.unkfunc_dqv_0200d5f8() == 1) {
            status_[memberNum].condition = 0xe000002d;
        }
        if (info->haveStatus_.unkfunc_dqv_0200d5f8() == 2 && unkfunc_dqv_0203f064(info->haveStatus_.playerIndex_) == 2) {
            status_[memberNum].condition = 0xe000002d;
        }
        if (data_020d4718.unk_04 == 1) {
            status_[memberNum].condition = 0xe000002c;
            if (info->haveStatus_.unkfunc_dqv_0200d5f8() == 1) {
                status_[memberNum].condition = 0xe0000036;
            }
            if (info->haveStatus_.unkfunc_dqv_0200d5f8() == 2 && unkfunc_dqv_0203f064(info->haveStatus_.playerIndex_) == 2) {
                status_[memberNum].condition = 0xe000002d;
            }
        }
    }
    if (old != status_[memberNum].condition) {
        return 1;
    }
    return 0;
}

THUMB int Ov018Singleton_02173f9c::isFlashCondition(int memberNum, int check)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(memberNum);
    switch (check) {
    case 7: {
        int curse = info->isSpell();
        if (!curse) {
            int count = info->haveItem_.getMaxCount();
            for (int i = 0; i < count; i++) {
                if (info->haveItem_.isEquipment(i) == 1 && status::UseItem::isCurse(info->haveItem_.getItem(i))) {
                    curse = 1;
                }
            }
        }
        return curse;
    }
    case 0:
        return info->statusChange_.isEnable((status::StatusChange::Status)0x15);
    case 1: {
        int enable = info->statusChange_.isEnable((status::StatusChange::Status)0x1d);
        if (enable) {
            return info->haveStatus_.getMpMax() != 0;
        }
        return enable;
    }
    case 2:
        return info->statusChange_.isEnable(status::StatusChange::StatusSleep);
    case 3:
        {
            int message = info->statusChange_.getExecMessage1((status::StatusChange::Status)0x1f);
            if (message != 0) {
                return message;
            }
        }
        return info->statusChange_.isEnable((status::StatusChange::Status)0x1f);
    case 4:
        return info->statusChange_.isEnable(status::StatusChange::StatusSpazz);
    case 5:
        return info->statusChange_.isEnable(status::StatusChange::StatusPoison);
    case 6:
        return info->statusChange_.isEnable(status::StatusChange::StatusPoison2);
    }
    return 0;
}

THUMB int Ov018Singleton_02173f9c::getTargetGroup()
{
    int group = records_[activeChara_].targetGroup;
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        if (group == g_monster.getMonsterStatus(i)->characterGroup_ && g_monster.getMonsterStatus(i)->isBattleEnable()) {
            return group;
        }
    }
    return 0;
}

THUMB void Ov018Singleton_02173f9c::setTargetGroup(int group)
{
    records_[activeChara_].targetGroup = group;
}

THUMB void Ov018Singleton_02173f9c::clearTargetMonsterGroup()
{
    for (int i = 0; i < 4; i++) {
        records_[i].targetGroup = 0;
    }
}

THUMB void Ov018Singleton_02173f9c::setMagicPosition(int pos)
{
    getPartyMemberStatusInfo(activeChara_)->haveStatus_.unk_21 = pos;
}

THUMB int Ov018Singleton_02173f9c::getMagicPosition()
{
    return getPartyMemberStatusInfo(activeChara_)->haveStatus_.unk_21;
}

THUMB void Ov018Singleton_02173f9c::setMonsterFlag(int memberNum)
{
    int flag;
    if (getPartyMemberStatusInfo(memberNum)->haveStatus_.type_ == 5) {
        flag = 1;
    } else {
        flag = 0;
    }
    records_[memberNum].flag = flag;
}

// DQV: the records follow their members when the order changed
THUMB int Ov018Singleton_02173f9c::sortHistory()
{
    setPartyMode(2);
    int moved = 0;
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        int chara = getPartyMemberIndex(i);
        if (chara != records_[i].chara) {
            for (int j = 0; j < 4; j++) {
                if (chara == records_[j].chara) {
                    Record temp = records_[i];
                    records_[i] = records_[j];
                    records_[j] = temp;
                    moved = 1;
                }
            }
        }
    }
    return moved;
}
