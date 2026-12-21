// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/math/math.c; DQV adds a one-call MD5, and
// its quicksort has branches where DQIV's has conditional instructions (DQV's addresses in the names)
#include <nitro/types.h>

typedef s32 (*UnkCompareFunc)(void *a, void *b);

/* Number of set bits */
u8 func_0208a8dc(u32 x) {
    x = x - ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x + (x >> 4)) & 0x0f0f0f0f;
    x = x + (x >> 8);
    x = x + (x >> 16);
    return (u8)x;
}

typedef struct UnkMd5ContextDqv {  // 0x58 bytes on the stack: state 0x10, count 0x18, buffer to 0x58
    u8 data[0x58];
} UnkMd5ContextDqv;
void MATH_MD5Init(UnkMd5ContextDqv* context);                                // MATH_MD5Init (math_md5.c)
void MATH_MD5Update(UnkMd5ContextDqv* context, const void* data, u32 len);     // MATH_MD5Update
void MATH_MD5GetHash(void* digest, UnkMd5ContextDqv* context);                  // MATH_MD5GetHash

/* DQV: the MD5 of a buffer in one call (MATH_CalcMD5) */
void MATH_CalcMD5(void* digest, const void* data, u32 len) {
    UnkMd5ContextDqv context;
    MATH_MD5Init(&context);
    MATH_MD5Update(&context, data, len);
    MATH_MD5GetHash(digest, &context);
}

/* Non-recursive quicksort of num elements of the given size (explicit range stack; uses stackBuf or allocates
   it on the stack when NULL) */
// clang-format off
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void MATH_QSort(register void *head, register u32 num, register u32 size, register UnkCompareFunc compare, void *stackBuf) {
    stmdb   sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    cmp     r1, #1
    ble     @end
    ldr     r4, [sp, #0x24]
    mov     r11, r3
    mov     r8, r2
    cmp     r4, #0
    bne     @have_stack
    clz     r2, r1
    rsb     r2, r2, #0x20
    mov     r2, r2, lsl #3
    sub     sp, sp, r2
    mov     r4, sp
    str     r2, [sp, #-4]!
@have_stack:
    sub     r1, r1, #1
    mla     r1, r1, r8, r0
    mov     r5, r4
    str     r0, [r4], #4
    str     r1, [r4], #4
    clz     r2, r8
    rsb     r2, r2, #0x20
    str     r2, [sp, #-4]!
@pop_range:
    cmp     r4, r5
    beq     @done
    ldr     r7, [r4, #-4]
    ldr     r6, [r4, #-8]!
    sub     r2, r7, r6
    cmp     r2, r8
    bne     @partition
    mov     r0, r6
    mov     r1, r7
    blx     r11
    cmp     r0, #0
    ble     @pop_range
    mov     r0, r8
    tst     r0, #3
    beq     @swap2_words
@swap2_bytes:
    ldrb    r1, [r6]
    subs    r0, r0, #1
    swpb    r1, r1, [r7]
    add     r7, r7, #1
    strb    r1, [r6], #1
    bne     @swap2_bytes
    b       @pop_range
@swap2_words:
    ldr     r1, [r6]
    subs    r0, r0, #4
    swp     r1, r1, [r7]
    add     r7, r7, #4
    str     r1, [r6], #4
    bne     @swap2_words
    b       @pop_range
@partition:
    ldr     r3, [sp]
    sub     r2, r7, r6
    mov     r2, r2, lsr r3
    mla     r2, r2, r8, r6
    mov     r3, r6
    mov     r0, r8
    mov     r2, r2
    tst     r0, #3
    beq     @swapm_words
@swapm_bytes:
    ldrb    r1, [r2]
    subs    r0, r0, #1
    swpb    r1, r1, [r3]
    add     r3, r3, #1
    strb    r1, [r2], #1
    bne     @swapm_bytes
    b       @scan_init
@swapm_words:
    ldr     r1, [r2]
    subs    r0, r0, #4
    swp     r1, r1, [r3]
    add     r3, r3, #4
    str     r1, [r2], #4
    bne     @swapm_words
@scan_init:
    mov     r9, r6
    mov     r10, r7
    add     r9, r9, r8
@scan_left:
    cmp     r9, r7
    bge     @scan_right
    mov     r1, r6
    mov     r0, r9
    blx     r11
    cmp     r0, #0
    blt      @c0
    b       @d0
@c0:
    add     r9, r9, r8
@d0:
    blt     @scan_left
@scan_right:
    mov     r1, r6
    mov     r0, r10
    blx     r11
    cmp     r0, #0
    bgt      @c1
    b       @d1
@c1:
    sub     r10, r10, r8
@d1:
    bgt     @scan_right
    cmp     r9, r10
    bge     @place_pivot
    mov     r2, r9
    mov     r3, r10
    mov     r0, r8
    tst     r0, #3
    beq     @swaplr_words
@swaplr_bytes:
    ldrb    r1, [r2]
    subs    r0, r0, #1
    swpb    r1, r1, [r3]
    add     r3, r3, #1
    strb    r1, [r2], #1
    bne     @swaplr_bytes
    b       @next_scan
@swaplr_words:
    ldr     r1, [r2]
    subs    r0, r0, #4
    swp     r1, r1, [r3]
    add     r3, r3, #4
    str     r1, [r2], #4
    bne     @swaplr_words
@next_scan:
    add     r9, r9, r8
    sub     r10, r10, r8
    cmp     r9, r10
    ble     @scan_left
@place_pivot:
    mov     r2, r6
    mov     r3, r10
    mov     r0, r8
    tst     r0, #3
    beq     @swapp_words
@swapp_bytes:
    ldrb    r1, [r2]
    subs    r0, r0, #1
    swpb    r1, r1, [r3]
    add     r3, r3, #1
    strb    r1, [r2], #1
    bne     @swapp_bytes
    b       @push_ranges
@swapp_words:
    ldr     r1, [r2]
    subs    r0, r0, #4
    swp     r1, r1, [r3]
    add     r3, r3, #4
    str     r1, [r2], #4
    bne     @swapp_words
@push_ranges:
    sub     r2, r10, r6
    sub     r3, r7, r10
    cmp     r2, r3
    ble     @push_right_first
    sub     r2, r10, r8
    cmp     r6, r2
    blt      @c2
    b       @d2
@c2:
    str     r6, [r4], #4
@d2:
    blt      @c3
    b       @d3
@c3:
    str     r2, [r4], #4
@d3:
    add     r2, r10, r8
    cmp     r2, r7
    blt      @c4
    b       @d4
@c4:
    str     r2, [r4], #4
@d4:
    blt      @c5
    b       @d5
@c5:
    str     r7, [r4], #4
@d5:
    b       @pop_range
@push_right_first:
    add     r2, r10, r8
    cmp     r2, r7
    blt      @c6
    b       @d6
@c6:
    str     r2, [r4], #4
@d6:
    blt      @c7
    b       @d7
@c7:
    str     r7, [r4], #4
@d7:
    sub     r2, r10, r8
    cmp     r6, r2
    blt      @c8
    b       @d8
@c8:
    str     r6, [r4], #4
@d8:
    blt      @c9
    b       @d9
@c9:
    str     r2, [r4], #4
@d9:
    b       @pop_range
@done:
    add     sp, sp, #4
    sub     r4, r4, #4
    cmp     r4, sp
    beq      @c10
    b       @d10
@c10:
    ldr     r0, [sp]
@d10:
    beq      @c11
    b       @d11
@c11:
    add     r0, r0, #4
@d11:
    beq      @c12
    b       @d12
@c12:
    add     sp, sp, r0
@d12:
@end:
    ldmia   sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    bx      lr
}
#endif
// clang-format on
