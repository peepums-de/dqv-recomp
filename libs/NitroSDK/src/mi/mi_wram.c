// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/mi/mi_wram.c, compiled as Thumb as in DQV
#include <nitro/types.h>
#pragma thumb on

#define REG_WRAMCNT (*(vu8 *)0x04000247)

/* Set the shared WRAM bank assignment */
void func_020670bc(u32 cnt) {
    REG_WRAMCNT = cnt;
}
#pragma thumb reset
