// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/SpecialMessageTask.cpp, changed to DQV's
// DQV: effects are EffectParamData records; the critical hit sound is a function
// of its own (playCriticalSe); no event battle checks.
#include "ov003/btl/SpecialMessageTask.hpp"
#include "ov003/btl/ExecMessageTask.hpp"
#include "ov003/btl/BattleActorMacro.hpp"
#include "ov003/btl/BattleEffectManager.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/DqvActionExecute.hpp"
#include "main/status/BaseAction.hpp"


status::UseActionParam* btl::SpecialMessageTask::s_useActionParam;

THUMB void btl::SpecialMessageTask::setup(status::UseActionParam* useActionParam)
{
    s_useActionParam = useActionParam;
}

THUMB void btl::SpecialMessageTask::start()
{
    char v;
    int id;
    int idx;

    unkfunc_dqv_0201e238();

    int currentTarget = s_useActionParam->currentTargetIndex_;
    if (data_020df028 != 0 && s_useActionParam->targetCharacterStatus_[currentTarget] != 0 && currentTarget == 1 &&
        s_useActionParam->actorCharacterStatus_->characterType_ == PLAYER) {
        if (s_useActionParam->actorCharacterStatus_->haveStatusInfo_.getIconIndex() == 0x8a) {
            id = 0x159;
        }
        else {
            id = btl::BattleEffectManager::getSingleton()->getWeaponEffectID((status::PlayerStatus*)s_useActionParam->actorCharacterStatus_);
        }

        int record = btl::BattleEffectManager::getSingleton()->getEffectParamIndex(id);

        if (s_useActionParam->actorCharacterStatus_->haveStatusInfo_.isSecondKaishin() ||
            s_useActionParam->actorCharacterStatus_->damageSound_ == status::CharacterStatus::TsukonSe) {

            v = (EffectParamData::get(record)->byte_14 & 0x78) >> 3;
            if (v < 3) {
                v = 2;
            }

            int second = btl::BattleEffectManager::getSingleton()->getEffectParamIndex(0x16f);
            EffectParamRecord* effectParam = EffectParamData::get(second);
            effectParam->byte_14 &= ~0x78;
            effectParam->byte_14 += (char)((v << 3) & 0x78);
            EffectParamData::get(second)->frame = 0;

            idx = btl::BattleEffectManager::getSingleton()->setupEffect(0x16f);
            if (idx >= 0) {
                status::UseActionParam* uap = s_useActionParam;
                btl::BattleEffectManager* mgr;

                mgr = btl::BattleEffectManager::getSingleton();
                mgr->unit_[idx].setTarget(*uap);

                mgr = btl::BattleEffectManager::getSingleton();
                mgr->unit_[idx].setWaitTime(0);
            }

            s_useActionParam->actorCharacterStatus_->haveStatusInfo_.setSecondKaishin(false);
        }
    }

    btl::BattleActorMacro::setExecMacro(*s_useActionParam);
    message_ = btl::BattleMessage::setSpecialMessage(s_useActionParam, currentTarget);
    counter_ = 0;
}

THUMB void btl::SpecialMessageTask::end()
{
}

THUMB void btl::SpecialMessageTask::update()
{
    counter_++;
    if (counter_ == 4) {
        playCriticalSe(s_useActionParam);
    }
}

THUMB int btl::SpecialMessageTask::isEnd()
{
    if (BattleAutoFeed::isEndExecuteMessage() || message_ == 0) {
        return true;
    }
    return false;
}
