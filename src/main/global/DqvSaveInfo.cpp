// Dragon Quest V: not in DQIV (main 0x02043ADC-0x02043B38). DqvSaveInfo, a
// singleton (ov004's opening reads it; a script command sets its place).
// A file of its own: its static's guard is reached without an offset.
#include "ov004/Opening.hpp"

THUMB DqvSaveInfo::DqvSaveInfo()
    : count_(0), unk04_(0), unk08_(1)
{
}

THUMB DqvSaveInfo::~DqvSaveInfo()
{
}

THUMB DqvSaveInfo* unkfunc_dqv_02043afc()
{
    static DqvSaveInfo instance;
    return &instance;
}
