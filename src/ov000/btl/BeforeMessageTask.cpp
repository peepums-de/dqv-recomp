// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BeforeMessageTask.cpp, changed to DQV's
// DQV: the battle action's tasks are DqvTasks (start, end, update, isEnd); isEnd
// tells the task list to go on where DQIV set the next task. Each keeps the
// action in a static (DQIV: a member).
#include "ov003/btl/BeforeMessageTask.hpp"
#include "ov003/btl/BattleActorMacro.hpp"
#include "ov003/btl/BattleMessage.hpp"

status::UseActionParam* btl::BeforeMessageTask::s_useActionParam;

THUMB void btl::BeforeMessageTask::setup(status::UseActionParam* useActionParam)
{
    s_useActionParam = useActionParam;
}

THUMB void btl::BeforeMessageTask::start()
{
    btl::BattleActorMacro::setMacroActor(s_useActionParam->actorCharacterStatus_, 0);
    btl::BattleActorMacro::setMacroTarget(s_useActionParam->targetCharacterStatus_[0], 0, 0);
    status::UseActionMacro::setBeforeMacro(s_useActionParam->actorCharacterStatus_, s_useActionParam->actionIndex_);
    message_ = btl::BattleMessage::setBeforeMessage(s_useActionParam);
    BattleAutoFeed::setAfterMessage();
}

THUMB void btl::BeforeMessageTask::end()
{
}

THUMB void btl::BeforeMessageTask::update()
{
}

THUMB int btl::BeforeMessageTask::isEnd()
{
    if (message_ != 0) {
        if (BattleAutoFeed::isEndAfterMessage() != 0) {
            return true;
        }
        else {
            return false;
        }
    }
    else {
        return true;
    }
}
