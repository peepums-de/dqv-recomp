// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/os/os_exception.c, changed to DQV's SDK (the
// installer in Thumb, branch pairs for conditional instructions, the user handler call); DQV's names
#include "os_internal.h"

#define EXCEPTION_VECTOR_MAIN (*(u32*)0x027ffd9c)
#define EXCEPTION_VECTOR_BUF  (*(u32*)((u32)(u8*)data_027e0000 + 0x3fdc)) // DTCM + 0x3fdc

typedef void (*UnkExceptionHandler)(void* context, void* arg);

/* DQV's .bss order (found by trying; data_02127e84: nothing refers to it here) */
u32                 data_02127e78;       // debugger exception handler
void*               data_02127e7c;       // user exception handler argument
u8                  data_02127e84[0x20];
UnkExceptionHandler data_02127e80;       // user exception handler
u8                  data_02127ea4[0x80]; // exception context

void func_02088390(void);
void func_02088414(void);
void func_02088428(void);
void func_020884b8(void);
void OS_EnableProtectionUnit(void);
void OS_DisableProtectionUnit(void);

// Installs the exception handler (unless a debugger already has one)
#pragma thumb on
void func_02088344(void) {
    if (0x02600000 <= EXCEPTION_VECTOR_MAIN && EXCEPTION_VECTOR_MAIN < 0x02800000) {
        data_02127e78 = EXCEPTION_VECTOR_MAIN;
    } else {
        data_02127e78 = 0;
    }

    if (data_02127e78 == 0) {
        EXCEPTION_VECTOR_MAIN = (u32)func_02088390;
        EXCEPTION_VECTOR_BUF  = (u32)func_02088390;
    }

    data_02127e80 = NULL;
}
#pragma thumb reset

// Sets the user exception handler like the library code that is not linked into the ROM
// (keeps data_02127e7c in the pooled .bss).
static void unkfunc_unused_27(UnkExceptionHandler handler, void* arg) {
    data_02127e80 = handler;
    data_02127e7c = arg;
}

// clang-format off

// Exception vector entry
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02088390(void) {
    ldr     r12, =data_02127e78
    ldr     r12, [r12]
    cmp     r12, #0
    bne      @c0
    b       @d0
@c0:
    mov     lr, pc
@d0:
    bne      @c1
    b       @d1
@c1:
    bx      r12
@d1:

    ldr     r12, =0x02000000
    stmdb   r12!, {r0-r3, sp, lr}
    and     r0, sp, #1
    mov     sp, r12

    mrs     r1, cpsr
    and     r1, r1, #0x1f
    teq     r1, #0x17
    bne     _not_abort
    bl      func_02088414
    b       _done
_not_abort:
    teq     r1, #0x1b
    bne     _done
    bl      func_02088414
_done:
    ldr     r12, =data_02127e78
    ldr     r12, [r12]
    cmp     r12, #0
_stop:
    beq     _stop
_loop:
    mov     r0, r0
    b       _loop

    ldmia   sp!, {r0-r3, r12, lr}
    mov     sp, r12
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02088414(void) {
    stmfd   sp!, {r0, lr}
    bl      func_02088428
    bl      func_020884b8
    ldmfd   sp!, {r0, lr}
    bx      lr
}
#endif

// Saves the exception context
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02088428(void) {
    ldr     r1, =data_02127ea4
    mrs     r2, cpsr
    str     r2, [r1, #0x74]
    str     r0, [r1, #0x6c]
    ldr     r0, [r12]
    str     r0, [r1, #4]
    ldr     r0, [r12, #4]
    str     r0, [r1, #8]
    ldr     r0, [r12, #8]
    str     r0, [r1, #0xc]
    ldr     r0, [r12, #0xc]
    str     r0, [r1, #0x10]
    ldr     r2, [r12, #0x10]
    bic     r2, r2, #1
    add     r0, r1, #0x14
    stmia   r0, {r4-r11}
    str     r12, [r1, #0x70]
    ldr     r0, [r2]
    str     r0, [r1, #0x64]
    ldr     r3, [r2, #4]
    str     r3, [r1]
    ldr     r0, [r2, #8]
    str     r0, [r1, #0x34]
    ldr     r0, [r2, #0xc]
    str     r0, [r1, #0x40]
    mrs     r0, cpsr
    orr     r3, r3, #0x80
    bic     r3, r3, #0x20
    msr     cpsr_fsxc, r3
    str     sp, [r1, #0x38]
    str     lr, [r1, #0x3c]
    mrs     r2, spsr
    str     r2, [r1, #0x7c]
    msr     cpsr_fsxc, r0
    bx      lr
}
#endif

// Calls the user exception handler in system mode (DQV: on the caller's stack, back to the
// exception mode's stack and status after it)
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_020884b8(void) {
    stmfd   sp!, {r3, lr}
    ldr     r0, =data_02127e78
    ldr     r0, [r0, #8]
    cmp     r0, #0
    ldmeqfd sp!, {r3, pc}
    mrs     r2, cpsr
    mov     r0, sp
    ldr     r1, =0x9f
    msr     cpsr_fsxc, r1
    mov     r1, sp
    mov     sp, r0
    stmfd   sp!, {r1, r2}
    bl      OS_EnableProtectionUnit
    ldr     r0, =data_02127ea4
    ldr     r1, =data_02127e7c
    ldr     r1, [r1]
    ldr     r12, =data_02127e80
    ldr     r12, [r12]
    ldr     lr, =_return
    bx      r12
_return:
    bl      OS_DisableProtectionUnit
    ldmfd   sp!, {r1, r2}
    mov     sp, r1
    msr     cpsr_fsxc, r2
    ldmfd   sp!, {r3, pc}
}
#endif

// clang-format on
