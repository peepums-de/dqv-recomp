// Dragon Quest V: from DQIV-DECOMP's src/main/dss/ArrayErrorLog.cpp, changed to DQV's
#include "main/dss/ArrayErrorLog.hpp"
#include "main/dss/DssUtils.hpp"

int g_arrayErrorEnabled = 1;
int g_arrayWarningCount;
ArrayErrorEntry g_arrayWarnings[16];

ARM void setArrayErrorEnabled(int enable)
{
    g_arrayErrorEnabled = enable;
}

ARM void addArrayError(int index, int size, unsigned int caller)
{
    if (g_arrayWarningCount < 16) {
        g_arrayWarnings[g_arrayWarningCount].index_ = index;
        g_arrayWarnings[g_arrayWarningCount].size_ = size;
        g_arrayWarnings[g_arrayWarningCount].caller_ = caller;
    }
    g_arrayWarningCount++;
}

ARM ArrayErrorEntry* getArrayError(int index)
{
    return &g_arrayWarnings[index];
}

ARM int getArrayErrorCount()
{
    return g_arrayWarningCount;
}

ARM void reportArrayError(int index, int size)
{
    register unsigned int caller = 0;
#ifdef DQ5_PC
    caller = (unsigned int)__builtin_return_address(0);
#else
    asm { mov caller, lr }
#endif
    if (g_arrayErrorEnabled != 0) {
        addArrayError(index, size, caller);
        char buf[0x40];
        dss::sprintf_s(buf, sizeof(buf), "ARRAY ERROR %d/%d %08x !!!!", index, size, caller);
        if (g_arrayErrorEnabled == 1) {
            (void)buf;                          // printed in the debug build
        }
    }
}
