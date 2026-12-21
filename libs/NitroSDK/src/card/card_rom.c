// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/card/card_rom.c, compiled as Thumb as in DQV
#define data_020c3c88 data_0209c20c  /* DQV's name (another data_020c3c88 exists in DQV) */
#include "card_internal.h"
#pragma thumb on

u32 func_020882ec(void);  /* os_protection.c: the DTCM's base (DQIV's func_020798c0) */

u32        data_0210c580;                     /* ROM base offset */
UnkCardRom data_0210c5a0 ATTRIBUTE_ALIGN(32); /* ROM read state */

#define REG_CARD_CNT_ADDR  0x040001A4
#define REG_CARD_DATA_ADDR 0x04100010
#define HW_ITCM           0x01FF8000
#define HW_ITCM_SIZE      0x8000
#define HW_DTCM_SIZE      0x4000

/* pointer to the card ROM header copy */
u8* data_020c3c88 = (u8*)0x027FFE00;

static inline u32 CARDi_GetRomControl(void) {
    return *(u32*)(data_020c3c88 + 0x60);
}

/* NitroSDK's CARDi_OnReadPageDirect: moves the request on by one page; FALSE when it is done */
static inline BOOL CARDi_NextPage(UnkCardRom* arg) {
    UnkCardCommon* p = &data_0210bf60;
    (void)arg;

    p->unk_01c += 0x200;
    p->unk_020 += 0x200;
    p->unk_024 -= 0x200;

    return (p->unk_024 > 0);
}

static inline void CARDi_ReadRomDone(void) {
    UnkCardCommon* const p = &data_0210bf60;
    func_0205e778(func_0205e214());
    p->unk_000->unk_00 = 0;
    CARDi_EndTask(p);
}

static inline u32 CARDi_GetSrcPage(void) {
    return data_0210bf60.unk_01c & ~0x1FF;
}

/* Copies what can be served from the page cache; returns TRUE if data remains. */
BOOL func_0205ddb8(UnkCardRom* rom) {
    UnkCardCommon* const p    = &data_0210bf60;
    const u32            page = CARDi_GetSrcPage();

    if (page == rom->unk_008) {
        const u32 offset = p->unk_01c - page;
        u32       len    = 0x200 - offset;
        if (len > p->unk_024) {
            len = p->unk_024;
        }
        MI_CpuCopyU8((u8*)rom->unk_020 + offset, (void*)p->unk_020, len);
        p->unk_01c += len;
        p->unk_020 += len;
        p->unk_024 -= len;
    }
    return p->unk_024 != 0;
}

/* Writes an 8-byte card command. */
void func_0205de44(u32 hi, u32 lo) {
    while (*(vu32*)REG_CARD_CNT_ADDR & 0x80000000) {
    }
    *(vu8*)0x040001A1 = 0xC0;
    *(vu8*)0x040001A8 = (u8)(hi >> 24);
    *(vu8*)0x040001A9 = (u8)(hi >> 16);
    *(vu8*)0x040001AA = (u8)(hi >> 8);
    *(vu8*)0x040001AB = (u8)(hi >> 0);
    *(vu8*)0x040001AC = (u8)(lo >> 24);
    *(vu8*)0x040001AD = (u8)(lo >> 16);
    *(vu8*)0x040001AE = (u8)(lo >> 8);
    *(vu8*)0x040001AF = (u8)(lo >> 0);
}

#ifdef DQ5_PC
void PC_CardReadDone(void) {
    CARDi_ReadRomDone();
}
#endif

/* Starts the DMA read of one page. */
void func_0205dea4(void) {
    UnkCardCommon* const p   = &data_0210bf60;
    UnkCardRom* const    rom = &data_0210c5a0;

    func_02067d60(p->unk_028, (void*)REG_CARD_DATA_ADDR, (void*)p->unk_020, 0x200);
    {
        u32 src = p->unk_01c;
        func_0205de44(0xB7000000 | (src >> 8), src << 24);
    }
    *(vu32*)REG_CARD_CNT_ADDR = rom->unk_004;
}

/* Card DMA interrupt handler. */
void func_0205def8(void) {
    UnkCardRom* const    p = &data_0210c5a0;
    UnkCardCommon* const c = &data_0210bf60;

    func_020673ec(c->unk_028);
    if (!CARDi_NextPage(p)) {
        func_02077680(0x80000);
        func_020776b0(0x80000);
        CARDi_ReadRomDone();
    } else {
        func_0205dea4();
    }
}

/* NitroSDK's (card_rom.h): whether the buffer reaches into the ITCM or the DTCM */
static inline BOOL CARDi_IsInTcm(u32 buf, u32 len) {
    const u32 i = HW_ITCM;
    const u32 d = func_020882ec();
    return ((i < buf + len) && (i + HW_ITCM_SIZE > buf)) || ((d < buf + len) && (d + HW_DTCM_SIZE > buf));
}

/* Starts a DMA transfer if the request allows it. */
BOOL func_0205dfc8(UnkCardRom* rom) {
    UnkCardCommon* const c   = &data_0210bf60;
    const u32            dst = c->unk_020;
    u32                  len = c->unk_024;

    const BOOL is_async = !(dst & 31) && (c->unk_028 <= 3) && !CARDi_IsInTcm(dst, len) &&
                          !((c->unk_01c | len) & 0x1FF) && (len > 0);
    rom->unk_004 = (CARDi_GetRomControl() & ~0x07000000) | 0xA1000000;
    if (is_async) {
        ENTER_CRITICAL_SECTION();
        /* DQV: past a size the whole caches are flushed instead (newer NitroSDK) */
        if (len < c->unk_118[0]) {
            IC_InvalidateRange((void*)dst, len);
        } else {
            IC_InvalidateAll();
        }
        if (len < c->unk_118[1]) {
            u32 pos = dst;
            u32 mod = (dst & (0x20 - 1));
            if (mod) {
                pos -= mod;
                DC_CleanRange((void*)(pos), 0x20);
                DC_CleanRange((void*)(pos + len), 0x20);
                len += 0x20;
            }
            DC_InvalidateRange((void*)pos, len);
            DC_DrainWriteBuffer();
        } else {
            DC_PurgeAll();
        }
        OS_SetIrqFunction(0x80000, func_0205def8);
        func_020776b0(0x80000);
        OS_EnableIrqMask(0x80000);
        LEAVE_CRITICAL_SECTION();
        func_0205dea4();
    }
    return is_async;
}

/* Reads the request with the CPU, page by page. */
void func_0205e12c(UnkCardRom* rom) {
    UnkCardCommon* const c = &data_0210bf60;

    for (;;) {
        const u32 len = 0x200;
        u32       src = c->unk_01c & ~0x1FF;
        u32       dst;

        if ((src != c->unk_01c) || ((c->unk_020 & 3) != 0) || (c->unk_024 < len)) {
            dst          = (u32)rom->unk_020;
            rom->unk_008 = src;
        } else {
            dst = c->unk_020;
        }
        func_0205de44(0xB7000000 | (src >> 8), src << 24);
        {
            u32 pos = 0;
            *(vu32*)REG_CARD_CNT_ADDR = rom->unk_004;
            for (;;) {
                const u32 ctrl = *(vu32*)REG_CARD_CNT_ADDR;
                if ((ctrl & 0x800000) != 0) {
                    u32 data = *(vu32*)REG_CARD_DATA_ADDR;
                    if (pos * sizeof(u32) < len) {
                        ((u32*)dst)[pos++] = data;
                    }
                }
                if (!(ctrl & 0x80000000)) {
                    break;
                }
            }
        }
        if (dst == c->unk_020) {
            if (!CARDi_NextPage(rom)) {
                break;
            }
        } else {
            if (!func_0205ddb8(rom)) {
                break;
            }
        }
    }
}

/* Reads the card ID. */
u32 func_0205e214(void) {
#ifdef DQ5_PC  // the card's ID (pc/host: the one the boot left in the system area)
    return *(u32*)0x027FFC00;
#endif
    func_0205de44(0xB8000000, 0);
    *(vu32*)REG_CARD_CNT_ADDR = ((CARDi_GetRomControl() & ~0x07000000) | 0xA7000000) & ~0x1FFF;
    while (!(*(vu32*)REG_CARD_CNT_ADDR & 0x800000)) {
    }
    return *(vu32*)REG_CARD_DATA_ADDR;
}

/* Card thread task for CPU reads. */
void func_0205e270(UnkCardCommon* common) {
    UnkCardRom* const rom = &data_0210c5a0;
    if (func_0205ddb8(rom)) {
        rom->unk_000(rom);
    }
    CARDi_ReadRomDone();
}

void CARDi_ReadRom(u32 dma, const void* src, void* dst, u32 len, UnkCardCallback callback, void* arg, BOOL async) {
    UnkCardRom* const    rom = &data_0210c5a0;
    UnkCardCommon* const p   = &data_0210bf60;

    func_02070c54();  /* DQV: card_common.c (DQIV-DECOMP: func_0205d61c) */
    CARDi_WaitAndLock(p, callback, arg);
    p->unk_028 = dma;
    p->unk_01c = (u32)src + data_0210c580;  /* DQV: this order */
    p->unk_020 = (u32)dst;
    p->unk_024 = len;
#ifdef DQ5_PC  // the PC reads the ROM at once; an asynchronous read ends as an interrupt would end it
    PC_CardReadRom(p->unk_01c, (void*)p->unk_020, p->unk_024);
    p->unk_01c += len;
    p->unk_020 += len;
    p->unk_024 = 0;
    if (async) {
        PC_IrqDefer(PC_CardReadDone);
    } else {
        PC_CardReadDone();
    }
    return;
#endif
    if (dma <= 3) {
        func_020673ec(dma);
    }
    if (func_0205dfc8(rom)) {
        if (!async) {
            func_0205e464();
        }
    } else if (async) {
        func_02070a90(func_0205e270);  /* DQV: card_common.c (DQIV-DECOMP: func_0205d3bc) */
    } else {
        p->unk_104 = OS_GetCurrentThread();
        func_0205e270(p);
    }
}

void CARD_Init(void) {
    UnkCardCommon* const p = &data_0210bf60;

    if (p->unk_114 == 0) {
        p->unk_114           = 1;
        p->unk_024           = 0;
        p->unk_020           = 0;
        p->unk_01c           = 0;
        p->unk_028           = (u32)-1;
        p->unk_038           = NULL;
        p->unk_03c           = NULL;
        data_0210c580 = 0;
        func_02070b7c();  /* DQV: card_common.c (DQIV-DECOMP: func_0205d508) */
        data_0210c5a0.unk_000 = (void (*)(UnkCardRom*))func_0205e470();
        func_0205e65c();
    }
}

BOOL func_0205e464(void) {
    return func_0205d644();
}

void* func_0205e470(void) {
    return (void*)func_0205e12c;
}
#pragma thumb reset
