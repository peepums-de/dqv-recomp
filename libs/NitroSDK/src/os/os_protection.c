// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/os/os_protection.c (DQV's addresses in the names)
#include "os_internal.h"

// clang-format off

// Returns the DTCM base address
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm u32 func_020882ec(void) {
    mrc     p15, 0, r0, c9, c1, 0
    ldr     r1, =0xfffff000
    and     r0, r0, r1
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void OS_EnableProtectionUnit(void) {
    mrc     p15, 0, r0, c1, c0, 0
    orr     r0, r0, #1
    mcr     p15, 0, r0, c1, c0, 0
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void OS_DisableProtectionUnit(void) {
    mrc     p15, 0, r0, c1, c0, 0
    bic     r0, r0, #1
    mcr     p15, 0, r0, c1, c0, 0
    bx      lr
}
#endif

// Sets the data access permissions of the protection regions
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02088320(register u32 clearBits, register u32 setBits) {
    mrc     p15, 0, r2, c5, c0, 2
    bic     r2, r2, r0
    orr     r2, r2, r1
    mcr     p15, 0, r2, c5, c0, 2
    bx      lr
}
#endif

// Sets protection region 1
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02088334(register u32 param) {
    mcr     p15, 0, r0, c6, c1, 0
    bx      lr
}
#endif

// Sets protection region 2
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_0208833c(register u32 param) {
    mcr     p15, 0, r0, c6, c2, 0
    bx      lr
}
#endif

// clang-format on
