// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/mi/cpumem.c; DQV's library has each conditional
// instruction as a branch around it (cN labels), so they are written out that way
#include <nitro/types.h>

// clang-format off
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuFillU16(register u16 value, register u16* dest, register u32 count) {
    mov     r3, #0x0
@1:
    cmp     r3, r2
    blt       c1a
    b         c1b
c1a:
    strh    r0, [r1, r3]
c1b:
    blt       c2a
    b         c2b
c2a:
    add     r3, r3, #0x2
c2b:
    blt       @1
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuCopyU16(register const u16* src, register u16* dest, register u32 count) {
    mov     ip, #0x0
@1:
    cmp     ip, r2
    blt       c3a
    b         c3b
c3a:
    ldrh    r3, [r0, ip]
c3b:
    blt       c4a
    b         c4b
c4a:
    strh    r3, [r1, ip]
c4b:
    blt       c5a
    b         c5b
c5a:
    add     ip, ip, #0x2
c5b:
    blt       @1
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_0206785c(register u32 value, register u32* dest, register u32 count) {
    add     ip, r1, r2
@1:
    cmp     r1, ip
    blt       c6a
    b         c6b
c6a:
    stmia     r1!, {r0}
c6b:
    blt       @1
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuCopyU32(register const u32* src, register u32* dest, register u32 count) {
    add     ip, r1, r2
@1:
    cmp     r1, ip
    blt       c7a
    b         c7b
c7a:
    ldmia     r0!, {r2}
c7b:
    blt       c8a
    b         c8b
c8a:
    stmia     r1!, {r2}
c8b:
    blt       @1
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuFillFromSrc(register const u32* src, register u32* dest, register u32 count) {
    add     ip, r0, r2
@1:
    cmp     r0, ip
    blt       c9a
    b         c9b
c9a:
    ldmia     r0!, {r2}
c9b:
    blt       c10a
    b         c10b
c10a:
    str     r2, [r1, 0x0]
c10b:
    blt       @1
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuFill(register u32 value, register void* dest, register u32 count) {
    stmdb   sp!, {r4, r5, r6, r7, r8, r9}
    add     r9, r1, r2
    mov     ip, r2, lsr #0x5
    add     ip, r1, ip, lsl #0x5
    mov     r2, r0
    mov     r3, r2
    mov     r4, r2
    mov     r5, r2
    mov     r6, r2
    mov     r7, r2
    mov     r8, r2
@1:
    cmp     r1, ip
    blt       c11a
    b         c11b
c11a:
    stmia     r1!, {r0, r2, r3, r4, r5, r6, r7, r8}
c11b:
    blt       @1
@2:
    cmp     r1, r9
    blt       c12a
    b         c12b
c12a:
    stmia     r1!, {r0}
c12b:
    blt       @2
    ldmia   sp!, {r4, r5, r6, r7, r8, r9}
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuCopy(register const u32* src, register u32* dest, register u32 count) {
    stmdb   sp!, {r4, r5, r6, r7, r8, r9, r10}
    add     r10, r1, r2
    mov     ip, r2, lsr #0x5
    add     ip, r1, ip, lsl #0x5
@1:
    cmp     r1, ip
    blt       c13a
    b         c13b
c13a:
    ldmia     r0!, {r2, r3, r4, r5, r6, r7, r8, r9}
c13b:
    blt       c14a
    b         c14b
c14a:
    stmia     r1!, {r2, r3, r4, r5, r6, r7, r8, r9}
c14b:
    blt       @1
@2:
    cmp     r1, r10
    blt       c15a
    b         c15b
c15a:
    ldmia     r0!, {r2}
c15b:
    blt       c16a
    b         c16b
c16a:
    stmia     r1!, {r2}
c16b:
    blt       @2
    ldmia   sp!, {r4, r5, r6, r7, r8, r9, r10}
    bx      lr
}
#endif

/* Copy 32 bytes */
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02067924(register const u32* src, register u32* dest) {
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3}
    stmia     r1!, {r2, r3}
    bx      lr
}
#endif

/* Copy 36 bytes */
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02067940(register const u32* src, register u32* dest) {
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuCopy48(register const u32* src, register u32* dest) {
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuCopy64(register const u32* src, register u32* dest) {
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0!, {r2, r3, ip}
    stmia     r1!, {r2, r3, ip}
    ldmia     r0, {r0, r2, r3, ip}
    stmia     r1!, {r0, r2, r3, ip}
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuSet(register void* dest, register u8 value, register u32 count) {
    cmp     r2, #0x0
    beq       c17a
    b         c17b
c17a:
    bx    lr
c17b:
    tst     r0, #0x1
    beq     aligned
    ldrh    ip, [r0, #-0x1]
    and     ip, ip, #0xff
    orr     r3, ip, r1, lsl #0x8
    strh    r3, [r0, #-0x1]
    add     r0, r0, #0x1
    subs    r2, r2, #0x1
    beq       c18a
    b         c18b
c18a:
    bx    lr
c18b:
aligned:
    cmp     r2, #0x2
    blo     final
    orr     r1, r1, r1, lsl #0x8
    tst     r0, #0x2
    beq     word_aligned
    strh    r1, [r0], #0x2
    subs    r2, r2, #0x2
    beq       c19a
    b         c19b
c19a:
    bx    lr
c19b:
word_aligned:
    orr     r1, r1, r1, lsl #0x10
    bics    r3, r2, #0x3
    beq     check_half
    sub     r2, r2, r3
    add     ip, r3, r0
loop:
    str     r1, [r0], #0x4
    cmp     r0, ip
    blo     loop
check_half:
    tst     r2, #0x2
    bne       c20a
    b         c20b
c20a:
    strh    r1, [r0], #0x2
c20b:
final:
    tst     r2, #0x1
    beq       c21a
    b         c21b
c21a:
    bx    lr
c21b:
    ldrh    r3, [r0, #0x0]
    and     r3, r3, #0xff00
    and     r1, r1, #0xff
    orr     r1, r1, r3
    strh    r1, [r0, #0x0]
    bx      lr
}
#endif

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuCopyU8(register const void* src, register void* dest, register u32 count) {
    cmp     r2, #0x0
    beq       c22a
    b         c22b
c22a:
    bx    lr
c22b:
    tst     r1, #0x1
    beq     aligned
    ldrh    ip, [r1, #-0x1]
    and     ip, ip, #0xff
    tst     r0, #0x1
    bne       c23a
    b         c23b
c23a:
    ldrh    r3, [r0, #-0x1]
c23b:
    bne       c24a
    b         c24b
c24a:
    mov     r3, r3, lsr #0x8
c24b:
    beq       c25a
    b         c25b
c25a:
    ldrh    r3, [r0, #0x0]
c25b:
    orr     r3, ip, r3, lsl #0x8
    strh    r3, [r1, #-0x1]
    add     r0, r0, #0x1
    add     r1, r1, #0x1
    subs    r2, r2, #0x1
    beq       c26a
    b         c26b
c26a:
    bx    lr
c26b:
aligned:
    eor     ip, r1, r0
    tst     ip, #0x1
    beq     check_half_align
    bic     r0, r0, #0x1
    ldrh    ip, [r0], #0x2
    mov     r3, ip, lsr #0x8
    subs    r2, r2, #0x2
    blo     final_byte
loop1:
    ldrh    ip, [r0], #0x2
    orr     ip, r3, ip, lsl #0x8
    strh    ip, [r1], #0x2
    mov     r3, ip, lsr #0x10
    subs    r2, r2, #0x2
    bhs     loop1
final_byte:
    tst     r2, #0x1
    beq       c27a
    b         c27b
c27a:
    bx    lr
c27b:
    ldrh    ip, [r1, #0x0]
    and     ip, ip, #0xff00
    orr     ip, ip, r3
    strh    ip, [r1, #0x0]
    bx      lr
check_half_align:
    tst     ip, #0x2
    beq     check_word_align
    bics    r3, r2, #0x1
    beq     final
    sub     r2, r2, r3
    add     ip, r3, r1
loop2:
    ldrh    r3, [r0], #0x2
    strh    r3, [r1], #0x2
    cmp     r1, ip
    blo     loop2
    b       final
check_word_align:
    cmp     r2, #0x2
    blo     final
    tst     r1, #0x2
    beq     word_aligned
    ldrh    r3, [r0], #0x2
    strh    r3, [r1], #0x2
    subs    r2, r2, #0x2
    beq       c28a
    b         c28b
c28a:
    bx    lr
c28b:
word_aligned:
    bics    r3, r2, #0x3
    beq     check_half
    sub     r2, r2, r3
    add     ip, r3, r1
loop3:
    ldr     r3, [r0], #0x4
    str     r3, [r1], #0x4
    cmp     r1, ip
    blo     loop3
check_half:
    tst     r2, #0x2
    bne       c29a
    b         c29b
c29a:
    ldrh    r3, [r0], #0x2
c29b:
    bne       c30a
    b         c30b
c30a:
    strh    r3, [r1], #0x2
c30b:
final:
    tst     r2, #0x1
    beq       c31a
    b         c31b
c31a:
    bx    lr
c31b:
    ldrh    r2, [r1, #0x0]
    ldrh    r0, [r0, #0x0]
    and     r2, r2, #0xff00
    and     r0, r0, #0xff
    orr     r0, r2, r0
    strh    r0, [r1, #0x0]
    bx      lr
}
#endif
// clang-format on

// clang-format off
#pragma thumb on
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MI_CpuClear24(register u32* dest) {
    mov    r1, #0x0
    mov    r2, #0x0
    mov    r3, #0x0
    stmia  r0!, {r1, r2, r3}
    stmia  r0!, {r1, r2, r3}
    stmia  r0!, {r1, r2, r3}
    bx     lr
}
#endif
#pragma thumb off

/* Atomically swaps value with *addr (swp), returns the old value. */
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm u32 func_02067b80(register u32 value, register u32* addr) {
    swp     r0, r0, [r1]
    bx      lr
}
#endif
// clang-format on
