// Dragon Quest V: in place of DQIV-DECOMP's src/ov015/btl/BattleSecondCheck.cpp
// DQV: the checks that decide whether an action is worth its target are
// numbered in ActionData (fool, human, god, by the actor's brains) and
// dispatched here, instead of DQIV's personalCheck functions per spell.
#include "ov015/btl/BattleSecondCheck.hpp"
#include "ov003/btl/BattleSelectTargetParam.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/dss/Random.hpp"
#include "main/data/LevelData.hpp"
#include "main/encount/Encount.hpp"

// for the asm bodies (DQV's instructions of the parked functions)
extern "C" void _ZN6status12StatusChange8isEnableENS0_6StatusE();

THUMB int btl::BattleSecondCheck::personalCheck(BattleSelectTargetParam* param)
{
    switch (getCheckType(param)) {
    case 0x27:
        return personalCheckNakamayobi(param);
    case 0x24:
        return personalCheckFizzleZone(param);
    case 0x33:
        return personalCheckCarriageTwoAble(param);
    case 0x34:
        return personalCheckCarriageLeader(param);
    case 0x2b:
        if (!personalCheckHpHalf(param)) {
            return 1;
        }
        return 0;
    case 0x0d:
        return personalCheckNoMahokanta(param);
    case 0x0e:
        return personalCheckOtherSideCanCast(param);
    case 0x1f:
        return personalCheckNoTame(param);
    case 0x03:
        return personalCheckHpHalf(param);
    case 0x02:
        return personalCheckHpThird(param);
    case 0x30:
        return personalCheckHpQuarter(param);
    case 0x2a:
        return personalCheckNoMp(param);
    case 0x26:
        return personalCheckLevelAdvantage(param);
    case 0x2f:
        return personalCheckDefenceLow(param);
    case 0x19:
        return personalCheckHpBelowHalf(param);
    case 0x29:
        return personalCheckGroupEightAble(param);
    }
    return 1;
}

THUMB int btl::BattleSecondCheck::targetCheck(int check, status::CharacterStatus* chara, status::CharacterStatus* actor)
{
    int result;
    CharacterType actorType = actor->characterType_;

    switch (check) {
    case 0x01:
    case 0x05:
    case 0x0a:
    case 0x0c:
    case 0x10:
    case 0x12:
    case 0x15:
    case 0x1a:
    case 0x2d:
    case 0x32:
    case 0x37:
    case 0x38:
        result = checkNoMahokanta(chara);
        break;
    default:
        result = 1;
        break;
    }
    if (!result) {
        return 0;
    }

    switch (check) {
    case 0x04:
    case 0x05:
    case 0x38:
        return checkNoSleep(chara);
    case 0x06:
        return checkNoManusa(chara);
    case 0x07:
        return checkNoMahoton(chara);
    case 0x08:
        return checkCanCast(chara);
    case 0x31:
    case 0x32:
        return checkNoMahokite(chara);
    case 0x20:
        return checkNoPoison(chara);
    case 0x21:
        return checkNoPoison2(chara);
    case 0x22:
        return checkNoSpazz(chara);
    case 0x1e:
        if (!checkNoSpazz(chara)) {
            return 1;
        }
        return 0;
    case 0x14:
    case 0x15:
        return checkNoBaikiruto(chara);
    case 0x18:
    case 0x1b:
        return checkHpHalf(chara);
    case 0x1a:
        return unkfunc_dqv_0212f268(chara);
    case 0x1c:
    case 0x1d:
        return checkRevivable(chara, actorType);
    case 0x09:
    case 0x0a:
        return checkNoConfusion(chara);
    case 0x0b:
    case 0x0c:
        return checkHasMp(chara);
    case 0x0f:
        return checkHasDefence(chara);
    case 0x10:
        return unkfunc_dqv_0212f464(chara);
    case 0x37:
        return unkfunc_dqv_0212f4a0(chara);
    case 0x11:
    case 0x12:
    case 0x2d:
    case 0x2e:
        return checkDefenceLow(chara);
    case 0x13:
        return checkFubaha(chara);
    case 0x28:
        return checkDispellable(chara);
    case 0x25:
        return checkNoBukiminaHikari(chara);
    case 0x33:
        return checkNoSpazzGrowType(chara);
    case 0x16:
        return unkfunc_dqv_0212f4cc(chara);
    case 0x23:
        return checkNoRest(chara);
    case 0x36:
        return checkNotActor(chara, actor);
    }
    return personalCheckFree();
}

THUMB int btl::BattleSecondCheck::groupCheck(BattleSelectTargetParam* param, int count, int okCount, int unreflected)
{
    int check = getCheckType(param);

    if (count == 0) {
        return 0;
    }

    int result;
    switch (check) {
    case 0x01:
        return reflectedUnderThird(count, unreflected);
    case 0x1b:
        result = reflectedUnderThird(count, unreflected);
        if (result) {
            result = okCountTwoThirds(count, okCount);
        }
        return result;
    case 0x1d:
        result = reflectedUnderThird(count, unreflected);
        if (result) {
            result = okCountHalf(count, okCount);
        }
        return result;
    case 0x05:
    case 0x0a:
    case 0x12:
    case 0x1e:
    case 0x37:
        result = reflectedUnderThird(count, unreflected);
        if (result) {
            if (okCount > 0) {
                result = 1;
            }
            else {
                result = 0;
            }
        }
        return result;
    }
    if (okCount > 0) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::randomTargetIndex(BattleSelectTargetParam* param, int count, int index)
{
    switch (getCheckType(param)) {
    case 0x1a:
    case 0x2c:
    case 0x2d:
    case 0x2e:
        if (count == 1) {
            return 0;
        }
        int pick = dssrand::rand(count - 1);
        if (pick == index) {
            return pick + 1;
        }
        return pick;
    }
    return dssrand::rand(count);
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212efa4(BattleSelectTargetParam* param)
{
    return personalCheck(param);
}

THUMB int btl::BattleSecondCheck::targetCheckInGroup(BattleSelectTargetParam* param, int group, int index)
{
    int check = getCheckType(param);
    return targetCheck(check, param->getSourceCharacterStatusForGroupDead(group, index), param->actorCharacterStatus_);
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212efd4(BattleSelectTargetParam* param)
{
    return personalCheck(param);
}

THUMB int btl::BattleSecondCheck::getCheckType(BattleSelectTargetParam* param)
{
    ActionDataRecord* action = ActionData::get(param->actionIndex_);
    int check = action->fool;

    if (param->actorCharacterStatus_ == 0) {
        return check;
    }
    switch (param->actorCharacterStatus_->haveBattleStatus_.brains_) {
    case 2:
        check = action->god;
        break;
    case 1:
        check = action->human;
        break;
    }
    return check;
}

THUMB int btl::BattleSecondCheck::personalCheckFree()
{
    return 1;
}

THUMB int btl::BattleSecondCheck::checkNoMahokanta(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahokanta)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoSleep(status::CharacterStatus* chara)
{
    if (chara == 0) {
        return 1;
    }
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
        return 1;
    }
    return 0;
}

// (the status table through a pointer declared first: DQV keeps its offset in a register)
THUMB int btl::BattleSecondCheck::checkFubaha(status::CharacterStatus* chara)
{
    status::StatusChange* change = &chara->haveStatusInfo_.statusChange_;
    if (!chara->haveStatusInfo_.isFubahaFlag()) {
        return 0;
    }
    if (!change->isEnable(status::StatusChange::StatusFubaha)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoManusa(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusManusa)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoMahoton(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahoton)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoMahokite(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahokite)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoConfusion(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusConfusion)) {
        return 1;
    }
    return 0;
}

// (the status table through a pointer declared first: DQV keeps its offset in a register)
THUMB int btl::BattleSecondCheck::checkNoPoison(status::CharacterStatus* chara)
{
    status::StatusChange* change = &chara->haveStatusInfo_.statusChange_;
    if (change->isEnable(status::StatusChange::StatusPoison)) {
        return 0;
    }
    if (!change->isEnable(status::StatusChange::StatusPoison2)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoPoison2(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoSpazz(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkHasMp(status::CharacterStatus* chara)
{
    if (chara->haveStatusInfo_.haveStatus_.getMp() != 0) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkHasDefence(status::CharacterStatus* chara)
{
    if (chara->haveStatusInfo_.getDefence(0) != 0) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkDefenceLow(status::CharacterStatus* chara)
{
    status::HaveStatusInfo* info = &chara->haveStatusInfo_;
    int defence = info->getDefence(0);
    if (defence < info->haveStatus_.getProtection() * 2) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckDefenceLow(BattleSelectTargetParam* param)
{
    status::HaveStatusInfo* info = &param->actorCharacterStatus_->haveStatusInfo_;
    int defence = info->getDefence(0);
    if (defence < info->haveStatus_.getProtection() * 2) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoBaikiruto(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusBaikiruto)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkHpHalf(status::CharacterStatus* chara)
{
    status::HaveStatus* have = &chara->haveStatusInfo_.haveStatus_;
    int hp = have->getHp();
    if (hp <= have->getHpMax() >> 1) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckHpBelowHalf(BattleSelectTargetParam* param)
{
    status::HaveStatusInfo* info = &param->actorCharacterStatus_->haveStatusInfo_;
    int hp = info->haveStatus_.getHp();
    if (hp < info->haveStatus_.getHpMax() >> 1) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212f268(status::CharacterStatus* chara)
{
    status::HaveStatusInfo* info = &chara->haveStatusInfo_;
    int hp = info->haveStatus_.getHp();
    if (hp <= info->haveStatus_.getHpMax() >> 1) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkRevivable(status::CharacterStatus* chara, int actorType)
{
    status::HaveStatusInfo* info = &chara->haveStatusInfo_;
    if (!info->isDeath()) {
        return 0;
    }
    if (info->unkfunc_dqv_020102d8()) {
        return 0;
    }
    if (info->isDisappearFlag()) {
        return 0;
    }
    if (actorType == MONSTER && !btl::BattleMonsterDraw2::getSingleton()->isCallFriend(chara->characterIndex_)) {
        return 0;
    }
    return 1;
}

THUMB int btl::BattleSecondCheck::checkNotActor(status::CharacterStatus* chara, status::CharacterStatus* actor)
{
    if (chara != actor) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoRest(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusRest)) {
        return 1;
    }
    return 0;
}

// (the status table through a pointer declared first: DQV keeps its offset in a register)
THUMB int btl::BattleSecondCheck::checkDispellable(status::CharacterStatus* chara)
{
    status::StatusChange* change = &chara->haveStatusInfo_.statusChange_;
    if (change->isEnable(status::StatusChange::StatusMahokanta)) {
        return 1;
    }
    if (change->isEnable(status::StatusChange::StatusDefenceChange)) {
        if (change->getActionIndex(status::StatusChange::StatusDefenceChange) == 0x29
            || change->getActionIndex(status::StatusChange::StatusDefenceChange) == 0x2a
            || change->getActionIndex(status::StatusChange::StatusDefenceChange) == 0x2b
            || change->getActionIndex(status::StatusChange::StatusDefenceChange) == 0x2c) {
            return 1;
        }
    }
    if (change->isEnable(status::StatusChange::StatusFubaha)) {
        return 1;
    }
    if (change->isEnable(status::StatusChange::StatusBaikiruto)) {
        return 1;
    }
    if (change->isEnable(status::StatusChange::StatusMosyasu)) {
        return 1;
    }
    if (change->isEnable(status::StatusChange::StatusAstoron)) {
        return 1;
    }
    if (change->isEnable(status::StatusChange::StatusDragoram)) {
        return 1;
    }
    if (change->isEnable(status::StatusChange::StatusAgilityChange)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkNoSpazzGrowType(status::CharacterStatus* chara)
{
    if (chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
        return 0;
    }
    if (!chara->isGrowType()) {
        return 0;
    }
    return 1;
}

THUMB int btl::BattleSecondCheck::checkNoBukiminaHikari(status::CharacterStatus* chara)
{
    if (!chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusBukiminaHikari)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::checkCanCast(status::CharacterStatus* chara)
{
    status::HaveStatus* have = &chara->haveStatusInfo_.haveStatus_;
    if (chara->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahoton)) {
        return 0;
    }
    if (have->getMp() == 0) {
        return 0;
    }
    if (checkNoMahokanta(chara)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212f464(status::CharacterStatus* chara)
{
    status::HaveStatusInfo* info = &chara->haveStatusInfo_;
    if (info->getDefence(0) == 0) {
        return 0;
    }
    if (!info->actionDefence_.execAction(0x26)) {
        return 0;
    }
    if (checkNoMahokanta(chara)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212f4a0(status::CharacterStatus* chara)
{
    status::HaveStatusInfo* info = &chara->haveStatusInfo_;
    if (info->getDefence(0) == 0) {
        return 0;
    }
    if (info->actionDefence_.execAction(0x27)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212f4cc(status::CharacterStatus* chara)
{
    status::HaveStatusInfo* info = &chara->haveStatusInfo_;
    if (info->unkfunc_dqv_0201018c()) {
        return 0;
    }
    if (info->haveStatus_.type_ != 5 || (unsigned int)(info->haveStatus_.charaIndex_ - 0x3a) <= 1) {
        return 0;
    }
    return 1;
}

THUMB int btl::BattleSecondCheck::personalCheckNoMahokanta(BattleSelectTargetParam* param)
{
    if (!param->actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahokanta)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckNoTame(BattleSelectTargetParam* param)
{
    if (!param->actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusTame)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckHpQuarter(BattleSelectTargetParam* param)
{
    status::HaveStatus* have = &param->actorCharacterStatus_->haveStatusInfo_.haveStatus_;
    int hpMax = have->getHpMax();
    if (hpMax >= have->getHp() * 4) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckHpThird(BattleSelectTargetParam* param)
{
    status::HaveStatus* have = &param->actorCharacterStatus_->haveStatusInfo_.haveStatus_;
    int hpMax = have->getHpMax();
    int hp = have->getHp();
    if (hpMax * 10 / 3 >= hp * 10) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckHpHalf(BattleSelectTargetParam* param)
{
    status::HaveStatus* have = &param->actorCharacterStatus_->haveStatusInfo_.haveStatus_;
    int hpMax = have->getHpMax();
    if (hpMax >= have->getHp() * 2) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckNoMp(BattleSelectTargetParam* param)
{
    if (param->actorCharacterStatus_->haveStatusInfo_.haveStatus_.getMp() == 0) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckFizzleZone(BattleSelectTargetParam* param)
{
    if (!param->actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusFizzleZone)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckLevelAdvantage(BattleSelectTargetParam* param)
{
    int level = encount::Encount::getSingleton()->tile_.level_;
    int maxLevel = 0;

    status::g_Party.setPlayerMode();
    for (int i = 0; i < status::g_Party.getCarriageOutCount(); i++) {
        if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
            && maxLevel < status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.level_) {
            maxLevel = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.level_;
        }
    }
    if (maxLevel - level >= 5) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckCarriageTwoAble(BattleSelectTargetParam* param)
{
    status::g_Party.setBattleMode();
    if (param->actorCharacterStatus_->characterType_ != MONSTER) {
        return 0;
    }
    if (!status::g_Party.unkfunc_dqv_02033030()) {
        return 0;
    }

    int count = status::g_Party.getCarriageOutCount();
    int able = 0;
    for (int i = 0; i < count; i++) {
        int spazz = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz);
        int type3 = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ == 3 ? 1 : 0;
        int dead = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath();
        if (!spazz && !type3 && !dead) {
            able++;
        }
    }
    if (able >= 2) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckCarriageLeader(BattleSelectTargetParam* param)
{
    if (param->actorCharacterStatus_->characterType_ != MONSTER) {
        return 0;
    }
    if (!status::g_Party.unkfunc_dqv_02033030()) {
        return 0;
    }
    if (!status::g_Party.getPlayerStatus(0)->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x23)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckNakamayobi(BattleSelectTargetParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    int monster = 0;
    int enable = 1;
    int self = actor->characterIndex_;

    switch (action) {
    case 0xb5:
    case 0xb6:
    case 0xb7:
    case 0xc2:
        monster = self;
        enable = 0;
        break;
    case 0xb8:
        monster = 0x1e;
        break;
    case 0xb9:
        monster = 0x27;
        break;
    case 0xba:
        monster = 0x1b;
        break;
    case 0xbb:
        monster = 0x61;
        break;
    case 0xbc:
        monster = 0x67;
        break;
    case 0xbd:
        monster = 0x8c;
        break;
    case 0xbe:
        monster = 0xb2;
        break;
    case 0xbf:
        monster = 0xcf;
        break;
    case 0xc0:
        monster = 0xae;
        break;
    case 0xc1:
        monster = 0xb7;
        break;
    case 0xc3:
        monster = 0x24;
        enable = 0;
        break;
    }

    int canCall = btl::BattleMonsterDraw2::getSingleton()->isCallFriend(monster);
    if (canCall && enable) {
        int counts[4] = { 0 };
        for (int i = 0; i < 4; i++) {
            counts[i] = 0;
        }
        int same[4] = { 0 };
        for (int i = 0; i < 4; i++) {
            same[i] = 0;
        }
        for (int i = 0; i < g_monster.getCount(); i++) {
            if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
                int group = g_monster.getMonsterGroup(i);
                if (group != -1) {
                    counts[group]++;
                    if (monster == g_monster.getMonsterIndexInGroup(group)) {
                        same[group]++;
                    }
                }
            }
        }
        int groups = 0;
        int full = 1;
        for (int i = 0; i < 4; i++) {
            if (counts[i] != 0) {
                groups++;
            }
            if (same[i] != 0 && same[i] < 8) {
                full = 0;
            }
        }
        if (full == 0 || groups < 4) {
            return 1;
        }
        return 0;
    }
    if (canCall && g_monster.getMonsterCountInGroup(actor->characterGroup_) < 8) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::personalCheckGroupEightAble(BattleSelectTargetParam* param)
{
    int group = param->actorCharacterStatus_->characterGroup_;
    if (g_monster.getMonsterCountInGroup(group) != 8) {
        return 0;
    }

    int i = 0;
    int able = 0;
    while (i < 8) {
        status::MonsterStatus* monster = g_monster.getMonsterInGroup(group, i);
        i++;
        if (monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)
            || monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)
            || monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusConfusion)
            || monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusRest)) {
            break;
        }
        able++;
    }
    if (able >= 8) {
        return 1;
    }
    return 0;
}

// (the status table through a pointer declared first: DQV keeps its offset in a register)
THUMB int btl::BattleSecondCheck::personalCheckOtherSideCanCast(BattleSelectTargetParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::StatusChange* change = &actor->haveStatusInfo_.statusChange_;
    if (change->isEnable(status::StatusChange::StatusMahokanta)) {
        return 0;
    }
    if (change->isEnable(status::StatusChange::StatusMahokite)) {
        return 0;
    }

    int hasMp = 0;
    int canCast = 0;
    if (param->actorCharacterStatus_->characterType_ == PLAYER) {
        for (int i = 0; i < g_monster.getCount(); i++) {
            status::HaveStatusInfo* info = &g_monster.getMonsterStatus(i)->haveStatusInfo_;
            if (!info->isDeath()) {
                if (info->getMp() != 0) {
                    hasMp = 1;
                }
                if (!info->statusChange_.isEnable(status::StatusChange::StatusMahoton)) {
                    canCast = 1;
                }
            }
        }
    }
    else {
        status::g_Party.setBattleMode();
        for (int i = 0; i < status::g_Party.getCarriageOutCount(); i++) {
            status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
            if (!info->isDeath()) {
                if (info->getMp() != 0) {
                    hasMp = 1;
                }
                if (!info->statusChange_.isEnable(status::StatusChange::StatusMahoton)) {
                    canCast = 1;
                }
            }
        }
    }
    if (hasMp && canCast) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleSecondCheck::targetCheckAt(BattleSelectTargetParam* param, int index)
{
    int check = getCheckType(param);
    return targetCheck(check, param->getSourceCharacterStatus(index), param->actorCharacterStatus_);
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212fa5c(BattleSelectTargetParam* param, int okCount, int unreflected)
{
    return groupCheck(param, param->sourceCount_, okCount, unreflected);
}

THUMB int btl::BattleSecondCheck::okCountTwoThirds(int count, int okCount)
{
    if (count * 10 / 3 * 2 > okCount * 10) {
        return 0;
    }
    return 1;
}

THUMB int btl::BattleSecondCheck::okCountHalf(int count, int okCount)
{
    if (count > okCount * 2 || okCount == 0) {
        return 0;
    }
    return 1;
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212faa8(BattleSelectTargetParam* param)
{
    return personalCheck(param);
}

THUMB int btl::BattleSecondCheck::unkfunc_dqv_0212fab0(BattleSelectTargetParam* param, int count, int okCount, int unreflected)
{
    return groupCheck(param, count, okCount, unreflected);
}

THUMB int btl::BattleSecondCheck::reflectedUnderThird(int count, int unreflected)
{
    if (count * 10 / 3 > (count - unreflected) * 10) {
        return 1;
    }
    return 0;
}
