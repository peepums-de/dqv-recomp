// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleActorEffect.cpp, changed to DQV's
// DQV: the effects come from ActionData (unk_1e a player's, unk_20 a monster's) and
// MonsterAnimData; an area action with an interval starts the player's effect at the
// result (resultEffect_, setResultEffect); no critical hit effect for a first
// hit; Megazaru starts its effect per target (setRebirthEffect).
#include "ov003/btl/BattleActorEffect.hpp"
#include "ov003/btl/BattleEffectManager.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "main/data/LevelData.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/BaseActionStatus.hpp"


int btl::BattleActorEffect::wait_;
int btl::BattleActorEffect::resultEffect_;

THUMB void btl::BattleActorEffect::setResultEffect(status::UseActionParam* useActionParam, int currentTarget)
{
    int actionIndex = useActionParam->actionIndex_;

    if (!checkCommonExecEffect(useActionParam) || !checkPlayerExecEffect(useActionParam)) {
        return;
    }

    if (useActionParam->targetCharacterStatus_[currentTarget]->characterType_ == MONSTER) {
        if (resultEffect_ == 0) {
            return;
        }
        resultEffect_ = 0;
    } else {
        int effectParam = btl::BattleEffectManager::getSingleton()->getEffectParamIndex(ActionData::get(useActionParam->actionIndex_)->unk_1e);
        if ((char)(ActionData::get(useActionParam->actionIndex_)->unk_3d & 7) != 4) {
            return;
        }
        if (EffectParamData::get(effectParam)->interval == 0) {
            return;
        }
        int se = ActionData::get(useActionParam->actionIndex_)->unk_2c;
        if (se == 0) {
            return;
        }
        SoundManager::playSe(se, 0);
        return;
    }

    int effectID = ActionData::get(actionIndex)->unk_1e;
    if (effectID == 0) {
        return;
    }

    int effectParam = btl::BattleEffectManager::getSingleton()->getEffectParamIndex(effectID);
    if (actionIndex == 0x1cb) {
        EffectParamRecord* record = EffectParamData::get(effectParam);
        record->byte_14 = record->byte_14 & ~0x78;
        record->byte_14 = record->byte_14 + 0x18;
    }

    int unitIndex = btl::BattleEffectManager::getSingleton()->setupEffect(effectID);
    if (unitIndex < 0) {
        return;
    }

    BattleAutoFeed::getMessageSpeed();
    btl::BattleEffectManager* mgr = btl::BattleEffectManager::getSingleton();
    mgr->unit_[unitIndex].setWaitTime(0);
    mgr = btl::BattleEffectManager::getSingleton();
    mgr->unit_[unitIndex].setTarget(*useActionParam);
}

THUMB void btl::BattleActorEffect::setExecEffect(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    wait_ = 0;

    if (checkCommonExecEffect(useActionParam) == 0) {
        return;
    }

    int effectParam = btl::BattleEffectManager::getSingleton()->getEffectParamIndex(ActionData::get(useActionParam->actionIndex_)->unk_1e);
    if ((char)(ActionData::get(useActionParam->actionIndex_)->unk_3d & 7) == 4 &&
        EffectParamData::get(effectParam)->interval != 0) {
        resultEffect_ = 1;
        return;
    }
    resultEffect_ = 0;

    if (useActionParam->actorCharacterStatus_->characterType_ == PLAYER) {
        wait_ = setPlayerEffect(useActionParam);
    } else if (useActionParam->actorCharacterStatus_->characterType_ == MONSTER) {
        if (status::UseAction::getActionType(useActionParam->actionIndex_) == status::UseAction::ActionTypeMagic ||
            useActionParam->actionIndex_ == 0x19d) {
            if (actor->haveStatusInfo_.unkfunc_dqv_020100a8()) {
                int w = wait_;
                btl::BattleEffectManager::getSingleton()->wait_ = w;
                return;
            }
        }

        wait_ = setEnemyEffect(useActionParam);

        if (!actor->haveStatusInfo_.unkfunc_dqv_0200f524()) {
            switch (useActionParam->actionIndex_) {
            case 0x3d:
            case 0x3e:
            case 0x3f:
            case 0xe2:
            case 0x100:
            case 0x1d4:
            case 0x1d6:
                break;
            default:
                wait_ += setResultEnemyEffect(useActionParam);
                break;
            }
        }
    }

    int w = wait_;
    btl::BattleEffectManager::getSingleton()->wait_ = w;
}

THUMB int btl::BattleActorEffect::checkCommonExecEffect(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (actor->haveStatusInfo_.isStatusChangeRelease()) {
        return 0;
    }

    if (ActionData::get(useActionParam->actionIndex_)->useMP != 0) {
        if (actor->haveStatusInfo_.isMpFailure()) {
            return 0;
        }
    }

    if (actor->haveStatusInfo_.isDeath()) {
        if (actor->haveStatusInfo_.isSelfImmolation() == 1) {
            return 1;
        }
        if (actor->haveStatusInfo_.isDamageMyself() == 1) {
            return 1;
        }
        if (actor->haveStatusInfo_.isMahokantaCounter() == 1) {
            return 1;
        }
        if (useActionParam->actionIndex_ == 0x1ec) {
            return 1;
        }
    }

    if (actor->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
        if (useActionParam->actionIndex_ == 0x1d0) {
            return 1;
        }
        if (actor->haveStatusInfo_.isMahokantaCounter() == 1) {
            return 1;
        }
    }

    if (!actor->haveStatusInfo_.unkfunc_dqv_0201056c()) {
        return 0;
    }
    return 1;
}

THUMB int btl::BattleActorEffect::setPlayerEffect(status::UseActionParam* useActionParam)
{
    int wait;
    int actionIndex = useActionParam->actionIndex_;

    if (!checkPlayerExecEffect(useActionParam)) {
        return 0;
    }

    int effectID = ActionData::get(actionIndex)->unk_1e;

    if (effectID == 300) {
        if (useActionParam->targetCharacterStatus_[0]->characterType_ == PLAYER) {
            return 0;
        }
    }
    if (useActionParam->actionIndex_ == 0x56) {
        if (useActionParam->targetCharacterStatus_[0]->characterType_ == PLAYER) {
            return 0;
        }
    }
    if (useActionParam->actionIndex_ == 0x198) {
        return 0;
    }

    if (effectID != 0) {
        if (effectID == 300) {
            effectID = btl::BattleEffectManager::getSingleton()->getWeaponEffectID((status::PlayerStatus*)useActionParam->actorCharacterStatus_);
        }

        int effectParam = btl::BattleEffectManager::getSingleton()->getEffectParamIndex(effectID);

        if (actionIndex == 0x1cb) {
            EffectParamRecord* record = EffectParamData::get(effectParam);
            record->byte_14 = record->byte_14 & ~0x78;
            record->byte_14 = record->byte_14 + 0x18;
        }

        int unitIndex = btl::BattleEffectManager::getSingleton()->setupEffect(effectID);
        if (unitIndex < 0) {
            return 0;
        }

        wait = BattleAutoFeed::getMessageSpeed();
        if (wait < 0) {
            wait = 16;
        }
        btl::BattleEffectManager* mgr = btl::BattleEffectManager::getSingleton();
        mgr->unit_[unitIndex].setWaitTime(wait);
        mgr = btl::BattleEffectManager::getSingleton();
        mgr->unit_[unitIndex].setTarget(*useActionParam);

        switch (useActionParam->actorCharacterStatus_->damageSound_) {
        case status::CharacterStatus::KaishinSe:
        case status::CharacterStatus::TsukonSe: {
            char scale = (EffectParamData::get(effectParam)->byte_14 & 0x78) >> 3;
            unsigned short frame = EffectParamData::get(effectParam)->frame;
            int kaishinParam = btl::BattleEffectManager::getSingleton()->getEffectParamIndex(0x16f);
            EffectParamRecord* record = EffectParamData::get(kaishinParam);
            record->byte_14 = record->byte_14 & ~0x78;
            record->byte_14 = record->byte_14 + (char)((scale << 3) & 0x78);
            EffectParamData::get(kaishinParam)->frame = frame;

            unitIndex = btl::BattleEffectManager::getSingleton()->setupEffect(0x16f);
            if (unitIndex >= 0) {
                mgr = btl::BattleEffectManager::getSingleton();
                mgr->unit_[unitIndex].setTarget(*useActionParam);
                mgr = btl::BattleEffectManager::getSingleton();
                mgr->unit_[unitIndex].setWaitTime(frame + wait);
            } else {
                return 0;
            }
            break;
        }
        }

        mgr = btl::BattleEffectManager::getSingleton();
        return wait + mgr->unit_[unitIndex].getHitFrame();
    }

    return 0;
}

THUMB int btl::BattleActorEffect::checkPlayerExecEffect(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (useActionParam->targetCharacterStatus_[0] == 0) {
        return 0;
    }

    if (useActionParam->actionIndex_ == 0) {
        return 0;
    }

    if (actor->haveStatusInfo_.unkfunc_dqv_0200ff88()) {
        return 0;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fec8()) {
        return 0;
    }

    if (status::UseAction::getActionType(useActionParam->actionIndex_) == status::UseAction::ActionTypeMagic ||
        useActionParam->actionIndex_ == 0x19d) {
        if (actor->haveStatusInfo_.unkfunc_dqv_020100a8()) {
            return 0;
        }
    }

    return 1;
}

THUMB int btl::BattleActorEffect::setEnemyEffect(status::UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    int ctrlId = useActionParam->actorCharacterStatus_->haveStatusInfo_.drawCtrlId_;
    int animIndex = useActionParam->actorCharacterStatus_->haveBattleStatus_.getActionAnimation();

    if (!checkEnemyExecEffect(useActionParam)) {
        return 0;
    }

    if (status::BaseActionStatus::unkfunc_dqv_020212b0(actionIndex)) {
        actionIndex = 71;
        animIndex = 0;
    }

    if ((unsigned int)(actionIndex - 0x9f) <= 1) {
        if (useActionParam->actorCharacterStatus_->damageSound_ != status::CharacterStatus::TsukonSe) {
            actionIndex = 71;
            animIndex = 0;
        }
    }

    int animDataIndex;
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        int monsterIndex = ((status::MonsterStatus*)useActionParam->actorCharacterStatus_)->unk_dqv_518;
        switch (actionIndex) {
        case 0x33:
        case 0x36:
        case 0x39:
            actionIndex -= 1;
            break;
        case 0x34:
        case 0x37:
        case 0x3a:
            actionIndex -= 2;
            break;
        }
        animDataIndex = btl::BattleMonster::getAnimData(monsterIndex, actionIndex);
    } else {
        int monsterNo = btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].monsterIndex_;
        animDataIndex = btl::BattleMonster::getAnimData(monsterNo, actionIndex, animIndex);
    }

    if (animDataIndex >= 0) {
        MonsterAnimRecord* animData = MonsterAnimData::get(animDataIndex);
        int effectID = animData->effect;

        if (effectID == 0) {
            return animData->startframe + animData->hitframe;
        }

        int effectParam = btl::BattleEffectManager::getSingleton()->getEffectParamIndex(effectID);
        unsigned short hitframe = animData->hitframe;
        EffectParamData::get(effectParam)->frame = hitframe;

        char animBits = animData->display & 0xf;
        EffectParamRecord* record = EffectParamData::get(effectParam);
        record->byte_14 = record->byte_14 & ~0x78;
        record->byte_14 = record->byte_14 + (char)((animBits << 3) & 0x78);
        int scale = animData->scale;
        EffectParamData::get(effectParam)->scale = scale;

        int unitIndex = btl::BattleEffectManager::getSingleton()->setupEffect(effectID);
        if (unitIndex < 0) {
            return animData->startframe;
        }

        int animfile = animData->animfile;
        status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
        btl::BattleEffectManager* mgr = btl::BattleEffectManager::getSingleton();
        mgr->unit_[unitIndex].setTarget(actor, animfile);

        int startframe = animData->startframe;
        mgr = btl::BattleEffectManager::getSingleton();
        mgr->unit_[unitIndex].setWaitTime(startframe);

        return animData->startframe + animData->hitframe;
    }

    return 0;
}

THUMB int btl::BattleActorEffect::checkEnemyExecEffect(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (actor->haveStatusInfo_.unkfunc_dqv_0200f524()) {
        return 0;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200ff88()) {
        return 0;
    }
    if (useActionParam->targetCharacterStatus_[0] == 0) {
        return 0;
    }
    if (useActionParam->actionIndex_ != 0) {
        return 1;
    } else {
        return 0;
    }
}

THUMB int btl::BattleActorEffect::setResultEnemyEffect(status::UseActionParam* useActionParam)
{
    if (!checkEnemyResultEffect(useActionParam)) {
        return 0;
    }

    int effectID = ActionData::get(useActionParam->actionIndex_)->unk_20;
    if (effectID != 0) {
        if (effectID == 0x73) {
            return 0;
        }

        btl::BattleEffectManager::getSingleton()->getEffectParamIndex(effectID);

        int unitIndex = btl::BattleEffectManager::getSingleton()->setupEffect(effectID);
        if (unitIndex < 0) {
            return 0;
        }

        btl::BattleEffectManager* mgr = btl::BattleEffectManager::getSingleton();
        mgr->unit_[unitIndex].setTarget(*useActionParam);

        int wait = wait_;
        mgr = btl::BattleEffectManager::getSingleton();
        mgr->unit_[unitIndex].setWaitTime(wait);

        mgr = btl::BattleEffectManager::getSingleton();
        return mgr->unit_[unitIndex].getHitFrame();
    }

    return 0;
}

THUMB int btl::BattleActorEffect::checkEnemyResultEffect(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (useActionParam->targetCharacterStatus_[0] == 0) {
        return 0;
    }
    if (useActionParam->actionIndex_ == 0) {
        return 0;
    }

    if (status::UseAction::getActionType(useActionParam->actionIndex_) == status::UseAction::ActionTypeMagic ||
        useActionParam->actionIndex_ == 0x19d) {
        if (actor->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusFizzleZone)) {
            return 0;
        }
    }

    if (useActionParam->actionIndex_ == 0x3f || useActionParam->actionIndex_ == 0x18) {
        if (actor->haveStatusInfo_.unkfunc_dqv_020100a8()) {
            return 0;
        }
    }

    return 1;
}

THUMB void btl::BattleActorEffect::setRebirthEffect(status::UseActionParam* useActionParam)
{
    if (useActionParam->actorCharacterStatus_->characterType_ == PLAYER) {
        switch (useActionParam->actionIndex_) {
        case 0x3f:
        case 0x1d4:
            useActionParam->targetCharacterStatus_[useActionParam->currentTargetIndex_]->haveStatusInfo_.setMegazaruRebirth(false);
            break;
        case 0x1d6:
            if (checkEnemyExecEffect(useActionParam) && checkEnemyResultEffect(useActionParam)) {
                setMegazaruEffect(useActionParam);
            }
            break;
        }
    } else {
        switch (useActionParam->actionIndex_) {
        case 0x3f:
        case 0x1d4:
        case 0x1d6:
            if (checkEnemyExecEffect(useActionParam) && checkEnemyResultEffect(useActionParam)) {
                setMegazaruEffect(useActionParam);
            }
            break;
        case 0x3d:
        case 0x3e:
        case 0xe2:
        case 0x100:
            if (useActionParam->targetResult_[0] != 0) {
                wait_ = 0;
                setResultEnemyEffect(useActionParam);
            }
            break;
        }
    }
}

// the first test reads the target through getCurrentTarget() (DQV's register order)
THUMB int btl::BattleActorEffect::setMegazaruEffect(status::UseActionParam* useActionParam)
{
    int unitIndex;
    int nullType;
    int currentTarget = useActionParam->currentTargetIndex_;

    if (currentTarget < 0) {
        return 0;
    }

    if (!useActionParam->getCurrentTarget()->haveStatusInfo_.isMegazaruRebirth()) {
        if (useActionParam->actionIndex_ == 0x1d6) {
            return 0;
        }
        unitIndex = btl::BattleEffectManager::getSingleton()->setupEffect(0x6e);
        nullType = 2;
    } else {
        if (useActionParam->actionIndex_ == 0x1d6 &&
            useActionParam->targetCharacterStatus_[currentTarget]->characterType_ == PLAYER) {
            useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.setMegazaruRebirth(false);
            return 0;
        }
        if (useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.isMosyasExec()) {
            return 0;
        }
        unitIndex = btl::BattleEffectManager::getSingleton()->setupEffect(0x71);
        nullType = 3;
    }

    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[currentTarget];
    if (target->haveStatusInfo_.drawCtrlId_ < 0) {
        return 0;
    }
    if (unitIndex < 0) {
        return 0;
    }

    btl::BattleEffectManager* mgr = btl::BattleEffectManager::getSingleton();
    mgr->unit_[unitIndex].setTarget(target, nullType);
    mgr = btl::BattleEffectManager::getSingleton();
    mgr->unit_[unitIndex].setWaitTime(0);
    mgr = btl::BattleEffectManager::getSingleton();
    mgr->unit_[unitIndex].getHitFrame();
    useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.setMegazaruRebirth(false);
    return 0;
}
