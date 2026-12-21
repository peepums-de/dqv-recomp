// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/mi/mi_init.c, compiled as Thumb (its asm as ARM) as in DQV
// DQV's names for DQIV-DECOMP's
#define func_02067dd4 func_02070a80
#include <nitro/types.h>
#pragma thumb on

extern void func_020670bc(u32 bank);
extern void func_020673ec(u32 dmaNo);

/* MI module init: gives all shared WRAM to ARM7 and stops DMA 0. */
void func_02067dd4(void) {
    func_020670bc(3);
    func_020673ec(0);
}
#pragma thumb reset
