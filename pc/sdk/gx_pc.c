// PC build: the geometry FIFO writers that were ARM assembly
// (libs/NitroSDK/src/gx/gx_sendfifo.c, g3x.c): command words go to the PC's
// geometry engine (pc_platform.h).
#include <nitro/types.h>
#include "pc_platform.h"

// 12 words (a 4x3 matrix after its command) to the FIFO
void func_02066dcc(const void* src, volatile void* fifo) {
    (void)fifo;
    PC_GxFifo(src, 12);
}

// 16 words (a 4x4 matrix) to the FIFO
void func_02077330(const void* src, volatile void* fifo) {
    (void)fifo;
    PC_GxFifo(src, 16);
}

// 128 zero words: ends whatever command the FIFO was in
void func_02065570(volatile void* fifo) {
    static const u32 zeros[128];
    (void)fifo;
    PC_GxFifo(zeros, 128);
}
