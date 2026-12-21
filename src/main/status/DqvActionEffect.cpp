// Dragon Quest V: not in DQIV (main 0x0203DA08-0x0203E380). The effect value
// rules of single actions (DQIV's BaseAction::setEffectValueException and its
// relatives, on the action's UseActionParam). DQV's file after base_action.cpp:
// it reaches BaseAction::timeReverseFlag_ through a pool word of its own.
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/DqvActionCheck.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Random.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/BaseActionMessage.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "main/status/ActionExec.hpp"


// DQV: BaseActionStatus's message flags and the message they show (DQIV's
// mahokantaMessFlag_, confusionMessFlag_, sleepMessFlag_, path1MessFlag_ and
// work_; not named yet)

int data_020df424;                              // DQV: 1 once an action's effect is set for its targets (base_action.cpp)

// DQV: the effect value rules of single actions (DQIV's setEffectValueException)
THUMB void setActionEffectValueException(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    int action = param->actionIndex_;
    if (action == 0x42) {
        actor->haveBattleStatus_.setupParupunteAction();
        int original = param->actionIndex_;
        int replaced = actor->haveBattleStatus_.actionIndex_;
        param->unk_dqv_a0 = original;
        param->unk_dqv_9c = replaced;
    }
    if (status::BaseActionStatus::unkfunc_dqv_020212a4(action)) {
        int value = param->unk_dqv_bc;
        if (actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
            value = param->unk_dqv_bc;
        }
        param->unkfunc_dqv_020228ec(value);
        param->unkfunc_dqv_02022904(value);
        unkfunc_dqv_0203dcac(param);
    }
    if (action == 0x1DE) {
        int value = actor->haveStatusInfo_.getHpMax() / 6;
        if (value == 0) {
            value = 1;
        }
        param->setEffectValue(value, value, value);
    }
    if (action == 0x53) {
        int value = param->unk_dqv_bc;
        param->setEffectValue(value, value, value);
    }
    if (action == 0x54) {
        int value = param->unk_dqv_bc;
        param->setEffectValue(value, value, value);
    }
    if (action == 0x55) {
        int value = param->unk_dqv_bc;
        param->setEffectValue(value, value, value);
    }
    if (action == 0x6A) {
        int value = param->unk_dqv_bc;
        if (target->haveBattleStatus_.metal_ == 0) {
            value += 60;
        }
        param->setEffectValue(value, value, value);
    }
    if (action == 0xA1) {
        int value = param->unk_dqv_bc * 150 / 100;
        param->setEffectValue(value, value, value);
    }
    if (action == 0xA2 || action == 0xA3 || action == 0xA4 || action == 0xA5 || action == 0xA6 || action == 0xA7
        || action == 0xA8 || action == 0xA9 || action == 0xAA || action == 0xAB || action == 0xAC) {
        int value = param->unk_dqv_bc * 125 / 100;
        param->setEffectValue(value, value, value);
    }
    if (action == 0x52) {
        param->unk_dqv_a0 = param->actionIndex_;
        param->unk_dqv_9c = 0x1E0;
    }
    if (action == 0x56) {
        int value = dss::getRandomVariation(actor->haveStatusInfo_.getAttack(0), 0, 5);
        if (target->haveStatusInfo_.actionDefence_.nifram_ == 3) {
            value = dssrand::rand(2);
        }
        param->setEffectValue(value, value, value);
    }
    if (action == 0x1A5) {
        int value = param->unk_dqv_bc / 4;
        param->setEffectValue(value, value, value);
    }
    if (action == 0x103) {
        status::BaseAction::timeReverseFlag_ = 1;
    }
    if (action == 0x6B) {
        int value;
        if (param->unk_dqv_bc == 1) {
            value = 1;
        } else {
            value = param->unk_dqv_bc / 2;
        }
        param->setEffectValue(value, value, value);
    }
    if (action == 0x19B) {
        int value = param->unk_dqv_bc / 4;
        param->setEffectValue(value, value, value);
    }
    if (action == 0x1D2) {
        status::BaseAction::timeReverseFlag_ = 1;
    }
}

// DQV: three pieces of the actor's equipment each take a quarter off the effect
THUMB void unkfunc_dqv_0203dcac(status::UseActionParam* param)
{
    int count = 0;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x11)) {
        count++;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x103)) {
        count++;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x102)) {
        count++;
    }
    if (count) {
        int value = 75 * param->unk_dqv_bc / 100;
        param->setEffectValue(value, value, value);
    }
}

THUMB int unkfunc_dqv_0203dd18(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    if (action == 0xCC) {
        status::BaseAction::callMonster_[0] = dssrand::rand(5);
    }
    if (action == 0x18) {
        param->actorCharacterStatus_->haveStatusInfo_.setKillMyself(true);
    }
    if (action == 0x3F && param->actorCharacterStatus_->characterType_ == MONSTER) {
        int ctrlId = param->actorCharacterStatus_->haveStatusInfo_.drawCtrlId_;
        btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].setTransOfEnd();
    }
    if (action == 0xB4) {
        param->actorCharacterStatus_->haveStatusInfo_.setKillMyself(true);
    }
    if (action == 0x52) {
        param->actorCharacterStatus_->haveStatusInfo_.setKillMyself(true);
    }
    if (param->actorCharacterStatus_ && !status::UseAction::func_02021f30(param->actionIndex_)) {
        param->actorCharacterStatus_->haveStatusInfo_.setBaikirutoDisable(true);
    }
    if (status::unkfunc_dqv_020212e0(param->actorCharacterStatus_, param->actionIndex_)) {
        param->targetCharacterStatus_[1] = param->targetCharacterStatus_[0];
        param->targetCount_ = 2;
    }
    if (action == 0x1B9) {
        status::BaseAction::callMonster_[0] = g_monster.getMonsterCallIndex();
    }
    if (action == 0x1C3) {
        status::BaseAction::callMonster_[0] = g_monster.getMonsterCallIndex();
    }
    if (action == 0x10C) {
        status::BaseAction::callMonster_[0] = g_monster.getMonsterCallIndex();
    }
    if (action == 0x1EC && param->actorCharacterStatus_) {
        param->actorCharacterStatus_->haveStatusInfo_.setHp(0);
        param->actorCharacterStatus_->haveStatusInfo_.setExecuteMeganteRing(true);
        param->actorCharacterStatus_->haveStatusInfo_.clearHpInBattle();
    }
    if (action == 0x1C8) {
        int count = status::g_Party.unkfunc_dqv_0200c984();
        for (int i = 0; i < count; i++) {
            param->targetCharacterStatus_[i] = param->targetCharacterStatus_[0];
        }
        param->targetCount_ = count;
    }
    if (action == 0x1BF) {
        param->message_[param->targetCount_ - 1].addMessage_[0] = 0xC3C38;
    }
    return 1;
}

// DQV: action 0x1C8 is done by the party member it falls to; the actions that
// actions 0x1E0 and 0x1E4 stand for
THUMB int unkfunc_dqv_0203de70(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (action == 0x1C8) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        int n = 0;
        for (int i = 0; i < count; i++) {
            if (status::g_Party.isInsideCarriage(i) && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
                if (n == param->currentTargetIndex_) {
                    param->actorCharacterStatus_ = status::g_Party.getPlayerStatus(i);
                    break;
                }
                n++;
            }
        }
    }
    if (action == 0x1E0) {
        if (param->unk_dqv_a0 == 0x3F) {
            actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(true);
        }
        if (param->unk_dqv_a0 == 0x18) {
            actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(true);
        }
        if (param->unk_dqv_a0 == 0x52) {
            actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(true);
        }
    }
    if (action == 0x1E4 && param->unk_dqv_a0 == 0xB4) {
        actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(true);
    }
    return 1;
}

// DQV: after the action at one target (DQIV's BaseAction::execAfterOne)
THUMB int execActionAfterOne(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    int index = param->currentTargetIndex_;
    status::CharacterStatus* target = param->targetCharacterStatus_[index];
    if (index == 0 && status::unkfunc_dqv_020212e0(param->actorCharacterStatus_, action)) {
        if (param->targetCharacterStatus_[0]->haveStatusInfo_.isDeath()) {
            param->targetCharacterStatus_[1] = 0;
            param->targetCount_ = 1;
        }
        param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200fd5c(false);
    }
    if (param->actionIndex_ == 0xB4) {
        param->unk_dqv_a0 = param->actionIndex_;
        param->unk_dqv_9c = 0x1E4;
        param->actorCharacterStatus_->haveStatusInfo_.setKillMyself(true);
    }
    if (status::BaseActionStatus::mahokantaMessFlag_) {
        status::BaseActionStatus::mahokantaMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&param->message_[param->currentTargetIndex_], 0, 0);
    }
    if (status::BaseActionStatus::confusionMessFlag_) {
        status::BaseActionStatus::confusionMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&param->message_[param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (status::BaseActionStatus::sleepMessFlag_) {
        status::BaseActionStatus::sleepMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&param->message_[param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (status::BaseActionStatus::baikirutoMessFlag_) {
        status::BaseActionStatus::baikirutoMessFlag_ = 0;
        status::BaseActionMessage::setResultMessage(&param->message_[param->currentTargetIndex_], status::BaseActionStatus::work_, 0);
    }
    if (status::UseAction::getDamageType(param->actionIndex_) == 10 && param->result_ == 0) {
        int t = param->currentTargetIndex_;
        if (param->targetCharacterStatus_[t]
            && param->targetCharacterStatus_[t]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
            status::BaseActionMessage::setResultMessage(&param->message_[t], 0xC3B0F, 0);
        }
    }
    if (param->targetCharacterStatus_[index] && target->haveStatusInfo_.unkfunc_dqv_0200ff08()) {
        status::BaseActionMessage::setResultMessage(&param->message_[index], 0xC3B69, 0);
    }
    if (action == 0x1C8 && index == param->targetCount_ - 1) {
        param->message_[index].addMessage_[0] = ActionData::get(action)->unk_14;
    }
    if (action == 0xF1 && param->result_ && dssrand::rand(8) == 0) {
        param->actorCharacterStatus_->haveStatusInfo_.execThrow(param->actorCharacterStatus_->haveBattleStatus_.sortIndex_);
        status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3AB3, 0);
    }
    if (action == 0x13F && param->result_ && dssrand::rand(8) == 0) {
        status::BaseAction::setBreakPrayRing(1);
        status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3AB3, 0);
    }
    if (action == 0x1A0) {
        status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3BFC, 0);
    }
    if (action == 0x1EC) {
        if (param->actorCharacterStatus_ && param->targetCount_ - 1 == param->currentTargetIndex_) {
            param->message_[param->targetCount_ - 1].addMessage_[0] = 0xC3B67;
            param->actorCharacterStatus_->haveStatusInfo_.setExecuteMeganteRing(true);
        }
        status::HaveStatusInfo::setGlbMeganteRing(false);
    }
    if (action == 0x1EB) {
        status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3B6E, 0);
    }
    return 1;
}

// DQV: after the action (DQIV's BaseAction::execAfter)
THUMB int execActionAfter(status::UseActionParam* param, int flag)
{
    int action = param->actionIndex_;
    if (param->actorCharacterStatus_) {
        param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200fd5c(false);
        param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200fd9c(false);
        param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200fddc(false);
    }
    if (action == 0x13D) {
        int hit = 0;
        int i;
        int count = param->targetCount_;
        for (i = 0; i < count; i++) {
            if (param->targetResult_[i]) {
                hit = 1;
            }
        }
        if (!hit) {
            for (int j = 0; j < count; j++) {
                status::UseActionMessage* message = &param->message_[j];
                message->execMessage_[0] = 0xC40FA;
                message->resultMessage_[0] = 0;
            }
        } else {
            for (int j = 0; j < count; j++) {
                status::UseActionMessage* message = param->message_;
                message[j].resultMessage_[0] = 0;
                message[0].execMessage_[0] = 0;
                message[0].resultMessage_[0] = 0xC40F7;
                if (message[j].resultMessage_[0] == 0xC40FA) {
                    message[j].resultMessage_[0] = 0;
                }
            }
        }
    }
    if (flag == 0) {
        return 1;
    }
    if (param->actionIndex_ == 0x3F && status::BaseActionStatus::flag_.check(4)) {
        status::BaseActionStatus::flag_.reset(4);
    }
    if (param->actorCharacterStatus_) {
        param->actorCharacterStatus_->haveStatusInfo_.setBaikirutoDisable(false);
    }
    if (param->actionIndex_ == 0x31) {
        int count = param->targetCount_;
        for (int i = 0; i < count; i++) {
            status::UseActionMessage* message = &param->message_[i];
            if (i) {
                message->resultMessage_[0] = 0;
            }
        }
    }
    if (action == 0x7D) {
        int count = param->targetCount_;
        for (int i = 0; i < count; i++) {
            if (param->targetResult_[i]) {
                param->result_ = 1;
            }
        }
        for (int i = 0; i < count; i++) {
            status::UseActionMessage* message = &param->message_[i];
            if (param->result_) {
                message->resultMessage_[0] = 0xC4254;
            } else {
                param->message_[0].resultMessage_[0] = 0xC40D3;
                message->resultMessage_[0] = 0;
            }
        }
    }
    return 1;
}

