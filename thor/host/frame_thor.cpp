// The Thor's native build: the frame boundary, as the Windows build's
// frame.cpp and present.cpp, with the Thor app around it (main_android.cpp's
// state through android_host.h; the HD layer is the app's HudView).
//
// When every game thread waits (the idle thread's OS_Halt, PC_Halt in
// pc/host/cpu.cpp) time moves to the next VBlank: begin() requests its
// interrupt, the game's handlers run, end() draws the picture (the 3D by
// gx3d, the 2D engines by ds2d, the Thor's compositor gl_present), waits for
// the next frame's time and reads the buttons for it.
#include "pc_host.h"
#include "pc_3d.h"
#include "pc_plat.h"
#include "pc_present.h"
#include "pc_video.h"

#include "achievements.h"
#include "android_host.h"
#include "describe.h"
#include "gl_present.h"
#include "gx3d.h"
#include "rt.h"

#include <GLES3/gl32.h>

#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#ifdef DQ5_HEADLESS  // the test harness (thor/test/harness.cpp): its off-screen output
namespace headless {
int width();
int height();
void after_present(const u32* top, const u32* bottom);
}  // namespace headless
#endif

// ------------------------------------------------- what the game asks for
// The battle cheats: tests in the game's source (DQ5_PC blocks) ask here
extern "C" int PC_CheatOn(int which) {
    switch (which) {
        case PC_CHEAT_FLEE: return play::always_flee;
        case PC_CHEAT_DROP: return play::always_drop;
        case PC_CHEAT_JOIN: return play::always_join;
        case PC_CHEAT_FIRST: return play::always_first;
        case PC_CHEAT_WALLS: return play::through_walls;
        default: return 0;
    }
}

// Misc > Settings and the title menu's Settings row: the app's SettingsActivity
// (MainActivity polls nativeTakeSettings)
extern "C" void PC_OpenSettings(void) { party::request_settings(); }

namespace pcvideo {
bool touch(int& x, int& y) { return ahost::touch(x, y); }
}  // namespace pcvideo

// ------------------------------------------------------------------ sound
// The native sound driver's 48 kHz stereo, a frame's worth made at each frame
// boundary, kept in a ring the app's audio thread reads (nativeReadAudio).
namespace {
namespace audio {
constexpr u32 RING = 16384;  // stereo frames (power of two)
constexpr double OUT_FRAMES_PER_FRAME = 48000.0 * 560190.0 / 33513982.0;  // 802.3
s16 g_ring[RING * 2];
std::atomic<u32> g_wr{0}, g_rd{0};
std::atomic<u32> g_underruns{0}, g_dropped{0};
FILE* g_dump;  // files/audio_dump.txt at start: the first 90 s into files/audio_dump.raw
u32 g_dumped;

void push(const s16* tmp, int n) {
    if (g_dump) {
        fwrite(tmp, 4, static_cast<size_t>(n), g_dump);
        g_dumped += static_cast<u32>(n);
        if (g_dumped >= 48000 * 90) fclose(g_dump), g_dump = nullptr;
    }
    u32 w = g_wr.load(std::memory_order_relaxed), r = g_rd.load(std::memory_order_acquire);
    for (int i = 0; i < n; i++) {
        if (w - r >= RING - 1) {  // full (fast-forward): the newest is dropped
            g_dropped += static_cast<u32>(n - i);
            break;
        }
        g_ring[(w % RING) * 2] = tmp[i * 2];
        g_ring[(w % RING) * 2 + 1] = tmp[i * 2 + 1];
        w++;
    }
    g_wr.store(w, std::memory_order_release);
}

void frame() {
    static double s_acc;
    s_acc += OUT_FRAMES_PER_FRAME;
    int n = static_cast<int>(s_acc);
    s_acc -= n;
    static float buf[2048 * 2];
    static s16 out[2048 * 2];
    n = std::min(n, 2048);
    memset(buf, 0, sizeof(float) * 2 * static_cast<size_t>(n));
    snd::frame(buf, n);
    snd::run_alarms();
    for (int i = 0; i < n * 2; i++) out[i] = static_cast<s16>(snd::soft_limit(buf[i]));
    push(out, n);
}

constexpr double TOTAL = 3200;  // the sound queued aimed at, ours and the output's (67 ms)
double g_frac, g_queued = TOTAL;
bool g_starved = true;
float g_last[2], g_gain;

int read(s16* out, int frames, int queued) {
    u32 r = g_rd.load(std::memory_order_relaxed), w = g_wr.load(std::memory_order_acquire);
    u32 avail = w - r;
    g_queued += (avail + queued - g_queued) * 0.05;
    if (g_starved && avail >= TOTAL / 2) g_starved = false;
    // consume a little faster when more is queued than aimed at, slower when less
    double ratio = 1.0 + std::clamp((g_queued - TOTAL) / TOTAL * 0.01, -0.01, 0.01);
    int i = 0;
    for (; i < frames; i++) {
        u32 k = static_cast<u32>(g_frac);
        if (!g_starved && k + 1 < avail) {
            double f = g_frac - k;
            const s16* a = &g_ring[((r + k) % RING) * 2];
            const s16* b = &g_ring[((r + k + 1) % RING) * 2];
            g_last[0] = static_cast<float>(a[0] + (b[0] - a[0]) * f);
            g_last[1] = static_cast<float>(a[1] + (b[1] - a[1]) * f);
            g_gain = std::min(1.0f, g_gain + 1.0f / 256);  // back in after a gap
            g_frac += ratio;
        } else if (queued < 512 && g_gain > 0) {
            // the output is about to run dry as well: fade out (no click)
            if (!g_starved) g_underruns++;
            g_starved = true;
            g_gain = std::max(0.0f, g_gain - 1.0f / 128);
        } else {
            break;  // the output still has sound: wait for more
        }
        out[i * 2] = static_cast<s16>(g_last[0] * g_gain);
        out[i * 2 + 1] = static_cast<s16>(g_last[1] * g_gain);
    }
    u32 used = static_cast<u32>(g_frac);
    if (used > avail) used = avail;
    g_frac -= used;
    g_rd.store(r + used, std::memory_order_release);
    return i;
}
}  // namespace audio
}  // namespace

// ------------------------------------------------------------ the picture
namespace {
GLuint g_in_tex, g_out_tex;  // the compositor's 2D input, the DS's finished picture
bool g_gl_ready;

windows::List g_windows;
u32 g_canvas[windows::CANVAS_W * windows::CANVAS_H];
glp::WindowDraw g_draws[windows::List::MAX];
glp::Frame g_fr;
bool g_prepared;
const u32 kBlank[256] = {};  // the 2 lines between the screens

// The menu displays (g_MenuDisplays) as the frame drew them: the game
// disables them all after drawing (disableMenuDisplays), and this build's
// frame boundary comes after that, when the game waits; so the reset's
// changes are kept and put back while the frame is described (the Windows
// build's present.cpp has the full account).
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

void gl_init() {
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
    g_gl_ready = true;
}

int g_ds_request;  // files/ds.req is waiting: the 2D is drawn for it, this many frames more (the capture settles)

// Whether this frame shows the DS's 2D picture: the DS's own screens (view 0,
// unless black under the start menus) or a window layer cut from it. In the
// HD views the app's HudView draws the windows and nothing reads the 2D
// engines' picture, so drawing them on the CPU (8 ms a frame on the Thor) is
// left out. The game's display capture is left out with it there: in the
// field the game captures every frame (its way of showing 3D on both DS
// screens), a picture only the DS's own screens show. The capture's enable
// bit is still cleared, as the DS does at the frame's end.
u32 g_why2d[4];  // frames: not drawn; drawn for the DS's screens, a window layer, a request (since the last log line)
bool needs_2d() {
    if (g_ds_request) return g_why2d[3]++, true;
    if (g_fr.view == 0) return g_fr.blank ? false : (g_why2d[1]++, true);
    for (int k = 0; k < g_fr.nwindows; k++)
        if (g_fr.windows[k].source != glp::WindowDraw::CANVAS) return g_why2d[2]++, true;
    g_why2d[0]++;
    return false;
}

// The frame; drawn2d: the DS's two screens as ds2d just drew them (256x192,
// RGBA bytes), else the last ones stay
void present(const u32* top, const u32* bottom, bool drawn2d) {
    if (!g_gl_ready) gl_init();
    if (!g_prepared) pcpresent::prepare();  // (a frame with no 3D pass before it)
    g_prepared = false;
    if (drawn2d) {
    glBindTexture(GL_TEXTURE_2D, g_in_tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, pc2d::LAYERS_W, pc2d::LAYERS_H, GL_RGBA_INTEGER, GL_UNSIGNED_BYTE, pc2d::layers());
    glBindTexture(GL_TEXTURE_2D, g_out_tex);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 192, GL_RGBA, GL_UNSIGNED_BYTE, top);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 192, 256, 1, GL_RGBA, GL_UNSIGNED_BYTE, kBlank);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 193, 256, 1, GL_RGBA, GL_UNSIGNED_BYTE, kBlank);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 194, 256, 192, GL_RGBA, GL_UNSIGNED_BYTE, bottom);
    glBindTexture(GL_TEXTURE_2D, 0);
    }
#ifdef DQ5_HEADLESS
    glp::set_output(headless::width(), headless::height());
#endif
    glp::present(g_fr);
#ifdef DQ5_HEADLESS
    headless::after_present(top, bottom);
#endif
    // Debug: files/ds.req saves the DS's finished picture (ds.rgba, 256x386)
    const std::string& dir = ahost::dir();
    if (hw::frames() % 10 == 0 && !g_ds_request && access((dir + "/ds.req").c_str(), F_OK) == 0) {
        g_ds_request = 6;  // (the next frames draw the 2D for it)
    } else if (g_ds_request > 1) {
        g_ds_request--;
    } else if (g_ds_request == 1 && drawn2d) {
        g_ds_request = 0;
        unlink((dir + "/ds.req").c_str());
        static std::vector<unsigned char> buf(256 * 386 * 4);
        if (glp::read_output(g_fr, buf.data()))
            if (FILE* f = fopen((dir + "/ds.rgba").c_str(), "wb")) {
                fwrite(buf.data(), 1, buf.size(), f);
                fclose(f);
            }
    }
}
}  // namespace

// disableMenuDisplays (pc/hooks.txt): the game's, its changes kept
extern "C" void thor_real_disable_menu_displays() PC_REAL_SYM("_Z19disableMenuDisplaysv");
extern "C" void thor_hook_disable_menu_displays() PC_HOOK_SYM("_Z19disableMenuDisplaysv");
extern "C" void thor_hook_disable_menu_displays() {
    static u32 s_before[kMenuDisplaysSize / 4];
    const u32* d = &mem::at<u32>(kMenuDisplays);
    memcpy(s_before, d, sizeof(s_before));
    thor_real_disable_menu_displays();
    g_nreset = 0;
    for (u32 i = 0; i < kMenuDisplaysSize / 4 && g_nreset < 64; i++)
        if (d[i] != s_before[i]) g_reset[g_nreset++] = {i * 4, s_before[i], d[i]};
    g_reset_frame = hw::frames();
}

namespace pcpresent {
// The frame's description (runtime/src/describe.cpp), at its start: before
// gx3d draws (it sets what gx3d draws), from pc3d::frame
void prepare() {
    if (g_prepared) return;  // (once a frame: the frame's end and pc3d::frame both ask)
    glp::Frame& fr = g_fr;
    fr = glp::Frame{};
    DrawnMenus drawn;  // (until prepare() returns)
    wide::zoom_by(ahost::zoom_axis());
    windows::scan(g_windows);
    wide::View view = wide::update();
    g_prepared = true;
    // the HD layer (HudView): it draws the game's windows (the DS's own are
    // not drawn then); its description, read by its thread
    bool start = describe::start_menus(g_windows, view);
    bool hud = view != wide::VIEW_DS || start;
    {
        const u32* atlas;
        std::string d = describe::hud(g_windows, view, start, hud, ahost::game_info(), &atlas);
        ahost::publish_hud(d, atlas, hud);
    }
    describe::Host host;
    host.hud = hud;
    host.top_map = ahost::top_map();
    host.bottom_map = true;  // the panel's minimap
    host.dof = ahost::dof();
    describe::frame(fr, g_windows, view, host, g_canvas, g_draws);
    fr.scale = 1;  // the DS's own 3D picture is drawn at the DS's size (pc/host/gx.cpp)
    fr.bind_output = hw::bind_output;
    fr.bind_3d = hw::bind_3d;
    fr.bind_2d = hw::bind_2d;
}
}  // namespace pcpresent

// The presenter's inputs (rt.h)
namespace hw {
void bind_output() { glBindTexture(GL_TEXTURE_2D, g_out_tex); }
void bind_3d() {
    glBindTexture(GL_TEXTURE_2D, pc3d::ds_texture());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}
void bind_2d() { glBindTexture(GL_TEXTURE_2D, g_in_tex); }
int read_audio(s16* stereo, int frames, int queued) { return audio::read(stereo, frames, queued); }
}  // namespace hw

// -------------------------------------------------------------- the frame
namespace pcframe {
namespace {
u32 g_top[256 * 192], g_bottom[256 * 192];
u64 g_count;
int g_every = 1;  // every n-th frame is shown (fast-forward, battle speed)
u64 g_next_ns, g_woke_ns;
double g_work_sum, g_work_max, g_draw_sum, g_draw_max;  // ms, since the last log line
bool g_started;
// the picture's parts (ns, since the last log line): the 3D pass (the frame's description, gx3d's
// HD and DS pictures), the 2D engines, the present; and of the present: gx3d's render, the HD-2D
// pass, the rest, the buffer swaps
u64 g_part[7];

u64 now_ns() { return pcplat::ticks(); }

// The buttons as the game's next frame reads them, and the runtime's work of
// every game frame, just before the game runs again
void read_input() {
    u32 k = ahost::keys();
    pcmem::reg16(0x04000130) = static_cast<u16>(~k & 0x3FF);
    // the ARM7's button word (the SDK's PAD_Read ORs it with KEYINPUT): X bit 10, Y bit 11,
    // debug 13 (1: released), the lid at bit 15 (0: open)
    u16 ext = static_cast<u16>(0x2C00 & ~((((k >> 10) & 1) << 10) | (((k >> 11) & 1) << 11)));
    pcmem::reg16(0x027FFFA8) = ext;
    g_every = ahost::speed_now();
    sound::fast = ahost::fast() || g_every > 1;  // the music as while fast-forwarding
    play::update();
    party::settings_frame();  // the Settings the game asked for, its own three settings
    turns::update();
}

// The pace: the DS's 59.83 Hz (fast-forward: none; battle speed n: n times that)
void pace() {
    const u64 frame = 16715000 / static_cast<u64>(g_every);
    u64 now = now_ns();
    if (g_woke_ns) {
        double ms = static_cast<double>(now - g_woke_ns) / 1e6;
        g_work_sum += ms;
        g_work_max = std::max(g_work_max, ms);
    }
    if (ahost::fast()) {
        g_next_ns = 0;
    } else {
        if (g_next_ns == 0 || now > g_next_ns + 4 * frame) g_next_ns = now;
        g_next_ns += frame;
        while (g_next_ns > (now = now_ns())) pcplat::sleep_ms(static_cast<unsigned>((g_next_ns - now) / 1000000));
    }
    g_woke_ns = now_ns();
}
}  // namespace

u64 count() { return g_count; }

void begin() {
    if (!g_started) {  // (the first frame)
        g_started = true;
        read_input();
    }
    ra::frame();  // RetroAchievements: the game's memory as this frame starts
    pccpu::add_cycles(pccpu::CYCLES_PER_FRAME);
    pcarm7::frame();
    audio::frame();
    g_count++;
    if (g_count % 600 == 0) {
        pc_log("frame %llu: work %.1f ms a frame, slowest %.1f; of it the picture %.1f, slowest %.1f",
               static_cast<unsigned long long>(g_count), g_work_sum / 600, g_work_max, g_draw_sum / 600, g_draw_max);
        pc_log("  picture: 3D pass %.1f, 2D engines %.1f, present %.1f (render %.1f, hd2d %.1f, rest %.1f, swap %.1f)",
               g_part[0] / 6e8, g_part[1] / 6e8, g_part[2] / 6e8, g_part[3] / 6e8, g_part[4] / 6e8, g_part[5] / 6e8,
               g_part[6] / 6e8);
        pc_log("  2D engines: not drawn %u frames; drawn for the DS's screens %u, window layers %u, requests %u",
               g_why2d[0], g_why2d[1], g_why2d[2], g_why2d[3]);
        memset(g_why2d, 0, sizeof(g_why2d));
        memset(g_part, 0, sizeof(g_part));
        u32 under = audio::g_underruns.exchange(0), dropped = audio::g_dropped.exchange(0);
        if (under || dropped) pc_log("audio: %u underruns, %u samples left out (last 10 s)", under, dropped);
        g_work_sum = g_work_max = g_draw_sum = g_draw_max = 0;
    }
    // the VBlank: DISPSTAT's flag and line counter, its interrupt if enabled
    u16& dispstat = pcmem::reg16(0x04000004);
    dispstat |= 1;
    pcmem::reg16(0x04000006) = 192;
    if (dispstat & 8) pcmem::reg32(0x04000214) |= 1;
}

void end() {
    // the picture: the 3D frame drawn, then the 2D engines over it (fast-forward,
    // battle speed: only every n-th frame is drawn)
    if (g_count % static_cast<u64>(g_every) == 0) {
        u64 t0 = now_ns();
        if (glp::g_view_w > 0) pc3d::set_hd_size(glp::g_view_w, glp::g_view_h);
        pcpresent::prepare();  // (what the frame shows: before the 3D pass, which draws the DS's picture for a capture)
        bool draw2d = needs_2d();
        if (!draw2d) pcmem::reg32(0x04000064) &= ~0x80000000u;  // DISPCAPCNT: no capture this frame
        if (g_ds_request) gx3d::ds_wanted = true;  // (files/ds.req: the DS's own picture, its 3D too)
        pc3d::want_lines(draw2d);
        pc3d::frame();
        u64 t1 = now_ns();
        if (draw2d) pc2d::render(g_top, g_bottom);
        u64 t2 = now_ns();
        present(g_top, g_bottom, draw2d);
        u64 t3 = now_ns();
        g_part[0] += t1 - t0, g_part[1] += t2 - t1, g_part[2] += t3 - t2;
        g_part[3] += glp::g_times.render, g_part[4] += glp::g_times.hd2d, g_part[5] += glp::g_times.rest,
            g_part[6] += glp::g_times.swap;
        double ms = static_cast<double>(now_ns() - t0) / 1e6;
        g_draw_sum += ms;
        g_draw_max = std::max(g_draw_max, ms);
    }
    if (g_count % 60 == 0) ahost::debug_files();
    pace();
    // (never in the middle of a save: a few frames on, and it is in the file. The app can be
    // closed for good while it waits)
    if (!pcarm7::save_pending()) ahost::pause_wait();
    read_input();
}

}  // namespace pcframe

namespace thor {
void frame_init() {
    const std::string& dir = ahost::dir();
    snd::init(dir);
    if (access((dir + "/audio_dump.txt").c_str(), F_OK) == 0) audio::g_dump = fopen((dir + "/audio_dump.raw").c_str(), "wb");
    pc3d::set_hd_size(1920, 1080);  // until the first present tells the view's size
}
}  // namespace thor
