// The presenter: on the Thor, the OpenGL ES context on the game thread and
// the output on the two displays; on the PC (DQ5_PC_HOST), the same drawing
// into pc/host's window. Its inputs (Frame's bind_ functions): the DS's
// finished picture (both screens, 256x386 RGBA: top screen, a 2-line gap,
// bottom screen), the DS's own 3D picture (gx3d::render_ds) and the 2D
// layers (pc/host/ds2d.cpp: per pixel the front 2D pixel and how the DS
// blends it). In the wide field view display 0 shows gx3d's HD 3D alone
// (drawn with a 16:9 camera: wide.cpp), and over it the game's windows,
// drawn where they were on the DS, sharp. They are cut out of the 2D layers
// by the front pixel's layer and blend, and kept per DS screen:
// - walking (DOUBLE3D): the main engine has the 3D and the windows of the
//   screen it is on, top one frame, bottom the next;
// - menus and dialogues (CAPTURE): no 3D on the DS; each screen shows a
//   capture (the main engine's BG2, the sub engine's sprites) under its
//   windows. In the field the 3D is still drawn: the wide view stays live.
#include "rt.h"
#include "gl_present.h"
#include "gx3d.h"

#ifdef DQ5_PC_HOST
// The PC host (pc/host/present.cpp): one output, the game's window, its GL
// context current (WGL); the host swaps. Display 0 only: no panel display.
#include <GLES3/gl32.h>
#include <chrono>
#else
#include <EGL/egl.h>
#include <GLES3/gl32.h>
#include <android/native_window.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstring>
#include <atomic>
#include <mutex>
#include <vector>

#include <time.h>

namespace glp {
PresentTimes g_times;
int g_view_w, g_view_h;
namespace {

u64 clock_ns() {
#ifdef DQ5_PC_HOST
    return static_cast<u64>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                std::chrono::steady_clock::now().time_since_epoch()).count());
#else
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<u64>(ts.tv_sec) * 1000000000ull + static_cast<u64>(ts.tv_nsec);
#endif
}

#ifdef DQ5_PC_HOST
int g_pc_w = 1, g_pc_h = 1;  // the window's size (set_output)
#else
EGLDisplay g_dpy = EGL_NO_DISPLAY;
EGLContext g_ctx = EGL_NO_CONTEXT;
EGLConfig g_cfg;
EGLSurface g_pbuf = EGL_NO_SURFACE;

struct Out {
    ANativeWindow* want = nullptr;  // set by the UI thread
    ANativeWindow* have = nullptr;  // the surface's window (game thread)
    EGLSurface surf = EGL_NO_SURFACE;
};
Out g_out[2];
std::mutex g_lock;
#endif

GLuint g_prog, g_vao, g_vbo;
GLint g_loc_rect, g_loc_fade;
GLuint g_native;  // the native 3D's last picture (gx3d)
float g_map_part[4] = {0, 1, 1, 0}, g_map_hero[2], g_map_aspect = 1, g_map_ship[2] = {9, 9};  // (aspect: width / height)
// The minimap's place in a box (x, y, size: GL pixels): the part's shape in
// the middle of it
void map_viewport(int x, int y, int size) {
    int vw = size, vh = size;
    if (g_map_aspect >= 1) vh = static_cast<int>(size / g_map_aspect);
    else vw = static_cast<int>(size * g_map_aspect);
    glViewport(x + (size - vw) / 2, y + (size - vh) / 2, vw, vh);
}  // the minimap: the part of g_map shown, the hero in it
GLuint g_cut, g_win;  // programs: cut the windows out; draw them
GLint g_cut_rect, g_cut_y0, g_win_rect, g_win_fade, g_win_scale;
GLuint g_fbo, g_layer[2];  // windows of the DS top and bottom screens, 256x192
GLuint g_canvas;  // windows drawn by the runtime, 256x384
GLuint g_mark;    // the party talk mark (32x32, made at its first use)
GLint g_win_size;
bool g_layer_stale = true;
GLint g_cut_keep, g_cut_need3d;
GLuint g_read_fbo, g_still_fbo, g_still;  // the 3D render, last seen
int g_still_scale;

const char* kVS = R"(#version 300 es
layout(location = 0) in vec2 pos;
uniform vec4 rect;  // source: x0, y0, x1, y1 in texture coordinates
out vec2 uv;
void main() {
    uv = vec2(mix(rect.x, rect.z, pos.x), mix(rect.y, rect.w, pos.y));
    gl_Position = vec4(pos.x * 2.0 - 1.0, 1.0 - pos.y * 2.0, 0.0, 1.0);
}
)";
const char* kFS = R"(#version 300 es
precision mediump float;
uniform sampler2D tex;
uniform vec2 fade;  // x: 1 towards white, -1 towards black; y: amount
in vec2 uv;
out vec4 color;
void main() {
    vec3 c = texture(tex, uv).rgb;
    if (fade.x > 0.5) c += (1.0 - c) * fade.y;
    else if (fade.x < -0.5) c -= c * fade.y;
    color = vec4(c, 1.0);
}
)";

// One DS screen's window layer (rows y0..y0+191 of the 2D layers): the
// front 2D pixel where its layer is one kept, with the share of it the DS's
// blending keeps as alpha (a window blended with what is below it: the 3D,
// or a capture); nothing where the 3D is in front. Premultiplied.
const char* kCutFS = R"(#version 300 es
precision highp float;
precision highp int;
precision highp usampler2D;
uniform usampler2D layers;  // 512 wide: (red, green, blue, layer) | (share kept 0-16, state)
uniform int y0;
uniform int keep;  // layers kept: BG0-3 1-8, sprites 0x10, blended sprites 0x80
uniform int need3d;  // 1: only a screen with 3D on it (else the layer stays as it is)
uniform int nobitmap;  // 1: bitmap sprites are not windows (the CAPTURE display's picture of the field)
in vec2 uv;
out vec4 color;
void main() {
    ivec2 c = ivec2(int(uv.x * 256.0), int(uv.y * 192.0) + y0);
    if (need3d == 1) {  // the main engine's screen: the 3D in front at some of 16 points (or no layers shown)
        bool any = false;
        for (int k = 0; k < 16; k++) {
            uint state = texelFetch(layers, ivec2(256 + 24 + (k & 3) * 64, 20 + (k >> 2) * 48 + y0), 0).g;
            any = any || state == 1u || state == 2u;
        }
        if (!any) discard;
    }
    uvec4 px = texelFetch(layers, c, 0);
    uvec4 info = texelFetch(layers, c + ivec2(256, 0), 0);
    float a = info.g == 0u ? min(float(info.r) / 16.0, 1.0) : 0.0;  // state 0: a 2D pixel in front
    int layer = int(px.a);
    if ((layer & keep) == 0) a = 0.0;  // not a window layer
    else if (nobitmap == 1 && (layer & 0x40) != 0) a = 0.0;
    color = vec4(vec3(px.rgb) / 255.0 * a, a);
}
)";

// A window layer, sharp at any scale (each texel a block with soft edges).
const char* kWinFS = R"(#version 300 es
precision mediump float;
uniform sampler2D tex;
uniform vec2 fade;
uniform vec2 scale;  // output pixels per texel
uniform vec2 size;   // of the texture
in vec2 uv;
out vec4 color;
void main() {
    vec2 t = uv * size, i = floor(t), d = t - i - 0.5;
    vec2 r = 0.5 - 0.5 / scale;
    vec4 c = texture(tex, (i + (d - clamp(d, -r, r)) * scale + 0.5) / size);
    if (fade.x > 0.5) c.rgb += (c.a - c.rgb) * fade.y;
    else if (fade.x < -0.5) c.rgb -= c.rgb * fade.y;
    color = c;
}
)";

GLuint shader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(s, sizeof(log), nullptr, log);
        rt_log("presenter shader: %s", log);
    }
    return s;
}

// HD-2D look for the native 3D (as the HD-2D remakes): a tilt-shift depth
// of field (the top and bottom of the view softly blurred), soft bloom on
// bright areas and a light vignette. A quarter-size copy is blurred twice;
// the composite mixes it in. Textures keep GL row order.
const char* kBlurFS = R"(#version 300 es
precision mediump float;
uniform sampler2D tex;
uniform vec2 step;  // one texel along the blur direction
in vec2 uv;
out vec4 color;
void main() {
    vec4 c = texture(tex, uv) * 0.227;
    c += (texture(tex, uv + step * 1.385) + texture(tex, uv - step * 1.385)) * 0.316;
    c += (texture(tex, uv + step * 3.231) + texture(tex, uv - step * 3.231)) * 0.070;
    color = c;
}
)";
const char* kHd2dFS = R"(#version 300 es
precision mediump float;
uniform sampler2D tex;   // the 3D
uniform sampler2D soft;  // its blurred quarter-size copy
uniform float dof;       // the depth of field's strength (0: none, battles)
uniform float glow;      // the lighting's bloom (gx3d::glow): 0 the usual, 1 night
in vec2 uv;
out vec4 color;
void main() {
    vec3 base = texture(tex, uv).rgb, blur = texture(soft, uv).rgb;
    float d = abs(uv.y - 0.47);                      // screen rows from the focus band
    vec3 c = mix(base, blur, smoothstep(0.24, 0.5, d) * 0.85 * dof);
    c += max(blur - mix(0.74, 0.50, glow), 0.0) * mix(0.40, 1.30, glow);  // bloom (lower and stronger by night)
    vec2 v = (uv - 0.5) * vec2(1.0, 0.75);
    c *= 1.0 - 0.28 * pow(clamp(length(v) * 1.35, 0.0, 1.0), 2.4);  // vignette
    color = vec4(c, 1.0);
}
)";

// The minimap: the area's explored map (or the world map's parchment), the
// hero as a small gold arrow pointing the way he faces (the round map
// around the hero, its other mode, parked 2026-11-05: docs/REVIEW.md OLD-4)
const char* kMapFS = R"(#version 300 es
precision mediump float;
uniform sampler2D tex;
uniform vec2 dir;  // the hero's facing (x right, y up)
uniform vec4 part;  // the texture part shown (as kVS's rect)
uniform vec2 hero;  // the hero's place (-1..1, y up)
uniform vec2 ship;  // the ship's (world map), far away when none
in vec2 uv;
out vec4 color;
void main() {
    vec2 local = (uv - part.xy) / (part.zw - part.xy);  // 0-1, y down
    vec2 p = vec2(local.x * 2.0 - 1.0, 1.0 - local.y * 2.0);
    vec4 t = texture(tex, uv);
    // see-through where nothing is drawn
    vec3 c = t.rgb / max(t.a, 0.001);
    float a = t.a;
    // the arrow: a small triangle at the hero, pointing the hero's way
    vec2 q = p - hero;
    float along = dot(q, dir) * 0.7, across = abs(dot(q, vec2(dir.y, -dir.x))) * 0.7;
    bool arrow = along < 0.035 && along > -0.03 && across < (0.035 - along) * 0.55;
    if (arrow) c = vec3(1.0, 0.85, 0.35), a = 1.0;
    // the ship (world map): a small white diamond with a dark edge
    vec2 sq = abs(p - ship);
    float sd = sq.x + sq.y;
    if (sd < 0.075) c = sd < 0.05 ? vec3(0.95, 0.95, 1.0) : vec3(0.1, 0.12, 0.2), a = 1.0;
    color = vec4(c, a * 0.92);
}
)";

GLuint program(const char* fs) {
    GLuint p = glCreateProgram();
    glAttachShader(p, shader(GL_VERTEX_SHADER, kVS));
    glAttachShader(p, shader(GL_FRAGMENT_SHADER, fs));
    glLinkProgram(p);
    GLint ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetProgramInfoLog(p, sizeof(log), nullptr, log);
        rt_log("presenter link: %s", log);
    }
    return p;
}

// Cuts the windows of one DS screen (0 top, 1 bottom) into its layer
// (need3d: if the screen has 3D on it).
void cut_windows(const Frame& fr, int screen, int keep, bool need3d, bool nobitmap = false) {
    glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
    if (g_layer_stale) {  // the wide view starts: no windows yet
        for (GLuint t : g_layer) {
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t, 0);
            glClearColor(0, 0, 0, 0);
            glClear(GL_COLOR_BUFFER_BIT);
        }
        g_layer_stale = false;
    }
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_layer[screen], 0);
    glViewport(0, 0, 256, 192);
    glUseProgram(g_cut);
    glBindVertexArray(g_vao);
    glActiveTexture(GL_TEXTURE0);
    fr.bind_2d();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glUniform1i(g_cut_y0, screen * 192);
    glUniform1i(g_cut_keep, keep);
    glUniform1i(g_cut_need3d, need3d ? 1 : 0);
    glUniform1i(glGetUniformLocation(g_cut, "nobitmap"), nobitmap ? 1 : 0);
    glUniform4f(g_cut_rect, 0.0f, 1.0f, 1.0f, 0.0f);  // texture rows go up, DS rows down
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

// Keeps a copy of the DS's own 3D picture while the native 3D is not ready yet
// (the first frames): its stand-in
void keep_still(const Frame& fr) {
    if (gx3d::ready()) return;
    int w = 256 * fr.scale, h = 192 * fr.scale;
    if (g_still_scale != fr.scale) {
        if (g_still) glDeleteTextures(1, &g_still);
        glGenTextures(1, &g_still);
        glBindTexture(GL_TEXTURE_2D, g_still);
        glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, w, h);
        glBindFramebuffer(GL_FRAMEBUFFER, g_still_fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_still, 0);
        g_still_scale = fr.scale;
    }
    fr.bind_3d();
    GLint tex = 0;
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &tex);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, g_read_fbo);
    glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, static_cast<GLuint>(tex), 0);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_still_fbo);
    glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLuint g_blur, g_hd2d, g_post_fbo, g_post_a, g_post_b, g_post_out;
GLuint g_mapprog, g_map;  // the minimap's program, its last picture
GLint g_blur_step, g_hd2d_soft;
int g_post_w, g_post_h;

GLuint post_tex(int w, int h) {
    GLuint t;
    glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D, t);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, w, h);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    return t;
}

void post_pass(GLuint prog, GLuint dst, int w, int h) {
    glBindFramebuffer(GL_FRAMEBUFFER, g_post_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, dst, 0);
    glViewport(0, 0, w, h);
    glUseProgram(prog);
    glUniform4f(glGetUniformLocation(prog, "rect"), 0.0f, 1.0f, 1.0f, 0.0f);  // kVS flips y; keep GL order
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

// The HD-2D post effects on a w x h texture; returns the result
GLuint hd2d(GLuint src, int w, int h, bool dof) {
    if (!g_blur) {
        g_blur = program(kBlurFS);
        g_blur_step = glGetUniformLocation(g_blur, "step");
        g_hd2d = program(kHd2dFS);
        g_hd2d_soft = glGetUniformLocation(g_hd2d, "soft");
        glGenFramebuffers(1, &g_post_fbo);
    }
    int sw = std::max(1, w / 4), sh = std::max(1, h / 4);
    if (w != g_post_w || h != g_post_h) {
        if (g_post_a) glDeleteTextures(1, &g_post_a), glDeleteTextures(1, &g_post_b), glDeleteTextures(1, &g_post_out);
        g_post_a = post_tex(sw, sh), g_post_b = post_tex(sw, sh), g_post_out = post_tex(w, h);
        g_post_w = w, g_post_h = h;
    }
    glBindVertexArray(g_vao);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, src);
    glUseProgram(g_blur);
    glUniform2f(g_blur_step, 1.0f / w, 0.0f);
    post_pass(g_blur, g_post_a, sw, sh);  // down and across
    glBindTexture(GL_TEXTURE_2D, g_post_a);
    glUseProgram(g_blur);
    glUniform2f(g_blur_step, 0.0f, 1.0f / sh);
    post_pass(g_blur, g_post_b, sw, sh);  // down
    glBindTexture(GL_TEXTURE_2D, g_post_b);
    glUseProgram(g_blur);
    glUniform2f(g_blur_step, 1.0f / sw, 0.0f);
    post_pass(g_blur, g_post_a, sw, sh);  // across again (softer)
    glBindTexture(GL_TEXTURE_2D, src);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, g_post_a);
    glUseProgram(g_hd2d);
    glUniform1i(glGetUniformLocation(g_hd2d, "tex"), 0);
    glUniform1i(g_hd2d_soft, 1);
    glUniform1f(glGetUniformLocation(g_hd2d, "dof"), dof ? 1.0f : 0.0f);
    glUniform1f(glGetUniformLocation(g_hd2d, "glow"), gx3d::glow);
    post_pass(g_hd2d, g_post_out, w, h);
    glActiveTexture(GL_TEXTURE0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return g_post_out;
}

#ifndef DQ5_PC_HOST
// Keep each window's EGL surface in step with what the UI handed over.
void sync_surfaces() {
    std::lock_guard<std::mutex> l(g_lock);
    for (Out& o : g_out) {
        if (o.have == o.want) continue;
        if (o.surf != EGL_NO_SURFACE) {
            eglMakeCurrent(g_dpy, g_pbuf, g_pbuf, g_ctx);
            eglDestroySurface(g_dpy, o.surf);
            o.surf = EGL_NO_SURFACE;
        }
        if (o.have) ANativeWindow_release(o.have);
        o.have = o.want;
        if (o.have) {
            ANativeWindow_acquire(o.have);
            o.surf = eglCreateWindowSurface(g_dpy, g_cfg, o.have, nullptr);
            if (o.surf == EGL_NO_SURFACE) rt_log("eglCreateWindowSurface failed: %x", eglGetError());
        }
    }
}
#endif

// The large map's viewer (worldmap.cpp): its pictures as textures, made anew
// when their version changes (the map opened)
GLuint g_wm_tex, g_wm_point;
bool g_wm_have_point;
unsigned g_wm_gen = ~0u;
struct WmLabel {
    float x, y;
    int w, h;
    GLuint tex;
};
std::vector<WmLabel> g_wm_labels;

void wm_texture(GLuint& t, int w, int h, const u32* px, bool repeat) {
    if (!t) glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D, t);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
}

// The viewer in the wide view (x0, y0, vw, vh: GL pixels) over the field, at
// the large map's fade; fx, fy: the screen's fade. The world's picture with
// its pixels sharp (the windows' program), the hero's quill and the town
// names over it once it is fully in.
void draw_world_map(int x0, int y0, int vw, int vh, float fx, float fy) {
    worldmap::View v;
    if (!worldmap::view(v, g_wm_gen)) return;
    if (v.gen != g_wm_gen) {
        if (v.px.size() < static_cast<size_t>(worldmap::SIZE) * worldmap::SIZE) return;
        wm_texture(g_wm_tex, worldmap::SIZE, worldmap::SIZE, v.px.data(), true);
        g_wm_have_point = v.point.size() == 32 * 32;
        if (g_wm_have_point) wm_texture(g_wm_point, 32, 32, v.point.data(), false);
        for (WmLabel& l : g_wm_labels) glDeleteTextures(1, &l.tex);
        g_wm_labels.clear();
        for (const worldmap::Label& l : v.labels) {
            WmLabel t{l.x, l.y, l.w, l.h, 0};
            wm_texture(t.tex, l.w, l.h, l.px.data(), false);
            g_wm_labels.push_back(t);
        }
        g_wm_gen = v.gen;
    }
    const float S = static_cast<float>(worldmap::SIZE);
    float s = vh / v.h, half_w = vw / s / 2;  // GL pixels per texel; half the view's width in texels
    glViewport(x0, y0, vw, vh);
    glEnable(GL_BLEND);
    glUseProgram(g_win);
    glUniform2f(g_win_fade, fx, fy);
    // the map, over the field at the large map's alpha
    glBlendColor(0, 0, 0, v.alpha);
    glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);
    glUniform2f(g_win_scale, std::max(s, 1.0f), std::max(s, 1.0f));
    glUniform2f(g_win_size, S, S);
    glUniform4f(g_win_rect, (v.cx - half_w) / S, (v.cy - v.h / 2) / S, (v.cx + half_w) / S, (v.cy + v.h / 2) / S);
    glBindTexture(GL_TEXTURE_2D, g_wm_tex);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    if (v.alpha >= 0.99f) {
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);  // (premultiplied)
        glEnable(GL_SCISSOR_TEST);
        glScissor(x0, y0, vw, vh);
        // a picture whose top left is at the map texel (tx, ty), sc GL pixels a texel of it
        auto sprite = [&](GLuint tex, int tw, int th, float tx, float ty, float sc, float shift_x) {
            auto nearest = [&](float d) { return d - S * std::floor(d / S + 0.5f); };  // the nearest copy (the world wraps)
            float px = vw / 2.0f + nearest(tx - v.cx) * s + shift_x, py = vh / 2.0f + nearest(ty - v.cy) * s;
            int w = static_cast<int>(tw * sc), h = static_cast<int>(th * sc);
            glUniform2f(g_win_scale, std::max(sc, 1.0f), std::max(sc, 1.0f));
            glUniform2f(g_win_size, static_cast<float>(tw), static_cast<float>(th));
            glUniform4f(g_win_rect, 0.0f, 0.0f, 1.0f, 1.0f);
            glViewport(x0 + static_cast<int>(px), y0 + vh - static_cast<int>(py) - h, w, h);  // GL's y goes up
            glBindTexture(GL_TEXTURE_2D, tex);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        };
        // the names under the towns, a whole number of pixels to a font dot
        float ls = std::max(1.0f, std::round(vh / 360.0f));
        // (a town out of the view: no name; near its edge: the name whole, moved in)
        for (const WmLabel& l : g_wm_labels) {
            auto nearest = [&](float d) { return d - S * std::floor(d / S + 0.5f); };
            float ax = vw / 2.0f + nearest(l.x - v.cx) * s, ay = vh / 2.0f + nearest(l.y - v.cy) * s;
            if (ax < 0 || ax > vw || ay < 0 || ay > vh) continue;
            float lw = l.w * ls, lh = l.h * ls, m = 2 * ls;
            float px = std::min(std::max(ax - lw / 2, m), vw - lw - m), py = std::min(ay + 2 * s, vh - lh - m);
            sprite(l.tex, l.w, l.h, l.x, l.y + (py - ay) / s, ls, px - ax);
        }
        // the quill: its tip on the hero, as the DS places it (FieldLargeMap: -2, -30)
        if (g_wm_have_point) sprite(g_wm_point, 32, 32, v.hero[0] - 2, v.hero[1] - 30, s, 0);
        glDisable(GL_SCISSOR_TEST);
    }
    glDisable(GL_BLEND);
    glUseProgram(g_prog);
    glViewport(x0, y0, vw, vh);
}

}  // namespace

bool init() {
#ifndef DQ5_PC_HOST
    g_dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (!eglInitialize(g_dpy, nullptr, nullptr)) return false;
    const EGLint attrs[] = {EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_SURFACE_TYPE, EGL_WINDOW_BIT | EGL_PBUFFER_BIT,
                            EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
                            EGL_DEPTH_SIZE, 24, EGL_STENCIL_SIZE, 8, EGL_NONE};
    EGLint n = 0;
    if (!eglChooseConfig(g_dpy, attrs, &g_cfg, 1, &n) || n < 1) return false;
    const EGLint ctx[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 2, EGL_NONE};
    g_ctx = eglCreateContext(g_dpy, g_cfg, EGL_NO_CONTEXT, ctx);
    if (g_ctx == EGL_NO_CONTEXT) return false;
    const EGLint pb[] = {EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE};
    g_pbuf = eglCreatePbufferSurface(g_dpy, g_cfg, pb);
    if (!eglMakeCurrent(g_dpy, g_pbuf, g_pbuf, g_ctx)) return false;
#endif

    g_prog = program(kFS);
    g_loc_rect = glGetUniformLocation(g_prog, "rect");
    g_loc_fade = glGetUniformLocation(g_prog, "fade");
    g_cut = program(kCutFS);
    g_cut_rect = glGetUniformLocation(g_cut, "rect");
    g_cut_y0 = glGetUniformLocation(g_cut, "y0");
    g_cut_keep = glGetUniformLocation(g_cut, "keep");
    g_cut_need3d = glGetUniformLocation(g_cut, "need3d");
    glGenFramebuffers(1, &g_read_fbo);
    glGenFramebuffers(1, &g_still_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    g_win = program(kWinFS);
    g_win_rect = glGetUniformLocation(g_win, "rect");
    g_win_fade = glGetUniformLocation(g_win, "fade");
    g_win_scale = glGetUniformLocation(g_win, "scale");
    g_win_size = glGetUniformLocation(g_win, "size");
    glGenTextures(1, &g_canvas);
    glBindTexture(GL_TEXTURE_2D, g_canvas);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, 256, 384);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glGenFramebuffers(1, &g_fbo);
    glGenTextures(2, g_layer);
    for (GLuint t : g_layer) {
        glBindTexture(GL_TEXTURE_2D, t);
        glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, 256, 192);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    const float quad[] = {0, 0, 1, 0, 0, 1, 1, 1};
    glGenVertexArrays(1, &g_vao);
    glGenBuffers(1, &g_vbo);
    glBindVertexArray(g_vao);
    glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    glBindVertexArray(0);
    rt_log("GL: %s / %s", glGetString(GL_RENDERER), glGetString(GL_VERSION));
    return true;
}

#ifdef DQ5_PC_HOST
void set_output(int w, int h) {
    g_pc_w = w > 0 ? w : 1;
    g_pc_h = h > 0 ? h : 1;
}
#else
void set_window(int which, ANativeWindow* w) {
    std::lock_guard<std::mutex> l(g_lock);
    g_out[which].want = w;
}
#endif

// Draws the frame: both DS screens (texture rows 0..386) on display 0, or
// (a view) the 3D render there, 16:9, with the main engine's master
// brightness; display 1 (the Thor's panel) gets the minimap.
void present(const Frame& fr) {
    u64 t_start = clock_ns();
    g_times = PresentTimes{};
#ifndef DQ5_PC_HOST
    sync_surfaces();
#endif
    const float H = 386.0f;
    struct Part {
        int out;
        float y0, y1;  // DS rows
    };
    // (the DS layout, one DS screen per display, is parked: docs/REVIEW.md OLD-5)
    const Part parts[] = {{0, 0, 192}, {0, 194, 386}};
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    // windows: the layers to keep, as BG0-3 1-8, sprites 0x10 and 0x80
    // (none cut when none is shown: the HUD draws them)
    const bool cut = fr.nwindows > 0;
    if (!cut) g_layer_stale = true;
    if (fr.view == 1) {  // the main engine's screen (with the 3D), all but its backdrop
        keep_still(fr);
        // (in the CAPTURE display each screen shows the game's picture of the
        // field, maybe an older scene's (a battle's): the main's BG2, the sub's
        // bitmap sprites; not windows)
        int main_keep = fr.capture ? 0x9B : 0x9F;
        if (cut) cut_windows(fr, 0, fr.a_top ? main_keep : 0x9F, true, fr.capture && !fr.a_top);
        if (cut) cut_windows(fr, 1, fr.a_top ? 0x9F : main_keep, true, fr.capture && fr.a_top);
    } else if (fr.view == 3) {  // battle: windows on BG1 and sprites, icons on the main's BG3
        keep_still(fr);                                       // (the sub's BG2: its backdrop)
        if (cut) cut_windows(fr, fr.a_top ? 0 : 1, 0x9A, false);
        if (cut) cut_windows(fr, fr.a_top ? 1 : 0, 0x92, false);
    } else if (fr.view == 2) {  // capture under the windows: main BG2, sub sprites
        if (cut) cut_windows(fr, fr.a_top ? 0 : 1, 0x9B, false);
        if (cut) cut_windows(fr, fr.a_top ? 1 : 0, 0x0F, false);
    } else {
        g_layer_stale = true;
    }
    for (int o = 0; o < 2; o++) {
#ifdef DQ5_PC_HOST
        if (o != 0) continue;  // the window: display 0
        int w = g_pc_w, h = g_pc_h;
#else
        Out& out = g_out[o];
        if (out.surf == EGL_NO_SURFACE) continue;
        if (!eglMakeCurrent(g_dpy, out.surf, out.surf, g_ctx)) continue;
        EGLint w = 0, h = 0;
        eglQuerySurface(g_dpy, out.surf, EGL_WIDTH, &w);
        eglQuerySurface(g_dpy, out.surf, EGL_HEIGHT, &h);
#endif
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_STENCIL_TEST);
        glDisable(GL_BLEND);
        glDisable(GL_SCISSOR_TEST);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glViewport(0, 0, w, h);
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(g_prog);
        glBindVertexArray(g_vao);
        glActiveTexture(GL_TEXTURE0);
        if (fr.view != 0 && o == 0) {
            int vw = w, vh = w * 9 / 16;
            if (vh > h) vh = h, vw = h * 16 / 9;
            g_view_w = vw, g_view_h = vh;
            // the field and battles: native 3D (drawn now when live, its last picture when still)
            bool native = gx3d::ready() && !fr.no3d;
            if (native && (fr.view == 1 || fr.view == 3)) {
                u64 t0 = clock_ns();
                g_native = fr.two_screens ? gx3d::render_two(vw, vh) : fr.split ? gx3d::render_split(vw, vh) : gx3d::render(vw, vh);
                u64 t1 = clock_ns();
                if (fr.hd2d) g_native = hd2d(g_native, vw, vh, !fr.no_dof);
                g_times.render += t1 - t0, g_times.hd2d += clock_ns() - t1;
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
                glUseProgram(g_prog);
                glBindVertexArray(g_vao);
                glActiveTexture(GL_TEXTURE0);
            }
            native = native && g_native;
            glBindTexture(GL_TEXTURE_2D, native ? g_native : g_still);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glViewport((w - vw) / 2, (h - vh) / 2, vw, vh);
            int mode = (fr.brightness >> 14) & 3, f = std::min(fr.brightness & 0x1F, 16);
            float fx = mode == 1 ? 1.0f : mode == 2 ? -1.0f : 0.0f, fy = f / 16.0f;
            glUniform2f(g_loc_fade, fr.no3d ? -1.0f : fx, fr.no3d ? 1.0f : fy);  // no 3D on the DS: black
            glUniform4f(g_loc_rect, 0.0f, native ? 1.0f : 0.0f, 1.0f, native ? 0.0f : 1.0f);  // GL rows go up
            glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            // the party talk mark, its pixels sharp blocks (the windows' program)
            if (fr.mark_on && fr.mark_px && native) {
                if (!g_mark) {
                    glGenTextures(1, &g_mark);
                    glBindTexture(GL_TEXTURE_2D, g_mark);
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 32, 32, 0, GL_RGBA, GL_UNSIGNED_BYTE, fr.mark_px);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                }
                glBindTexture(GL_TEXTURE_2D, g_mark);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                int mw = static_cast<int>(fr.mark[2] * vw), mh = static_cast<int>(fr.mark[3] * vh);
                int mx = (w - vw) / 2 + static_cast<int>(fr.mark[0] * vw);
                int my = (h - vh) / 2 + vh - static_cast<int>(fr.mark[1] * vh) - mh;  // GL's y goes up
                if (mw > 0 && mh > 0) {
                    glEnable(GL_BLEND);
                    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
                    glUseProgram(g_win);
                    glUniform2f(g_win_fade, fx, fy);
                    glUniform2f(g_win_scale, mw / 32.0f, mh / 32.0f);
                    glUniform2f(g_win_size, 32.0f, 32.0f);
                    glUniform4f(g_win_rect, 0.0f, 0.0f, 1.0f, 1.0f);
                    glViewport(mx, my, mw, mh);
                    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                    glDisable(GL_BLEND);
                    glUseProgram(g_prog);
                    glViewport((w - vw) / 2, (h - vh) / 2, vw, vh);
                }
            }
            // the large map's viewer over the field
            if (fr.big_map) draw_world_map((w - vw) / 2, (h - vh) / 2, vw, vh, fx, fy);
            // the minimap, top right (drawn anew while the field is live; the panel keeps
            // the last one under the large map's viewer)
            if ((fr.minimap || fr.bottom_map) && native && !fr.big_map) {
                if (!fr.world_map) g_map_ship[0] = g_map_ship[1] = 9.0f;
                if (fr.view == 1 && fr.world_map) {
                    // the game's own parchment map, the hero's mark on it (no arrow)
                    float part[4];
                    if (unsigned t = gx3d::render_upper(512, 384, part)) {
                        g_map = t;
                        memcpy(g_map_part, part, sizeof(g_map_part));
                        g_map_hero[0] = g_map_hero[1] = 9.0f;
                        g_map_aspect = (part[2] - part[0]) * 4.0f / std::max(0.01f, (part[1] - part[3]) * 3.0f);
                        // the ship (its uv on the upper screen): as the hero's mark, in the part
                        g_map_ship[0] = g_map_ship[1] = 9.0f;
                        if (fr.ship[0] >= 0) {
                            g_map_ship[0] = (fr.ship[0] - part[0]) / (part[2] - part[0]) * 2 - 1;
                            g_map_ship[1] = (fr.ship[1] - part[3]) / (part[1] - part[3]) * 2 - 1;
                        }
                    }
                    glBindFramebuffer(GL_FRAMEBUFFER, 0);
                    glBindVertexArray(g_vao);
                    glActiveTexture(GL_TEXTURE0);
                } else if (fr.view == 1 && fr.atlas) {
                    gx3d::MapView mv;
                    if (fr.map_load) gx3d::atlas_load(fr.map_load);
                    bool shown = gx3d::render_atlas(fr.eye_to_world, fr.hero, fr.map_reset, fr.map_freeze, mv);
                    if (fr.map_save) gx3d::atlas_save(fr.map_save);
                    if (shown) {
                        g_map = mv.tex;
                        memcpy(g_map_part, mv.rect, sizeof(g_map_part));
                        g_map_hero[0] = mv.hero[0] * 2 - 1, g_map_hero[1] = 1 - mv.hero[1] * 2;
                        g_map_aspect = mv.aspect;
                    }
                    glBindFramebuffer(GL_FRAMEBUFFER, 0);
                    glBindVertexArray(g_vao);
                    glActiveTexture(GL_TEXTURE0);
                } else if (fr.view == 1) {
                    // no picture of the area (a camera wide::map_world does not take): no
                    // minimap (the round map around the hero, gx3d::render_map, is parked:
                    // docs/REVIEW.md OLD-4)
                    g_map = 0;
                }
                if (g_map && fr.minimap && (fr.view == 1 || fr.view == 2)) {
                    if (!g_mapprog) g_mapprog = program(kMapFS);
                    int ms = vh * 30 / 100, mx = (w - vw) / 2 + vw - ms - vh * 4 / 100, my = (h - vh) / 2 + vh - ms - vh * 4 / 100;
                    map_viewport(mx, my, ms);
                    glEnable(GL_BLEND);
                    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                    glUseProgram(g_mapprog);
                    glBindTexture(GL_TEXTURE_2D, g_map);
                    glUniform4fv(glGetUniformLocation(g_mapprog, "rect"), 1, g_map_part);
                glUniform4fv(glGetUniformLocation(g_mapprog, "part"), 1, g_map_part);
                glUniform2fv(glGetUniformLocation(g_mapprog, "hero"), 1, g_map_hero);
                glUniform2fv(glGetUniformLocation(g_mapprog, "ship"), 1, g_map_ship);
                                glUniform2f(glGetUniformLocation(g_mapprog, "dir"), fr.map_dir[0], fr.map_dir[1]);
                    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                    glDisable(GL_BLEND);
                    glUseProgram(g_prog);
                }
            }
            // the windows, in the stacked DS screens (256x384) as tall as the view
            float s = vh / 384.0f;
            float ox = (w - vw) / 2 + (vw - 256 * s) / 2, top = (h - vh) / 2 + vh;  // GL's y goes up
            glBindTexture(GL_TEXTURE_2D, g_canvas);
            if (fr.nwindows) glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 384, GL_RGBA, GL_UNSIGNED_BYTE, fr.canvas);
            glEnable(GL_BLEND);
            glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
            glUseProgram(g_win);
            glUniform2f(g_win_fade, fx, fy);
            glUniform2f(g_win_scale, s, s);
            for (int k = 0; k < fr.nwindows; k++) {
                const WindowDraw& d = fr.windows[k];
                float tw = 256, th = d.source == WindowDraw::CANVAS ? 384 : 192;
                glBindTexture(GL_TEXTURE_2D, d.source == WindowDraw::CANVAS ? g_canvas
                                             : g_layer[d.source == WindowDraw::LAYER_TOP ? 0 : 1]);
                glUniform2f(g_win_size, tw, th);
                glUniform4f(g_win_rect, d.sx / tw, d.sy / th, (d.sx + d.w) / tw, (d.sy + d.h) / th);
                glViewport(static_cast<int>(ox + d.dx * s), static_cast<int>(top - (d.dy + d.h) * s),
                           static_cast<int>(d.w * s), static_cast<int>(d.h * s));
                glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            }
            glDisable(GL_BLEND);
            glUseProgram(g_prog);
#if 0  // Parked 2026-11-05 (docs/REVIEW.md WASTE-2): files/inset.txt, the DS output small in a
       // corner of the view, a finished bring-up check. Out of the build, kept for reference.
            if (fr.inset) {  // debug: the DS output, both screens, top left
                fr.bind_output();
                glUniform2f(g_loc_fade, 0.0f, 0.0f);
                for (int k = 0; k < 2; k++) {
                    glViewport(0, h - (k + 1) * 192 * 2, 256 * 2, 192 * 2);
                    glUniform4f(g_loc_rect, 0.0f, (k ? 194.0f : 0.0f) / 386.0f, 1.0f, (k ? 386.0f : 192.0f) / 386.0f);
                    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                }
            }
#endif
        } else if (fr.blank && o == 0) {
            // black, as cleared (the HD layer draws the start menus on it)
        } else {
            fr.bind_output();
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glUniform2f(g_loc_fade, 0.0f, 0.0f);
            for (int k = 0; k < 2; k++) {
                const Part& p = parts[k];
                if (p.out != o) continue;
                // DS 256x192 areas keep their shape: one 256x384 picture
                int rows = 384;
                float sx = static_cast<float>(w) / 256.0f, sy = static_cast<float>(h) / rows;
                float s = std::min(sx, sy);
                int vw = static_cast<int>(256 * s), vh = static_cast<int>(rows * s);
                int vx = (w - vw) / 2, vy = (h - vh) / 2;
                int half = vh / 2;
                glViewport(vx, vy + (k == 0 ? half : 0), vw, half);  // GL's y goes up
                glUniform4f(g_loc_rect, 0.0f, p.y0 / H, 1.0f, p.y1 / H);
                glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            }
        }
        if (o == 1) {  // the Thor's panel: the minimap, large
            glClearColor(12 / 255.0f, 14 / 255.0f, 28 / 255.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            if (g_map && fr.bottom_map && (fr.view == 1 || fr.view == 2)) {
                if (!g_mapprog) g_mapprog = program(kMapFS);
                int ms = std::min(w, h) * 94 / 100;
                map_viewport((w - ms) / 2, (h - ms) / 2, ms);
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                glUseProgram(g_mapprog);
                glBindVertexArray(g_vao);
                glBindTexture(GL_TEXTURE_2D, g_map);
                glUniform4fv(glGetUniformLocation(g_mapprog, "rect"), 1, g_map_part);
                glUniform4fv(glGetUniformLocation(g_mapprog, "part"), 1, g_map_part);
                glUniform2fv(glGetUniformLocation(g_mapprog, "hero"), 1, g_map_hero);
                glUniform2fv(glGetUniformLocation(g_mapprog, "ship"), 1, g_map_ship);
                                glUniform2f(glGetUniformLocation(g_mapprog, "dir"), fr.map_dir[0], fr.map_dir[1]);
                glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                glDisable(GL_BLEND);
            }
        }
        glBindVertexArray(0);
#ifndef DQ5_PC_HOST
        eglSwapInterval(g_dpy, 0);
#endif
        static int s_n;
        if (gx3d::debug_log && ++s_n % 300 == 1)
            rt_log("present: out %d %dx%d view %d gl error %x", o, w, h, fr.view, glGetError());
#ifndef DQ5_PC_HOST
        u64 t0 = clock_ns();
        eglSwapBuffers(g_dpy, out.surf);
        g_times.swap += clock_ns() - t0;
#endif
    }
#ifndef DQ5_PC_HOST
    eglMakeCurrent(g_dpy, g_pbuf, g_pbuf, g_ctx);
#endif
    g_times.rest = clock_ns() - t_start - g_times.render - g_times.hd2d - g_times.swap;
}

// The DS's finished picture (256x386 RGBA, DS rows top down; the lower
// screen from row 194), for comparing the HD layer with it.
bool read_output(const Frame& fr, unsigned char* out) {
    GLuint fbo;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glActiveTexture(GL_TEXTURE0);
    fr.bind_output();
    GLint t = 0;
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &t);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, static_cast<GLuint>(t), 0);
    bool ok = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    if (ok) {
        GLint pbo = 0;
        glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pbo);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        // the texture is at the 3D scale: read it all, keep one texel a pixel
        int k = std::max(fr.scale, 1);
        std::vector<unsigned char> big(static_cast<size_t>(256 * k) * 386 * k * 4);
        glReadPixels(0, 0, 256 * k, 386 * k, GL_RGBA, GL_UNSIGNED_BYTE, big.data());
        for (int y = 0; y < 386; y++)
            for (int x = 0; x < 256; x++)
                memcpy(out + (y * 256 + x) * 4, big.data() + (static_cast<size_t>(y * k) * 256 * k + x * k) * 4, 4);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, static_cast<GLuint>(pbo));
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDeleteFramebuffers(1, &fbo);
    return ok;
}

}  // namespace glp
