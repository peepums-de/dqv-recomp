// Dragon Quest V (no DQIV counterpart; the names are ours): a singleton over
// the story flags (see the header)
#include "main/cmn/DqvUnk020a1618.hpp"
#include "main/global/DqvGlobal.hpp"

THUMB DqvUnk020a1618* DqvUnk020a1618::getSingleton()
{
    static DqvUnk020a1618 instance;
    // DQV has 4 bytes nothing reads between the instance and its guard
    static int unused;
    return &instance;
}

THUMB DqvUnk020a1618::DqvUnk020a1618()
{
}

THUMB DqvUnk020a1618::~DqvUnk020a1618()
{
}

// DQV: empty (DqvStageFlags::initialize calls it)
THUMB void DqvUnk020a1618::initialize()
{
}

THUMB int DqvUnk020a1618::unkfunc_dqv_02015b8c(unsigned int flag)
{
    if (data_020d432c.check(0xc8)) {
        return data_020d432c.check(flag);
    }
    return 0;
}

THUMB int DqvUnk020a1618::unkfunc_dqv_02015bb0()
{
    int count = 0;
    for (int i = 1; i < 0x15; i++) {
        if (data_020d432c.check(i)) {
            count++;
        }
    }
    return count;
}
