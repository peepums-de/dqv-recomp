// Dragon Quest V: the four kinds of AutoActionParam (DQIV had them in its
// AutoActionParam.cpp, without the assist kind), changed to DQV's. DQV: attacks are
// rated by the share of the target's HP they take (targetHpRate_) and lose value on
// the third, fourth... target in a row; the tactics scale the attacks (s_attackRate_,
// s_actionRate_); the base class's helpers rule out actions that would do nothing
// (a status already on, an action already used at the group this turn).
#include "ov003/btl/DefenceAutoActionParam.hpp"
#include "ov003/btl/AssistAutoActionParam.hpp"
#include "ov003/btl/RecoveryAutoActionParam.hpp"
#include "ov003/btl/AttackAutoActionParam.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/UseAction.hpp"
#include "ov015/btl/BattleSelectTarget.hpp"


int btl::AttackAutoActionParam::s_attackRate_ = 120;
int btl::AttackAutoActionParam::s_actionRate_ = 100;
int btl::AttackAutoActionParam::s_rateEnable_;

// ============================================================================
// AttackAutoActionParam
// ============================================================================

THUMB void btl::AttackAutoActionParam::setupTarget()
{
    battleSelectTargetParam_.clear();

    if (player_->characterType_ == MONSTER) {
        btl::BattleSelectTarget::setTargetPlayer(&battleSelectTargetParam_);
    }
    if (player_->characterType_ == PLAYER) {
        btl::BattleSelectTarget::setTargetMonster(&battleSelectTargetParam_);
    }
}

THUMB void btl::AttackAutoActionParam::calcEffectValue()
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

// three things DQV's code says (docs/DECOMP.md): the 19/21 test carries a third, duplicated
// term (its redundant `beq`); the consecutive pairs are range checks on the difference; and
// the 0x10/0x11 halving sits inside the rate block (its `beq` skips both)
THUMB void btl::AttackAutoActionParam::calcEffectValueException()
{
    if (actionIndex_ == 71) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            targetEffectValue_[i] = status::unkfunc_dqv_0202163c(player_, battleSelectTargetParam_.getSourceCharacterStatus(i));
            if (targetEffectValue_[i] == 0) {
                targetEffectValue_[i] = 1;
            }
            if (player_->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusTame)) {
                targetEffectValue_[i] = targetEffectValue_[i] * 17 / 10;
            }
            if (status::unkfunc_dqv_020212e0(player_, actionIndex_)) {
                targetEffectValue_[i] = targetEffectValue_[i] * 75 / 100 * 2;
            }
            if (status::unkfunc_dqv_02021498(player_)) {
                switch (i) {
                case 0:
                    break;
                case 1:
                    targetEffectValue_[i] = targetEffectValue_[i] * 80 / 100;
                    break;
                case 2:
                    targetEffectValue_[i] = targetEffectValue_[i] * 70 / 100;
                    break;
                case 3:
                    targetEffectValue_[i] = targetEffectValue_[i] * 50 / 100;
                    break;
                case 4:
                    targetEffectValue_[i] = targetEffectValue_[i] * 30 / 100;
                    break;
                default:
                    targetEffectValue_[i] = targetEffectValue_[i] * 20 / 100;
                    break;
                }
            }
        }

        if (status::unkfunc_dqv_0202142c(player_)) {
            for (int group = 0; group < 4; group++) {
                int count = 0;
                for (int i = 0; i < targetCount_; i++) {
                    if (group == battleSelectTargetParam_.getSourceGroup(i)) {
                        switch (count) {
                        case 0:
                            break;
                        case 1:
                            targetEffectValue_[i] = targetEffectValue_[i] * 80 / 100;
                            break;
                        case 2:
                            targetEffectValue_[i] = targetEffectValue_[i] * 70 / 100;
                            break;
                        case 3:
                            targetEffectValue_[i] = targetEffectValue_[i] * 50 / 100;
                            break;
                        case 4:
                            targetEffectValue_[i] = targetEffectValue_[i] * 30 / 100;
                            break;
                        default:
                            targetEffectValue_[i] = targetEffectValue_[i] * 20 / 100;
                            break;
                        }
                        count++;
                    }
                }
            }
        }
    }

    if (actionIndex_ == 19 || actionIndex_ == 21 || actionIndex_ == 21) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            battleSelectTargetParam_.getSourceCharacterStatus(i);
            targetEffectValue_[i] = 1024;
        }
    }

    if ((unsigned int)(actionIndex_ - 0x5e) <= 1) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            targetEffectValue_[i] = status::getUsuallyAttackEffectValue(player_, battleSelectTargetParam_.getSourceCharacterStatus(i));
            targetEffectValue_[i] = targetEffectValue_[i] * 13 / 10;
        }
    }

    if (s_rateEnable_ != 0) {
        if (status::UseAction::getUseMp(actionIndex_) == 0) {
            int rate;
            if (actionIndex_ == 71) {
                rate = s_attackRate_;
            } else {
                rate = s_actionRate_;
            }
            for (int i = 0; i < targetCount_; i++) {
                targetEffectValue_[i] = targetEffectValue_[i] * rate / 100;
            }
        }
        if ((unsigned int)(actionIndex_ - 0x10) <= 1) {
            for (int i = 0; i < targetCount_; i++) {
                targetEffectValue_[i] = targetEffectValue_[i] * 50 / 100;
            }
        }
    }
}

THUMB void btl::AttackAutoActionParam::calcCorrectEffectVelue()
{
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        int hp = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
        if (lastEffectValue_[i] != 0) {
            targetHpRate_[i] = lastEffectValue_[i] * 100 / hp;
        } else {
            targetHpRate_[i] = 0;
        }
    }

    for (int i = 0; i < targetCount_; i++) {
        int rest = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp() - lastEffectValue_[i];
        if (s_unk_dqv_e430_ == 0) {
            rest = dss::clamp<int>(rest, 0, 9999);
        }
        lastEffectValue_[i] = 9999 - rest;
        if (targetActionDefence_[i] == 0) {
            lastEffectValue_[i] = 0;
        }
    }
}

THUMB void btl::AttackAutoActionParam::calcCorrectEffectVelueException()
{
    calcCorrectEffectVelueMahokanta();
    calcCorrectEffectVelueMahosute();
}

THUMB void btl::AttackAutoActionParam::calcCorrectEffectVelueMahokanta()
{
    if (!status::UseAction::func_02021fbc(actionIndex_)) {
        return;
    }

    int found = 0;
    targetCount_ = battleSelectTargetParam_.sourceCount_;
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahokanta)) {
            found = 1;
        }
    }
    if (found) {
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

THUMB void btl::AttackAutoActionParam::calcCorrectEffectVelueMahosute()
{
}

THUMB void btl::AttackAutoActionParam::calcTargetCount()
{
    int area = status::UseAction::getUseArea(actionIndex_);
    if (status::UseAction::func_0202204c(actionIndex_)) {
        if (status::unkfunc_dqv_0202142c(player_)) {
            area = 2;
        }
        if (status::unkfunc_dqv_02021498(player_)) {
            area = 3;
        }
    }

    switch (area) {
    case 1:
    case 2: {
        int max[4] = { 0 };
        for (int i = 0; i < 4; i++) {
            max[i] = 0;
        }
        int count = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < count; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (max[target->characterGroup_] < lastEffectValue_[i]) {
                max[target->characterGroup_] = lastEffectValue_[i];
            }
        }
        for (int i = 0; i < 4; i++) {
            targetGroupEffectValue_[i] = max[i];
        }
        break;
    }
    case 3: {
        int max = 0;
        int count = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < count; i++) {
            if (max < lastEffectValue_[i]) {
                max = lastEffectValue_[i];
            }
        }
        for (int i = 0; i < 5; i++) {
            targetGroupEffectValue_[i] = 0;
        }
        targetGroupEffectValue_[4] = max;
        break;
    }
    case 0:
    case 4:
    case 5:
    case 6:
        break;
    }
}

// ============================================================================
// RecoveryAutoActionParam
// ============================================================================

THUMB void btl::RecoveryAutoActionParam::setupTarget()
{
    battleSelectTargetParam_.clear();

    if (player_->characterType_ == PLAYER) {
        btl::BattleSelectTarget::setTargetPlayerWithDeath(&battleSelectTargetParam_);
        status::UseAction::getUseType(actionIndex_);
    }

    if (player_->characterType_ == MONSTER) {
        btl::BattleSelectTarget::setTargetMonster(&battleSelectTargetParam_);
    }
}

THUMB void btl::RecoveryAutoActionParam::calcEffectValue()
{
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            targetEffectValue_[i] = 0;
        } else {
            targetEffectValue_[i] = status::UseAction::getEffectValueToMonsterMin(actionIndex_);
        }
    }
}

THUMB void btl::RecoveryAutoActionParam::calcEffectValueException()
{
    if (actionIndex_ == 0xed) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            if (player_ != battleSelectTargetParam_.getSourceCharacterStatus(i)) {
                targetEffectValue_[i] = 0;
            }
        }
    }

    if (actionIndex_ == 0x68) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            if (player_ != battleSelectTargetParam_.getSourceCharacterStatus(i)) {
                targetEffectValue_[i] = 0;
            }
        }
    }

    if (actionIndex_ == 61) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.isDeath()) {
                int hpMax = target->haveStatusInfo_.getHpMax();
                targetEffectValue_[i] = (hpMax - target->haveStatusInfo_.getHp()) / 2;
            }
        }
    }

    if (actionIndex_ == 62) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.isDeath()) {
                int hpMax = target->haveStatusInfo_.getHpMax();
                targetEffectValue_[i] = hpMax - target->haveStatusInfo_.getHp();
            }
        }
    }

    if (actionIndex_ == 0x40) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (!target->haveStatusInfo_.isDeath()) {
                int poison = 0;
                if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison)) {
                    poison = 1;
                }
                if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
                    poison = 1;
                }
                if (poison) {
                    targetEffectValue_[i] = 1000;
                }
            }
        }
    }

    if (actionIndex_ == 0x41) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (!target->haveStatusInfo_.isDeath()) {
                int spazz = 0;
                if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                    spazz = 1;
                }
                if (spazz) {
                    targetEffectValue_[i] = 1000;
                }
            }
        }
    }
}

THUMB void btl::RecoveryAutoActionParam::calcCorrectEffectVelue()
{
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        int hpMax = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHpMax();
        lastEffectValue_[i] = dss::clamp<int>(lastEffectValue_[i], 0,
            hpMax - battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp());
    }
}

THUMB void btl::RecoveryAutoActionParam::calcCorrectEffectVelueException()
{
    int minIndex = -1;
    int minRate = 100;

    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        int hpMax = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHpMax();
        int rate = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp() * 100 / hpMax;
        if (minRate > rate) {
            minRate = rate;
            minIndex = i;
        }
    }

    if (minIndex != -1 && lastEffectValue_[minIndex] != 0) {
        lastEffectValue_[minIndex] = lastEffectValue_[minIndex] + 500;
    }

    if (actionIndex_ == 0x40) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (!target->haveStatusInfo_.isDeath()) {
                int poison = 0;
                if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison)) {
                    poison = 1;
                }
                if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
                    poison = 1;
                }
                if (poison) {
                    lastEffectValue_[i] = 1000;
                } else {
                    lastEffectValue_[i] = 0;
                }
            }
        }
    }

    if (actionIndex_ == 0x41) {
        targetCount_ = battleSelectTargetParam_.sourceCount_;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (!target->haveStatusInfo_.isDeath()) {
                int spazz = 0;
                if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                    spazz = 1;
                }
                if (spazz) {
                    lastEffectValue_[i] = 1000;
                } else {
                    lastEffectValue_[i] = 0;
                }
            }
        }
    }
}

THUMB void btl::RecoveryAutoActionParam::calcTargetCount()
{
    int* total;
    switch (status::UseAction::getUseArea(actionIndex_)) {
    case 1:
        for (int i = 0; i < 4; i++) {
            if (battleSelectTargetParam_.getSourceCountForGroup(i) != 0 && targetGroupCount_[i] != 0) {
                targetGroupEffectValue_[i] = targetGroupEffectValue_[i] / targetGroupCount_[i];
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

THUMB int btl::RecoveryAutoActionParam::isMemberHpDown(int percent)
{
    int i = 0;
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (; i < targetCount_; i++) {
        if (!battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            int hpMax = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHpMax();
            int hp = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
            if (hp < hpMax * (100 - percent) / 100) {
                return 1;
            }
        }
    }

    return 0;
}

THUMB int btl::RecoveryAutoActionParam::isMemberDeath()
{
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            return 1;
        }
    }

    return 0;
}

THUMB int btl::RecoveryAutoActionParam::getMemberSpazz()
{
    int count = 0;
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
            count++;
        }
    }

    return count;
}

THUMB int btl::RecoveryAutoActionParam::countPoison()
{
    int count = 0;
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison)) {
            count++;
        }
    }

    return count;
}

THUMB int btl::RecoveryAutoActionParam::countPoison2()
{
    int count = 0;
    targetCount_ = battleSelectTargetParam_.sourceCount_;

    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
            count++;
        }
    }

    return count;
}

// ============================================================================
// AssistAutoActionParam
// ============================================================================

THUMB void btl::AssistAutoActionParam::setupTarget()
{
    unsigned int useType;
    battleSelectTargetParam_.clear();

    useType = status::UseAction::getUseType(actionIndex_);

    if (useType == 2) {
        btl::BattleSelectTarget::setTargetMonster(&battleSelectTargetParam_);
    }
    if (useType <= 1) {
        btl::BattleSelectTarget::setTargetPlayer(&battleSelectTargetParam_);
    }
}

THUMB void btl::AssistAutoActionParam::calcEffectValue()
{
    if (player_->characterType_ == PLAYER) {
        effectValue_ = 1000;
        if (actionIndex_ == 0x24) {
            effectValue_ = 500;
        }
        if (actionIndex_ == 0x26) {
            effectValue_ = 500;
        }
        if (actionIndex_ == 0x27) {
            effectValue_ = 500;
        }
        if (actionIndex_ == 0x60) {
            effectValue_ = 300;
        }
        if (actionIndex_ == 0x61) {
            effectValue_ = 310;
        }
        if (actionIndex_ == 0x62) {
            effectValue_ = 320;
        }
        if (actionIndex_ == 0x2e) {
            effectValue_ = 3000;
        }
    }
    for (int i = 0; i < 12; i++) {
        targetEffectValue_[i] = effectValue_;
    }
}

THUMB void btl::AssistAutoActionParam::calcEffectValueException()
{
    btl::BattleSelectTargetParam players;
    btl::BattleSelectTargetParam monsters;

    monsters.clear();
    btl::BattleSelectTarget::setTargetMonster(&monsters);
    unkfunc_dqv_021361b4(0x23, &monsters);
    players.clear();
    btl::BattleSelectTarget::setTargetPlayer(&players);
    unkfunc_dqv_02136088(0x24, &monsters, &players);
}

THUMB void btl::AssistAutoActionParam::calcCorrectEffectVelue()
{
    unkfunc_dqv_0213c274();
    unkfunc_dqv_0213c2e8();
    calcCorrectEffectVelueMahokanta();
}

THUMB void btl::AssistAutoActionParam::unkfunc_dqv_0213c274()
{
    btl::BattleSelectTargetParam monsters;

    monsters.clear();
    btl::BattleSelectTarget::setTargetMonster(&monsters);
    if (s_unk_dqv_e430_) {
        unkfunc_dqv_021364ac(0x26, status::StatusChange::StatusDefenceChange, 0x26, 0x27, 0, &monsters);
        unkfunc_dqv_021364ac(0x27, status::StatusChange::StatusDefenceChange, 0x26, 0x27, 0, &monsters);
    } else {
        calcGroupUsedActionFlag(0x26, &monsters);
        calcGroupUsedActionFlag(0x27, &monsters);
    }
}

THUMB void btl::AssistAutoActionParam::unkfunc_dqv_0213c2e8()
{
    btl::BattleSelectTargetParam players;
    btl::BattleSelectTargetParam monsters;

    players.clear();
    monsters.clear();
    btl::BattleSelectTarget::setTargetPlayer(&players);
    btl::BattleSelectTarget::setTargetMonster(&monsters);
    unkfunc_dqv_0213646c(0x2e, status::StatusChange::StatusBaikiruto, &players);
    unkfunc_dqv_0213c344(&players, &monsters);
    unkfunc_dqv_021363f8(0x24, &players);
}

THUMB void btl::AssistAutoActionParam::unkfunc_dqv_0213c344(btl::BattleSelectTargetParam* players, btl::BattleSelectTargetParam* monsters)
{
    if (actionIndex_ == 0x2e) {
        int ok = 0;
        if (s_unk_dqv_e430_) {
            if (player_->haveStatusInfo_.haveStatus_.playerIndex_ == 4 ||
                player_->haveStatusInfo_.haveStatus_.playerIndex_ == 9 ||
                player_->haveStatusInfo_.haveStatus_.playerIndex_ == 0xe) {
                ok = 1;
            }
        } else {
            if (player_->haveStatusInfo_.haveStatus_.playerIndex_ == 4 ||
                player_->haveStatusInfo_.haveStatus_.playerIndex_ == 9) {
                ok = 1;
            }
        }

        if (!ok) {
            int count = players->sourceCount_;
            for (int i = 0; i < count; i++) {
                lastEffectValue_[i] = 0;
            }
            return;
        }

        int monsterCount = monsters->sourceCount_;
        if (s_unk_dqv_e430_ == 0 && monsterCount < 2) {
            int count = players->sourceCount_;
            for (int i = 0; i < count; i++) {
                lastEffectValue_[i] = 0;
            }
            return;
        }

        int count = players->sourceCount_;
        for (int i = 0; i < count; i++) {
            players->getSourceCharacterStatus(i);
            status::CharacterStatus* target = players->getSourceCharacterStatus(i);
            if (s_unk_dqv_e430_) {
                if (target->haveStatusInfo_.haveStatus_.playerIndex_ != 1 &&
                    target->haveStatusInfo_.haveStatus_.playerIndex_ != 0xd &&
                    target->haveStatusInfo_.haveStatus_.playerIndex_ != 0x11) {
                    lastEffectValue_[i] = 0;
                }
            } else {
                if (target->haveStatusInfo_.haveStatus_.playerIndex_ != 1) {
                    lastEffectValue_[i] = 0;
                }
            }
        }
    }
}

THUMB void btl::AssistAutoActionParam::calcCorrectEffectVelueMahokanta()
{
    if (!status::UseAction::func_02021fbc(actionIndex_)) {
        return;
    }

    int count = 0;
    targetCount_ = battleSelectTargetParam_.sourceCount_;
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahokanta)) {
            count++;
        }
    }
    if (count) {
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

// ============================================================================
// DefenceAutoActionParam
// ============================================================================

THUMB void btl::DefenceAutoActionParam::setupTarget()
{
    unsigned int useType;
    battleSelectTargetParam_.clear();

    useType = status::UseAction::getUseType(actionIndex_);

    if (useType == 2) {
        btl::BattleSelectTarget::setTargetMonster(&battleSelectTargetParam_);
    }
    if (useType <= 1) {
        btl::BattleSelectTarget::setTargetPlayer(&battleSelectTargetParam_);
    }

    if (player_->characterType_ == PLAYER) {
        if (actionIndex_ == 0xe6 || actionIndex_ == 0x49) {
            btl::BattleSelectTarget::setTargetPlayerWithDeath(&battleSelectTargetParam_);
            if (status::UseAction::getUseType(actionIndex_) == 0) {
                battleSelectTargetParam_.sourceCount_ = 1;
                battleSelectTargetParam_.setSourceCharacterStatus(0, player_);
            }
        }
    }
}

THUMB void btl::DefenceAutoActionParam::calcEffectValue()
{
    if (player_->characterType_ == PLAYER) {
        effectValue_ = 1000;
        if (actionIndex_ == 0x1d) {
            effectValue_ = 500;
        }
        if (actionIndex_ == 0xe4) {
            effectValue_ = 400;
        }
        if (actionIndex_ == 0x1f) {
            effectValue_ = 500;
        }
        if (actionIndex_ == 0x65) {
            effectValue_ = 500;
        }
    }
    for (int i = 0; i < 12; i++) {
        targetEffectValue_[i] = effectValue_;
    }
}

THUMB void btl::DefenceAutoActionParam::calcEffectValueException()
{
    btl::BattleSelectTargetParam players;
    btl::BattleSelectTargetParam monsters;

    players.clear();
    btl::BattleSelectTarget::setTargetPlayer(&players);
    monsters.clear();
    btl::BattleSelectTarget::setTargetMonster(&monsters);
    if (s_unk_dqv_e430_ == 0) {
        unkfunc_dqv_02136150(0x29, &monsters, &players);
        unkfunc_dqv_02136150(0x2c, &monsters, &players);
        unkfunc_dqv_02136150(0xe6, &monsters, &players);
    }
    unkfunc_dqv_02135fe0(0x1d, &monsters);
    unkfunc_dqv_02135fe0(0xe4, &monsters);
    unkfunc_dqv_021360ec(0x25, &monsters, &players);
    unkfunc_dqv_021361b4(0x60, &monsters);
    unkfunc_dqv_021361b4(0x61, &monsters);
    unkfunc_dqv_021361b4(0x62, &monsters);
    unkfunc_dqv_02136024(0x2d, &players, &monsters);
}

THUMB void btl::DefenceAutoActionParam::calcCorrectEffectVelue()
{
    unkfunc_dqv_0213c5f4();
    unkfunc_dqv_0213c690();
    calcCorrectEffectVelueMahokanta();
}

THUMB void btl::DefenceAutoActionParam::unkfunc_dqv_0213c5f4()
{
    btl::BattleSelectTargetParam monsters;

    monsters.clear();
    btl::BattleSelectTarget::setTargetMonster(&monsters);
    calcGroupUsedActionFlag(0x19, &monsters);
    calcGroupUsedActionFlag(0x1b, &monsters);
    calcGroupUsedActionFlag(0x5a, &monsters);
    calcGroupUsedActionFlag(0x5d, &monsters);
    calcGroupUsedActionFlag(0x1f, &monsters);
    unkfunc_dqv_021363f8(0x1d, &monsters);
    unkfunc_dqv_021363f8(0xe4, &monsters);
    unkfunc_dqv_021363f8(0x5c, &monsters);
    unkfunc_dqv_021363f8(0x65, &monsters);
    unkfunc_dqv_021363f8(0x63, &monsters);
    unkfunc_dqv_021363f8(0x64, &monsters);
    unkfunc_dqv_021363f8(0x66, &monsters);
}

THUMB void btl::DefenceAutoActionParam::unkfunc_dqv_0213c690()
{
    btl::BattleSelectTargetParam players;
    btl::BattleSelectTargetParam monsters;

    players.clear();
    btl::BattleSelectTarget::setTargetPlayer(&players);
    btl::BattleSelectTarget::setTargetMonster(&monsters);
    if (s_unk_dqv_e430_) {
        unkfunc_dqv_021364ac(0x29, status::StatusChange::StatusDefenceChange, 0x29, 0x2c, 0xe6, &players);
        unkfunc_dqv_021364ac(0x2c, status::StatusChange::StatusDefenceChange, 0x29, 0x2c, 0xe6, &players);
        unkfunc_dqv_021364ac(0xe6, status::StatusChange::StatusDefenceChange, 0x29, 0x2c, 0xe6, &players);
    } else {
        unkfunc_dqv_021363f8(0x29, &players);
        unkfunc_dqv_021363f8(0x2c, &players);
        unkfunc_dqv_021363f8(0xe6, &players);
    }
    if (s_unk_dqv_e430_) {
        unkfunc_dqv_0213646c(0x2d, status::StatusChange::StatusFubaha, &players);
    } else {
        unkfunc_dqv_021363f8(0x2d, &players);
    }
    unkfunc_dqv_021363f8(0x25, &players);
}

THUMB void btl::DefenceAutoActionParam::calcCorrectEffectVelueMahokanta()
{
    if (!status::UseAction::func_02021fbc(actionIndex_)) {
        return;
    }

    int count = 0;
    targetCount_ = battleSelectTargetParam_.sourceCount_;
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahokanta)) {
            count++;
        }
    }
    if (count) {
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}
