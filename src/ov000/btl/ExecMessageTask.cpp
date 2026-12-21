// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/ExecMessageTask.cpp, changed to DQV's
// DQV: also has ExecActionTask's checkCommonExec and the action's sound effect;
// nothing is shown at a later target (UseActionParam::currentTargetIndex_), and
// two monster actions wait for the monster's animation.
#include "ov003/btl/ExecMessageTask.hpp"
#include "ov003/btl/BattleActorMacro.hpp"
#include "ov003/btl/BattleActorAnimation.hpp"
#include "ov003/btl/BattleActorEffect.hpp"
#include "ov003/btl/BattleEffectManager.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "main/status/DqvActionExecute.hpp"


status::UseActionParam* btl::ExecMessageTask::s_useActionParam;

THUMB void btl::ExecMessageTask::start()
{
    wait_ = 0;
    if (s_useActionParam->currentTargetIndex_ < 1) {
        run_ = 1;
    }
    else {
        unkfunc_dqv_0201e358();
        run_ = 0;
        return;
    }

    btl::BattleActorAnimation::setExecAnimation(s_useActionParam);
    btl::BattleActorAnimation::gattaiSlimeStart(s_useActionParam->actorCharacterStatus_, s_useActionParam->actionIndex_);
    btl::BattleActorEffect::setExecEffect(s_useActionParam);
    btl::BattleActorMacro::setExecMacro(*s_useActionParam);
    message_ = btl::BattleMessage::setExecMessage(s_useActionParam);
    BattleAutoFeed::setExecuteMessage();
    s_useActionParam->actorCharacterStatus_->setMenuStatusFlag(status::HaveStatusInfo::ExecuteAction);

    if (checkCommonExec(s_useActionParam)) {
        playActionSe(s_useActionParam);
        if (s_useActionParam->actionIndex_ == 0x9e) {
            wait_ = 1;
        }
        if (s_useActionParam->actionIndex_ == 0x52 && s_useActionParam->actorCharacterStatus_->characterType_ == MONSTER &&
            s_useActionParam->actorCharacterStatus_->characterIndex_ == 0x9c) {
            wait_ = 1;
        }
    }
}

THUMB void btl::ExecMessageTask::end()
{
}

THUMB void btl::ExecMessageTask::update()
{
    if (run_ == 0) {
        return;
    }

    btl::BattleEffectManager::getSingleton()->isEndWait();
    if (s_useActionParam->actionIndex_ == 0x9e && btl::BattleMonsterDraw2::getSingleton()->isAppearKingSlime2()) {
        btl::BattleActorAnimation::gattaiSlime(s_useActionParam->actorCharacterStatus_, s_useActionParam->actionIndex_);
        wait_ = 0;
    }
    if (s_useActionParam->actionIndex_ == 0x52 && s_useActionParam->actorCharacterStatus_->characterType_ == MONSTER &&
        s_useActionParam->actorCharacterStatus_->characterIndex_ == 0x9c) {
        int drawCtrlId = s_useActionParam->actorCharacterStatus_->haveStatusInfo_.drawCtrlId_;
        if (btl::BattleMonsterDraw2::getSingleton()->monsters_[drawCtrlId].isAnimationLastFrame()) {
            wait_ = 0;
        }
    }
}

THUMB int btl::ExecMessageTask::isEnd()
{
    if (run_ == 0) {
        return true;
    }
    if (wait_ != 0) {
        return false;
    }
    if ((BattleAutoFeed::isEndExecuteMessage() || message_ == 0) && btl::BattleEffectManager::getSingleton()->isEndWait()) {
        return true;
    }
    return false;
}

THUMB bool btl::ExecMessageTask::checkCommonExec(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;

    if (actor->haveStatusInfo_.isStatusChangeRelease()) {
        return false;
    }

    if (actor->haveStatusInfo_.isDeath()) {
        if (actor->haveStatusInfo_.isSelfImmolation() == 1) {
            return true;
        }
        if (actor->haveStatusInfo_.isDamageMyself() == 1) {
            return true;
        }
        if (actor->haveStatusInfo_.isMahokantaCounter() == 1) {
            return true;
        }
        if (param->actionIndex_ == 0x1eb) {
            return true;
        }
    }

    if (actor->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
        if (actor->haveStatusInfo_.isMahokantaCounter() == 1) {
            return true;
        }
    }

    if (actor->haveStatusInfo_.unkfunc_dqv_0201056c() == 0) {
        return false;
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDragoram) == 1) {
        return false;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200ff88() == 0) {
        return true;
    }
    return false;
}
