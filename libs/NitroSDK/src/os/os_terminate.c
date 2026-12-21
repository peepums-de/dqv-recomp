// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/os/os_terminate.c; OS_Terminate is Thumb in DQV
#include "../sdk_internal.h"

void OS_Halt(void);

#pragma thumb on
void OS_Terminate(void) {
    while (TRUE) {
        OS_DisableIRQ();
        OS_Halt();
    }
}

#pragma thumb reset

// clang-format off
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void OS_Halt(void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c0, 4
    bx lr
}
#endif
// clang-format on
