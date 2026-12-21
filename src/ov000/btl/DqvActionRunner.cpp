// Dragon Quest V: the task lists an action runs (DQV's own; DQIV's BattleActorExec
// ran PartTasks). BattleActor2 holds a DqvActionRunnerList (one DqvActionRunner per
// target, each running the message and action tasks) and a DqvActionEndList.
#pragma ipa file
#include "ov003/btl/BattleActor2.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/DqvActionExecute.hpp"


THUMB void btl::DqvActionTaskList::initialize()
{
    set(0, &execAction_);
    set(1, &before_);
    set(2, &execMessage_);
    set(3, &special_);
    set(4, &result_);
    set(5, &after_);
    set(6, &last_);
}

THUMB void btl::DqvActionTaskList::terminate()
{
}

THUMB void btl::DqvActionRunner::start()
{
    end_ = 0;
}

THUMB void btl::DqvActionRunner::end()
{
}

THUMB void btl::DqvActionRunner::update()
{
    if (!list_.execute()) {
        end_ = 1;
    }
}

THUMB int btl::DqvActionRunner::isEnd()
{
    return end_;
}

THUMB void btl::DqvActionRunnerList::initialize()
{
    if (useActionParam_->targetCount_ == 0) {
        set(0, &runners_[0]);
        return;
    }
    for (int i = 0; i < useActionParam_->targetCount_; i++) {
        set(i, &runners_[i]);
    }
}

THUMB void btl::DqvActionRunnerList::onLastTask(int index)
{
    if (index < useActionParam_->targetCount_) {
        set(index, &runners_[index]);
    }

    status::CharacterStatus* actor;
    int actionIndex = useActionParam_->unk_dqv_9c;
    if (actionIndex == 0) {
        return;
    }

    actor = useActionParam_->actorCharacterStatus_;
    useActionParam_->clear();
    useActionParam_->actorCharacterStatus_ = actor;
    useActionParam_->actorCharacterStatus_->haveBattleStatus_.setActionIndex(actionIndex);
    useActionParam_->setActionIndex(actionIndex);
    useActionParam_->unk_dqv_9c = 0;
    btl::BattleActor2::setupStartTurnAction(useActionParam_, 0);
    clear();

    if (useActionParam_->targetCount_ == 0) {
        set(0, &runners_[0]);
        return;
    }
    for (int i = 0; i < useActionParam_->targetCount_; i++) {
        set(i, &runners_[i]);
    }
}

THUMB void btl::DqvActionRunnerList::terminate()
{
}

THUMB void btl::DqvActionRunnerList::setup(status::UseActionParam* useActionParam)
{
    useActionParam_ = useActionParam;
    btl::BeforeMessageTask::setup(useActionParam_);
    btl::ExecActionTask::setup(useActionParam_);
    btl::ExecMessageTask::setup(useActionParam_);
    btl::SpecialMessageTask::setup(useActionParam_);
    btl::ResultMessageTask::setup(useActionParam_);
    btl::AfterMessageTask::setup(useActionParam_);
    btl::AfterActionTask::setup(useActionParam_);
    btl::DqvActionTask0213c7c0::setup(useActionParam_);
    btl::BattleActor2::setupAutoAction(useActionParam_, 0);
    btl::BattleActor2::setupStartTurnAction(useActionParam_, 1);
    btl::BattleActor2::setupMosyasTargets(useActionParam_);
    useActionParam_->currentTargetIndex_ = 0;
}

THUMB void btl::DqvActionRunnerList::finishAction()
{
    execActionAfterStep();
    if (useActionParam_->actorCharacterStatus_->haveBattleStatus_.getSelectCommand() == 3) {
        int sortIndex = useActionParam_->itemSortIndex_;
        int itemIndex = useActionParam_->actorCharacterStatus_->haveStatusInfo_.haveItem_.getItem(sortIndex);
        if (status::UseItem::isLost(itemIndex)) {
            if (useActionParam_->result_ != 0) {
                useActionParam_->actorCharacterStatus_->haveStatusInfo_.haveItem_.del(sortIndex);
            } else if (itemIndex == 0xb6) {
                useActionParam_->actorCharacterStatus_->haveStatusInfo_.haveItem_.del(sortIndex);
            }
        }
    }
}

THUMB void btl::DqvActionEndList::initialize()
{
    set(0, &task_);
}

THUMB void btl::DqvActionEndList::terminate()
{
}
