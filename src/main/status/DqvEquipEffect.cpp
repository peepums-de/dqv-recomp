// Dragon Quest V: what equipment and items do in battle (main 0x0203F3F4-0x0203F83E,
// Thumb; DQV's own): a weapon that kills at once, a shield that takes the
// spell's MP, an armour that hits back at a spell, a weapon whose user takes
// damage, and an item that saves its holder from an action once and is used
// up. DQIV had these in BaseAction (checkItemForceE, checkItemOther).
#pragma thumb on
#include "main/status/DqvEquipEffect.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/BaseActionMessage.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"

// DQV: a weapon that kills at once (item 0x33, or 0x40 when its check passes);
// 0: the target died
THUMB int unkfunc_dqv_0203f3f4(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == NULL) {
        return 1;
    }
    if (status::UseAction::func_02022090(action)) {
        if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x33)) {
            if (actor->haveStatusInfo_.unkfunc_dqv_02010008()) {
                target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -1023);
                target->haveStatusInfo_.setUseActionEffectValue(0);
                target->setDeathAnimation();
                target->haveStatusInfo_.setImmidiateDeath(true);
                status::BaseActionMessage::setExecMessage(action, &param->message_[0]);
                status::BaseActionMessage::setResultMessage(&param->message_[0], 0xC3B61, 0);
                int count = g_monster.getCount();
                for (int i = 0; i < count; i++) {
                    if (g_monster.getMonsterStatus(i) == target) {
                        g_monster.unkfunc_dqv_0212a5c8(i);
                        break;
                    }
                }
                return 0;
            } else {
                param->unkfunc_dqv_020228ec(1);
                param->unkfunc_dqv_02022904(1);
            }
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x40) && actor->haveStatusInfo_.unkfunc_dqv_02010008()) {
            actor->haveStatusInfo_.setWeaponAddDamage(true);
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -1023);
            target->haveStatusInfo_.setUseActionEffectValue(0);
            target->setDeathAnimation();
            target->haveStatusInfo_.setImmidiateDeath(true);
            status::BaseActionMessage::setExecMessage(action, &param->message_[0]);
            status::BaseActionMessage::setResultMessage(&param->message_[0], 0xC3B61, 0);
            int count = g_monster.getCount();
            for (int i = 0; i < count; i++) {
                if (g_monster.getMonsterStatus(i) == target) {
                    g_monster.unkfunc_dqv_0212a5c8(i);
                    break;
                }
            }
            return 0;
        }
    }
    return 1;
}

// DQV: a target's messages in the param. It stays a call at each use: with the
// pointer in a local mwcc forms the base before the index's multiply, DQV
// multiplies first (it belongs in UseActionParam as a member)
static inline status::UseActionMessage* getMessage(status::UseActionParam* param, int index) { return &param->message_[index]; }

// DQV: what the target's and the actor's equipment do after an action
THUMB void unkfunc_dqv_0203f558(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor == NULL || target == NULL || status::HaveAction::isTownMode()) {
        return;
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x5C) && ActionData::get(action)->isMahokiteTarget() &&
        param->unk_dqv_c0 != 0 && dssrand::rand(6) == 0 && actor != target) {
        int mp = status::UseAction::getUseMp(action);
        if (mp != 0) {
            target->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ResultAction, mp);
            target->haveStatusInfo_.setAddMahotoraExecute(true);
            target->haveStatusInfo_.unk_dqv_90 = mp;
            status::BaseActionMessage::setAddMessage(getMessage(param, param->currentTargetIndex_), 0, 0xC3B5F);
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x66) && param->unk_dqv_c0 != 0 && dssrand::rand(2) == 0 &&
        status::UseAction::func_02021e80(action) && status::UseAction::getDamageType(action) == status::UseAction::DamageTypeDamage &&
        !actor->haveStatusInfo_.isDeath()) {
        actor->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -param->unk_dqv_c0 / 4);
        target->haveStatusInfo_.setAddEffectDamage(true);
        target->setAddDamageAnimation();
        if (param->unk_dqv_c0 / 4 != 0) {
            actor->haveStatusInfo_.setCounterDamage(true);
            actor->haveStatusInfo_.unk_dqv_90 = param->unk_dqv_c0 / 4;
            int index = param->currentTargetIndex_;
            if (!actor->haveStatusInfo_.isDeath()) {
                int old = getMessage(param, index)->addMessage_[0];
                if (old != 0) {
                    getMessage(param, index)->addMessage_[0] = 0xC3CE5;
                    getMessage(param, index)->addMessage_[1] = old;
                } else {
                    getMessage(param, index)->addMessage_[0] = 0xC3CE5;
                }
            } else {
                int old = getMessage(param, index)->addMessage_[0];
                if (old != 0) {
                    getMessage(param, index)->addMessage_[0] = 0xC3CF9;
                    getMessage(param, index)->addMessage_[1] = old;
                } else {
                    getMessage(param, index)->addMessage_[0] = 0xC3CF9;
                }
            }
        }
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x18) && status::UseAction::func_0202206c(action) &&
        param->unk_dqv_c4 != 0 && status::UseAction::getDamageType(action) == status::UseAction::DamageTypeDamage) {
        int damage = param->unk_dqv_c4 / 4;
        actor->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -damage);
        target->haveStatusInfo_.setAddEffectDamage(true);
        target->setAddDamageAnimation();
        if (damage != 0) {
            actor->haveStatusInfo_.setDamageMyself(true);
            actor->haveStatusInfo_.unk_dqv_90 = damage;
            int index = param->currentTargetIndex_;
            status::BaseActionMessage::setAddMessage(getMessage(param, index), 0xC3CE5, 0);
            if (actor->haveStatusInfo_.isDeath()) {
                if (data_020d4718.unk_04 == 1) {
                    status::BaseActionMessage::setAddMessage(getMessage(param, index), 0xC3CF7, 0);
                } else {
                    status::BaseActionMessage::setAddMessage(getMessage(param, index), 0xC3CF9, 0);
                }
            }
        }
    }
}

// DQV: item 0xBB saves its holder from an action (not 0x1E0) and is used up
THUMB int unkfunc_dqv_0203f7d4(int action, status::CharacterStatus* actor, status::CharacterStatus* target)
{
    if (actor == target) {
        return 0;
    }
    if (action == 0x1E0) {
        return 0;
    }
    if (target->haveStatusInfo_.haveItem_.isItem(0xBB)) {
        target->haveStatusInfo_.unkfunc_dqv_0200fedc(true);
        int count = target->haveStatusInfo_.haveItem_.getCount();
        for (int i = 0; i < count; i++) {
            if (target->haveStatusInfo_.haveItem_.getItem(i) == 0xBB) {
                target->haveStatusInfo_.execThrow(i);
                break;
            }
        }
        return 1;
    }
    return 0;
}
