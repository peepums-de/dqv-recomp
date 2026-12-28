// PC host: the picture in the window, by the Thor's presenter
// (runtime/src/gl_present.cpp, built into the host with its EGL parts left
// out): the HD 3D view (16:9, letterboxed in the window) with the fades of
// MASTER_BRIGHT and the HD-2D post effects, the game's windows cut from the
// DS's 2D layers and drawn over it, the
// minimap top right, the party talk mark; the DS's two screens stacked where
// the game shows no 3D. Each frame is described to it as the Thor's
// is (runtime/src/describe.cpp): prepare() at the frame's start (before
// gx3d draws: it sets what gx3d draws), draw() once the 2D is drawn.
// Its inputs, as on the Thor: the 2D layers (ds2d.cpp, RGBA8UI 512x384),
// the DS's finished picture (256x386 RGBA: the top screen, 2 blank lines,
// the bottom one), the DS's own 3D picture (gx.cpp's render_ds, at scale 1).
#include "pc_present.h"
#include "pc_screens.h"
#include "pc_panel.h"
#include "pc_3d.h"
#include "pc_apply.h"
#include "pc_gl.h"
#include "pc_video.h"

#include "rt.h"
#include "dqv_eur.h"
#include "gl_present.h"
#include "gx3d.h"
#include "hud/pc_hud.h"
#include "describe.h"
#include "version.h"

#include <windows.h>

#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <string>

namespace pcpresent {
namespace {
GLuint g_in_tex, g_out_tex;  // the 2D layers, the DS's finished picture
GLuint g_hud_prog, g_hud_vao;  // the overlays' program (the HUD's picture, the screens')
GLint g_hud_rect;
bool g_ready;

bool g_hud_on = true;  // the HD window layer (DQV_NOHUD: off, the DS's own windows over the view; read once)

// the frame, as prepare() described it
windows::List g_windows;
u32 g_canvas[windows::CANVAS_W * windows::CANVAS_H];
glp::WindowDraw g_draws[windows::List::MAX];
glp::Frame g_fr;
bool g_prepared;
bool g_any_menu;  // a BG menu is open (prepare)
unsigned long long g_battle_at;  // DQV_BATTLE=frame:row (read once)
int g_battle_row;

const u32 kBlank[256] = {};  // the 2 lines between the screens

const char* kHudVS = R"(#version 300 es
uniform vec4 rect;  // x y w h in clip space (x, y bottom left)
out vec2 tc;
void main() {
    vec2 p = vec2(float(gl_VertexID & 1), float(gl_VertexID >> 1));
    tc = vec2(p.x, 1.0 - p.y);  // the picture's rows go down
    gl_Position = vec4(rect.xy + p * rect.zw, 0.0, 1.0);
})";
const char* kHudFS = R"(#version 300 es
precision mediump float;
in vec2 tc;
uniform sampler2D tex;
out vec4 color;
void main() { color = texture(tex, tc); })";

// The menu displays (g_MenuDisplays: the message window, the yes/no, the
// frames...) as the frame drew them. The game enables each while a menu runs
// and drawMenuDisplays disables them all after drawing (disableMenuDisplays).
// The Thor's runtime reads them at the DS's frame end, while the game's
// frame is under way (its loop takes two DS frames); the PC's frame boundary
// comes when the game waits, after that reset: the message window would
// read as closed. So the reset's changes are kept (the hook below) and, for
// the runtime's readers (windows::scan, the HUD's description), the frame
// drawn is put back meanwhile, then the reset again: the game is waiting.
constexpr u32 kMenuDisplays = 0x02114dd4, kMenuDisplaysSize = 0x6374;  // g_MenuDisplays
struct Reset {
    u32 off, drawn, now;
};
Reset g_reset[64];
int g_nreset;
u64 g_reset_frame;

struct DrawnMenus {  // the menu displays as drawn, while it lives
    DrawnMenus() {
        if (hw::frames() - g_reset_frame > 2) g_nreset = 0;  // stale: the menus no longer draw
        for (int i = 0; i < g_nreset; i++) {
            u32& v = mem::at<u32>(kMenuDisplays + g_reset[i].off);
            if (v == g_reset[i].now) v = g_reset[i].drawn;
        }
    }
    ~DrawnMenus() {
        for (int i = 0; i < g_nreset; i++) {
            u32& v = mem::at<u32>(kMenuDisplays + g_reset[i].off);
            if (v == g_reset[i].drawn) v = g_reset[i].now;
        }
    }
};
}  // namespace
}  // namespace pcpresent

// disableMenuDisplays (pc/hooks.txt): the game's, its changes kept
extern "C" void pc_real_disable_menu_displays() __asm__("___real__Z19disableMenuDisplaysv");
extern "C" void pc_hook_disable_menu_displays() __asm__("__Z19disableMenuDisplaysv");
extern "C" void pc_hook_disable_menu_displays() {
    using namespace pcpresent;
    static u32 s_before[kMenuDisplaysSize / 4];
    const u32* d = &mem::at<u32>(kMenuDisplays);
    memcpy(s_before, d, sizeof(s_before));
    pc_real_disable_menu_displays();
    g_nreset = 0;
    for (u32 i = 0; i < kMenuDisplaysSize / 4 && g_nreset < 64; i++)
        if (d[i] != s_before[i]) g_reset[g_nreset++] = {i * 4, s_before[i], d[i]};
    g_reset_frame = hw::frames();
}

namespace pcpresent {

void init() {
    glp::init();
    glGenTextures(1, &g_in_tex);
    glBindTexture(GL_TEXTURE_2D, g_in_tex);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8UI, pc2d::LAYERS_W, pc2d::LAYERS_H);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glGenTextures(1, &g_out_tex);
    glBindTexture(GL_TEXTURE_2D, g_out_tex);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, 256, 386);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
    g_hud_on = !test_env("DQV_NOHUD");
    pchud::native_set_hud(g_hud_on);
    if (const char* e = test_env("DQV_BATTLE"))
        if (sscanf(e, "%llu:%d", &g_battle_at, &g_battle_row) != 2 || g_battle_row < 1) g_battle_row = 0;
    g_ready = true;
}

bool needs_2d() {
    if (g_fr.view == 0 ? !g_fr.blank : g_fr.nwindows > 0) return true;
    return mem::at<u32>(dqv::Display_capture) != 0;  // (a picture the game may show later)
}

bool ds_screens_shown() { return g_fr.view == 0 && !g_fr.blank; }
bool two_screens_shown() { return g_fr.two_screens; }

void View::fit(int w, int h) {
    // the 16:9 view, as large as the window allows (gl_present's rule)
    int iw = w, ih = w * 9 / 16;
    if (ih > h) ih = h, iw = h * 16 / 9;
    vw = static_cast<float>(iw);
    vh = static_cast<float>(ih);
    vx = static_cast<float>((w - iw) / 2);
    vy = static_cast<float>((h - ih) / 2);
}

// The frame's description (runtime/src/describe.cpp, as the Thor's), at its start
void prepare() {
    if (g_prepared) return;  // (once a frame: the frame's end and pc3d::frame both ask)
    glp::Frame& fr = g_fr;
    fr = glp::Frame{};
    // debug: DQV_BATTLE=frame:row starts a battle with that encounter table
    // row's monsters at that frame (the Thor's files/battle.txt), once the
    // hero is in the field
    if (g_battle_row && hw::frames() == g_battle_at) wide::force_battle = g_battle_row;
    DrawnMenus drawn;  // (until prepare() returns)
    windows::scan(g_windows);
    wide::View view = wide::update();
    g_prepared = true;
    // the HD layer (the HUD): it draws the game's windows (the DS's own are
    // not drawn then)
    pchud::native_frame(g_windows, view);
    const pchud::FrameInfo& info = pchud::frame_info();
    g_any_menu = info.any_menu;
    describe::Host host;
    host.hud = info.hud;
    host.top_map = true;
    host.bottom_map = false;  // (no panel display)
    host.dof = pcapply::dof();
    describe::frame(fr, g_windows, view, host, g_canvas, g_draws);
    // the panel (the Thor's bottom screen) over a corner: not on the start menus,
    // in the monster book, the casino's games or the slime races, over the T'n'T
    // board's die nor the large map
    pcpanel::frame(g_any_menu, view == wide::VIEW_BATTLE,
                   info.start || view == wide::VIEW_DS || wide::book() || wide::two_screens() || wide::board_picture() ||
                       fr.big_map || gx3d::world_large_map || wide::large_map());
    fr.scale = 1;
    fr.bind_output = hw::bind_output;
    fr.bind_3d = hw::bind_3d;
    fr.bind_2d = hw::bind_2d;
}

namespace {
// An overlay picture (premultiplied ARGB words, rows top-down) over the
// window's rectangle (x, y, rw, rh in window pixels, from the top left),
// blended ONE, ONE_MINUS_SRC_ALPHA; scaled when its size differs
struct Overlay {
    GLuint tex = 0;
    int w = 0, h = 0;
    int gen = -1;  // the picture uploaded (its maker's generation; -1: upload every time)
};
Overlay g_hud_ov, g_panel_ov, g_screen_ov;

// the overlay's picture over the window; `gen`: the picture's generation, the
// upload left out when it is the one already there (-1: always uploaded);
// `dirty`: only these parts of it changed since the last upload (then emptied)
void blit(Overlay& o, const u32* px, int pw, int ph, float x, float y, float rw, float rh, int w, int h, int gen = -1,
          std::vector<pchud::Rect>* dirty = nullptr) {
    if (!px || pw <= 0 || ph <= 0 || rw <= 0 || rh <= 0) return;
    if (!g_hud_prog) {
        g_hud_prog = pcgl::compile(kHudVS, kHudFS);
        g_hud_rect = glGetUniformLocation(g_hud_prog, "rect");
        glGenVertexArrays(1, &g_hud_vao);
    }
    if (!o.tex) glGenTextures(1, &o.tex);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, o.tex);
    bool fresh = false;
    if (pw != o.w || ph != o.h) {
        o.gen = -1;
        fresh = true;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, pw, ph, 0, GL_BGRA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        o.w = pw, o.h = ph;
    }
    GLint filter = pw == static_cast<int>(rw) && ph == static_cast<int>(rh) ? GL_NEAREST : GL_LINEAR;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    if (dirty && !fresh) {
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, pw);
        for (const pchud::Rect& r : *dirty)
            glTexSubImage2D(GL_TEXTURE_2D, 0, r.left, r.top, r.width(), r.height(), GL_BGRA, GL_UNSIGNED_BYTE,
                            px + static_cast<size_t>(r.top) * pw + r.left);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        dirty->clear();
    } else if (gen < 0 || gen != o.gen) {
        if (dirty) dirty->clear();
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, pw, ph, GL_BGRA, GL_UNSIGNED_BYTE, px);
        o.gen = gen;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, w, h);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glUseProgram(g_hud_prog);
    glBindVertexArray(g_hud_vao);
    glUniform4f(g_hud_rect, x / w * 2 - 1, 1 - (y + rh) / h * 2, 2.0f * rw / w, 2.0f * rh / h);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glDisable(GL_BLEND);
    glBindVertexArray(0);
}

// The game's picture kept while the game waits under an app screen
// (redraw): drawn once, then copied each time (the screen over it changes)
GLuint g_frozen_fbo, g_frozen_tex;
int g_frozen_w, g_frozen_h;
bool g_frozen_ok;  // the kept picture is the last frame's (draw() clears it)

void screens(int w, int h);

// the frame from the uploaded inputs: the compositor, the HUD over the view,
// the app's screens and notes over the whole window
void compose(int w, int h, bool with_screens = true) {
    glp::set_output(w, h);
    glp::present(g_fr);
    // the HUD: drawn at the view's size up to 1920x1080 (GDI+'s cost grows
    // with the area), scaled up beyond
    // (under an app screen neither the HUD nor the party's windows: the screen's own windows
    // would lie over theirs)
    const bool covered = pcscreens::active();
    if (g_hud_on && !covered) {
        View v;
        v.fit(w, h);
        int vw = static_cast<int>(v.vw), vh = static_cast<int>(v.vh);
        int cw = vw, ch = vh;
        if (cw > 1920) cw = 1920, ch = vh * 1920 / vw;
        if (cw > 0 && ch > 0) pchud::draw(cw, ch);
        if (!pchud::blank())
            blit(g_hud_ov, pchud::pixels(), pchud::width(), pchud::height(), v.vx, v.vy, v.vw, v.vh, w, h, -1, &pchud::dirty());
    }
    if (pcpanel::visible() && !covered) {
        View v;
        v.fit(w, h);
        int vw = static_cast<int>(v.vw), vh = static_cast<int>(v.vh), cw = vw, ch = vh;
        if (cw > 1920) cw = 1920, ch = vh * 1920 / vw;
        if (cw > 0 && ch > 0) {
            pcpanel::draw(cw, ch, g_any_menu, pchud::frame_info().talking);
            blit(g_panel_ov, pcpanel::pixels(), pcpanel::width(), pcpanel::height(), v.vx, v.vy, v.vw, v.vh, w, h,
                 pcpanel::generation());
        }
    }
    if (with_screens) screens(w, h);
}

// the app's screens and notes over the whole window
void screens(int w, int h) {
    if (pcscreens::visible()) {
        int cw = w, ch = h;
        if (cw > 1920) cw = 1920, ch = h * 1920 / w;
        pcscreens::draw(cw, ch);
        blit(g_screen_ov, pcscreens::pixels(), pcscreens::width(), pcscreens::height(), 0, 0,
             static_cast<float>(w), static_cast<float>(h), w, h);
    }
}
}  // namespace

void draw(const u32* top, const u32* bottom, int w, int h) {
    if (!g_ready) return;
    if (!g_prepared) prepare();  // (a frame with no 3D pass before it)
    g_prepared = false;
    // the inputs: the 2D layers, the DS's finished picture, each when something shows it
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    if (top && g_fr.nwindows) {
        glBindTexture(GL_TEXTURE_2D, g_in_tex);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, pc2d::LAYERS_W, pc2d::LAYERS_H, GL_RGBA_INTEGER, GL_UNSIGNED_BYTE, pc2d::layers());
    }
    if (top && ds_screens_shown()) {
        glBindTexture(GL_TEXTURE_2D, g_out_tex);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 192, GL_RGBA, GL_UNSIGNED_BYTE, top);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 192, 256, 1, GL_RGBA, GL_UNSIGNED_BYTE, kBlank);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 193, 256, 1, GL_RGBA, GL_UNSIGNED_BYTE, kBlank);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 194, 256, 192, GL_RGBA, GL_UNSIGNED_BYTE, bottom);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    compose(w, h);
    g_frozen_ok = false;
}

void redraw(int w, int h) {
    if (!g_ready) return;
    if (!g_frozen_ok || w != g_frozen_w || h != g_frozen_h) {
        // the game's picture, composed once (the screens left out), and kept
        if (!g_frozen_fbo) glGenFramebuffers(1, &g_frozen_fbo);
        if (w != g_frozen_w || h != g_frozen_h) {
            if (g_frozen_tex) glDeleteTextures(1, &g_frozen_tex);
            glGenTextures(1, &g_frozen_tex);
            glBindTexture(GL_TEXTURE_2D, g_frozen_tex);
            glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, w, h);
            glBindFramebuffer(GL_FRAMEBUFFER, g_frozen_fbo);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_frozen_tex, 0);
            glBindTexture(GL_TEXTURE_2D, 0);
            g_frozen_w = w, g_frozen_h = h;
        }
        compose(w, h, false);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_frozen_fbo);
        glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        g_frozen_ok = true;
    } else {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, g_frozen_fbo);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
    screens(w, h);
}

}  // namespace pcpresent

// The presenter's inputs (rt.h)
namespace hw {
void bind_output() { glBindTexture(GL_TEXTURE_2D, pcpresent::g_out_tex); }
void bind_3d() {
    glBindTexture(GL_TEXTURE_2D, pc3d::ds_texture());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}
void bind_2d() { glBindTexture(GL_TEXTURE_2D, pcpresent::g_in_tex); }
}  // namespace hw
