// PC host: what the DS's CPU and its close hardware did for the game:
// the interrupt flags and their servicing, thread contexts as fibers, DMA,
// the divider and square root unit, and the clock.
#include "pc_host.h"
#include "pc_plat.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <deque>
#include <unordered_map>

extern "C" {
int g_PcHoldSwitch;  // the SDK's thread switch after an interrupt waits (os_pc.c)
pc_u32 g_PcCpsr = 0x1F;  // system mode, interrupts on (as crt0 leaves them)
void func_01ff80b4(void);  // the SDK's IRQ handler (pc/sdk/os_pc.c)
void func_01ff811c(void);  // its thread switch
}

namespace pccpu {
namespace {

constexpr u32 IME = 0x04000208, IE = 0x04000210, IF = 0x04000214;
int g_irq_depth;
std::deque<void (*)()> g_deferred;
u64 g_frame_cycles;     // cycles at the last frame boundary
u64 g_max_cycles;       // the most a read gave
u64 g_frame_ticks;  // the host's counter at the last frame boundary

bool pending() {
    return pcmem::reg32(IME) & 1 && (pcmem::reg32(IE) & pcmem::reg32(IF));
}

// ---- contexts (fibers)
struct Ctx {
    void* fiber = nullptr;      // where the context runs
    void (*func)(void*) = nullptr;
    bool fresh = false;         // starts at func (OS_InitContext) on its next load
};
std::unordered_map<u32, Ctx> g_ctx;
void* g_main_fiber;
std::vector<void*> g_dead;  // fibers of contexts set up anew (deleted from another fiber)

struct Start {
    void (*func)(void*);
    u32 arg, lr;
};

void fiber_main(void* p) {
    Start s = *static_cast<Start*>(p);
    delete static_cast<Start*>(p);
    s.func(reinterpret_cast<void*>(static_cast<uintptr_t>(s.arg)));
    // returned: the context's lr (the SDK's thread exit)
    if (s.lr) reinterpret_cast<void (*)()>(static_cast<uintptr_t>(s.lr))();
    pc_fatal("a thread returned past its exit");
}

}  // namespace

void init() {
    g_main_fiber = pcplat::fiber_from_thread();
    g_frame_ticks = pcplat::ticks();
}

u64 cycles() {
    double s = static_cast<double>(pcplat::ticks() - g_frame_ticks) / static_cast<double>(pcplat::ticks_per_second());
    u64 c = g_frame_cycles + static_cast<u64>(s * 33513982.0);
    if (c > g_max_cycles) g_max_cycles = c;
    return c;
}

// the frame boundary: a frame later, or now when the frame took longer
// (the time stays monotonic; the line counter starts again at 192)
void add_cycles(u64 c) {
    g_frame_cycles += c;
    if (g_frame_cycles < g_max_cycles) g_frame_cycles = g_max_cycles;
    g_frame_ticks = pcplat::ticks();
}

}  // namespace pccpu

using namespace pccpu;

extern "C" {

void PC_IrqService(void) {
    if (g_irq_depth > 0 || (g_PcCpsr & 0x80)) return;
    for (;;) {
        bool any = false;
        if (!g_deferred.empty()) {
            void (*fn)() = g_deferred.front();
            g_deferred.pop_front();
            u32 saved = g_PcCpsr;
            g_irq_depth++;
            g_PcCpsr = (g_PcCpsr & ~0x1Fu) | 0x92;  // IRQ mode, interrupts off
            fn();
            g_PcCpsr = saved;
            g_irq_depth--;
            func_01ff811c();  // threads it woke
            any = true;
        }
        if (pending()) {
            u32 saved = g_PcCpsr;
            g_irq_depth++;
            g_PcCpsr = (g_PcCpsr & ~0x1Fu) | 0x92;
            func_01ff80b4();  // one interrupt, its handler, then the thread switch
            g_PcCpsr = saved;
            g_irq_depth--;
            any = true;
        }
        if (!any) break;
    }
}

void PC_IrqRaise(pc_u32 mask) {
    pcmem::reg32(IF) |= mask;
    PC_IrqService();
}

void PC_IrqDefer(void (*fn)(void)) {
    g_deferred.push_back(fn);
    PC_IrqService();
}

// The CPU halts until an interrupt: on the PC, time goes on to the next
// VBlank (the frame boundary), whose interrupt wakes the game
void PC_Halt(void) {
    if (!g_deferred.empty() || pending()) {
        PC_IrqService();
        return;
    }
    // the frame boundary: time to the VBlank, its interrupt's handlers (the
    // registers as the DS shows the next frame), the picture, then the
    // threads its handlers woke
    pcframe::begin();
    g_PcHoldSwitch = 1;
    PC_IrqService();
    g_PcHoldSwitch = 0;
    pcframe::end();
    func_01ff811c();
    PC_IrqService();
}

unsigned long long PC_BusCycles(void) { return cycles(); }

// The frame boundary is the VBlank's start (line 192); the lines go on with
// the frame's time (2130 bus cycles each), 263 a frame
unsigned short PC_VCount(void) {
    u64 c = cycles() - g_frame_cycles;
    u32 line = static_cast<u32>(192 + c / 2130) % 263;
    u16& dispstat = pcmem::reg16(0x04000004);
    dispstat = static_cast<u16>((dispstat & ~1u) | (line >= 192 && line < 262 ? 1 : 0));
    pcmem::reg16(0x04000006) = static_cast<u16>(line);
    return static_cast<unsigned short>(line);
}

// ---- thread contexts

void PC_CtxInit(void* context, void (*func)(void*), pc_u32 sp) {
    (void)sp;
    Ctx& c = g_ctx[static_cast<u32>(reinterpret_cast<uintptr_t>(context))];
    if (c.fiber && c.fiber != pcplat::fiber_current() && c.fiber != g_main_fiber) g_dead.push_back(c.fiber);
    c.fiber = nullptr;
    c.func = func;
    c.fresh = true;
}

int PC_CtxSave(void* context) {
    Ctx& c = g_ctx[static_cast<u32>(reinterpret_cast<uintptr_t>(context))];
    c.fiber = pcplat::fiber_current();
    c.fresh = false;
    return 0;
}

void PC_CtxLoad(void* context) {
    u32 key = static_cast<u32>(reinterpret_cast<uintptr_t>(context));
    Ctx& c = g_ctx[key];
    if (c.fresh) {
        const u32* ctx = static_cast<const u32*>(context);  // OSContext: cpsr, r0-r12, sp, lr, pc
        Start* s = new Start{c.func, ctx[1], ctx[15]};
        c.fiber = pcplat::fiber_create(2 * 1024 * 1024, fiber_main, s);
        c.fresh = false;
    }
    if (!c.fiber) pc_fatal("a thread context loaded before it was saved (%08x)", key);
    if (c.fiber == pcplat::fiber_current()) return;
    pcplat::fiber_switch(c.fiber);
    // back on this fiber: the fibers left behind can go
    while (!g_dead.empty()) {
        void* f = g_dead.back();
        g_dead.pop_back();
        if (f != pcplat::fiber_current()) pcplat::fiber_delete(f);
    }
}

// ---- the divider and the square root unit (computed when the result is read)

unsigned long long PC_DivResult(void) {
    u16 mode = pcmem::reg16(0x04000280) & 3;
    s64 num = mode == 0 ? static_cast<s64>(pcmem::at<s32>(0x04000290)) : pcmem::at<s64>(0x04000290);
    s64 den = mode == 1 || mode == 0 ? static_cast<s64>(pcmem::at<s32>(0x04000298)) : pcmem::at<s64>(0x04000298);
    s64 q, r;
    if (den == 0) {  // the hardware's: quotient -1 or 1 by the sign, remainder the numerator
        q = num < 0 ? 1 : -1;
        r = num;
        if (mode == 0) q = static_cast<s64>(static_cast<s32>(q)) ^ (0xFFFFFFFFLL << 32);
    } else if (num == INT64_MIN && den == -1) {
        q = num;
        r = 0;
    } else if (mode == 0 && static_cast<s32>(num) == INT32_MIN && den == -1) {
        q = static_cast<s64>(0x80000000u);
        r = 0;
    } else {
        q = num / den;
        r = num % den;
    }
    pcmem::at<s64>(0x040002A8) = r;
    return static_cast<u64>(q);
}

unsigned int PC_SqrtResult(void) {
    u16 mode = pcmem::reg16(0x040002B0) & 1;
    u64 v = mode ? pcmem::at<u64>(0x040002B8) : pcmem::at<u32>(0x040002B8);
    u64 r = 0, bit = 1ULL << 62;
    while (bit > v) bit >>= 2;
    while (bit) {
        if (v >= r + bit) {
            v -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return static_cast<u32>(r);
}

// ---- DMA: done at once (the game waits for the enable bit to clear)

void PC_DmaStart(pc_u32 ch) {
    u32 base = 0x040000B0 + ch * 12;
    u32 src = pcmem::reg32(base), dst = pcmem::reg32(base + 4), ctrl = pcmem::reg32(base + 8);
    if (!(ctrl & 0x80000000)) return;
    u32 timing = (ctrl >> 27) & 7, count = ctrl & 0x1FFFFF;
    bool wide = ctrl & 0x04000000;
    int dmode = (ctrl >> 21) & 3, smode = (ctrl >> 23) & 3;
    if (count == 0) count = 0x200000;
    u32 unit = wide ? 4 : 2;
    if (timing == 7 || dst == 0x04000400) {
        // geometry FIFO: the whole list at once
        if (src >= 0x02000000) PC_GxFifo(pcmem::ptr(src), wide ? count : count / 2);
    } else if (timing == 0 || timing == 5) {
        // immediately (5: the card's, never used for the ROM here)
        int ds = dmode == 0 || dmode == 3 ? 1 : dmode == 1 ? -1 : 0;
        int ss = smode == 0 ? 1 : smode == 1 ? -1 : 0;
        for (u32 i = 0; i < count; i++) {
            if (dst >= 0x068A4000 && dst < pcmem::OAM) {
                // past the DS's last VRAM bank (LCDC I ends at 0x068A4000): the
                // bus drops it; here it would be the PC's own memory
            } else if (wide) pcmem::at<u32>(dst) = pcmem::at<u32>(src);
            else pcmem::at<u16>(dst) = pcmem::at<u16>(src);
            src += ss * static_cast<int>(unit);
            dst += ds * static_cast<int>(unit);
        }
    } else {
        static int warned;
        if (warned++ < 8) pc_log("DMA %u with timing %u (ctrl %08x) not done", ch, timing, ctrl);
    }
    pcmem::reg32(base + 8) = ctrl & ~0x80000000u;
    if (ctrl & 0x40000000) PC_IrqRaise(1u << (8 + ch));
}

int PC_IsHostAddress(u32 address) {
    if (address < 0x08000000) return 0;  // the DS's own ranges
    return pcplat::is_host_address(address) ? 1 : 0;
}


}  // extern "C"
