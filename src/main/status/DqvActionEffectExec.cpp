// Dragon Quest V: an action's effect on its current target, by the action's
// damage type (DQIV's BaseAction::execActionEffect), and the extra effects of
// some actions and weapons (DQIV's execAddDamage, execAddDamageItemForceE),
// as free functions of the UseActionParam (main 0x02043B38-0x02044330).
#include "main/status/DqvActionCheck.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/BaseActionMessage.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/StatusChange.hpp"
#include "main/dss/Random.hpp"

// DQV: status::data_020de710.unk_04 (DqvActionCheck.cpp); this file reaches it
// through a pool word of its own (config/eur/aliases.txt)
extern int data_020de714;

THUMB int unkfunc_dqv_02043b38(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (param->unk_dqv_b8 == 0) {
        if (target) {
            target->haveStatusInfo_.setUseActionEffectValue(0);
        }
        return 0;
    }
    int result = 1;
    status::BaseActionStatus::actionIndex_ = action;
    status::BaseActionStatus::setEffectValue(param->unk_dqv_bc, param->unk_dqv_c0, param->unk_dqv_c4);
    if (target) {
        target->haveStatusInfo_.setUseActionEffectValue(0);
    }
    data_020de714 = 0;
    switch (ActionData::get(action)->canceltype) {
    case 0:
        result = status::BaseActionStatus::actionTypeNone(actor, target);
        break;
    case 1:
        result = status::BaseActionStatus::actionTypeDamage(actor, target);
        data_020de714 = 1;
        if (target->haveStatusInfo_.isDeath() && actor == target) {
            target->haveStatusInfo_.setDamageMyself(true);
        }
        if (action == 0x18) {
            data_020de714 = 0;
        }
        if (action == 0x1EC) {
            data_020de714 = 0;
        }
        break;
    case 2:
        result = status::BaseActionStatus::actionTypeRecovery(target);
        break;
    case 3:
        status::BaseActionStatus::actionTypeInstantDeath(target);
        break;
    case 4:
        result = status::BaseActionStatus::actionTypeRebirth(target);
        break;
    case 5:
        result = status::BaseActionStatus::actionTypeAddMP(target);
        break;
    case 6:
        result = status::BaseActionStatus::actionTypeSubMP(actor, target);
        break;
    case 7:
        result = status::BaseActionStatus::actionTypeStatusClear(target);
        break;
    case 8:
        if (param->currentTargetIndex_ == 0) {
            result = status::BaseActionStatus::actionTypeCallFriend(actor);
        }
        break;
    case 9:
        status::BaseActionStatus::unkfunc_dqv_0201fa1c(target);
        break;
    case 10:
        status::BaseActionStatus::unkfunc_dqv_0201fab0();
        break;
    case 11:
        result = status::BaseActionStatus::unkfunc_dqv_0201fb04(target);
        break;
    case 12:
        result = status::BaseActionStatus::actionTypeAddStrength(target);
        break;
    case 13:
        result = status::BaseActionStatus::actionTypeAddAgility(target);
        break;
    case 14:
        result = status::BaseActionStatus::actionTypeAddProtection(target);
        break;
    case 15:
        result = status::BaseActionStatus::actionTypeAddWisdom(target);
        break;
    case 16:
        result = status::BaseActionStatus::actionTypeAddHpMax(target);
        break;
    case 17:
        result = status::BaseActionStatus::actionTypeAddMpMax(target);
        break;
    case 18:
        status::BaseActionStatus::actionTypeAstoron(target);
        break;
    case 19:
        status::BaseActionStatus::actionTypeSpazz(target);
        break;
    case 20:
        result = status::BaseActionStatus::actionTypeSleep(target);
        break;
    case 21:
        status::BaseActionStatus::actionTypeManusa(target);
        break;
    case 22:
        result = status::BaseActionStatus::actionTypeBaikiruto(target);
        break;
    case 23:
        result = status::BaseActionStatus::actionTypeDefenceChange(target);
        break;
    case 24:
        status::BaseActionStatus::unkfunc_dqv_020201e8(target);
        break;
    case 25:
        status::BaseActionStatus::actionTypeMahosute(target);
        break;
    case 26:
        status::BaseActionStatus::actionTypeMahokanta(target);
        break;
    case 27:
        result = status::BaseActionStatus::actionTypeMosyas(actor, target);
        break;
    case 28:
        status::BaseActionStatus::unkfunc_dqv_020202ec(target);
        break;
    case 29:
        status::BaseActionStatus::actionTypeMahoton(target);
        break;
    case 30:
        status::BaseActionStatus::actionTypeDragoram(target);
        break;
    case 31:
        status::BaseActionStatus::actionTypeConfusion(target);
        break;
    case 32:
        status::BaseActionStatus::unkfunc_dqv_02020444(target);
        break;
    case 33:
        status::BaseActionStatus::actionTypePoison(target);
        break;
    case 34:
        status::BaseActionStatus::actionTypePoison(target);
        break;
    case 35:
        status::BaseActionStatus::unkfunc_dqv_0202053c(target);
        break;
    case 36:
        result = status::BaseActionStatus::actionTypeCurse1(target);
        break;
    case 37:
        result = status::BaseActionStatus::actionTypeCurse2(target);
        break;
    case 38:
        result = status::BaseActionStatus::actionTypeCurse3(target);
        break;
    case 45:
        result = status::BaseActionStatus::unkfunc_dqv_02020640(target);
        break;
    case 46:
        result = status::BaseActionStatus::unkfunc_dqv_02020684(target);
        break;
    case 39:
        status::BaseActionStatus::unkfunc_dqv_020206c8(target);
        break;
    case 40:
        status::BaseActionStatus::unkfunc_dqv_020206f8(target);
        break;
    case 41:
        status::BaseActionStatus::actionTypeFizzleZone(target);
        break;
    case 42:
        status::BaseActionStatus::unkfunc_dqv_02020748(actor);
        break;
    case 43:
        result = status::BaseActionStatus::unkfunc_dqv_02020790(target);
        break;
    case 44:
        result = status::BaseActionStatus::unkfunc_dqv_020207c4(target);
        break;
    case 47:
        result = status::BaseActionStatus::unkfunc_dqv_02020800(target);
        break;
    case 48:
        result = status::BaseActionStatus::unkfunc_dqv_02020850(actor);
        break;
    case 49:
        result = status::BaseActionStatus::unkfunc_dqv_020208dc();
        break;
    case 50:
        result = status::BaseActionStatus::unkfunc_dqv_020208e0();
        break;
    default:
        result = status::BaseActionStatus::actionTypeNone(actor, target);
        break;
    }
    if (action >= 0xB5 && action <= 0xC1 && result) {
        int count = status::getCallMonsterCount();
        param->targetCount_ = count;
        for (int i = 0; i < count; i++) {
            status::UseActionMessage* message = param->message_;
            param->targetCharacterStatus_[i] = status::getCallMonsterStatus(i);
            message[i].resultMessage_[0] = message[0].resultMessage_[0];
        }
    }
    return result;
}

// DQV: the extra effects of actions 0x53-0x55 (DQIV's BaseAction::execAddDamage)
THUMB void execActionAddDamage(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    int index = param->currentTargetIndex_;
    status::CharacterStatus* target = param->targetCharacterStatus_[index];
    if (actor == 0) {
        return;
    }
    if (target == 0) {
        return;
    }
    if (action == 0x53) {
        if (target->haveStatusInfo_.effectValue_ == 0) {
            return;
        }
        if (target->haveStatusInfo_.isDeath()) {
            return;
        }
        if (target->haveStatusInfo_.actionDefence_.execAction(0x1E6)) {
            status::unkfunc_dqv_02021b14(target);
            if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
                target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusSleep, 1);
                target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
                target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
                actor->haveStatusInfo_.setAddEffectSleep(true);
                target->haveStatusInfo_.unkfunc_dqv_0200fe5c(true);
                status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3B0B, 0);
            } else {
                target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusSleep, 1);
                target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
                target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
                actor->haveStatusInfo_.setAddEffectSleep(true);
                target->haveStatusInfo_.unkfunc_dqv_0200fe5c(true);
                status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3B0D, 0);
            }
        }
    }
    if (action == 0x54) {
        if (target->haveStatusInfo_.effectValue_ == 0) {
            return;
        }
        if (target->haveStatusInfo_.isDeath()) {
            return;
        }
        if (target->haveStatusInfo_.actionDefence_.execAction(0x1E7)) {
            if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison)) {
                target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusPoison, 0);
                target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
                actor->haveStatusInfo_.setAddEffectPoison(true);
                status::UseActionMessage* message = &param->message_[index];
                if (message->addMessage_[0]) {
                    message->addMessage_[1] = 0xC3B15;
                } else {
                    status::BaseActionMessage::setAddMessage(param->message_, 0xC3B15, 0);
                }
            } else {
                target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusPoison, 0);
                target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
                actor->haveStatusInfo_.setAddEffectPoison(true);
                status::UseActionMessage* message = &param->message_[index];
                if (message->addMessage_[0]) {
                    message->addMessage_[1] = 0xC3B13;
                } else {
                    status::BaseActionMessage::setAddMessage(param->message_, 0xC3B13, 0);
                }
            }
        }
    }
    if (action == 0x55) {
        if (target->haveStatusInfo_.effectValue_ == 0) {
            return;
        }
        if (target->haveStatusInfo_.isDeath()) {
            return;
        }
        if (target->haveStatusInfo_.actionDefence_.execAction(0x1E8)) {
            status::unkfunc_dqv_02021b14(target);
            if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                actor->haveStatusInfo_.setAddEffectSpazz(true);
                status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3B17, 0);
            } else {
                target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusSpazz, 1);
                target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
                actor->haveStatusInfo_.setAddEffectSpazz(true);
                status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3C3C, 0);
            }
        }
    }
}

// DQV: the extra effects of the actor's weapons (DQIV's BaseAction::execAddDamageItemForceE)
THUMB void execActionAddDamageItemForceE(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == 0) {
        return;
    }
    if (target == 0) {
        return;
    }
    if (!status::UseAction::func_02022090(action)) {
        return;
    }
    if (target->haveStatusInfo_.isDeath()) {
        return;
    }
    status::HaveEquipment* equip = &actor->haveStatusInfo_.haveEquipment_;
    if (equip->isEquipItem(0x10) && param->unk_dqv_c4 && dssrand::rand(4) == 0
        && target->haveStatusInfo_.actionDefence_.rariho_ != 3) {
        status::unkfunc_dqv_02021b14(target);
        if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
            target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusSleep, 1);
            actor->haveStatusInfo_.setAddEffectSleep(true);
            target->haveStatusInfo_.unkfunc_dqv_0200fe5c(true);
            status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3B0B, 0);
        } else {
            target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusSleep, 1);
            actor->haveStatusInfo_.setAddEffectSleep(true);
            target->haveStatusInfo_.unkfunc_dqv_0200fe5c(true);
            status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3B09, 0);
        }
    }
    if (equip->isEquipItem(0x12) && param->unk_dqv_c4 && dssrand::rand(4) == 0
        && target->haveStatusInfo_.actionDefence_.rukani_ != 3) {
        status::unkfunc_dqv_02021b14(target);
        if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusConfusion)) {
            target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusConfusion, 1);
            target->haveStatusInfo_.unkfunc_dqv_0200fe5c(true);
            status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3B1D, 0);
        } else {
            target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusConfusion, 1);
            target->haveStatusInfo_.unkfunc_dqv_0200fe5c(true);
            status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3B19, 0);
        }
    }
    if (equip->isEquipItem(0x32) && param->unk_dqv_c4 && dssrand::rand(6) == 0
        && target->haveStatusInfo_.actionDefence_.nifram_ != 3) {
        status::unkfunc_dqv_02021b14(target);
        target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusSpazz, 0);
        target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
        actor->haveStatusInfo_.setAddEffectSpazz(true);
        status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC3C3C, 0);
    }
    if (equip->isEquipItem(0x2F) && param->unk_dqv_c4 && dssrand::rand(4) == 0
        && target->haveStatusInfo_.actionDefence_.poison_ != 3) {
        target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusPoison2, 1);
        actor->haveStatusInfo_.setAddEffectPoison(true);
        status::BaseActionMessage::setAddMessage(&param->message_[0], 0xC39D5, 0);
    }
}

