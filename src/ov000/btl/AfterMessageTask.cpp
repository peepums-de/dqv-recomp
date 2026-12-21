// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/AfterMessageTask.cpp, changed to DQV's
// DQV: the target is UseActionParam::currentTargetIndex_ (end counts it on); no
// event battle checks; isEnd says when the task list goes on.
#include "ov003/btl/AfterMessageTask.hpp"
#include "ov003/btl/BattleActorMacro.hpp"
#include "ov003/btl/BattleActorAnimation.hpp"
#include "ov003/btl/BattleEffectManager.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/DqvActionExecute.hpp"


status::UseActionParam* btl::AfterMessageTask::s_useActionParam;

THUMB void btl::AfterMessageTask::setup(status::UseActionParam* useActionParam)
{
    s_useActionParam = useActionParam;
}

THUMB void btl::AfterMessageTask::cleanup()
{
}

THUMB void btl::AfterMessageTask::start()
{
    unkfunc_dqv_0201eb00();
    unkfunc_dqv_0201e1f0();

    int currentTarget = s_useActionParam->currentTargetIndex_;
    btl::BattleActorMacro::setAddMacro(*s_useActionParam, currentTarget);
    message_ = btl::BattleMessage::setAfterMessage(s_useActionParam, currentTarget);

    if (s_useActionParam->targetCharacterStatus_[currentTarget] == 0) {
        return;
    }

    if (s_useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.isAddEffectDamage()) {
        status::CharacterStatus* actor = s_useActionParam->actorCharacterStatus_;
        if (actor->characterType_ == MONSTER) {
            int drawCtrlId = actor->haveStatusInfo_.drawCtrlId_;
            if (actor->haveStatusInfo_.unk_dqv_90 > 0) {
                if (actor->haveStatusInfo_.isDeath()) {
                    btl::BattleMonsterDraw2::getSingleton()->monsters_[drawCtrlId].startAnimation(0, 0x22);
                }
                else {
                    btl::BattleMonsterDraw2::getSingleton()->monsters_[drawCtrlId].startAnimation(0, 0x23);
                }
                SoundManager::playSe(0x192, 0);
            }
        }
        else if (actor->haveStatusInfo_.unk_dqv_90 > 0) {
            SoundManager::playSe(0x193, 0);
            MenuAPI::shakeMessage();
        }
        s_useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.setAddEffectDamage(false);
    }

    if (s_useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.isAddEffectRecovery()) {
        SoundManager::playSe(0x1f5, 0);
        s_useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.setAddEffectRecovery(false);
    }

    if (s_useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.isTargetJouk()) {
        s_useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.setTargetJouk(false);
    }

    if (s_useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.isAddEffectMahotora()) {
        if (s_useActionParam->actorCharacterStatus_->characterType_ != MONSTER && s_useActionParam->actionIndex_ == 0x47) {
            int idx = btl::BattleEffectManager::getSingleton()->setupEffect(0x1e);
            if (idx < 0) {
                return;
            }
            status::UseActionParam* uap = s_useActionParam;
            btl::BattleEffectManager* mgr;

            mgr = btl::BattleEffectManager::getSingleton();
            mgr->unit_[idx].setTarget(*uap);
        }
        s_useActionParam->targetCharacterStatus_[currentTarget]->haveStatusInfo_.setAddEffectMahotora(false);
    }

    btl::BattleActorAnimation::setAfterAnimation(s_useActionParam->actorCharacterStatus_, 0, s_useActionParam->targetCount_, currentTarget);
}

THUMB void btl::AfterMessageTask::end()
{
    if (s_useActionParam->actorCharacterStatus_ != 0 && s_useActionParam->actorCharacterStatus_->haveStatusInfo_.isFirstMosyas()) {
        s_useActionParam->actorCharacterStatus_->haveStatusInfo_.setFirstMosyas(false);
    }
    s_useActionParam->currentTargetIndex_++;
}

THUMB void btl::AfterMessageTask::update()
{
    if (s_useActionParam->actorCharacterStatus_ != 0) {
        if (s_useActionParam->actorCharacterStatus_->haveStatusInfo_.isMonsterChange()) {
            if (btl::BattleEffectManager::getSingleton()->isAllEnd() == 0) {
                return;
            }
        }
    }
}

THUMB int btl::AfterMessageTask::isEnd()
{
    if (message_ != 0) {
        if (BattleAutoFeed::isEndAfterMessage()) {
            cleanup();
            return true;
        }
    }
    else {
        cleanup();
        return true;
    }
    return false;
}
