// PC host: the DS's VRAM banks. Each bank's contents live at its LCDC
// address (0x06800000 onwards); while it is mapped where the CPU sees it
// (a 2D engine's backgrounds or sprites) they live there instead, so the
// game's code writes them in place. When VRAMCNT changes (the SDK's
// gx_vramcnt.c, pc/include/pc_gxport.h) the bank's contents move with it.
// Slots the CPU cannot see (textures, texture palettes, extended palettes)
// are read from the LCDC copy.
#include "pc_vram.h"

#include <cstring>

namespace pcvram {
namespace {

struct Bank {
    u32 lcdc, size;
};
const Bank kBanks[9] = {
    {0x06800000, 0x20000}, {0x06820000, 0x20000}, {0x06840000, 0x20000}, {0x06860000, 0x20000},
    {0x06880000, 0x10000}, {0x06890000, 0x4000},  {0x06894000, 0x4000},  {0x06898000, 0x8000},
    {0x068A0000, 0x4000},
};
const u32 kCnt[9] = {0x04000240, 0x04000241, 0x04000242, 0x04000243, 0x04000244,
                     0x04000245, 0x04000246, 0x04000248, 0x04000249};
u8 g_applied[9];  // the VRAMCNT values the contents are placed for

}  // namespace

Place place(int bank, u8 cnt) {
    Place p = {PLACE_OFF, 0, 0};
    if (!(cnt & 0x80)) return p;
    u32 mst = cnt & 7, ofs = (cnt >> 3) & 3;
    switch (bank) {
    case 0:
    case 1:
        mst &= 3;
        if (mst == 0) p = {PLACE_LCDC, 0, 0};
        else if (mst == 1) p = {PLACE_CPU, 0x06000000 + 0x20000 * ofs, 0};
        else if (mst == 2) p = {PLACE_CPU, 0x06400000 + 0x20000 * (ofs & 1), 0};
        else p = {PLACE_TEX, 0, ofs};
        break;
    case 2:
    case 3:
        if (mst == 0) p = {PLACE_LCDC, 0, 0};
        else if (mst == 1) p = {PLACE_CPU, 0x06000000 + 0x20000 * ofs, 0};
        else if (mst == 3) p = {PLACE_TEX, 0, ofs};
        else if (mst == 4) p = {PLACE_CPU, bank == 2 ? 0x06200000u : 0x06600000u, 0};
        else p = {PLACE_OFF, 0, 0};  // the ARM7's
        break;
    case 4:
        if (mst == 0) p = {PLACE_LCDC, 0, 0};
        else if (mst == 1) p = {PLACE_CPU, 0x06000000, 0};
        else if (mst == 2) p = {PLACE_CPU, 0x06400000, 0};
        else if (mst == 3) p = {PLACE_TEXPAL, 0, 0};
        else if (mst == 4) p = {PLACE_BGEXT_A, 0, 0};
        break;
    case 5:
    case 6: {
        u32 off = 0x4000 * (ofs & 1) + 0x10000 * (ofs >> 1);
        if (mst == 0) p = {PLACE_LCDC, 0, 0};
        else if (mst == 1) p = {PLACE_CPU, 0x06000000 + off, 0};
        else if (mst == 2) p = {PLACE_CPU, 0x06400000 + off, 0};
        else if (mst == 3) p = {PLACE_TEXPAL, 0, (ofs & 1) + (ofs >> 1) * 4};
        else if (mst == 4) p = {PLACE_BGEXT_A, 0, (ofs & 1) * 2};
        else if (mst == 5) p = {PLACE_OBJEXT_A, 0, 0};
        break;
    }
    case 7:
        mst &= 3;
        if (mst == 0) p = {PLACE_LCDC, 0, 0};
        else if (mst == 1) p = {PLACE_CPU, 0x06200000, 0};
        else if (mst == 2) p = {PLACE_BGEXT_B, 0, 0};
        break;
    case 8:
        mst &= 3;
        if (mst == 0) p = {PLACE_LCDC, 0, 0};
        else if (mst == 1) p = {PLACE_CPU, 0x06208000, 0};
        else if (mst == 2) p = {PLACE_CPU, 0x06600000, 0};
        else p = {PLACE_OBJEXT_B, 0, 0};
        break;
    }
    return p;
}

u32 bank_lcdc(int bank) { return kBanks[bank].lcdc; }

// where a bank's contents are now: its CPU mapping, else its LCDC copy
u32 bank_data(int bank) {
    Place p = place(bank, g_applied[bank]);
    return p.kind == PLACE_CPU ? p.addr : kBanks[bank].lcdc;
}

void sync() {
    for (int b = 0; b < 9; b++) {
        u8 now = pcmem::at<u8>(kCnt[b]);
        if (now == g_applied[b]) continue;
        Place from = place(b, g_applied[b]), to = place(b, now);
        u8* lcdc = pcmem::ptr(kBanks[b].lcdc);
        u32 size = kBanks[b].size;
        if (from.kind == PLACE_CPU) memcpy(lcdc, pcmem::ptr(from.addr), size);
        if (to.kind == PLACE_CPU) memcpy(pcmem::ptr(to.addr), lcdc, size);
        g_applied[b] = now;
    }
}

const u8* tex_slot(int slot) {
    for (int b = 0; b < 4; b++) {
        Place p = place(b, g_applied[b]);
        if (p.kind == PLACE_TEX && static_cast<int>(p.slot) == slot) return pcmem::ptr(kBanks[b].lcdc);
    }
    return nullptr;
}

void tex_image(u8* out) {  // 512 KB: slots 0-3
    for (int s = 0; s < 4; s++) {
        const u8* p = tex_slot(s);
        if (p) memcpy(out + s * 0x20000, p, 0x20000);
        else memset(out + s * 0x20000, 0, 0x20000);
    }
}

void tex_palette(u8* out) {  // 128 KB: 16 KB slots 0-7
    memset(out, 0, 0x20000);
    for (int b = 4; b < 7; b++) {
        Place p = place(b, g_applied[b]);
        if (p.kind != PLACE_TEXPAL) continue;
        if (b == 4) memcpy(out, pcmem::ptr(kBanks[4].lcdc), 0x10000);
        else memcpy(out + p.slot * 0x4000, pcmem::ptr(kBanks[b].lcdc), 0x4000);
    }
}

const u16* bg_ext(int engine, int slot) {  // 8 KB slot: 16 palettes of 256
    if (engine == 0) {
        for (int b = 4; b < 7; b++) {
            Place p = place(b, g_applied[b]);
            if (p.kind != PLACE_BGEXT_A) continue;
            if (b == 4) return reinterpret_cast<const u16*>(pcmem::ptr(kBanks[4].lcdc + slot * 0x2000));
            int first = p.slot;  // F/G: two slots each
            if (slot == first || slot == first + 1)
                return reinterpret_cast<const u16*>(pcmem::ptr(kBanks[b].lcdc + (slot - first) * 0x2000));
        }
        return nullptr;
    }
    Place p = place(7, g_applied[7]);
    if (p.kind != PLACE_BGEXT_B) return nullptr;
    return reinterpret_cast<const u16*>(pcmem::ptr(kBanks[7].lcdc + slot * 0x2000));
}

const u16* obj_ext(int engine) {  // 16 palettes of 256
    if (engine == 0) {
        for (int b = 5; b < 7; b++)
            if (place(b, g_applied[b]).kind == PLACE_OBJEXT_A) return reinterpret_cast<const u16*>(pcmem::ptr(kBanks[b].lcdc));
        return nullptr;
    }
    if (place(8, g_applied[8]).kind == PLACE_OBJEXT_B) return reinterpret_cast<const u16*>(pcmem::ptr(kBanks[8].lcdc));
    return nullptr;
}

}  // namespace pcvram

extern "C" void PC_VramSync(void) { pcvram::sync(); }
