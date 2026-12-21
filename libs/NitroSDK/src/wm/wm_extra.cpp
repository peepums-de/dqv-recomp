// Dragon Quest V: two helpers in the gap between wm_system.c and wm_init.c.
// The first bumps a 16-bit counter in data_0209c508, taking a value from a
// buffer once when the counter passes 0x10000; the second calls wm_init's
// first function with its flags word zero.
#include "wm_internal.h"
#pragma thumb on

extern "C" u32 func_020775a0(void);
extern "C" s32 func_02077628(void* buf);
extern "C" u32 func_0207d194(void* buf, UnkWmCallbackFunc callback, u16 dmaNo, u32 flags);
extern "C" u32 data_0209c508;

extern "C" u16 func_0207a3d4(void) {
    u32 buf[3];

    if (data_0209c508 == 0x10000) {
        func_020775a0();
        if (func_02077628(buf) == 0) {
            data_0209c508 = (u16)(buf[2] + (buf[1] << 8));
        }
    }
    data_0209c508 = (u16)(data_0209c508 + 1);
    return (u16)data_0209c508;
}

extern "C" u32 func_0207a41c(void* buf, UnkWmCallbackFunc callback, u16 dmaNo) {
    return func_0207d194(buf, callback, dmaNo, 0);
}
