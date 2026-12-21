// Dragon Quest V: not in DQIV (main 0x02039B8C-0x0203B854). DQV's checks of an
// action on its current target before and after it hits, each on the action's
// UseActionParam: the statuses that block or change it (Astoron, Jouk, the
// sleep and spazz guards, Fubaha, the poisons), the MP it needs, the
// counter-spells, and the action record's messages (data_020de710, which
// BaseActionMessage.cpp reads).
#include "main/status/DqvActionCheck.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionMessage.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/StatusChange.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/global/Global.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/UseItem.hpp"
#include "ov015/btl/BattleSelectTarget.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/ActionExec.hpp"


status::DqvActionMessageData status::data_020de710;

THUMB void unkfunc_dqv_02039b8c(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (g_Global.fightStadiumFlag_ != 0) {
        return;
    }
    status::CharacterStatus* target = unkfunc_dqv_02039bf8(param);
    if (target) {
        target->haveStatusInfo_.clearHpInBattle();
        target->haveStatusInfo_.clearMpInBattle();
        target->haveStatusInfo_.clearStatusChangeInBattle();
    }
    if (status::unkfunc_dqv_020212e0(param->actorCharacterStatus_, action) && param->targetCount_ != 2) {
        actor->haveStatusInfo_.setMultiAttack(1);
        data_020df028 = 1;
        param->targetCharacterStatus_[1] = param->targetCharacterStatus_[0];
        param->targetCount_ = 2;
    }
}

THUMB status::CharacterStatus* unkfunc_dqv_02039bf8(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    if (status::unkfunc_dqv_02021348(actor)) {
        return 0;
    }
    if (actor->haveStatusInfo_.isMultiAttack()) {
        data_020df424 = 0;
        return 0;
    }
    if (status::UseAction::func_02021f78(action) && actor->characterType_ == MONSTER
        && btl::BattleSelectTarget::setTargetCrossFire(param)) {
        return param->targetCharacterStatus_[0];
    }
    if (status::UseAction::func_02022144(action)) {
        unkfunc_dqv_0203d0a0(param, 1);
        if (target->characterType_ == PLAYER) {
            btl::BattleSelectTarget::setTargetSpecial(param);
            param->setEffectValue(param->unk_dqv_bc, param->unk_dqv_bc, 0);
        }
        if (target->characterType_ == MONSTER) {
            btl::BattleSelectTarget::setTargetSpecial(param);
            param->setEffectValue(param->unk_dqv_bc, 0, param->unk_dqv_bc);
        }
        return param->targetCharacterStatus_[0];
    }
    return 0;
}

THUMB int checkMahokantaReflect(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    if (action == 0x1B9) {
        return 1;
    }
    if (action == 0x1B9 + 0x33) {
        return 1;
    }
    if (action == 0x1B9 + 0x32) {
        return 1;
    }
    status::CharacterStatus** target = &param->targetCharacterStatus_[param->currentTargetIndex_];
    if (*target == 0) {
        return 1;
    }
    if (param->actorCharacterStatus_->haveStatusInfo_.isDeath()) {
        return 0;
    }
    if (checkTargetMahokanta(param)) {
        *target = param->actorCharacterStatus_;
        param->actorCharacterStatus_->haveStatusInfo_.setMahokantaCounter(1);
    }
    return 1;
}

THUMB int checkTargetBeforeHit(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (action == 0x3F && actor == target) {
        param->unk_dqv_a0 = action;
        param->unk_dqv_9c = 0x1E0;
        return 0;
    }
    if (checkCarriageArea(param)) {
        return 0;
    }
    if (!checkTargetZaoraruZaoriku(param)) {
        return 0;
    }
    if (!checkNotOnDead(param)) {
        return 0;
    }
    setMonsterChangeByMp(param);
    checkTargetBaikiruto(param);
    if (!checkTargetAstoron(param)) {
        return 0;
    }
    checkTargetFubaha(param);
    checkTargetDefence(param);
    if (!checkTargetJouk(param)) {
        return 0;
    }
    if (!unkfunc_dqv_0203a278(param)) {
        return 0;
    }
    if (checkPoisonAgain(param)) {
        return 1;
    }
    return 0;
}

THUMB int checkTargetZaoraruZaoriku(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (status::HaveAction::isTownMode()) {
        if ((action == 0x7F || action == 0x80) && target->haveStatusInfo_.isDeath() == 0) {
            status::HaveStatusInfo::setGlbMegazaruRing(1);
        }
    } else {
        if ((action == 0x3D || action == 0x3E) && target->haveStatusInfo_.isDeath() == 0) {
            status::BaseActionMessage::setResultMessage(&param->message_[0], 0xC3AF9, 0);
            return 0;
        }
    }
    return 1;
}

THUMB int checkNotOnDead(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == 0) {
        return 1;
    }
    if (ActionData::get(action)->isNotOnDead() == 1 && target->haveStatusInfo_.isDeath()) {
        return 0;
    }
    return 1;
}

THUMB void checkTargetBaikiruto(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target != 0 && action == 0x2C) {
        status::StatusChange* statusChange = &target->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusBaikiruto)) {
            status::BaseActionMessage::setExecMessage(action, &param->message_[0]);
            status::BaseActionMessage::setResultMessage(&param->message_[0],
                statusChange->getAgainDisableMessage(status::StatusChange::StatusBaikiruto), 0);
        }
    }
}

THUMB int checkTargetAstoron(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == 0) {
        return 1;
    }
    if (status::UseAction::func_02021f98(action)
        && target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusAstoron)) {
        status::UseActionMessage* message = &param->message_[param->currentTargetIndex_];
        status::BaseActionMessage::setExecMessage(action, message);
        status::BaseActionMessage::setResultMessage(message,
            target->haveStatusInfo_.statusChange_.getResultMessage2(status::StatusChange::StatusAstoron, param->actorCharacterStatus_->characterType_), 0);
        return 0;
    }
    return 1;
}

THUMB void checkTargetFubaha(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target != 0 && status::UseAction::func_02021ea0(action)) {
        target->haveStatusInfo_.setFubahaFlag(1);
        if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusFubaha)) {
            param->unkfunc_dqv_020228ec(param->unk_dqv_c0 / 2);
            param->unkfunc_dqv_02022904(param->unk_dqv_c4 / 2);
        }
    }
}

THUMB void checkTargetDefence(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == 0 || action == 0x1DE) {
        return;
    }
    if (status::UseAction::getDamageType(action) == 1) {
        status::StatusChange* statusChange = &target->haveStatusInfo_.statusChange_;
        if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x5A)) {
            if (statusChange->isEnable(status::StatusChange::StatusSleep)) {
                statusChange->setup2(status::StatusChange::StatusDefence, 0);
            }
            if (statusChange->isEnable(status::StatusChange::StatusSpazz)) {
                statusChange->setup2(status::StatusChange::StatusDefence, 0);
            }
            if (statusChange->isEnable(status::StatusChange::StatusDefence)) {
                if (param->unk_dqv_c0 != 1) {
                    param->unkfunc_dqv_020228ec(param->unk_dqv_c0 / 2);
                }
                if (param->unk_dqv_c4 != 1) {
                    param->unkfunc_dqv_02022904(param->unk_dqv_c4 / 2);
                }
            }
            return;
        }
        if (statusChange->isEnable(status::StatusChange::StatusSleep)) {
            return;
        }
        if (statusChange->isEnable(status::StatusChange::StatusRest)) {
            return;
        }
        if (statusChange->isEnable(status::StatusChange::StatusSpazz)) {
            return;
        }
        if (statusChange->isEnable(status::StatusChange::StatusConfusion)) {
            return;
        }
        if (!statusChange->isEnable(status::StatusChange::StatusDefence)) {
            return;
        }
        if (statusChange->getActionIndex(status::StatusChange::StatusDefence) == 0x49) {
            if (param->unk_dqv_c0 != 1) {
                param->unkfunc_dqv_020228ec(param->unk_dqv_c0 / 2);
            }
            if (param->unk_dqv_c4 != 1) {
                param->unkfunc_dqv_02022904(param->unk_dqv_c4 / 2);
            }
            return;
        }
        if (statusChange->getActionIndex(status::StatusChange::StatusDefence) == 0x4A) {
            param->unkfunc_dqv_020228ec(param->unk_dqv_c0 / 4);
            param->unkfunc_dqv_02022904(param->unk_dqv_c4 / 4);
        }
    }
}

// (the actor is read into a local between action and the target, and the local
// serves the null test and the first call only: the later calls read the param again)
THUMB int checkTargetJouk(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0) {
        return 1;
    }
    if (target == 0) {
        return 1;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        return 1;
    }
    if (param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200fdc8()) {
        return 1;
    }
    if (param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200fe08()) {
        return 1;
    }
    if (status::UseAction::func_02021ee8(action)) {
        status::StatusChange* statusChange = &target->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusSleep)) {
            return 1;
        }
        if (statusChange->isEnable(status::StatusChange::StatusSpazz)) {
            return 1;
        }
        if (target->haveBattleStatus_.isJouk()) {
            status::UseActionMessage* message = &param->message_[param->currentTargetIndex_];
            status::BaseActionMessage::setExecMessage(action, message);
            status::BaseActionMessage::setResultMessage(message, 0xC392C, 0);
            param->result_ = 0;
            target->haveStatusInfo_.setTargetJouk(1);
            target->haveStatusInfo_.unkfunc_dqv_0200f7fc(1);
            target->haveStatusInfo_.setUseActionEffectValue(0);
            return 0;
        }
        if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x57) && dssrand::rand(6) == 0) {
            status::UseActionMessage* message = &param->message_[param->currentTargetIndex_];
            status::BaseActionMessage::setExecMessage(action, message);
            status::BaseActionMessage::setResultMessage(message, 0xC392C, 0);
            param->result_ = 0;
            target->haveStatusInfo_.setTargetJouk(1);
            target->haveStatusInfo_.unkfunc_dqv_0200f7fc(1);
            target->haveStatusInfo_.setUseActionEffectValue(0);
            return 0;
        }
    }
    return 1;
}

THUMB int unkfunc_dqv_0203a278(status::UseActionParam* param)
{
    return 1;
}

THUMB int checkPoisonAgain(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == 0) {
        return 1;
    }
    if (action == 0x5B) {
        status::StatusChange* statusChange = &target->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusPoison)) {
            status::BaseActionMessage::setResultMessage(&param->message_[param->currentTargetIndex_],
                statusChange->getAgainEnableMessage(status::StatusChange::StatusPoison), 0);
            param->result_ = 0;
            return 0;
        }
    }
    if (action == 0x5C) {
        status::StatusChange* statusChange = &target->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusPoison2)) {
            status::BaseActionMessage::setResultMessage(&param->message_[param->currentTargetIndex_],
                statusChange->getAgainEnableMessage(status::StatusChange::StatusPoison2), 0);
            param->result_ = 0;
            return 0;
        }
    }
    return 1;
}

THUMB void setMonsterChangeByMp(status::UseActionParam* param)
{
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target != 0) {
        if (target->haveStatusInfo_.getMp() == 0) {
            status::BaseActionStatus::setMonsterChange(1);
        } else {
            status::BaseActionStatus::setMonsterChange(0);
        }
    }
}

THUMB int execFieldAction(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    if (action == 0x7A || action == 0x7B || action == 0x7C) {
        if (param->result_) {
            return 1;
        }
        return 0;
    }
    if (action == 0x7D) {
        if (param->result_) {
            return 1;
        }
        return 0;
    }
    if (action == 0x81) {
        if (status::execRula()) {
            return 1;
        }
        return 0;
    }
    if (action == 0x82) {
        if (status::execRiremito()) {
            return 1;
        }
        return 0;
    }
    if (action == 0x84) {
        if (status::execImpas()) {
            return 1;
        }
        return 0;
    }
    if (action == 0x86) {
        if (status::execLanaruta()) {
            return 1;
        }
        return 0;
    }
    if (action == 0x88) {
        if (status::unkfunc_dqv_020218ac()) {
            return 1;
        }
        return 0;
    }
    if (action == 0x83) {
        if (status::unkfunc_dqv_020218e0()) {
            return 1;
        }
        return 0;
    }
    if (action == 0x7E) {
        if (param->result_) {
            return 1;
        }
        return 0;
    }
    if (action == 0x87) {
        if (param->result_) {
            return 1;
        }
        return 0;
    }
    if (action == 0x7F) {
        if (unkfunc_dqv_0203cf50(param) == 0) {
            return 1;
        }
        return 0;
    }
    if (action == 0x80) {
        if (param->result_) {
            return 1;
        }
        return 0;
    }
    return 1;
}

THUMB void unkfunc_dqv_0203a448(status::UseActionParam* param)
{
}

THUMB void checkTargetAfterHit(status::UseActionParam* param)
{
    checkTargetReleaseConfusionSleep(param);
    unkfunc_dqv_0203a5b4(param);
    applyMahokite(param);
}

THUMB void checkTargetReleaseConfusionSleep(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0 || target == 0
        || actor->haveStatusInfo_.unkfunc_dqv_0200fe48()
        || target->haveStatusInfo_.unkfunc_dqv_0200fe88() || param->unk_dqv_bc == 0) {
        return;
    }
    if (!status::UseAction::func_02022004(action)) {
        return;
    }
    if (target->haveStatusInfo_.isDeath()) {
        return;
    }
    status::StatusChange* statusChange = &target->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(status::StatusChange::StatusConfusion)) {
        int release = 0;
        if (target->characterType_ == PLAYER) {
            release = dssrand::rand(2) == 0 ? 1 : 0;
        }
        if (target->characterType_ == MONSTER) {
            release = dssrand::rand(4) == 0 ? 1 : 0;
        }
        if (release) {
            statusChange->release(status::StatusChange::StatusConfusion);
            target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
            target->haveStatusInfo_.setStatusChangeRelease(1);
            status::BaseActionMessage::setAddMessage(&param->message_[param->currentTargetIndex_], 0xC3C70, 0);
        }
    }
    if (statusChange->isEnable(status::StatusChange::StatusSleep)) {
        int release = 0;
        if (target->characterType_ == PLAYER) {
            release = dssrand::rand(2) == 0 ? 1 : 0;
        }
        if (target->characterType_ == MONSTER) {
            release = dssrand::rand(4) == 0 ? 1 : 0;
        }
        if (release) {
            statusChange->release(status::StatusChange::StatusSleep);
            target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
            target->haveStatusInfo_.setStatusChangeRelease(1);
            status::UseActionMessage* message = &param->message_[param->currentTargetIndex_];
            if (message->addMessage_[0] != 0) {
                message->addMessage_[1] = 0xC3C6A;
            } else {
                status::BaseActionMessage::setAddMessage(message, 0xC3C6A, 0);
            }
        }
    }
}

THUMB void unkfunc_dqv_0203a5b4(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    int index = param->currentTargetIndex_;
    if (param->targetCharacterStatus_[index] != 0 && (action == 0x69 || action == 0xEA)) {
        status::BaseActionMessage::setExecMessage(&param->message_[index], 0, 0xAAE66, 0, 0);
    }
}

THUMB void applyMahokite(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0 || target == 0 || action == 0x24 || status::HaveAction::isTownMode()) {
        return;
    }
    if (ActionData::get(action)->isMahokiteTarget() && target->haveStatusInfo_.isDeath() == 0
        && target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahokite)
        && param->unk_dqv_c0 != 0 && actor != target) {
        int mp = status::UseAction::getUseMp(action);
        if (mp != 0) {
            target->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ResultAction, mp);
            target->haveStatusInfo_.setAddMahotoraExecute(1);
            target->haveStatusInfo_.unk_dqv_90 = mp;
            status::BaseActionMessage::setAddMessage(&param->message_[param->currentTargetIndex_], 0, 0xC3B5F);
        }
    }
}

THUMB int checkTargetMahokanta(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    if (actor == target) {
        return 0;
    }
    if (actor->haveStatusInfo_.isDeath()) {
        return 0;
    }
    if (target->characterType_ == PLAYER
        && status::PartyStatus::isInsideCarriageForPlayerIndex(target->haveStatusInfo_.haveStatus_.playerIndex_)) {
        return 0;
    }
    if (status::UseAction::func_02021fbc(action)) {
        status::StatusChange* statusChange = &target->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusMahokanta)) {
            int index = param->currentTargetIndex_;
            param->message_[index].spclMessage_[0] = statusChange->getResultMessage2(status::StatusChange::StatusMahokanta, target->characterType_);
            return 1;
        }
        if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x63) && dssrand::rand(3) == 0) {
            int index = param->currentTargetIndex_;
            statusChange->getResultMessage3(status::StatusChange::StatusMahokanta, target->characterType_);
            param->message_[index].spclMessage_[0] = 0xC3938;
            return 1;
        }
        if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x6F) && dssrand::rand(3) == 0) {
            int index = param->currentTargetIndex_;
            statusChange->getResultMessage3(status::StatusChange::StatusMahokanta, target->characterType_);
            param->message_[index].spclMessage_[0] = 0xC3938;
            return 1;
        }
    }
    return 0;
}

THUMB int checkCarriageArea(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    if (status::HaveAction::isTownMode()) {
        return 0;
    }
    if (status::UseAction::getUseArea(action) != status::UseItem::BattleHorse) {
        return 0;
    }
    if (target->characterType_ == PLAYER
        && status::PartyStatus::isInsideCarriageForPlayerIndex(actor->haveStatusInfo_.haveStatus_.playerIndex_)) {
        return 1;
    }
    return 0;
}

THUMB int checkActorStatusChangeRelease(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (actor == 0) {
        return 0;
    }
    if (param->actionIndex_ == 0x1DE) {
        return 0;
    }
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    statusChange->execStartOfTurn();
    int release = statusChange->isRelease();
    if (release != 0 && release == status::StatusChange::StatusSleep) {
        return 1;
    }
    return 0;
}

THUMB void checkConfusion(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (actor != 0 && param->actionIndex_ != 0x1DE) {
        status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusConfusion)
            || statusChange->getExecMessage1(status::StatusChange::StatusConfusion)) {
            param->message_[0].beforeMessage_[0] = 0xC3B96;
        }
    }
}

THUMB void checkActorKaishin(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    int action = param->actionIndex_;
    if (actor == 0 || status::unkfunc_dqv_02021348(actor) || actor->haveStatusInfo_.isConfuseMissAttack()
        || actor->haveStatusInfo_.unkfunc_dqv_02010008() || actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x33)) {
        return;
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusBaikiruto)
        && !actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x2C)) {
        return;
    }
    if (status::UseAction::func_02021f54(action)) {
        if (actor->characterType_ == PLAYER) {
            if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x2C)) {
                if (dssrand::rand(2) == 0) {
                    actor->haveStatusInfo_.unkfunc_dqv_0200fd5c(1);
                } else {
                    actor->haveStatusInfo_.unkfunc_dqv_0200fe1c(1);
                }
            } else if (dssrand::rand(0x20) == 0) {
                actor->haveStatusInfo_.unkfunc_dqv_0200fd5c(1);
            }
        }
        if (actor->haveStatusInfo_.isAllKaishin()) {
            actor->haveStatusInfo_.unkfunc_dqv_0200fd5c(1);
        }
        if (action == 0x9F && dssrand::rand(4) == 0) {
            actor->haveStatusInfo_.unkfunc_dqv_0200fd9c(1);
        }
        if (action == 0xA0) {
            actor->haveStatusInfo_.unkfunc_dqv_0200fddc(1);
        }
    }
    if (action == 0xC9 && dssrand::rand(4) == 0) {
        actor->haveStatusInfo_.unkfunc_dqv_0200fd9c(1);
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fe48()) {
        actor->haveStatusInfo_.unkfunc_dqv_0200fd5c(0);
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        if (actor->characterType_ == PLAYER) {
            param->message_[param->currentTargetIndex_].spclMessage_[0] = 0xC3916;
            param->actorCharacterStatus_->damageSound_ = status::CharacterStatus::KaishinSe;
        } else {
            param->message_[0].spclMessage_[0] = 0xC3919;
            param->actorCharacterStatus_->damageSound_ = status::CharacterStatus::TsukonSe;
        }
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fdc8() || actor->haveStatusInfo_.unkfunc_dqv_0200fe08()) {
        if (actor->characterType_ == PLAYER) {
            param->message_[0].spclMessage_[0] = 0xC3916;
            param->actorCharacterStatus_->damageSound_ = status::CharacterStatus::TsukonSe;
            return;
        }
        param->message_[0].spclMessage_[1] = 0xC3919;
        param->actorCharacterStatus_->damageSound_ = status::CharacterStatus::TsukonSe;
    }
}

THUMB void unkfunc_dqv_0203aa48(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    actor->haveStatusInfo_.unkfunc_dqv_0200ffdc(0);
    if (target != 0 && status::BaseAction::eventBattle_ == 0 && status::UseAction::func_02022090(action)) {
        status::HaveEquipment* equipment = &actor->haveStatusInfo_.haveEquipment_;
        if (equipment->isEquipItem(0x33) && dssrand::rand(6) == 0) {
            actor->haveStatusInfo_.unkfunc_dqv_0200ffdc(1);
        }
        if (equipment->isEquipItem(0x40) && dssrand::rand(6) == 0) {
            actor->haveStatusInfo_.unkfunc_dqv_0200ffdc(1);
        }
    }
}

THUMB int execBefore(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (actor == 0) {
        return 1;
    }
    if (checkActorInCarriage(param)) {
        return 0;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_02010298()) {
        actor->haveStatusInfo_.unkfunc_dqv_02010274(0);
    }
    if (param->actionIndex_ == 0x1DE) {
        return 1;
    }
    if (checkActorAstoron(param)) {
        return 0;
    }
    if (checkSpazz(param)) {
        return 0;
    }
    if (checkSleep(param)) {
        return 0;
    }
    if (checkActorRest(param)) {
        return 0;
    }
    if (checkTimeStop(param)) {
        return 0;
    }
    if (unkfunc_dqv_0203ae40(param)) {
        return 0;
    }
    if (status::HaveAction::isBattleMode()) {
        actor->haveBattleStatus_.unkfunc_dqv_02012318(0);
    }
    if (!checkUseMp(param)) {
        return 0;
    }
    if (checkMahoton(param)) {
        return 0;
    }
    if (checkFizzleZone(param)) {
        return 0;
    }
    if (checkActorCurses(param)) {
        return 0;
    }
    if (checkMinadein(param)) {
        return 1;
    }
    return 0;
}

THUMB int checkActorAstoron(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (actor == 0) {
        return 0;
    }
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(status::StatusChange::StatusAstoron)) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getExecMessage(status::StatusChange::StatusAstoron), 0, 0, 0);
        status::BaseActionMessage::setResultMessage(&param->message_[0], 0, 0);
        actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(1);
        return 1;
    }
    return 0;
}

THUMB int checkSpazz(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(status::StatusChange::StatusSpazz)) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getExecMessage(status::StatusChange::StatusSpazz), 0, 0, 0);
        status::BaseActionMessage::setResultMessage(&param->message_[0], 0, 0);
        actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(1);
        return 1;
    }
    if (statusChange->getExecMessage1(status::StatusChange::StatusSpazz)) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getReleaseMessage(), 0, 0, 0);
        status::BaseActionMessage::setResultMessage(&param->message_[0], 0, 0);
        param->actorCharacterStatus_->haveStatusInfo_.setStatusChangeRelease(1);
        actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(1);
        return 1;
    }
    return 0;
}

THUMB int checkSleep(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(status::StatusChange::StatusSleep)) {
        if (param->actionIndex_ == 0x6B) {
            param->message_[0].beforeMessage_[0] = statusChange->getExecMessage(status::StatusChange::StatusSleep);
            param->actorCharacterStatus_->haveStatusInfo_.setSleepAttack(1);
            return 0;
        }
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getExecMessage(status::StatusChange::StatusSleep), 0, 0, 0);
        status::BaseActionMessage::setResultMessage(&param->message_[0], 0, 0);
        actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(1);
        return 1;
    }
    if (statusChange->getExecMessage1(status::StatusChange::StatusSleep)) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getReleaseMessage(), 0, 0, 0);
        status::BaseActionMessage::setResultMessage(&param->message_[0], 0, 0);
        param->actorCharacterStatus_->haveStatusInfo_.setStatusChangeRelease(1);
        return 1;
    }
    return 0;
}

THUMB int checkActorRest(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(status::StatusChange::StatusRest)) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getExecMessage(status::StatusChange::StatusRest), 0, 0, 0);
        actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(1);
        return 1;
    }
    return 0;
}

THUMB int checkTimeStop(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(status::StatusChange::StatusTimeStop) && actor->characterType_ == data_02093f94) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getExecMessage(status::StatusChange::StatusTimeStop), 0, 0, 0);
        return 1;
    }
    return 0;
}

THUMB int unkfunc_dqv_0203ae40(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    if (actor->haveStatusInfo_.unkfunc_dqv_02010154()) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getExecMessage(status::StatusChange::StatusUnk23), 0, 0, 0);
        actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(1);
        return 1;
    }
    return 0;
}

THUMB int checkMahoton(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (status::UseAction::isMahoton(param->actionIndex_)) {
        status::StatusChange* statusChange = &param->actorCharacterStatus_->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusMahoton)) {
            param->result_ = 0;
            status::BaseActionMessage::setExecMessage(param->actionIndex_, &param->message_[0]);
            status::BaseActionMessage::setResultMessage(&param->message_[0], statusChange->getResultMessage1(status::StatusChange::StatusMahoton), 0);
            param->actorCharacterStatus_->haveStatusInfo_.setMahotoneFailure(1);
            useMp(param);
            actor->haveStatusInfo_.unkfunc_dqv_0201007c(1);
            if (param->actionIndex_ != 0) {
                status::BaseActionMessage::setExecMessage(&param->message_[0], 0xC3931, 0, 0, 0);
            }
            return 1;
        }
    }
    return 0;
}

THUMB int checkFizzleZone(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (status::UseAction::isMahoton(param->actionIndex_)) {
        status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusFizzleZone)) {
            param->result_ = 0;
            status::BaseActionMessage::setExecMessage(param->actionIndex_, &param->message_[0]);
            status::BaseActionMessage::setResultMessage(&param->message_[0], statusChange->getResultMessage1(status::StatusChange::StatusFizzleZone), 0);
            param->actorCharacterStatus_->haveStatusInfo_.setMahotoneFailure(1);
            useMp(param);
            actor->haveStatusInfo_.unkfunc_dqv_0201007c(1);
            return 1;
        }
    }
    return 0;
}

THUMB int checkActorCurses(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(status::StatusChange::StatusCurse1) && param->actionIndex_ != 0x1E0 && dssrand::rand(4) == 0) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], statusChange->getResultMessage1(status::StatusChange::StatusCurse1), 0, 0, 0);
        param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200ff5c(1);
        return 1;
    }
    if (statusChange->isEnable(status::StatusChange::StatusCurse3) && status::UseAction::isMahoton(param->actionIndex_)
        && dssrand::rand(4) == 0) {
        param->result_ = 0;
        int message = statusChange->getResultMessage1(status::StatusChange::StatusCurse3);
        status::BaseActionMessage::setExecMessage(&param->message_[0], 0xC3931, 0, 0, 0);
        status::BaseActionMessage::setResultMessage(&param->message_[0], message, 0);
        useMp(param);
        actor->haveStatusInfo_.unkfunc_dqv_0201007c(1);
        return 1;
    }
    if (statusChange->isEnable(status::StatusChange::StatusCurse2) && status::g_Party.getCarriageOutAliveCount()
        && dssrand::rand(2) == 0 && param->actionIndex_ == 0x47) {
        statusChange->getResultMessage1(status::StatusChange::StatusCurse2);
        param->message_[0].execMessage_[0] = 0xC3913;
        param->unk_dqv_a0 = param->actionIndex_;
        param->unk_dqv_9c = 0x1F3;
        actor->haveStatusInfo_.unkfunc_dqv_0200fe9c(1);
        return 1;
    }
    return 0;
}

THUMB int checkMinadein(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (action == 0x12 && !status::PartyStatus::isExecMinadein()) {
        param->result_ = 0;
        status::BaseActionMessage::setExecMessage(&param->message_[0], 0xC3945, 0, 0, 0);
        actor->haveStatusInfo_.unkfunc_dqv_0201007c(1);
        return 0;
    }
    return 1;
}

THUMB int checkActorInCarriage(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (actor == 0) {
        return 0;
    }
    if (status::HaveAction::isTownMode()) {
        return 0;
    }
    if (actor->characterType_ == PLAYER
        && status::PartyStatus::isInsideCarriageForPlayerIndex(actor->haveStatusInfo_.haveStatus_.playerIndex_)) {
        actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(1);
        return 1;
    }
    return 0;
}

THUMB int checkUseMp(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (isUseMp(param)) {
        return 1;
    }
    param->result_ = 0;
    actor->haveStatusInfo_.unkfunc_dqv_0201007c(1);
    if (param->actorCharacterStatus_) {
        param->actorCharacterStatus_->haveStatusInfo_.setMpFailure(1);
    }
    status::BaseActionMessage::setMessageNotEnoughMp(param->actionIndex_, &param->message_[0]);
    return 0;
}

THUMB int isUseMp(status::UseActionParam* param)
{
    int mp = status::UseAction::getUseMp(param->actionIndex_);
    if (mp == 0xFF && param->actorCharacterStatus_->haveStatusInfo_.getMp() != 0) {
        return 1;
    }
    if (param->actorCharacterStatus_->haveStatusInfo_.getMp() >= mp) {
        return 1;
    }
    return 0;
}

THUMB void applyActorEffectModifiers(status::UseActionParam* param)
{
    if (param->actorCharacterStatus_) {
        applyTame(param);
        checkActorManusa(param);
        checkActorBaikiruto(param);
    }
}

THUMB void applyTargetEffectModifiers(status::UseActionParam* param)
{
    if (param->actorCharacterStatus_) {
        applyMissAttack(param);
        checkActorDouble(param);
        applySlayerWeapons(param);
        unkfunc_dqv_0203b664(param);
    }
}

THUMB void applyTame(status::UseActionParam* param)
{
    int tame = 0;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (param->actionIndex_ == 0x9F && !actor->haveStatusInfo_.unkfunc_dqv_0200fdc8()) {
        tame = 1;
    }
    if (param->actionIndex_ == 0xA0 && !actor->haveStatusInfo_.unkfunc_dqv_0200fe08()) {
        tame = 1;
    }
    if (status::UseAction::func_02021f0c(param->actionIndex_) || tame) {
        status::StatusChange* statusChange = &param->actorCharacterStatus_->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusTame)) {
            statusChange->release(status::StatusChange::StatusTame);
            if (!param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
                int ratio = dssrand::rand(6) + 20;
                param->unk_dqv_bc = ratio * param->unk_dqv_bc / 10;
                param->unkfunc_dqv_020228ec(ratio * param->unk_dqv_c0 / 10);
                param->unkfunc_dqv_02022904(ratio * param->unk_dqv_c4 / 10);
            }
        }
    }
}

THUMB void checkActorBaikiruto(status::UseActionParam* param)
{
    if (status::UseAction::func_02021f30(param->actionIndex_)
        && param->actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusBaikiruto)
        && !param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200fd88() && param->currentTargetIndex_ == 0) {
        param->unk_dqv_bc = param->unk_dqv_bc * 18 / 10;
        param->unkfunc_dqv_020228ec(param->unk_dqv_c0 * 18 / 10);
        param->unkfunc_dqv_02022904(param->unk_dqv_c4 * 18 / 10);
    }
}

THUMB void checkActorManusa(status::UseActionParam* param)
{
    status::CharacterStatus* target = param->getCurrentTarget();
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (actor == 0 || target == 0) {
        return;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fd88() || actor->haveStatusInfo_.unkfunc_dqv_0200fdc8()
        || actor->haveStatusInfo_.unkfunc_dqv_0200fe08()) {
        return;
    }
    if (!status::UseAction::func_02021ec4(param->actionIndex_)) {
        return;
    }
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    if (!statusChange->isEnable(status::StatusChange::StatusManusa)) {
        return;
    }
    if (statusChange->getActionIndex(status::StatusChange::StatusManusa) == 0x1F && dssrand::rand(8) <= 4) {
        param->setEffectValue(0, 0, 0);
    }
    if (statusChange->getActionIndex(status::StatusChange::StatusManusa) == 0x20 && dssrand::rand(8) <= 4) {
        param->setEffectValue(0, 0, 0);
    }
    if (statusChange->getActionIndex(status::StatusChange::StatusManusa) == 0xCD && dssrand::rand(8) <= 2) {
        param->setEffectValue(0, 0, 0);
    }
    if (statusChange->getActionIndex(status::StatusChange::StatusManusa) == 0x64 && dssrand::rand(8) <= 2) {
        param->setEffectValue(0, 0, 0);
    }
}

THUMB void applyMissAttack(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    int action = param->actionIndex_;
    if (actor == 0) {
        return;
    }
    status::UseAction::func_02022028(action);
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fe48()) {
        actor->haveStatusInfo_.unkfunc_dqv_0200fe1c(0);
        param->setEffectValue(0, 0, 0);
    }
    if (actor->haveStatusInfo_.isConfuseMissAttack()) {
        actor->haveStatusInfo_.setConfuseMissAttack(0);
        param->setEffectValue(0, 0, 0);
    }
}

THUMB void checkActorDouble(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0 || target == 0) {
        return;
    }
    if (!status::UseAction::func_0202204c(action) || !status::unkfunc_dqv_02021348(actor)) {
        return;
    }
    int value = param->unk_dqv_bc;
    switch (param->currentTargetIndex_) {
    case 0:
        break;
    case 1:
        if (value == 1) {
            value = 1;
        } else {
            value = value * 80 / 100;
        }
        break;
    case 2:
        if (value == 1) {
            value = 1;
        } else {
            value = value * 70 / 100;
        }
        break;
    case 3:
        if (value == 1) {
            value = 1;
        } else {
            value = value * 50 / 100;
        }
        break;
    case 4:
        value = value * 30 / 100;
        if (value == 0) {
            value = dssrand::rand(2);
        }
        break;
    default:
        value = value * 20 / 100;
        if (value == 0) {
            value = dssrand::rand(2);
        }
        break;
    }
    param->unkfunc_dqv_020228ec(value);
    param->unkfunc_dqv_02022904(value);
}

THUMB void applySlayerWeapons(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == 0 || !status::UseAction::func_0202206c(action)) {
        return;
    }
    status::HaveEquipment* equipment = &actor->haveStatusInfo_.haveEquipment_;
    if (equipment->isEquipItem(0x14) && target->haveBattleStatus_.zombi_ && !actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        param->unkfunc_dqv_020228ec(param->unk_dqv_c0 * 3 / 2);
        param->unkfunc_dqv_02022904(param->unk_dqv_c4 * 3 / 2);
    }
    if (equipment->isEquipItem(0x16) && target->haveBattleStatus_.dragon_ && !actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        param->unkfunc_dqv_020228ec(param->unk_dqv_c0 * 3 / 2);
        param->unkfunc_dqv_02022904(param->unk_dqv_c4 * 3 / 2);
    }
}

THUMB void unkfunc_dqv_0203b664(status::UseActionParam* param)
{
}

THUMB void unkfunc_dqv_0203b668(status::UseActionParam* param)
{
    applyDrainWeapon(param);
}

THUMB void applyDrainWeapon(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == 0 || !status::UseAction::func_020220d8(action)) {
        return;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x19)) {
        int heal = target->haveStatusInfo_.effectValue_ / 4;
        if (heal != 0) {
            actor->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, heal);
            target->haveStatusInfo_.setAddEffectRecovery(1);
            status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3CD2, 0);
        }
    }
}

THUMB void useMp(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    if (param->actorCharacterStatus_ == 0) {
        return;
    }
    int mp = status::UseAction::getUseMp(action);
    if (param->actorCharacterStatus_->haveStatusInfo_.haveEquipment_.isEquipItem(0x24) && status::BaseActionStatus::unkfunc_dqv_020212a4(action)) {
        mp = 3;
    }
    if (mp == 0xFF) {
        param->actorCharacterStatus_->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ExecuteAction, -0x400);
        param->actorCharacterStatus_->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ResultAction, 0);
        param->actorCharacterStatus_->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::SpecialAction, 0);
        return;
    }
    if (action == 0x12) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Party.isInsideCarriage(i) == 0) {
                status::g_Party.getPlayerStatus(i)->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ExecuteAction, -mp);
                status::g_Party.getPlayerStatus(i)->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ResultAction, 0);
                status::g_Party.getPlayerStatus(i)->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::SpecialAction, 0);
            }
        }
        return;
    }
    if (mp != 0) {
        param->actorCharacterStatus_->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ExecuteAction, -mp);
        param->actorCharacterStatus_->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ResultAction, 0);
        param->actorCharacterStatus_->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::SpecialAction, 0);
    }
}

THUMB int checkSelfTargetAlive(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0) {
        return 1;
    }
    if (target == 0) {
        return 1;
    }
    if (actor != target) {
        return 1;
    }
    if (action == 0x1EB) {
        return 1;
    }
    if (!actor->haveStatusInfo_.isDeath()) {
        return 1;
    }
    return 0;
}

THUMB void status::loadActionMessageData(int actionIndex)
{
    data_020de710.action_ = ActionData::get(actionIndex);
}
