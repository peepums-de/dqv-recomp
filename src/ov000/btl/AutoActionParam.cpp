// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/AutoActionParam.cpp (its base class),
// changed to DQV's. DQV: setup clears first; the monsters' values count too (to a
// player as a monster); per-target values are ints and each group counts its rated
// targets; calcTargetCount is virtual; the derived classes rule out targets with the
// helpers below (status, actions they know, MP, the actions used at a group this turn).
// The derived classes are in other files (0x0213b62c-0x0213c7c0).
#pragma thumb on
#include "ov003/btl/AutoActionParam.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/UseAction.hpp"
#include "ov015/btl/BattleSelectTarget.hpp"

int btl::AutoActionParam::s_turn_;
int btl::AutoActionParam::s_unk_dqv_e430_;
status::GameFlag btl::AutoActionParam::usedActionFlag_[5];

THUMB btl::AutoActionParam::AutoActionParam()
{
    clear();
}

THUMB btl::AutoActionParam::~AutoActionParam()
{
}

THUMB void btl::AutoActionParam::setup(int actionIndex, int itemIndex, status::CharacterStatus* player)
{
    clear();
    actionIndex_ = actionIndex;
    itemIndex_ = itemIndex;
    player_ = player;

    setupTarget();
    calcEffectValue();
    calcEffectValueException();
    calcActionDefence();
    calcTargetEffectValue();
    calcCorrectEffectVelue();
    calcCorrectEffectVelueException();
    calcGroupValue();
    calcAllValue();
    calcTargetCount();
    calcSelectGroup();
    calcSelectIndex();
}

THUMB void btl::AutoActionParam::clear()
{
    actionIndex_ = 0;
    itemIndex_ = 0;

    for (int i = 0; i < 12; i++) {
        targetActionDefence_[i] = 0;
        targetEffectValue_[i] = 0;
        lastEffectValue_[i] = 0;
    }

    for (int i = 0; i < 5; i++) {
        targetGroupEffectValue_[i] = 0;
        targetGroupCount_[i] = 0;
    }
}

THUMB void btl::AutoActionParam::setupTarget()
{
    battleSelectTargetParam_.clear();

    if (player_->characterType_ == MONSTER) {
        btl::BattleSelectTarget::setTargetMonster(&battleSelectTargetParam_);
    }
    if (player_->characterType_ == PLAYER) {
        btl::BattleSelectTarget::setTargetPlayer(&battleSelectTargetParam_);
    }
}

THUMB void btl::AutoActionParam::calcEffectValue()
{
    if (player_->characterType_ == PLAYER) {
        effectValue_ = status::UseAction::getEffectValueToPlayerMin(actionIndex_);
    }
    if (player_->characterType_ == MONSTER) {
        effectValue_ = status::UseAction::getEffectValueToMonsterMin(actionIndex_);
    }

    for (int i = 0; i < 12; i++) {
        targetEffectValue_[i] = effectValue_;
    }
}

THUMB void btl::AutoActionParam::calcEffectValueException()
{
    if (actionIndex_ != 71) {
        return;
    }

    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        targetEffectValue_[i] = status::getUsuallyAttackEffectValue(
            player_, battleSelectTargetParam_.getSourceCharacterStatus(i));
    }
}

THUMB void btl::AutoActionParam::calcActionDefence()
{
    int kind = status::UseAction::func_02021b9c(actionIndex_);
    int type = status::UseAction::func_02021bc4(actionIndex_);

    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        targetActionDefence_[i] = battleSelectTargetParam_.getSourceCharacterStatus(i)
            ->haveStatusInfo_.actionDefence_.execAction(actionIndex_);
    }
}

THUMB void btl::AutoActionParam::calcTargetEffectValue()
{
    for (int i = 0; i < targetCount_; i++) {
        lastEffectValue_[i] = (short)(targetActionDefence_[i] * targetEffectValue_[i] / 1000);
    }
}

THUMB void btl::AutoActionParam::calcCorrectEffectVelue()
{
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        lastEffectValue_[i] = dss::clamp<int>(lastEffectValue_[i], 0,
            battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp());
    }
}

THUMB void btl::AutoActionParam::calcCorrectEffectVelueException()
{
}

THUMB void btl::AutoActionParam::calcGroupValue()
{
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        int group = battleSelectTargetParam_.getSourceCharacterStatus(i)->characterGroup_;
        targetGroupEffectValue_[group] = targetGroupEffectValue_[group] + lastEffectValue_[i];
        if (lastEffectValue_[i] != 0) {
            targetGroupCount_[group]++;
        }
    }
}

THUMB void btl::AutoActionParam::calcAllValue()
{
}

THUMB void btl::AutoActionParam::calcTargetCount()
{
    int count;
    int* total;
    switch (status::UseAction::getUseArea(actionIndex_)) {
    case 1:
        for (int i = 0; i < 4; i++) {
            count = battleSelectTargetParam_.getSourceCountForGroup(i);
            if (count != 0) {
                targetGroupEffectValue_[i] = targetGroupEffectValue_[i] / count;
            }
        }
        break;
    case 3: {
        int i;
        for (i = 0; i < 4; i++) {
            total = &targetGroupEffectValue_[4];
            *total += targetGroupEffectValue_[i];
        }
        for (int j = 0; j < 4; j++) {
            targetGroupEffectValue_[j] = 0;
        }
        break;
    }
    case 0:
    case 2:
    case 4:
    case 5:
    case 6:
        break;
    }
}

THUMB void btl::AutoActionParam::calcSelectGroup()
{
    maxGroup_ = -1;
    int max = 0;
    for (int i = 0; i < 5; i++) {
        if (max < targetGroupEffectValue_[i]) {
            max = targetGroupEffectValue_[i];
            maxGroup_ = i;
        }
    }
}

THUMB void btl::AutoActionParam::calcSelectIndex()
{
    maxIndex_ = -1;
    int max = 0;
    for (int i = 0; i < 12; i++) {
        if (max < lastEffectValue_[i]) {
            max = lastEffectValue_[i];
            maxIndex_ = i;
        }
    }
}

THUMB int btl::AutoActionParam::getMaxGroupValue()
{
    int value = -1;
    if (maxGroup_ != -1) {
        value = targetGroupEffectValue_[maxGroup_];
    }
    return value;
}

THUMB void btl::AutoActionParam::unkfunc_dqv_02135fe0(int actionIndex, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        targetCount_ = param->sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = param->getSourceCharacterStatus(i);
            if (!hasMahotonAction(i, param)) {
                targetEffectValue_[i] = 0;
            }
        }
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_02136024(int actionIndex, btl::BattleSelectTargetParam* param, btl::BattleSelectTargetParam* check)
{
    if (actionIndex_ == actionIndex) {
        int count = 0;
        targetCount_ = check->sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = check->getSourceCharacterStatus(i);
            if (unkfunc_dqv_02136258(i, check)) {
                count++;
            }
        }
        if (count == 0) {
            targetCount_ = param->sourceCount_;
            for (int i = 0; i < targetCount_; i++) {
                targetEffectValue_[i] = 0;
            }
        }
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_02136088(int actionIndex, btl::BattleSelectTargetParam* check, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        int found = 0;
        targetCount_ = check->sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = check->getSourceCharacterStatus(i);
            if (unkfunc_dqv_02136290(i, check)) {
                found = 1;
            }
        }
        if (found == 0) {
            targetCount_ = param->sourceCount_;
            for (int i = 0; i < targetCount_; i++) {
                targetEffectValue_[i] = 0;
            }
        }
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_021360ec(int actionIndex, btl::BattleSelectTargetParam* check, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        int missing = 0;
        int count = check->sourceCount_;
        for (int i = 0; i < count; i++) {
            status::CharacterStatus* target = check->getSourceCharacterStatus(i);
            if (!unkfunc_dqv_021362cc(i, check)) {
                missing = 1;
            }
        }
        if (missing) {
            count = param->sourceCount_;
            for (int i = 0; i < count; i++) {
                targetEffectValue_[i] = 0;
            }
        }
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_02136150(int actionIndex, btl::BattleSelectTargetParam* check, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        int found = 0;
        targetCount_ = check->sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = check->getSourceCharacterStatus(i);
            if (unkfunc_dqv_02136314(i, check)) {
                found = 1;
            }
        }
        if (found == 0) {
            targetCount_ = param->sourceCount_;
            for (int i = 0; i < targetCount_; i++) {
                targetEffectValue_[i] = 0;
            }
        }
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_021361b4(int actionIndex, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        if (player_->haveStatusInfo_.getMp() != 0) {
            targetCount_ = param->sourceCount_;
            for (int i = 0; i < targetCount_; i++) {
                targetEffectValue_[i] = 0;
            }
            return;
        }
        targetCount_ = param->sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            if (param->getSourceCharacterStatus(i)->haveStatusInfo_.getMp() == 0) {
                targetEffectValue_[i] = 0;
            }
        }
    }
}

// DQV: tests the target's action [index] six times (not each of its actions)
THUMB int btl::AutoActionParam::hasMahotonAction(int index, btl::BattleSelectTargetParam* param)
{
    status::CharacterStatus* target = param->getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        if (status::UseAction::isMahoton(target->haveBattleStatus_.getActionIndex(index))) {
            count++;
        }
    }
    if (count != 0) {
        return 1;
    }
    return 0;
}

THUMB int btl::AutoActionParam::unkfunc_dqv_02136258(int index, btl::BattleSelectTargetParam* param)
{
    status::CharacterStatus* target = param->getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        if (status::UseAction::func_02021ea0(target->haveBattleStatus_.getActionIndex(i))) {
            count++;
        }
    }
    if (count != 0) {
        return 1;
    }
    return 0;
}

// DQV: tests the target's action [index] six times (not each of its actions)
THUMB int btl::AutoActionParam::unkfunc_dqv_02136290(int index, btl::BattleSelectTargetParam* param)
{
    status::CharacterStatus* target = param->getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        if (status::UseAction::func_02021fe0(target->haveBattleStatus_.getActionIndex(index))) {
            count++;
        }
    }
    if (count != 0) {
        return 1;
    }
    return 0;
}

THUMB int btl::AutoActionParam::unkfunc_dqv_021362cc(int index, btl::BattleSelectTargetParam* param)
{
    status::CharacterStatus* target = param->getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveBattleStatus_.getActionIndex(i);
        if (action == 0x13) {
            count++;
        }
        if (action == 0x14) {
            count++;
        }
        if (action == 0x15) {
            count++;
        }
        if (action == 0x16) {
            count++;
        }
    }
    if (count != 0) {
        return 1;
    }
    return 0;
}

THUMB int btl::AutoActionParam::unkfunc_dqv_02136314(int index, btl::BattleSelectTargetParam* param)
{
    status::CharacterStatus* target = param->getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveBattleStatus_.getActionIndex(i);
        if (action == 0x26) {
            count++;
        }
        if (action == 0x27) {
            count++;
        }
        if (action == 0x28) {
            count++;
        }
    }
    if (count != 0) {
        return 1;
    }
    return 0;
}

THUMB void btl::AutoActionParam::calcGroupUsedActionFlag(int actionIndex, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        calcGroupUsedActionFlagOne(0, actionIndex, param);
        calcGroupUsedActionFlagOne(1, actionIndex, param);
        calcGroupUsedActionFlagOne(2, actionIndex, param);
        calcGroupUsedActionFlagOne(3, actionIndex, param);
    }
}

THUMB void btl::AutoActionParam::calcGroupUsedActionFlagOne(int group, int actionIndex, btl::BattleSelectTargetParam* param)
{
    int many = 0;
    int unused = 0;
    if (param->getSourceCountForGroup(group) > 1) {
        many = 1;
    }
    if (!usedActionFlag_[group].check(actionIndex)) {
        unused = 1;
    }
    if (!many || !unused) {
        int count = param->sourceCount_;
        for (int i = 0; i < count; i++) {
            if (group == param->getSourceGroup(i)) {
                lastEffectValue_[i] = 0;
            }
        }
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_021363f8(int actionIndex, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        unkfunc_dqv_02136438(0, actionIndex, param);
        unkfunc_dqv_02136438(1, actionIndex, param);
        unkfunc_dqv_02136438(2, actionIndex, param);
        unkfunc_dqv_02136438(3, actionIndex, param);
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_02136438(int group, int actionIndex, btl::BattleSelectTargetParam* param)
{
    if (usedActionFlag_[group].check(actionIndex)) {
        int count = param->sourceCount_;
        for (int i = 0; i < count; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_0213646c(int actionIndex, status::StatusChange::Status status, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        int count = param->sourceCount_;
        for (int i = 0; i < count; i++) {
            if (param->getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status)) {
                lastEffectValue_[i] = 0;
            }
        }
    }
}

THUMB void btl::AutoActionParam::unkfunc_dqv_021364ac(int actionIndex, status::StatusChange::Status status, int action0, int action1, int action2, btl::BattleSelectTargetParam* param)
{
    if (actionIndex_ == actionIndex) {
        int found = 0;
        int count = param->sourceCount_;
        for (int i = 0; i < count; i++) {
            status::CharacterStatus* target = param->getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.statusChange_.isEnable(status)) {
                if (action0 == target->haveStatusInfo_.statusChange_.getActionIndex(status)) {
                    found++;
                }
                if (action1 == target->haveStatusInfo_.statusChange_.getActionIndex(status)) {
                    found++;
                }
                if (action2 == target->haveStatusInfo_.statusChange_.getActionIndex(status)) {
                    found++;
                }
            }
        }
        if (found != 0) {
            for (int i = 0; i < count; i++) {
                lastEffectValue_[i] = 0;
            }
        }
    }
}
