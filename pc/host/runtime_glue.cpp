// PC host: what the Thor runtime's shared files (runtime/src, see
// tools/configure_pc.py RUNTIME_SHARED) take from the rest of the Thor
// runtime, on the PC.
#include "pc_host.h"
#include "pc_hooks.h"
#include "pc_vram.h"

#include "pc_plat.h"
#include "rt.h"


#include <cstdarg>
#include <cstdio>
#include <cstring>

void rt_log(const char* fmt, ...) {
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    pc_log("%s", buf);
}

void rt_fatal(const char* fmt, ...) {
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    pc_fatal("%s", buf);
}

// The data folder as the runtime's narrow (fopen) paths take it: its short
// name, so a folder with non-ASCII characters still works (as ra_pc.cpp
// does for the ROM); the long name where the volume keeps no short names
std::string rt_dir() {
    static std::string s_dir;
    if (s_dir.empty()) s_dir = pcplat::narrow_path(pc_data_dir());
    return s_dir;
}

// ------------------------------------------------------------------ hooks
// A handler's return value: its resume pc (the low word; hooks_pc.cpp tells
// "back to the caller" from "run the original" by it) and the IRQ flag
// (nothing to do on the PC: interrupts come at the frame boundary). The
// native sound driver's PXI hook (snd_native.cpp, called by arm7.cpp) ignores it.
namespace os {
u64 resume(u32 pc, bool service) { return static_cast<u64>(service) << 32 | pc; }

// The handlers' scratch "under the game's stack" (strings, angles, stack
// arguments for dq_call_game): the game's own stacks are the fibers', so a
// buffer of the host's (32-bit addresses, as every pointer here). On the Thor
// a nested handler's sp is below its caller's; here each nesting level of
// hooks (pchooks::depth) gets its own 2 KB (the handlers use up to 0x200
// below the sp they get).
u32 game_sp() {
    constexpr u32 LEVEL = 0x800, LEVELS = 16;
    alignas(16) static u8 s_scratch[LEVEL * LEVELS];
    int d = pchooks::depth < 1 ? 0 : pchooks::depth - 1;
    if (d >= static_cast<int>(LEVELS)) d = LEVELS - 1;
    return static_cast<u32>(reinterpret_cast<uintptr_t>(s_scratch + sizeof(s_scratch) - LEVEL * d - 0x200));
}
}  // namespace os

namespace hooks {
// memory "in the stub area" (town.cpp: a copy of the party talk object):
// zeroed, never freed, as on the Thor
u32 stub_alloc(u32 bytes) {
    alignas(16) static u8 s_area[0x10000];
    static u32 s_used;
    u32 at = (s_used + 15) & ~15u;
    if (at + bytes > sizeof(s_area)) return 0;
    s_used = at + bytes;
    memset(s_area + at, 0, bytes);
    return static_cast<u32>(reinterpret_cast<uintptr_t>(s_area + at));
}
// the overlays' hooks are link-time on the PC (always in place)
void attach_overlays() {}
}  // namespace hooks

namespace mem {
// the retail code bytes in RAM are data on the PC (patching them changes
// nothing: enhance.cpp's battle cheats, wide.cpp's world map loop ends)
void flush_code(u32, u32) {}
}  // namespace mem

// ------------------------------------------------------------- the ROM's files
namespace files {
bool read_rom(const std::string& path, std::vector<u8>& out) { return pcrom::file(path, out); }
}  // namespace files

// ----------------------------------------------------------------- hardware
// The 2D engines' state from the register block (0x04000000, 0x04001000),
// palettes (0x05000000), OAM (0x07000000) and VRAM at its CPU addresses
// (pc_vram.h), as they are now
namespace hw {
void pxi_to_arm9(u32 word) { pcarm7::post(word & 0x1F, word >> 6, (word & 0x20) != 0); }

u64 frames() { return pcframe::count(); }

// POWCNT1 bit 15: the main engine on the top screen
bool engine_a_top() { return (pcmem::reg16(0x04000304) & 0x8000) != 0; }

u16 master_brightness() { return pcmem::reg16(0x0400006C); }
u16 master_brightness_sub() { return pcmem::reg16(0x0400106C); }

void obj_state(int engine, ObjState& s) {
    static const u16 s_no_ext[16 * 256] = {};
    const u32 io = engine ? 0x04001000 : 0x04000000;
    s.dispcnt = pcmem::reg32(io);
    s.vram = pcmem::ptr(engine ? 0x06600000 : 0x06400000);
    s.vram_mask = engine ? 0x1FFFF : 0x3FFFF;
    s.pal = &pcmem::at<u16>(engine ? 0x05000600 : 0x05000200);
    const u16* ext = pcvram::obj_ext(engine);
    s.extpal = ext ? ext : s_no_ext;
    s.oam = &pcmem::at<u16>(engine ? 0x07000400 : 0x07000000);
}

void bg_state(int engine, BgState& s) {
    static u16 s_ext[2][4 * 16 * 256];  // the four slots in one (pcvram has them apart)
    const u32 io = engine ? 0x04001000 : 0x04000000;
    s.dispcnt = pcmem::reg32(io);
    for (int i = 0; i < 4; i++) {
        s.bgcnt[i] = pcmem::reg16(io + 0x08 + 2 * i);
        s.xpos[i] = pcmem::reg16(io + 0x10 + 4 * i);
        s.ypos[i] = pcmem::reg16(io + 0x12 + 4 * i);
    }
    for (int i = 0; i < 2; i++) {  // BG2, BG3: PA PB PC PD, then X and Y (28-bit, signed)
        u32 b = io + 0x20 + 0x10 * i;
        s.pa[i] = static_cast<s16>(pcmem::reg16(b));
        s.pb[i] = static_cast<s16>(pcmem::reg16(b + 2));
        s.pc[i] = static_cast<s16>(pcmem::reg16(b + 4));
        s.pd[i] = static_cast<s16>(pcmem::reg16(b + 6));
        s.xref[i] = static_cast<s32>(pcmem::reg32(b + 8) << 4) >> 4;
        s.yref[i] = static_cast<s32>(pcmem::reg32(b + 12) << 4) >> 4;
    }
    s.vram = pcmem::ptr(engine ? 0x06200000 : 0x06000000);
    s.vram_mask = engine ? 0x1FFFF : 0x7FFFF;
    s.pal = &pcmem::at<u16>(engine ? 0x05000400 : 0x05000000);
    u16* ext = s_ext[engine ? 1 : 0];
    for (int slot = 0; slot < 4; slot++) {
        const u16* p = pcvram::bg_ext(engine, slot);
        if (p) memcpy(ext + slot * 16 * 256, p, 16 * 256 * 2);
        else memset(ext + slot * 16 * 256, 0, 16 * 256 * 2);
    }
    s.extpal = reinterpret_cast<const u8*>(ext);
}
}  // namespace hw

