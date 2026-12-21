// PC build: libs/NitroSDK/src/rtc/rtc.c's wait for the ARM7's reply (ARM
// assembly there): the reply comes as an interrupt, taken here.
#include <nitro/types.h>
#include "pc_platform.h"

extern u8 data_0211e178[];  // the RTC library's state (+0x0c: busy while 1)

void func_020779bc(void) {
    while (*(volatile u32*)(data_0211e178 + 0xc) == 1) {
        PC_IrqService();
        if (*(volatile u32*)(data_0211e178 + 0xc) == 1) {
            PC_Halt();
        }
    }
}
