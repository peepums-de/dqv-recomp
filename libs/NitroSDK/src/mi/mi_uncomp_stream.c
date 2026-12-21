// Dragon Quest V: NitroSDK's streaming LZ77 decompression (the streaming
// counterparts of the one-shot functions in mi_uncomp.c). DQV's reader is
// the extended LZ format, and the SDK wrote it in ARM assembly (it writes
// bytes through swpb), so it is kept as asm here.
#include <nitro/types.h>

typedef struct {
    u32 type : 4;
    u32 size : 28;
} LZHeader;

typedef struct {
    u8* destp;      // 0x00
    s32 destCount;  // 0x04
    u32 tag;        // 0x08
    u16 unk_0c;     // 0x0c
    u8 unk_0e;      // 0x0e
    u8 bitstream;   // 0x0f
    u8 bitcount;    // 0x10
    u8 state;       // 0x11
    u8 flag;        // 0x12
} UncompContextLZ;

#pragma thumb on
void func_020708d4(UncompContextLZ* context, void* dest, const u32* header) {
    context->destp = (u8*)dest;
    context->destCount = *header >> 8;
    context->bitstream = 0;
    context->bitcount = 0;
    context->tag = 0;
    context->state = 3;
    context->unk_0c = 0;
    context->unk_0e = 0;
    context->flag = ((const LZHeader*)header)->type != 0;
}
#pragma thumb reset

#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_020708fc(register UncompContextLZ* context, register const u8* src, register s32 size) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11}
    ldr r3, [r0, #0x0]
    ldr r4, [r0, #0x4]
    ldrb r5, [r0, #0xf]
    ldrb r6, [r0, #0x10]
    ldr r7, [r0, #0x8]
    ldrb r8, [r0, #0x11]
    ldrb r11, [r0, #0x12]
_loop:
    cmp r4, #0x0
    ble _end
    cmp r6, #0x0
    beq _refill
_inner:
    cmp r2, #0x0
    beq _end
    tst r5, #0x80
    bne _backref
    ldrb r9, [r1], #0x1
    sub r4, r4, #0x1
    sub r2, r2, #0x1
    swpb r9, r9, [r3]
    add r3, r3, #0x1
    b _nextbit
_backref:
    cmp r8, #0x0
    beq _havelen
    cmp r11, #0x1
    bne _flag0
    subs r8, r8, #0x1
    beq _st0
    cmp r8, #0x1
    beq _st1
    ldrb r7, [r1], #0x1
    tst r7, #0xe0
    beq _ext_short
    add r7, r7, #0x10
    mov r8, #0x0
    b _after_e8
_ext_short:
    mov r10, #0x110
    tst r7, #0x10
    beq _ext_8
    and r7, r7, #0xf
    add r10, r10, #0x1000
    add r7, r10, r7, lsl #0x10
    b _after_d0
_ext_8:
    and r7, r7, #0xf
    add r7, r10, r7, lsl #0x8
    mov r8, #0x1
    b _after_d0
_st1:
    ldrb r10, [r1], #0x1
    add r7, r7, r10, lsl #0x8
    b _after_d0
_st0:
    ldrb r10, [r1], #0x1
    add r7, r7, r10
    b _after_e8
_after_d0:
    subs r2, r2, #0x1
    beq _end
    b _backref
_flag0:
    ldrb r7, [r1], #0x1
    add r7, r7, #0x30
    mov r8, #0x0
_after_e8:
    subs r2, r2, #0x1
    beq _end
_havelen:
    and r9, r7, #0xf
    mov r10, r9, lsl #0x8
    ldrb r9, [r1], #0x1
    mov r8, #0x3
    sub r2, r2, #0x1
    orr r9, r9, r10
    add r9, r9, #0x1
    movs r7, r7, asr #0x4
    beq _nextbit
_copy:
    ldrb r10, [r3, -r9]
    sub r4, r4, #0x1
    swpb r10, r10, [r3]
    add r3, r3, #0x1
    subs r7, r7, #0x1
    bgt _copy
_nextbit:
    cmp r4, #0x0
    beq _end
    mov r5, r5, lsl #0x1
    subs r6, r6, #0x1
    bne _inner
_refill:
    cmp r2, #0x0
    beq _end
    ldrb r5, [r1], #0x1
    mov r6, #0x8
    sub r2, r2, #0x1
    b _loop
_end:
    str r3, [r0, #0x0]
    str r4, [r0, #0x4]
    strb r5, [r0, #0xf]
    strb r6, [r0, #0x10]
    str r7, [r0, #0x8]
    strb r8, [r0, #0x11]
    strb r11, [r0, #0x12]
    mov r0, r4
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11}
    bx lr
}
#endif
