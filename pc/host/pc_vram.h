// PC host: the VRAM banks (vram.cpp)
#pragma once
#include "pc_host.h"

namespace pcvram {
enum Kind { PLACE_OFF, PLACE_LCDC, PLACE_CPU, PLACE_TEX, PLACE_TEXPAL, PLACE_BGEXT_A, PLACE_OBJEXT_A, PLACE_BGEXT_B, PLACE_OBJEXT_B };
struct Place {
    Kind kind;
    u32 addr;  // PLACE_CPU: where it is mapped
    u32 slot;
};
Place place(int bank, u8 cnt);  // bank 0-8: A-I
u32 bank_lcdc(int bank);
u32 bank_data(int bank);  // where its contents are now (a CPU mapping, else the LCDC copy)
void sync();
const u8* tex_slot(int slot);  // a texture slot's bank (LCDC copy), null when none
void tex_image(u8* out);       // 512 KB
void tex_palette(u8* out);     // 128 KB
const u16* bg_ext(int engine, int slot);  // an extended BG palette slot, null when none
const u16* obj_ext(int engine);           // the extended OBJ palettes, null when none
}  // namespace pcvram
