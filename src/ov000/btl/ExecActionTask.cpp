// Dragon Quest V: not in DQIV in this form (DQIV-DECOMP's src/ov003/btl/ExecActionTask.cpp
// ran the action through UseAction::execUse). DQV runs it in main (unkfunc_dqv_0201e0a0 and
// the two after it); the task the battle uses runs it at the first target only.
#include "ov003/btl/ExecActionTask.hpp"
#include "main/status/DqvActionExecute.hpp"


status::UseActionParam* btl::ExecActionTask::s_useActionParam;

THUMB void btl::ExecActionTask::start()
{
    unkfunc_dqv_0201e0a0(s_useActionParam);
    unkfunc_dqv_0201e138();
    unkfunc_dqv_0201e274();
}

THUMB void btl::ExecActionTask::end()
{
}

THUMB void btl::ExecActionTask::update()
{
}

THUMB int btl::ExecActionTask::isEnd()
{
    return true;
}

THUMB void btl::DqvActionTask02128b7c::start()
{
    if (s_useActionParam->currentTargetIndex_ < 1) {
        run_ = 1;
    }
    else {
        run_ = 0;
        return;
    }
    ExecActionTask::start();
}

THUMB void btl::DqvActionTask02128b7c::end()
{
}

THUMB void btl::DqvActionTask02128b7c::update()
{
}

THUMB int btl::DqvActionTask02128b7c::isEnd()
{
    return true;
}
