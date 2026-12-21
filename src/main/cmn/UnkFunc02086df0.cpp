// Dragon Quest V: two unidentified functions in the gap between the GFD
// palette link and os_irqwait. The first bumps a global counter in steps of
// 0x1b after a 0x190-byte allocation attempt; the second asks whether the
// counter reached 0x28e7.
#include <nitro/types.h>

extern "C" s32 func_02007e74(s32 size);
extern "C" s32 data_0209c798;

extern "C" s32 func_02086df0(void) {
    if (func_02007e74(0x190) == 0) {
        return 1;
    }
    data_0209c798 += 0x1b;
    return 0;
}

s32 unkfunc_dqv_02086e24(void) {
    return data_0209c798 == 0x28e7;
}
