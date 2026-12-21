// The world map's large map (Y) as a viewer of the whole world. On the DS the
// large map shows 256x192 texels of the game's map picture around the hero,
// fixed (src/ov005/fld/FieldLargeMap.cpp); here the whole picture is put
// together from the same files (32x32 blocks of 32x32 texels, 8 bits each,
// the palette of largemap.tex, the blocks the story flags replace), shown at
// 16:9, panned with the D-pad and zoomed with the right stick or L/R, the
// hero's quill (point.tex) and the Zoom towns named on it. The game
// itself is unchanged: it opens, fades and closes its large map as before
// (Y, B, A, X) and ignores the D-pad while it is open; this only reads its
// state. The world wraps at its edges, as the field does.
#include "rt.h"
#include "dqv_eur.h"
#include "describe.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <mutex>

namespace worldmap {
namespace {

// dss::g_Pad (include/main/dss/Pad.hpp): the keys held (cont_)
constexpr u32 g_Pad = 0x020f9834, PAD_CONT = 0x9e;
constexpr u16 KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80, KEY_R = 0x100, KEY_L = 0x200;
// g_cmnPartyInfo's position_ (+0x60): the hero, fx32; a map texel is 0x4000 (FieldLargeMap::place)
constexpr u32 PI_POSITION = 0x60;
// the story flags (data_020d432c, GameFlag::check)
constexpr u32 GameFlags = 0x020d432c, GameFlag_check = 0x0203133c;
// FieldData (include/ov001/fld/FieldData.hpp): m_world_symbol (+0x234C): its
// records (WorldSymbolData, 10 bytes: flags, id, uid u16, x s16, y s16, w, h;
// world units, 4 to a texel), their count (u16, +4)
constexpr u32 FIELDDATA_SYMBOLS = 0x234c;
// FieldImageMap's alpha_ (0-31), before its phase_
constexpr u32 FieldImageMap_alpha = dqv::FieldImageMap_phase - 4;

constexpr int BLOCKS = 32, BLOCK = 32;  // the world: 32x32 blocks of 32x32 texels
// the view's height in texels: the DS's (192) to the world's width at 16:9
constexpr float H_MIN = 192.0f, H_MAX = SIZE * 9.0f / 16.0f, H_START = 320.0f;

// The blocks the story flags replace (FieldLargeMap's tables; the suimon's
// last two are never read there either)
struct Special {
    u32 flag;
    const char* file;
    int n;
    int bx[4], by[4];
};
const Special kSpecial[] = {
    {0x82, "data/FIELD/large/castle.bin", 4, {0xb, 0xc, 0xb, 0xc}, {2, 2, 3, 3}},
    {0x82, "data/FIELD/large/bridge.bin", 1, {0x13}, {9}},
    {0x176, "data/FIELD/large/magma.bin", 4, {0x1b, 0x1c, 0x1b, 0x1c}, {0xe, 0xe, 0xf, 0xf}},
    {0xde, "data/FIELD/large/suimon.bin", 4, {1, 2, 1, 2}, {0xe, 0xe, 0xf, 0xf}},
};

std::mutex g_lock;
bool g_open;
unsigned g_gen;
int g_flags = -1;  // the story flags the picture was made with (a bit per kSpecial)
std::vector<u32> g_px, g_point;
std::vector<Label> g_labels;
float g_cx, g_cy, g_h = H_START, g_hero[2], g_alpha;
float g_axis;  // the right stick, this frame

float wrap(float v) {
    v = std::fmod(v, static_cast<float>(SIZE));
    return v < 0 ? v + SIZE : v;
}

u32 rd32(const std::vector<u8>& d, u32 o) { return o + 4 <= d.size() ? d[o] | d[o + 1] << 8 | d[o + 2] << 16 | static_cast<u32>(d[o + 3]) << 24 : 0; }

// BGR555 as RGBA (bytes R, G, B, A in memory)
u32 rgba(u16 c) {
    u32 r = (c & 31) * 255 / 31, g = ((c >> 5) & 31) * 255 / 31, b = ((c >> 10) & 31) * 255 / 31;
    return 0xff000000u | b << 16 | g << 8 | r;
}

// A .tex file's palette (its offset at 0x3c, its size at 0x38) and 8-bit
// texture (offset at 0x34)
bool read_tex(const char* path, std::vector<u8>& d, u32 colours[256], u32& tex) {
    if (!files::read_rom(path, d) || d.size() < 0x40) return false;
    tex = rd32(d, 0x34);
    u32 pal = rd32(d, 0x3c), n = std::min<u32>(rd32(d, 0x38) / 2, 256);
    if (pal + 2 * n > d.size()) return false;
    for (u32 i = 0; i < 256; i++) colours[i] = i < n ? rgba(static_cast<u16>(d[pal + 2 * i] | d[pal + 2 * i + 1] << 8)) : 0;
    return true;
}

// The whole picture, with the special blocks of these flags
bool make_picture(int flags) {
    std::vector<u8> tex, bin;
    u32 pal[256], toff;
    if (!read_tex("data/FIELD/large/largemap.tex", tex, pal, toff) ||
        !files::read_rom("data/FIELD/large/largemap.bin", bin) || bin.size() < static_cast<size_t>(SIZE) * SIZE) {
        rt_log("worldmap: no large map in the ROM");
        return false;
    }
    std::vector<u8> idx(bin.begin(), bin.begin() + SIZE * SIZE);  // block (bx, by) at (bx << 10) + (by << 15)
    for (size_t k = 0; k < sizeof(kSpecial) / sizeof(kSpecial[0]); k++) {
        if (!(flags & (1 << k))) continue;
        const Special& s = kSpecial[k];
        std::vector<u8> f;
        if (!files::read_rom(s.file, f)) continue;
        for (int i = 0; i < s.n && static_cast<size_t>(i + 1) * 0x400 <= f.size(); i++)
            memcpy(&idx[(s.bx[i] << 10) + (s.by[i] << 15)], &f[i * 0x400], 0x400);
    }
    std::vector<u32> px(static_cast<size_t>(SIZE) * SIZE);
    for (int by = 0; by < BLOCKS; by++)
        for (int bx = 0; bx < BLOCKS; bx++) {
            const u8* b = &idx[(bx << 10) + (by << 15)];
            for (int y = 0; y < BLOCK; y++)
                for (int x = 0; x < BLOCK; x++) px[(by * BLOCK + y) * SIZE + bx * BLOCK + x] = pal[b[y * BLOCK + x]];
        }
    // the hero's quill: 32x32, 8 bits, colour 0 clear
    std::vector<u32> point;
    std::vector<u8> p;
    u32 ppal[256], poff;
    if (read_tex("data/FIELD/2D/point.tex", p, ppal, poff) && poff + 32 * 32 <= p.size()) {
        point.resize(32 * 32);
        for (int i = 0; i < 32 * 32; i++) point[i] = p[poff + i] ? ppal[p[poff + i]] : 0;
    }
    std::lock_guard<std::mutex> l(g_lock);
    g_px.swap(px);
    g_point.swap(point);
    return true;
}

// A name in the game's font (describe::glyph) on a dark plate, premultiplied;
// grey when dim
bool make_label(const std::string& text, bool dim, Label& out) {
    static std::map<int, std::vector<u32>> s_glyphs;
    std::vector<const std::vector<u32>*> gl;
    int width = 0, height = 0;
    for (unsigned char c : text) {
        auto it = s_glyphs.find(c);
        if (it == s_glyphs.end()) {
            std::vector<u32> g;
            if (c == ' ') g = {0, 0, 0, 0, 4};  // no glyph: the game only moves on (GameFont's width)
            else if (!describe::glyph(c, g)) return false;
            it = s_glyphs.emplace(c, std::move(g)).first;
        }
        gl.push_back(&it->second);
        width += static_cast<int>(it->second[4]);
        height = std::max(height, static_cast<int>(it->second[1]));
    }
    const int pad = 3;
    out.w = width + 2 * pad + 1, out.h = height + 2 * pad - 2;
    out.px.assign(static_cast<size_t>(out.w) * out.h, 0x99000000u);  // black at 60%
    // the text, a shadow down right first
    for (int pass = 0; pass < 2; pass++) {
        int pen = pad;
        for (const std::vector<u32>* g : gl) {
            int cw = (*g)[0], ch = (*g)[1], left = static_cast<s32>((*g)[2]);
            for (int y = 0; y < ch; y++)
                for (int x = 0; x < cw; x++) {
                    u32 argb = (*g)[5 + y * cw + x];
                    if (!(argb >> 24)) continue;
                    int ox = pen + left + x + (pass ? 0 : 1), oy = pad - 1 + y + (pass ? 0 : 1);
                    if (ox < 0 || oy < 0 || ox >= out.w || oy >= out.h) continue;
                    u32 k = dim ? 160 : 255;
                    u32 r = ((argb >> 16) & 255) * k / 255, gg = ((argb >> 8) & 255) * k / 255, b = (argb & 255) * k / 255;
                    out.px[oy * out.w + ox] = pass ? (0xff000000u | b << 16 | gg << 8 | r) : 0xff000000u;
                }
            pen += static_cast<int>((*g)[4]);
        }
    }
    return true;
}

// The Zoom towns of this world at their world map symbols, grey until Zoom
// knows them (game thread). Symbol 0 is no place: Zenithia's entry on the
// main world (nothing drawn there).
void make_labels() {
    std::vector<Label> labels;
    u32 fd = wide::world_field_data;
    u32 recs = fd ? mem::at<u32>(fd + FIELDDATA_SYMBOLS) : 0;
    int n = fd ? mem::at<u16>(fd + FIELDDATA_SYMBOLS + 4) : 0;
    if (!mem::in_main(recs, 10 * std::max(n, 1))) n = 0;
    for (const town::WorldPlace& p : town::world_places()) {
        int i = 0;
        for (; i < n; i++)
            if (mem::at<u16>(recs + 10 * i + 2) == (p.symbol & 0xfff)) break;
        if (i == n) {
            rt_log("worldmap: %s: symbol %x not found", p.name.c_str(), p.symbol);
            continue;
        }
        u32 r = recs + 10 * i;
        s16 x = mem::at<s16>(r + 4), y = mem::at<s16>(r + 6);
        int w = mem::at<u8>(r + 8), h = mem::at<u8>(r + 9);
        rt_log("worldmap: %s%s: symbol %x at %d,%d size %d,%d", p.name.c_str(), p.visited ? "" : " (not visited)",
               p.symbol, x, y, w, h);
        if (p.symbol == 0 || p.name.empty()) continue;
        Label l;
        if (!make_label(p.name, !p.visited, l)) continue;
        // the town's picture on the map: its middle about 4 texels left of the symbol's
        // corner, its foot at the corner's row (seen on Coburg, Roundbeck, Gotha)
        l.x = x / 4.0f - 4.0f, l.y = y / 4.0f;
        (void)w, (void)h;
        labels.push_back(std::move(l));
    }
    std::lock_guard<std::mutex> lk(g_lock);
    g_labels.swap(labels);
}

}  // namespace

bool open() { return g_open; }

bool zoom_by(float axis) {
    if (!g_open) return false;
    g_axis = axis;
    return true;
}

void update() {
    bool open = wide::large_map() && mem::at<s32>(dqv::g_Global + dqv::GLOBAL_FIELD_TYPE) == 0;
    if (!open) {
        g_open = false;
        return;
    }
    float hx = wrap(mem::at<s32>(dqv::g_cmnPartyInfo + PI_POSITION) / static_cast<float>(0x4000)),
          hy = wrap(mem::at<s32>(dqv::g_cmnPartyInfo + PI_POSITION + 4) / static_cast<float>(0x4000));
    if (!g_open) {  // opened: the picture with the story's blocks, the towns, the view on the hero
        int flags = 0;
        for (size_t k = 0; k < sizeof(kSpecial) / sizeof(kSpecial[0]); k++)
            if (game_call(GameFlag_check | 1, GameFlags, kSpecial[k].flag)) flags |= 1 << k;
        bool made = true;
        if (flags != g_flags || g_px.empty()) {
            made = make_picture(flags);
            if (made) g_flags = flags, rt_log("worldmap: the world's picture made (story blocks %x)", flags);
        }
        make_labels();
        if (!made && g_px.empty()) return;  // (no picture: the game's own large map shows)
        std::lock_guard<std::mutex> l(g_lock);
        g_gen++;
        g_cx = hx, g_cy = hy;
        g_open = true;
        rt_log("worldmap: open, the hero at %.0f,%.0f, %zu towns named", hx, hy, g_labels.size());
    }
    u16 keys = mem::at<u16>(g_Pad + PAD_CONT);
    std::lock_guard<std::mutex> l(g_lock);
    g_hero[0] = hx, g_hero[1] = hy;
    g_alpha = std::min(std::max(mem::at<s32>(FieldImageMap_alpha) / 31.0f, 0.0f), 1.0f);
    // zoom: the right stick, or L (out) and R (in)
    float z = g_axis;
    if (keys & KEY_L) z += 1.0f;
    if (keys & KEY_R) z -= 1.0f;
    g_axis = 0;
    g_h = std::min(std::max(g_h * std::exp(z * 0.03f), H_MIN), H_MAX);
    // pan: a screen height in about 1.4 s
    float step = g_h * 0.012f, dx = 0, dy = 0;
    if (keys & KEY_LEFT) dx -= step;
    if (keys & KEY_RIGHT) dx += step;
    if (keys & KEY_UP) dy -= step;
    if (keys & KEY_DOWN) dy += step;
    g_cx = wrap(g_cx + dx), g_cy = wrap(g_cy + dy);
}

bool view(View& out, unsigned have) {
    std::lock_guard<std::mutex> l(g_lock);
    if (!g_open) return false;
    out.alpha = g_alpha;
    out.gen = g_gen;
    out.cx = g_cx, out.cy = g_cy, out.h = g_h;
    out.hero[0] = g_hero[0], out.hero[1] = g_hero[1];
    if (have != g_gen) {
        out.px = g_px;
        out.point = g_point;
        out.labels = g_labels;
    }
    return true;
}

}  // namespace worldmap
