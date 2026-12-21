// Dragon Quest V: from DQIV-DECOMP's src/ov003/status/MonsterStatus.cpp, changed to DQV's
// DQV: a monster's record comes from dq5ds_monster.dat (MonsterLevelData, through
// loadMonsterData), its values packed in bits; Mosyas can copy a party member
// (unkfunc_dqv_0200bb30); the chance to join the party after the battle
// (unkfunc_dqv_02129b08) is new.
#include "ov003/status/MonsterStatus.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"

static MonsterDataRecord* s_monsterData;

static int unkfunc_dqv_02129b40(int rate);
static int unkfunc_dqv_02129bf0(int rate);
static int unkfunc_dqv_02129ca0(int rate);

// DQV: a monster's record from dq5ds_monster.dat
THUMB static void loadMonsterData(int index)
{
    s_monsterData = MonsterLevelData::get(index);
}

THUMB status::MonsterStatus::MonsterStatus()
{
    unk_dqv_520 = 0;
    eventFlag_.clear();
}

THUMB status::MonsterStatus::~MonsterStatus()
{
}

THUMB void status::MonsterStatus::setup(int monsterGroup, int monsterIndex, int sortIndex)
{
    characterGroup_ = monsterGroup;
    characterIndex_ = monsterIndex;
    sortIndex_ = sortIndex;
    characterType_ = MONSTER;
    CharacterStatus::setup(MONSTER, monsterGroup, monsterIndex);
    unk_dqv_520 = 0;
    type_.flag_ = 0;
    loadMonsterData(monsterIndex);
    if ((char)((s_monsterData->resist[5] & 0xc0) >> 6)) {
        type_.flag_ |= 1;
    }
    if ((char)((s_monsterData->resist[6] & 0xc0) >> 6)) {
        type_.flag_ |= 4;
    }
}

THUMB void status::MonsterStatus::cleanup()
{
    type_.flag_ = 0;
    characterIndex_ = -1;
}

THUMB bool status::MonsterStatus::isEnable()
{
    if (characterIndex_ != -1) {
        return true;
    }
    return false;
}

THUMB bool status::MonsterStatus::isBattleEnable()
{
    if (characterIndex_ == -1) {
        return false;
    }
    if (haveStatusInfo_.isDeath()) {
        return false;
    }
    if (haveBattleStatus_.escape_ == 0) {
        return true;
    }
    return false;
}

THUMB bool status::MonsterStatus::isBeingEnable()
{
    if (characterIndex_ != -1) {
        return true;
    }
    return false;
}

THUMB int status::MonsterStatus::getDropItem()
{
    loadMonsterData(characterIndex_);
    int item = getHaveDropItem();
    int dropItem = 0;

    switch ((char)(s_monsterData->unk32 & 0xf)) {
    case 0:
        dropItem = 0;
        break;
    case 1:
        dropItem = item;
        break;
    case 2:
        if (dssrand::rand(8) == 0) {
            dropItem = item;
        }
        break;
    case 3:
        if (dssrand::rand(0x10) == 0) {
            dropItem = item;
        }
        break;
    case 4:
        if (dssrand::rand(0x20) == 0) {
            dropItem = item;
        }
        break;
    case 5:
        if (dssrand::rand(0x40) == 0) {
            dropItem = item;
        }
        break;
    case 6:
        if (dssrand::rand(0x80) == 0) {
            dropItem = item;
        }
        break;
    case 7:
        if (dssrand::rand(0x100) == 0) {
            dropItem = item;
        }
        break;
    case 8:
        if (dssrand::rand(0x1000) == 0) {
            dropItem = item;
        }
        break;
    }
#ifdef DQ5_PC
    if (PC_CheatOn(PC_CHEAT_DROP)) {  // Cheats > Monsters always drop their item (after the roll, as the Thor's)
        dropItem = item;
    }
#endif
    return dropItem;
}

THUMB unsigned short status::MonsterStatus::getHaveDropItem()
{
    return s_monsterData->item;
}

THUMB void status::MonsterStatus::print()
{
}

THUMB void status::MonsterStatus::printAction()
{
}

THUMB void status::MonsterStatus::naturalRecovery()
{
    if (haveStatusInfo_.isDeath()) {
        return;
    }
    loadMonsterData(characterIndex_);
    int heal = 0;
    switch ((char)((s_monsterData->flags29 & 0x30) >> 4)) {
    case 0:
        heal = 0;
        break;
    case 1:
        heal = dssrand::rand(9) + 0x10;
        break;
    case 2:
        heal = dssrand::rand(0xd) + 0x2c;
        break;
    case 3:
        heal = dssrand::rand(0x15) + 0x5a;
        break;
    }
    haveStatusInfo_.addBaseHp(heal);
}

THUMB void status::MonsterStatus::setStartStatus()
{
    loadMonsterData(characterIndex_);
    bool flag = false;
    switch ((char)((s_monsterData->resist[0] & 0xc) >> 2)) {
    case 0:
        flag = false;
        break;
    case 1:
        if (dssrand::rand(4) == 0) {
            flag = true;
        }
        break;
    case 2:
        if (dssrand::rand(2) == 0) {
            flag = true;
        }
        break;
    case 3:
        flag = true;
        break;
    }
    if (flag) {
        loadMonsterData(characterIndex_);
        switch ((char)(s_monsterData->resist[0] & 3)) {
        case 0:
            haveStatusInfo_.statusChange_.setup2(StatusChange::StatusSleep, true);
            break;
        case 1:
            haveStatusInfo_.statusChange_.setup(0x25, true);
            break;
        }
    }
}

THUMB void status::MonsterStatus::execStartOfRound()
{
    haveBattleStatus_.setSelectCommand(HaveBattleStatus::AISelect, 0);
}

THUMB bool status::MonsterStatus::isDeathDisable()
{
    return false;
}

THUMB void status::MonsterStatus::setMosyasChange(int monsterIndex)
{
    haveBattleStatus_.newBaseChangeMonster(monsterIndex);
    haveStatusInfo_.setFirstMosyas(true);
}

// the three copies through inline reference accessors: HaveStatus and HaveAction on both
// sides (the two addresses held in registers), HaveBattleStatus on the source side only
// (DQV writes that one from this); the plain members gave each field its own address
// from this and target, 660 halfwords (docs/DECOMP.md)
THUMB void status::MonsterStatus::unkfunc_dqv_0200bb30(CharacterStatus* target)
{
    int hp = haveStatusInfo_.getHp();
    int hpMax = haveStatusInfo_.getHpMax();
    int mp = haveStatusInfo_.getMp();
    int mpMax = haveStatusInfo_.getMpMax();
    int exp = haveStatusInfo_.haveStatus_.exp_;
    unsigned short gold = haveStatusInfo_.haveStatus_.gold_;

    haveStatusInfo_.unkfunc_dqv_020101d8(true);
    target->haveStatusInfo_.unkfunc_dqv_02010168(true);
    mosyasTarget_ = target;
    unk_dqv_518 = target->haveStatusInfo_.haveStatus_.unk_1b;

    haveStatusInfo_.getHaveStatus() = target->haveStatusInfo_.getHaveStatus();
    haveStatusInfo_.haveStatus_.baseStatus_.strength_ = target->haveStatusInfo_.getAttack(0);
    haveStatusInfo_.haveStatus_.baseStatus_.protection_ = target->haveStatusInfo_.getDefence(0);
    haveStatusInfo_.haveStatus_.baseStatus_.agility_ = target->haveStatusInfo_.getAgility(0);
    haveStatusInfo_.haveStatus_.baseStatus_.wisdom_ = target->haveStatusInfo_.getWisdom(0);
    haveStatusInfo_.haveStatus_.baseStatus_.luck_ = target->haveStatusInfo_.getLuck(0);
    haveStatusInfo_.getHaveAction() = target->haveStatusInfo_.getHaveAction();
    haveStatusInfo_.actionDefence_.setup(haveStatusInfo_.haveStatus_.unk_1b, MONSTER);

    haveBattleStatus_ = target->getHaveBattleStatus();
    haveBattleStatus_.haveStatusInfo_ = &haveStatusInfo_;
    haveBattleStatus_.brains_ = 2;
    haveBattleStatus_.type_ = MONSTER;

    haveStatusInfo_.setFirstMosyas(true);
    haveStatusInfo_.haveStatus_.battleCommand_ = 1;
    haveStatusInfo_.setHpMax(hpMax);
    haveStatusInfo_.setHp(hp);
    haveStatusInfo_.setMpMax(mpMax);
    haveStatusInfo_.setMp(mp);
    haveStatusInfo_.haveStatus_.setExp(exp);
    haveStatusInfo_.haveStatus_.gold_ = gold;
}

THUMB void status::MonsterStatus::setMosyasRelease()
{
    mosyasTarget_->haveStatusInfo_.unkfunc_dqv_02010168(false);
    mosyasTarget_ = 0;
    haveStatusInfo_.unkfunc_dqv_020101d8(false);
    haveStatusInfo_.releaseMosyas();
    haveBattleStatus_.setup(MONSTER, haveBattleStatus_.groupIndex_, 0x7b);
    haveStatusInfo_.actionDefence_.setup(0x7b, MONSTER);
    haveStatusInfo_.setMosyasRelease(true);
    if (haveStatusInfo_.isDeath()) {
        haveStatusInfo_.setMosyasRelease(false);
    }
}

// DQV: the chance that a defeated monster joins, by its rate (the record's +0x20)
// and the kind of chance
THUMB int status::MonsterStatus::unkfunc_dqv_02129b08(int monsterIndex, int kind)
{
    loadMonsterData(monsterIndex);
    int rate = s_monsterData->unk20;
    if (kind == 0) {
        return unkfunc_dqv_02129b40(rate);
    }
    if (kind == 1) {
        return unkfunc_dqv_02129bf0(rate);
    }
    if (kind == 2) {
        return unkfunc_dqv_02129ca0(rate);
    }
    return 0;
}

THUMB static int unkfunc_dqv_02129b40(int rate)
{
    int join = 0;
    switch (rate) {
    case 0:
        join = 0;
        break;
    case 1:
        join = dssrand::rand(0x100) == 0;
        break;
    case 2:
        join = dssrand::rand(0x40) == 0;
        break;
    case 3:
        join = dssrand::rand(0x20) == 0;
        break;
    case 4:
        join = dssrand::rand(0x10) == 0;
        break;
    case 5:
        join = dssrand::rand(0x4) == 0;
        break;
    case 6:
        join = dssrand::rand(0x2) == 0;
        break;
    case 7:
        join = dssrand::rand(0x2) == 0;
        break;
    case 8:
        join = 1;
        break;
    }
    return join;
}

THUMB static int unkfunc_dqv_02129bf0(int rate)
{
    int join = 0;
    switch (rate) {
    case 0:
        join = 0;
        break;
    case 1:
        join = dssrand::rand(0x400) == 0;
        break;
    case 2:
        join = dssrand::rand(0x80) == 0;
        break;
    case 3:
        join = dssrand::rand(0x40) == 0;
        break;
    case 4:
        join = dssrand::rand(0x40) == 0;
        break;
    case 5:
        join = dssrand::rand(0x40) == 0;
        break;
    case 6:
        join = dssrand::rand(0x40) == 0;
        break;
    case 7:
        join = dssrand::rand(0x20) == 0;
        break;
    case 8:
        join = 1;
        break;
    }
    return join;
}

THUMB static int unkfunc_dqv_02129ca0(int rate)
{
    int join = 0;
    switch (rate) {
    case 0:
        join = 0;
        break;
    case 1:
        join = dssrand::rand(0x400) == 0;
        break;
    case 2:
        join = dssrand::rand(0x100) == 0;
        break;
    case 3:
        join = dssrand::rand(0x80) == 0;
        break;
    case 4:
        join = dssrand::rand(0x40) == 0;
        break;
    case 5:
        join = dssrand::rand(0x40) == 0;
        break;
    case 6:
        join = dssrand::rand(0x40) == 0;
        break;
    case 7:
        join = dssrand::rand(0x10) == 0;
        break;
    case 8:
        join = 1;
        break;
    }
    return join;
}

THUMB void status::MonsterStatus::unkfunc_dqv_02129d50(bool flag)
{
    if (flag) {
        unk_dqv_520 |= 1;
    }
    else {
        unk_dqv_520 &= ~1;
    }
}

THUMB bool status::MonsterStatus::unkfunc_dqv_02129d70()
{
    return unk_dqv_520 & 1;
}

THUMB void status::MonsterStatus::unkfunc_dqv_02129d80(int monsterIndex)
{
    int hp = haveStatusInfo_.getHp();
    int mp = haveStatusInfo_.getMp();
    setup(characterGroup_, monsterIndex, sortIndex_);
    haveStatusInfo_.setHp(hp);
    haveStatusInfo_.setMp(mp);
}
