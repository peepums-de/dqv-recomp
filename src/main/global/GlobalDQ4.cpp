// Dragon Quest V: from DQIV-DECOMP's src/main/global/GlobalDQ4.cpp, changed to DQV's:
// the part change hook (unk_74, setPartChangeFunc), the task-end function
// kept in a static of its own (DQV's .bss: the 4-byte pointer, the 12-byte
// hook, g_GlobalDQ4's destructor record, g_GlobalDQ4: mwcc's size order), the
// part bound checked with >=.
#include "main/global/GlobalDQ4.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/ArrayErrorLog.hpp"

GlobalDQ4 g_GlobalDQ4;
static GlobalDQ4TaskHook s_hook;
static void (*s_taskEndFunc)();            // DQV: the task-end function, out of the hook

ARM GlobalDQ4::GlobalDQ4()
{
    currentTask_ = 0;
    part_id_ = 0;
    prevPartId_ = -1;
    nextPartId_ = -1;
    unk_70 = 1;
    unk_78 = 1;
    frameCount_ = 0;
}

ARM GlobalDQ4::~GlobalDQ4()
{
}

ARM void GlobalDQ4::run(int partId)
{
    part_id_ = partId;
    markHeapBlocks(&g_appHeap);
    while (1) {
        int id = part_id_;
        if (id >= 24) {
            reportArrayError(id, 24);
        }
        if (id < 0) {
            reportArrayError(id, 24);
        }
        currentTask_ = task_[id];
        startTask(currentTask_);
        while (1) {
            execTask(currentTask_);
            if (s_hook.frameFunc_ != 0) {
                s_hook.frameFunc_();
            }
            if (nextPartId_ != -1) {
                break;
            }
            frameCount_++;
        }
        endTask(currentTask_);
        prevPartId_ = part_id_;
        part_id_ = nextPartId_;
        nextPartId_ = -1;
        if (unk_74 != 0) {
            unk_74 = 0;
            if (s_hook.partChangeFunc_ != 0) {
                s_hook.partChangeFunc_();
            }
        }
    }
}

ARM void GlobalDQ4::setTask(int partId, GlobalDQ4Task* task)
{
    if (partId >= 24) {
        reportArrayError(partId, 24);
    }
    if (partId < 0) {
        reportArrayError(partId, 24);
    }
    task_[partId] = task;
}

ARM void GlobalDQ4::setNextPartId(int partId)
{
    nextPartId_ = partId;
}

ARM int GlobalDQ4::getNextPartId()
{
    return nextPartId_;
}

ARM int GlobalDQ4::getPartId()
{
    return part_id_;
}

ARM int GlobalDQ4::isPartId(int partId)
{
    return part_id_ == partId;
}

ARM void GlobalDQ4::setFrameFunc(void (*func)())
{
    s_hook.frameFunc_ = func;
}

ARM void GlobalDQ4::setPartChangeFunc(void (*func)())
{
    s_hook.partChangeFunc_ = func;
}

ARM void GlobalDQ4::setTaskEndFunc(void (*func)())
{
    s_taskEndFunc = func;
}

ARM void GlobalDQ4::startTask(GlobalDQ4Task* task)
{
    task->vf00();
}

ARM void GlobalDQ4::endTask(GlobalDQ4Task* task)
{
    task->vf04();
    if (s_taskEndFunc != 0) {
        s_taskEndFunc();
    }
}

ARM void GlobalDQ4::execTask(GlobalDQ4Task* task)
{
    task->vf08();
    task->vf0c();
    task->vf10();
}

ARM void GlobalDQ4TaskHook::vf00()
{
}

ARM void GlobalDQ4TaskHook::vf04()
{
}

ARM void GlobalDQ4TaskHook::vf08()
{
}

ARM void GlobalDQ4TaskHook::vf10()
{
}

ARM void GlobalDQ4TaskHook::vf0c()
{
}
