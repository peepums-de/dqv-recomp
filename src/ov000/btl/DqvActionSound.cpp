// Dragon Quest V: not in DQIV. An action's sound effects, from its ActionData
// record (DQIV's BattleActorAnimation::setPlayerSE, setCommonSE and the
// critical hit sounds of SpecialMessageTask had them in code).
#include "ov003/btl/ExecMessageTask.hpp"
#include "main/data/LevelData.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/UseAction.hpp"

// the action's own sound effect (0: none, 1 and 2: a magic or an attack sound)
THUMB void btl::playActionSe(status::UseActionParam* param)
{
    if (param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200f524()) {
        int index = param->actorCharacterStatus_->haveBattleStatus_.index_;
        if (index == 0x6b || index == 0x9f) {
            return;
        }
    }

    switch (ActionData::get(param->actionIndex_)->unk_2e) {
    case 0:
        break;
    case 2:
        if (param->actorCharacterStatus_->characterType_ == MONSTER) {
            SoundManager::playSe(0x191, 0);
            break;
        }
        SoundManager::playSe(0x190, 0);
        break;
    case 1:
        SoundManager::playSe(0x132, 0);
        break;
    default:
        if (param->actorCharacterStatus_->characterType_ == MONSTER) {
            int actionIndex = param->actionIndex_;
            if (actionIndex == 0x5e) {
                break;
            }
            if (actionIndex == 0x5f) {
                break;
            }
            if (ActionData::get(actionIndex)->unk_20 == 0) {
                SoundManager::playSe(ActionData::get(param->actionIndex_)->unk_2e, 0);
            }
        }
        else if (ActionData::get(param->actionIndex_)->unk_1e == 0) {
            SoundManager::playSe(ActionData::get(param->actionIndex_)->unk_2e, 0);
        }
        break;
    }
}

// a target's sound effect
THUMB void btl::playTargetSe(status::UseActionParam* param, int currentTarget)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->targetCharacterStatus_[currentTarget];

    if (actor->haveStatusInfo_.unkfunc_dqv_0200fec8() && actor->characterType_ != target->characterType_) {
        return;
    }
    if (param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200f524()) {
        int index = param->actorCharacterStatus_->haveBattleStatus_.index_;
        if (index == 0x6b || index == 0x9f) {
            return;
        }
    }

    if (status::UseAction::getDamageType(param->actionIndex_) == status::UseAction::DamageTypeDamage) {
        if (target->haveStatusInfo_.isImmidiateDeath()) {
            SoundManager::playSe(0x192, 0);
            return;
        }

        int hit = 0;
        if ((param->actionIndex_ == 0x18 || param->actionIndex_ == 0x1ec) && target->haveStatusInfo_.effectValue_ == 0 &&
            param->targetResult_[currentTarget] != 0) {
            hit = 1;
        }
        if (target->haveStatusInfo_.effectValue_ > 0 || hit) {
            if (target->characterType_ == PLAYER) {
                SoundManager::playSe(0x193, 0);
                return;
            }
            SoundManager::playSe(0x192, 0);
            return;
        }

        if ((char)(ActionData::get(param->actionIndex_)->unk_38 & 1) != 0) {
            if (actor->characterType_ == MONSTER) {
                if (param->targetResult_[currentTarget] == 0) {
                    SoundManager::playSe(0x194, 0);
                    return;
                }
            }
            else if (param->targetResult_[currentTarget] == 0) {
                SoundManager::playSe(0x195, 0);
                return;
            }
        }
    }
    else {
        int actionIndex = param->actionIndex_;
        if (actionIndex == 0x1cb) {
            return;
        }
        switch (actionIndex) {
        case 0x3d:
        case 0x3e:
        case 0x40:
        case 0xe2:
        case 0xe8:
        case 0xf1:
        case 0xf2:
        case 0xf3:
        case 0xf5:
        case 0xfc:
        case 0xfd:
        case 0xff:
        case 0x100:
            if (param->targetResult_[currentTarget] == 0) {
                return;
            }
            break;
        case 0x1d6:
            if (target->characterType_ == PLAYER && param->targetCharacterStatus_[currentTarget]->haveStatusInfo_.isMegazaruRebirth()) {
                SoundManager::playSe(0x229, 0);
                return;
            }
            return;
        case 0x1d4:
            if (actor->characterType_ == MONSTER) {
                return;
            }
            if (actor->characterType_ == PLAYER) {
                if (param->targetCharacterStatus_[currentTarget]->haveStatusInfo_.isMegazaruRebirth()) {
                    SoundManager::playSe(0x229, 0);
                    return;
                }
                SoundManager::playSe(0x1f5, 0);
                return;
            }
            return;
        case 0x3f:
            if (actor->characterType_ == PLAYER) {
                if (param->targetCharacterStatus_[currentTarget]->haveStatusInfo_.isMegazaruRebirth()) {
                    SoundManager::playSe(0x229, 0);
                }
                else {
                    SoundManager::playSe(0x1f5, 0);
                }
            }
        case 0x2d:
            if (currentTarget != 0) {
                return;
            }
            break;
        }

        if (target->haveStatusInfo_.isTargetJouk()) {
            if (actor->characterType_ == MONSTER) {
                SoundManager::playSe(0x194, 0);
                return;
            }
            SoundManager::playSe(0x195, 0);
            return;
        }

        if (ActionData::get(param->actionIndex_)->canceltype == 0x17 && param->targetResult_[currentTarget] == 0) {
            return;
        }
        if (actor->characterType_ == PLAYER) {
            if (ActionData::get(param->actionIndex_)->unk_1e == 0) {
                int se = ActionData::get(param->actionIndex_)->unk_2c;
                if (se != 0) {
                    SoundManager::playSe(se, 0);
                }
            }
        }
        else {
            if (param->actionIndex_ == 0x68) {
                return;
            }
            if (ActionData::get(param->actionIndex_)->unk_20 == 0) {
                int se = ActionData::get(param->actionIndex_)->unk_2c;
                if (se != 0) {
                    SoundManager::playSe(se, 0);
                }
            }
        }
        if (param->actionIndex_ == 0x1b9 && target->characterType_ == MONSTER) {
            SoundManager::playSe(0x198, 0);
        }
    }
}

// a critical hit's sound effect (kaishin, or a monster's tsukon)
THUMB void btl::playCriticalSe(status::UseActionParam* param)
{
    if (param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_0200f524()) {
        int index = param->actorCharacterStatus_->haveBattleStatus_.index_;
        if (index == 0x6b || index == 0x9f) {
            return;
        }
    }

    if (param->actorCharacterStatus_->damageSound_ == status::CharacterStatus::KaishinSe) {
        SoundManager::playSe(0x197, 0);
        return;
    }
    if (param->actorCharacterStatus_->damageSound_ == status::CharacterStatus::TsukonSe) {
        if (param->actorCharacterStatus_->characterType_ == PLAYER) {
            SoundManager::playSe(0x197, 0);
            return;
        }
        SoundManager::playSe(0x196, 0);
    }
}
