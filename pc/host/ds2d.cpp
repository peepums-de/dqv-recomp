// PC host: the DS's two 2D engines drawn on the CPU from their registers
// (the register block at 0x04000000 / 0x04001000), VRAM, palettes and OAM,
// as the game left them for the frame. Also the 3D layer (engine A's BG0,
// from the PC's 3D picture), VRAM display mode, master brightness and the
// display capture. Lines are drawn with the frame's registers. Each line
// also gives the presenter's 2D layers (gl_present.cpp cuts the game's
// windows from them): per pixel the front 2D pixel and how the DS blends it.
#include "pc_video.h"
#include "pc_vram.h"
#include "pc_3d.h"
#include "version.h"

#include <cstdlib>
#include <cstring>

namespace pc2d {
namespace {

using pcmem::at;
using pcmem::ptr;

constexpr int W = 256, H = 192;

// a DS colour (5 bits a channel) as RGBA bytes in memory: red first, alpha 255
inline u32 rgba8(u16 c) {
    u32 r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
    return ((r << 3) | (r >> 2)) | ((g << 3) | (g >> 2)) << 8 | ((b << 3) | (b >> 2)) << 16 | 0xFF000000u;
}

// A pixel's layer as BLDCNT names it (GBATEK, "LCD I/O Color Special Effects"):
// BG0-3 1, 2, 4, 8 (the 3D is BG0), the top sprite 0x10, the backdrop 0x20.
// For sprites the presenter's layer byte tells their kind apart: a
// semi-transparent one 0x80, a bitmap one 0xC0 (the DS blends it the same way).
constexpr u8 L_OBJ = 0x10, L_BACKDROP = 0x20, L_BITMAP = 0x40, L_SEMI = 0x80;
inline u32 target_bit(u8 layer) { return layer & L_SEMI ? L_OBJ : layer; }

// a layer's line: 15-bit colour, bit 15 set where the layer has a pixel
struct Line {
    u16 px[W];
    bool any;  // a pixel in it (none: the line is left out of the composition)
};

struct Engine {
    int n;           // 0 A, 1 B
    u32 io;          // register base
    u32 bgvram, bgmask, objvram, objmask;
    const u16* bgpal;
    const u16* objpal;
    const u16* oam;
    u32 dispcnt;
    u16 bgcnt[4];
};

inline u16 r16(const Engine& e, u32 off) { return at<u16>(e.io + off); }

inline u8 vram8(u32 base, u32 mask, u32 off) { return at<u8>(base + (off & mask)); }
inline u16 vram16(u32 base, u32 mask, u32 off) { return at<u16>(base + (off & mask & ~1u)); }

const u16* ext_bg_palette(const Engine& e, int bg) {
    int slot = bg;
    if (bg < 2 && (e.bgcnt[bg] & 0x2000)) slot += 2;
    return pcvram::bg_ext(e.n, slot);
}

// ---- backgrounds

void draw_text(const Engine& e, int bg, int y, Line& out) {
    u16 cnt = e.bgcnt[bg];
    u32 charbase = ((cnt >> 2) & 15) * 0x4000, screenbase = ((cnt >> 8) & 31) * 0x800;
    if (e.n == 0) {
        charbase += ((e.dispcnt >> 24) & 7) * 0x10000;
        screenbase += ((e.dispcnt >> 27) & 7) * 0x10000;
    }
    bool c256 = cnt & 0x80;
    int size = cnt >> 14;
    int mw = size & 1 ? 512 : 256, mh = size & 2 ? 512 : 256;
    int hofs = r16(e, 0x10 + bg * 4) & 0x1FF, vofs = r16(e, 0x12 + bg * 4) & 0x1FF;
    int yy = (y + vofs) & (mh - 1);
    const u16* extpal = c256 && (e.dispcnt & 0x40000000) ? ext_bg_palette(e, bg) : nullptr;
    // a map entry (8 pixels of the line) at a time
    const int row = (yy >> 8) * (mw >> 8), my = ((yy & 255) >> 3) * 32;
    const u16* flat = e.bgpal;
    u32 any = 0;
    for (int x = 0; x < W;) {
        int xx = (x + hofs) & (mw - 1);
        u16 me = vram16(e.bgvram, e.bgmask, screenbase + ((xx >> 8) + row) * 0x800 + (my + ((xx & 255) >> 3)) * 2);
        int tx = xx & 7, ty = yy & 7, n = 8 - tx;
        if (n > W - x) n = W - x;
        if (me & 0x800) ty = 7 - ty;
        const int flip = me & 0x400 ? 7 : 0;
        u32 tile = me & 0x3FF;
        if (c256) {
            const u16* pal = extpal ? extpal + ((me >> 12) << 8) : flat;
            u32 addr = charbase + tile * 64 + ty * 8;
            for (int k = 0; k < n; k++) {
                u8 i = vram8(e.bgvram, e.bgmask, addr + ((tx + k) ^ flip));
                u16 c = i ? pal[i] | 0x8000 : 0;
                out.px[x + k] = c;
                any |= c;
            }
        } else {
            const u16* pal = flat + ((me >> 12) << 4);
            u32 addr = charbase + tile * 32 + ty * 4;
            u32 bits = vram16(e.bgvram, e.bgmask, addr) | static_cast<u32>(vram16(e.bgvram, e.bgmask, addr + 2)) << 16;
            if (!bits) {
                for (int k = 0; k < n; k++) out.px[x + k] = 0;
            } else {
                for (int k = 0; k < n; k++) {
                    u32 i = bits >> (((tx + k) ^ flip) * 4) & 15;
                    u16 c = i ? pal[i] | 0x8000 : 0;
                    out.px[x + k] = c;
                    any |= c;
                }
            }
        }
        x += n;
    }
    out.any = any != 0;
#if 0  // Parked 2026-12-27 (performance): every pixel looked its map entry up again; the same picture.
    for (int x = 0; x < W; x++) {
        int xx = (x + hofs) & (mw - 1);
        u32 block = (xx >> 8) + (yy >> 8) * (mw >> 8);
        u32 maddr = screenbase + block * 0x800 + (((yy & 255) >> 3) * 32 + ((xx & 255) >> 3)) * 2;
        u16 me = vram16(e.bgvram, e.bgmask, maddr);
        int tx = xx & 7, ty = yy & 7;
        if (me & 0x400) tx = 7 - tx;
        if (me & 0x800) ty = 7 - ty;
        u32 tile = me & 0x3FF;
        u16 c;
        if (c256) {
            u8 i = vram8(e.bgvram, e.bgmask, charbase + tile * 64 + ty * 8 + tx);
            if (!i) {
                out.px[x] = 0;
                continue;
            }
            c = extpal ? extpal[((me >> 12) << 8) | i] : e.bgpal[i];
        } else {
            u8 b = vram8(e.bgvram, e.bgmask, charbase + tile * 32 + ty * 4 + (tx >> 1));
            u8 i = tx & 1 ? b >> 4 : b & 15;
            if (!i) {
                out.px[x] = 0;
                continue;
            }
            c = e.bgpal[((me >> 12) << 4) | i];
        }
        out.px[x] = c | 0x8000;
    }
#endif
}

struct Affine {
    s32 x, y;   // the line's start (20.8)
    s16 pa, pc;
};

Affine affine(const Engine& e, int bg, int y) {
    u32 b = bg == 2 ? 0x20 : 0x30;
    s16 pa = static_cast<s16>(r16(e, b)), pb = static_cast<s16>(r16(e, b + 2));
    s16 pc = static_cast<s16>(r16(e, b + 4)), pd = static_cast<s16>(r16(e, b + 6));
    s32 rx = static_cast<s32>(at<u32>(e.io + b + 8) << 4) >> 4, ry = static_cast<s32>(at<u32>(e.io + b + 12) << 4) >> 4;
    Affine a = {rx + pb * y, ry + pd * y, pa, pc};
    return a;
}

void draw_affine(const Engine& e, int bg, int y, Line& out, bool ext16) {
    u16 cnt = e.bgcnt[bg];
    u32 charbase = ((cnt >> 2) & 15) * 0x4000, screenbase = ((cnt >> 8) & 31) * 0x800;
    if (e.n == 0) {
        charbase += ((e.dispcnt >> 24) & 7) * 0x10000;
        screenbase += ((e.dispcnt >> 27) & 7) * 0x10000;
    }
    int size = 128 << (cnt >> 14);
    bool wrap = cnt & 0x2000;
    Affine a = affine(e, bg, y);
    const u16* extpal = ext16 && (e.dispcnt & 0x40000000) ? ext_bg_palette(e, bg) : nullptr;
    for (int x = 0; x < W; x++) {
        int tx = (a.x + a.pa * x) >> 8, ty = (a.y + a.pc * x) >> 8;
        if (wrap) {
            tx &= size - 1;
            ty &= size - 1;
        } else if (tx < 0 || ty < 0 || tx >= size || ty >= size) {
            out.px[x] = 0;
            continue;
        }
        u32 tile;
        int px = tx & 7, py = ty & 7;
        u16 pal = 0;
        if (ext16) {
            u16 me = vram16(e.bgvram, e.bgmask, screenbase + ((ty >> 3) * (size >> 3) + (tx >> 3)) * 2);
            tile = me & 0x3FF;
            if (me & 0x400) px = 7 - px;
            if (me & 0x800) py = 7 - py;
            pal = me >> 12;
        } else {
            tile = vram8(e.bgvram, e.bgmask, screenbase + (ty >> 3) * (size >> 3) + (tx >> 3));
        }
        u8 i = vram8(e.bgvram, e.bgmask, charbase + tile * 64 + py * 8 + px);
        if (!i) {
            out.px[x] = 0;
            continue;
        }
        out.px[x] = (extpal ? extpal[(pal << 8) | i] : e.bgpal[i]) | 0x8000;
    }
}

void draw_bitmap(const Engine& e, int bg, int y, Line& out, bool direct, int bw, int bh, u32 base) {
    u16 cnt = e.bgcnt[bg];
    bool wrap = cnt & 0x2000;
    Affine a = affine(e, bg, y);
    for (int x = 0; x < W; x++) {
        int tx = (a.x + a.pa * x) >> 8, ty = (a.y + a.pc * x) >> 8;
        if (wrap) {
            tx &= bw - 1;
            ty &= bh - 1;
        } else if (tx < 0 || ty < 0 || tx >= bw || ty >= bh) {
            out.px[x] = 0;
            continue;
        }
        if (direct) {
            u16 c = vram16(e.bgvram, e.bgmask, base + (ty * bw + tx) * 2);
            out.px[x] = c & 0x8000 ? c : 0;
        } else {
            u8 i = vram8(e.bgvram, e.bgmask, base + ty * bw + tx);
            out.px[x] = i ? e.bgpal[i] | 0x8000 : 0;
        }
    }
}

// ---- sprites: colour, priority and flags per pixel
struct ObjLine {
    u16 px[W];
    u8 prio[W];
    u8 semi[W];    // semi-transparent (alpha blending)
    u8 win[W];     // the OBJ window
    u8 layer[W];   // L_OBJ, L_SEMI or L_SEMI | L_BITMAP
    u8 alpha[W];   // a bitmap sprite's alpha (OAM attribute 2, bits 12-15)
    bool any;      // a pixel in it
};

const int kObjW[3][4] = {{8, 16, 32, 64}, {16, 32, 32, 64}, {8, 8, 16, 32}};
const int kObjH[3][4] = {{8, 16, 32, 64}, {8, 8, 16, 32}, {16, 32, 32, 64}};

void draw_objs(const Engine& e, int y, ObjLine& o) {
    for (int x = 0; x < W; x++) {
        o.px[x] = 0;
        o.prio[x] = 4;
        o.semi[x] = 0;
        o.win[x] = 0;
        o.layer[x] = 0;
        o.alpha[x] = 0;
    }
    o.any = false;
    if (!(e.dispcnt & 0x1000) && !(e.dispcnt & 0x8000)) return;
    const u16* extpal = e.dispcnt & 0x80000000 ? pcvram::obj_ext(e.n) : nullptr;
    for (int i = 0; i < 128; i++) {
        const u16* a = e.oam + i * 4;
        u16 a0 = a[0], a1 = a[1], a2 = a[2];
        bool aff = a0 & 0x100;
        if (!aff && (a0 & 0x200)) continue;  // disabled
        int shape = (a0 >> 14) & 3, size = (a1 >> 14) & 3;
        if (shape == 3) continue;
        int w = kObjW[shape][size], h = kObjH[shape][size];
        int bw = w, bh = h;
        if (aff && (a0 & 0x200)) {
            bw *= 2;
            bh *= 2;
        }
        int oy = a0 & 0xFF, ox = a1 & 0x1FF;
        if (ox >= 256) ox -= 512;
        int ly = (y - oy) & 0xFF;
        if (ly >= bh) continue;
        int mode = (a0 >> 10) & 3;
        if (mode == 3 && (a2 >> 12) == 0) continue;  // a bitmap sprite of alpha 0: transparent
        u8 layer = mode == 3 ? L_SEMI | L_BITMAP : mode == 1 ? L_SEMI : L_OBJ;
        bool c256 = a0 & 0x2000;
        int prio = (a2 >> 10) & 3;
        u32 tile = a2 & 0x3FF;
        s16 pa = 0x100, pb = 0, pc = 0, pd = 0x100;
        if (aff) {
            const u16* p = e.oam + ((a1 >> 9) & 31) * 16;
            pa = static_cast<s16>(p[3]);
            pb = static_cast<s16>(p[7]);
            pc = static_cast<s16>(p[11]);
            pd = static_cast<s16>(p[15]);
        }
        for (int lx = 0; lx < bw; lx++) {
            int sx = ox + lx;
            if (sx < 0 || sx >= W) continue;
            int tx, ty;
            if (aff) {
                int cx = lx - bw / 2, cy = ly - bh / 2;
                tx = ((pa * cx + pb * cy) >> 8) + w / 2;
                ty = ((pc * cx + pd * cy) >> 8) + h / 2;
                if (tx < 0 || ty < 0 || tx >= w || ty >= h) continue;
            } else {
                tx = a1 & 0x1000 ? w - 1 - lx : lx;
                ty = a1 & 0x2000 ? h - 1 - ly : ly;
            }
            u16 c;
            bool has;
            if (mode == 3) {  // bitmap
                u32 addr;
                if (e.dispcnt & 0x40) {
                    u32 bound = e.dispcnt & 0x400000 ? 256 : 128;
                    addr = tile * bound + (ty * w + tx) * 2;
                } else if (e.dispcnt & 0x20) {
                    addr = ((tile & 0x1F) * 8 + tx) * 2 + ((tile >> 5) * 8 + ty) * 512;
                } else {
                    addr = ((tile & 0x0F) * 8 + tx) * 2 + ((tile >> 4) * 8 + ty) * 256;
                }
                c = vram16(e.objvram, e.objmask, addr);
                has = c & 0x8000;
            } else {
                u32 addr;
                if (e.dispcnt & 0x10) {
                    u32 bound = 32u << ((e.dispcnt >> 20) & 3);
                    addr = tile * bound + ((ty >> 3) * (w >> 3) + (tx >> 3)) * (c256 ? 64 : 32);
                } else {
                    addr = tile * 32 + (ty >> 3) * 1024 + (tx >> 3) * (c256 ? 64 : 32);
                }
                addr += (ty & 7) * (c256 ? 8 : 4) + (c256 ? (tx & 7) : (tx & 7) >> 1);
                u8 b = vram8(e.objvram, e.objmask, addr);
                u8 idx = c256 ? b : (tx & 1 ? b >> 4 : b & 15);
                has = idx != 0;
                if (c256) c = extpal ? extpal[((a2 >> 12) << 8) | idx] : e.objpal[idx];
                else c = e.objpal[((a2 >> 12) << 4) | idx];
            }
            if (!has) continue;
            if (mode == 2) {
                o.win[sx] = 1;
                continue;
            }
            if (prio < o.prio[sx]) {
                o.px[sx] = c | 0x8000;
                o.any = true;
                o.prio[sx] = static_cast<u8>(prio);
                o.semi[sx] = mode == 1 || mode == 3;
                o.layer[sx] = layer;
                o.alpha[sx] = static_cast<u8>(a2 >> 12);
            }
        }
    }
}

// ---- one engine's line, composed (colours as 15-bit + flags)

u16 blend(u16 a, u16 b, int eva, int evb) {
    int r = ((a & 31) * eva + (b & 31) * evb) >> 4;
    int g = (((a >> 5) & 31) * eva + ((b >> 5) & 31) * evb) >> 4;
    int bl = (((a >> 10) & 31) * eva + ((b >> 10) & 31) * evb) >> 4;
    if (r > 31) r = 31;
    if (g > 31) g = 31;
    if (bl > 31) bl = 31;
    return static_cast<u16>(r | g << 5 | bl << 10);
}
u16 brighten(u16 a, int evy) {
    int c[3] = {a & 31, (a >> 5) & 31, (a >> 10) & 31};
    for (int& v : c) v += ((31 - v) * evy) >> 4;
    return static_cast<u16>(c[0] | c[1] << 5 | c[2] << 10);
}
u16 darken(u16 a, int evy) {
    int c[3] = {a & 31, (a >> 5) & 31, (a >> 10) & 31};
    for (int& v : c) v -= (v * evy) >> 4;
    return static_cast<u16>(c[0] | c[1] << 5 | c[2] << 10);
}

// ---- the presenter's 2D layers (gl_present.cpp's window cut): two texels a
// pixel, RGBA8UI, 512x384 (the top screen's 192 lines, then the bottom's):
//   x:       the front 2D pixel: red, green, blue (8 bits), its layer byte
//   256 + x: how much of it the DS's blending keeps (0-16), the pixel's state
enum State : u32 { SHOWN = 0, FRONT_3D = 1, NO_LAYERS = 2, ENGINE_OFF = 3 };

struct Px {  // a layer's pixel
    u8 layer;    // target_bit's layers, or the sprite kinds
    u8 alpha;    // a bitmap sprite's alpha
    bool is3d;   // the 3D (BG0 of engine A)
    u16 colour;  // 15-bit
};

// How much of the front pixel shows when the DS mixes it with the pixel
// behind, 0-16 (GBATEK, "LCD I/O Color Special Effects"): a semi-transparent
// sprite always mixes with a 2nd target behind it, a bitmap sprite by its
// own alpha, the others by EVA, whatever the effect and the window say; any
// other 1st target mixes by EVA when alpha blending is chosen, the window
// allows effects there and the pixel behind is a 2nd target. Otherwise all
// of it shows (16).
u32 kept_amount(const Px& front, const Px& behind, u32 bldcnt, u32 eva, bool effects) {
    bool second = (bldcnt & (target_bit(behind.layer) << 8)) != 0;
    if (front.layer & L_SEMI) {
        if (second) return front.layer & L_BITMAP ? front.alpha + 1u : eva;
    }
    bool first = (bldcnt & target_bit(front.layer)) != 0;
    if (first && effects && ((bldcnt >> 6) & 3) == 1 && second) return eva;
    return 16;
}

// One engine's line: the picture (15-bit colours) into out, and the
// presenter's 2D layers into layers (512 texels: see above)
void engine_line(Engine& e, int y, u16* out, bool* forced_white, u32* layers) {
    u32 dc = e.dispcnt;
    *forced_white = (dc & 0x80) != 0;
    static Line bgl[4];
    static ObjLine obj;
    static u8 alpha3d[W];
    int mode = dc & 7;
    bool on[4];
    for (int b = 0; b < 4; b++) on[b] = (dc >> (8 + b)) & 1;
    bool is3d = e.n == 0 && (dc & 8);
    bool texts[4] = {};  // drawn by draw_text (it says whether the line has a pixel)
    // the backgrounds this mode has
    for (int b = 0; b < 4; b++) {
        if (!on[b]) continue;
        if (b == 0 && is3d) {  // 3D
            const u32* p3 = pc3d::ds_line(y);
            int hofs = static_cast<s16>(r16(e, 0x10) << 7) >> 7;
            for (int x = 0; x < W; x++) {
                int sx = x + hofs;
                u32 c = p3 && sx >= 0 && sx < W ? p3[sx] : 0;
                u8 a = static_cast<u8>(c >> 24);
                alpha3d[x] = a;
                bgl[0].px[x] = a ? static_cast<u16>((c & 0x7FFF) | 0x8000) : 0;
            }
            continue;
        }
        bool text = b < 2 || (b == 2 && (mode == 0 || mode == 1 || mode == 3)) || (b == 3 && mode == 0);
        if (mode == 6 && b != 0 && b != 2) {
            for (int x = 0; x < W; x++) bgl[b].px[x] = 0;
            continue;
        }
        if (text) {
            draw_text(e, b, y, bgl[b]);
            texts[b] = true;
            continue;
        }
        u16 cnt = e.bgcnt[b];
        bool ext = (b == 3 && mode >= 3) || (b == 2 && mode == 5);
        if (mode == 6 && b == 2) {
            int bw = cnt & 0x4000 ? 1024 : 512, bh = cnt & 0x4000 ? 512 : 1024;
            draw_bitmap(e, b, y, bgl[b], false, bw, bh, 0);
        } else if (ext) {
            if (!(cnt & 0x80)) {
                draw_affine(e, b, y, bgl[b], true);
            } else {
                static const int sw[4] = {128, 256, 512, 512}, sh[4] = {128, 256, 256, 512};
                draw_bitmap(e, b, y, bgl[b], cnt & 4, sw[cnt >> 14], sh[cnt >> 14], ((cnt >> 8) & 31) * 0x4000);
            }
        } else {
            draw_affine(e, b, y, bgl[b], false);
        }
    }
    draw_objs(e, y, obj);
    for (int b = 0; b < 4; b++)
        if (on[b] && !texts[b]) {
            u16 any = 0;
            for (int x = 0; x < W; x++) any |= bgl[b].px[x];
            bgl[b].any = any != 0;
        }

    // windows
    u16 winin = r16(e, 0x48), winout = r16(e, 0x4A);
    bool w0 = dc & 0x2000, w1 = dc & 0x4000, wo = dc & 0x8000;
    auto inside = [&](int win, int x) {
        u16 hr = r16(e, 0x40 + win * 2), vr = r16(e, 0x44 + win * 2);
        int x1 = hr >> 8, x2 = hr & 0xFF, y1 = vr >> 8, y2 = vr & 0xFF;
        bool iy = y1 <= y2 ? (y >= y1 && y < y2) : (y >= y1 || y < y2);
        bool ix = x1 <= x2 ? (x >= x1 && x < x2) : (x >= x1 || x < x2);
        return ix && iy;
    };
    u16 bld = r16(e, 0x50), bldalpha = r16(e, 0x52);
    int eva = bldalpha & 31, evb = (bldalpha >> 8) & 31, evy = r16(e, 0x54) & 31;
    if (eva > 16) eva = 16;
    if (evb > 16) evb = 16;
    if (evy > 16) evy = 16;
    int effect = (bld >> 6) & 3;
    u16 backdrop = e.bgpal[0] & 0x7FFF;
    // what the window lets through, a pixel each (without windows: everything)
    static u8 masks[W];
    const bool windowed = w0 || w1 || wo;
    if (windowed) {
        for (int x = 0; x < W; x++) masks[x] = (wo && obj.win[x] ? winout >> 8 : winout) & 0x3F;
        if (w1)
            for (int x = 0; x < W; x++)
                if (inside(1, x)) masks[x] = (winin >> 8) & 0x3F;
        if (w0)
            for (int x = 0; x < W; x++)
                if (inside(0, x)) masks[x] = winin & 0x3F;
    }
    // the layers with something in this line, front to back: at a priority the
    // sprites (4), then BG0 to BG3. The 3D counts for the presenter even where
    // it is empty (its HD picture is drawn apart).
    int order[8], count = 0;
    const bool objs = (dc & 0x1000) && obj.any;
    for (int p = 0; p < 4; p++) {
        if (objs) order[count++] = 4 | p << 4;
        for (int b = 0; b < 4; b++)
            if (on[b] && (e.bgcnt[b] & 3) == p && (bgl[b].any || (b == 0 && is3d))) order[count++] = b;
    }
    const u32 backdrop8 = (rgba8(backdrop) & 0xFFFFFF) | static_cast<u32>(L_BACKDROP) << 24;
    if (count == 0) {  // the backdrop alone
        for (int x = 0; x < W; x++) {
            u16 res = backdrop;
            if ((bld & 0x20) && (!windowed || (masks[x] & 0x20))) {
                if (effect == 1 && (bld & 0x2000)) res = blend(backdrop, backdrop, eva, evb);
                else if (effect == 2) res = brighten(backdrop, evy);
                else if (effect == 3) res = darken(backdrop, evy);
            }
            out[x] = res;
            layers[x] = backdrop8;
            layers[W + x] = 16 | SHOWN << 8;
        }
        return;
    }
    for (int x = 0; x < W; x++) {
        const u8 mask = windowed ? masks[x] : 0x3F;
        // the two front layers: (colour, layer: 0-3 BG, 4 OBJ, 5 backdrop);
        // for the presenter the front two as Px (the 3D wherever the window
        // lets BG0 show, its own transparency left aside: the HD 3D is drawn
        // apart)
        u16 c[2] = {backdrop, backdrop};
        int l[2] = {5, 5}, nc = 0, np = 0;
        const Px back = {L_BACKDROP, 0, false, backdrop};
        Px px[2] = {back, {0, 0, false, 0}};
        for (int k = 0; k < count && (nc < 2 || np < 2); k++) {
            const int b = order[k] & 15;
            if (!(mask & (1 << b))) continue;
            if (b == 4) {
                if (!(obj.px[x] & 0x8000) || obj.prio[x] != order[k] >> 4) continue;
                const u16 v = obj.px[x] & 0x7FFF;
                if (nc < 2) c[nc] = v, l[nc++] = 4;
                if (np < 2) px[np++] = {obj.layer[x], obj.alpha[x], false, v};
                continue;
            }
            const u16 v = bgl[b].px[x];
            if (b == 0 && is3d) {
                if (np < 2) px[np++] = {1, 0, true, 0};
            } else if ((v & 0x8000) && np < 2) {
                px[np++] = {static_cast<u8>(1 << b), 0, false, static_cast<u16>(v & 0x7FFF)};
            }
            if ((v & 0x8000) && nc < 2) c[nc] = v & 0x7FFF, l[nc++] = b;
        }
        if (np == 1) px[1] = back;
        const Px &front = px[0], &behind = px[1];
        u16 res = c[0];
        bool first = bld & (1 << l[0]), second = bld & (0x100 << l[1]);
        bool fx = mask & 0x20;
        if (l[0] == 4 && obj.semi[x] && second) {
            res = blend(c[0], c[1], eva, evb);
        } else if (l[0] == 0 && is3d && second && alpha3d[x] < 31) {
            int a = alpha3d[x] + 1;
            res = blend(c[0], c[1], a / 2, 16 - a / 2);
        } else if (fx && first) {
            if (effect == 1 && second) res = blend(c[0], c[1], eva, evb);
            else if (effect == 2) res = brighten(c[0], evy);
            else if (effect == 3) res = darken(c[0], evy);
        }
        out[x] = res;
        if (front.is3d) {
            layers[x] = 0;
            layers[W + x] = FRONT_3D << 8;
        } else {
            layers[x] = (rgba8(front.colour) & 0xFFFFFF) | static_cast<u32>(front.layer) << 24;
            layers[W + x] = kept_amount(front, behind, bld & 0x3FFF, static_cast<u32>(eva), fx) | SHOWN << 8;
        }
    }
#if 0  // Parked 2026-12-27 (performance): 16 layer tests a pixel, empty layers too; the same picture.
    for (int x = 0; x < W; x++) {
        u8 mask = 0x3F;
        if (w0 || w1 || wo) {
            if (w0 && inside(0, x)) mask = winin & 0x3F;
            else if (w1 && inside(1, x)) mask = (winin >> 8) & 0x3F;
            else if (wo && obj.win[x]) mask = (winout >> 8) & 0x3F;
            else mask = winout & 0x3F;
        }
        // the two front layers: (colour, layer: 0-3 BG, 4 OBJ, 5 backdrop);
        // for the presenter the front two as Px (the 3D wherever the window
        // lets BG0 show, its own transparency left aside: the HD 3D is drawn
        // apart)
        u16 c[2] = {backdrop, backdrop};
        int l[2] = {5, 5};
        Px front = {L_BACKDROP, 0, false, backdrop}, behind = {0, 0, false, 0};
        for (int p = 3; p >= 0; p--) {
            for (int b = 3; b >= 0; b--) {
                if (!on[b] || !(mask & (1 << b)) || (e.bgcnt[b] & 3) != p) continue;
                if (b == 0 && is3d) {
                    behind = front, front = {1, 0, true, 0};
                } else if (bgl[b].px[x] & 0x8000) {
                    behind = front, front = {static_cast<u8>(1 << b), 0, false, static_cast<u16>(bgl[b].px[x] & 0x7FFF)};
                }
                if (!(bgl[b].px[x] & 0x8000)) continue;
                c[1] = c[0];
                l[1] = l[0];
                c[0] = bgl[b].px[x] & 0x7FFF;
                l[0] = b;
            }
            if ((dc & 0x1000) && (mask & 0x10) && (obj.px[x] & 0x8000) && obj.prio[x] == p) {
                c[1] = c[0];
                l[1] = l[0];
                c[0] = obj.px[x] & 0x7FFF;
                l[0] = 4;
                behind = front, front = {obj.layer[x], obj.alpha[x], false, static_cast<u16>(obj.px[x] & 0x7FFF)};
            }
        }
        u16 res = c[0];
        bool first = bld & (1 << l[0]), second = bld & (0x100 << l[1]);
        bool fx = mask & 0x20;
        if (l[0] == 4 && obj.semi[x] && second) {
            res = blend(c[0], c[1], eva, evb);
        } else if (l[0] == 0 && is3d && second && alpha3d[x] < 31) {
            int a = alpha3d[x] + 1;
            res = blend(c[0], c[1], a / 2, 16 - a / 2);
        } else if (fx && first) {
            if (effect == 1 && second) res = blend(c[0], c[1], eva, evb);
            else if (effect == 2) res = brighten(c[0], evy);
            else if (effect == 3) res = darken(c[0], evy);
        }
        out[x] = res;
        if (front.is3d) {
            layers[x] = 0;
            layers[W + x] = FRONT_3D << 8;
        } else {
            layers[x] = (rgba8(front.colour) & 0xFFFFFF) | static_cast<u32>(front.layer) << 24;
            layers[W + x] = kept_amount(front, behind, bld & 0x3FFF, static_cast<u32>(eva), fx) | SHOWN << 8;
        }
    }
#endif
}

void setup(Engine& e, int n) {
    e.n = n;
    e.io = n ? 0x04001000 : 0x04000000;
    e.bgvram = n ? 0x06200000 : 0x06000000;
    e.bgmask = n ? 0x1FFFF : 0x7FFFF;
    e.objvram = n ? 0x06600000 : 0x06400000;
    e.objmask = n ? 0x1FFFF : 0x3FFFF;
    e.bgpal = reinterpret_cast<const u16*>(ptr(n ? 0x05000400 : 0x05000000));
    e.objpal = reinterpret_cast<const u16*>(ptr(n ? 0x05000600 : 0x05000200));
    e.oam = reinterpret_cast<const u16*>(ptr(n ? 0x07000400 : 0x07000000));
    e.dispcnt = at<u32>(e.io);
    for (int b = 0; b < 4; b++) e.bgcnt[b] = at<u16>(e.io + 8 + b * 2);
}

u16 g_lineA[H][W];  // engine A's composed picture (the capture's source A)
u32 g_layers[2 * H][2 * W];  // the presenter's 2D layers (see State)

// a line of the 2D layers for a display mode other than 1 (normal), the
// forced blank (white, every layer), or an engine switched off
void layers_special(u32* layers, int dmode, bool white, bool off) {
    for (int x = 0; x < W; x++) {
        if (off) layers[x] = 0, layers[W + x] = ENGINE_OFF << 8;
        else if (dmode != 1) layers[x] = 0, layers[W + x] = NO_LAYERS << 8;
        else if (white) layers[x] = 0xFFFFFFFFu, layers[W + x] = 16 | SHOWN << 8;
    }
}

void master(u32 io, u32* line) {
    u16 mb = at<u16>(io + 0x6C);
    int mode = (mb >> 14) & 3, f = mb & 31;
    if (f > 16) f = 16;
    if (mode == 0 || f == 0) return;
    for (int x = 0; x < W; x++) {
        u32 c = line[x];
        int r = c & 255, g = (c >> 8) & 255, b = (c >> 16) & 255;
        if (mode == 1) {
            r += ((255 - r) * f) >> 4;
            g += ((255 - g) * f) >> 4;
            b += ((255 - b) * f) >> 4;
        } else if (mode == 2) {
            r -= (r * f) >> 4;
            g -= (g * f) >> 4;
            b -= (b * f) >> 4;
        }
        line[x] = static_cast<u32>(r | g << 8 | b << 16) | 0xFF000000u;
    }
}

void capture() {
    u32 cap = at<u32>(0x04000064);
    if (!(cap & 0x80000000)) return;
    static const int cw[4] = {128, 256, 256, 256}, ch[4] = {128, 64, 128, 192};
    int size = (cap >> 20) & 3, w = cw[size], h = ch[size];
    int dst_bank = (cap >> 16) & 3;
    u32 dst = pcvram::bank_data(dst_bank), doff = ((cap >> 18) & 3) * 0x8000;
    int src_bank = (at<u32>(0x04000000) >> 18) & 3;
    u32 src = pcvram::bank_data(src_bank), soff = ((cap >> 26) & 3) * 0x8000;
    int mode = (cap >> 29) & 3, eva = cap & 31, evb = (cap >> 8) & 31;
    if (eva > 16) eva = 16;
    if (evb > 16) evb = 16;
    bool src3d = cap & 0x01000000;
    for (int y = 0; y < h; y++) {
        const u32* l3 = src3d ? pc3d::ds_line(y) : nullptr;
        for (int x = 0; x < w; x++) {
            u16 a = src3d ? (l3 ? static_cast<u16>(l3[x] & 0x7FFF) : 0) : g_lineA[y][x];
            u16 b = at<u16>(src + ((soff + (y * 256 + x) * 2) & 0x1FFFF));
            u16 c = mode == 0 ? a : mode == 1 ? b : blend(a, b, eva, evb);
            at<u16>(dst + ((doff + (y * 256 + x) * 2) & 0x1FFFF)) = c | 0x8000;
        }
    }
    at<u32>(0x04000064) = cap & ~0x80000000u;
}

}  // namespace

const u32* layers() { return &g_layers[0][0]; }

void render(u32* top, u32* bottom) {
    pcvram::sync();
    Engine a, b;
    setup(a, 0);
    setup(b, 1);
    bool a_top = at<u16>(0x04000304) & 0x8000;
    u32* outA = a_top ? top : bottom;
    u32* outB = a_top ? bottom : top;
    bool b_on = at<u16>(0x04000304) & 0x200;  // POWCNT1: engine B on
    for (int y = 0; y < H; y++) {
        bool white;
        // engine A
        int dmode = (a.dispcnt >> 16) & 3;
        u32* ia = g_layers[(a_top ? 0 : H) + y];
        engine_line(a, y, g_lineA[y], &white, ia);
        if (dmode != 1 || white) layers_special(ia, dmode, white, false);
        u32* la = outA + y * W;
        if (dmode == 0 || white) {
            for (int x = 0; x < W; x++) la[x] = 0xFFFFFFFFu;
        } else if (dmode == 2) {
            u32 bank = pcvram::bank_data((a.dispcnt >> 18) & 3);
            for (int x = 0; x < W; x++) la[x] = rgba8(at<u16>(bank + (y * W + x) * 2));
        } else if (dmode == 3) {
            for (int x = 0; x < W; x++) la[x] = 0xFF000000u;
        } else {
            for (int x = 0; x < W; x++) la[x] = rgba8(g_lineA[y][x]);
        }
        master(0x04000000, la);
        // engine B
        u16 lb[W];
        int bmode = (b.dispcnt >> 16) & 1;
        u32* ib = g_layers[(a_top ? H : 0) + y];
        engine_line(b, y, lb, &white, ib);
        if (bmode != 1 || white || !b_on) layers_special(ib, bmode, white, !b_on);
        u32* lbo = outB + y * W;
        if (bmode == 0 || white) {
            for (int x = 0; x < W; x++) lbo[x] = 0xFFFFFFFFu;
        } else {
            for (int x = 0; x < W; x++) lbo[x] = rgba8(lb[x]);
        }
        master(0x04001000, lbo);
    }
    capture();
#if 0  // Parked 2026-11-05 (docs/REVIEW.md PC-2): DQV_REGS's count of the 2D bring-up.
    if (test_env("DQV_REGS")) {
        static int k;
        if (++k % 100 == 0) {
            int n3 = 0, na = 0, nc = 0, c3 = 0;
            u32 bankc = pcvram::bank_lcdc(2);
            for (int y = 0; y < H; y++) {
                const u32* l3 = pc3d::ds_line(y);
                for (int x = 0; x < W; x++) {
                    if (l3 && (l3[x] & 0x7FFF)) n3++;
                    if (l3) c3 = l3[x];
                    if (g_lineA[y][x] & 0x7FFF) na++;
                    if (at<u16>(bankc + (y * W + x) * 2) & 0x7FFF) nc++;
                }
            }
            pc_log("2D: 3D layer %d coloured (last %08x), engine A %d, bank C %d", n3, c3, na, nc);
        }
    }
#endif
}

}  // namespace pc2d
