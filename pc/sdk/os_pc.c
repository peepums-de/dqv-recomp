// PC build: the SDK's CPU-level functions (ARM assembly in libs/NitroSDK/src/os/
// cpustat.c, cache.c, os_protection.c, os_exception.c, os_spinlock.c,
// os_terminate.c, os_vramexclusive.c, init.c, os_context.c,
// os_irqhandler.c and cp/cp_context.c). The CPU's interrupt and mode bits are
// kept in g_PcCpsr; caches and the protection unit have nothing to do on the
// PC; thread contexts are the host's fibers (pc/host/cpu.cpp).
#include <nitro/types.h>
#include <nitro/os/thread.h>
#include <nitro/os/interrupt.h>
#include "pc_platform.h"

#define CPSR_I 0x80
#define CPSR_F 0x40
#define REG32(a) (*(volatile u32*)(a))
#define REG16(a) (*(volatile u16*)(a))

// ---- cpustat.c

u32 OS_EnableIRQ(void) {
    u32 old = g_PcCpsr & CPSR_I;
    g_PcCpsr &= ~CPSR_I;
    if (old) {
        PC_IrqService();
    }
    return old;
}

u32 OS_DisableIRQ(void) {
    u32 old = g_PcCpsr & CPSR_I;
    g_PcCpsr |= CPSR_I;
    return old;
}

u32 OS_RestoreIRQ(u32 irq_flag) {
    u32 old = g_PcCpsr & CPSR_I;
    g_PcCpsr = (g_PcCpsr & ~CPSR_I) | (irq_flag & CPSR_I);
    if (old && !(g_PcCpsr & CPSR_I)) {
        PC_IrqService();
    }
    return old;
}

u32 OS_DisableFIQ(void) {
    u32 old = g_PcCpsr & CPSR_F;
    g_PcCpsr |= CPSR_F;
    return old;
}

u32 OS_RestoreFIQ(u32 fiq_flag) {
    u32 old = g_PcCpsr & CPSR_F;
    g_PcCpsr = (g_PcCpsr & ~CPSR_F) | (fiq_flag & CPSR_F);
    return old;
}

u32 OS_GetIRQFlag(void) {
    return g_PcCpsr & CPSR_I;
}

u32 OS_GetCPUMode(void) {
    return g_PcCpsr & 0x1F;
}

void OS_Delay(u32 count) {
    (void)count;  // a busy loop of count/4 iterations on the DS
}

// ---- cache.c: no caches to keep coherent on the PC

void DC_CleanAll(void) {}
void DC_PurgeAll(void) {}
void DC_InvalidateRange(void* addr, u32 count) { (void)addr; (void)count; }
void DC_CleanRange(const void* addr, u32 count) { (void)addr; (void)count; }
void DC_PurgeRange(const void* addr, u32 count) { (void)addr; (void)count; }
void DC_DrainWriteBuffer(void) {}
void IC_InvalidateAll(void) {}
void IC_InvalidateRange(void* addr, u32 count) { (void)addr; (void)count; }

// ---- os_protection.c: no protection unit

u32 func_020882ec(void) {  // the DTCM's base (CP15 c9)
    return 0x027E0000;
}
void func_02088320(u32 clearBits, u32 setBits) { (void)clearBits; (void)setBits; }
void func_02088334(u32 param) { (void)param; }
void func_0208833c(u32 param) { (void)param; }

// ---- os_exception.c: the exception vectors (no ARM exceptions on the PC)

void func_02088390(void) {}

// ---- os_spinlock.c

s32 func_02077928(u16 lockID);
s32 func_02077948(u16 lockID) {  // DQV: a stub to func_02077928
    return func_02077928(lockID);
}

// Takes a free lock ID from the system area's two bitmaps (0x027FFFB0)
s32 OS_GetLockID(void) {
    u32* words = (u32*)0x027FFFB0;
    int w;
    for (w = 0; w < 2; w++) {
        u32 v = words[w];
        if (v != 0) {
            u32 bit = (u32)__builtin_clz(v);
            words[w] = v & ~(0x80000000u >> bit);
            return (s32)((w == 0 ? 0x40 : 0x60) + bit);
        }
    }
    return -3;  // OS_LOCK_ID_ERROR
}

// ---- os_terminate.c

void OS_Halt(void) {
    PC_Halt();
}

// ---- os_vramexclusive.c

u32 func_02088820(u32 value) {  // count leading zeros
    return value ? (u32)__builtin_clz(value) : 32;
}

// ---- init.c: waits for the display's line 0 with interrupts masked (nothing to wait for here)

void func_02087e8c(void) {}

// ---- os_context.c

void func_020879c4(OSContext* context, void (*func)(void*), void* sp) {  // OS_InitContext
    u32 i;
    context->cpsr = 0x1F;  // system mode, interrupts on
    for (i = 0; i < 13; i++) {
        context->r[i] = 0;
    }
    context->sp = (u32)sp - 4;
    context->lr = 0;
    context->pc = (u32)func + 4;
    PC_CtxInit(context, func, (u32)sp);
}

typedef struct UnkCPContext UnkCPContext;
void CP_SaveContext(UnkCPContext* context);
void CPi_RestoreContext(const UnkCPContext* context);

// (as the SDK's: the divider's state goes with the context, at +0x48)
BOOL OS_SaveContext(OSContext* context) {
    CP_SaveContext((UnkCPContext*)((u8*)context + 0x48));
    context->cpsr = g_PcCpsr;  // the thread's interrupt bits and mode go with it
    PC_CtxSave(context);
    return 0;
}

void OS_LoadContext(OSContext* context) {
    u32 saved = g_PcCpsr;
    CPi_RestoreContext((const UnkCPContext*)((u8*)context + 0x48));
    g_PcCpsr = context->cpsr;
    PC_CtxLoad(context);
    // back in this thread (its context was loaded by another): its bits are set
    (void)saved;
}

// ---- cp_context.c: the divider and square root unit's registers, saved
// and restored with a thread's context

struct UnkCPContext {
    u32 div_numer[2];
    u32 div_denom[2];
    u32 sqrt_param[2];
    u16 div_mode;
    u16 sqrt_mode;
};

void CP_SaveContext(UnkCPContext* context) {
    context->div_numer[0] = REG32(0x04000290);
    context->div_numer[1] = REG32(0x04000294);
    context->div_denom[0] = REG32(0x04000298);
    context->div_denom[1] = REG32(0x0400029C);
    context->sqrt_param[0] = REG32(0x040002B8);
    context->sqrt_param[1] = REG32(0x040002BC);
    context->div_mode = REG16(0x04000280) & 3;
    context->sqrt_mode = REG16(0x040002B0) & 1;
}

void CPi_RestoreContext(const UnkCPContext* context) {
    REG32(0x04000290) = context->div_numer[0];
    REG32(0x04000294) = context->div_numer[1];
    REG32(0x04000298) = context->div_denom[0];
    REG32(0x0400029C) = context->div_denom[1];
    REG16(0x04000280) = context->div_mode;
    REG16(0x040002B0) = context->sqrt_mode;
    REG32(0x040002B8) = context->sqrt_param[0];
    REG32(0x040002BC) = context->sqrt_param[1];
    /* (the divider's and square root's results are computed when read) */
}

// ---- os_irqhandler.c

typedef void (*PcIrqFunction)(void);
extern PcIrqFunction data_027e0000[];  // the IRQ table (DTCM)
extern OSThreadQueue data_027e0060;    // threads waiting for an interrupt (OS_WaitIrq)
void func_01ff811c(void);
extern int g_PcHoldSwitch;

// The SDK's IRQ handler: the lowest requested and enabled interrupt, acknowledged, its function
void func_01ff80b4(void) {
    u32 bits, bit;
    int n;

    if (REG32(0x04000208) == 0) {
        return;
    }
    bits = REG32(0x04000210) & REG32(0x04000214);
    if (bits == 0) {
        return;
    }
    n = __builtin_ctz(bits);
    bit = 1u << n;
    REG32(0x04000214) &= ~bit;
    if (data_027e0000[n] != NULL) {
        data_027e0000[n]();
    }
    func_01ff811c();
}

// After an interrupt: the threads waiting for one are ready; when the
// scheduler was asked meanwhile, the highest ready thread runs
void func_01ff811c(void) {
    OSThread* t = data_027e0060.head;
    OSThread* next;
    OSThread* current;

    if (t != NULL) {
        while (t != NULL) {
            OSThread* following = t->list.next;
            t->state = 1;  // ready
            t->queue = NULL;
            t->list.prev = NULL;
            t->list.next = NULL;
            t = following;
        }
        data_027e0060.head = NULL;
        data_027e0060.tail = NULL;
        ThreadInfo.isSchedulerWaiting = 1;
    }
    if (ThreadInfo.isSchedulerWaiting == 0 || g_PcHoldSwitch) {
        return;  // (held: the PC's frame boundary switches after its picture)
    }
    ThreadInfo.isSchedulerWaiting = 0;

    next = ThreadInfo.list;
    while (next != NULL && next->state != 1) {
        next = next->next;
    }
    current = ThreadInfo.current;
    if (next == NULL || next == current) {
        return;
    }
    if (ThreadInfo.callback != NULL) {
        ThreadInfo.callback(current, next);
    }
    ThreadInfo.current = next;
    if (OS_SaveContext(&current->context)) {
        return;
    }
    OS_LoadContext(&next->context);
}

// ---- crt0.c: a marker the card library calls (the startup code's empty function)

void func_02000b60(const char* marker) {
    (void)marker;
}
