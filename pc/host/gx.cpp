// PC host: the geometry engine. The game's commands (FIFO words, command
// ports) are decoded here and given to the Thor runtime's native 3D
// (runtime/src/gx3d.cpp), which keeps the matrices and draws. What the game
// reads back is answered here from its state: the clip and vector matrices,
// GXSTAT's stack levels, the box, position and vector tests, RAM_COUNT.
// At the frame boundary the frame's DS picture is drawn (render_ds) and
// read back for the 2D compositor (pc3d::ds_line).
#include "pc_3d.h"
#include "pc_plat.h"
#include "pc_present.h"
#include "pc_gl.h"
#include "pc_vram.h"

#include "gx3d.h"
#include "version.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {


constexpr u32 GXSTAT = 0x04000600;

// FIFO decoding (packed command words)
u32 g_packed[4];
int g_npacked, g_ipacked;
u32 g_cmd;
u32 g_params[32];
u32 g_have, g_need;
bool g_in_cmd;

// command ports: each a command whose parameters come one write at a time
u32 g_port_cmd = 0xFFFFFFFF;
u32 g_port_params[32];
u32 g_port_have;

void update_stat() {
    u32& st = pcmem::reg32(GXSTAT);
    st = (st & ~0x0000BF00u & ~0x08000000u) | (gx3d::geo_stat() & 0xBF00) | 0x06000000;  // FIFO empty, not busy
}

s64 dot4(const s32* m, s64 x, s64 y, s64 z, s64 w, int col) {
    return (x * m[col] + y * m[4 + col] + z * m[8 + col] + w * m[12 + col]) >> 12;
}

void box_test(const u32* p) {
    s64 x = static_cast<s16>(p[0]), y = static_cast<s16>(p[0] >> 16), z = static_cast<s16>(p[1]);
    s64 w = static_cast<s16>(p[1] >> 16), h = static_cast<s16>(p[2]), d = static_cast<s16>(p[2] >> 16);
    const s32* m = gx3d::geo_clip();
    // a plane with all eight corners outside: not in view
    int out[6] = {0, 0, 0, 0, 0, 0};
    for (int c = 0; c < 8; c++) {
        s64 cx = x + ((c & 1) ? w : 0), cy = y + ((c & 2) ? h : 0), cz = z + ((c & 4) ? d : 0);
        s64 v[4];
        for (int k = 0; k < 4; k++) v[k] = dot4(m, cx, cy, cz, 0x1000, k);
        if (v[0] < -v[3]) out[0]++;
        if (v[0] > v[3]) out[1]++;
        if (v[1] < -v[3]) out[2]++;
        if (v[1] > v[3]) out[3]++;
        if (v[2] < -v[3]) out[4]++;
        if (v[2] > v[3]) out[5]++;
    }
    bool in = true;
    for (int k = 0; k < 6; k++)
        if (out[k] == 8) in = false;
    u32& st = pcmem::reg32(GXSTAT);
    st = in ? (st | 2) : (st & ~2u);
}

void pos_test(const u32* p) {
    s64 x = static_cast<s16>(p[0]), y = static_cast<s16>(p[0] >> 16), z = static_cast<s16>(p[1]);
    const s32* m = gx3d::geo_clip();
    for (int k = 0; k < 4; k++) pcmem::at<s32>(0x04000620 + 4 * k) = static_cast<s32>(dot4(m, x, y, z, 0x1000, k));
}

void vec_test(const u32* p) {
    s64 v[3] = {static_cast<s16>((p[0] & 0x3FF) << 6) >> 3, static_cast<s16>(((p[0] >> 10) & 0x3FF) << 6) >> 3,
                static_cast<s16>(((p[0] >> 20) & 0x3FF) << 6) >> 3};
    const s32* m = gx3d::geo_vec();
    for (int k = 0; k < 3; k++) {
        s64 r = (v[0] * m[k] + v[1] * m[4 + k] + v[2] * m[8 + k]) >> 12;
        s32 r16 = static_cast<s32>(r);
        if (r16 & 0x1000) r16 |= ~0xFFF;  // 4.12, sign from bit 12
        else r16 &= 0xFFF;
        pcmem::at<s16>(0x04000630 + 2 * k) = static_cast<s16>(r16);
    }
}

void exec(u32 cmd, const u32* p, u32 n) {
    u32& st = pcmem::reg32(GXSTAT);
    if (st & 0x8000) {  // the game acknowledged a stack error (a write of bit 15)
        gx3d::geo_ack();
        st &= ~0x8000u;
    }
    switch (cmd) {
    case 0x70: box_test(p); return;
    case 0x71: pos_test(p); return;
    case 0x72: vec_test(p); return;
    }
    gx3d::command(cmd, p, n);
    if (cmd == 0x11 || cmd == 0x12 || cmd == 0x13 || cmd == 0x14) update_stat();
    if (cmd == 0x50) pcmem::reg32(0x04000604) = gx3d::geo_counts();
}

void fifo_word(u32 w) {
    if (!g_in_cmd) {
        if (g_ipacked >= g_npacked) {
            // a new packed command word
            g_npacked = 0;
            g_ipacked = 0;
            for (int i = 0; i < 4; i++) {
                u32 c = (w >> (8 * i)) & 0xFF;
                if (c == 0 && i > 0) break;  // the rest are NOPs
                g_packed[g_npacked++] = c;
            }
            if (g_npacked == 1 && g_packed[0] == 0) {  // NOP word
                g_npacked = 0;
                return;
            }
        } else {
            return;  // (a parameter where none is expected: dropped)
        }
        // start commands without parameters at once
        while (g_ipacked < g_npacked) {
            g_cmd = g_packed[g_ipacked];
            g_need = gx3d::GEO_PARAMS[g_cmd];
            if (g_need == 0) {
                if (g_cmd) exec(g_cmd, g_params, 0);
                g_ipacked++;
                continue;
            }
            g_have = 0;
            g_in_cmd = true;
            return;
        }
        return;
    }
    g_params[g_have++] = w;
    if (g_have < g_need) return;
    exec(g_cmd, g_params, g_need);
    g_in_cmd = false;
    g_ipacked++;
    while (g_ipacked < g_npacked) {
        g_cmd = g_packed[g_ipacked];
        g_need = gx3d::GEO_PARAMS[g_cmd];
        if (g_need == 0) {
            if (g_cmd) exec(g_cmd, g_params, 0);
            g_ipacked++;
            continue;
        }
        g_have = 0;
        g_in_cmd = true;
        return;
    }
}

// ---- the frame's DS picture, read back
u32 g_lines[192][256];
bool g_have_frame;
unsigned g_fbo, g_color, g_depth;
unsigned g_last_swaps;
int g_hd_w = 1280, g_hd_h = 720;

}  // namespace

extern "C" void PC_GxCommand(pc_u32 addr, pc_u32 value) {
    if (addr == 0x04000400) {
        fifo_word(value);
        return;
    }
    u32 cmd = (addr - 0x04000400) >> 2;
    if (cmd > 0x7F) return;
    u32 need = gx3d::GEO_PARAMS[cmd];
    if (need == 0) {
        exec(cmd, nullptr, 0);
        return;
    }
    if (g_port_cmd != cmd) {
        g_port_cmd = cmd;
        g_port_have = 0;
    }
    g_port_params[g_port_have++] = value;
    if (g_port_have == need) {
        exec(cmd, g_port_params, need);
        g_port_have = 0;
    }
}

extern "C" void PC_GxFifo(const void* words, pc_u32 count) {
    const u32* w = static_cast<const u32*>(words);
    for (u32 i = 0; i < count; i++) fifo_word(w[i]);
}

extern "C" void PC_GxClipMatrix(void* dst) {
    memcpy(dst, gx3d::geo_clip(), 64);
}

extern "C" void PC_GxVectorMatrix(void* dst) {
    const int* k = gx3d::VEC_3X3;
    s32* d = static_cast<s32*>(dst);
    for (int i = 0; i < 9; i++) d[i] = gx3d::geo_vec()[k[i]];
}

// the 3D state gx3d takes at each swap
namespace hw {
void gx3d_state(Gx3dState& st, u8* tex, u8* pal) {
    st.dispcnt = pcmem::reg16(0x04000060);
    st.alpharef = pcmem::at<u8>(0x04000340);
    st.clear1 = pcmem::reg32(0x04000350);
    st.clear2 = pcmem::reg32(0x04000354);
    memcpy(st.toon, pcmem::ptr(0x04000380), 64);
    pcvram::sync();
    pcvram::tex_image(tex);
    pcvram::tex_palette(pal);
}
}  // namespace hw

namespace pc3d {

const u32* ds_line(int y) { return g_have_frame ? g_lines[y] : nullptr; }
unsigned ds_texture() { return g_color; }
void set_hd_size(int w, int h) { g_hd_w = w, g_hd_h = h; }
static bool g_want_lines = true;
void want_lines(bool on) { g_want_lines = on; }

void frame() {
    // the presenter's view of the frame first: it sets what gx3d draws (the
    // intro's picture, the world map, a screen effect) before it draws
    pcpresent::prepare();
    static const bool s_gxlog = test_env("DQV_GXLOG") != nullptr;
    gx3d::debug_log = s_gxlog;
    static u64 dump_at = test_env("DQV_GXDUMP") ? strtoull(test_env("DQV_GXDUMP"), nullptr, 10) : 0;
    static u64 frames;
    if (dump_at && ++frames == dump_at) {
        std::wstring p = pc_data_dir() + L"/gxdump.txt";
        gx3d::dump_file = pcplat::open_file(p, "w");
        gx3d::dump_frames = 1;
    }
    // the 3D layer shows the last swapped frame
    unsigned swaps = gx3d::swaps();
    if (swaps == 0) {
        g_have_frame = false;
        return;
    }
    if (swaps == g_last_swaps && (g_have_frame || !g_want_lines)) return;
    g_last_swaps = swaps;
    if (!g_fbo) {
        glGenFramebuffers(1, &g_fbo);
        glGenTextures(1, &g_color);
        glBindTexture(GL_TEXTURE_2D, g_color);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 256, 192, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glGenRenderbuffers(1, &g_depth);
        glBindRenderbuffer(GL_RENDERBUFFER, g_depth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, 256, 192);
        glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_color, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, g_depth);
    }
    // the HD picture first: it uploads the frame's textures, which the DS
    // picture's pass uses too (as on the Thor, where both run every frame);
    // at the presenter's size, so that its own render() of the frame is the
    // picture made here
    gx3d::render(g_hd_w, g_hd_h);
    // the DS's own picture only while something reads it (describe.cpp's
    // gx3d::ds_wanted: the DS view, menus, the game's screen capture) or the
    // display capture is on
    if (!gx3d::ds_wanted && !(pcmem::reg16(0x04000066) & 0x8000)) {
        if (!g_want_lines) g_have_frame = false;  // (an older frame's lines: read again when wanted)
        return;
    }
    gx3d::render_ds(g_fbo, 256, 192);
    if (!g_want_lines) {  // (the picture stays on the GPU: the compositor's texture)
        g_have_frame = false;
        return;
    }
    static u8 px[256 * 192 * 4];
    glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
    glReadPixels(0, 0, 256, 192, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // RGBA, DS line 0 in row 0
    for (int y = 0; y < 192; y++) {
        const u8* s = px + y * 256 * 4;
        for (int x = 0; x < 256; x++) {
            u32 r5 = s[x * 4 + 0] >> 3, g5 = s[x * 4 + 1] >> 3, b5 = s[x * 4 + 2] >> 3, a5 = s[x * 4 + 3] >> 3;
            g_lines[y][x] = a5 ? (r5 | g5 << 5 | b5 << 10 | a5 << 24) : 0;
        }
    }
    g_have_frame = true;
#if 0  // Parked 2026-11-05 (docs/REVIEW.md PC-2): DQV_REGS's 3D bring-up dump.
    if (test_env("DQV_REGS")) {
        static int k;
        if (++k % 100 == 0) {
            int n = 0;
            for (int y = 0; y < 192; y++)
                for (int x = 0; x < 256; x++) n += g_lines[y][x] != 0;
            pc_log("3D picture: %d pixels, gl error %x, batches %u", n, glGetError(), gx3d::batches());
            for (int slot = 0; slot < 4; slot++) {
                const u8* t = pcvram::tex_slot(slot);
                int nz = 0;
                if (t)
                    for (int i = 0; i < 0x20000; i++) nz += t[i] != 0;
                pc_log("  tex slot %d: %s, %d bytes set", slot, t ? "mapped" : "none", nz);
            }
            pc_log("  disp3dcnt %04x clear %08x %08x", pcmem::reg16(0x04000060), pcmem::reg32(0x04000350), pcmem::reg32(0x04000354));
        }
    }
#endif
}

}  // namespace pc3d
