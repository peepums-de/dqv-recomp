// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/gx/gx_sendfifo.c, with the
// 64-byte form DQV also has (func_02077330)
#include <nitro/types.h>

/* Write 48 bytes to a FIFO register (destination address not incremented) */
// clang-format off
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02066dcc(register const void *src, register volatile void *fifo) {
    ldmia   r0!, {r2, r3, r12}
    stmia   r1, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1, {r2, r3, r12}
    bx      lr
}
#endif
// clang-format on

/* Write 64 bytes to a FIFO register (destination address not incremented) */
// clang-format off
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02077330(register const void *src, register volatile void *fifo) {
    stmfd   sp!, {r4-r8}
    ldmia   r0!, {r2-r8, r12}
    stmia   r1, {r2-r8, r12}
    ldmia   r0!, {r2-r8, r12}
    stmia   r1, {r2-r8, r12}
    ldmfd   sp!, {r4-r8}
    bx      lr
}
#endif
// clang-format on
