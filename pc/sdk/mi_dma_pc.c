// PC build: libs/NitroSDK/src/mi/mi_dma_itcm.c (left out of the PC build):
// the four functions that start a DMA channel write its registers, then the
// PC does the transfer (pc/host: PC_DmaStart). The DS's channel 0 errata
// workaround (a dummy transfer after the start) has no meaning here.
#include <nitro/types.h>
#include "pc_platform.h"

void PC_DmaStart(u32 dmaNo);

static void start(u32 dmaNo, volatile const void* src, void* dest, u32 ctrl) {
    vu32* p = (vu32*)(0x040000b0 + dmaNo * 12);
    p[0] = (u32)src;
    p[1] = (u32)dest;
    p[2] = ctrl;
    PC_DmaStart(dmaNo);
}

void func_01ff8000(u32 dmaNo, const void* src, void* dest, u32 ctrl) { start(dmaNo, src, dest, ctrl); }
void func_01ff8028(u32 dmaNo, const void* src, void* dest, u32 ctrl) { start(dmaNo, src, dest, ctrl); }
void func_01ff8068(u32 dmaNo, volatile const void* src, void* dest, u32 ctrl) { start(dmaNo, src, dest, ctrl); }
void func_01ff8080(u32 dmaNo, volatile const void* src, void* dest, u32 ctrl) { start(dmaNo, src, dest, ctrl); }
