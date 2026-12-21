// Dragon Quest V: a trigger (overlay 1's part 1 holds one) that steps data_020c3d30 while
// it is on (DQV's, not in DQIV; include/main/Commands/DqvSoundStepCommand.hpp)
#include "main/Commands/DqvSoundStepCommand.hpp"
#include "main/global/DqvGlobal.hpp"

void unkfunc_dqv_02044ae4();

THUMB int DqvSoundStepCommand::check()
{
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return 1;
    }
    return 0;
}

THUMB int DqvSoundStepCommand::isEnd()
{
    return 1;
}

THUMB void DqvSoundStepCommand::start()
{
    unkfunc_dqv_02044ae4();
}
