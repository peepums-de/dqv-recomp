// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/os/init.c; OS_InitAllSystems is Thumb in DQV
#include <nitro/reg.h>
#include <nitro/card.h>

// DQV's addresses (DQIV-DECOMP names them by its own)
void func_02077710(void);
void func_0208712c(void);
void func_02088344(void);
void func_02070a80(void);
void func_02088828(void);
void func_02071d70(void);
void func_0207b844(void);

// clang-format off
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
static asm void func_02087e8c(void) {
    mov     r12, #0x4000000
    ldr     r1, [r12, #0x208]
    str     r12, [r12, #0x208]
loop:
    ldrh    r0, [r12, #0x6]
    cmp     r0, #0x0
    bne     loop
    str     r1, [r12, #0x208]
    bx      lr
}
#endif
// clang-format on

#pragma thumb on
void OS_InitAllSystems(void) {
    OS_RegionsInit();
    func_0207a074();
    func_02077710();
    OS_ExtendedRegionInit();
    OS_InitIRQQueue();
    func_0208712c();
    func_02088344();
    func_02070a80();
    OS_VAlarmSystemInit();
    func_02088828();
    OS_InitThread();
    func_02079d9c();
    func_02071d70();
    CARD_Init();
    func_0207b844();
    func_02087e8c();
}
#pragma thumb reset
