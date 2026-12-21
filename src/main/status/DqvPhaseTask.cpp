// Dragon Quest V: the small task base DqvPlayerSweep and DqvMapSweep build
// on (DQV's, not in DQIV): a new phase restarts the frame count; phase 1
// rests, 3 calls onUnk10 and 2 onUpdate. Its vtable (no task is only a
// DqvPhaseTask) is not in the ROM: the link drops it.
#include "main/status/DqvPhaseTask.hpp"

THUMB void DqvPhaseTask::run()
{
    if (nextPhase_ != phase_) {
        phase_ = nextPhase_;
        phaseCount_ = 0;
    }
    if (phase_ == 1) {
        return;
    }
    if (phase_ == 3) {
        onUnk10();
    }
    if (phase_ == 2) {
        onUpdate();
    }
    phaseCount_++;
}

THUMB void DqvPhaseTask::onUnk08()
{
}

THUMB void DqvPhaseTask::onUnk10()
{
}
