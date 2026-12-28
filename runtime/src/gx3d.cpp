// Native 3D. The host's geometry FIFO decoder (pc/host/gx.cpp) hands every
// geometry command the game sends to command(); here they run through a
// geometry engine with the DS's own fixed-point math (matrices, lighting,
// texture coordinates: GBATEK's "DS 3D" chapters), but polygons are kept as
// clip-space triangles and drawn with OpenGL ES at the display's
// resolution, without the DS's 256x192 rasterizer and its limits. Textures
// are decoded from texture VRAM (all seven formats) and cached by content.
// The frame shown is the one completed by the last SWAP_BUFFERS.
#include "gx3d.h"
#include "version.h"
#include "dqv_eur.h"
#include "texnames.h"

#include <GLES3/gl32.h>
#include <sys/stat.h>
#include <zlib.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <map>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace gx3d {

// The geometry commands' parameter words, by command (GBATEK), for the
// decoder (pc/host/gx.cpp)
const u8 GEO_PARAMS[256] = {
    // 0x00
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    // 0x10
    1, 0, 1, 1, 1, 0, 16, 12, 16, 12, 9, 3, 3, 0, 0, 0,
    // 0x20
    1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0,
    // 0x30
    1, 1, 1, 1, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    // 0x40
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    // 0x50
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    // 0x60
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    // 0x70
    3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
// The vector matrix's 3x3 part as the DS reads it out (0x04000680): its 4x4's elements
const int VEC_3X3[9] = {0, 1, 2, 4, 5, 6, 8, 9, 10};
bool debug_log;  // debug: files/gxlog.txt logs each frame (main_android.cpp)
bool intro_scene;
bool book;
bool world_map;
bool world_large_map;
bool ds_wanted = true;
bool effect;
bool water_on = true;
bool water_reflect = true;
bool hd_lighting = false;
float glow = 0;
int water_debug;

namespace {

// ---------------------------------------------------------------- geometry
struct Vtx {
    float x, y, z, w;  // clip space
    float r, g, b, a;  // vertex colour (0-1), polygon alpha
    float s, t;        // texels
    float ex, ey, ez;  // eye space (position matrix only; the minimap's overhead view)
};
struct Batch {
    u32 attr, texparam, pltt;
    bool translucent;
    bool world;  // drawn with a perspective projection (the 3D world, not 2D overlays)
    u32 first, count;  // vertices (3 per triangle)
    u16 proj = 0;      // its projection matrix (Frame::projs): clip = proj x eye
    bool keep = false;  // the HD water's mirrored world: a character, mirrored whatever its slope
};
struct Frame {
    std::vector<Vtx> v;
    std::vector<Batch> b;
    std::vector<std::array<float, 16>> projs;  // column-major, as GL takes them
    s32 proj_raw[16] = {};                      // the last one, as the game set it
    float e2w[16] = {};   // eye space to the world (wide::map_world) as the frame was finished
    bool e2w_ok = false;  // (the field only)
    u32 swap = 0;  // SWAP_BUFFERS parameter: bit 0 manual translucent order, bit 1 w-buffer
    u32 seq = 0;   // its number (g_swaps)
    bool cover = false;  // a flat textured picture over the whole screen (the town map)
    float cover_alpha = 0;  // its opacity (it fades in and out)
    bool upper = false;      // the upper screen's (the 3D is drawn for each DS screen in turn)
    bool back_low = false;   // back: the lower screen's background gradient as this frame was finished
    float back[4][3] = {};   // ... its corners: up left, up right, down left, down right
};

// Whether the frame draws a flat picture over the whole screen: the town
// map (Y) is one, on the upper screen's frames only, over the field (while
// it fades in or out, translucent: the field shows through it); alpha: its
// opacity
bool covers(const Frame& f, float* alpha) {
    for (const Batch& b : f.b) {
        if (b.world || ((b.texparam >> 26) & 7) == 0) continue;
        float x0 = 9, y0 = 9, x1 = -9, y1 = -9;
        for (u32 i = b.first; i < b.first + b.count; i++) {
            const Vtx& v = f.v[i];
            if (v.w <= 0) continue;
            x0 = std::min(x0, v.x / v.w), x1 = std::max(x1, v.x / v.w);
            y0 = std::min(y0, v.y / v.w), y1 = std::max(y1, v.y / v.w);
        }
        if (x0 <= -0.99f && x1 >= 0.99f && y0 <= -0.99f && y1 >= 0.99f) {
            *alpha = b.count ? f.v[b.first].a : 1.0f;
            return true;
        }
    }
    return false;
}

// The background gradient (dss drawBackgroundGradient, the first thing a frame draws)
// has its own colours for each DS screen. One view shows both screens' frames in turn
// (the town, with the lower screen's camera): the plain ground outside the map changed
// between the two on every frame, a flicker by night, a strong flash in some places
// (reported from the Thor 2026-12-28). There the upper's frames take the lower's
// colours while they are drawn; the DS's own picture (render_ds) keeps its own.
struct SteadyBack {
    Frame* f = nullptr;
    float old[6][3];
    explicit SteadyBack(Frame& fr) {
        if (!fr.upper || !fr.back_low || fr.b.empty()) return;
        const Batch& b = fr.b[0];
        if (b.world || b.count < 6 || b.first != 0) return;
        for (u32 i = 0; i < 6; i++) {  // (its corners are the screen's)
            const Vtx& v = fr.v[i];
            if (v.w <= 0 || std::fabs(v.x / v.w) < 0.99f || std::fabs(v.y / v.w) < 0.99f) return;
        }
        f = &fr;
        for (u32 i = 0; i < 6; i++) {
            Vtx& v = fr.v[i];
            old[i][0] = v.r, old[i][1] = v.g, old[i][2] = v.b;
            const float* c = fr.back[(v.y < 0 ? 2 : 0) + (v.x > 0 ? 1 : 0)];
            v.r = c[0], v.g = c[1], v.b = c[2];
        }
    }
    ~SteadyBack() {
        for (u32 i = 0; f && i < 6; i++) f->v[i].r = old[i][0], f->v[i].g = old[i][1], f->v[i].b = old[i][2];
    }
    SteadyBack(const SteadyBack&) = delete;
    SteadyBack& operator=(const SteadyBack&) = delete;
};

Frame g_cur, g_done;
Frame g_screen[2];  // the last frame drawn for each DS screen: [0] upper, [1] lower
bool g_ready;
unsigned g_swaps;  // frames captured
bool g_skip_small;  // draw: leaves out the small batches (characters)
std::vector<u8> g_tex(512 * 1024), g_pal(128 * 1024);  // texture VRAM, texture palette VRAM as of the last swap
hw::Gx3dState g_swap_st;  // the 3D state at the last swap (g_tex, g_pal hold its VRAM)

struct Geo {
    s32 proj[16], pos[16], vec[16], tex[16], clip[16];
    s32 proj_stack[16], tex_stack[16], pos_stack[32][16], vec_stack[32][16];
    u32 pos_sp = 0, mode = 0;
    u32 proj_sp = 0, tex_sp = 0;  // (one entry each: 0 or 1)
    bool err = false;             // GXSTAT bit 15: a stack over- or underflow
    u32 viewport = 0;             // VIEWPORT's parameter
    bool clip_dirty = true;
    s16 vtx[3] = {};
    u8 color[3] = {31, 31, 31};
    s16 normal[3] = {};
    s16 raw_tc[2] = {}, tc[2] = {};
    u8 diffuse[3] = {}, ambient[3] = {}, specular[3] = {}, emission[3] = {};
    bool use_shininess = false;
    u8 shininess[128] = {};
    s32 light_dir[4][3] = {};  // towards each light (1.9)
    u8 light_color[4][3] = {};
    u32 attr = 0, cur_attr = 0, texparam = 0, pltt = 0;
    u32 prim = 0;  // BEGIN_VTXS: 0 triangles, 1 quads, 2 triangle strip, 3 quad strip
    std::vector<Vtx> strip;  // vertices since BEGIN_VTXS
} g;

void identity(s32* m) {
    memset(m, 0, 64);
    m[0] = m[5] = m[10] = m[15] = 0x1000;
}
void load4x3(s32* m, const s32* s) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 3; c++) m[r * 4 + c] = s[r * 3 + c];
        m[r * 4 + 3] = r == 3 ? 0x1000 : 0;
    }
}
void mult(s32* m, const s32* s, int rows, int cols) {  // m = s * m (s: rows x cols, 4x3 adds a w row)
    s32 t[16];
    memcpy(t, m, 64);
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < 4; c++) {
            s64 v = 0;
            for (int k = 0; k < cols; k++) v += static_cast<s64>(s[r * cols + k]) * t[k * 4 + c];
            if (cols == 3 && r == 3) v += static_cast<s64>(0x1000) * t[12 + c];
            m[r * 4 + c] = static_cast<s32>(v >> 12);
        }
}
void mult4x3(s32* m, const s32* s) {
    s32 t[16];
    memcpy(t, m, 64);
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            s64 v = 0;
            for (int k = 0; k < 3; k++) v += static_cast<s64>(s[r * 3 + k]) * t[k * 4 + c];
            if (r == 3) v += static_cast<s64>(0x1000) * t[12 + c];
            m[r * 4 + c] = static_cast<s32>(v >> 12);
        }
}
void mult3x3(s32* m, const s32* s) {
    s32 t[16];
    memcpy(t, m, 64);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 4; c++) {
            s64 v = 0;
            for (int k = 0; k < 3; k++) v += static_cast<s64>(s[r * 3 + k]) * t[k * 4 + c];
            m[r * 4 + c] = static_cast<s32>(v >> 12);
        }
}
void scale(s32* m, const s32* s) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 4; c++) m[r * 4 + c] = static_cast<s32>((static_cast<s64>(s[r]) * m[r * 4 + c]) >> 12);
}
void translate(s32* m, const s32* s) {
    for (int c = 0; c < 4; c++)
        m[12 + c] += static_cast<s32>((static_cast<s64>(s[0]) * m[c] + static_cast<s64>(s[1]) * m[4 + c] +
                                       static_cast<s64>(s[2]) * m[8 + c]) >> 12);
}

// The matrices a command in the current mode changes (mode 2: position and vector)
template <typename F>
void each(F f, bool vec_too = true) {
    if (g.mode == 0) f(g.proj);
    else if (g.mode == 3) f(g.tex);
    else {
        f(g.pos);
        if (g.mode == 2 && vec_too) f(g.vec);
    }
    if (g.mode != 3) g.clip_dirty = true;
}

s32 sx10(u32 v) { return static_cast<s32>(static_cast<s16>((v & 0x3FF) << 6) >> 6); }

// The vertex colour the NORMAL command sets (GBATEK, "DS 3D Polygon Light
// Parameters"): the material's emission, then for each light the polygon has
// switched on, its colour times the material's ambient part, its diffuse part
// (by how squarely the light falls on the surface) and its specular part (by
// how close the normal is to the half-way vector between the light and the
// line of sight, which the hardware fixes at (0,0,-1)). Directions are 1.9
// fixed point; the sums are kept as colour << 14.
void light_vertex() {
    s32 n[3];  // the normal turned by the vector matrix
    for (int i = 0; i < 3; i++) n[i] = (g.normal[0] * g.vec[i] + g.normal[1] * g.vec[4 + i] + g.normal[2] * g.vec[8 + i]) >> 12;
    s32 sum[3];
    for (int i = 0; i < 3; i++) sum[i] = g.emission[i] << 14;
    for (int l = 0; l < 4; l++) {
        if (!(g.cur_attr & (1u << l))) continue;
        const s32* to_light = g.light_dir[l];  // the way back to the light: -LightVector
        s32 facing = (to_light[0] * n[0] + to_light[1] * n[1] + to_light[2] * n[2]) >> 9;
        s32 diffuse = facing > 0 ? facing : 0;
        s32 half = (facing + n[2]) / 2;  // -HalfVector . normal
        s32 specular = half > 0 ? (half * half) >> 9 : 0;
        if (specular > 0x1FF) specular = 0x1FF;
        if (g.use_shininess) specular = g.shininess[specular >> 2] << 1;  // 128 entries, 0.8 fixed point
        for (int i = 0; i < 3; i++)
            sum[i] += (g.ambient[i] << 9) * g.light_color[l][i] + g.diffuse[i] * g.light_color[l][i] * diffuse +
                      g.specular[i] * g.light_color[l][i] * specular;
    }
    for (int i = 0; i < 3; i++) g.color[i] = static_cast<u8>(std::min(sum[i] >> 14, 31));
}

// Which side of a triangle is shown: GBATEK, "DS 3D Polygon Definitions by
// Vertices": the front's vertices go round anti-clockwise on the screen. In
// clip space that is the sign of the determinant of the three (x, y, w) rows
// (the screen area times the three w's, so no division and no trouble with
// vertices behind the eye). Returns -1 front, 1 back, 0 edge-on.
s64 facing(const Vtx& a, const Vtx& b, const Vtx& c) {
    double det = a.x * (static_cast<double>(b.y) * c.w - static_cast<double>(b.w) * c.y) -
                 a.y * (static_cast<double>(b.x) * c.w - static_cast<double>(b.w) * c.x) +
                 a.w * (static_cast<double>(b.x) * c.y - static_cast<double>(b.y) * c.x);
    return det > 0 ? -1 : det < 0 ? 1 : 0;
}

// The projection matrix as of this triangle, kept with the frame (a new entry
// when the game changed it). The DS's rows times the vertex row are GL's
// columns: the same sixteen numbers.
u16 proj_slot() {
    Frame& f = g_cur;
    if (f.projs.empty() || memcmp(f.proj_raw, g.proj, 64) != 0) {
        memcpy(f.proj_raw, g.proj, 64);
        std::array<float, 16> p;
        for (int i = 0; i < 16; i++) p[i] = g.proj[i] / 4096.0f;
        f.projs.push_back(p);
    }
    return static_cast<u16>(f.projs.size() - 1);
}

void emit(const Vtx& a, const Vtx& b, const Vtx& c, const Vtx* facing_ref = nullptr) {
    s64 f = facing_ref ? facing(facing_ref[0], facing_ref[1], facing_ref[2]) : facing(a, b, c);
    if (f < 0 && !(g.cur_attr & (1u << 7))) return;  // front not shown
    if (f > 0 && !(g.cur_attr & (1u << 6))) return;  // back not shown
    u32 alpha = (g.cur_attr >> 16) & 31;
    if (alpha == 0) return;  // wireframe: not drawn yet
    u32 fmt = (g.texparam >> 26) & 7;
    bool translucent = (alpha != 31) || ((g.texparam >> 26) & 7) == 1 || fmt == 6;
    bool world = g.proj[11] != 0;  // perspective: w from z
    u16 proj = proj_slot();
    if (g_cur.b.empty() || g_cur.b.back().attr != g.cur_attr || g_cur.b.back().texparam != g.texparam ||
        g_cur.b.back().pltt != g.pltt || g_cur.b.back().world != world || g_cur.b.back().proj != proj) {
        g_cur.b.push_back({g.cur_attr, g.texparam, g.pltt, translucent, world, static_cast<u32>(g_cur.v.size()), 0, proj});
    }
    g_cur.v.push_back(a);
    g_cur.v.push_back(b);
    g_cur.v.push_back(c);
    g_cur.b.back().count += 3;
}

void submit_vertex() {
    if (g.clip_dirty) {
        memcpy(g.clip, g.proj, 64);
        mult(g.clip, g.pos, 4, 4);
        g.clip_dirty = false;
    }
    s64 v[4] = {g.vtx[0], g.vtx[1], g.vtx[2], 0x1000};
    Vtx o;
    float* p = &o.x;
    // (in double: 64-bit integers to float go through a slow library call on 32-bit ARM)
    const double k = 1.0 / (4096.0 * 4096.0);
    double d[4] = {static_cast<double>(g.vtx[0]), static_cast<double>(g.vtx[1]), static_cast<double>(g.vtx[2]), 4096.0};
    for (int i = 0; i < 4; i++)
        p[i] = static_cast<float>((d[0] * g.clip[i] + d[1] * g.clip[4 + i] + d[2] * g.clip[8 + i] + d[3] * g.clip[12 + i]) * k);
    o.r = g.color[0] / 31.0f, o.g = g.color[1] / 31.0f, o.b = g.color[2] / 31.0f;
    o.a = ((g.cur_attr >> 16) & 31) / 31.0f;
    s32 s = g.tc[0], t = g.tc[1];
    if ((g.texparam >> 30) == 3) {
        s = static_cast<s32>((v[0] * g.tex[0] + v[1] * g.tex[4] + v[2] * g.tex[8]) >> 24) + g.raw_tc[0];
        t = static_cast<s32>((v[0] * g.tex[1] + v[1] * g.tex[5] + v[2] * g.tex[9]) >> 24) + g.raw_tc[1];
    }
    o.s = static_cast<s16>(s) / 16.0f, o.t = static_cast<s16>(t) / 16.0f;
    float* e = &o.ex;
    for (int i = 0; i < 3; i++)
        e[i] = static_cast<float>((d[0] * g.pos[i] + d[1] * g.pos[4 + i] + d[2] * g.pos[8 + i] + d[3] * g.pos[12 + i]) * k);

    auto& q = g.strip;
    q.push_back(o);
    size_t n = q.size();
    switch (g.prim) {
    case 0:
        if (n == 3) emit(q[0], q[1], q[2]), q.clear();
        break;
    case 1:
        if (n == 4) {
            if (world_map) {
                // the world map's tiles (a 16x16 cell of the tile sheet each):
                // their texture's corners 1/16 texel in, so a pixel on a tile's
                // edge never samples the next cell (a line along the edge, zoomed;
                // build_grid rounds them back)
                float cs = (q[0].s + q[1].s + q[2].s + q[3].s) / 4, ct = (q[0].t + q[1].t + q[2].t + q[3].t) / 4;
                for (Vtx& c : q) {
                    c.s += c.s < cs ? 0.0625f : c.s > cs ? -0.0625f : 0.0f;
                    c.t += c.t < ct ? 0.0625f : c.t > ct ? -0.0625f : 0.0f;
                }
            }
            Vtx ref[3] = {q[0], q[1], q[2]};
            emit(q[0], q[1], q[2], ref), emit(q[0], q[2], q[3], ref), q.clear();
        }
        break;
    case 2:
        if (n >= 3) {
            bool odd = (n - 3) & 1;
            if (odd) emit(q[n - 2], q[n - 3], q[n - 1]);
            else emit(q[n - 3], q[n - 2], q[n - 1]);
            if (n > 64) q.erase(q.begin(), q.begin() + 2);  // keep the parity
        }
        break;
    case 3:
        if (n >= 4 && (n & 1) == 0) {
            // a strip's quad: the last pair and this one, round as v0 v1 v3 v2 (GBATEK's
            // figure: each pair is one up, one down)
            Vtx ref[3] = {q[n - 4], q[n - 3], q[n - 1]};
            emit(q[n - 4], q[n - 3], q[n - 1], ref), emit(q[n - 4], q[n - 1], q[n - 2], ref);
            if (n > 64) q.erase(q.begin(), q.begin() + 2);
        }
        break;
    }
}
// MTX_PUSH, MTX_POP, MTX_STORE, MTX_RESTORE (GBATEK, "DS 3D Matrix Stack").
// The projection and texture stacks hold one matrix, with a 1-bit pointer;
// the position and vector stacks hold 31 pairs (a 32nd exists) under one
// 6-bit pointer, the upper half of its range a mirror of the lower. Touching
// an entry past the valid ones (1, or 31 to 63) sets the error flag (GXSTAT
// bit 15). Mode 1 works on the position and vector stacks, as mode 2.
void stack_op(u32 cmd, u32 param) {
    const bool coord = g.mode == 1 || g.mode == 2;
    u32& sp = g.mode == 0 ? g.proj_sp : g.mode == 3 ? g.tex_sp : g.pos_sp;
    const u32 range = coord ? 64 : 2, valid = coord ? 31 : 1;
    u32 entry;
    if (cmd == 0x11) {  // push: [S] = C, then S + 1
        entry = sp;
        sp = (sp + 1) & (range - 1);
    } else if (cmd == 0x12) {  // pop: S - N (N: -30 to 31; always 1 for one-entry stacks), then C = [S]
        s32 n = coord ? static_cast<s32>(param << 26) >> 26 : 1;
        sp = (sp - n) & (range - 1);
        entry = sp;
    } else {  // store and restore: entry N, the pointer untouched
        entry = coord ? param & 0x1F : 0;
    }
    if (entry >= valid) g.err = true;
    s32* cur = g.mode == 0 ? g.proj : g.mode == 3 ? g.tex : g.pos;
    s32* saved = g.mode == 0 ? g.proj_stack : g.mode == 3 ? g.tex_stack : g.pos_stack[entry & 0x1F];
    if (cmd == 0x11 || cmd == 0x13) {
        memcpy(saved, cur, 64);
        if (coord) memcpy(g.vec_stack[entry & 0x1F], g.vec, 64);
    } else {
        memcpy(cur, saved, 64);
        if (coord) memcpy(g.vec, g.vec_stack[entry & 0x1F], 64);
        if (g.mode != 3) g.clip_dirty = true;
    }
}

}  // namespace

FILE* dump_file;  // debug: the commands of whole frames (pc/host/gx.cpp opens it: gxdump.txt)
static bool s_dumping;  // whole frames: from one swap to the next
int dump_frames = 1;
bool dumping() { return dump_file && s_dumping; }

void command(u32 cmd, const u32* p, u32 count) {
    if (dump_file && !s_dumping) {
        if (cmd == 0x50) s_dumping = true;
    } else if (dump_file) {
        fprintf(dump_file, "%02x", cmd);
        for (u32 k = 0; k < count && k < 32; k++) fprintf(dump_file, " %08x", p[k]);
        fputc('\n', dump_file);
        if (cmd == 0x50 && --dump_frames <= 0) fclose(dump_file), dump_file = nullptr, s_dumping = false;
        else if (cmd == 0x50) fprintf(dump_file, "-- frame %u\n", mem::at<u32>(dqv::g_DisplayFrame));
    }
    const s32* sp = reinterpret_cast<const s32*>(p);
    (void)count;
    switch (cmd) {
    case 0x10: g.mode = p[0] & 3; break;
    case 0x11: case 0x12: case 0x13: case 0x14: stack_op(cmd, cmd == 0x11 ? 0 : p[0]); break;  // (push: no parameter)
    case 0x15: each([](s32* m) { identity(m); }); break;
    case 0x16: each([&](s32* m) { memcpy(m, sp, 64); }); break;
    case 0x17: each([&](s32* m) { load4x3(m, sp); }); break;
    case 0x18: each([&](s32* m) { mult(m, sp, 4, 4); }); break;
    case 0x19: each([&](s32* m) { mult4x3(m, sp); }); break;
    case 0x1A: each([&](s32* m) { mult3x3(m, sp); }); break;
    case 0x1B: each([&](s32* m) { scale(m, sp); }, false); break;
    case 0x1C: each([&](s32* m) { translate(m, sp); }); break;
    case 0x20:
        g.color[0] = p[0] & 31, g.color[1] = (p[0] >> 5) & 31, g.color[2] = (p[0] >> 10) & 31;
        break;
    case 0x21:  // normal
        g.normal[0] = static_cast<s16>(sx10(p[0])), g.normal[1] = static_cast<s16>(sx10(p[0] >> 10));
        g.normal[2] = static_cast<s16>(sx10(p[0] >> 20));
        if ((g.texparam >> 30) == 2) {
            g.tc[0] = static_cast<s16>(g.raw_tc[0] + ((static_cast<s64>(g.normal[0]) * g.tex[0] +
                                                        static_cast<s64>(g.normal[1]) * g.tex[4] +
                                                        static_cast<s64>(g.normal[2]) * g.tex[8]) >> 21));
            g.tc[1] = static_cast<s16>(g.raw_tc[1] + ((static_cast<s64>(g.normal[0]) * g.tex[1] +
                                                        static_cast<s64>(g.normal[1]) * g.tex[5] +
                                                        static_cast<s64>(g.normal[2]) * g.tex[9]) >> 21));
        }
        light_vertex();
        break;
    case 0x22:  // texcoord
        g.raw_tc[0] = static_cast<s16>(p[0] & 0xFFFF), g.raw_tc[1] = static_cast<s16>(p[0] >> 16);
        if ((g.texparam >> 30) == 1) {
            g.tc[0] = static_cast<s16>((g.raw_tc[0] * g.tex[0] + g.raw_tc[1] * g.tex[4] + g.tex[8] + g.tex[12]) >> 12);
            g.tc[1] = static_cast<s16>((g.raw_tc[0] * g.tex[1] + g.raw_tc[1] * g.tex[5] + g.tex[9] + g.tex[13]) >> 12);
        } else {
            g.tc[0] = g.raw_tc[0], g.tc[1] = g.raw_tc[1];
        }
        break;
    case 0x23:
        g.vtx[0] = static_cast<s16>(p[0] & 0xFFFF), g.vtx[1] = static_cast<s16>(p[0] >> 16);
        g.vtx[2] = static_cast<s16>(p[1] & 0xFFFF);
        submit_vertex();
        break;
    case 0x24:
        g.vtx[0] = static_cast<s16>((p[0] & 0x3FF) << 6), g.vtx[1] = static_cast<s16>((p[0] & 0xFFC00) >> 4);
        g.vtx[2] = static_cast<s16>((p[0] & 0x3FF00000) >> 14);
        submit_vertex();
        break;
    case 0x25: g.vtx[0] = static_cast<s16>(p[0] & 0xFFFF), g.vtx[1] = static_cast<s16>(p[0] >> 16), submit_vertex(); break;
    case 0x26: g.vtx[0] = static_cast<s16>(p[0] & 0xFFFF), g.vtx[2] = static_cast<s16>(p[0] >> 16), submit_vertex(); break;
    case 0x27: g.vtx[1] = static_cast<s16>(p[0] & 0xFFFF), g.vtx[2] = static_cast<s16>(p[0] >> 16), submit_vertex(); break;
    case 0x28:
        g.vtx[0] = static_cast<s16>(g.vtx[0] + sx10(p[0])), g.vtx[1] = static_cast<s16>(g.vtx[1] + sx10(p[0] >> 10));
        g.vtx[2] = static_cast<s16>(g.vtx[2] + sx10(p[0] >> 20));
        submit_vertex();
        break;
    case 0x29: g.attr = p[0]; break;
    case 0x2A: g.texparam = p[0]; break;
    case 0x2B: g.pltt = p[0] & 0x1FFF; break;
    case 0x30:
        for (int i = 0; i < 3; i++) g.diffuse[i] = (p[0] >> (5 * i)) & 31, g.ambient[i] = (p[0] >> (16 + 5 * i)) & 31;
        if (p[0] & 0x8000) memcpy(g.color, g.diffuse, 3);
        break;
    case 0x31:
        for (int i = 0; i < 3; i++) g.specular[i] = (p[0] >> (5 * i)) & 31, g.emission[i] = (p[0] >> (16 + 5 * i)) & 31;
        g.use_shininess = (p[0] & 0x8000) != 0;
        break;
    case 0x32: {  // LIGHT_VECTOR: turned by the vector matrix; kept reversed (towards the light)
        u32 l = p[0] >> 30;
        s32 d[3] = {sx10(p[0]), sx10(p[0] >> 10), sx10(p[0] >> 20)};
        for (int i = 0; i < 3; i++) g.light_dir[l][i] = -((d[0] * g.vec[i] + d[1] * g.vec[4 + i] + d[2] * g.vec[8 + i]) >> 12);
        break;
    }
    case 0x33: {
        u32 l = p[0] >> 30;
        for (int i = 0; i < 3; i++) g.light_color[l][i] = (p[0] >> (5 * i)) & 31;
        break;
    }
    case 0x34:
        for (int i = 0; i < 32; i++)
            for (int k = 0; k < 4; k++) g.shininess[i * 4 + k] = static_cast<u8>(p[i] >> (8 * k));
        break;
    case 0x60: g.viewport = p[0]; break;
    case 0x71:  // POS_TEST: its vertex becomes the current one (GBATEK; the test's result: pc/host/gx.cpp)
        g.vtx[0] = static_cast<s16>(p[0] & 0xFFFF), g.vtx[1] = static_cast<s16>(p[0] >> 16);
        g.vtx[2] = static_cast<s16>(p[1] & 0xFFFF);
        break;
    case 0x40:
        g.prim = p[0] & 3;
        g.cur_attr = g.attr;
        g.strip.clear();
        break;
    case 0x50:  // swap buffers: this frame is complete
        if (gx3d::debug_log)  // debug: each frame's size and the game's frame number
            rt_log("gx swap: %zu vertices, %zu batches, display frame %u", g_cur.v.size(), g_cur.b.size(),
                   mem::at<u32>(dqv::g_DisplayFrame));
        g_swaps++;
        // the textures as the frame is finished: the DS draws it with these (the
        // game may load the next scene's into VRAM before the picture is shown)
        hw::gx3d_state(g_swap_st, g_tex.data(), g_pal.data());
        g_cur.swap = p[0];
        g_cur.seq = g_swaps;
        {
            float target[3], dir[2];  // the camera this frame was drawn with (the HD water's world)
            g_cur.e2w_ok = wide::map_world(g_cur.e2w, target, dir);
        }
        g_cur.cover = covers(g_cur, &g_cur.cover_alpha);
        g_cur.upper = (mem::at<u32>(dqv::g_DisplayFrame) & 1) == 0;
        g_cur.back_low = mem::at<s32>(dqv::s_bgGradientEnabled) != 0;
        {
            const u32 corner[4] = {dqv::s_bgGradientBottomUpLeft, dqv::s_bgGradientBottomUpRight, dqv::s_bgGradientBottomDownLeft,
                                   dqv::s_bgGradientBottomDownRight};
            for (int i = 0; i < 4; i++)
                for (int k = 0; k < 3; k++) g_cur.back[i][k] = (mem::at<s32>(corner[i] + 4 * k) & 31) / 31.0f;
        }
        std::swap(g_cur, g_done);
        // odd frames are the lower screen's (dss::DualCameraBase::updateCameraNo)
        g_screen[mem::at<u32>(dqv::g_DisplayFrame) & 1] = g_done;
        g_cur.v.clear();
        g_cur.b.clear();
        g_cur.projs.clear();
        g_ready = true;
        break;
    default: break;
    }
}

// ---- the geometry engine's state, for what the game reads back ----
u32 geo_stat() { return ((g.pos_sp & 0x1F) << 8) | ((g.proj_sp & 1) << 13) | (g.err ? 0x8000 : 0); }
// The frame being built (cleared at its swap; the DS's counts start again then
// too): its vertices as triangles, a polygon each three. The game's frame end
// (GlobalGamePart: updateDisplay only when the vertex count is 0) reads it after
// the swap.
u32 geo_counts() {
    u32 v = static_cast<u32>(std::min<size_t>(g_cur.v.size(), 6144));
    return (std::min<u32>(v / 3, 2048)) | (v << 16);
}
void geo_ack() { g.err = false, g.proj_sp = 0, g.tex_sp = 0; }
const s32* geo_clip() {
    if (g.clip_dirty) {
        memcpy(g.clip, g.proj, 64);
        mult(g.clip, g.pos, 4, 4);
        g.clip_dirty = false;
    }
    return g.clip;
}
const s32* geo_vec() { return g.vec; }
bool ready() { return g_ready; }
unsigned swaps() { return g_swaps; }
unsigned batches() { return static_cast<unsigned>(g_done.b.size()); }

// ------------------------------------------------------------------- render
namespace {
const char* kVS = R"(#version 300 es
layout(location = 0) in vec4 clip;
layout(location = 1) in vec4 col;
layout(location = 2) in vec2 st;
layout(location = 3) in vec3 eye;
uniform int wbuffer;  // depth from w (SWAP_BUFFERS bit 1), else from z
uniform int overhead;  // 1: the minimap's view (mapm on the eye position)
uniform float flatx;   // x scale of flat pictures made for the DS's 4:3 (the town map)
uniform float flaty;   // ... and y (the world map zoomed out)
uniform int tilesnap;  // 1: the world map's tiles: corners on a 1/8 DS pixel grid (no seams between them: the
                       // fixed-point geometry leaves them up to ~1/32 pixel apart)
uniform mat4 mapm;
uniform int flipy;     // 1: DS line 0 in row 0 (render_ds: read back line by line)
uniform int reflpass;  // 1: the world mirrored in the water's plane (projm: the batch's projection)
uniform vec4 plane;
uniform mat4 projm;
out vec4 v_col;
out vec2 v_st;
out vec3 v_eye;
void main() {
    v_col = col;
    v_st = st;
    v_eye = eye;
    gl_Position = clip;
    if (tilesnap == 1) gl_Position.xy = round(clip.xy / clip.w * vec2(1024.0, 768.0)) / vec2(1024.0, 768.0) * clip.w;
    gl_Position.x *= flatx;
    gl_Position.y *= flaty;
    if (overhead == 1) gl_Position = mapm * vec4(eye, 1.0);
    else if (wbuffer == 1) gl_Position.z = (clamp(clip.w / 2048.0, 0.0, 1.0) * 2.0 - 1.0) * clip.w;
    if (reflpass == 1) gl_Position = projm * vec4(eye - 2.0 * (dot(plane.xyz, eye) + plane.w) * plane.xyz, 1.0);
    if (flipy == 1) gl_Position.y = -gl_Position.y;
}
)";
// DS polygon modes: 0 modulate, 1 decal, 2 toon/highlight, 3 shadow
const char* kFS = R"(#version 300 es
precision highp float;
precision highp int;
uniform sampler2D tex;
uniform int textured;
uniform ivec2 size;
uniform int texscale;    // the texture bound is this many times `size` (an HD replacement: hd_texture)
uniform ivec4 wrap;      // repeat s, t; flip s, t
// the lighting (lit 1): the sun's shadow map and direction (eye space), the
// flames' lights (eye space position, reach in w; colour), what is lit how
uniform int lit;
uniform int sprite;      // 1: a character (a flat figure facing the camera): no shading by its slope
uniform mat4 lightm;     // eye space to the shadow map's clip space
uniform vec3 sun;        // towards the sun
uniform float unit;      // a small length of this scene (eye units)
uniform highp sampler2DShadow shadowmap;
uniform int nlights;
// (the lights and the windows in a block of their own: the Thor's chip takes 256
// uniform vectors in a fragment shader, and these alone are 448. All vec4:
// lpos xyz and reach, lcol4 rgb; below, wc4 xyz and the beam's length, wn4 xyz
// and which of the eight glasses)
layout(std140) uniform Lights {
    vec4 lpos[128];
    vec4 lcol4[128];
    vec4 wc4[32];
    vec4 wh4[32];
    vec4 wy4[32];
    vec4 wdir4[32];
    vec4 wn4[32];
    vec4 wst[32];
};
// the windows' glass thrown along their light (a slide projector each): the
// window's middle, its half-width and half-height axes (divided by their
// lengths squared: a point's place across the pane, -1..1), the light's
// direction, the pane's normal, the beam's length, the pane's texels at its
// edges (s left, s right, t bottom, t top)
uniform int nwin;
uniform sampler2D wtex0;
uniform sampler2D wtex1;
uniform sampler2D wtex2;
uniform sampler2D wtex3;
uniform sampler2D wtex4;
uniform sampler2D wtex5;
uniform sampler2D wtex6;
uniform sampler2D wtex7;
uniform float shine;      // how bright a light itself is drawn (lit 2, 3)
// a cave: the party's lantern (its place and reach in eye space; reach 0: none)
uniform vec4 lantern;
// a battle's stage is one mesh, its sky and far hills too: the light fades out
// between these two distances from the camera, and what is further is as drawn
// (y 0: everything is lit)
uniform vec2 farfade;
uniform vec3 ambient;     // the shade's light
uniform vec3 keycol;      // the key light's (the sun, or the windows' daylight)
uniform int mode;
uniform int highlight;   // toon table as highlight (DISP3DCNT bit 1)
uniform vec3 toon[32];
uniform float alpharef;  // alpha test: shown when alpha > ref (-1: off)
in vec4 v_col;
in vec2 v_st;
uniform float dim;  // the world around a flat picture (the town map), darkened
uniform int snap;     // 1: the texture is the last HD frame, standing in for the DS's capture
uniform float snapx;  // the part of its width the capture's 256 columns show (1: all)
uniform vec4 idcol;   // debug (ids_dump): a > 0, the batch drawn in this flat colour
uniform int reflpass; // the mirrored world: what lies below the water is not mirrored, nor the
uniform int keep;     // ground or cliffs and banks (flat or leaning); characters (keep) and bridges are
uniform vec4 plane;
in vec3 v_eye;
out vec4 color;
int wrapc(int c, int n, int rep, int flip) {
    if (rep == 0) return clamp(c, 0, n - 1);
    if (flip == 0) return ((c % n) + n) % n;
    int m = ((c % (2 * n)) + 2 * n) % (2 * n);
    return m < n ? m : 2 * n - 1 - m;
}
vec3 glass(int i, vec2 st) {  // window i's pane at texel st
    ivec2 tc = ivec2(floor(st));
    int t = int(wn4[i].w + 0.5);
    if (t == 0) return texelFetch(wtex0, clamp(tc, ivec2(0), textureSize(wtex0, 0) - 1), 0).rgb;
    if (t == 1) return texelFetch(wtex1, clamp(tc, ivec2(0), textureSize(wtex1, 0) - 1), 0).rgb;
    if (t == 2) return texelFetch(wtex2, clamp(tc, ivec2(0), textureSize(wtex2, 0) - 1), 0).rgb;
    if (t == 3) return texelFetch(wtex3, clamp(tc, ivec2(0), textureSize(wtex3, 0) - 1), 0).rgb;
    if (t == 4) return texelFetch(wtex4, clamp(tc, ivec2(0), textureSize(wtex4, 0) - 1), 0).rgb;
    if (t == 5) return texelFetch(wtex5, clamp(tc, ivec2(0), textureSize(wtex5, 0) - 1), 0).rgb;
    if (t == 6) return texelFetch(wtex6, clamp(tc, ivec2(0), textureSize(wtex6, 0) - 1), 0).rgb;
    return texelFetch(wtex7, clamp(tc, ivec2(0), textureSize(wtex7, 0) - 1), 0).rgb;
}
void main() {
    vec3 fn = cross(dFdx(v_eye), dFdy(v_eye));  // the surface's normal
    if (reflpass == 1) {
        if (dot(plane.xyz, v_eye) + plane.w < 0.0) discard;
        float fl = length(fn);  // (upright walls lean 8 degrees at most, the banks 15 and more)
        if (keep == 0 && fl > 0.0 && abs(dot(fn / fl, plane.xyz)) > 0.2) discard;
    }
    vec4 v = v_col;
    if (mode == 2) {
        vec3 t = toon[int(v.r * 31.0 + 0.5)];
        v.rgb = highlight == 1 ? v.rgb : t;
    }
    vec4 c = v;
    if (textured == 1) {
        vec4 t;
        if (snap == 1) {  // the capture's 256x192 (rows down): the frame (rows up)
            t = vec4(texture(tex, vec2(0.5 + (v_st.x / 256.0 - 0.5) * snapx, 1.0 - v_st.y / 192.0)).rgb, 1.0);
        } else {
            ivec2 tc = ivec2(floor(v_st * float(texscale)));
            ivec2 ts = size * texscale;
            tc = ivec2(wrapc(tc.x, ts.x, wrap.x, wrap.z), wrapc(tc.y, ts.y, wrap.y, wrap.w));
            t = texelFetch(tex, tc, 0);
        }
        if (mode == 1) c = vec4(mix(v.rgb, t.rgb, t.a), v.a);
        else c = v * t;
        if (t.a == 0.0) discard;
    }
    if (mode == 2 && highlight == 1) c.rgb = min(c.rgb + toon[int(v_col.r * 31.0 + 0.5)], vec3(1.0));
    if (mode == 3) discard;
    if (c.a <= alpharef) discard;
    if (lit == 1) {
        float fl = length(fn);
        vec3 n = fl > 0.0 ? fn / fl : vec3(0.0, 0.0, 1.0);
        if (dot(n, v_eye) > 0.0) n = -n;  // towards the viewer
        float facing = sprite == 1 ? 1.0 : smoothstep(0.0, 0.4, dot(n, sun));
        // the shadow map, 9 taps (a character's own figure is stepped past)
        vec4 lp = lightm * vec4(v_eye + (sprite == 1 ? sun * unit * 3.0 : n * unit * 0.6), 1.0);
        vec3 sc = lp.xyz * 0.5 + 0.5;
        float sh = 1.0;
        if (sc.x > 0.0 && sc.x < 1.0 && sc.y > 0.0 && sc.y < 1.0 && sc.z < 1.0) {
            sh = 0.0;
            float tx = 1.0 / float(textureSize(shadowmap, 0).x);
            for (int j = -1; j <= 1; j++)
                for (int i = -1; i <= 1; i++)
                    sh += texture(shadowmap, vec3(sc.xy + vec2(float(i), float(j)) * tx * 1.5, sc.z - 0.0015));
            sh /= 9.0;
        }
        vec3 light = ambient + keycol * sh * facing;
        vec3 glow = vec3(0.0);
        for (int i = 0; i < nlights; i++) {
            // (a character stands in a flame's light from further off, and takes more of it)
            float d = length(lpos[i].xyz - v_eye) / (lpos[i].w * (sprite == 1 ? 1.4 : 1.0));
            float att = clamp(1.0 - d, 0.0, 1.0);
            glow += lcol4[i].rgb * att * att * (sprite == 1 ? 1.2 : 1.0);
        }
        // (lights side by side do not add up to a glare)
        light += min(glow, sprite == 1 ? vec3(0.50, 0.36, 0.20) : vec3(0.80, 0.62, 0.42));
        if (lantern.w > 0.0) {
            // (held a little above the ground: the floor around the party takes it
            // full, a wall facing away from it little)
            vec3 to = lantern.xyz - v_eye;
            float d = length(to) / lantern.w;
            float att = clamp(1.0 - d, 0.0, 1.0);
            float face = sprite == 1 ? 1.0 : 0.35 + 0.65 * clamp(dot(n, to / max(length(to), 1e-5)) * 1.6 + 0.3, 0.0, 1.0);
            light += vec3(1.00, 0.74, 0.44) * (att * att * face * (sprite == 1 ? 0.45 : 1.20));
        }
        // the windows' glass on what their beams reach
        for (int i = 0; i < nwin; i++) {
            vec3 rel = v_eye - wc4[i].xyz;
            float along = dot(rel, wn4[i].xyz) / dot(wdir4[i].xyz, wn4[i].xyz);
            if (along <= 0.0 || along >= wc4[i].w) continue;
            vec3 hr = rel - wdir4[i].xyz * along;  // where the light left the pane
            float widen = 1.0 + 0.25 * along / wc4[i].w;
            float pu = dot(hr, wh4[i].xyz) / widen, pv = dot(hr, wy4[i].xyz) / widen;
            if (abs(pu) >= 1.0 || abs(pv) >= 1.0) continue;
            vec3 g = glass(i, vec2(mix(wst[i].x, wst[i].y, pu * 0.5 + 0.5), mix(wst[i].z, wst[i].w, pv * 0.5 + 0.5)));
            // (the picture fades out along the beam and towards its sides: no hard frame)
            float fall = 1.0 - smoothstep(0.25, 1.0, along / wc4[i].w);
            float face = sprite == 1 ? 1.0 : clamp(dot(n, -wdir4[i].xyz) * 2.5, 0.0, 1.0);
            float edge = 1.0 - smoothstep(0.0, 1.0, length(max(abs(vec2(pu, pv)) - 0.55, 0.0)) / 0.45);
            light += g * (1.25 * fall * face * edge);
        }
        if (farfade.y > 0.0) light = mix(light, vec3(1.0), smoothstep(farfade.x, farfade.y, -v_eye.z));
        c.rgb *= light;
    } else if (lit == 2) {
        c.rgb *= shine;  // a light itself (a flame, a window's glass): it shines
    } else if (lit == 3) {
        // a window seen from outside by night: lamplight behind its glass
        c.rgb = mix(c.rgb * 1.6, vec3(0.98, 0.70, 0.30), 0.55);
    } else if (lit == 4) {
        c.rgb *= 1.06;  // what glows by itself in a cave (lava): as the game drew it
    }
    color = vec4(c.rgb * dim, c.a);
    if (idcol.a > 0.0) color = vec4(idcol.rgb, 1.0);
}
)";

// HD water (water_on): the game's water batches (texnames: WATER) drawn with
// waves, the sun's light on them, the colour of shallow and deep water by
// the distance to the shore, foam along it, and the world reflected in it.
// The shore is where the land's triangles cross the water's plane (in
// coordinates on that plane); on the world map, the water pixels of its tile
// sheet and their distance to land (tiles). The game's own water colour
// (light) carries its time of day and caves into it. Where the game's water is
// a see-through sheet (its polygon's alpha), so is this: the bed shows through
// it, and the reflections, glints and foam lie on it.
const char* kWaterVS = R"(#version 300 es
layout(location = 0) in vec4 clip;
layout(location = 1) in vec4 col;
layout(location = 2) in vec2 st;
layout(location = 3) in vec3 eye;
uniform int wbuffer;
uniform mat4 e2w;  // eye space to the world
uniform float flatx;
uniform float flaty;
uniform int tilesnap;
out vec4 v_col;
out vec2 v_st;
out vec3 v_eye;
out vec3 v_world;
void main() {
    v_col = col;
    v_st = st;
    v_eye = eye;
    v_world = (e2w * vec4(eye, 1.0)).xyz;
    gl_Position = clip;
    if (tilesnap == 1) gl_Position.xy = round(clip.xy / clip.w * vec2(1024.0, 768.0)) / vec2(1024.0, 768.0) * clip.w;
    gl_Position.x *= flatx;
    gl_Position.y *= flaty;
    if (wbuffer == 1) gl_Position.z = (clamp(clip.w / 2048.0, 0.0, 1.0) * 2.0 - 1.0) * clip.w;
}
)";
const char* kWaterFS = R"(#version 300 es
precision highp float;
precision highp int;
in vec4 v_col;
in vec2 v_st;
in vec3 v_eye;
in vec3 v_world;
// the world map (tiles): its ground is flat tiles from one sheet; its water
// pixels (tmask: texels to land within their tile, x17; 0 land) drawn anew,
// the rest as the game's
uniform int tiles;
uniform sampler2D atlas;
uniform sampler2D tmask;
uniform ivec2 tsize;
uniform sampler2D grid;          // the visible map's water: texels to land, x7 (seamless across tiles)
uniform vec4 gridr;              // its place: eye x, y of its corner, its size
uniform vec3 tsun;               // the sun over the world map (its flat view: x right, y down the screen)
uniform int worldok;             // v_world is the world (else waves on the plane, around po)
uniform vec3 wx, wz;             // the world's x and z axes in eye space
uniform int wdebug;              // debug (files/waterdebug.txt): 1 shore distance, 2 normal, 3 reflection
uniform sampler2D refl;          // the world mirrored in the water (screen space; alpha 0: sky)
uniform highp sampler2D edges;   // the shore: edges in plane coordinates (x0 y0 x1 y1)
uniform int nedges;
uniform int reflon;
uniform vec2 screen;
uniform float time;
uniform vec4 plane;              // eye space: normal (up), d
uniform vec3 cam, pu, pv, po;    // the camera; plane axes and origin
uniform vec3 sun, suncol, sky, deep, shallow;
uniform float light;             // the game's own water brightness (time of day, caves)
uniform float blight;            // ... its body's: a see-through sheet's own, where light has the land's shade
uniform float reach;             // the farthest any water is from the shore
uniform float foamw;
out vec4 color;
float hash(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }
float noise(vec2 p) {
    vec2 i = floor(p), f = fract(p), u = f * f * (3.0 - 2.0 * f);
    return mix(mix(hash(i), hash(i + vec2(1.0, 0.0)), u.x), mix(hash(i + vec2(0.0, 1.0)), hash(i + vec2(1.0, 1.0)), u.x), u.y);
}
float waves(vec2 p) {  // drifting octaves, each turned and faster
    float h = 0.0, a = 0.5;
    vec2 d = vec2(time * 0.30, time * 0.17);
    mat2 r = mat2(0.8, 0.6, -0.6, 0.8);
    for (int i = 0; i < 5; i++) {
        h += a * noise(p + d);
        p = r * p * 2.03;
        d = r * d * 1.35;
        a *= 0.5;
    }
    return h;
}
float shore(vec2 q) {
    float m = 1e9;
    for (int i = 0; i < nedges; i++) {
        vec4 e = texelFetch(edges, ivec2(i, 0), 0);
        vec2 ab = e.zw - e.xy;
        float t = clamp(dot(q - e.xy, ab) / max(dot(ab, ab), 1e-8), 0.0, 1.0);
        m = min(m, length(q - e.xy - ab * t));
    }
    return m;
}
void main() {
    vec3 N0 = plane.xyz, V, A, Bz;
    vec2 p, q;
    float d;
    if (tiles == 1) {
        vec4 t = texelFetch(atlas, clamp(ivec2(floor(v_st)), ivec2(0), tsize - 1), 0);
        vec2 o = floor(v_st / 16.0) * 16.0;  // the tile: its water not blended with the next one's
        float m = texture(tmask, clamp(v_st, o + 0.5, o + 15.5) / vec2(tsize)).r * 255.0 / 17.0;
        if (m < 0.5) {
            if (t.a == 0.0) discard;
            color = v_col * t;
            return;
        }
        vec2 gu = (v_eye.xy - gridr.xy) / gridr.zw;
        d = gu == clamp(gu, 0.0, 1.0) ? max(texture(grid, gu).r * 255.0 / 7.0 - 1.0, 0.0) : reach;
        N0 = vec3(0.0, 0.0, 1.0);
        // seen from the south (down the screen), looking further ahead towards the top
        float a = radians(mix(45.0, 70.0, gl_FragCoord.y / screen.y));
        V = vec3(0.0, sin(a), cos(a));
        p = v_eye.xy * 0.09;
        q = p;
        A = vec3(1.0, 0.0, 0.0), Bz = vec3(0.0, 1.0, 0.0);
    } else {
        vec3 r3 = v_eye - po;
        q = vec2(dot(r3, pu), dot(r3, pv));
        // wave space: the world's x and z (fixed to the ground), else the plane
        p = (worldok == 1 ? v_world.xz : q) * 0.55;
        A = worldok == 1 ? wx : pu, Bz = worldok == 1 ? wz : pv;
        V = normalize(cam - v_eye);
        d = nedges > 0 ? shore(q) : reach;
    }
    float e = 0.04;
    float h0 = waves(p), hx = waves(p + vec2(e, 0.0)), hy = waves(p + vec2(0.0, e));
    vec2 g = vec2(hx - h0, hy - h0) / e;
    vec3 N = normalize(N0 - (g.x * A + g.y * Bz) * 0.34);
    float ndv = clamp(dot(N, V), 0.0, 1.0);
    float fres = pow(1.0 - ndv, 4.0);
    float depth = smoothstep(0.0, 1.0, clamp(d / reach, 0.0, 1.0));
    vec3 body = mix(shallow, deep, depth) * (0.80 + 0.25 * h0) * (0.70 + 0.6 * max(dot(N, tiles == 1 ? tsun : sun), 0.0));
    // the mirrored world: things on the shore clearly, the sky faintly
    vec2 uv = gl_FragCoord.xy / screen + g * 0.004;
    vec4 rr = reflon == 1 && tiles == 0 ? texture(refl, uv) : vec4(sky, 0.0);
    vec3 rc = mix(sky, rr.rgb, rr.a);
    float F = mix(0.12 + 0.8 * fres, 0.38 + 0.5 * fres, rr.a);
    vec3 c = mix(body * light, rc, F);
    vec3 L = tiles == 1 ? tsun : sun;
    vec3 H = normalize(L + V);
    float nh = max(dot(N, H), 0.0);
    float spec = pow(nh, 900.0) * 1.3 + pow(nh, 120.0) * 0.06;
    // glints: tiny cells of the surface that catch the sun for a moment
    vec2 gc = floor(p * 70.0);
    float gt = floor(time * 6.0 + hash(gc) * 6.0);
    float glint = step(0.982, hash(gc + gt * 0.37)) * pow(nh, 110.0) * 3.0;
    vec3 lit = suncol * (spec + glint);
    c += lit;
    float foam = 0.0;
    if (nedges > 0 || tiles == 1) {
        // a thin line at the bank, and a fainter one that leaves it and fades
        float n = noise(p * 9.0 + vec2(time * 0.5, time * 0.3));
        float edge = 1.0 - smoothstep(0.0, foamw, d + (n - 0.5) * foamw * 0.9);
        float wave = fract(time * 0.35);
        float ring = (1.0 - smoothstep(0.0, foamw * 0.6, abs(d - wave * foamw * 3.0))) * (1.0 - wave) * step(0.45, n);
        foam = clamp(edge * 0.95 + ring * 0.5, 0.0, 1.0);
        c = mix(c, vec3(0.92, 0.96, 1.0) * max(light, 0.3), foam);
    }
    float a = 1.0;
    if (tiles == 0 && v_col.a < 0.99) {  // a see-through sheet: its body thin, what lies on it not
        float over = max(clamp(max(lit.r, max(lit.g, lit.b)), 0.0, 1.0), foam);
        a = 1.0 - (1.0 - v_col.a) * (1.0 - F) * (1.0 - over);
        vec3 on = mix(body * blight * v_col.a * (1.0 - F) + rc * F + lit, vec3(0.92, 0.96, 1.0) * max(light, 0.3), foam);
        c = on / max(a, 0.001);
    }
    if (wdebug > 0) a = 1.0;
    if (wdebug == 1) c = vec3(clamp(d / reach, 0.0, 1.0), foam, nedges > 0 || tiles == 1 ? 0.0 : 1.0);
    else if (wdebug == 2) c = N * 0.5 + 0.5;
    else if (wdebug == 3) c = rr.rgb * rr.a + vec3(0.0, 0.0, 0.3) * (1.0 - rr.a);
    color = vec4(c, a);
}
)";
GLuint g_wprog, g_refl_fbo, g_refl_tex, g_refl_depth, g_edge_tex;
int g_refl_w, g_refl_h;
GLint uw_flaty, uw_tilesnap;
GLint uw_e2w, uw_worldok, uw_wx, uw_wz, uw_wdebug, uw_tiles, uw_atlas, uw_tmask, uw_tsize, uw_flatx, uw_grid, uw_gridr, uw_tsun;
GLint uw_wbuffer, uw_refl, uw_edges, uw_nedges, uw_reflon, uw_screen, uw_time, uw_plane, uw_cam, uw_pu, uw_pv, uw_po, uw_sun,
    uw_suncol, uw_sky, uw_deep, uw_shallow, uw_light, uw_blight, uw_reach, uw_foamw;
GLint u_reflpass, u_plane, u_projm, u_keep;
bool g_refl_pass;  // drawing the world mirrored in the water

constexpr u8 KIND_TILES = 10;  // (beside texnames::Kind) the world map's tiles, with water among them

// The world map's tile sheet: which of its pixels are water, as texels to the
// nearest land pixel of the same tile (16 x 16), x17 (0: land), for a linear
// sampler: the coast between pixels is smooth
struct TileMask {
    GLuint tex = 0;
    u64 hash = 0;
    std::vector<u8> bits;  // 1: water, per texel
    bool water = false;
    float luma = 0;  // its water's brightness (the time of day)
};
std::unordered_map<u64, TileMask> g_tile_masks;  // by texture (texparam, palette): the one in use
// the masks made, by their water pixels (build_tile_mask): the masks in use share their textures
std::unordered_map<u64, TileMask> g_mask_cache;

// The visible part of the world map as its tiles lie (eye space: map pixels,
// y down): each water texel's distance to land over all of them, so shallows
// and foam run on across tile borders (TileMask's is one tile's)
struct Grid {
    GLuint tex = 0;
    int w = 0, h = 0;
    float x0 = 0, y0 = 0, cell = 1;  // eye space: its corner, a texel's size
    u64 sig = 0;                     // the tiles it was made from
} g_grid;

// This frame's water (render): which batches, their plane and shore
struct Water {
    const void* frame = nullptr;  // the Frame the kinds are for
    std::vector<u8> kind;         // per batch: texnames::Kind, or KIND_TILES
    bool any = false;             // anything to draw as water
    bool any3d = false;           // 3D water (the plane, shore, reflection below are for it)
    float tile_light = 1;
    float tsun[3] = {0, -0.8f, 0.6f};
    float plane[4], cam[3], pu[3], pv[3], po[3], sun[3], suncol[3], sky[3];
    float light = 1, blight = 1, reach = 1, foamw = 0.3f;
    int nedges = 0;
    std::vector<float> edges;  // 4 a boundary edge
} g_water;

GLuint g_prog, g_vao, g_vbo, g_fbo, g_color, g_depth;
// 4x multisampling: drawn into g_ms_fbo (colour and depth renderbuffers),
// resolved into g_color through g_fbo
GLuint g_ms_fbo, g_ms_color;
constexpr int SAMPLES = 4;
GLint u_flaty, u_tilesnap;
GLint u_ambient, u_keycol, u_shine, u_texscale, u_lantern, u_farfade;
GLint u_nwin;
GLuint g_lights_ubo;  // the shader's Lights block
GLint u_lit, u_sprite, u_lightm, u_sun, u_unit, u_shadowmap, u_nlights;
GLint u_textured, u_size, u_wrap, u_mode, u_highlight, u_toon, u_alpharef, u_wbuffer, u_overhead, u_mapm, u_flatx, u_dim, u_snap, u_snapx,
    u_flipy, u_idcol;
bool g_ds_pass;  // drawing the DS's own picture (render_ds): no HD stand-ins
bool g_id_pass;  // debug (ids_dump): each batch in a flat colour of its own
// the last HD frame before a screen effect (its capture of the 3D, in HD)
GLuint g_last_fbo, g_last_tex;
int g_last_w, g_last_h;
bool g_last_ok;
float g_flat = 1.0f;  // flat pictures' x scale this frame (draw)
float g_flaty = 1.0f;  // ... and y (the world map zoomed out)
float g_dim = 1.0f;   // the world's brightness around them
#if 0  // (render_map's, parked: docs/REVIEW.md OLD-4)
GLuint g_map_fbo, g_map_color, g_map_depth;
int g_map_size;
#endif
hw::Gx3dState g_last_st;
int g_w, g_h;
u32 g_frame;


struct Tex {
    GLuint id = 0;
    GLuint hd = 0;                 // its HD replacement (hd_texture), 0: none
    int hd_scale = 1;              // ... that many times its size
    u64 hash = 0;
    u32 seen = 0, checked = 0;
    u32 decoded = 0;               // g_frame when its bytes were last decoded
    float avg[3] = {0, 0, 0};      // its average colour (shown texels)
};
std::unordered_map<u64, Tex> g_cache;
std::vector<u32> g_rgba;

GLuint shader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(s, sizeof(log), nullptr, log);
        rt_log("gx3d shader: %s", log);
    }
    return s;
}

// ---------------------------------------------------------------- the lighting
// (gx3d::hd_lighting) The frame's vertices carry their eye space positions, so
// the scene can be drawn again from the sun: a depth-only pass into a shadow
// map, which the frame's shader then reads. All of it in eye space; the
// eye-to-world matrix only says where the world's up and north are.
const char* kShadowVS = R"(#version 300 es
layout(location = 0) in vec4 clip;
layout(location = 2) in vec2 st;
layout(location = 3) in vec3 eye;
uniform mat4 lightm;
out vec2 v_st;
void main() {
    v_st = st;
    gl_Position = lightm * vec4(eye, 1.0);
}
)";
const char* kShadowFS = R"(#version 300 es
precision highp float;
precision highp int;
uniform sampler2D tex;
uniform int textured;
uniform ivec2 size;
uniform ivec4 wrap;
in vec2 v_st;
int wrapc(int c, int n, int rep, int flip) {
    if (rep == 0) return clamp(c, 0, n - 1);
    if (flip == 0) return ((c % n) + n) % n;
    int m = ((c % (2 * n)) + 2 * n) % (2 * n);
    return m < n ? m : 2 * n - 1 - m;
}
void main() {
    if (textured == 1) {  // cut-outs cast their shape
        ivec2 tc = ivec2(floor(v_st));
        tc = ivec2(wrapc(tc.x, size.x, wrap.x, wrap.z), wrapc(tc.y, size.y, wrap.y, wrap.w));
        if (texelFetch(tex, tc, 0).a < 0.5) discard;
    }
}
)";
// dust in the air: soft specks drifting through the view, brighter near its middle
const char* kDustVS = R"(#version 300 es
uniform float time;
uniform float aspect;
out float v_a;
float h(float n) { return fract(sin(n * 91.345) * 47453.5453); }
void main() {
    float id = float(gl_VertexID);
    float life = fract(time * (0.015 + 0.02 * h(id + 3.0)) + h(id));
    vec2 p = vec2(h(id + 11.0), h(id + 23.0)) * 2.0 - 1.0;
    p.x += sin(time * 0.3 + id) * 0.03 + life * 0.10;
    p.y += life * 0.25 * (h(id + 5.0) - 0.3);
    v_a = sin(life * 3.14159) * (0.25 + 0.75 * h(id + 7.0));
    gl_Position = vec4(p, 0.0, 1.0);
    gl_PointSize = (2.0 + 5.0 * h(id + 13.0)) * aspect;
}
)";
const char* kDustFS = R"(#version 300 es
precision mediump float;
in float v_a;
out vec4 color;
void main() {
    float d = length(gl_PointCoord - 0.5) * 2.0;
    float a = clamp(1.0 - d, 0.0, 1.0);
    color = vec4(vec3(1.0, 0.93, 0.78) * a * a * v_a * 0.22, 0.0);
}
)";
// a window's shaft of light: the window's shape drawn out along the light,
// thin sheets added over the scene, fading with the distance from the glass
const char* kShaftVS = R"(#version 300 es
layout(location = 0) in vec3 eye;
layout(location = 1) in float fade;
layout(location = 2) in vec3 col;
uniform mat4 proj;
uniform int wbuffer;
out float v_fade;
out vec3 v_col;
void main() {
    v_fade = fade;
    v_col = col;
    gl_Position = proj * vec4(eye, 1.0);
    if (wbuffer == 1) gl_Position.z = (clamp(gl_Position.w / 2048.0, 0.0, 1.0) * 2.0 - 1.0) * gl_Position.w;
}
)";
const char* kShaftFS = R"(#version 300 es
precision mediump float;
in float v_fade;
in vec3 v_col;
out vec4 color;
void main() { color = vec4(v_col * v_fade * v_fade, 0.0); }
)";
// a light's halo: a soft round glow at the light, added over the scene (what
// stands in front hides it); its size on screen follows its distance
const char* kHaloVS = R"(#version 300 es
layout(location = 0) in vec3 eye;
layout(location = 1) in float size;   // its radius, eye units
layout(location = 2) in vec3 col;
uniform mat4 proj;
uniform int wbuffer;
uniform float vh;                      // the view's height, pixels
out vec3 v_col;
void main() {
    v_col = col;
    gl_Position = proj * vec4(eye, 1.0);
    gl_PointSize = clamp(size * proj[1][1] * vh / max(gl_Position.w, 1e-3), 2.0, 480.0);
    if (wbuffer == 1) gl_Position.z = (clamp(gl_Position.w / 2048.0, 0.0, 1.0) * 2.0 - 1.0) * gl_Position.w;
}
)";
const char* kHaloFS = R"(#version 300 es
precision mediump float;
in vec3 v_col;
out vec4 color;
void main() {
    float d = length(gl_PointCoord - 0.5) * 2.0;
    float a = clamp(1.0 - d, 0.0, 1.0);
    color = vec4(v_col * (a * a * a + 0.35 * a * a), 0.0);
}
)";
GLuint g_haloprog;
GLint ua_proj, ua_wbuffer, ua_vh;
GLuint g_shaftprog, g_shaft_vao, g_shaft_vbo;
GLint uh_proj, uh_wbuffer;
constexpr int SHADOW = 4096;
GLuint g_sprog, g_shadow_fbo, g_shadow_tex, g_dustprog;
GLint us_lightm, us_textured, us_size, us_wrap, ud_time, ud_aspect;
struct Light {
    float up[3] = {0, 1, 0};  // the world's up, eye space
    bool on = false;      // this frame is lit (prepare_light)
    float lightm[16];     // eye space to the shadow map's clip space
    float sun[3];         // towards the sun, eye space
    float unit = 1;       // a hundredth of the scene's depth from the sun
    int n = 0;            // flames and windows
    enum { kLights = 128 };  // (the shader's lpos and lcol)
    float pos[kLights][4], col[kLights][3];
    bool interior = false;  // a room: lit by its windows and flames, not by a sun overhead
    bool battle = false;    // a battle's stage
    bool cave = false;      // a cave or dungeon floor (map "d.." and not "..out"): dark, the party's lantern
    std::vector<float> blobs;  // a battle: the monsters' shadows (triangles: the picture's x y, 0, fade, darkness r g b)
    float lantern[4] = {0, 0, 0, 0};  // the lantern's place (eye space) and reach; reach 0: none
    // the windows as projectors of their glass (the frame's shader: wc, wh...)
    int nproj = 0;
    // (32 pictures of 8 glasses; 4 of 4 until 2026-11-13)
    enum { kProj = 32, kGlass = 8 };
    float wc[kProj][3], wh[kProj][3], wy[kProj][3], wdir[kProj][3], wn[kProj][3], wlen[kProj], wst[kProj][4];
    GLint wti[kProj];
    GLuint wtex[kGlass];
    int nglass = 0;
    bool night = false;     // the game's time zone is night: moonlight, lamplit windows, lights that glow
    float shine = 1.3f;     // how bright a light itself is drawn
    std::vector<float> halos;   // the lights' halos: points of (eye x y z, radius, r g b)
    std::vector<float> shafts;  // the windows' shafts: triangles of (eye x y z, fade, r g b)
    u16 shaft_proj = 0;         // their projection (Frame::projs)
    float ambient[3], keycol[3];
    std::vector<u8> emissive;  // per batch: a flame (drawn as it is)
};
Light g_light;
bool g_lit_pass;  // draw(): the frame's HD picture, lit
GLuint shader(GLenum type, const char* src);
GLuint light_program(const char* vs, const char* fs) {
    GLuint p = glCreateProgram();
    glAttachShader(p, shader(GL_VERTEX_SHADER, vs));
    glAttachShader(p, shader(GL_FRAGMENT_SHADER, fs));
    glLinkProgram(p);
    return p;
}
void light_setup() {
    g_sprog = light_program(kShadowVS, kShadowFS);
    us_lightm = glGetUniformLocation(g_sprog, "lightm");
    us_textured = glGetUniformLocation(g_sprog, "textured");
    us_size = glGetUniformLocation(g_sprog, "size");
    us_wrap = glGetUniformLocation(g_sprog, "wrap");
    g_haloprog = light_program(kHaloVS, kHaloFS);
    ua_proj = glGetUniformLocation(g_haloprog, "proj");
    ua_wbuffer = glGetUniformLocation(g_haloprog, "wbuffer");
    ua_vh = glGetUniformLocation(g_haloprog, "vh");
    g_shaftprog = light_program(kShaftVS, kShaftFS);
    uh_proj = glGetUniformLocation(g_shaftprog, "proj");
    uh_wbuffer = glGetUniformLocation(g_shaftprog, "wbuffer");
    glGenVertexArrays(1, &g_shaft_vao);
    glGenBuffers(1, &g_shaft_vbo);
    glBindVertexArray(g_shaft_vao);
    glBindBuffer(GL_ARRAY_BUFFER, g_shaft_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 28, reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 28, reinterpret_cast<void*>(12));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 28, reinterpret_cast<void*>(16));
    glBindVertexArray(0);
    g_dustprog = light_program(kDustVS, kDustFS);
    ud_time = glGetUniformLocation(g_dustprog, "time");
    ud_aspect = glGetUniformLocation(g_dustprog, "aspect");
    glGenTextures(1, &g_shadow_tex);
    glActiveTexture(GL_TEXTURE6);
    glBindTexture(GL_TEXTURE_2D, g_shadow_tex);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_DEPTH_COMPONENT24, SHADOW, SHADOW);
    {  // (the lights' and the windows' arrays lean on these: 128 lights, 32 pictures of 8 glasses)
        GLint uv = 0, units = 0;
        glGetIntegerv(GL_MAX_FRAGMENT_UNIFORM_VECTORS, &uv), glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &units);
        rt_log("gx3d: lighting: the chip takes %d uniform vectors and %d textures at once in a fragment shader", uv, units);
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    glActiveTexture(GL_TEXTURE0);
    glGenFramebuffers(1, &g_shadow_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, g_shadow_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, g_shadow_tex, 0);
    const GLenum none = GL_NONE;
    glDrawBuffers(1, &none);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // (a shadow sampler may not share its unit with the texture's sampler, lit or not)
    glUseProgram(g_prog);
    glUniform1i(u_shadowmap, 6);
    glUniform1i(u_lit, 0);
}

void setup() {
    g_prog = glCreateProgram();
    glAttachShader(g_prog, shader(GL_VERTEX_SHADER, kVS));
    glAttachShader(g_prog, shader(GL_FRAGMENT_SHADER, kFS));
    glLinkProgram(g_prog);
    u_textured = glGetUniformLocation(g_prog, "textured");
    u_size = glGetUniformLocation(g_prog, "size");
    u_lit = glGetUniformLocation(g_prog, "lit");
    u_sprite = glGetUniformLocation(g_prog, "sprite");
    u_lightm = glGetUniformLocation(g_prog, "lightm");
    u_sun = glGetUniformLocation(g_prog, "sun");
    u_unit = glGetUniformLocation(g_prog, "unit");
    u_shadowmap = glGetUniformLocation(g_prog, "shadowmap");
    u_nlights = glGetUniformLocation(g_prog, "nlights");
    u_ambient = glGetUniformLocation(g_prog, "ambient");
    u_lantern = glGetUniformLocation(g_prog, "lantern");
    u_farfade = glGetUniformLocation(g_prog, "farfade");
    u_shine = glGetUniformLocation(g_prog, "shine");
    u_texscale = glGetUniformLocation(g_prog, "texscale");
    glUseProgram(g_prog);
    glUniform1i(u_texscale, 1);
    u_nwin = glGetUniformLocation(g_prog, "nwin");
    glUniformBlockBinding(g_prog, glGetUniformBlockIndex(g_prog, "Lights"), 0);
    glGenBuffers(1, &g_lights_ubo);
    glUniform1i(glGetUniformLocation(g_prog, "wtex0"), 7);
    glUniform1i(glGetUniformLocation(g_prog, "wtex1"), 8);
    glUniform1i(glGetUniformLocation(g_prog, "wtex2"), 9);
    glUniform1i(glGetUniformLocation(g_prog, "wtex3"), 10);
    glUniform1i(glGetUniformLocation(g_prog, "wtex4"), 11);
    glUniform1i(glGetUniformLocation(g_prog, "wtex5"), 12);
    glUniform1i(glGetUniformLocation(g_prog, "wtex6"), 13);
    glUniform1i(glGetUniformLocation(g_prog, "wtex7"), 14);
    u_keycol = glGetUniformLocation(g_prog, "keycol");
    light_setup();
    u_wrap = glGetUniformLocation(g_prog, "wrap");
    u_mode = glGetUniformLocation(g_prog, "mode");
    u_highlight = glGetUniformLocation(g_prog, "highlight");
    u_toon = glGetUniformLocation(g_prog, "toon");
    u_alpharef = glGetUniformLocation(g_prog, "alpharef");
    u_wbuffer = glGetUniformLocation(g_prog, "wbuffer");
    u_overhead = glGetUniformLocation(g_prog, "overhead");
    u_flatx = glGetUniformLocation(g_prog, "flatx");
    u_flaty = glGetUniformLocation(g_prog, "flaty");
    u_tilesnap = glGetUniformLocation(g_prog, "tilesnap");
    u_dim = glGetUniformLocation(g_prog, "dim");
    u_snap = glGetUniformLocation(g_prog, "snap");
    u_snapx = glGetUniformLocation(g_prog, "snapx");
    u_mapm = glGetUniformLocation(g_prog, "mapm");
    u_flipy = glGetUniformLocation(g_prog, "flipy");
    u_idcol = glGetUniformLocation(g_prog, "idcol");
    u_reflpass = glGetUniformLocation(g_prog, "reflpass");
    u_keep = glGetUniformLocation(g_prog, "keep");
    u_plane = glGetUniformLocation(g_prog, "plane");
    u_projm = glGetUniformLocation(g_prog, "projm");
    g_wprog = glCreateProgram();
    glAttachShader(g_wprog, shader(GL_VERTEX_SHADER, kWaterVS));
    glAttachShader(g_wprog, shader(GL_FRAGMENT_SHADER, kWaterFS));
    glLinkProgram(g_wprog);
    GLint linked = 0;
    glGetProgramiv(g_wprog, GL_LINK_STATUS, &linked);
    if (!linked) rt_log("gx3d: water program not linked");
    uw_wbuffer = glGetUniformLocation(g_wprog, "wbuffer");
    uw_refl = glGetUniformLocation(g_wprog, "refl");
    uw_edges = glGetUniformLocation(g_wprog, "edges");
    uw_nedges = glGetUniformLocation(g_wprog, "nedges");
    uw_reflon = glGetUniformLocation(g_wprog, "reflon");
    uw_screen = glGetUniformLocation(g_wprog, "screen");
    uw_time = glGetUniformLocation(g_wprog, "time");
    uw_plane = glGetUniformLocation(g_wprog, "plane");
    uw_cam = glGetUniformLocation(g_wprog, "cam");
    uw_pu = glGetUniformLocation(g_wprog, "pu");
    uw_pv = glGetUniformLocation(g_wprog, "pv");
    uw_po = glGetUniformLocation(g_wprog, "po");
    uw_sun = glGetUniformLocation(g_wprog, "sun");
    uw_suncol = glGetUniformLocation(g_wprog, "suncol");
    uw_sky = glGetUniformLocation(g_wprog, "sky");
    uw_deep = glGetUniformLocation(g_wprog, "deep");
    uw_shallow = glGetUniformLocation(g_wprog, "shallow");
    uw_light = glGetUniformLocation(g_wprog, "light");
    uw_blight = glGetUniformLocation(g_wprog, "blight");
    uw_reach = glGetUniformLocation(g_wprog, "reach");
    uw_foamw = glGetUniformLocation(g_wprog, "foamw");
    uw_e2w = glGetUniformLocation(g_wprog, "e2w");
    uw_worldok = glGetUniformLocation(g_wprog, "worldok");
    uw_wx = glGetUniformLocation(g_wprog, "wx");
    uw_wz = glGetUniformLocation(g_wprog, "wz");
    uw_wdebug = glGetUniformLocation(g_wprog, "wdebug");
    uw_tiles = glGetUniformLocation(g_wprog, "tiles");
    uw_atlas = glGetUniformLocation(g_wprog, "atlas");
    uw_tmask = glGetUniformLocation(g_wprog, "tmask");
    uw_tsize = glGetUniformLocation(g_wprog, "tsize");
    uw_flatx = glGetUniformLocation(g_wprog, "flatx");
    uw_flaty = glGetUniformLocation(g_wprog, "flaty");
    uw_tilesnap = glGetUniformLocation(g_wprog, "tilesnap");
    uw_grid = glGetUniformLocation(g_wprog, "grid");
    uw_gridr = glGetUniformLocation(g_wprog, "gridr");
    uw_tsun = glGetUniformLocation(g_wprog, "tsun");
    glGenVertexArrays(1, &g_vao);
    glGenBuffers(1, &g_vbo);
    glBindVertexArray(g_vao);
    glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(Vtx), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vtx), reinterpret_cast<void*>(16));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vtx), reinterpret_cast<void*>(32));
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vtx), reinterpret_cast<void*>(40));
    glBindVertexArray(0);
    glGenFramebuffers(1, &g_fbo);
}

void target(int w, int h) {
    if (w == g_w && h == g_h) return;
    if (g_color) glDeleteTextures(1, &g_color), glDeleteRenderbuffers(1, &g_depth), glDeleteRenderbuffers(1, &g_ms_color);
    if (!g_ms_fbo) glGenFramebuffers(1, &g_ms_fbo);
    glGenTextures(1, &g_color);
    glBindTexture(GL_TEXTURE_2D, g_color);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, w, h);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_color, 0);
    glGenRenderbuffers(1, &g_ms_color);
    glBindRenderbuffer(GL_RENDERBUFFER, g_ms_color);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, SAMPLES, GL_RGBA8, w, h);
    glGenRenderbuffers(1, &g_depth);
    glBindRenderbuffer(GL_RENDERBUFFER, g_depth);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, SAMPLES, GL_DEPTH24_STENCIL8, w, h);
    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, g_ms_color);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, g_depth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) rt_log("gx3d: multisample target incomplete");
    g_w = w, g_h = h;
}

u32 rgb15(u16 c, u32 a) {  // DS colour -> RGBA8 (a: 0-31)
    u32 r = c & 31, g2 = (c >> 5) & 31, b = (c >> 10) & 31;
    r = (r << 3) | (r >> 2), g2 = (g2 << 3) | (g2 >> 2), b = (b << 3) | (b >> 2);
    return r | g2 << 8 | b << 16 | ((a << 3) | (a >> 2)) << 24;
}
u16 pal16(u32 addr) { return static_cast<u16>(g_pal[addr & 0x1FFFF] | g_pal[(addr + 1) & 0x1FFFF] << 8); }
u8 tex8(u32 addr) { return g_tex[addr & 0x7FFFF]; }

// The bytes a texture reads (its texels; palettes are hashed separately)
u64 fnv(const u8* p, size_t n, u64 h) {
    for (size_t i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001b3ull;
    return h;
}

// Decodes a texture (texparam, palette base) into g_rgba (w x h, RGBA8)
void decode(u32 tp, u32 pltt, int w, int h) {
    u32 addr = (tp & 0xFFFF) << 3, fmt = (tp >> 26) & 7;
    bool zero_clear = (tp >> 29) & 1;
    g_rgba.assign(static_cast<size_t>(w) * h, 0);
    u32 pbase = pltt << 4;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            u32 i = y * w + x, out = 0;
            switch (fmt) {
            case 1: {  // A3I5
                u8 b = tex8(addr + i);
                u32 a = b >> 5;
                out = rgb15(pal16(pbase + (b & 31) * 2), (a << 2) + (a >> 1));
                break;
            }
            case 2: {  // 4 colours
                u32 idx = (tex8(addr + (i >> 2)) >> ((i & 3) * 2)) & 3;
                out = (zero_clear && !idx) ? 0 : rgb15(pal16((pltt << 3) + idx * 2), 31);
                break;
            }
            case 3: {
                u32 idx = (tex8(addr + (i >> 1)) >> ((i & 1) * 4)) & 15;
                out = (zero_clear && !idx) ? 0 : rgb15(pal16(pbase + idx * 2), 31);
                break;
            }
            case 4: {
                u32 idx = tex8(addr + i);
                out = (zero_clear && !idx) ? 0 : rgb15(pal16(pbase + idx * 2), 31);
                break;
            }
            case 5: {  // 4x4 compressed
                u32 bx = x >> 2, by = y >> 2, block = by * (w >> 2) + bx;
                u32 baddr = addr + block * 4;
                u32 bits = tex8(baddr + (y & 3));
                u32 idx = (bits >> ((x & 3) * 2)) & 3;
                u32 slot1 = 0x20000 + ((addr & 0x1FFFF) >> 1) + (addr >= 0x40000 ? 0x10000 : 0);
                u32 pa = slot1 + block * 2;
                u16 pd = static_cast<u16>(tex8(pa) | tex8(pa + 1) << 8);
                u32 pofs = pbase + (pd & 0x3FFF) * 4, m = pd >> 14;
                u16 c0 = pal16(pofs), c1 = pal16(pofs + 2);
                auto mix = [](u16 a, u16 b, int wa, int wb, int d) {
                    u32 r = ((a & 31) * wa + (b & 31) * wb) / d, g2 = (((a >> 5) & 31) * wa + ((b >> 5) & 31) * wb) / d,
                        bb = (((a >> 10) & 31) * wa + ((b >> 10) & 31) * wb) / d;
                    return static_cast<u16>(r | g2 << 5 | bb << 10);
                };
                switch (idx) {
                case 0: out = rgb15(c0, 31); break;
                case 1: out = rgb15(c1, 31); break;
                case 2:
                    out = m == 1 ? rgb15(mix(c0, c1, 1, 1, 2), 31) : m == 3 ? rgb15(mix(c0, c1, 5, 3, 8), 31)
                                                                         : rgb15(pal16(pofs + 4), 31);
                    break;
                case 3:
                    out = m == 2 ? rgb15(pal16(pofs + 6), 31) : m == 3 ? rgb15(mix(c0, c1, 3, 5, 8), 31) : 0;
                    break;
                }
                break;
            }
            case 6: {  // A5I3
                u8 b = tex8(addr + i);
                out = rgb15(pal16(pbase + (b & 7) * 2), b >> 3);
                break;
            }
            case 7: {
                u16 c = static_cast<u16>(tex8(addr + i * 2) | tex8(addr + i * 2 + 1) << 8);
                out = (c & 0x8000) ? rgb15(c, 31) : 0;
                break;
            }
            }
            g_rgba[i] = out;
        }
}

// HD replacements: a texture the game draws can be stood in for by the same
// picture at a higher resolution (the phone version's title logo, credits and
// cards are the DS's at 4 times the size). They are files in the data folder,
// hd/<hash>.dqhd, the hash that of the DS texture's bytes and palette (as
// texture_entry computes it): "DQHD", width, height (u32 each, a whole
// multiple of the DS's), then RGBA bytes. tools/hd_pack.py makes them.
// Debug: with a texdump folder there, each texture decoded is written to it
// (<hash>_<w>x<h>.rgba), for the tool to match (not in a release).
bool hd_texture(Tex& t, u64 hash, int w, int h) {
    static const std::string dir = rt_dir();
    static int s_have = -1, s_dump = -1;
    if (s_have < 0) {
        FILE* m = fopen((dir + "/hd/index.txt").c_str(), "rb");
        s_have = m ? 1 : 0;
        if (m) fclose(m);
        FILE* d = fopen((dir + "/texdump/on.txt").c_str(), "rb");
        s_dump = d && !kRelease ? 1 : 0;
        if (d) fclose(d);
        if (s_have) rt_log("gx3d: HD replacements from %s/hd", dir.c_str());
    }
    char name[64];
    if (s_dump) {
        snprintf(name, sizeof(name), "/texdump/%016llx_%dx%d.rgba", static_cast<unsigned long long>(hash), w, h);
        if (FILE* f = fopen((dir + name).c_str(), "wb")) {
            fwrite(g_rgba.data(), 4, g_rgba.size(), f);
            fclose(f);
        }
    }
    if (t.hd) glDeleteTextures(1, &t.hd);
    t.hd = 0, t.hd_scale = 1;
    if (!s_have) return false;
    snprintf(name, sizeof(name), "/hd/%016llx.dqhd", static_cast<unsigned long long>(hash));
    FILE* f = fopen((dir + name).c_str(), "rb");
    if (!f) return false;
    u32 head[3] = {0, 0, 0};
    bool ok = fread(head, 4, 3, f) == 3 && head[0] == 0x44485144 && head[1] >= static_cast<u32>(w) && head[1] <= 4096 &&
              head[1] % static_cast<u32>(w) == 0 && head[2] == head[1] / static_cast<u32>(w) * static_cast<u32>(h);
    std::vector<u8> px;
    if (ok) {
        px.resize(static_cast<size_t>(head[1]) * head[2] * 4);
        ok = fread(px.data(), 1, px.size(), f) == px.size();
    }
    fclose(f);
    if (!ok) return false;
    glGenTextures(1, &t.hd);
    glBindTexture(GL_TEXTURE_2D, t.hd);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, static_cast<GLsizei>(head[1]), static_cast<GLsizei>(head[2]), 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    t.hd_scale = static_cast<int>(head[1]) / w;
    return true;
}

// The GL texture for (texparam, palette): decoded again when its bytes change
Tex& texture_entry(u32 tp, u32 pltt, int w, int h) {
    u32 fmt = (tp >> 26) & 7;
    u64 key = (static_cast<u64>(tp & 0x3FF0FFFF)) | static_cast<u64>(pltt) << 32;
    Tex& t = g_cache[key];
    if (t.checked != g_frame) {
        t.checked = g_frame;
        static const int bpp[8] = {0, 8, 2, 4, 8, 2, 8, 16};
        u32 addr = (tp & 0xFFFF) << 3;
        size_t n = static_cast<size_t>(w) * h * bpp[fmt] / 8;
        u64 hash = 0xcbf29ce484222325ull;
        if (addr + n <= g_tex.size()) hash = fnv(&g_tex[addr], n, hash);
        static const int pal_bytes[8] = {0, 64, 8, 32, 512, 0x4000, 16, 0};
        u32 pa = fmt == 2 ? (pltt << 3) : (pltt << 4);
        if (pal_bytes[fmt] && pa + pal_bytes[fmt] <= g_pal.size()) hash = fnv(&g_pal[pa], pal_bytes[fmt], hash);
        if (fmt == 5) {
            u32 slot1 = 0x20000 + ((addr & 0x1FFFF) >> 1) + (addr >= 0x40000 ? 0x10000 : 0);
            if (slot1 + n / 2 <= g_tex.size()) hash = fnv(&g_tex[slot1], n / 2, hash);
        }
        if (!t.id || t.hash != hash) {
            decode(tp, pltt, w, h);
            if (!t.id) glGenTextures(1, &t.id);
            glBindTexture(GL_TEXTURE_2D, t.id);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, g_rgba.data());
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            hd_texture(t, hash, w, h);
            if (static const bool s_names = test_env("DQV_TEXNAMES") != nullptr; s_names)  // testing: which texture a dump is
                rt_log("gx3d: texture %016llx %dx%d %s (model %s)", static_cast<unsigned long long>(hash), w, h, texnames::name(tp, pltt), texnames::model(tp, pltt));
            t.hash = hash;
            t.decoded = g_frame;
            float sum[3] = {0, 0, 0};
            size_t shown = 0;
            for (u32 c : g_rgba)
                if (c >> 24) sum[0] += c & 255, sum[1] += (c >> 8) & 255, sum[2] += (c >> 16) & 255, shown++;
            for (int i = 0; i < 3; i++) t.avg[i] = shown ? sum[i] / shown / 255.0f : 0.0f;
        }
    }
    t.seen = g_frame;
    return t;
}
GLuint texture(u32 tp, u32 pltt, int w, int h) { return texture_entry(tp, pltt, w, h).id; }
}  // namespace

namespace {
float g_time;  // seconds, for the water's motion
// One water batch with the water program (state as draw() gives a batch; the
// frame's water in g_water). Back to the frame's program after.
void draw_water(const Frame& f, const Batch& b, int pass, bool tiles) {
    const Water& W = g_water;
    glUseProgram(g_wprog);
    glUniform1i(uw_tiles, tiles ? 1 : 0);
    glUniform1f(uw_flatx, b.world ? 1.0f : g_flat);
    glUniform1f(uw_flaty, b.world ? 1.0f : g_flaty);
    glUniform1i(uw_tilesnap, world_map && !b.world ? 1 : 0);
    if (tiles) {
        int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, texture(b.texparam, b.pltt, tw, th));
        glActiveTexture(GL_TEXTURE4);
        glBindTexture(GL_TEXTURE_2D, g_tile_masks[static_cast<u64>(b.texparam) | static_cast<u64>(b.pltt) << 32].tex);
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, g_grid.tex);
        glActiveTexture(GL_TEXTURE0);
        glUniform1i(uw_atlas, 3);
        glUniform1i(uw_tmask, 4);
        glUniform1i(uw_grid, 5);
        glUniform2i(uw_tsize, tw, th);
        glUniform4f(uw_gridr, g_grid.x0, g_grid.y0, g_grid.cell * g_grid.w, g_grid.cell * g_grid.h);
        glUniform3fv(uw_tsun, 1, W.tsun);
    }
    glUniform1i(uw_wbuffer, (f.swap >> 1) & 1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, g_refl_tex);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, g_edge_tex);
    glActiveTexture(GL_TEXTURE0);
    glUniform1i(uw_refl, 1);
    glUniform1i(uw_edges, 2);
    glUniform1i(uw_nedges, W.nedges);
    glUniform1i(uw_reflon, water_reflect && g_refl_tex ? 1 : 0);
    glUniform2f(uw_screen, static_cast<float>(g_w), static_cast<float>(g_h));
    glUniform1f(uw_time, g_time);
    glUniform4fv(uw_plane, 1, W.plane);
    glUniform3fv(uw_cam, 1, W.cam);
    glUniform3fv(uw_pu, 1, W.pu);
    glUniform3fv(uw_pv, 1, W.pv);
    glUniform3fv(uw_po, 1, W.po);
    glUniform3fv(uw_sun, 1, W.sun);
    glUniform3fv(uw_suncol, 1, W.suncol);
    glUniform3fv(uw_sky, 1, W.sky);
    glUniform3f(uw_deep, 0.05f, 0.26f, 0.56f);
    glUniform3f(uw_shallow, 0.12f, 0.56f, 0.64f);
    glUniform1f(uw_light, tiles ? W.tile_light : W.light);
    glUniform1f(uw_blight, tiles ? W.tile_light : W.blight);
    glUniform1f(uw_reach, tiles ? 12.0f : W.reach);  // (tiles: texels)
    glUniform1f(uw_foamw, tiles ? 1.3f : W.foamw);
    static const float kIdentity[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    glUniformMatrix4fv(uw_e2w, 1, GL_FALSE, f.e2w_ok ? f.e2w : kIdentity);
    glUniform1i(uw_worldok, f.e2w_ok ? 1 : 0);
    // the world's x and z axes in eye space: the rows of e2w's turn
    glUniform3f(uw_wx, f.e2w[0], f.e2w[4], f.e2w[8]);
    glUniform3f(uw_wz, f.e2w[2], f.e2w[6], f.e2w[10]);
    glUniform1i(uw_wdebug, water_debug);
    glDepthFunc((b.attr & (1u << 14)) ? GL_LEQUAL : GL_LESS);
    glDepthMask((pass == 0 || (b.attr & (1u << 11))) ? GL_TRUE : GL_FALSE);
    // (a see-through sheet: once a pixel, as the DS's polygon IDs have it; draw() below)
    const u32 alpha = (b.attr >> 16) & 31;
    if (pass == 1 && alpha != 0 && alpha != 31) {
        glStencilFunc(GL_NOTEQUAL, static_cast<GLint>(0x40 | ((b.attr >> 24) & 0x3F)), 0x7F);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    } else {
        glStencilFunc(GL_ALWAYS, 0, 0xFF);
        glStencilOp(GL_KEEP, GL_KEEP, pass == 0 ? GL_REPLACE : GL_KEEP);
    }
    glDrawArrays(GL_TRIANGLES, static_cast<GLint>(b.first), static_cast<GLsizei>(b.count));
    glUseProgram(g_prog);
}
}  // namespace

// Stained glass: a window's texture with strong colours of three or more
// hues apart from each other (the abbey church's "sbowind2": red and yellow,
// green, blue; "wd1" has a yellow frame and purple glass: two). Only such a window's picture is
// thrown on the floor; a plain one gives its light alone (the owner,
// 2026-11-13: an inn's window lay on the floor as a picture of itself).
bool stained_glass(u32 tp, u32 pltt) {
    static std::unordered_map<u64, bool> s_known;
    u64 key = static_cast<u64>(tp & 0x3FF0FFFF) << 32 | pltt;
    auto it = s_known.find(key);
    if (it != s_known.end()) return it->second;
    if (s_known.size() > 2048) s_known.clear();
    int tw = 8 << ((tp >> 20) & 7), th = 8 << ((tp >> 23) & 7);
    decode(tp, pltt, tw, th);
    int hue[12] = {}, solid = 0;
    for (size_t i = 0; i < static_cast<size_t>(tw) * th && i < g_rgba.size(); i++) {
        u32 c = g_rgba[i];
        int r = c & 255, g = (c >> 8) & 255, b = (c >> 16) & 255;
        if (!(c >> 24)) continue;
        solid++;
        int mx = std::max(r, std::max(g, b)), mn = std::min(r, std::min(g, b));
        if (mx - mn < 70 || mx < 110) continue;
        float h = mx == r ? static_cast<float>(g - b) / (mx - mn) : mx == g ? 2.0f + static_cast<float>(b - r) / (mx - mn) : 4.0f + static_cast<float>(r - g) / (mx - mn);
        if (h < 0) h += 6;
        hue[static_cast<int>(h * 2) % 12]++;
    }
    int kinds = 0;  // (runs of neighbouring hues, each a fiftieth of the texture or more)
    for (int k = 0; k < 12; k++) kinds += hue[k] * 50 >= solid && hue[(k + 11) % 12] * 50 < solid;
    bool is = solid && kinds >= 3;
    rt_log("gx3d: lighting: window texture %s: %s glass", texnames::name(tp, pltt), is ? "stained" : "plain");
    return s_known[key] = is;
}

// Draws a frame's batches (map: the world only, through the overhead view)
// A window painted in a wall's texture (most houses: "mdinwl2" is a stone
// wall with its window in it, no texture of the window's own): the texture's
// patch of dark grey glass in a wall of some colour. Found once a texture
// (walls only: their names have "wl"): the texels of next to no colour, not
// bright; rows and columns that are mostly
// such (a grey band: a skirting, a shadow) are left out; what remains must be
// a compact patch, neither a speck nor most of the texture.
struct Pane {
    bool found = false;
    float sc = 0, tc = 0, hw = 0, hh = 0;  // its middle and half sizes, texels
    float avg[3] = {1, 1, 1};              // its colour
};
const Pane& painted_pane(u32 tp, u32 pltt) {
    static std::unordered_map<u64, Pane> s_panes;
    u64 key = static_cast<u64>(tp & 0x3FF0FFFF) << 32 | pltt;
    auto it = s_panes.find(key);
    if (it != s_panes.end()) return it->second;
    if (s_panes.size() > 2048) s_panes.clear();
    Pane& pane = s_panes[key];
    int tw = 8 << ((tp >> 20) & 7), th = 8 << ((tp >> 23) & 7);
    if (tw < 16 || th < 16 || tw > 128 || th > 128) return pane;
    decode(tp, pltt, tw, th);
    if (g_rgba.size() < static_cast<size_t>(tw) * th) return pane;
    // (glass: dark greys, 211818 to 6b6363 in the Fortuna inn's, the wall's browns
    // have far more colour. Tried so first; then, nothing found, wider: the pale
    // warm glass of "mhordwl4b" in a cream wall. 2026-11-12)
    int x0 = tw, x1 = -1, y0 = th, y1 = -1, count = 0;
    float sum[3] = {0, 0, 0};
    auto look = [&](int sat, int top) -> bool {
        x0 = tw, x1 = -1, y0 = th, y1 = -1, count = 0, sum[0] = sum[1] = sum[2] = 0;
        std::vector<u8> mask(static_cast<size_t>(tw) * th, 0);
        int total = 0;
        for (int y = 0; y < th; y++)
            for (int x = 0; x < tw; x++) {
                u32 c = g_rgba[static_cast<size_t>(y) * tw + x];
                int r = c & 255, g = (c >> 8) & 255, b = (c >> 16) & 255, a = c >> 24;
                int mx = std::max(r, std::max(g, b)), mn = std::min(r, std::min(g, b)), lum = (r + g + b) / 3;
                if (a && mx - mn <= sat && lum >= 20 && lum <= top) mask[static_cast<size_t>(y) * tw + x] = 1, total++;
            }
        if (total > tw * th / 2) return false;  // (a grey texture: stone, iron)
        for (int y = 0; y < th; y++) {
            int n = 0;
            for (int x = 0; x < tw; x++) n += mask[static_cast<size_t>(y) * tw + x];
            if (n * 4 >= tw * 3)
                for (int x = 0; x < tw; x++) mask[static_cast<size_t>(y) * tw + x] = 0;
        }
        for (int x = 0; x < tw; x++) {
            int n = 0;
            for (int y = 0; y < th; y++) n += mask[static_cast<size_t>(y) * tw + x];
            if (n * 4 >= th * 3)
                for (int y = 0; y < th; y++) mask[static_cast<size_t>(y) * tw + x] = 0;
        }
        // the largest patch of them (texels within three of each other are one patch:
        // the panes between a window's bars), not as wide as the texture (a band
        // broken by a doorstep is no window)
        {
            std::vector<int> label(mask.size(), 0), stack;
            int best = 0, best_n = 0, next = 0;
            for (int sy = 0; sy < th; sy++)
                for (int sx = 0; sx < tw; sx++) {
                    if (!mask[static_cast<size_t>(sy) * tw + sx] || label[static_cast<size_t>(sy) * tw + sx]) continue;
                    int id = ++next, n = 0, bx0 = sx, bx1 = sx;
                    stack.assign(1, sy * tw + sx);
                    label[static_cast<size_t>(sy) * tw + sx] = id;
                    while (!stack.empty()) {
                        int at = stack.back(), cx = at % tw, cy = at / tw;
                        stack.pop_back();
                        n++, bx0 = std::min(bx0, cx), bx1 = std::max(bx1, cx);
                        for (int yy = std::max(0, cy - 3); yy <= std::min(th - 1, cy + 3); yy++)
                            for (int xx = std::max(0, cx - 3); xx <= std::min(tw - 1, cx + 3); xx++) {
                                size_t o = static_cast<size_t>(yy) * tw + xx;
                                if (mask[o] && !label[o]) label[o] = id, stack.push_back(static_cast<int>(o));
                            }
                    }
                    if (n > best_n && (bx1 - bx0 + 1) * 5 < tw * 4) best_n = n, best = id;
                }
            for (int y = 0; best && y < th; y++)
                for (int x = 0; x < tw; x++)
                    if (label[static_cast<size_t>(y) * tw + x] == best) {
                        u32 c = g_rgba[static_cast<size_t>(y) * tw + x];
                        sum[0] += c & 255, sum[1] += (c >> 8) & 255, sum[2] += (c >> 16) & 255;
                        x0 = std::min(x0, x), x1 = std::max(x1, x), y0 = std::min(y0, y), y1 = std::max(y1, y), count++;
                    }
        }
        int bw = x1 - x0 + 1, bh = y1 - y0 + 1;
        if (count * 50 < tw * th || bw < 5 || bh < 5 || bw * bh * 5 > tw * th * 3 || count * 10 < bw * bh * 3) return false;
        // (a window is set in the wall, clear of the floor and of the texture's edges:
        // a patch reaching one is a stone skirting or a band of plaster, "mbinwl1"
        // and "mhordwl3"'s; 2026-11-12)
        if (y1 >= th - 2 || y0 == 0 || x0 == 0 || x1 == tw - 1) return false;
        return true;
    };
    if (!look(16, 150) && !look(30, 215)) return pane;
    int bw = x1 - x0 + 1, bh = y1 - y0 + 1;
    pane.found = true;
    pane.sc = (x0 + x1 + 1) / 2.0f, pane.tc = (y0 + y1 + 1) / 2.0f, pane.hw = bw / 2.0f, pane.hh = bh / 2.0f;
    for (int k = 0; k < 3; k++) pane.avg[k] = sum[k] / count / 255.0f;
    rt_log("gx3d: lighting: a window painted in %s: texels %d..%d, %d..%d of %dx%d", texnames::name(tp, pltt), x0, x1, y0, y1, tw, th);
    return pane;
}

// The frame's lighting: the sun's view of the scene (an orthographic box
// around what the camera sees) and the flames. False: this frame is not lit
// (no field camera, the world map, the intro, a screen effect).
bool prepare_light(const Frame& f, const hw::Gx3dState& st) {
    Light& L = g_light;
    L.on = false;
    glow = 0;
    // (a battle has no field camera: its stage is lit from the camera's own
    // left and above, the camera taken as looking a little down)
    const bool battle = !f.e2w_ok && wide::battle();
    if (!hd_lighting || (!f.e2w_ok && !battle) || world_map || intro_scene || effect || f.v.empty()) return false;
    // the world's axes in eye space (the rows of eye-to-world's rotation)
    auto axis = [&](int r, float* o) {
        float x = f.e2w[r], y = f.e2w[4 + r], z = f.e2w[8 + r], l = std::sqrt(x * x + y * y + z * z);
        if (l <= 0) return false;
        o[0] = x / l, o[1] = y / l, o[2] = z / l;
        return true;
    };
    float X[3] = {1, 0, 0}, Y[3] = {0, 0.985f, 0.17f}, Z[3] = {0, -0.17f, 0.985f};
    if (!battle && (!axis(0, X) || !axis(1, Y) || !axis(2, Z))) return false;
    // The lights, by their textures' names in the game's models (texnames):
    // flames (a candle: rousoku, a lamp or light: akari, a torch: taimatu, a
    // bonfire: kagari, a hearth: danro, fire: honoo, fire) glow warm and close;
    // windows (wind, mado) let the day in.
    L.n = 0;
    L.nproj = 0, L.nglass = 0;
    L.shafts.clear();
    L.halos.clear();
    L.blobs.clear();
    // the game's time zone (DqvStageFlags: 1 morning, 2 day, 3 evening, 4 night)
    L.night = mem::at<s32>(dqv::StageFlags + dqv::STAGE_TIME_ZONE) == 4;
    // A room or the open air, by the map's name (data/map: "sbout", "mdout"
    // are outside; "sbf1a" a floor, "dab1" a basement or cave, "..ido" a well,
    // "..in1" an inside). The story's own maps (ev01..) by the black the DS
    // leaves around a room.
    {
        static unsigned s_count = ~0u;
        static bool s_inside, s_cave, s_stage_night;
        unsigned count = 0;
        std::string name = wide::stage(&count);
        if (count != s_count) {
            s_count = count;
            size_t slash = name.find_last_of('/');
            std::string base = slash == std::string::npos ? name : name.substr(slash + 1);
            for (char& ch : base) ch = static_cast<char>(ch >= 'A' && ch <= 'Z' ? ch + 32 : ch);
            if (base.compare(0, 9, "data_map_") == 0) base = base.substr(9);  // (wide::stage: the folder and the name as one)
            if (base.compare(0, 12, "data_btlmap_") == 0) base = base.substr(12);
            if (base.empty() || base.compare(0, 2, "ev") == 0) s_inside = (st.clear1 & 0x7FFF) == 0;
            else s_inside = base.find("out") == std::string::npos;
            s_cave = s_inside && base[0] == 'd';  // (data/MAP/_list.txt: d: the dungeons)
            // a battle's stage: "btl_pl_d" (plain, day; _e evening, _n night) and the
            // towns' ("btlt..") are the open air, the others (btld: dungeons, btlc: castles) rooms
            if (base.compare(0, 3, "btl") == 0) s_inside = base[3] != '_' && base[3] != 't', s_cave = false;
            s_stage_night = base.size() > 2 && base.compare(base.size() - 2, 2, "_n") == 0;
            rt_log("gx3d: lighting: map %s is %s", base.c_str(), s_cave ? "a cave" : s_inside ? "a room" : "outside");
        }
        L.interior = s_inside;
        L.cave = s_cave;
        L.lantern[3] = 0;
        L.battle = battle;
        // (a battle's time is its stage's: the game's clock can say night over a day stage)
        if (battle) L.night = s_stage_night;
    }
    L.emissive.assign(f.b.size(), 0);
    float wsum[3] = {0, 0, 0}, all[3] = {0, 0, 0};
    int nwin = 0, nsun = 0;  // (nsun: the windows the sun shines in at)
    // The day comes in at every window from the one sun the open air has (fixed
    // in the world: from the west and a little south, high), so all the beams
    // of a room, and of a town's rooms, run the same way: `ray` is the way the
    // sunlight travels. A window turned to the sun throws a beam and its
    // glass's picture along it; one turned away gives the sky's soft light
    // only. (Until 2026-11-12 each window threw its own beam straight out of
    // its wall: beams crossing each other in one room.)
    float ray[3];
    {
        float rl = std::sqrt(0.55f * 0.55f + 0.80f * 0.80f + 0.45f * 0.45f);
        for (int k = 0; k < 3; k++) ray[k] = -(-0.55f * X[k] + 0.80f * Y[k] + 0.45f * Z[k]) / rl;
    }
    size_t nall = 0, molten = 0;  // (molten: vertices of ground that glows)
    float span[3][2] = {{1e30f, -1e30f}, {1e30f, -1e30f}, {1e30f, -1e30f}};
    for (const Batch& b : f.b) {
        if (!b.world) continue;
        for (u32 i = b.first; i < b.first + b.count; i++) {
            const float p[3] = {f.v[i].ex, f.v[i].ey, f.v[i].ez};
            if (f.v[i].w <= 0 || std::fabs(f.v[i].x) > f.v[i].w * 1.6f || std::fabs(f.v[i].y) > f.v[i].w * 1.6f) continue;
            for (int k = 0; k < 3; k++) all[k] += p[k], span[k][0] = std::min(span[k][0], p[k]), span[k][1] = std::max(span[k][1], p[k]);
            nall++;
        }
    }
    if (nall < 12) return false;
    for (float& v : all) v /= static_cast<float>(nall);
    float scene = std::sqrt((span[0][1] - span[0][0]) * (span[0][1] - span[0][0]) + (span[1][1] - span[1][0]) * (span[1][1] - span[1][0]) +
                            (span[2][1] - span[2][0]) * (span[2][1] - span[2][0]));
    // (A room's size is the largest seen of it since the map was entered: the
    // lights' reach and the beams' length are measured by it, and what the
    // camera has in view changes as it turns. 2026-11-13)
    if (!battle) {
        static unsigned s_scene_map = ~0u;
        static float s_scene;
        unsigned sc = 0;
        wide::stage(&sc);
        if (sc != s_scene_map) s_scene_map = sc, s_scene = 0;
        s_scene = std::max(s_scene, scene);
        // (in steps of a quarter: the size creeping up as the camera turns would
        // rescale the shadow map's texels each frame)
        scene = std::pow(1.25f, std::ceil(std::log(std::max(s_scene, 1e-3f)) / std::log(1.25f)));
    }
    // The lights' reach and the beams' length are measured by `reach`: a room of
    // middling size's, the same from wherever the camera looks (by the size of
    // what is seen until 2026-11-13: turned to look down the abbey church's
    // length, on the Thor, every light reached twice as far and the room went
    // bright and flat). A battle's stage: as seen.
    const float reach = battle ? scene : L.interior ? 18.0f : 24.0f;
    // a flame's or a window's light as found this frame (eye space), or kept by the map (the world)
    struct Found {
        float pos[3], at[3];  // where its light is centred; the lamp or pane itself
        float size, tint[3];
        int kind;  // 0 a flame, 1 a lamplit window seen from outside, 2 a window from inside
        bool painted;  // (a window painted in its wall's texture: its glass is given a glow)
        bool used;     // (one of those in use last frame)
        u32 seen;
    };
    std::vector<Found> found;
    // a room's window the day comes in at (eye space): its middle, the way it faces
    // into the room, its level axis and half sizes, its pane's texels at the edges
    struct Win {
        float c[3], in[3], h[3], stv[4], tint[3], eh, ey, size;
        GLuint tex;
        u16 proj;
        bool painted, stained;
        const char* name;
        u32 seen;
    };
    std::vector<Win> wins;
    static const bool texlog_on = test_env("DQV_TEXLOG") != nullptr;  // testing: the lights' and the room's texture names, once a map
    static unsigned s_logged = ~0u;
    unsigned logcount = 0;
    wide::stage(&logcount);
    const bool texlog = texlog_on && logcount != s_logged;
    s_logged = logcount;
    if (texlog)
        for (const Batch& b : f.b)
            if (b.world && ((b.texparam >> 26) & 7))
                rt_log("gx3d: lighting: texture %s (model %s), %u vertices", texnames::name(b.texparam, b.pltt), texnames::model(b.texparam, b.pltt), b.count);
    for (size_t bi = 0; bi < f.b.size(); bi++) {
        const Batch& b = f.b[bi];
        u32 fmt = (b.texparam >> 26) & 7;
        if (!b.world || !fmt || b.count < 3) continue;
        const char* tn = texnames::name(b.texparam, b.pltt);
        const char* mn0 = texnames::model(b.texparam, b.pltt);
        static const char* const kFlames[] = {"rousoku", "akari", "taimatu", "kagari", "danro", "honoo", "fire"};
        static const char* const kWindows[] = {"wind", "mado"};
        bool flame = false, window = false;
        for (const char* k : kFlames) flame = flame || strstr(tn, k) || strstr(mn0, k);
        for (const char* k : kWindows) window = window || strstr(tn, k);
        if (strstr(tn, "kamado")) window = false;  // (a stove, not a window: "mado")
        // ("wd1", "wd02", "mlinwd1", "inchwd1": the windows of the first village's and
        // other houses, "wd" and a number; "mcinwdki01" is not one. 2026-11-12)
        for (const char* q = strstr(tn, "wd"); q && !window; q = strstr(q + 2, "wd"))
            window = q[2] >= '0' && q[2] <= '9';
        // a window painted in a wall's texture (a room by day; walls only: see below)
        const Pane* pane = nullptr;
        if (!flame && !window && L.interior && !L.cave && !battle && !L.night && b.count >= 6 && strstr(tn, "wl")) {
            const Pane& pn = painted_pane(b.texparam, b.pltt);
            if (pn.found) pane = &pn, window = true;
        }
        if (!L.interior && !L.night) window = false;  // (seen from outside by day a window gives no light)
        if (L.cave && !flame && b.count > 12) {
            // lava and the like: a ground texture bright and red or orange all over glows by itself
            int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
            const Tex& gt = texture_entry(b.texparam, b.pltt, tw, th);
            if (gt.avg[0] > 0.62f && gt.avg[1] > 0.22f && gt.avg[1] < gt.avg[0] * 0.80f && gt.avg[2] < gt.avg[0] * 0.45f) {
                L.emissive[bi] = 3;
                molten += b.count;
            }
        }
        const bool beams = window && L.interior && !L.night;  // the day comes in through it
        const bool lamplit = window && !L.interior;           // seen from outside by night
        if (!flame && !window) continue;
        if (texlog) rt_log("gx3d: lighting: %s %s (model %s), %u vertices", flame ? "flame" : "window", tn, mn0, b.count);
        // The game draws all the lamps (or windows) of one kind in a room as one
        // batch: its triangles are sorted into pieces, each a lamp or a window
        // of its own (a triangle joins the piece whose box, grown by the
        // triangle's size, holds its middle). One light at the batch's middle
        // stood between the lamps, by the party, and moved as the camera turned
        // some of them out of the picture; one window's beam spanned them all.
        struct PV { float ex, ey, ez, s, t; };
        struct Piece { float lo[3], hi[3]; std::vector<PV> pv; };
        std::vector<Piece> pieces;
        // (a painted window: where the texture's pane falls in each upright triangle
        // of the wall, the texture repeating along it; a rectangle of the pane's size
        // there stands for the window)
        for (u32 i = b.first; pane && i + 3 <= b.first + b.count && pieces.size() < 64; i += 3) {
            const Vtx &v0 = f.v[i], &v1 = f.v[i + 1], &v2 = f.v[i + 2];
            float d1[3] = {v1.ex - v0.ex, v1.ey - v0.ey, v1.ez - v0.ez}, d2[3] = {v2.ex - v0.ex, v2.ey - v0.ey, v2.ez - v0.ez};
            float du1 = v1.s - v0.s, dv1 = v1.t - v0.t, du2 = v2.s - v0.s, dv2 = v2.t - v0.t, det = du1 * dv2 - du2 * dv1;
            if (std::fabs(det) < 1e-4f) continue;
            float nn[3] = {d1[1] * d2[2] - d1[2] * d2[1], d1[2] * d2[0] - d1[0] * d2[2], d1[0] * d2[1] - d1[1] * d2[0]};
            float nl = std::sqrt(nn[0] * nn[0] + nn[1] * nn[1] + nn[2] * nn[2]);
            if (nl <= 0 || std::fabs(nn[0] * Y[0] + nn[1] * Y[1] + nn[2] * Y[2]) > nl * 0.35f) continue;  // (a wall stands upright)
            float ps[3], pt[3];  // the wall's length of a texel across and down
            for (int k = 0; k < 3; k++) ps[k] = (d1[k] * dv2 - d2[k] * dv1) / det, pt[k] = (d2[k] * du1 - d1[k] * du2) / det;
            int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
            float smin = std::min(v0.s, std::min(v1.s, v2.s)), smax = std::max(v0.s, std::max(v1.s, v2.s));
            float tmin = std::min(v0.t, std::min(v1.t, v2.t)), tmax = std::max(v0.t, std::max(v1.t, v2.t));
            for (float S = pane->sc + std::floor((smin - pane->sc) / tw) * tw; S <= smax; S += tw)
                for (float T = pane->tc + std::floor((tmin - pane->tc) / th) * th; T <= tmax; T += th) {
                    float a1 = ((S - v0.s) * dv2 - (T - v0.t) * du2) / det, a2 = ((T - v0.t) * du1 - (S - v0.s) * dv1) / det;
                    if (a1 < -0.01f || a2 < -0.01f || a1 + a2 > 1.01f) continue;
                    float c[3] = {v0.ex + d1[0] * a1 + d2[0] * a2, v0.ey + d1[1] * a1 + d2[1] * a2, v0.ez + d1[2] * a1 + d2[2] * a2};
                    bool dup = false;
                    for (const Piece& q : pieces) dup = dup || (c[0] > q.lo[0] && c[0] < q.hi[0] && c[1] > q.lo[1] && c[1] < q.hi[1] && c[2] > q.lo[2] && c[2] < q.hi[2]);
                    if (dup || pieces.size() >= 64) continue;
                    Piece pc{{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}, {}};
                    static const float cs[6] = {-1, 1, 1, -1, 1, -1}, ct[6] = {-1, -1, 1, -1, 1, 1};  // two triangles
                    for (int q = 0; q < 6; q++) {
                        PV v{0, 0, 0, S + cs[q] * pane->hw, T + ct[q] * pane->hh};
                        float* e[3] = {&v.ex, &v.ey, &v.ez};
                        for (int k = 0; k < 3; k++) {
                            *e[k] = c[k] + ps[k] * cs[q] * pane->hw + pt[k] * ct[q] * pane->hh;
                            pc.lo[k] = std::min(pc.lo[k], *e[k] - 1e-3f), pc.hi[k] = std::max(pc.hi[k], *e[k] + 1e-3f);
                        }
                        pc.pv.push_back(v);
                    }
                    pieces.push_back(pc);
                }
        }
        for (u32 i = b.first; !pane && i + 3 <= b.first + b.count; i += 3) {
            float m[3] = {0, 0, 0}, lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
            for (u32 j = i; j < i + 3; j++) {
                const float p[3] = {f.v[j].ex, f.v[j].ey, f.v[j].ez};
                for (int k = 0; k < 3; k++) m[k] += p[k] / 3, lo[k] = std::min(lo[k], p[k]), hi[k] = std::max(hi[k], p[k]);
            }
            float grow = std::max(hi[0] - lo[0], std::max(hi[1] - lo[1], hi[2] - lo[2])) * 1.2f;
            Piece* into = nullptr;
            for (Piece& q : pieces)
                if (m[0] > q.lo[0] - grow && m[0] < q.hi[0] + grow && m[1] > q.lo[1] - grow && m[1] < q.hi[1] + grow && m[2] > q.lo[2] - grow &&
                    m[2] < q.hi[2] + grow) {
                    into = &q;
                    break;
                }
            if (!into) {
                if (pieces.size() >= 256) continue;
                pieces.push_back(Piece{{lo[0], lo[1], lo[2]}, {hi[0], hi[1], hi[2]}, {}});
                into = &pieces.back();
            }
            for (int k = 0; k < 3; k++) into->lo[k] = std::min(into->lo[k], lo[k]), into->hi[k] = std::max(into->hi[k], hi[k]);
            for (u32 j = i; j < i + 3; j++) into->pv.push_back(PV{f.v[j].ex, f.v[j].ey, f.v[j].ez, f.v[j].s, f.v[j].t});
        }
        if (!pane) L.emissive[bi] = lamplit ? 2 : 1;  // (a light is drawn as it is, and shines; a painted window's wall is lit like any)
        for (const Piece& piece : pieces) {
        const std::vector<PV>& idx = piece.pv;
        float c[3] = {0, 0, 0}, mn[3] = {1e30f, 1e30f, 1e30f}, mx[3] = {-1e30f, -1e30f, -1e30f};
        for (const PV& pv : idx) {
            const float p[3] = {pv.ex, pv.ey, pv.ez};
            for (int k = 0; k < 3; k++) c[k] += p[k], mn[k] = std::min(mn[k], p[k]), mx[k] = std::max(mx[k], p[k]);
        }
        for (float& v : c) v /= static_cast<float>(idx.size());
        float size = std::sqrt((mx[0] - mn[0]) * (mx[0] - mn[0]) + (mx[1] - mn[1]) * (mx[1] - mn[1]) + (mx[2] - mn[2]) * (mx[2] - mn[2]));
        L.shaft_proj = b.proj;  // (the world's projection: the shafts' and the halos')
        float tint[3] = {1, 1, 1}, land[3] = {c[0], c[1], c[2]};
        if (window) {
            for (int k = 0; k < 3; k++) wsum[k] += c[k];
            nwin++;
            // the glass's colour: its texture's average, its hue made stronger
            int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
            const Tex& wt = texture_entry(b.texparam, b.pltt, tw, th);
            const float* glass = pane ? pane->avg : wt.avg;  // (a painted one: its pane's colour, not the wall's)
            float lum = (glass[0] + glass[1] + glass[2]) / 3 + 1e-3f, top = 1e-3f;
            for (int k = 0; k < 3; k++) tint[k] = std::max(0.0f, lum + (glass[k] - lum) * 2.2f), top = std::max(top, tint[k]);
            for (float& v : tint) v /= top;
            // its shaft: the window's rectangle (across: level; up: the world's up) drawn
            // out along the light, which comes in level through the glass and falls
            // the way it faces: its triangles' normals, each turned into the room and
            // weighted by its area, added up (a window set in a wall has the sides of
            // its opening too: those cancel, the pane's remains)
            float n[3] = {0, 0, 0};
            for (size_t q = 0; q + 3 <= idx.size(); q += 3) {
                const PV* v0 = &idx[q];
                float e1[3] = {v0[1].ex - v0[0].ex, v0[1].ey - v0[0].ey, v0[1].ez - v0[0].ez};
                float e2[3] = {v0[2].ex - v0[0].ex, v0[2].ey - v0[0].ey, v0[2].ez - v0[0].ez};
                float tn3[3] = {e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0]};
                float sgn = (all[0] - c[0]) * tn3[0] + (all[1] - c[1]) * tn3[1] + (all[2] - c[2]) * tn3[2] < 0 ? -1.0f : 1.0f;
                for (int k = 0; k < 3; k++) n[k] += tn3[k] * sgn;
            }
            float nu = n[0] * Y[0] + n[1] * Y[1] + n[2] * Y[2];
            float in[3] = {n[0] - nu * Y[0], n[1] - nu * Y[1], n[2] - nu * Y[2]};
            float inl = std::sqrt(in[0] * in[0] + in[1] * in[1] + in[2] * in[2]);
            if (lamplit) {
                // its light falls out in front of it (the side the camera sees) and down
                float nl = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
                if (nl > 0) {
                    if (n[0] * c[0] + n[1] * c[1] + n[2] * c[2] > 0)
                        for (float& v : n) v = -v;  // towards the camera
                    for (int k = 0; k < 3; k++) land[k] = c[k] + n[k] / nl * size * 1.1f - Y[k] * size * 0.9f;
                }
            } else if (beams && inl > 1e-5f) {
                for (float& v : in) v /= inl;
                float h[3] = {Y[1] * in[2] - Y[2] * in[1], Y[2] * in[0] - Y[0] * in[2], Y[0] * in[1] - Y[1] * in[0]};
                float eh = 0, ey = 0;
                // (the pane's texels at its edges: those of the vertices furthest each way)
                float hmin = 1e30f, hmax = -1e30f, ymin = 1e30f, ymax = -1e30f, stv[4] = {0, 0, 0, 0};
                for (const PV& pv : idx) {
                    const float d[3] = {pv.ex - c[0], pv.ey - c[1], pv.ez - c[2]};
                    float dh = d[0] * h[0] + d[1] * h[1] + d[2] * h[2], dy = d[0] * Y[0] + d[1] * Y[1] + d[2] * Y[2];
                    eh = std::max(eh, std::fabs(dh));
                    ey = std::max(ey, std::fabs(dy));
                    if (dh < hmin) hmin = dh, stv[0] = pv.s;
                    if (dh > hmax) hmax = dh, stv[1] = pv.s;
                    if (dy < ymin) ymin = dy, stv[2] = pv.t;
                    if (dy > ymax) ymax = dy, stv[3] = pv.t;
                }
                // (its beam is thrown after all the room's windows are known: room_ray below)
                Win wn{};
                for (int k = 0; k < 3; k++) wn.c[k] = c[k], wn.in[k] = in[k], wn.h[k] = h[k], wn.tint[k] = tint[k];
                for (int k = 0; k < 4; k++) wn.stv[k] = stv[k];
                wn.eh = eh, wn.ey = ey, wn.size = size, wn.tex = wt.id, wn.proj = b.proj, wn.painted = pane != nullptr, wn.name = tn;
                wn.stained = !pane && stained_glass(b.texparam, b.pltt), wn.seen = g_frame;
                wins.push_back(wn);
                continue;
            }
        }
        Found fl{};
        fl.pos[0] = land[0], fl.pos[1] = land[1], fl.pos[2] = land[2];  // (a window's: where its shaft lands)
        fl.at[0] = c[0], fl.at[1] = c[1], fl.at[2] = c[2];
        fl.size = size;
        fl.kind = flame ? 0 : lamplit ? 1 : 2;
        fl.painted = pane != nullptr;
        fl.tint[0] = tint[0], fl.tint[1] = tint[1], fl.tint[2] = tint[2];
        found.push_back(fl);
        }
    }
    // The room's windows are kept by the map, in the world, as first seen: the
    // game stops drawing one the camera turns away, and its beam, the count of
    // the windows and the key light went with it (flicker, and light shifting,
    // as the camera turned: the owner, 2026-11-13).
    if (!battle) {
        static std::vector<Win> s_wins;
        static unsigned s_wins_map = ~0u;
        unsigned wc = 0;
        wide::stage(&wc);
        if (wc != s_wins_map) s_wins.clear(), s_wins_map = wc;
        const float unit = std::sqrt(f.e2w[0] * f.e2w[0] + f.e2w[1] * f.e2w[1] + f.e2w[2] * f.e2w[2]);
        auto dir_world = [&](const float* e, float* w) {
            for (int k = 0; k < 3; k++) w[k] = (f.e2w[k] * e[0] + f.e2w[4 + k] * e[1] + f.e2w[8 + k] * e[2]) / (unit > 0 ? unit : 1);
        };
        auto dir_eye = [&](const float* w, float* e) {
            for (int k = 0; k < 3; k++) {
                const float* col = &f.e2w[4 * k];
                e[k] = (col[0] * w[0] + col[1] * w[1] + col[2] * w[2]) / (unit > 0 ? unit : 1);
            }
        };
        for (const Win& n : wins) {
            Win w = n;
            for (int k = 0; k < 3; k++) w.c[k] = f.e2w[k] * n.c[0] + f.e2w[4 + k] * n.c[1] + f.e2w[8 + k] * n.c[2] + f.e2w[12 + k];
            dir_world(n.in, w.in), dir_world(n.h, w.h);
            Win* same = nullptr;
            for (Win& k : s_wins) {
                float d = std::sqrt((k.c[0] - w.c[0]) * (k.c[0] - w.c[0]) + (k.c[1] - w.c[1]) * (k.c[1] - w.c[1]) + (k.c[2] - w.c[2]) * (k.c[2] - w.c[2]));
                if (d < std::max(n.size, k.size) * unit * 0.6f) {
                    same = &k;
                    break;
                }
            }
            if (same) same->seen = g_frame, same->tex = n.tex;  // (the rest as first seen)
            else if (s_wins.size() < 512) s_wins.push_back(w);
        }
        wins.clear();
        for (const Win& k : s_wins) {
            Win e = k;
            float rel[3] = {k.c[0] - f.e2w[12], k.c[1] - f.e2w[13], k.c[2] - f.e2w[14]};
            dir_eye(rel, e.c);
            for (float& v : e.c) v /= unit > 0 ? unit : 1;
            dir_eye(k.in, e.in), dir_eye(k.h, e.h);
            wins.push_back(e);
        }
        if (L.interior) nwin = std::max(nwin, static_cast<int>(wins.size()));
    }
    // The room's ray. Where the sun of the open air comes in at the wall most of
    // the room's windows are in (of those seen), it is that sun's. Where it does not (the windows
    // are in a wall turned from it: a north wall's stained glass), the room would
    // have no beam at all, so the ray is turned about the upright to come in at
    // that wall, slanted to the side the sun is on, as high as the sun. Either
    // way every beam of the room runs the same way.
    // (Chosen once a map, as the room is first seen, and kept in the world: the
    // beams do not swing as the camera turns.)
    {
        static unsigned s_ray_map = ~0u;
        static bool s_ray_set;
        static float s_ray[3];
        unsigned raycount = 0;
        wide::stage(&raycount);
        if (raycount != s_ray_map) s_ray_map = raycount, s_ray_set = false;
        if (s_ray_set && !battle) {
            for (int j = 0; j < 3; j++) {
                const float* col = &f.e2w[4 * j];
                float l2 = col[0] * col[0] + col[1] * col[1] + col[2] * col[2];
                ray[j] = l2 > 0 ? (col[0] * s_ray[0] + col[1] * s_ray[1] + col[2] * s_ray[2]) / std::sqrt(l2) : ray[j];
            }
        } else if (!wins.empty()) {
            float wall[3] = {0, 0, 0}, th3[3], ry = ray[0] * Y[0] + ray[1] * Y[1] + ray[2] * Y[2];
            // (the windows the camera sees the room's side of: one in a wall cut away
            // towards the camera, its back to it, does not count)
            for (const Win& w : wins) {
                float cl = std::sqrt(w.c[0] * w.c[0] + w.c[1] * w.c[1] + w.c[2] * w.c[2]);
                float seen = cl > 0 ? -(w.in[0] * w.c[0] + w.in[1] * w.c[1] + w.in[2] * w.c[2]) / cl : 0;
                if (seen <= 0) continue;
                for (int k = 0; k < 3; k++) wall[k] += w.in[k] * w.eh * w.ey * seen;
            }
            for (int k = 0; k < 3; k++) th3[k] = ray[k] - Y[k] * ry;
            float wl = std::sqrt(wall[0] * wall[0] + wall[1] * wall[1] + wall[2] * wall[2]);
            float tl = std::sqrt(th3[0] * th3[0] + th3[1] * th3[1] + th3[2] * th3[2]);
            if (wl > 1e-6f && tl > 1e-6f) {
                for (int k = 0; k < 3; k++) wall[k] /= wl, th3[k] /= tl;
                float d = wall[0] * th3[0] + wall[1] * th3[1] + wall[2] * th3[2];
                if (d < 0.30f) {
                    float side[3], sl2 = 0;
                    for (int k = 0; k < 3; k++) side[k] = th3[k] - wall[k] * d, sl2 += side[k] * side[k];
                    if (sl2 < 1e-6f) {  // (the sun straight behind the wall: to the wall's right)
                        side[0] = Y[1] * wall[2] - Y[2] * wall[1], side[1] = Y[2] * wall[0] - Y[0] * wall[2], side[2] = Y[0] * wall[1] - Y[1] * wall[0];
                        sl2 = side[0] * side[0] + side[1] * side[1] + side[2] * side[2];
                    }
                    float sl3 = std::sqrt(sl2), hz[3], hl = 0;
                    for (int k = 0; k < 3; k++) hz[k] = wall[k] * 0.80f + side[k] / sl3 * 0.55f, hl += hz[k] * hz[k];
                    hl = std::sqrt(hl);
                    for (int k = 0; k < 3; k++) ray[k] = hz[k] / hl * tl + Y[k] * ry;
                }
            }
            if (!battle) {
                for (int k = 0; k < 3; k++) {
                    float l = std::sqrt(f.e2w[0] * f.e2w[0] + f.e2w[1] * f.e2w[1] + f.e2w[2] * f.e2w[2]);
                    s_ray[k] = (f.e2w[k] * ray[0] + f.e2w[4 + k] * ray[1] + f.e2w[8 + k] * ray[2]) / (l > 0 ? l : 1);
                }
                s_ray_set = true;
            }
        }
    }
    for (const Win& wn : wins) {
        const float *c = wn.c, *in = wn.in, *h = wn.h, *stv = wn.stv, *tint = wn.tint;
        const float eh = wn.eh, ey = wn.ey, size = wn.size;
        const char* tn = wn.name;
        float land[3];
        float dir[3], len = reach * 0.42f;
        const float facing = ray[0] * in[0] + ray[1] * in[1] + ray[2] * in[2];  // how squarely the sun comes in
        const bool sunlit = facing > 0.12f;
        const float gain = sunlit ? std::min(1.0f, 0.40f + facing * 1.3f) : 0.0f;
        for (int k = 0; k < 3; k++) dir[k] = ray[k];
        if (sunlit) nsun++;
        if (texlog) rt_log("gx3d: lighting: window %s size %.2f half %.2f by %.2f, scene %.1f", tn, size, eh, ey, scene);
        if (texlog) rt_log("gx3d: lighting: window %s facing the sun %.2f (inward %.2f %.2f %.2f in the world's x y z)", tn, facing, in[0] * X[0] + in[1] * X[1] + in[2] * X[2], in[0] * Y[0] + in[1] * Y[1] + in[2] * Y[2], in[0] * Z[0] + in[1] * Z[1] + in[2] * Z[2]);
        // (the glass's picture on the floor: stained glass only; its texture is the
        // game's, gone a while after the window was last drawn)
        int glass = -1;
        if (sunlit && wn.stained && g_frame - wn.seen < 300 && L.nproj < L.kProj && eh > 0 && ey > 0) {
            for (int q = 0; q < L.nglass; q++)
                if (L.wtex[q] == wn.tex) glass = q;
            if (glass < 0 && L.nglass < L.kGlass) L.wtex[glass = L.nglass++] = wn.tex;
        }
        if (glass >= 0) {
            int w = L.nproj++;
            for (int k = 0; k < 3; k++) {
                L.wc[w][k] = c[k], L.wh[w][k] = h[k] / eh, L.wy[w][k] = Y[k] / ey, L.wn[w][k] = in[k];
                L.wdir[w][k] = dir[k];
            }
            L.wlen[w] = len;
            for (int k = 0; k < 4; k++) L.wst[w][k] = stv[k];
            L.wti[w] = glass;
        }
        // (the pool of light: where the beam lands; the sky's, just inside the window and down)
        for (int k = 0; k < 3; k++) land[k] = sunlit ? c[k] + dir[k] * len * 0.75f : c[k] + in[k] * size * 1.2f - Y[k] * size * 0.7f;
        // corners at the glass (a, fade 1) and at the shaft's end (b, fade 0, a little wider)
        float a[4][3], bb[4][3];
        static const float sh[4] = {-1, 1, 1, -1}, sv[4] = {1, 1, -1, -1};
        for (int q = 0; q < 4; q++)
            for (int k = 0; k < 3; k++) {
                a[q][k] = c[k] + h[k] * eh * sh[q] + Y[k] * ey * sv[q];
                bb[q][k] = c[k] + h[k] * eh * sh[q] * 1.25f + Y[k] * ey * sv[q] * 1.25f + dir[k] * len;
            }
        const float bright = 0.095f * gain;  // (0.17 until 2026-11-12: slabs of white on the Thor)
        auto put = [&](const float* pnt, float fade) {
            L.shafts.insert(L.shafts.end(), {pnt[0], pnt[1], pnt[2], fade, tint[0] * bright, tint[1] * bright, tint[2] * bright});
        };
        auto sheet = [&](const float* p0, const float* p1, const float* q0, const float* q1) {  // p: at the glass, q: the end
            if (!sunlit) return;
            put(p0, 1), put(p1, 1), put(q1, 0), put(p0, 1), put(q1, 0), put(q0, 0);
        };
        // (its four sides were drawn too until 2026-11-12: they gave a small window's
        // beam the outline of a box; the sheets inside it are enough)
        for (int s = 1; s <= 3; s++) {  // sheets inside it, upright and level: it has body from any side
            float w = s / 4.0f, m[4][3];
            for (int k = 0; k < 3; k++) {
                m[0][k] = a[0][k] + (a[1][k] - a[0][k]) * w, m[1][k] = a[3][k] + (a[2][k] - a[3][k]) * w;
                m[2][k] = bb[0][k] + (bb[1][k] - bb[0][k]) * w, m[3][k] = bb[3][k] + (bb[2][k] - bb[3][k]) * w;
            }
            sheet(m[0], m[1], m[2], m[3]);
            for (int k = 0; k < 3; k++) {
                m[0][k] = a[0][k] + (a[3][k] - a[0][k]) * w, m[1][k] = a[1][k] + (a[2][k] - a[1][k]) * w;
                m[2][k] = bb[0][k] + (bb[3][k] - bb[0][k]) * w, m[3][k] = bb[1][k] + (bb[2][k] - bb[1][k]) * w;
            }
            sheet(m[0], m[1], m[2], m[3]);
        }
        L.shaft_proj = wn.proj;
        Found fl{};
        fl.pos[0] = land[0], fl.pos[1] = land[1], fl.pos[2] = land[2];  // (where its beam lands)
        fl.at[0] = c[0], fl.at[1] = c[1], fl.at[2] = c[2];
        fl.size = size;
        fl.kind = 2;
        fl.painted = wn.painted;
        fl.tint[0] = tint[0], fl.tint[1] = tint[1], fl.tint[2] = tint[2];
        found.push_back(fl);
    }
    // The lights are kept by the map, in the world: one whose lamp the camera
    // has turned out of the picture (the game stops drawing it) still lights
    // what is seen. Each found now is matched to a kept one by its place; a
    // kept one stays as long as the map. A battle has no world:
    // its lights are this frame's.
    {
        static std::vector<Found> s_kept;
        static unsigned s_kept_map = ~0u;
        unsigned mapcount = 0;
        wide::stage(&mapcount);
        if (mapcount != s_kept_map || battle) s_kept.clear(), s_kept_map = mapcount;
        auto to_world = [&](const float* e, float* w) {
            for (int k = 0; k < 3; k++) w[k] = f.e2w[k] * e[0] + f.e2w[4 + k] * e[1] + f.e2w[8 + k] * e[2] + f.e2w[12 + k];
        };
        auto to_eye = [&](const float* w, float* e) {
            float rel[3] = {w[0] - f.e2w[12], w[1] - f.e2w[13], w[2] - f.e2w[14]};
            for (int k = 0; k < 3; k++) {
                const float* col = &f.e2w[4 * k];
                float l2 = col[0] * col[0] + col[1] * col[1] + col[2] * col[2];
                e[k] = l2 > 0 ? (col[0] * rel[0] + col[1] * rel[1] + col[2] * rel[2]) / l2 : 0;
            }
        };
        float unit = std::sqrt(f.e2w[0] * f.e2w[0] + f.e2w[1] * f.e2w[1] + f.e2w[2] * f.e2w[2]);  // the world's length of an eye unit
        if (battle) {
            s_kept = found;
            for (Found& k : s_kept) k.seen = g_frame;
        } else {
            for (Found& n : found) {
                float w[3], wa[3];
                to_world(n.pos, w), to_world(n.at, wa);
                Found* same = nullptr;
                for (Found& k : s_kept) {
                    float d = std::sqrt((k.at[0] - wa[0]) * (k.at[0] - wa[0]) + (k.at[1] - wa[1]) * (k.at[1] - wa[1]) + (k.at[2] - wa[2]) * (k.at[2] - wa[2]));
                    if (k.kind == n.kind && d < std::max(n.size, k.size) * unit * 0.6f) {
                        same = &k;
                        break;
                    }
                }
                if (!same) {
                    if (s_kept.size() >= L.kLights) continue;
                    s_kept.push_back(n);
                    same = &s_kept.back();
                }
                // (sizes and tints as first seen: a lamp half out of the picture is not a smaller lamp)
                for (int q = 0; q < 3; q++) same->pos[q] = w[q], same->at[q] = wa[q];
                same->seen = g_frame;
            }
            // (kept while the map is: until 2026-11-13 one not drawn for ten seconds
            // went, a lamp behind the camera going out as one stood there)
        }
        // the 128 nearest the party, all a map keeps (its place does not change as the camera
        // turns: nearest the middle of what is seen, until 2026-11-13, lamps went
        // on and off with the turn); the middle of what is seen where the party is
        // not in it (a scene of the story's, a battle)
        float mid[3] = {all[0], all[1], all[2]};
        if (!battle) {
            float wpos[3], pe[3];
            for (int k = 0; k < 3; k++) wpos[k] = mem::at<s32>(0x020a1444 + 0x60 + 4 * k) / 4096.0f;
            to_eye(wpos, pe);
            float d2 = (pe[0] - all[0]) * (pe[0] - all[0]) + (pe[1] - all[1]) * (pe[1] - all[1]) + (pe[2] - all[2]) * (pe[2] - all[2]);
            if (d2 < scene * scene * 0.25f)
                for (int k = 0; k < 3; k++) mid[k] = pe[k];
        }
        // (one in use keeps its place against another about as far: of the abbey
        // church's 37, two at the same distance from the party took turns as the
        // camera turned, a torch flashing for a frame. 2026-11-13)
        struct Pick { float d; Found* f; float pos[3], at[3]; };
        std::vector<Pick> picks;
        for (Found& k : s_kept) {
            Pick pk{0, &k, {}, {}};
            if (battle) {
                for (int q = 0; q < 3; q++) pk.pos[q] = k.pos[q], pk.at[q] = k.at[q];
            } else {
                to_eye(k.pos, pk.pos), to_eye(k.at, pk.at);
            }
            pk.d = (pk.pos[0] - mid[0]) * (pk.pos[0] - mid[0]) + (pk.pos[1] - mid[1]) * (pk.pos[1] - mid[1]) + (pk.pos[2] - mid[2]) * (pk.pos[2] - mid[2]);
            if (k.used) pk.d *= 0.6f;
            if (k.kind == 0) pk.d *= 0.5f;  // (a flame before a window: its light is close about it, and missed)
            k.used = false;
            picks.push_back(pk);
        }
        std::sort(picks.begin(), picks.end(), [](const Pick& x, const Pick& y) { return x.d < y.d; });
        if (static const bool s_pl = test_env("DQV_LIGHTLOG") != nullptr; s_pl && !battle) {  // testing: which lights are used, when that changes
            static u64 s_last = 0;
            u64 set = 0;
            for (size_t i = 0; i < picks.size() && i < 64; i++) set |= 1ull << ((picks[i].f - s_kept.data()) & 63);
            if (set != s_last)
                rt_log("PL %u set %llx was %llx kept %d party %d all %.2f %.2f %.2f scene %.1f", g_frame, (unsigned long long)set, (unsigned long long)s_last,
                       (int)s_kept.size(), mid[0] != all[0] || mid[1] != all[1], all[0], all[1], all[2], scene);
            s_last = set;
        }
        int left = 0;  // lights that found no place among the 128
        for (const Pick& pk : picks) {
            Found& k = *pk.f;
            const bool flame = k.kind == 0, lamplit = k.kind == 1;
            const float size = k.size;
            const float* tint = k.tint;
            // its halo, a little towards the camera (clear of its own lamp); only while
            // its lamp is drawn, and whether it is one of the 128 or not
            if (k.painted && k.seen == g_frame)  // the day in its glass
                L.halos.insert(L.halos.end(), {pk.at[0] * 0.985f, pk.at[1] * 0.985f, pk.at[2] * 0.985f, size * 1.1f, 0.30f, 0.33f, 0.36f});
            if ((flame || lamplit) && k.seen == g_frame) {
                float hs = flame ? size * (L.night ? 3.4f : 1.5f) : size * 1.3f, hb = !L.night ? (L.interior ? 0.22f : 0.10f) : flame ? 0.55f : 0.28f;
                L.halos.insert(L.halos.end(), {pk.at[0] * 0.985f, pk.at[1] * 0.985f, pk.at[2] * 0.985f, hs, 1.00f * hb, 0.56f * hb, 0.16f * hb});
            }
            // (twelve until 2026-11-13: the abbey church keeps 17 flames and 20 windows,
            // and a candle stand a few steps from the party glowed with its wall dark)
            if (L.n >= L.kLights) {
                left++;
                continue;
            }
            k.used = true;
            L.pos[L.n][0] = pk.pos[0], L.pos[L.n][1] = pk.pos[1], L.pos[L.n][2] = pk.pos[2];
            if (flame) {  // warm and close (by night it carries further)
                L.pos[L.n][3] = std::min(size * 5.0f, reach * 0.14f) * (L.night ? 1.6f : 1.0f);
                L.col[L.n][0] = 0.95f, L.col[L.n][1] = 0.52f, L.col[L.n][2] = 0.16f;
            } else if (lamplit) {  // lamplight on the ground before the window
                L.pos[L.n][3] = std::max(size * 3.5f, reach * 0.07f);
                L.col[L.n][0] = 0.70f, L.col[L.n][1] = 0.46f, L.col[L.n][2] = 0.18f;
            } else if (L.night) {  // a room by night: the moon at its window, faint
                L.pos[L.n][3] = reach * 0.20f;
                L.col[L.n][0] = 0.08f, L.col[L.n][1] = 0.11f, L.col[L.n][2] = 0.20f;
            } else {  // the day: cool, a wide pool
                L.pos[L.n][3] = reach * 0.26f;  // the day around where the glass's picture falls
                L.col[L.n][0] = 0.14f + 0.16f * tint[0], L.col[L.n][1] = 0.15f + 0.16f * tint[1], L.col[L.n][2] = 0.17f + 0.16f * tint[2];
            }
            L.n++;
        }
        if (static const bool s_pl = test_env("DQV_LIGHTLOG") != nullptr; s_pl && !battle) {
            static int s_left = -1;
            if (left != s_left) rt_log("PL %u kept %d used %d left out %d", g_frame, (int)s_kept.size(), L.n, left);
            if (left != s_left)
                for (const Found& k : s_kept)
                    rt_log("PL   kind %d size %.2f at %.1f %.1f %.1f pos %.1f %.1f %.1f used %d", k.kind, k.size / 1.0f, k.at[0], k.at[1], k.at[2], k.pos[0], k.pos[1], k.pos[2], k.used);
            s_left = left;
        }
    }
    // A room (nothing but black around it: the DS draws no sky there) is dim and
    // lit by its windows, the daylight coming in from their side and down, and by
    // its flames. Outside: the sun, high, from the west and a little from the
    // south, fixed in the world; the shade cool and never dark.
    float s[3];
    if (L.interior && nsun && !L.night) {
        for (int i = 0; i < 3; i++) s[i] = -ray[i];  // the sun shines in: its own way
    } else if (L.interior && nwin && !L.night) {
        float into[3] = {all[0] - wsum[0] / nwin, all[1] - wsum[1] / nwin, all[2] - wsum[2] / nwin};
        float up = into[0] * Y[0] + into[1] * Y[1] + into[2] * Y[2];
        for (int i = 0; i < 3; i++) into[i] -= up * Y[i];  // level
        float il = std::sqrt(into[0] * into[0] + into[1] * into[1] + into[2] * into[2]);
        if (il < 1e-4f) into[0] = Z[0], into[1] = Z[1], into[2] = Z[2], il = 1;
        for (int i = 0; i < 3; i++) s[i] = -into[i] / il + 0.75f * Y[i];  // towards the light: back to the windows, and up
    } else if (L.night) {  // the moon, from the other side, higher
        for (int i = 0; i < 3; i++) s[i] = 0.45f * X[i] + 1.00f * Y[i] + 0.35f * Z[i];
    } else {
        for (int i = 0; i < 3; i++) s[i] = -0.55f * X[i] + 0.80f * Y[i] + 0.45f * Z[i];
    }
    if (battle) {
        // The monsters: flat cut-outs of a few quads each, drawn over the stage
        // with a depth and a projection of their own (a shadow laid in the stage
        // under them lands elsewhere on the picture). So each one's shadow is a
        // flat oval on the picture itself, under its feet, at the height of the
        // lowest foot of all (the ground's line); one in the air throws a
        // smaller, fainter one there. Quads side by side are one monster.
        struct Body { float x0, x1, foot, top; };
        std::vector<Body> bodies;
        for (const Batch& b : f.b) {
            if (!b.world || b.count < 3 || b.count > 12) continue;
            Body m{1e30f, -1e30f, 1e30f, -1e30f};
            bool ok = true;
            u32 lo = b.first, hi = b.first;  // the lowest and the highest vertex
            for (u32 i = b.first; i < b.first + b.count && ok; i++) {
                const Vtx& v = f.v[i];
                if (v.w <= 0) { ok = false; break; }
                m.x0 = std::min(m.x0, v.x / v.w), m.x1 = std::max(m.x1, v.x / v.w);
                if (v.y / v.w < f.v[lo].y / f.v[lo].w) lo = i;
                if (v.y / v.w > f.v[hi].y / f.v[hi].w) hi = i;
            }
            if (!ok) continue;
            m.foot = f.v[lo].y / f.v[lo].w, m.top = f.v[hi].y / f.v[hi].w;
            // the picture's empty rows under the feet (its texels from the bottom
            // edge up to the first row with something in it), found once a piece
            {
                static std::unordered_map<u64, float> s_gap;
                float smin = 1e30f, smax = -1e30f;
                for (u32 i = b.first; i < b.first + b.count; i++) smin = std::min(smin, f.v[i].s), smax = std::max(smax, f.v[i].s);
                int tb = static_cast<int>(std::lround(f.v[lo].t)), tt = static_cast<int>(std::lround(f.v[hi].t));
                int s0 = static_cast<int>(std::lround(smin)), s1 = static_cast<int>(std::lround(smax));
                u64 key = (static_cast<u64>(b.texparam) << 32 | b.pltt) ^ (static_cast<u64>(tb & 0xfff) << 48 | static_cast<u64>(tt & 0xfff) << 36 |
                                                                            static_cast<u64>(s0 & 0xfff) << 24 | static_cast<u64>(s1 & 0xfff) << 12);
                auto g = s_gap.find(key);
                if (g == s_gap.end()) {
                    float gap = 0;
                    int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7), rows = std::abs(tt - tb);
                    if (((b.texparam >> 26) & 7) && rows > 0 && s1 > s0) {
                        decode(b.texparam, b.pltt, tw, th);
                        int empty = 0, dir = tt > tb ? 1 : -1;
                        for (int r = 0; r < rows; r++, empty++) {
                            int ty = tb + dir * r - (dir < 0 ? 1 : 0);
                            bool any = false;
                            if (ty >= 0 && ty < th)
                                for (int sx = std::max(0, s0); sx < std::min(tw, s1) && !any; sx++) any = (g_rgba[static_cast<size_t>(ty) * tw + sx] >> 24) != 0;
                            if (any) break;
                        }
                        gap = empty >= rows ? 1.0f : static_cast<float>(empty) / rows;
                    }
                    if (s_gap.size() > 4096) s_gap.clear();
                    g = s_gap.emplace(key, gap).first;
                }
                if (g->second >= 1.0f) continue;  // (an empty piece)
                m.foot += (m.top - m.foot) * g->second;
            }
            bool joined = false;
            for (Body& o : bodies)
                if (m.x0 < o.x1 && m.x1 > o.x0) {
                    o.x0 = std::min(o.x0, m.x0), o.x1 = std::max(o.x1, m.x1), o.foot = std::min(o.foot, m.foot), o.top = std::max(o.top, m.top);
                    joined = true;
                    break;
                }
            if (!joined) bodies.push_back(m);
        }
        float ground = 1e30f;
        for (const Body& m : bodies) ground = std::min(ground, m.foot);
        for (const Body& m : bodies) {
            float wd = m.x1 - m.x0;
            if (wd <= 0 || wd > 1.6f) continue;
            float up = (m.foot - ground) / wd, k = 1.0f / (1.0f + up * 1.2f);
            float rx = wd * 0.54f * k, ry = wd * 0.17f * k, dark = 0.72f * k;  // (ry: about a twelfth of the width on a 16:9 picture)
            float c[2] = {(m.x0 + m.x1) / 2, ground - ry * 0.15f};
            const int N = 20;
            for (int i = 0; i < N; i++) {
                float a0 = 6.2831853f * i / N, a1 = 6.2831853f * (i + 1) / N;
                L.blobs.insert(L.blobs.end(), {c[0], c[1], 0.0f, 1.0f, dark, dark, dark,
                                               c[0] + rx * std::cos(a0), c[1] + ry * std::sin(a0), 0.0f, 0.0f, dark, dark, dark,
                                               c[0] + rx * std::cos(a1), c[1] + ry * std::sin(a1), 0.0f, 0.0f, dark, dark, dark});
            }
        }
    }
    float sl = std::sqrt(s[0] * s[0] + s[1] * s[1] + s[2] * s[2]);
    for (int i = 0; i < 3; i++) L.sun[i] = s[i] / sl;
    L.shine = L.night ? 1.35f : 1.3f;
    glow = L.night ? 1.0f : L.cave ? 0.6f : L.interior ? 0.35f : battle ? -0.4f : 0.0f;  // (a battle's sky is bright as drawn: next to no bloom)
    if (L.night && L.interior && !L.cave) {  // a room by night: its flames, and a little of the moon
        const float amb[3] = {0.13f, 0.14f, 0.22f}, key[3] = {0.08f, 0.10f, 0.16f};
        for (int i = 0; i < 3; i++) L.ambient[i] = amb[i], L.keycol[i] = key[i];
    } else if (L.night && !L.cave) {  // the open air by night: the game's own night colours, cooled, the moon's light thin
        const float amb[3] = {0.52f, 0.56f, 0.70f}, key[3] = {0.40f, 0.42f, 0.42f};  // (in the moon: as the game drew its night)
        for (int i = 0; i < 3; i++) L.ambient[i] = amb[i], L.keycol[i] = key[i];
    } else if (L.cave) {
        // a cave: dark and cool, a little light from above so that things keep their
        // shape and shadow; the party's lantern; lava reddens the air by its share
        float hot = std::min(1.0f, static_cast<float>(molten) / std::max<size_t>(nall, 1) * 2.5f);
        const float amb[3] = {0.20f + 0.22f * hot, 0.21f + 0.08f * hot, 0.28f - 0.06f * hot}, key[3] = {0.17f, 0.17f, 0.20f};
        for (int i = 0; i < 3; i++) L.ambient[i] = amb[i], L.keycol[i] = key[i];
        // the party's place (g_cmnPartyInfo's position, the world's) brought into eye
        // space by the frame's eye-to-world matrix turned round; a little above the ground
        {
            float wpos[3], rel[3];
            for (int k = 0; k < 3; k++) wpos[k] = mem::at<s32>(0x020a1444 + 0x60 + 4 * k) / 4096.0f, rel[k] = wpos[k] - f.e2w[12 + k];
            for (int k = 0; k < 3; k++) {
                const float* col = &f.e2w[4 * k];
                float l2 = col[0] * col[0] + col[1] * col[1] + col[2] * col[2];
                L.lantern[k] = l2 > 0 ? (col[0] * rel[0] + col[1] * rel[1] + col[2] * rel[2]) / l2 : 0;
            }
            for (int k = 0; k < 3; k++) L.lantern[k] += Y[k] * reach * 0.02f;
            L.lantern[3] = reach * 0.36f;
        }
    } else if (L.interior) {
        const float amb[3] = {0.16f, 0.17f, 0.24f}, key[3] = {0.36f, 0.37f, 0.36f};
        for (int i = 0; i < 3; i++) L.ambient[i] = amb[i], L.keycol[i] = nwin ? key[i] : key[i] * 0.5f;
    } else {
        const float amb[3] = {0.50f, 0.54f, 0.68f}, key[3] = {0.50f, 0.46f, 0.34f};  // (in the sun: as the game drew it)
        for (int i = 0; i < 3; i++) L.ambient[i] = amb[i], L.keycol[i] = key[i];
    }
    // the shadow map's axes: right and up across the sun's direction
    float R[3] = {Y[1] * L.sun[2] - Y[2] * L.sun[1], Y[2] * L.sun[0] - Y[0] * L.sun[2], Y[0] * L.sun[1] - Y[1] * L.sun[0]};
    float rl = std::sqrt(R[0] * R[0] + R[1] * R[1] + R[2] * R[2]);
    if (rl < 1e-4f) return false;
    for (float& v : R) v /= rl;
    float U[3] = {L.sun[1] * R[2] - L.sun[2] * R[1], L.sun[2] * R[0] - L.sun[0] * R[2], L.sun[0] * R[1] - L.sun[1] * R[0]};
    // the box: the world's vertices in or near the view
    float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
    size_t used = 0;
    for (const Batch& b : f.b) {
        if (!b.world) continue;
        for (u32 i = b.first; i < b.first + b.count; i++) {
            const Vtx& v = f.v[i];
            if (v.w <= 0 || std::fabs(v.x) > v.w * 1.6f || std::fabs(v.y) > v.w * 1.6f) continue;
            float p[3] = {v.ex * R[0] + v.ey * R[1] + v.ez * R[2], v.ex * U[0] + v.ey * U[1] + v.ez * U[2],
                          v.ex * L.sun[0] + v.ey * L.sun[1] + v.ez * L.sun[2]};
            for (int k = 0; k < 3; k++) lo[k] = std::min(lo[k], p[k]), hi[k] = std::max(hi[k], p[k]);
            used++;
        }
    }
    if (used < 12) return false;
    float ext[3];
    for (int k = 0; k < 3; k++) {
        float pad = (hi[k] - lo[k]) * (k == 2 ? 0.25f : 0.03f) + 1e-3f;
        lo[k] -= pad, hi[k] += pad;
        ext[k] = hi[k] - lo[k];
    }
    // Outside a battle the box is of one size while the map is (the room's, as
    // seen so far), around the middle of what is seen, and placed in whole
    // texels of the shadow map measured from the world's origin: as the camera
    // turns, the same texel covers the same ground, and a shadow's edge stays
    // where it is (it crawled: the box was fitted to each frame's view).
    // 2026-11-13.
    if (!battle) {
        float oe[3];  // the world's origin, eye space
        {
            float rel[3] = {-f.e2w[12], -f.e2w[13], -f.e2w[14]};
            for (int k = 0; k < 3; k++) {
                const float* col = &f.e2w[4 * k];
                float l2 = col[0] * col[0] + col[1] * col[1] + col[2] * col[2];
                oe[k] = l2 > 0 ? (col[0] * rel[0] + col[1] * rel[1] + col[2] * rel[2]) / l2 : 0;
            }
        }
        const float* axes[3] = {R, U, L.sun};
        for (int k = 0; k < 3; k++) {
            float size = scene * (k == 2 ? 2.4f : 1.15f), step = k == 2 ? size / 64 : size / SHADOW;
            float o = oe[0] * axes[k][0] + oe[1] * axes[k][1] + oe[2] * axes[k][2];
            float c = all[0] * axes[k][0] + all[1] * axes[k][1] + all[2] * axes[k][2];
            c = o + std::floor((c - o) / step + 0.5f) * step;
            lo[k] = c - size / 2, hi[k] = c + size / 2, ext[k] = size;
        }
    }
    // (outside a battle a fixed small length: by the box's depth, a figure's
    // shadow began well away from its feet once the box was made deep)
    L.unit = battle ? ext[2] * 0.01f : 0.15f;
    for (int k = 0; k < 3; k++) L.up[k] = Y[k];
    // column-major: x and y across the box, depth 0 at the side nearest the sun
    const float* ax[3] = {R, U, L.sun};
    float sc[3] = {2 / ext[0], 2 / ext[1], -2 / ext[2]};
    float tr[3] = {-(hi[0] + lo[0]) / ext[0], -(hi[1] + lo[1]) / ext[1], (hi[2] + lo[2]) / ext[2]};
    for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++) L.lightm[c * 4 + r] = r == 3 ? (c == 3 ? 1.0f : 0.0f) : c == 3 ? tr[r] : ax[r][c] * sc[r];
    static int s_n = -1;
    if (L.n != s_n) s_n = L.n, rt_log("gx3d: lighting: %d light(s), %d of them windows, %s", L.n, nwin, L.interior ? "a room" : "outside");
    if (static const bool s_sl = test_env("DQV_SPRITELOG") != nullptr; s_sl && !battle && g_frame % 120 == 0) {  // testing: the small batches
        float wpos[3], rel[3], pe[3];
        for (int k = 0; k < 3; k++) wpos[k] = mem::at<s32>(0x020a1444 + 0x60 + 4 * k) / 4096.0f, rel[k] = wpos[k] - f.e2w[12 + k];
        for (int k = 0; k < 3; k++) {
            const float* col = &f.e2w[4 * k];
            pe[k] = (col[0] * rel[0] + col[1] * rel[1] + col[2] * rel[2]) / (col[0] * col[0] + col[1] * col[1] + col[2] * col[2]);
        }
        rt_log("SL party eye %.2f %.2f %.2f Y %.2f %.2f %.2f", pe[0], pe[1], pe[2], Y[0], Y[1], Y[2]);
        for (const Batch& b : f.b) {
            if (!b.world || b.count > 12) continue;
            for (u32 i = b.first; i < b.first + b.count; i++)
                rt_log("SL  %s n%u tr%d v %.2f %.2f %.2f st %.0f %.0f", texnames::name(b.texparam, b.pltt), b.count, b.translucent ? 1 : 0, f.v[i].ex, f.v[i].ey, f.v[i].ez, f.v[i].s, f.v[i].t);
        }
    }
    if (static const bool s_ll = test_env("DQV_LIGHTLOG") != nullptr; s_ll && !battle) {  // testing: what changes as the camera turns
        float sw[3], rad = 0;
        for (int k = 0; k < 3; k++) sw[k] = f.e2w[k] * L.sun[0] + f.e2w[4 + k] * L.sun[1] + f.e2w[8 + k] * L.sun[2];
        for (int i = 0; i < L.n; i++) rad += L.pos[i][3];
        rt_log("LL %u n %d win %d sun %d proj %d shafts %d scene %.1f radii %.1f sunw %.2f %.2f %.2f ext %.1f %.1f %.1f", g_frame, L.n, nwin, nsun, L.nproj,
               static_cast<int>(L.shafts.size() / 7), scene, rad, sw[0], sw[1], sw[2], ext[0], ext[1], ext[2]);
    }
    L.on = true;
    return true;
}

// The scene from the sun, depth only: what is opaque casts (walls, floors,
// furniture, the characters' figures by their cut-out shapes)
void shadow_pass(const Frame& f, const hw::Gx3dState& st) {
    const Light& L = g_light;
    glBindFramebuffer(GL_FRAMEBUFFER, g_shadow_fbo);
    glViewport(0, 0, SHADOW, SHADOW);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glDepthRangef(0.0f, 1.0f);
    glClearDepthf(1.0f);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(2.0f, 4.0f);
    glUseProgram(g_sprog);
    glUniformMatrix4fv(us_lightm, 1, GL_FALSE, L.lightm);
    glBindVertexArray(g_vao);
    glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
    // A character is two flat pieces facing the camera, legs and head, the head's
    // nearer the camera (steps of a figure leaning back), over the game's own
    // round shadow on the ground. As they are they cast two shadows with a gap
    // between (the owner, 2026-11-13: "space between the body and the head"),
    // away from the feet. So each casts as one upright figure of the same
    // width and height, standing on the middle of its round shadow, turned to
    // face the sun (facing the camera, its shadow thinned to a line when the
    // camera stood side-on to the light).
    static std::vector<Vtx> s_cast;
    const std::vector<Vtx>* cast = &f.v;
    if (!L.battle) {
        bool any = false;
        float ax[3] = {L.up[1] * L.sun[2] - L.up[2] * L.sun[1], L.up[2] * L.sun[0] - L.up[0] * L.sun[2], L.up[0] * L.sun[1] - L.up[1] * L.sun[0]};
        float al = std::sqrt(ax[0] * ax[0] + ax[1] * ax[1] + ax[2] * ax[2]);
        if (al < 1e-4f) ax[0] = 1, ax[1] = ax[2] = 0, al = 1;
        for (float& a : ax) a /= al;
        for (size_t bi = 1; bi < f.b.size(); bi++) {
            const Batch& b = f.b[bi];
            const Batch& g = f.b[bi - 1];
            if (!b.world || b.translucent || b.count != 12 || !g.world || !g.translucent || g.count != 6) continue;
            const Vtx* v = &f.v[b.first];
            bool flat = true;
            for (int q = 0; q < 2 && flat; q++)
                for (int i = 1; i < 6; i++) flat = flat && std::fabs(v[q * 6 + i].ez - v[q * 6].ez) < 1e-3f;
            if (!flat) continue;
            float gc[3] = {0, 0, 0};
            for (u32 i = g.first; i < g.first + 6; i++) gc[0] += f.v[i].ex / 6, gc[1] += f.v[i].ey / 6, gc[2] += f.v[i].ez / 6;
            int lo = 0, hi = 0, le = 0, ri = 0;
            for (int i = 1; i < 12; i++) {
                if (v[i].ey < v[lo].ey) lo = i;
                if (v[i].ey > v[hi].ey) hi = i;
                if (v[i].ex < v[le].ex) le = i;
                if (v[i].ex > v[ri].ex) ri = i;
            }
            float hw = (v[ri].ex - v[le].ex) / 2, h = v[hi].ey - v[lo].ey;
            if (hw <= 0 || h <= 0 || std::fabs(gc[0] - (v[ri].ex + v[le].ex) / 2) > hw) continue;  // (not this figure's shadow)
            if (!any) s_cast = f.v, any = true;
            Vtx c[4];  // bottom left, bottom right, top right, top left
            for (int i = 0; i < 4; i++) {
                c[i] = v[0];
                bool right = i == 1 || i == 2, top = i >= 2;
                const float side = right ? hw : -hw;
                c[i].ex = gc[0] + ax[0] * side + (top ? L.up[0] * h : 0);
                c[i].ey = gc[1] + ax[1] * side + (top ? L.up[1] * h : 0);
                c[i].ez = gc[2] + ax[2] * side + (top ? L.up[2] * h : 0);
                c[i].s = right ? v[ri].s : v[le].s, c[i].t = top ? v[hi].t : v[lo].t;
            }
            static const int order[6] = {0, 1, 2, 0, 2, 3};
            for (int i = 0; i < 12; i++) s_cast[b.first + i] = c[i < 6 ? order[i] : 0];
        }
        if (any) cast = &s_cast;
    }
    // A room's walls nearest the camera are not drawn (the game takes them away
    // to show the room), and with them went their shadows: the room's shadows
    // changed as the camera turned and another wall went (the owner, on the
    // Thor, 2026-11-13). So what a room is built of is kept by the map, in the
    // world, once it has stood still a while (half a second: not a thing that
    // moves), and what is not drawn this frame is drawn into the shadow map
    // from there. (A door that has opened still casts as it stood shut.)
    struct Kept {
        u32 texparam, pltt, first, count, seen, since;  // first: into s_keptv (the world's places in ex ey ez)
    };
    static std::unordered_map<u64, Kept> s_kept;
    static std::vector<Vtx> s_keptv;
    static unsigned s_kept_map = ~0u;
    struct Extra { u32 texparam, pltt, first, count; };
    std::vector<Extra> extras;
    {
        unsigned mc = 0;
        wide::stage(&mc);
        if (mc != s_kept_map || L.battle) s_kept.clear(), s_keptv.clear(), s_kept_map = mc;
    }
    bool water = water_on && g_water.any && g_water.frame == &f;
    if (!L.battle && L.interior && f.e2w_ok) {
        const float* m = f.e2w;
        const float l2 = m[0] * m[0] + m[1] * m[1] + m[2] * m[2];
        auto world = [&](const Vtx& v, float* w) {
            for (int k = 0; k < 3; k++) w[k] = m[k] * v.ex + m[4 + k] * v.ey + m[8 + k] * v.ez + m[12 + k];
        };
        for (size_t bi = 0; bi < f.b.size(); bi++) {
            const Batch& b = f.b[bi];
            if (!b.world || b.translucent || L.emissive[bi] || b.count <= 12 || (water && g_water.kind[bi])) continue;
            float w0[3], w1[3];
            world(f.v[b.first], w0), world(f.v[b.first + b.count - 1], w1);
            u64 key = (static_cast<u64>(b.texparam) << 32 | b.pltt) * 0x9E3779B97F4A7C15ull + b.count;
            for (float c : w0) key = key * 1099511628211ull + static_cast<u64>(static_cast<s64>(std::lround(c * 8)));
            for (float c : w1) key = key * 1099511628211ull + static_cast<u64>(static_cast<s64>(std::lround(c * 8)));
            auto it = s_kept.find(key);
            if (it == s_kept.end()) {
                if (s_kept.size() < 65536) s_kept[key] = Kept{b.texparam, b.pltt, 0, 0, g_frame, g_frame};
                continue;
            }
            Kept& k = it->second;
            if (g_frame - k.seen > 1) k.since = g_frame;  // (it was away: counted again)
            k.seen = g_frame;
            if (!k.count && g_frame - k.since >= 30 && s_keptv.size() + b.count <= 2000000) {
                k.first = static_cast<u32>(s_keptv.size()), k.count = b.count;
                for (u32 i = b.first; i < b.first + b.count; i++) {
                    Vtx v = f.v[i];
                    float w[3];
                    world(f.v[i], w);
                    v.ex = w[0], v.ey = w[1], v.ez = w[2];
                    s_keptv.push_back(v);
                }
            }
        }
        for (const auto& kv : s_kept) {
            const Kept& k = kv.second;
            if (!k.count || k.seen == g_frame || l2 <= 0) continue;
            if (cast != &s_cast) s_cast = f.v, cast = &s_cast;
            extras.push_back(Extra{k.texparam, k.pltt, static_cast<u32>(s_cast.size()), k.count});
            for (u32 i = k.first; i < k.first + k.count; i++) {
                Vtx v = s_keptv[i];
                const float rel[3] = {v.ex - m[12], v.ey - m[13], v.ez - m[14]};
                v.ex = (m[0] * rel[0] + m[1] * rel[1] + m[2] * rel[2]) / l2;
                v.ey = (m[4] * rel[0] + m[5] * rel[1] + m[6] * rel[2]) / l2;
                v.ez = (m[8] * rel[0] + m[9] * rel[1] + m[10] * rel[2]) / l2;
                s_cast.push_back(v);
            }
        }
    }
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(cast->size() * sizeof(Vtx)), cast->data(), GL_STREAM_DRAW);
    glActiveTexture(GL_TEXTURE0);
    for (const Extra& b : extras) {
        u32 fmt = (b.texparam >> 26) & 7;
        bool textured = fmt && (st.dispcnt & 1);
        glUniform1i(us_textured, textured);
        if (textured) {
            int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
            glBindTexture(GL_TEXTURE_2D, texture(b.texparam, b.pltt, tw, th));
            glUniform2i(us_size, tw, th);
            glUniform4i(us_wrap, (b.texparam >> 16) & 1, (b.texparam >> 17) & 1, (b.texparam >> 18) & 1, (b.texparam >> 19) & 1);
        }
        glDrawArrays(GL_TRIANGLES, static_cast<GLint>(b.first), static_cast<GLsizei>(b.count));
    }
    for (size_t bi = 0; bi < f.b.size(); bi++) {
        const Batch& b = f.b[bi];
        if (!b.world || b.translucent || L.emissive[bi]) continue;
        if (L.battle && b.count <= 12) continue;  // (a battle's monsters: at a depth of their own, their shadows are blob_pass's)
        if (water && g_water.kind[bi]) continue;
        u32 fmt = (b.texparam >> 26) & 7;
        bool textured = fmt && (st.dispcnt & 1);
        glUniform1i(us_textured, textured);
        if (textured) {
            int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
            glBindTexture(GL_TEXTURE_2D, texture(b.texparam, b.pltt, tw, th));
            glUniform2i(us_size, tw, th);
            glUniform4i(us_wrap, (b.texparam >> 16) & 1, (b.texparam >> 17) & 1, (b.texparam >> 18) & 1, (b.texparam >> 19) & 1);
        }
        glDrawArrays(GL_TRIANGLES, static_cast<GLint>(b.first), static_cast<GLsizei>(b.count));
    }
    glDisable(GL_POLYGON_OFFSET_FILL);
    glBindVertexArray(0);
    glDisable(GL_DEPTH_TEST);
}

// A battle: the monsters' shadows, darkening the ground under them
void blob_pass(const Frame& f) {
    const Light& L = g_light;
    if (L.blobs.empty()) return;
    static const float kIdent[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};  // (the ovals are given on the picture)
    glUseProgram(g_shaftprog);
    glUniformMatrix4fv(uh_proj, 1, GL_FALSE, kIdent);
    glUniform1i(uh_wbuffer, 0);
    glDisable(GL_DEPTH_TEST);  // (the monsters are drawn over the stage)
    glDepthMask(GL_FALSE);
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ZERO, GL_ONE_MINUS_SRC_COLOR);
    glBindVertexArray(g_shaft_vao);
    glBindBuffer(GL_ARRAY_BUFFER, g_shaft_vbo);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(L.blobs.size() * sizeof(float)), L.blobs.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(L.blobs.size() / 7));
    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
}

// The windows' shafts over the lit frame: added light, hidden by what stands in front
void shaft_pass(const Frame& f) {
    const Light& L = g_light;
    if (L.shafts.empty() || L.shaft_proj >= f.projs.size()) return;
    glUseProgram(g_shaftprog);
    glUniformMatrix4fv(uh_proj, 1, GL_FALSE, f.projs[L.shaft_proj].data());
    glUniform1i(uh_wbuffer, (f.swap >> 1) & 1);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);
    glDepthRangef(0.0f, 0.99998f);
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    glBindVertexArray(g_shaft_vao);
    glBindBuffer(GL_ARRAY_BUFFER, g_shaft_vbo);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(L.shafts.size() * sizeof(float)), L.shafts.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(L.shafts.size() / 7));
    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
}

// The lights' halos over the lit frame
void halo_pass(const Frame& f, int h) {
    const Light& L = g_light;
    if (L.halos.empty() || L.shaft_proj >= f.projs.size()) return;
    glUseProgram(g_haloprog);
    glUniformMatrix4fv(ua_proj, 1, GL_FALSE, f.projs[L.shaft_proj].data());
    glUniform1i(ua_wbuffer, (f.swap >> 1) & 1);
    glUniform1f(ua_vh, static_cast<float>(h));
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);
    glDepthRangef(0.0f, 0.99998f);
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    glBindVertexArray(g_shaft_vao);
    glBindBuffer(GL_ARRAY_BUFFER, g_shaft_vbo);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(L.halos.size() * sizeof(float)), L.halos.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(L.halos.size() / 7));
    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
}

// Dust in the air, over the lit frame (additive specks)
void dust_pass(int w, int h) {
    glUseProgram(g_dustprog);
    glUniform1f(ud_time, g_time);
    glUniform1f(ud_aspect, h / 1080.0f);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    glBindVertexArray(g_vao);
    glDrawArrays(GL_POINTS, 0, 90);
    glBindVertexArray(0);
    glDisable(GL_BLEND);
    (void)w;
}

void draw(const Frame& f, const hw::Gx3dState& st, bool map) {
    if (!f.v.empty()) {
        glUseProgram(g_prog);
        const bool lit = g_lit_pass && g_light.on && !map && !g_ds_pass && !g_refl_pass && !g_id_pass;
        glUniform1i(u_lit, 0);
        if (lit) {
            const Light& L = g_light;
            glUniformMatrix4fv(u_lightm, 1, GL_FALSE, L.lightm);
            glUniform3fv(u_sun, 1, L.sun);
            glUniform1f(u_unit, L.unit);
            glUniform3fv(u_ambient, 1, L.ambient);
            glUniform4fv(u_lantern, 1, L.lantern);
            glUniform2f(u_farfade, L.battle ? 24.0f : 0.0f, L.battle ? 58.0f : 0.0f);
            glUniform1f(u_shine, L.shine);
            glUniform3fv(u_keycol, 1, L.keycol);
            glUniform1i(u_nlights, L.n);
            glUniform1i(u_nwin, L.nproj);
            {  // the Lights block, as the shader lays it out (std140: vec4 after vec4)
                static float blk[(2 * L.kLights + 6 * L.kProj) * 4];
                float* lc = blk + L.kLights * 4;
                float* w = lc + L.kLights * 4;
                memcpy(blk, L.pos, sizeof(float) * 4 * L.n);
                for (int i = 0; i < L.n; i++) lc[4 * i] = L.col[i][0], lc[4 * i + 1] = L.col[i][1], lc[4 * i + 2] = L.col[i][2];
                for (int i = 0; i < L.nproj; i++) {
                    const float* src[5] = {L.wc[i], L.wh[i], L.wy[i], L.wdir[i], L.wn[i]};
                    for (int a = 0; a < 5; a++)
                        for (int k = 0; k < 3; k++) w[(a * L.kProj + i) * 4 + k] = src[a][k];
                    w[i * 4 + 3] = L.wlen[i];
                    w[(4 * L.kProj + i) * 4 + 3] = static_cast<float>(L.wti[i]);
                    for (int k = 0; k < 4; k++) w[(5 * L.kProj + i) * 4 + k] = L.wst[i][k];
                }
                glBindBuffer(GL_UNIFORM_BUFFER, g_lights_ubo);
                glBufferData(GL_UNIFORM_BUFFER, sizeof(blk), blk, GL_STREAM_DRAW);
                glBindBufferBase(GL_UNIFORM_BUFFER, 0, g_lights_ubo);
            }
            if (L.nproj) {
                for (int i = 0; i < L.nglass; i++) {
                    glActiveTexture(GL_TEXTURE7 + i);
                    glBindTexture(GL_TEXTURE_2D, L.wtex[i]);
                }
            }
            glActiveTexture(GL_TEXTURE6);
            glBindTexture(GL_TEXTURE_2D, g_shadow_tex);
            glActiveTexture(GL_TEXTURE0);
        }
        glUniform1i(u_overhead, map ? 1 : 0);
        glUniform1i(u_snap, 0);
        glUniform1i(u_flipy, g_ds_pass ? 1 : 0);
        glUniform1i(u_reflpass, g_refl_pass ? 1 : 0);
        if (g_refl_pass) glUniform4fv(u_plane, 1, g_water.plane);
        // the HD water: this frame's (render), in the HD picture only
        bool water = water_on && g_water.any && g_water.frame == &f && !g_ds_pass && !map && !g_id_pass;
        // the far plane just in front of the cleared depth, as on the DS (its
        // clear value 0x7FFF is past the far plane's depth): polygons on the far
        // plane (the world map's ground) pass the test
        glDepthRangef(0.0f, 0.99998f);
        glBindVertexArray(g_vao);
        glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(f.v.size() * sizeof(Vtx)), f.v.data(), GL_STREAM_DRAW);
        glActiveTexture(GL_TEXTURE0);
        float toon[96];
        for (int i = 0; i < 32; i++) {
            u16 c = st.toon[i];
            toon[i * 3] = (c & 31) / 31.0f, toon[i * 3 + 1] = ((c >> 5) & 31) / 31.0f, toon[i * 3 + 2] = ((c >> 10) & 31) / 31.0f;
        }
        glUniform3fv(u_toon, 32, toon);
        glUniform1i(u_highlight, (st.dispcnt >> 1) & 1);
        glUniform1i(u_wbuffer, map ? 0 : (f.swap >> 1) & 1);
        glUniform1f(u_alpharef, (st.dispcnt & 4) ? st.alpharef / 31.0f : 0.0f);
        glEnable(GL_DEPTH_TEST);
        // The DS draws no translucent pixel over one a translucent polygon of the
        // same polygon ID drew: a nearly clear shape cuts a hole in a darkening
        // quad of its ID drawn after it (the spotlight on Pankraz in the prologue).
        // The stencil holds 0x40 | ID where a polygon with alpha < 31 drew, 0
        // where an opaque one did.
        glEnable(GL_STENCIL_TEST);
        glStencilMask(0xFF);
        glClearStencil(0);
        glClear(GL_STENCIL_BUFFER_BIT);
        bool blend = (st.dispcnt & 8) != 0 && !g_id_pass;
        glUniform4f(u_idcol, 0, 0, 0, 0);
        for (int pass = 0; pass < 2; pass++) {  // opaque, then translucent
            if (pass == 1 && blend) {
                glEnable(GL_BLEND);
                glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
            } else {
                glDisable(GL_BLEND);
            }
            for (const Batch& b : f.b) {
                if (b.translucent != (pass == 1) || (map && !b.world)) continue;
                if (g_skip_small && b.count <= 12) continue;  // the explored map: no characters
                u8 kind = water ? g_water.kind[&b - f.b.data()] : 0;
                if (kind == texnames::WATER && !g_water.any3d) kind = 0;
                if (kind == texnames::WATER_SPARKLE) continue;  // the HD water has its own glints
                if (kind == KIND_TILES && !g_refl_pass) {
                    draw_water(f, b, pass, true);
                    continue;
                }
                if (g_refl_pass) {  // the mirrored world: no water, no 2D
                    if (!b.world || kind == texnames::WATER) continue;
                    glUniformMatrix4fv(u_projm, 1, GL_FALSE, f.projs[b.proj].data());
                    glUniform1i(u_keep, b.keep || texnames::kind(b.texparam, b.pltt) == texnames::BRIDGE ? 1 : 0);
                }
                if (kind == texnames::WATER && !g_refl_pass) {
                    draw_water(f, b, pass, false);
                    continue;
                }
                u32 fmt = (b.texparam >> 26) & 7;
                bool textured = fmt && (st.dispcnt & 1);
                glUniform1i(u_textured, textured);
                int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
                // the effect's picture: a direct colour 256x256 texture (the capture of
                // the widened view, the whole width), drawn from the last HD frame
                bool snap = !g_ds_pass && textured && effect && g_last_ok && !map && fmt == 7 && tw == 256 && th == 256;
                glUniform1i(u_snap, snap ? 1 : 0);
                if (snap) {
                    glBindTexture(GL_TEXTURE_2D, g_last_tex);
                    glUniform1f(u_snapx, 1.0f);
                } else if (textured) {
                    // (the HD picture draws a texture's HD replacement; the DS's own picture the DS's)
                    const Tex& te = texture_entry(b.texparam, b.pltt, tw, th);
                    const bool hd = te.hd && !g_ds_pass && !map;
                    glBindTexture(GL_TEXTURE_2D, hd ? te.hd : te.id);
                    glUniform1i(u_texscale, hd ? te.hd_scale : 1);
                    glUniform2i(u_size, tw, th);
                    glUniform4i(u_wrap, (b.texparam >> 16) & 1, (b.texparam >> 17) & 1, (b.texparam >> 18) & 1,
                                (b.texparam >> 19) & 1);
                }
                glUniform1i(u_mode, (b.attr >> 4) & 3);
                if (lit) {  // the world is lit; flames and 2D pictures are drawn as they are
                    u8 shines = g_light.emissive[static_cast<size_t>(&b - f.b.data())];  // 1: a light, 2: a lamplit window
                    glUniform1i(u_lit, !b.world ? 0 : shines ? 1 + shines : 1);  // (3: glowing ground, lit 4)
                    glUniform1i(u_sprite, b.count <= 12 ? 1 : 0);
                }
                // (an untextured one is a backdrop: kept over the whole width)
                glUniform1f(u_flatx, b.world || map || !textured || snap ? 1.0f : g_flat);
                glUniform1f(u_flaty, b.world || map || !textured || snap ? 1.0f : g_flaty);
                glUniform1i(u_tilesnap, world_map && !g_ds_pass && !b.world && !map && textured && !snap ? 1 : 0);
                glUniform1f(u_dim, b.world && !map ? g_dim : 1.0f);
                glDepthFunc((b.attr & (1u << 14)) ? GL_LEQUAL : GL_LESS);
                glDepthMask((pass == 0 || (b.attr & (1u << 11))) ? GL_TRUE : GL_FALSE);
                u32 alpha = (b.attr >> 16) & 31;
                if (pass == 0) {
                    glStencilFunc(GL_ALWAYS, 0, 0xFF);
                    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
                } else if (alpha != 0 && alpha != 31) {
                    u32 id = 0x40 | ((b.attr >> 24) & 0x3F);
                    glStencilFunc(GL_NOTEQUAL, static_cast<GLint>(id), 0x7F);
                    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
                } else {  // translucent only through its texture: as before
                    glStencilFunc(GL_ALWAYS, 0, 0xFF);
                    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
                }
                if (g_id_pass) {  // batch i (from 1): 4 bits each of r, g, b
                    u32 i = static_cast<u32>(&b - f.b.data()) + 1;
                    glUniform4f(u_idcol, ((i & 15) * 16 + 8) / 255.0f, (((i >> 4) & 15) * 16 + 8) / 255.0f,
                                (((i >> 8) & 15) * 16 + 8) / 255.0f, 1.0f);
                }
                glDrawArrays(GL_TRIANGLES, static_cast<GLint>(b.first), static_cast<GLsizei>(b.count));
            }
        }
        glUniform4f(u_idcol, 0, 0, 0, 0);
        glDisable(GL_BLEND);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_STENCIL_TEST);
        glDepthMask(GL_TRUE);
        glBindVertexArray(0);
    }
}

std::string ids_dump;

namespace {
// Debug (ids_dump): f drawn with each batch in its own colour into the target
// (w x h), read back and written with the batch list and the batches' textures
void write_ids(const Frame& f, const hw::Gx3dState& st, int w, int h) {
    std::string prefix = ids_dump;
    ids_dump.clear();
    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    glClearColor(0, 0, 0, 1);
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    g_id_pass = true;
    draw(f, st, false);
    g_id_pass = false;
    glBindFramebuffer(GL_READ_FRAMEBUFFER, g_ms_fbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_fbo);
    glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    std::vector<unsigned char> px(static_cast<size_t>(w) * h * 4);
    GLint pbo = 0;  // into memory, not the pixel pack buffer the DS renderer keeps bound
    glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pbo);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, g_fbo);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    glBindBuffer(GL_PIXEL_PACK_BUFFER, static_cast<GLuint>(pbo));
    if (FILE* o = fopen((prefix + ".rgba").c_str(), "wb")) fwrite(px.data(), 1, px.size(), o), fclose(o);
    FILE* t = fopen((prefix + ".txt").c_str(), "w");
    FILE* tb = fopen((prefix + "_tex.bin").c_str(), "wb");
    if (t) fprintf(t, "size %d %d dispcnt %x clear %x swap %x\n", w, h, st.dispcnt, st.clear1, f.swap);
    std::vector<u64> written;
    for (size_t i = 0; i < f.b.size(); i++) {
        const Batch& b = f.b[i];
        float x0 = 9, y0 = 9, x1 = -9, y1 = -9, s0 = 1e9f, t0 = 1e9f, s1 = -1e9f, t1 = -1e9f, ey0 = 1e9f, ey1 = -1e9f;
        for (u32 k = b.first; k < b.first + b.count; k++) {
            const Vtx& v = f.v[k];
            s0 = std::min(s0, v.s), s1 = std::max(s1, v.s), t0 = std::min(t0, v.t), t1 = std::max(t1, v.t);
            ey0 = std::min(ey0, v.ey), ey1 = std::max(ey1, v.ey);
            if (v.w <= 0) continue;
            x0 = std::min(x0, v.x / v.w), x1 = std::max(x1, v.x / v.w), y0 = std::min(y0, v.y / v.w), y1 = std::max(y1, v.y / v.w);
        }
        const Vtx& c = f.v[b.first];
        if (t)
            fprintf(t, "%zu %s%s n %u tex %08x pltt %x attr %08x ndc %.2f %.2f %.2f %.2f st %.0f %.0f %.0f %.0f eyey %.3f %.3f col %.2f %.2f %.2f %.2f name %s model %s\n",
                    i + 1, b.world ? "W" : "2", b.translucent ? "t" : "o", b.count / 3, b.texparam, b.pltt, b.attr, x0, x1, y0, y1,
                    s0, s1, t0, t1, ey0, ey1, c.r, c.g, c.b, c.a, texnames::name(b.texparam, b.pltt), texnames::model(b.texparam, b.pltt));
        u32 fmt = (b.texparam >> 26) & 7;
        u64 key = static_cast<u64>(b.texparam) | static_cast<u64>(b.pltt) << 32;
        if (!tb || !fmt || std::find(written.begin(), written.end(), key) != written.end()) continue;
        written.push_back(key);
        int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
        decode(b.texparam, b.pltt, tw, th);
        u32 hd[4] = {b.texparam, b.pltt, static_cast<u32>(tw), static_cast<u32>(th)};
        fwrite(hd, 4, 4, tb);
        fwrite(g_rgba.data(), 4, g_rgba.size(), tb);
    }
    if (t) fclose(t);
    if (tb) fclose(tb);
    rt_log("gx3d: ids written to %s (%zu batches)", prefix.c_str(), f.b.size());
    // the frame itself again
    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    u32 cc = st.clear1;
    glClearColor((cc & 31) / 31.0f, ((cc >> 5) & 31) / 31.0f, ((cc >> 10) & 31) / 31.0f, ((cc >> 16) & 31) / 31.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

// ---- the HD water ----
constexpr u32 kDqvGlobal = 0x0209d6cc, kDqvGlobalMapNo = 0x6c;  // the map's number (as gameinfo.cpp)
using V3 = std::array<float, 3>;
V3 sub(const V3& a, const V3& b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
float dot3(const V3& a, const V3& b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
V3 cross3(const V3& a, const V3& b) { return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]}; }
V3 norm3(const V3& a) {
    float l = std::sqrt(dot3(a, a));
    return l > 0 ? V3{a[0] / l, a[1] / l, a[2] / l} : V3{0, 1, 0};
}

// The tile sheet's water mask (TileMask), from its pixels as now in VRAM. The
// world map's sheet changes every few frames (its water animates) while its
// water stays where it was: masks are kept by their water pixels (g_mask_cache,
// whose textures the masks in use share) and made only for a new shape.
void build_tile_mask(TileMask& m, u32 tp, u32 pltt, int w, int h, u64 hash) {
    decode(tp, pltt, w, h);
    // At night (and in the dark world) the game tints the sheet's palette from the
    // one it loaded (FieldData::setPaletteRate): bluish grass and rock would pass
    // the water test and show as specks of foam. The test reads the loaded
    // colours, found by each shown colour, while VRAM holds the game's tinted
    // palette (the FieldData drawBlock last drew from)
    std::vector<u16> loaded;  // shown DS colour -> loaded one (0xFFFF: none)
    if (u32 fd = wide::world_field_data) {
        u32 fmt = (tp >> 26) & 7, n = fmt == 4 ? 256 : fmt == 3 ? 16 : 0;
        bool same = n > 0, tinted = false;
        for (u32 i = 0; same && i < n; i++) {
            u16 shown = mem::at<u16>(fd + dqv::FIELDDATA_BLOCK_PALETTE + i * 2);
            same = (pal16((pltt << 4) + i * 2) & 0x7FFF) == (shown & 0x7FFF);
            tinted |= shown != mem::at<u16>(fd + dqv::FIELDDATA_BLOCK_PALETTE_ORG + i * 2);
        }
        if (same && tinted) {
            loaded.assign(0x8000, 0xFFFF);
            for (u32 i = 0; i < n; i++)
                loaded[mem::at<u16>(fd + dqv::FIELDDATA_BLOCK_PALETTE + i * 2) & 0x7FFF] =
                    mem::at<u16>(fd + dqv::FIELDDATA_BLOCK_PALETTE_ORG + i * 2) & 0x7FFF;
        }
    }
    std::vector<u8> water(static_cast<size_t>(w) * h);
    size_t count = 0;
    float sum = 0;
    for (size_t i = 0; i < water.size(); i++) {
        u32 c = g_rgba[i];
        int r = c & 255, g2 = (c >> 8) & 255, b = (c >> 16) & 255;
        int tr = r, tg = g2, tb = b;  // the loaded colour, for the test
        if (!loaded.empty()) {
            u16 o = loaded[(r >> 3) | (g2 >> 3) << 5 | (b >> 3) << 10];
            if (o != 0xFFFF) {
                u32 oc = rgb15(o, 31);
                tr = oc & 255, tg = (oc >> 8) & 255, tb = (oc >> 16) & 255;
            }
        }
        water[i] = (c >> 24) && tb >= 90 && tb > tr + 60 && tb > tg + 20;
        if (water[i]) count++, sum += (0.2126f * r + 0.7152f * g2 + 0.0722f * b) / 255.0f;
    }
    u64 key = fnv(water.data(), water.size(), 0xcbf29ce484222325ull) * 31 + static_cast<u64>(w) * 1031 +
              static_cast<u64>(h);
    auto c = g_mask_cache.find(key);
    if (c != g_mask_cache.end()) {
        m = c->second;
        m.hash = hash;
        m.luma = count ? sum / count : 0;
        return;
    }
    if (g_mask_cache.size() >= 32) {  // (many sheets: start again)
        for (auto& e : g_mask_cache) glDeleteTextures(1, &e.second.tex);
        g_mask_cache.clear();
        for (auto& e : g_tile_masks) e.second = TileMask{};
    }
    auto t0 = std::chrono::steady_clock::now();
    // each water pixel: the distance to the nearest land pixel of its tile (15 at most).
    // Exact, in two steps: down each column of the tile the nearest land above or
    // below (col), then for each pixel the nearest of those over the tile's columns
    std::vector<u8> out(water.size());
    constexpr int kNone = 1000;
    int col[16][16];  // [x][y] within the tile
    for (int ty = 0; ty < h; ty += 16)
        for (int tx = 0; tx < w; tx += 16) {
            int cw = std::min(16, w - tx), ch = std::min(16, h - ty);
            for (int x = 0; x < cw; x++) {
                int last = -kNone;
                for (int y = 0; y < ch; y++) {
                    if (!water[static_cast<size_t>(ty + y) * w + tx + x]) last = y;
                    col[x][y] = std::min(kNone, y - last);
                }
                last = 2 * kNone;
                for (int y = ch - 1; y >= 0; y--) {
                    if (!water[static_cast<size_t>(ty + y) * w + tx + x]) last = y;
                    col[x][y] = std::min(col[x][y], last - y);
                }
            }
            for (int y = 0; y < ch; y++)
                for (int x = 0; x < cw; x++) {
                    size_t i = static_cast<size_t>(ty + y) * w + tx + x;
                    if (!water[i]) continue;
                    int best2 = -1;
                    for (int x2 = 0; x2 < cw; x2++) {
                        int g = col[x2][y];
                        if (g >= kNone) continue;
                        int d2 = (x - x2) * (x - x2) + g * g;
                        if (best2 < 0 || d2 < best2) best2 = d2;
                    }
                    float best = best2 < 0 ? 15.0f : std::min(15.0f, std::sqrt(static_cast<float>(best2)));
                    out[i] = static_cast<u8>(std::max(1.0f, best) * 17.0f);
                }
        }
    TileMask& n = g_mask_cache[key];
    glGenTextures(1, &n.tex);
    glBindTexture(GL_TEXTURE_2D, n.tex);
    GLint pbo = 0;  // from memory, not a bound pixel unpack buffer
    glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING, &pbo);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, w, h, 0, GL_RED, GL_UNSIGNED_BYTE, out.data());
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, static_cast<GLuint>(pbo));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    n.bits = water;
    n.water = count > static_cast<size_t>(w) * h / 100;
    m = n;
    m.hash = hash;
    m.luma = count ? sum / count : 0;
    static unsigned s_made;
    if (++s_made % 8 == 1 && debug_log)
        rt_log("gx3d: water: tile sheet %08x/%x: %zu water pixels of %d%s, mask made in %.1f ms (%u made)", tp, pltt,
               count, w * h, loaded.empty() ? "" : " (palette untinted)", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(),
               s_made);
}

// The visible map's water grid (Grid) from the frame's tile batches (kind
// KIND_TILES): their quads (two triangles, q0 q1 q2 and q0 q2 q3) each show
// one tile, its texture's s along x and t along y
void build_grid(const Frame& f, const std::vector<u8>& kind) {
    u64 sig = 0xcbf29ce484222325ull;
    float x0 = 1e30f, y0 = 1e30f, x1 = -1e30f, y1 = -1e30f, cell = 0;
    for (size_t i = 0; i < f.b.size(); i++) {
        if (kind[i] != KIND_TILES) continue;
        const Batch& b = f.b[i];
        for (u32 k = b.first; k < b.first + b.count; k++) {
            const Vtx& v = f.v[k];
            x0 = std::min(x0, v.ex), y0 = std::min(y0, v.ey), x1 = std::max(x1, v.ex), y1 = std::max(y1, v.ey);
            u32 bits[4];
            memcpy(bits, &v.ex, 4), memcpy(bits + 1, &v.ey, 4), memcpy(bits + 2, &v.s, 4), memcpy(bits + 3, &v.t, 4);
            for (u32 x : bits) sig = (sig ^ x) * 0x100000001b3ull;
        }
        if (cell == 0 && b.count >= 6) {  // a texel's size: the first quad's width over its texels
            const Vtx* q = &f.v[b.first];
            float ds = std::round(std::max(std::fabs(q[1].s - q[0].s), std::fabs(q[2].s - q[0].s)));
            float dx = std::max(std::fabs(q[1].ex - q[0].ex), std::fabs(q[2].ex - q[0].ex));
            if (ds > 0) cell = dx / ds;
        }
    }
    if (cell <= 0 || x1 <= x0 || sig == g_grid.sig) return;
    g_grid.sig = sig;
    int gw = std::min(1024, static_cast<int>((x1 - x0) / cell) + 1), gh = std::min(1024, static_cast<int>((y1 - y0) / cell) + 1);
    std::vector<float> d(static_cast<size_t>(gw) * gh, 1e9f);  // 0: land, else the distance (water, or not drawn)
    for (size_t i = 0; i < f.b.size(); i++) {
        if (kind[i] != KIND_TILES) continue;
        const Batch& b = f.b[i];
        const TileMask& m = g_tile_masks[static_cast<u64>(b.texparam) | static_cast<u64>(b.pltt) << 32];
        int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
        if (m.bits.size() != static_cast<size_t>(tw) * th) continue;
        for (u32 k = b.first; k + 6 <= b.first + b.count; k += 6) {
            const Vtx* q = &f.v[k];
            // the quad's corners: texture to eye space along each axis
            float s0 = 1e9f, s1 = -1e9f, t0 = 1e9f, t1 = -1e9f, ex0 = 0, ex1 = 0, ey0 = 0, ey1 = 0;
            for (int j = 0; j < 6; j++) {
                if (q[j].s < s0) s0 = q[j].s, ex0 = q[j].ex;
                if (q[j].s > s1) s1 = q[j].s, ex1 = q[j].ex;
                if (q[j].t < t0) t0 = q[j].t, ey0 = q[j].ey;
                if (q[j].t > t1) t1 = q[j].t, ey1 = q[j].ey;
            }
            // (whole texels: the quad's corners are 1/16 texel in, see emit)
            s0 = std::round(s0), s1 = std::round(s1), t0 = std::round(t0), t1 = std::round(t1);
            if (s1 - s0 < 1 || t1 - t0 < 1) continue;
            float kx = (ex1 - ex0) / (s1 - s0), ky = (ey1 - ey0) / (t1 - t0);
            for (int t = static_cast<int>(t0); t < static_cast<int>(t1); t++)
                for (int s2 = static_cast<int>(s0); s2 < static_cast<int>(s1); s2++) {
                    if (s2 < 0 || t < 0 || s2 >= tw || t >= th) continue;
                    float ex = ex0 + (s2 + 0.5f - s0) * kx, ey = ey0 + (t + 0.5f - t0) * ky;
                    int gx = static_cast<int>((ex - x0) / cell), gy = static_cast<int>((ey - y0) / cell);
                    if (gx < 0 || gy < 0 || gx >= gw || gy >= gh) continue;
                    if (!m.bits[static_cast<size_t>(t) * tw + s2]) d[static_cast<size_t>(gy) * gw + gx] = 0;
                }
        }
    }
    // distances to land: two chamfer passes (1, 1.41)
    auto at = [&](int x, int y) -> float& { return d[static_cast<size_t>(y) * gw + x]; };
    for (int y = 0; y < gh; y++)
        for (int x = 0; x < gw; x++) {
            float& v = at(x, y);
            if (x > 0) v = std::min(v, at(x - 1, y) + 1);
            if (y > 0) v = std::min(v, at(x, y - 1) + 1);
            if (x > 0 && y > 0) v = std::min(v, at(x - 1, y - 1) + 1.41f);
            if (x + 1 < gw && y > 0) v = std::min(v, at(x + 1, y - 1) + 1.41f);
        }
    for (int y = gh - 1; y >= 0; y--)
        for (int x = gw - 1; x >= 0; x--) {
            float& v = at(x, y);
            if (x + 1 < gw) v = std::min(v, at(x + 1, y) + 1);
            if (y + 1 < gh) v = std::min(v, at(x, y + 1) + 1);
            if (x + 1 < gw && y + 1 < gh) v = std::min(v, at(x + 1, y + 1) + 1.41f);
            if (x > 0 && y + 1 < gh) v = std::min(v, at(x - 1, y + 1) + 1.41f);
        }
    std::vector<u8> out(d.size());
    for (size_t i = 0; i < d.size(); i++) out[i] = static_cast<u8>(std::min(d[i] + 0.5f, 36.0f) * 7.0f);
    if (!g_grid.tex) glGenTextures(1, &g_grid.tex);
    glBindTexture(GL_TEXTURE_2D, g_grid.tex);
    GLint pbo = 0;  // from memory, not a bound pixel unpack buffer
    glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING, &pbo);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, gw, gh, 0, GL_RED, GL_UNSIGNED_BYTE, out.data());
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, static_cast<GLuint>(pbo));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    g_grid.w = gw, g_grid.h = gh, g_grid.x0 = x0, g_grid.y0 = y0, g_grid.cell = cell;
}

// The camera (eye space) of a projection: where clip x, y and w are all 0
bool camera_of(const std::array<float, 16>& p, V3& c) {
    // rows 0, 1 and 3 of clip = P (e, 1): P[k*4+i] is column k, row i
    float a[3][3], r[3];
    const int rows[3] = {0, 1, 3};
    for (int j = 0; j < 3; j++) {
        for (int k = 0; k < 3; k++) a[j][k] = p[k * 4 + rows[j]];
        r[j] = -p[12 + rows[j]];
    }
    float det = a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
                a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
    if (std::fabs(det) < 1e-12f) return false;
    for (int k = 0; k < 3; k++) {
        float m[3][3];
        memcpy(m, a, sizeof(m));
        for (int j = 0; j < 3; j++) m[j][k] = r[j];
        c[k] = (m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
                m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0])) / det;
    }
    return true;
}

// Which of f's batches are water (by their textures' names, texnames: the
// models are read again when a big texture changed since), and the water's
// plane, shore, light and sun; then the world mirrored in that plane into
// g_refl_tex (half the picture's size)
void prepare_water(const Frame& f, const hw::Gx3dState& st, int w, int h) {
    Water& W = g_water;
    W.frame = &f;
    W.any = W.any3d = false;
    W.kind.assign(f.b.size(), 0);
    if (!water_on || water_debug < 0 || intro_scene || !(st.dispcnt & 1)) return;  // (-1: debug, the game's water)
    // the models are read again for a new map, or for a big texture none of
    // them had at the last reading (a model loaded since; each such texture once)
    static u32 s_scanned;  // g_frame of the last reading
    static s32 s_map = -1;
    static std::vector<u64> s_tried;  // textures in no model at the last reading
    s32 map_no = mem::at<s32>(kDqvGlobal + kDqvGlobalMapNo);
    bool stale = map_no != s_map;
    for (const Batch& b : f.b) {
        if (!b.world || !((b.texparam >> 26) & 7) || b.count < 18) continue;  // (not the characters' frames)
        u64 k = static_cast<u64>(b.texparam) | static_cast<u64>(b.pltt) << 32;
        if (texnames::kind(b.texparam, b.pltt) == texnames::UNKNOWN &&
            std::find(s_tried.begin(), s_tried.end(), k) == s_tried.end())
            stale = true;
    }
    if (stale && g_frame - s_scanned >= 10) {
        texnames::rescan();
        s_scanned = g_frame;
        if (map_no != s_map) s_tried.clear();
        s_map = map_no;
        for (const Batch& b : f.b)
            if (b.world && ((b.texparam >> 26) & 7) && b.count >= 18 && texnames::kind(b.texparam, b.pltt) == texnames::UNKNOWN)
                s_tried.push_back(static_cast<u64>(b.texparam) | static_cast<u64>(b.pltt) << 32);
    }
    // the world map's tile sheet (a big flat texture): its water pixels
    if (world_map) {
        for (size_t i = 0; i < f.b.size(); i++) {
            const Batch& b = f.b[i];
            int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
            if (b.world || !((b.texparam >> 26) & 7) || tw * th < 128 * 256) continue;
            const Tex& t = texture_entry(b.texparam, b.pltt, tw, th);
            TileMask& m = g_tile_masks[static_cast<u64>(b.texparam) | static_cast<u64>(b.pltt) << 32];
            if (!m.tex || m.hash != t.hash) build_tile_mask(m, b.texparam, b.pltt, tw, th, t.hash);
            if (!m.water) continue;
            W.kind[i] = KIND_TILES;
            W.any = true;
            const Vtx& v0 = f.v[b.first];
            W.tile_light = std::max(0.12f, std::min(1.25f, m.luma * (v0.r + v0.g + v0.b) / 3 / 0.303f));
        }
    }
    // the time of day: the sun's height and colour, the sky's
    struct Sky {
        float elev, suncol[3], sky[3];
    };
    static const Sky kSky[5] = {
        {0.55f, {1.0f, 0.97f, 0.90f}, {0.55f, 0.72f, 0.95f}},  // (no zone: day)
        {0.24f, {1.0f, 0.85f, 0.65f}, {0.65f, 0.72f, 0.86f}},  // morning
        {0.55f, {1.0f, 0.97f, 0.90f}, {0.55f, 0.72f, 0.95f}},  // day
        {0.14f, {1.0f, 0.62f, 0.32f}, {0.86f, 0.62f, 0.48f}},  // evening
        {0.50f, {0.55f, 0.65f, 0.90f}, {0.10f, 0.14f, 0.28f}},  // night
    };
    s32 zone = mem::at<s32>(dqv::StageFlags + dqv::STAGE_TIME_ZONE);
    const Sky& sk = kSky[zone >= 1 && zone <= 4 ? zone : 0];
    float night = zone == 4 ? 0.6f : 1.0f;
    if (W.any) {  // the world map's tiles: their sun ahead (up the screen: -y), a little to the left
        {
            auto t0 = std::chrono::steady_clock::now();
            build_grid(f, W.kind);
            static double s_sum, s_max;  // debug: the grid's cost (made again when the view moves)
            double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            s_sum += ms, s_max = std::max(s_max, ms);
            if (debug_log && g_frame % 300 == 1) {
                rt_log("gx3d: water grid %.2f ms a frame, worst %.1f", s_sum / 300, s_max);
                s_sum = s_max = 0;
            }
        }
        float ce = std::cos(sk.elev), se = std::sin(sk.elev), az = -0.35f;
        W.tsun[0] = std::sin(az) * ce, W.tsun[1] = -std::cos(az) * ce, W.tsun[2] = se;
        for (int j = 0; j < 3; j++) W.suncol[j] = sk.suncol[j] * night, W.sky[j] = sk.sky[j] * std::min(W.tile_light, 1.0f);
    }
    const Batch* first = nullptr;
    for (size_t i = 0; i < f.b.size(); i++) {
        const Batch& b = f.b[i];
        if (!b.world || !((b.texparam >> 26) & 7)) continue;
        W.kind[i] = static_cast<u8>(texnames::kind(b.texparam, b.pltt));
        if (W.kind[i] == texnames::WATER && !first) first = &b;
    }
    if (!first) return;
    // the plane: the water triangles' normals (by area), through their centre
    V3 n = {0, 0, 0}, centre = {0, 0, 0};
    float area = 0;
    for (size_t i = 0; i < f.b.size(); i++) {
        if (W.kind[i] != texnames::WATER) continue;
        const Batch& b = f.b[i];
        for (u32 k = b.first; k + 3 <= b.first + b.count; k += 3) {
            const Vtx* t = &f.v[k];
            V3 a = {t[0].ex, t[0].ey, t[0].ez}, bb = {t[1].ex, t[1].ey, t[1].ez}, c = {t[2].ex, t[2].ey, t[2].ez};
            V3 cr = cross3(sub(bb, a), sub(c, a));
            float ar = std::sqrt(dot3(cr, cr)) / 2;
            for (int j = 0; j < 3; j++) n[j] += cr[j], centre[j] += (a[j] + bb[j] + c[j]) / 3 * ar;
            area += ar;
        }
    }
    if (area <= 0) return;
    for (int j = 0; j < 3; j++) centre[j] /= area;
    n = norm3(n);
    V3 cam;
    if (!camera_of(f.projs[first->proj], cam)) return;
    if (dot3(n, sub(cam, centre)) < 0) n = {-n[0], -n[1], -n[2]};  // up: the camera's side
    W.any = W.any3d = true;
    for (int j = 0; j < 3; j++) W.plane[j] = n[j], W.cam[j] = cam[j], W.po[j] = centre[j];
    W.plane[3] = -dot3(n, centre);
    V3 pu = norm3(cross3(n, std::fabs(n[0]) < 0.9f ? V3{1, 0, 0} : V3{0, 1, 0})), pv = cross3(n, pu);
    for (int j = 0; j < 3; j++) W.pu[j] = pu[j], W.pv[j] = pv[j];
    // the shore: where the land meets the water. The water is a sheet under
    // the ground (the town's river: the ground's banks cut its shape), so not
    // its own outline: each land triangle that crosses the water's plane (a
    // little above it) gives a piece of the waterline. Not the characters
    // (small batches), not the water itself.
    W.edges.clear();
    const float lift = 0.02f;
    for (size_t i = 0; i < f.b.size(); i++) {
        const Batch& b = f.b[i];
        if (!b.world || b.count < 18 || W.kind[i] == texnames::WATER || W.kind[i] == texnames::WATER_SPARKLE) continue;
        for (u32 k = b.first; k + 3 <= b.first + b.count; k += 3) {
            const Vtx* t = &f.v[k];
            V3 p[3];
            float s[3];
            for (int j = 0; j < 3; j++) {
                p[j] = {t[j].ex, t[j].ey, t[j].ez};
                s[j] = dot3(n, p[j]) + W.plane[3] - lift;
            }
            if ((s[0] > 0) == (s[1] > 0) && (s[1] > 0) == (s[2] > 0)) continue;
            float pts[4];
            int np = 0;
            for (int j = 0; j < 3 && np < 4; j++) {
                int k2 = (j + 1) % 3;
                if ((s[j] > 0) == (s[k2] > 0)) continue;
                float u = s[j] / (s[j] - s[k2]);
                V3 x = {p[j][0] + (p[k2][0] - p[j][0]) * u, p[j][1] + (p[k2][1] - p[j][1]) * u, p[j][2] + (p[k2][2] - p[j][2]) * u};
                pts[np++] = dot3(sub(x, centre), pu);
                pts[np++] = dot3(sub(x, centre), pv);
            }
            if (np == 4) W.edges.insert(W.edges.end(), pts, pts + 4);
        }
    }
    W.nedges = static_cast<int>(W.edges.size() / 4);
    if (W.nedges > 1024) W.nedges = 0;  // (too many to search per pixel: deep everywhere, no foam)
    // how far from the shore the water is deep, and the foam's width (world units)
    W.reach = 1.1f;
    W.foamw = 0.14f;
    // only the pieces near what is seen: every water pixel searches them all, and one farther
    // than reach changes nothing (a cave's banks are hundreds, most of them off the picture)
    const int all_edges = W.nedges;
    if (W.nedges) {
        const std::array<float, 16>& P = f.projs[first->proj];
        float side[4][4];  // the view's sides in eye space: inside is above 0
        for (int i = 0; i < 4; i++) {
            const int row = i / 2;
            const float sg = i & 1 ? -1.0f : 1.0f;
            for (int k = 0; k < 4; k++) side[i][k] = P[k * 4 + 3] + sg * P[k * 4 + row];
            const float len = std::sqrt(side[i][0] * side[i][0] + side[i][1] * side[i][1] + side[i][2] * side[i][2]);
            for (int k = 0; k < 4; k++) side[i][k] /= std::max(len, 1e-9f);
        }
        int kept = 0;
        for (int e = 0; e < W.nedges; e++) {
            const float* q = &W.edges[e * 4];
            bool out = false;
            for (int i = 0; i < 4 && !out; i++) {
                float far_in = -1e9f;
                for (int j = 0; j < 2; j++) {
                    float d = side[i][3];
                    for (int k = 0; k < 3; k++) d += side[i][k] * (centre[k] + pu[k] * q[j * 2] + pv[k] * q[j * 2 + 1]);
                    far_in = std::max(far_in, d);
                }
                out = far_in < -W.reach;
            }
            if (out) continue;
            for (int k = 0; k < 4; k++) W.edges[kept * 4 + k] = q[k];
            kept++;
        }
        // (none near: a piece far away, so the water is deep there, as with them all)
        if (!kept) W.edges[0] = W.edges[1] = W.edges[2] = W.edges[3] = 1e4f, kept = 1;
        W.nedges = kept;
    }
    if (!g_edge_tex) {
        glGenTextures(1, &g_edge_tex);
        glBindTexture(GL_TEXTURE_2D, g_edge_tex);
        glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA32F, 1024, 1);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }
    if (W.nedges) {
        GLint pbo = 0;  // from memory, not a bound pixel unpack buffer
        glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING, &pbo);
        glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, g_edge_tex);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, W.nedges, 1, GL_RGBA, GL_FLOAT, W.edges.data());
        glBindBuffer(GL_PIXEL_UNPACK_BUFFER, static_cast<GLuint>(pbo));
    }
    // the game's water colour as its light (night, caves): 1 is the town river by day
    const Tex& wt = texture_entry(first->texparam, first->pltt, 8 << ((first->texparam >> 20) & 7), 8 << ((first->texparam >> 23) & 7));
    const Vtx& v0 = f.v[first->first];
    float luma = 0.2126f * wt.avg[0] * v0.r + 0.7152f * wt.avg[1] * v0.g + 0.0722f * wt.avg[2] * v0.b;
    W.blight = std::max(0.12f, std::min(1.25f, luma / 0.385f));
    // a see-through sheet is pale and has no shade of its own: its foam and sky take the land's, by its vertices
    if (v0.a < 0.99f) {
        double sum = 0;
        size_t n_land = 0;
        for (size_t i = 0; i < f.b.size(); i++) {
            const Batch& b = f.b[i];
            if (!b.world || b.translucent || b.count < 18 || W.kind[i] == texnames::WATER) continue;
            for (u32 k = b.first; k < b.first + b.count; k++) sum += 0.2126f * f.v[k].r + 0.7152f * f.v[k].g + 0.0722f * f.v[k].b;
            n_land += b.count;
        }
        if (n_land) luma *= static_cast<float>(sum / n_land);
    }
    W.light = std::max(0.12f, std::min(1.25f, luma / 0.385f));
    // the sun (or moon) beyond the water, a little to the left: its light on
    // the waves comes towards the viewer down the picture
    V3 ahead = sub(centre, cam);
    ahead = norm3(sub(ahead, V3{n[0] * dot3(n, ahead), n[1] * dot3(n, ahead), n[2] * dot3(n, ahead)}));
    V3 right = cross3(ahead, n);
    float ce = std::cos(sk.elev), se = std::sin(sk.elev), az = -0.35f;
    V3 sun = norm3({n[0] * se + ahead[0] * ce * std::cos(az) + right[0] * ce * std::sin(az),
                    n[1] * se + ahead[1] * ce * std::cos(az) + right[1] * ce * std::sin(az),
                    n[2] * se + ahead[2] * ce * std::cos(az) + right[2] * ce * std::sin(az)});
    for (int j = 0; j < 3; j++) W.sun[j] = sun[j], W.suncol[j] = sk.suncol[j] * night, W.sky[j] = sk.sky[j] * std::min(W.light, 1.0f);
    if (debug_log && g_frame % 300 == 1) {  // debug: the game's projection gives its clip coordinates
        const std::array<float, 16>& P = f.projs[first->proj];
        const Vtx& v = f.v[first->first];
        float cx = P[0] * v.ex + P[4] * v.ey + P[8] * v.ez + P[12], cw = P[3] * v.ex + P[7] * v.ey + P[11] * v.ez + P[15];
        rt_log("gx3d: water: clip x %.3f w %.3f, from the projection %.3f %.3f", v.x, v.w, cx, cw);
    }
    if (debug_log && g_frame % 300 == 1)
        rt_log("gx3d: water: %s, %d shore edges of %d, reach %.3f, plane %.2f %.2f %.2f %.2f, cam %.2f %.2f %.2f, light %.2f, zone %d",
               texnames::name(first->texparam, first->pltt), W.nedges, all_edges, W.reach, W.plane[0], W.plane[1], W.plane[2], W.plane[3],
               cam[0], cam[1], cam[2], W.light, zone);
    if (!water_reflect) return;
    // the world mirrored in the water, at half the size
    int rw = std::max(1, w / 2), rh = std::max(1, h / 2);
    if (rw != g_refl_w || rh != g_refl_h) {
        if (g_refl_tex) glDeleteTextures(1, &g_refl_tex), glDeleteRenderbuffers(1, &g_refl_depth);
        if (!g_refl_fbo) glGenFramebuffers(1, &g_refl_fbo);
        glGenTextures(1, &g_refl_tex);
        glBindTexture(GL_TEXTURE_2D, g_refl_tex);
        glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, rw, rh);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glGenRenderbuffers(1, &g_refl_depth);
        glBindRenderbuffer(GL_RENDERBUFFER, g_refl_depth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, rw, rh);
        glBindFramebuffer(GL_FRAMEBUFFER, g_refl_fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_refl_tex, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, g_refl_depth);
        g_refl_w = rw, g_refl_h = rh;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g_refl_fbo);
    glViewport(0, 0, rw, rh);
    glClearColor(W.sky[0], W.sky[1], W.sky[2], 0.0f);  // alpha 0: the sky (nothing mirrored)
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // The characters are sprites tilted to face the camera: mirrored in the
    // plane they would lie nearly edge on (a thin streak). A standing figure's
    // reflection is the figure upside down: each sprite is turned over its
    // lowest edge (within its own plane, still facing the camera) and hung from
    // the water's surface right below its feet (the true mirror image would
    // hang as far below the water as the feet are above it: under a high bank
    // the figures floated away from it). Given as the points the shader's
    // mirroring takes there.
    static Frame s_rf;
    s_rf = f;
    // bridge decks (their faces but the upright ones: DS bridges lean towards the
    // camera too), on the water's plane, with their corners' heights above it
    struct Deck {
        float x[3], y[3], h[3];
    };
    static std::vector<Deck> decks;
    decks.clear();
    for (size_t i = 0; i < f.b.size(); i++) {
        const Batch& b = f.b[i];
        if (!b.world || W.kind[i] != texnames::BRIDGE) continue;
        for (u32 k = b.first; k + 3 <= b.first + b.count; k += 3) {
            V3 p[3];
            for (int j = 0; j < 3; j++) p[j] = {f.v[k + j].ex, f.v[k + j].ey, f.v[k + j].ez};
            V3 m = norm3(cross3(sub(p[1], p[0]), sub(p[2], p[0])));
            if (std::fabs(dot3(m, n)) < 0.3f) continue;
            Deck d;
            for (int j = 0; j < 3; j++)
                d.x[j] = dot3(sub(p[j], centre), pu), d.y[j] = dot3(sub(p[j], centre), pv), d.h[j] = dot3(n, p[j]) + W.plane[3];
            decks.push_back(d);
        }
    }
    auto on_deck = [&](const V3& foot, float above) {
        float x = dot3(sub(foot, centre), pu), y = dot3(sub(foot, centre), pv);
        for (const Deck& d : decks) {
            // straight below the feet, inside it: its height there near the feet's
            float den = (d.y[1] - d.y[2]) * (d.x[0] - d.x[2]) + (d.x[2] - d.x[1]) * (d.y[0] - d.y[2]);
            if (std::fabs(den) < 1e-8f) continue;
            float a = ((d.y[1] - d.y[2]) * (x - d.x[2]) + (d.x[2] - d.x[1]) * (y - d.y[2])) / den;
            float b2 = ((d.y[2] - d.y[0]) * (x - d.x[2]) + (d.x[0] - d.x[2]) * (y - d.y[2])) / den;
            float c = 1 - a - b2;
            if (a < -0.02f || b2 < -0.02f || c < -0.02f) continue;
            float h = a * d.h[0] + b2 * d.h[1] + c * d.h[2];
            if (h > above - 0.6f && h < above + 0.3f) return true;
        }
        return false;
    };
    for (size_t i = 0; i < s_rf.b.size(); i++) {
        const Batch& b = s_rf.b[i];
        if (!b.world || b.count < 3 || b.count > 36 || W.kind[i] != 0 || !((b.texparam >> 26) & 7)) continue;
        Vtx* v = &s_rf.v[b.first];
        V3 a0 = {v[0].ex, v[0].ey, v[0].ez}, m = cross3(sub(V3{v[1].ex, v[1].ey, v[1].ez}, a0), sub(V3{v[2].ex, v[2].ey, v[2].ez}, a0));
        m = norm3(m);
        if (std::fabs(dot3(m, n)) > 0.9f) continue;  // lying on the ground (a shadow): left out with the ground
        s_rf.b[i].keep = true;
        V3 up = norm3(sub(n, V3{m[0] * dot3(n, m), m[1] * dot3(n, m), m[2] * dot3(n, m)}));  // the sprite's up
        float low = 1e30f;
        V3 foot = a0;
        for (u32 k = 0; k < b.count; k++) {
            V3 p = {v[k].ex, v[k].ey, v[k].ez};
            if (dot3(p, up) < low) low = dot3(p, up), foot = p;
        }
        float above = dot3(n, foot) + W.plane[3];
        V3 water = {foot[0] - above * n[0], foot[1] - above * n[1], foot[2] - above * n[2]};  // below the feet
        // on a bridge: the true mirror image, standing on the bridge's reflection
        if (on_deck(foot, above))
            water = {foot[0] - 2 * above * n[0], foot[1] - 2 * above * n[1], foot[2] - 2 * above * n[2]};
        for (u32 k = 0; k < b.count; k++) {
            V3 o = sub(V3{v[k].ex, v[k].ey, v[k].ez}, foot);
            float ou = dot3(o, up);
            for (int j = 0; j < 3; j++) o[j] -= 2 * ou * up[j];  // upside down, in its plane
            float on = dot3(o, n);
            v[k].ex = water[0] + o[0] - 2 * on * n[0];  // what the mirroring takes to that point + o
            v[k].ey = water[1] + o[1] - 2 * on * n[1];
            v[k].ez = water[2] + o[2] - 2 * on * n[2];
        }
    }
    W.frame = &s_rf;
    g_refl_pass = true;
    draw(s_rf, st, false);
    g_refl_pass = false;
    W.frame = &f;
    glUseProgram(g_prog);
    glUniform1i(u_reflpass, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    glViewport(0, 0, w, h);
}
}  // namespace

// ------------------------------------------------------------ the intro
// The castle scene (map ev17) drawn as one 16:9 picture (the modded build):
// made for a 256-wide DS screen, its stars and clouds stop short of the
// sides and the sky dome ends above the clouds. Its batches are known by
// their texture (the scene's VRAM layout is fixed).
namespace {
const u32 kSkyTex = 0x0c930000, kCloudTex = 0x1a530010, kStarTex[2] = {0x2db31280, 0x2db31380};
const float kCloudRaise = 0.12f;  // NDC: the clouds up over the sky's bottom edge
Frame g_intro;
struct StarQuad {
    u32 texparam, first, n;  // n: 6 (a quad's two triangles) or 3
    float cx, cy;            // centre (NDC)
};
std::vector<StarQuad> g_star_quads;
// The star field as first seen in full: the sides are tiled from it, so
// they stay as they are when the game's stars fall as shooting stars at
// the logo's end. Taken again when the view moves (the sky dome's first
// vertex) and dropped when the scene ends.
struct StarSnapshot {
    bool valid = false;
    float sky_x = 0, sky_y = 0;
    std::vector<Vtx> v;
    std::vector<StarQuad> q;  // first: into v
    Batch batch[2] = {};      // per star texture
    float fx0 = 0, fx1 = 0, fy0 = 0, cw = 0, ch = 0;
    int rows = 0;
} g_snap;

u32 mix(u32 x) {
    x ^= x >> 16, x *= 0x7feb352dU, x ^= x >> 15, x *= 0x846ca68bU, x ^= x >> 16;
    return x;
}

// A triangle's centre on screen (NDC); false when behind the eye
bool centre(const Vtx* t, float& cx, float& cy) {
    if (t[0].w <= 0 || t[1].w <= 0 || t[2].w <= 0) return false;
    cx = (t[0].x / t[0].w + t[1].x / t[1].w + t[2].x / t[2].w) / 3;
    cy = (t[0].y / t[0].w + t[1].y / t[1].w + t[2].y / t[2].w) / 3;
    return true;
}

const Frame& intro_extend(const Frame& f) {
    if (static const bool s_il = test_env("DQV_INTROLOG") != nullptr; s_il && g_frame % 120 == 0)
        for (const Batch& b : f.b)
            if (b.world && ((b.texparam >> 26) & 7)) {
                int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
                rt_log("IL %08x %016llx %dx%d n%u", b.texparam, static_cast<unsigned long long>(texture_entry(b.texparam, b.pltt, tw, th).hash), tw, th, b.count);
            }
    Frame& o = g_intro;
    o.v = f.v;
    o.projs = f.projs;
    o.b.clear();
    o.swap = f.swap;
    // the star field: square tiles of a star texture, fixed in the sky,
    // in two columns of square cells (as many rows as reach the screen's
    // top). The shooting stars (one texel stretched) are left out.
    std::vector<StarQuad>& q = g_star_quads;
    q.clear();
    float fx0 = 9, fx1 = -9, fy0 = 9;
    for (const Batch& b : f.b) {
        if (!b.world || (b.texparam != kStarTex[0] && b.texparam != kStarTex[1])) continue;
        for (u32 i = b.first; i + 3 <= b.first + b.count;) {
            const Vtx* t = &f.v[i];
            // a quad: two triangles, the second from the first's first vertex
            u32 n = i + 6 <= b.first + b.count && t[3].x == t[0].x && t[3].y == t[0].y && t[3].w == t[0].w ? 6 : 3;
            bool comet = t[0].s == t[1].s && t[0].s == t[2].s && t[0].t == t[1].t && t[0].t == t[2].t;
            float cx, cy;
            if (!comet && centre(t, cx, cy)) {
                if (n == 6) {
                    float cx2, cy2;
                    if (centre(t + 3, cx2, cy2)) cx = (cx + cx2) / 2, cy = (cy + cy2) / 2;
                }
                q.push_back({b.texparam, i, n, cx, cy});
                fx0 = std::min(fx0, cx), fx1 = std::max(fx1, cx), fy0 = std::min(fy0, cy);
            }
            i += n;
        }
    }
    StarSnapshot& sn = g_snap;
    float sky_x = 0, sky_y = 0;
    for (const Batch& b : f.b)
        if (b.world && b.texparam == kSkyTex && f.v[b.first].w > 0) {
            sky_x = f.v[b.first].x / f.v[b.first].w, sky_y = f.v[b.first].y / f.v[b.first].w;
            break;
        }
    bool moved = std::fabs(sky_x - sn.sky_x) > 0.002f || std::fabs(sky_y - sn.sky_y) > 0.002f;
    if ((!sn.valid || moved) && q.size() >= 20) {
        sn.valid = true, sn.sky_x = sky_x, sn.sky_y = sky_y, moved = false;
        sn.v.clear(), sn.q.clear();
        for (StarQuad s : q) {
            u32 from = s.first;
            s.first = static_cast<u32>(sn.v.size());
            sn.v.insert(sn.v.end(), f.v.begin() + from, f.v.begin() + from + s.n);
            sn.q.push_back(s);
        }
        for (const Batch& b : f.b)
            for (int t = 0; t < 2; t++)
                if (b.world && b.texparam == kStarTex[t]) sn.batch[t] = b;
        sn.fx0 = fx0, sn.fx1 = fx1, sn.fy0 = fy0;
        sn.cw = (fx1 - fx0) / 2, sn.ch = sn.cw * 16 / 9;  // square on a 16:9 screen
        sn.rows = sn.cw <= 0 ? 0 : std::min(4, static_cast<int>((1.1f - fy0) / sn.ch) + 1);
    }
    for (const Batch& b : f.b) {
        o.b.push_back(b);
        if (!b.world) continue;
        if (b.texparam == kSkyTex) {
            // the dome's lowest row down past the screen's bottom edge
            float lo = 9;
            for (u32 i = b.first; i < b.first + b.count; i++)
                if (f.v[i].w > 0) lo = std::min(lo, f.v[i].y / f.v[i].w);
            for (u32 i = b.first; i < b.first + b.count; i++) {
                Vtx& v = o.v[i];
                if (v.w > 0 && v.y / v.w < lo + 0.02f) v.y = -1.3f * v.w;
            }
        } else if (b.texparam == kCloudTex) {
            // up, and repeated to both sides (a strip is whole repeats of
            // its texture, so its copies join it seamlessly)
            float x0 = 9, x1 = -9;
            for (u32 i = b.first; i < b.first + b.count; i++) {
                Vtx& v = o.v[i];
                if (v.w <= 0) continue;
                x0 = std::min(x0, v.x / v.w), x1 = std::max(x1, v.x / v.w);
                v.y += kCloudRaise * v.w;
            }
            float width = x1 - x0;
            if (width < 0.1f) continue;
            for (int k = -4; k <= 4; k++) {
                if (k == 0 || x1 + k * width < -1.05f || x0 + k * width > 1.05f) continue;
                Batch c = b;
                c.first = static_cast<u32>(o.v.size());
                for (u32 i = b.first; i < b.first + b.count; i++) {
                    Vtx v = o.v[i];
                    v.x += k * width * v.w;
                    o.v.push_back(v);
                }
                o.b.push_back(c);
            }
        }
    }
    // cells to both sides of the field, each a copy of one of the
    // snapshot's cells (whole tiles, picked and mirrored at random, the same
    // every frame)
    for (int t = 0; t < 2 && sn.valid && sn.rows > 0 && !moved; t++) {
        Batch c = sn.batch[t];
        c.first = static_cast<u32>(o.v.size());
        c.count = 0;
        for (int side = -1; side <= 1; side += 2) {
            for (int j = 1; j < 12; j++) {
                float tx0 = side < 0 ? sn.fx0 - j * sn.cw : sn.fx1 + (j - 1) * sn.cw;
                if (tx0 > 1.2f || tx0 + sn.cw < -1.2f) break;
                for (int r = 0; r < sn.rows; r++) {
                    u32 h = mix(static_cast<u32>((r * 64 + j) * 2 + (side > 0)));
                    int col = static_cast<int>(h & 1), row = static_cast<int>((h >> 4) % sn.rows);
                    bool flip_x = (h >> 12) & 1, flip_y = (h >> 13) & 1;
                    float cx0 = sn.fx0 + col * sn.cw, cy0 = sn.fy0 + row * sn.ch, ty0 = sn.fy0 + r * sn.ch;
                    for (const StarQuad& s : sn.q) {
                        if (s.texparam != kStarTex[t]) continue;
                        int scol = std::min(1, static_cast<int>((s.cx - sn.fx0) / sn.cw));
                        int srow = static_cast<int>((s.cy - sn.fy0) / sn.ch);
                        if (scol != col || srow != row) continue;
                        for (u32 k = 0; k < s.n; k++) {
                            Vtx v = sn.v[s.first + k];
                            float x = v.x / v.w - cx0, y = v.y / v.w - cy0;
                            if (flip_x) x = sn.cw - x;
                            if (flip_y) y = sn.ch - y;
                            v.x = (tx0 + x) * v.w, v.y = (ty0 + y) * v.w;
                            o.v.push_back(v);
                        }
                        c.count += s.n;
                    }
                }
            }
        }
        if (c.count) o.b.push_back(c);
    }
    return o;
}
}  // namespace

void icons(std::vector<Icon>& out, const std::vector<std::array<int, 4>>* near) {
    out.clear();
    // the last frame, and the lower screen's when the 3D engine takes turns between the
    // screens (the item menu's party figures on alternate frames)
    const Frame* frames[2] = {&g_done, g_screen[1].seq != g_done.seq && g_done.seq - g_screen[1].seq <= 4 ? &g_screen[1] : nullptr};
    for (const Frame* fp : frames) {
    if (!fp) continue;
    const Frame& f = *fp;
    // the world map with its places and the party on it (all flat quads as well, on both
    // screens' frames under an open menu): the map's 256x512 tile sheets tell it. The menus'
    // own icons there are sprites (issue 6: the town and the party stood over the menus)
    if (world_map && std::any_of(f.b.begin(), f.b.end(), [](const Batch& b) {
            return ((b.texparam >> 26) & 7) && (64 << ((b.texparam >> 20) & 7) << ((b.texparam >> 23) & 7)) >= 256 * 256;
        }))
        continue;
    bool loaded = false;
    u32 decoded_tp = 0, decoded_pltt = 0;
    for (const Batch& b : f.b) {
        u32 fmt = (b.texparam >> 26) & 7;
        if (b.world || !fmt) continue;
        int tw = 8 << ((b.texparam >> 20) & 7), th = 8 << ((b.texparam >> 23) & 7);
        // the title's rings: pieces of its 512x256 sheet that pass behind the save
        // list's window. No icon comes from a sheet that large.
        if (tw * th > 256 * 256) continue;
        // quads: (q0 q1 q2) (q0 q2 q3)
        for (u32 i = b.first; i + 6 <= b.first + b.count; i += 6) {
            const Vtx* t = &f.v[i];
            if (t[3].x != t[0].x || t[3].y != t[0].y || t[4].x != t[2].x || t[4].y != t[2].y) continue;
            const Vtx* q[4] = {&t[0], &t[1], &t[2], &t[5]};
            float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
            int tl = 0, br = 0;
            float sx[4], sy[4];
            for (int k = 0; k < 4; k++) {
                if (q[k]->w <= 0) goto next;
                sx[k] = (q[k]->x / q[k]->w + 1) * 128, sy[k] = (1 - q[k]->y / q[k]->w) * 96;
                x0 = std::min(x0, sx[k]), x1 = std::max(x1, sx[k]), y0 = std::min(y0, sy[k]), y1 = std::max(y1, sy[k]);
                if (sx[k] + sy[k] < sx[tl] + sy[tl]) tl = k;
                if (sx[k] + sy[k] > sx[br] + sy[br]) br = k;
            }
            {
                int ix = static_cast<int>(std::lround(x0)), iy = static_cast<int>(std::lround(y0));
                int w = static_cast<int>(std::lround(x1)) - ix, h = static_cast<int>(std::lround(y1)) - iy;
                if (w < 4 || h < 4 || w > 64 || h > 64 || ix >= 256 || iy >= 192 || ix + w <= 0 || iy + h <= 0) continue;
                if (near) {
                    bool by = false;
                    for (const auto& r : *near)
                        by |= ix < r[0] + r[2] && ix + w > r[0] && iy < r[1] + r[3] && iy + h > r[1];
                    if (!by) continue;
                }
                loaded = true;  // (VRAM as of the frame's swap)
                if (b.texparam != decoded_tp || b.pltt != decoded_pltt || g_rgba.empty()) {
                    decode(b.texparam, b.pltt, tw, th);
                    decoded_tp = b.texparam, decoded_pltt = b.pltt;
                }
                Icon ic{ix, iy, w, h, std::vector<u32>(static_cast<size_t>(w) * h, 0)};
                float s0 = q[tl]->s, t0 = q[tl]->t, s1 = q[br]->s, t1 = q[br]->t, alpha = q[0]->a;
                bool any = false;
                for (int py = 0; py < h; py++)
                    for (int px = 0; px < w; px++) {
                        int s = static_cast<int>(std::floor(s0 + (px + 0.5f) / w * (s1 - s0)));
                        int tt = static_cast<int>(std::floor(t0 + (py + 0.5f) / h * (t1 - t0)));
                        if (s < 0 || s >= tw || tt < 0 || tt >= th) continue;
                        u32 c = g_rgba[static_cast<size_t>(tt) * tw + s];  // RGBA8, R first
                        u32 a = static_cast<u32>((c >> 24) * alpha);
                        if (a < 8) continue;
                        auto mod = [](u32 v, float m) { return static_cast<u32>(v * m); };
                        u32 r = mod(c & 255, q[0]->r), g2 = mod((c >> 8) & 255, q[0]->g), bl = mod((c >> 16) & 255, q[0]->b);
                        ic.argb[static_cast<size_t>(py) * w + px] = a << 24 | r << 16 | g2 << 8 | bl;
                        any = true;
                    }
                if (any) out.push_back(std::move(ic));
            }
        next:;
        }
    }
    }
}

// The battle intro's pieces of the picture (768 quads in 3D, the world's camera:
// the capture holds the whole widened view): each with its own matrix,
// so neighbours' corners land a little apart; seams at the DS's size are
// gone, at the display's they show. Each piece grows by under a pixel.
Frame g_effect_frame;
const Frame& effect_extend(const Frame& f, int w, int h) {
    g_effect_frame = f;
    float ex = 1.5f / w, ey = 1.5f / h;  // 3/4 of a pixel, in NDC
    for (const Batch& b : g_effect_frame.b) {
        bool piece = ((b.texparam >> 26) & 7) == 7 && ((b.texparam >> 20) & 7) == 5 &&
                     ((b.texparam >> 23) & 7) == 5;
        if (!piece || b.count % 6) continue;
        for (u32 q = b.first; q < b.first + b.count; q += 6) {
            Vtx* v = &g_effect_frame.v[q];
            float cx = 0, cy = 0;
            bool ok = true;
            for (int i = 0; i < 6; i++) {
                if (v[i].w <= 0) ok = false;
                cx += v[i].x / v[i].w / 6, cy += v[i].y / v[i].w / 6;
            }
            if (!ok) continue;
            for (int i = 0; i < 6; i++) {
                float x = v[i].x / v[i].w, y = v[i].y / v[i].w;
                x += x > cx ? ex : -ex, y += y > cy ? ey : -ey;
                v[i].x = x * v[i].w, v[i].y = y * v[i].w;
            }
        }
    }
    return g_effect_frame;
}

namespace {
// forget textures not used for 10 s
void forget_textures() {
    if (g_frame % 600 == 0) {
        for (auto it = g_cache.begin(); it != g_cache.end();) {
            if (g_frame - it->second.seen > 600) {
                glDeleteTextures(1, &it->second.id);
                if (it->second.hd) glDeleteTextures(1, &it->second.hd);
                it = g_cache.erase(it);
            } else {
                ++it;
            }
        }
    }
}

// resolve the samples into the texture (render_two, render_split)
void resolve(int w, int h) {
    glBindFramebuffer(GL_READ_FRAMEBUFFER, g_ms_fbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_fbo);
    glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    const GLenum discard[] = {GL_COLOR_ATTACHMENT0, GL_DEPTH_STENCIL_ATTACHMENT};
    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    glInvalidateFramebuffer(GL_FRAMEBUFFER, 2, discard);  // tile memory: not written back
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
}  // namespace

unsigned render(int w, int h) {
    if (!g_prog) setup();
    // No new frame since the last picture (the game loading a battle or a map):
    // keep that picture. Drawn again, the old frame would take the textures
    // now in VRAM (the next scene's): a flash of wrong textures.
    static unsigned s_swaps = ~0u;
    static int s_w, s_h;
    if (g_swaps == s_swaps && w == s_w && h == s_h && g_color && !intro_scene) return g_color;
    // a screen effect's frames without 3D (the field gone, the effect not
    // started): the DS keeps showing its last capture; keep the last picture
    if (effect && g_done.v.empty() && g_color && !intro_scene) return g_color;
    s_swaps = g_swaps, s_w = w, s_h = h;
    g_frame++;
    target(w, h);
    hw::Gx3dState st = g_swap_st;
    g_last_st = st;

    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    glViewport(0, 0, w, h);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    u32 cc = st.clear1;
    glClearColor((cc & 31) / 31.0f, ((cc >> 5) & 31) / 31.0f, ((cc >> 10) & 31) / 31.0f, ((cc >> 16) & 31) / 31.0f);
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (!intro_scene) g_snap.valid = false;
    // the upper screen's frame while it covers the screen (the town map: the
    // lower one's frames show the field under it)
    // (a screen's last frame only while recent: a scene drawing one screen only, such
    // as the world map's story scenes, left the intro's castle there, its textures gone)
    auto fresh = [](const Frame& f) { return g_done.seq - f.seq <= 4; };
    bool cover = fresh(g_screen[0]) && g_screen[0].cover && !(fresh(g_screen[1]) && g_screen[1].cover) && !world_map;
    // the world map's large map (Y): the upper screen's frames while it is open
    bool large = world_map && world_large_map && fresh(g_screen[0]);
    const Frame& last = book ? (fresh(g_screen[1]) ? g_screen[1] : g_done) : large ? g_screen[0] : world_map ? (fresh(g_screen[1]) ? g_screen[1] : g_done) : cover ? g_screen[0] : g_done;
    static bool s_stale;  // (logged when it changes)
    if (world_map && !fresh(g_screen[1]) != s_stale)
        s_stale = !s_stale, rt_log("gx3d: world map, lower screen frames %s", s_stale ? "stale: the last frame shown" : "fresh");
    SteadyBack steady(g_done);  // (before the copies the effects and the drawing take)
    const Frame& f = intro_scene ? intro_extend(g_done) : effect ? effect_extend(last, w, h) : last;
    // its flat pictures at the DS's 4:3, in the middle (the world around them)
    // (the world map: flat too, its ground drawn past the DS screen's sides)
    g_flat = (cover || world_map) && !intro_scene && !book ? (4.0f / 3.0f) / (static_cast<float>(w) / h) : 1.0f;
    g_dim = cover && g_flat < 1.0f ? 1.0f - 0.7f * std::min(std::max(f.cover_alpha, 0.0f), 1.0f) : 1.0f;
    // the world map zoomed out (the right stick): smaller about the middle,
    // the hero (wide.cpp draws its ground and symbols out to the edges)
    wide::view_aspect = static_cast<float>(w) / h;
    g_flaty = world_map && !large && !intro_scene ? 1.0f / wide::world_zoom() : 1.0f;
    g_flat *= g_flaty;
    if (debug_log && g_frame % 15 == 1) {  // debug
        size_t opaque = 0;
        for (const Batch& b : f.b) opaque += b.translucent ? 0 : 1;
        rt_log("gx3d: %zu vertices, %zu batches (%zu opaque), dispcnt %x clear %x swap %x", f.v.size(), f.b.size(),
               opaque, st.dispcnt, st.clear1, f.swap);
        for (size_t i = 0; i < f.v.size() && i < 6; i++)
            rt_log("gx3d: v%zu clip %.3f %.3f %.3f %.3f col %.2f %.2f %.2f %.2f st %.1f %.1f", i, f.v[i].x, f.v[i].y,
                   f.v[i].z, f.v[i].w, f.v[i].r, f.v[i].g, f.v[i].b, f.v[i].a, f.v[i].s, f.v[i].t);
        if (debug_log) {  // each batch: where it lands on screen (NDC, y up) and its texture
            for (const Batch& b : f.b) {
                float x0 = 9, y0 = 9, x1 = -9, y1 = -9, s0 = 1e9f, t0 = 1e9f, s1 = -1e9f, t1 = -1e9f;
                for (u32 i = b.first; i < b.first + b.count; i++) {
                    const Vtx& v = f.v[i];
                    if (v.w <= 0) continue;
                    float x = v.x / v.w, y = v.y / v.w;
                    x0 = std::min(x0, x), x1 = std::max(x1, x), y0 = std::min(y0, y), y1 = std::max(y1, y);
                    s0 = std::min(s0, v.s), s1 = std::max(s1, v.s), t0 = std::min(t0, v.t), t1 = std::max(t1, v.t);
                }
                u32 addr = (b.texparam & 0xFFFF) << 3, tsum = 0, psum = 0, pa = b.pltt << 4;
                for (u32 k = 0; k < 4096 && addr + k < g_tex.size(); k++) tsum += g_tex[addr + k];
                for (u32 k = 0; k < 512 && pa + k < g_pal.size(); k++) psum += g_pal[pa + k];
                const Vtx& c = f.v[b.first];
                rt_log("gx3d: batch %s%s n %u tex %08x pltt %x attr %08x ndc x %.2f..%.2f y %.2f..%.2f st %.0f..%.0f %.0f..%.0f"
                       " col %.2f %.2f %.2f %.2f texsum %u palsum %u",
                       b.world ? "W" : "2", b.translucent ? "t" : "o", b.count / 3, b.texparam, b.pltt, b.attr, x0, x1,
                       y0, y1, s0, s1, t0, t1, c.r, c.g, c.b, c.a, tsum, psum);
            }
        }
    }
    if (!ids_dump.empty() && !f.b.empty()) write_ids(f, st, w, h);  // debug
    g_time = static_cast<float>(std::fmod(std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(), 3600.0));
    auto t0 = std::chrono::steady_clock::now();
    prepare_water(f, st, w, h);
    static double s_prep;  // debug: the water's CPU work, averaged
    s_prep = s_prep * 0.95 + std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() * 0.05;
    if (debug_log && g_frame % 300 == 2 && g_water.any) rt_log("gx3d: water: prepare %.2f ms, grid %dx%d", s_prep, g_grid.w, g_grid.h);
    // the lighting: the scene from the sun first, then the frame lit by it
    if (prepare_light(f, st)) {
        shadow_pass(f, st);
        glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
        glViewport(0, 0, w, h);
    }
    if (book) {  // (its page, monsters and their effects: nothing past the DS screen's sides)
        int bw = std::min(w, h * 4 / 3);
        glViewport((w - bw) / 2, 0, bw, h);
        glScissor((w - bw) / 2, 0, bw, h);
        glEnable(GL_SCISSOR_TEST);
    }
    g_lit_pass = true;
    draw(f, st, false);
    g_lit_pass = false;
    if (book) glDisable(GL_SCISSOR_TEST), glViewport(0, 0, w, h);
    if (g_light.on) {
        blob_pass(f), shaft_pass(f), halo_pass(f, h);
        if (!g_light.night || g_light.interior) dust_pass(w, h);
    }
    forget_textures();
    // resolve the samples into the texture
    glBindFramebuffer(GL_READ_FRAMEBUFFER, g_ms_fbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_fbo);
    glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    const GLenum discard[] = {GL_COLOR_ATTACHMENT0, GL_DEPTH_STENCIL_ATTACHMENT};
    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    glInvalidateFramebuffer(GL_FRAMEBUFFER, 2, discard);  // tile memory: not written back
    // outside effects: a copy of the frame, for the next effect's capture
    if (!effect && f.b.size() > 1) {
        if (g_last_w != w || g_last_h != h) {
            if (g_last_tex) glDeleteTextures(1, &g_last_tex);
            if (!g_last_fbo) glGenFramebuffers(1, &g_last_fbo);
            glGenTextures(1, &g_last_tex);
            glBindTexture(GL_TEXTURE_2D, g_last_tex);
            glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, w, h);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glBindFramebuffer(GL_FRAMEBUFFER, g_last_fbo);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_last_tex, 0);
            g_last_w = w, g_last_h = h;
        }
        glBindFramebuffer(GL_READ_FRAMEBUFFER, g_fbo);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_last_fbo);
        glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        g_last_ok = true;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return g_color;
}

// The DS's own 3D picture (w x h, 256x192 at scale 1) into fbo: the DS's 3D
// layer for the 2D engines (the DS's views, menus) and the display capture.
// The latest frame, as the DS shows it: no HD stand-ins (flat pictures, the
// effect's HD capture), DS line 0 in row 0, RGBA.
void render_ds(unsigned fbo, int w, int h) {
    if (!g_prog) setup();
    hw::Gx3dState st = g_swap_st;
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    const GLenum colour0[] = {GL_COLOR_ATTACHMENT0};
    glDrawBuffers(1, colour0);
    glViewport(0, 0, w, h);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_BLEND);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    u32 cc = st.clear1;
    glClearColor((cc & 31) / 31.0f, ((cc >> 5) & 31) / 31.0f, ((cc >> 10) & 31) / 31.0f, ((cc >> 16) & 31) / 31.0f);
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    float flat = g_flat, flaty = g_flaty, dim = g_dim;
    g_flat = 1.0f, g_flaty = 1.0f, g_dim = 1.0f, g_ds_pass = true;
    draw(g_done, st, false);
    g_flat = flat, g_flaty = flaty, g_dim = dim, g_ds_pass = false;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

unsigned render_two(int w, int h) {
    // (no new frame since the last picture: keep it, as render())
    static unsigned s_swaps = ~0u;
    static int s_w, s_h;
    if (g_swaps == s_swaps && w == s_w && h == s_h && g_color) return g_color;
    s_swaps = g_swaps, s_w = w, s_h = h;
    g_flat = 1.0f, g_flaty = 1.0f, g_dim = 1.0f;  // (each picture has the DS screen's shape)
    if (!g_prog) setup();
    g_frame++;
    target(w, h);
    hw::Gx3dState st = g_swap_st;
    g_last_st = st;
    g_snap.valid = false;

    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    glViewport(0, 0, w, h);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    glClearColor(0, 0, 0, 1);
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    int pw = w / 2, ph = pw * 3 / 4, y = h - h / 20 - ph;  // (GL's y goes up)
    u32 cc = st.clear1;
    glEnable(GL_SCISSOR_TEST);
    for (int k = 0; k < 2; k++) {
        const Frame& f = g_screen[k];
        // (a screen not drawn lately: its frame may be another scene's, its textures gone)
        if (g_done.seq - f.seq > 4) continue;
        glViewport(k * pw, y, pw, ph);
        glScissor(k * pw, y, pw, ph);
        glClearColor((cc & 31) / 31.0f, ((cc >> 5) & 31) / 31.0f, ((cc >> 10) & 31) / 31.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        draw(f, st, false);
        glEnable(GL_SCISSOR_TEST);
    }
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, w, h);
    forget_textures();
    resolve(w, h);
    return g_color;
}

unsigned render_split(int w, int h) {
    // each half is a DS screen drawn 32:9 wide: its flat pictures (the logos, the
    // credits' texts) keep the DS's 4:3 in the middle, as render()'s do
    g_flat = (4.0f / 3.0f) / (static_cast<float>(w) / std::max(1, h / 2)), g_flaty = 1.0f, g_dim = 1.0f;
    if (!g_prog) setup();
    g_frame++;
    target(w, h);
    hw::Gx3dState st = g_swap_st;
    g_last_st = st;

    glBindFramebuffer(GL_FRAMEBUFFER, g_ms_fbo);
    glViewport(0, 0, w, h);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    u32 cc = st.clear1;
    glClearColor((cc & 31) / 31.0f, ((cc >> 5) & 31) / 31.0f, ((cc >> 10) & 31) / 31.0f, ((cc >> 16) & 31) / 31.0f);
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glViewport(0, h / 2, w, h - h / 2);
    draw(g_screen[0], st, false);
    glViewport(0, 0, w, h / 2);
    draw(g_screen[1], st, false);
    glViewport(0, 0, w, h);
    forget_textures();
    resolve(w, h);
    return g_color;
}

namespace {
const int kAtlas = 2048;
GLuint g_atlas_fbo, g_atlas_tex, g_atlas_depth;
float g_atlas_c[2], g_atlas_l;   // world centre (x, z) and side
float g_seen[4];                 // explored bounds: min x, min z, max x, max z
bool g_atlas_valid;

void atlas_storage(GLuint& tex, GLuint& fbo) {
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, kAtlas, kAtlas);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    if (!fbo) glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, g_atlas_depth);
}

void atlas_create() {
    if (g_atlas_depth) return;
    glGenRenderbuffers(1, &g_atlas_depth);
    glBindRenderbuffer(GL_RENDERBUFFER, g_atlas_depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, kAtlas, kAtlas);
    atlas_storage(g_atlas_tex, g_atlas_fbo);
}

// The explored part in atlas pixels (GL rows: north is up), with a margin
void atlas_rect(int* r) {
    float m = std::max(g_seen[2] - g_seen[0], g_seen[3] - g_seen[1]) * 0.05f;
    auto px = [&](float v) { return std::max(0, std::min(kAtlas, static_cast<int>(v * kAtlas))); };
    r[0] = px((g_seen[0] - m - g_atlas_c[0]) / g_atlas_l + 0.5f);
    r[2] = px((g_seen[2] + m - g_atlas_c[0]) / g_atlas_l + 0.5f + 1.0f / kAtlas);
    r[1] = px(0.5f - (g_seen[3] + m - g_atlas_c[1]) / g_atlas_l);
    r[3] = px(0.5f - (g_seen[1] - m - g_atlas_c[1]) / g_atlas_l + 1.0f / kAtlas);
}

struct AtlasFile {
    char magic[4];       // "DQMP"
    u32 version;         // 2 (1: written empty, a pixel pack buffer was bound)
    float c[2], l, seen[4];
    s32 x, y, w, h;      // the pixels' place in the atlas
    u32 packed;          // zlib bytes that follow
};
}  // namespace

bool atlas_save(const char* path) {
    if (!g_atlas_valid || g_seen[0] > g_seen[2]) return false;
    int r[4];
    atlas_rect(r);
    AtlasFile h = {{'D', 'Q', 'M', 'P'}, 2, {g_atlas_c[0], g_atlas_c[1]}, g_atlas_l,
                   {g_seen[0], g_seen[1], g_seen[2], g_seen[3]}, r[0], r[1], r[2] - r[0], r[3] - r[1], 0};
    if (h.w <= 0 || h.h <= 0) return false;
    std::vector<unsigned char> px(static_cast<size_t>(h.w) * h.h * 4);
    // into memory, not the pixel pack buffer the DS renderer keeps bound
    GLint pbo = 0;
    glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pbo);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, g_atlas_fbo);
    glReadPixels(h.x, h.y, h.w, h.h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, static_cast<GLuint>(pbo));
    size_t filled = 0;
    for (size_t i = 3; i < px.size(); i += 4) filled += px[i] != 0;
    if (!filled) {
        rt_log("map: %s not saved, nothing drawn", path);
        return false;
    }
    uLongf n = compressBound(px.size());
    std::vector<unsigned char> z(n);
    if (compress2(z.data(), &n, px.data(), px.size(), 6) != Z_OK) return false;
    h.packed = static_cast<u32>(n);
    std::string tmp = std::string(path) + ".tmp";
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(&h, sizeof(h), 1, f) == 1 && fwrite(z.data(), 1, n, f) == n;
    ok = fclose(f) == 0 && ok;
    if (ok) ok = rename(tmp.c_str(), path) == 0;
    if (ok) chmod(path, 0660);
    rt_log("map: saved %s (%dx%d, %zu drawn, %lu bytes): %s", path, h.w, h.h, filled, static_cast<unsigned long>(n),
           ok ? "ok" : "failed");
    return ok;
}

bool atlas_file_ok(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    AtlasFile h;
    bool ok = fread(&h, sizeof(h), 1, f) == 1 && !memcmp(h.magic, "DQMP", 4) && h.version == 2;
    fclose(f);
    return ok;
}

bool atlas_covers(const float* hero) {
    if (!g_atlas_valid || g_seen[0] > g_seen[2]) return false;
    float m = std::max(g_seen[2] - g_seen[0], g_seen[3] - g_seen[1]) * 0.25f + 2.0f;
    return hero[0] >= g_seen[0] - m && hero[0] <= g_seen[2] + m && hero[2] >= g_seen[1] - m &&
           hero[2] <= g_seen[3] + m;
}

bool atlas_load(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    AtlasFile h;
    bool ok = fread(&h, sizeof(h), 1, f) == 1 && !memcmp(h.magic, "DQMP", 4) && h.version == 2 && h.w > 0 &&
              h.h > 0 && h.x >= 0 && h.y >= 0 && h.x + h.w <= kAtlas && h.y + h.h <= kAtlas && h.packed < (64u << 20);
    std::vector<unsigned char> z(ok ? h.packed : 0), px(ok ? static_cast<size_t>(h.w) * h.h * 4 : 0);
    if (ok) ok = fread(z.data(), 1, h.packed, f) == h.packed;
    fclose(f);
    uLongf n = px.size();
    if (ok) ok = uncompress(px.data(), &n, z.data(), z.size()) == Z_OK && n == px.size();
    if (!ok) {
        rt_log("map: %s unreadable", path);
        return false;
    }
    atlas_create();
    glBindFramebuffer(GL_FRAMEBUFFER, g_atlas_fbo);
    const GLfloat clear[4] = {0, 0, 0, 0};
    glClearBufferfv(GL_COLOR, 0, clear);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    GLint pbo = 0;  // from memory, not a bound pixel unpack buffer
    glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING, &pbo);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, g_atlas_tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexSubImage2D(GL_TEXTURE_2D, 0, h.x, h.y, h.w, h.h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, static_cast<GLuint>(pbo));
    g_atlas_c[0] = h.c[0], g_atlas_c[1] = h.c[1], g_atlas_l = h.l;
    for (int i = 0; i < 4; i++) g_seen[i] = h.seen[i];
    g_atlas_valid = true;
    rt_log("map: loaded %s", path);
    return true;
}

bool render_atlas(const float* e2w, const float* hero, bool reset, bool freeze, MapView& out) {
    if (!g_prog || g_done.v.empty()) return false;
    // paint only a new frame of the field while it is shown: the last frame kept
    // through a fade can be the battle's, and its camera is not the field's
    static unsigned s_painted = ~0u;
    bool paint = !freeze && g_swaps != s_painted;
    if (!paint) {
        if (!g_atlas_valid || reset) return false;
        goto show;
    }
    s_painted = g_swaps;
    {
    atlas_create();
    // this frame's world (the big batches) in world x, z
    float lo[2] = {1e30f, 1e30f}, hi[2] = {-1e30f, -1e30f};
    for (const Batch& b : g_done.b) {
        if (!b.world || b.count <= 12) continue;
        for (u32 i = b.first; i < b.first + b.count; i++) {
            const Vtx& v = g_done.v[i];
            float wx = e2w[0] * v.ex + e2w[4] * v.ey + e2w[8] * v.ez + e2w[12];
            float wz = e2w[2] * v.ex + e2w[6] * v.ey + e2w[10] * v.ez + e2w[14];
            lo[0] = std::min(lo[0], wx), lo[1] = std::min(lo[1], wz);
            hi[0] = std::max(hi[0], wx), hi[1] = std::max(hi[1], wz);
        }
    }
    if (lo[0] > hi[0]) return false;
    float ext = std::max(hi[0] - lo[0], hi[1] - lo[1]);
    if (reset || !g_atlas_valid || std::fabs(hero[0] - g_atlas_c[0]) > g_atlas_l ||
        std::fabs(hero[2] - g_atlas_c[1]) > g_atlas_l) {
        g_atlas_c[0] = hero[0], g_atlas_c[1] = hero[2];
        g_atlas_l = std::max(ext * 4.0f, 1.0f);
        g_seen[0] = g_seen[1] = 1e30f, g_seen[2] = g_seen[3] = -1e30f;
        glBindFramebuffer(GL_FRAMEBUFFER, g_atlas_fbo);
        const GLfloat clear[4] = {0, 0, 0, 0};
        glClearBufferfv(GL_COLOR, 0, clear);
        g_atlas_valid = true;
        rt_log("map: new area at %.1f %.1f, side %.1f", hero[0], hero[2], g_atlas_l);
    }
    // the area outgrows the picture: twice the side, the old picture in the middle
    while (g_atlas_l < 65536.0f && (lo[0] < g_atlas_c[0] - g_atlas_l / 2 || hi[0] > g_atlas_c[0] + g_atlas_l / 2 ||
                                    lo[1] < g_atlas_c[1] - g_atlas_l / 2 || hi[1] > g_atlas_c[1] + g_atlas_l / 2)) {
        GLuint tex = 0, fbo = 0;
        atlas_storage(tex, fbo);
        const GLfloat clear[4] = {0, 0, 0, 0};
        glClearBufferfv(GL_COLOR, 0, clear);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, g_atlas_fbo);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo);
        glBlitFramebuffer(0, 0, kAtlas, kAtlas, kAtlas / 4, kAtlas / 4, kAtlas * 3 / 4, kAtlas * 3 / 4,
                          GL_COLOR_BUFFER_BIT, GL_LINEAR);
        glDeleteTextures(1, &g_atlas_tex);
        glDeleteFramebuffers(1, &g_atlas_fbo);
        g_atlas_tex = tex, g_atlas_fbo = fbo;
        g_atlas_l *= 2;
        rt_log("map: side %.1f", g_atlas_l);
    }
    g_seen[0] = std::min(g_seen[0], lo[0]), g_seen[1] = std::min(g_seen[1], lo[1]);
    g_seen[2] = std::max(g_seen[2], hi[0]), g_seen[3] = std::max(g_seen[3], hi[1]);
    // world -> the picture: x right, north (-z) up, higher nearer
    float s = 2.0f / g_atlas_l, ys = 1.0f / 4096.0f;
    float o[16] = {s, 0, 0, 0, 0, 0, -ys, 0, 0, -s, 0, 0, -g_atlas_c[0] * s, g_atlas_c[1] * s, 0, 1};
    float m[16];
    for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++) {
            float acc = 0;
            for (int k = 0; k < 4; k++) acc += o[k * 4 + r] * e2w[c * 4 + k];
            m[c * 4 + r] = acc;
        }
    glBindFramebuffer(GL_FRAMEBUFFER, g_atlas_fbo);
    glViewport(0, 0, kAtlas, kAtlas);
    glDisable(GL_SCISSOR_TEST);
    glClearDepthf(1.0f);
    glClear(GL_DEPTH_BUFFER_BIT);
    glUseProgram(g_prog);
    glUniformMatrix4fv(u_mapm, 1, GL_FALSE, m);
    g_skip_small = true;
    draw(g_done, g_last_st, true);
    g_skip_small = false;
    glUseProgram(g_prog);
    glUniform1i(u_overhead, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
show:
    // the explored part with a margin, in its own shape; the hero in it
    float cx = (g_seen[0] + g_seen[2]) / 2, cz = (g_seen[1] + g_seen[3]) / 2;
    float m0 = std::max(g_seen[2] - g_seen[0], g_seen[3] - g_seen[1]) * 0.04f;
    float sx = g_seen[2] - g_seen[0] + 2 * m0, sz = g_seen[3] - g_seen[1] + 2 * m0;
    auto tu = [&](float wx) { return (wx - g_atlas_c[0]) / g_atlas_l + 0.5f; };
    auto tv = [&](float wz) { return 0.5f - (wz - g_atlas_c[1]) / g_atlas_l; };  // north: larger v
    out.tex = g_atlas_tex;
    out.rect[0] = tu(cx - sx / 2), out.rect[1] = tv(cz - sz / 2);
    out.rect[2] = tu(cx + sx / 2), out.rect[3] = tv(cz + sz / 2);
    out.hero[0] = (hero[0] - (cx - sx / 2)) / sx;
    out.hero[1] = (hero[2] - (cz - sz / 2)) / sz;
    out.aspect = sx / sz;
    return true;
}

// The world map's parchment map (the upper screen's frames, FieldImageMap):
// the last one drawn into a w x h picture (4:3, its own framebuffer), or 0
// when the upper screen has drawn nothing lately
GLuint g_upper_fbo, g_upper_color, g_upper_depth;
int g_upper_w, g_upper_h;
unsigned render_upper(int w, int h, float* rect) {
    if (!g_prog || g_screen[0].b.empty() || g_done.seq - g_screen[0].seq > 4) return 0;
    // the parchment's place: the union of its pictures but the screen-wide background, as
    // texture coordinates {u0, v_top, u1, v_bottom} (rows go up)
    {
        const Frame& f = g_screen[0];
        float x0 = 9, y0 = 9, x1 = -9, y1 = -9;
        for (const Batch& b : f.b) {
            float bx0 = 9, by0 = 9, bx1 = -9, by1 = -9;
            for (u32 i = b.first; i < b.first + b.count; i++) {
                const Vtx& v = f.v[i];
                if (v.w <= 0) continue;
                bx0 = std::min(bx0, v.x / v.w), bx1 = std::max(bx1, v.x / v.w);
                by0 = std::min(by0, v.y / v.w), by1 = std::max(by1, v.y / v.w);
            }
            float area = (bx1 - bx0) * (by1 - by0);
            if (area > 3.2f) continue;  // the screen's background
            x0 = std::min(x0, bx0), x1 = std::max(x1, bx1), y0 = std::min(y0, by0), y1 = std::max(y1, by1);
        }
        // the other worlds' maps (field types 1 to 3) fill the upper screen themselves: all of
        // it (what is left there is the hero's quill alone: the map was cut down to it)
        bool whole = mem::at<s32>(dqv::g_Global + dqv::GLOBAL_FIELD_TYPE) != 0;
        if (!whole && x1 > x0 && y1 > y0) {
            rect[0] = std::max(0.0f, (x0 + 1) / 2), rect[2] = std::min(1.0f, (x1 + 1) / 2);
            rect[1] = std::min(1.0f, (y1 + 1) / 2), rect[3] = std::max(0.0f, (y0 + 1) / 2);
        } else {
            rect[0] = 0, rect[1] = 1, rect[2] = 1, rect[3] = 0;
        }
    }
    if (w != g_upper_w || h != g_upper_h) {
        if (g_upper_color) glDeleteTextures(1, &g_upper_color), glDeleteRenderbuffers(1, &g_upper_depth);
        if (!g_upper_fbo) glGenFramebuffers(1, &g_upper_fbo);
        glGenTextures(1, &g_upper_color);
        glBindTexture(GL_TEXTURE_2D, g_upper_color);
        glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, w, h);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glGenRenderbuffers(1, &g_upper_depth);
        glBindRenderbuffer(GL_RENDERBUFFER, g_upper_depth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, w, h);
        glBindFramebuffer(GL_FRAMEBUFFER, g_upper_fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_upper_color, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, g_upper_depth);
        g_upper_w = w, g_upper_h = h;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g_upper_fbo);
    glViewport(0, 0, w, h);
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0, 0, 0, 0);
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    float flat = g_flat, flaty = g_flaty, dim = g_dim;
    g_flat = 1.0f, g_flaty = 1.0f, g_dim = 1.0f;
    glUseProgram(g_prog);
    draw(g_screen[0], g_last_st, false);
    g_flat = flat, g_flaty = flaty, g_dim = dim;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return g_upper_color;
}

// Parked 2026-11-05 (docs/REVIEW.md OLD-4): the round minimap around the hero, an overhead
// picture of the frame's world, replaced by the explored area map (render_atlas).
// Out of the build, kept for reference.
#if 0
unsigned render_map(int size, const float* m) {
    if (!g_prog) return 0;
    if (size != g_map_size) {
        if (g_map_color) glDeleteTextures(1, &g_map_color), glDeleteRenderbuffers(1, &g_map_depth);
        if (!g_map_fbo) glGenFramebuffers(1, &g_map_fbo);
        glGenTextures(1, &g_map_color);
        glBindTexture(GL_TEXTURE_2D, g_map_color);
        glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, size, size);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glGenRenderbuffers(1, &g_map_depth);
        glBindRenderbuffer(GL_RENDERBUFFER, g_map_depth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, size, size);
        glBindFramebuffer(GL_FRAMEBUFFER, g_map_fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_map_color, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, g_map_depth);
        g_map_size = size;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g_map_fbo);
    glViewport(0, 0, size, size);
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0.05f, 0.07f, 0.12f, 1.0f);
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(g_prog);
    glUniformMatrix4fv(u_mapm, 1, GL_FALSE, m);
    draw(g_done, g_last_st, true);
    glUseProgram(g_prog);
    glUniform1i(u_overhead, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return g_map_color;
}
#endif

}  // namespace gx3d
