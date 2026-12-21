// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/ResultMessageTask.cpp, changed to DQV's
// DQV: the target is UseActionParam::currentTargetIndex_; no event battle checks,
// no multi-hit effect values; two new steps after the result animation.
#include "ov003/btl/ResultMessageTask.hpp"
#include "ov003/btl/BattleActorMacro.hpp"
#include "ov003/btl/BattleActorAnimation.hpp"
#include "ov003/btl/BattleActorEffect.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "main/status/DqvActionExecute.hpp"


status::UseActionParam* btl::ResultMessageTask::s_useActionParam;

THUMB void btl::ResultMessageTask::setup(status::UseActionParam* useActionParam)
{
    s_useActionParam = useActionParam;
}

THUMB void btl::ResultMessageTask::start()
{
    if (!execActionMain()) {
        return;
    }

    int currentTarget = s_useActionParam->currentTargetIndex_;
    status::CharacterStatus* target = s_useActionParam->targetCharacterStatus_[currentTarget];
    if (target != 0 && target->haveStatusInfo_.isMosyasRelease()) {
        btl::BattleActorAnimation::setMosyasReverse(s_useActionParam->targetCharacterStatus_[currentTarget]);
    }

    btl::BattleActorMacro::setResultMacro(*s_useActionParam, currentTarget);
    message_ = btl::BattleMessage::setResultMessage(s_useActionParam, currentTarget);
    BattleAutoFeed::setResultMessage();
    btl::BattleMessage::setShakeMessage(s_useActionParam, currentTarget);
    btl::BattleActorAnimation::setResultAnimation(s_useActionParam, currentTarget);
    if (!s_useActionParam->actorCharacterStatus_->haveStatusInfo_.isStatusChangeRelease()) {
        btl::BattleActorEffect::setRebirthEffect(s_useActionParam);
    }
    btl::BattleActorEffect::setResultEffect(s_useActionParam, currentTarget);
}

THUMB void btl::ResultMessageTask::end()
{
}

THUMB void btl::ResultMessageTask::update()
{
}

THUMB int btl::ResultMessageTask::isEnd()
{
    if (BattleAutoFeed::isEndResultMessage() || message_ == 0) {
        return true;
    }
    return false;
}
