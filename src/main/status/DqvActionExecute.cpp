// Dragon Quest V: an action's run on its targets (DQIV's BaseAction::exec,
// execMainRoot, execAfterOne and execAfter, split into steps the battle's
// tasks call one at a time) and its result messages. The checks themselves
// are in DqvActionCheck.cpp.
#pragma ipa file
#pragma thumb on
#include "main/status/DqvEquipEffect.hpp"
#include "main/status/DqvActionExecute.hpp"
#include "main/status/DqvActionCheck.hpp"
#include "main/status/BaseActionMessage.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/BaseAction.hpp"


// creation order: the .bss sort puts them at s_result, s_execute, s_done,
// s_actionIndex, s_param, s_resultFlag
static status::UseActionParam* s_param;         // DQIV: BaseAction::useActionParam_
static int s_actionIndex;
static int s_done;                              // 1 once the action's effects ran
static int s_execute;                           // DQIV: executeAction_
static int s_result;                            // the target step's
static int s_resultFlag;                        // DQIV: resultFlag_


static inline void clearInBattle(status::CharacterStatus* chara)
{
    chara->haveStatusInfo_.clearHpInBattle();
    chara->haveStatusInfo_.clearMpInBattle();
    chara->haveStatusInfo_.clearStatusChangeInBattle();
}

// DQIV's BaseAction::exec
THUMB void execAction(status::UseActionParam* param, int flag)
{
    s_done = 0;
    status::BaseActionStatus::flag_.clear();
    status::BaseActionStatus::clearWork();
    s_actionIndex = param->actionIndex_;
    s_param = param;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    unkfunc_dqv_0203cf30(0);
    if (s_actionIndex == 0x7f && !param->targetCharacterStatus_[0]->haveStatusInfo_.isDeath()) {
        unkfunc_dqv_0203cf30(1);
    }
    if (actor) {
        clearInBattle(actor);
    }
    int clearCount = s_param->targetCount_;
    for (int i = 0; i < clearCount; i++) {
        status::CharacterStatus* target = param->targetCharacterStatus_[i];
        if (target) {
            clearInBattle(target);
        }
    }
    if (s_param->actorHaveItemSack_) {
        s_execute = 1;
        if (actor) {
            clearInBattle(actor);
        }
        int count = s_param->targetCount_;
        for (int i = 0; i < count; i++) {
            s_param->currentTargetIndex_ = i;
            execActionMainRoot(0, s_param->targetCharacterStatus_[i]);
            s_param->targetResult_[i] = s_resultFlag;
            status::BaseActionMessage::setExecMessage(s_actionIndex, &s_param->message_[i]);
            status::BaseActionMessage::setResultMessage(s_actionIndex, s_param->targetCharacterStatus_[i], &s_param->message_[i], s_param->result_);
            status::BaseActionMessage::setSplitMessage(s_param->actorCharacterStatus_, s_param->targetCharacterStatus_[i], &s_param->message_[0], s_actionIndex);
            execActionAfterOne(s_param);
        }
        execActionAfterStep();
        return;
    }
    if (flag) {
        checkActorStatusChangeRelease(s_param);
    }
    if (!execBefore(s_param)) {
        status::CharacterStatus* failed = s_param->actorCharacterStatus_;
        if (failed) {
            failed->haveBattleStatus_.setActionFailed(s_actionIndex);
        }
        s_execute = 0;
        return;
    }
    s_execute = 1;
    checkConfusion(s_param);
    unkfunc_dqv_0203dd18(s_param);
    int count = s_param->targetCount_;
    if (count == 0) {
        if (actor) {
            clearInBattle(actor);
        }
        status::BaseActionMessage::setExecMessage(s_actionIndex, &s_param->message_[0]);
        status::BaseActionMessage::setResultMessage(s_actionIndex, s_param->actorCharacterStatus_, &s_param->message_[0], s_param->result_);
        execActionMainRoot(s_param->actorCharacterStatus_, 0);
        status::BaseActionMessage::setSplitMessage(s_param->actorCharacterStatus_, 0, &s_param->message_[0], s_actionIndex);
    } else {
        for (int i = 0; i < count; i++) {
            s_param->currentTargetIndex_ = i;
            unkfunc_dqv_0203de70(s_param);
            status::BaseActionMessage::setExecMessage(s_actionIndex, &s_param->message_[i]);
            status::BaseActionMessage::setExecMessageAdd(s_actionIndex, &s_param->message_[i]);
            if (!s_param->targetCharacterStatus_[i]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusAstoron)
                && checkTargetMahokanta(s_param)) {
                s_param->targetCharacterStatus_[i] = s_param->actorCharacterStatus_;
                s_param->actorCharacterStatus_->haveStatusInfo_.setMahokantaCounter(true);
            }
            if (execActionMainRoot(s_param->actorCharacterStatus_, s_param->targetCharacterStatus_[i])) {
                s_param->targetResult_[i] = s_resultFlag;
                status::BaseActionMessage::setResultMessage(s_actionIndex, s_param->targetCharacterStatus_[i], &s_param->message_[i], s_param->result_);
                if (actor && actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
                    actor->haveStatusInfo_.unkfunc_dqv_0200fd5c(false);
                    s_param->message_[i].spclMessage_[0] = 0xc3916;
                    s_param->actorCharacterStatus_->damageSound_ = status::CharacterStatus::KaishinSe;
                    if (!data_020df028 || i != 1) {
                        s_param->actorCharacterStatus_->haveStatusInfo_.setFirstKaishin(true);
                    }
                    if (data_020df028 && i == 1) {
                        s_param->actorCharacterStatus_->haveStatusInfo_.setSecondKaishin(true);
                    }
                }
                if ((unsigned int)(s_actionIndex - 0x9f) <= 1
                    && (actor->haveStatusInfo_.unkfunc_dqv_0200fdc8() || actor->haveStatusInfo_.unkfunc_dqv_0200fe08())) {
                    if (s_param->actorCharacterStatus_->characterType_ == PLAYER) {
                        s_param->message_[0].spclMessage_[0] = 0xc3916;
                        s_param->actorCharacterStatus_->damageSound_ = status::CharacterStatus::TsukonSe;
                    } else {
                        s_param->message_[0].spclMessage_[1] = 0xc3919;
                        s_param->actorCharacterStatus_->damageSound_ = status::CharacterStatus::TsukonSe;
                    }
                }
            }
            execActionAfterOne(s_param);
            status::BaseActionMessage::setSplitMessage(s_param->actorCharacterStatus_, s_param->targetCharacterStatus_[i], &s_param->message_[i], s_actionIndex);
            if (i == 0 && status::unkfunc_dqv_020212e0(s_param->actorCharacterStatus_, s_actionIndex)
                && s_param->targetCharacterStatus_[0]->haveStatusInfo_.isDeath()) {
                s_param->targetCharacterStatus_[1] = 0;
                s_param->targetCount_ = 1;
                break;
            }
        }
    }
    execActionAfterStep();
    if (execFieldAction(s_param)) {
        useMp(s_param);
    }
}

// DQIV's BaseAction::execMainRoot
THUMB int execActionMainRoot(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    s_result = 1;
    s_resultFlag = 0;
    if (target) {
        target->haveStatusInfo_.unk_dqv_a0 = 0;
    }
    if (target) {
        clearInBattle(target);
    }
    unkfunc_dqv_0201e274();
    execActionMain();
    unkfunc_dqv_0201eb00();
    s_param->result_ = s_resultFlag;
    return s_result;
}

// DQV: the battle's action task starts the action (its checks before the targets)
THUMB void unkfunc_dqv_0201e0a0(status::UseActionParam* param)
{
    s_param = param;
    s_actionIndex = param->actionIndex_;
    unkfunc_dqv_0203cfc4(s_actionIndex);
    s_done = 0;
    status::BaseActionStatus::flag_.clear();
    status::BaseActionStatus::clearWork();
    status::CharacterStatus* actor = s_param->actorCharacterStatus_;
    if (actor) {
        actor->haveStatusInfo_.setMultiAttack(false);
    }
    checkActorStatusChangeRelease(s_param);
    if (!execBefore(s_param)) {
        status::CharacterStatus* failed = s_param->actorCharacterStatus_;
        if (failed) {
            failed->haveBattleStatus_.setActionFailed(s_actionIndex);
        }
        s_execute = 0;
        return;
    }
    s_execute = 1;
    checkConfusion(s_param);
    unkfunc_dqv_0203dd18(s_param);
    if (execFieldAction(s_param)) {
        useMp(s_param);
    }
}

// DQV: the current target's messages
THUMB void unkfunc_dqv_0201e138()
{
    if (s_execute) {
        s_result = 1;
        s_resultFlag = 0;
        int i = s_param->currentTargetIndex_;
        unkfunc_dqv_0203de70(s_param);
        status::BaseActionMessage::setExecMessage(s_param->actionIndex_, &s_param->message_[i]);
        status::BaseActionMessage::setExecMessageAdd(s_param->actionIndex_, &s_param->message_[i]);
        status::BaseActionMessage::unkfunc_dqv_0203ba80(s_param);
        status::messageParam_ = s_param;
        status::BaseActionMessage::setSplitMessage(s_param->actorCharacterStatus_, s_param->targetCharacterStatus_[i], &s_param->message_[i], s_param->actionIndex_);
        if (s_param->actionIndex_ == 0xcc) {
            status::g_Party.setBattleMode();
            if (status::g_Party.getCarriageOutAliveCount() == 1) {
                s_param->message_[0].spclMessage_[0] = 0xc3a07;
                return;
            }
            s_param->message_[0].spclMessage_[0] = 0xc3a09;
        }
    }
}

// DQV: the current target's result and its split message (ov000 AfterMessageTask)
THUMB void unkfunc_dqv_0201e1f0()
{
    if (s_execute) {
        int i = s_param->currentTargetIndex_;
        s_param->result_ = s_resultFlag;
        status::BaseActionMessage::setSplitMessage(s_param->actorCharacterStatus_, s_param->targetCharacterStatus_[i], &s_param->message_[i], s_param->actionIndex_);
        execActionAfterOne(s_param);
    }
}

THUMB void unkfunc_dqv_0201e238()
{
    if (s_execute && s_result) {
        if (!checkSelfTargetAlive(s_param)) {
            s_execute = 0;
            s_result = 0;
            return;
        }
        if (!checkMahokantaReflect(s_param)) {
            s_execute = 0;
        }
    }
}

THUMB void unkfunc_dqv_0201e274()
{
    if (s_execute && s_result) {
        unkfunc_dqv_0203aa48(s_param);
        checkActorKaishin(s_param);
        data_020df424 = 0;
        unkfunc_dqv_02039b8c(s_param);
    }
}

// DQIV's BaseAction::execMain
THUMB int execActionMain()
{
    if (!s_execute) {
        return 1;
    }
    s_result = 1;
    int i = s_param->currentTargetIndex_;
    if (!checkSelfTargetAlive(s_param)) {
        s_execute = 0;
        return 0;
    }
    unkfunc_dqv_0203d0a0(s_param, 0);
    applyTargetEffectModifiers(s_param);
    unkfunc_dqv_0203d208(s_param);
    applyActorEffectModifiers(s_param);
    if (!checkTargetBeforeHit(s_param)) {
        s_resultFlag = 0;
        s_result = 0;
        return 1;
    }
    unkfunc_dqv_0203a448(s_param);
    if (!unkfunc_dqv_0203f3f4(s_param)) {
        s_result = 0;
        return 1;
    }
    unkfunc_dqv_0203cff0(s_param);
    s_resultFlag = unkfunc_dqv_02043b38(s_param);
    s_param->targetResult_[i] = s_resultFlag;
    unkfunc_dqv_0201e388();
    return 1;
}

THUMB void unkfunc_dqv_0201e358()
{
    status::UseActionParam* param = s_param;
    int action = param->actionIndex_;
    if (param->currentTargetIndex_ == 1 && status::unkfunc_dqv_020212e0(param->actorCharacterStatus_, action)) {
        checkActorKaishin(s_param);
    }
}

// DQV: the target's result messages (the statuses' "already" messages, special actions)
THUMB void unkfunc_dqv_0201e388()
{
    int action = s_param->actionIndex_;
    status::CharacterStatus* actor = s_param->actorCharacterStatus_;
    int t = s_param->currentTargetIndex_;
    status::CharacterStatus* target = s_param->targetCharacterStatus_[t];
    if (target) {
        status::BaseActionMessage::setResultMessage(action, target, &s_param->message_[t], s_resultFlag);
    } else {
        status::BaseActionMessage::setResultMessage(action, actor, &s_param->message_[t], s_resultFlag);
    }
    status::BaseActionMessage::setSplitMessage(s_param->actorCharacterStatus_, s_param->targetCharacterStatus_[t], &s_param->message_[t], s_param->actionIndex_);
    if (status::BaseActionStatus::mahokantaMessFlag_) {
        status::BaseActionStatus::mahokantaMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (ActionData::get(action)->canceltype == 0x15) {
        if (status::BaseActionStatus::manusaMessFlag_) {
            status::BaseActionStatus::manusaMessFlag_ = 0;
            status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
        }
        if (s_resultFlag == 0 && target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusManusa)) {
            status::BaseActionMessage::setResultMessage(&s_param->message_[t], target->haveStatusInfo_.statusChange_.getAgainDisableMessage(status::StatusChange::StatusManusa), 0);
        }
    }
    if (ActionData::get(action)->canceltype == 0x1f) {
        if (status::BaseActionStatus::confusionMessFlag_) {
            status::BaseActionStatus::confusionMessFlag_ = 0;
            status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
        }
        if (s_resultFlag == 0 && target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusConfusion)) {
            status::BaseActionMessage::setResultMessage(&s_param->message_[t], target->haveStatusInfo_.statusChange_.getAgainDisableMessage(status::StatusChange::StatusConfusion), 0);
        }
    }
    if (status::BaseActionStatus::sleepMessFlag_) {
        status::BaseActionStatus::sleepMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (ActionData::get(action)->canceltype == 0x14) {
        if (s_resultFlag == 0 && target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
            status::BaseActionMessage::setResultMessage(&s_param->message_[t], target->haveStatusInfo_.statusChange_.getAgainDisableMessage(status::StatusChange::StatusSleep), 0);
        }
    }
    if (status::BaseActionStatus::spazzMessFlag_) {
        status::BaseActionStatus::spazzMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (status::BaseActionStatus::baikirutoMessFlag_) {
        status::BaseActionStatus::baikirutoMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (status::BaseActionStatus::poisonMessFlag_) {
        status::BaseActionStatus::poisonMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (status::BaseActionStatus::dragoramMessFlag_) {
        status::BaseActionStatus::dragoramMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], 0xc3b5d, 0);
    }
    if (status::BaseActionStatus::mahotonMessFlag_) {
        status::BaseActionStatus::mahotonMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&s_param->message_[s_param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (ActionData::get(action)->canceltype == 0x1d) {
        if (s_resultFlag == 0 && target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahoton)) {
            status::BaseActionMessage::setResultMessage(&s_param->message_[t], target->haveStatusInfo_.statusChange_.getAgainDisableMessage(status::StatusChange::StatusMahoton), 0);
        }
    }
    // Megazaru
    if (s_actionIndex == 0x3f) {
        if (status::BaseActionStatus::flag_.check(3)) {
            if (status::BaseActionStatus::flag_.check(1)) {
                status::BaseActionStatus::flag_.reset(1);
                status::BaseActionMessage::setResultMessage(&s_param->message_[t], 0xc3b4f, 0);
            }
            if (status::BaseActionStatus::flag_.check(2)) {
                status::BaseActionStatus::flag_.reset(2);
                status::BaseActionMessage::setResultMessage(&s_param->message_[t], 0xc3b4b, 0);
            }
        }
        if (s_resultFlag == 0) {
            status::BaseActionMessage::setResultMessage(&s_param->message_[t], 0, 0);
        }
        status::UseActionParam* param = s_param;
        param->unk_dqv_a0 = param->actionIndex_;
        param->unk_dqv_9c = 0x1e0;
    }
    if (action == 0x1e0) {
        if (s_param->unk_dqv_a0 == 0x3f) {
            actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(true);
            actor->haveStatusInfo_.setKillMyself(false);
        }
        if (s_param->unk_dqv_a0 == 0x18) {
            actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(true);
        }
    }
    if (action == 0x1d4) {
        if (status::BaseActionStatus::flag_.check(1)) {
            status::BaseActionStatus::flag_.reset(1);
            status::BaseActionMessage::setResultMessage(&s_param->message_[t], 0xc3b4f, 0);
        }
        if (status::BaseActionStatus::flag_.check(2)) {
            status::BaseActionStatus::flag_.reset(2);
            status::BaseActionMessage::setResultMessage(&s_param->message_[t], 0xc3b4b, 0);
        }
    }
    if (s_actionIndex == 0x1d6 && target->haveStatusInfo_.isDeath()) {
        status::BaseActionMessage::setResultMessage(&s_param->message_[t], 0, 0);
    }
    // Megante
    if (action == 0x18) {
        int current = s_param->currentTargetIndex_;
        if (s_param->targetCharacterStatus_[current]->haveStatusInfo_.isDeath()) {
            if (status::BaseActionStatus::unk_dqv_0c_) {
                status::BaseActionStatus::unk_dqv_0c_ = 0;
                s_param->message_[current].resultMessage_[0] = 0xc391c;
            }
        } else if (status::BaseActionStatus::unk_dqv_0c_) {
            status::BaseActionStatus::unk_dqv_0c_ = 0;
            s_param->message_[current].resultMessage_[0] = 0xc391c;
            if (s_param->unk_dqv_b8 == 0) {
                s_param->message_[current].resultMessage_[0] = 0xc3af7;
            }
        }
        status::UseActionParam* param = s_param;
        param->unk_dqv_a0 = param->actionIndex_;
        param->unk_dqv_9c = 0x1e0;
    }
    if (target && target->haveStatusInfo_.unkfunc_dqv_0200ff08()) {
        status::BaseActionMessage::setResultMessage(&s_param->message_[t], 0xc3b69, 0);
    }
    // the Megante ring
    if (action == 0x1ec) {
        if (s_param->targetCharacterStatus_[t]->haveStatusInfo_.isDeath()) {
            if (status::BaseActionStatus::unk_dqv_0c_) {
                status::BaseActionStatus::unk_dqv_0c_ = 0;
                s_param->message_[t].resultMessage_[0] = 0xc391c;
            }
        } else if (status::BaseActionStatus::unk_dqv_0c_) {
            status::BaseActionStatus::unk_dqv_0c_ = 0;
            s_param->message_[t].resultMessage_[0] = 0xc391c;
            if (s_param->unk_dqv_b8 == 0) {
                s_param->message_[t].resultMessage_[0] = 0xc3af7;
            }
        }
        status::HaveStatusInfo* info = &actor->haveStatusInfo_;
        int count = info->haveItem_.getCount();
        for (int i = 0; i < count; i++) {
            if (info->haveItem_.isEquipment(i) && info->haveItem_.getItem(i) == 0x9c) {
                info->execThrow(i);
                break;
            }
        }
    }
    if (s_param->actionIndex_ == 0x2d) {
        int i;
        int count = s_param->targetCount_;
        for (i = 0; i < count; i++) {
            if (i) {
                s_param->message_[i].resultMessage_[0] = 0;
            }
        }
    }
    if (s_param->actionIndex_ == 0x10c) {
        int i;
        int count = s_param->targetCount_;
        for (i = 0; i < count; i++) {
            if (i) {
                s_param->message_[i].resultMessage_[0] = 0;
            }
        }
    }
    if (s_param->actionIndex_ == 0x1c2 && s_resultFlag && s_param->targetCharacterStatus_[0]->haveStatusInfo_.getHp()) {
        int result = s_param->message_[0].resultMessage_[0];
        s_param->message_[0].resultMessage_[0] = 0xc3ce5;
        s_param->message_[0].resultMessage_[1] = result;
    }
    if (action == 0x1ad) {
        int message = status::BaseActionMessage::unkfunc_dqv_0203b9ec(action);
        s_param->message_[0].resultMessage_[0] = 0xc3d7b;
        s_param->message_[0].addMessage_[0] = message;
    }
    if (action == 0x1a0) {
        int message = status::BaseActionMessage::unkfunc_dqv_0203b9ec(action);
        s_param->message_[0].addMessage_[0] = message;
    }
    if (action == 0x30) {
        actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartTurn, 0);
        int next = actor->haveBattleStatus_.actionIndex_;
        status::UseActionParam* param = s_param;
        param->unk_dqv_a0 = param->actionIndex_;
        param->unk_dqv_9c = next;
    }
    if (action == 0xe7) {
        actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartTurn, 0);
        int next = actor->haveBattleStatus_.actionIndex_;
        status::UseActionParam* param = s_param;
        param->unk_dqv_a0 = param->actionIndex_;
        param->unk_dqv_9c = next;
    }
    if (action == 0x23 && actor->haveStatusInfo_.effectValue_ == 0) {
        s_param->message_[0].resultMessage_[0] = 0xc3af9;
    }
    if (action == 0x1de && actor->haveStatusInfo_.isDeath()) {
        s_param->message_[0].resultMessage_[0] = 0xc3926;
    }
}

THUMB void unkfunc_dqv_0201eb00()
{
    if (s_execute && s_result) {
        execActionAddDamage(s_param);
        execActionAddDamageItemForceE(s_param);
        unkfunc_dqv_0203b668(s_param);
        checkTargetAfterHit(s_param);
        unkfunc_dqv_0203f558(s_param);
        s_done = 1;
    }
}

// DQIV's BaseAction::execAfter
THUMB void execActionAfterStep()
{
    if (s_execute) {
        execActionAfter(s_param, 1);
        int i;
        int count = s_param->targetCount_;
        for (i = 0; i < count; i++) {
            if (s_param->targetResult_[i]) {
                s_param->result_ = 1;
            }
        }
    }
}
