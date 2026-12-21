// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/os/os_timer.c, compiled as Thumb (its asm as ARM) as in DQV
#include "os_internal.h"
#pragma thumb on

u16 data_021144d8; // reserved timer flags

// Marks a hardware timer as reserved by the system
void func_02079af4(u32 timerNo) {
    data_021144d8 |= 1 << timerNo;
}
#pragma thumb reset
