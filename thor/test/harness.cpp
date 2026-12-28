// The Thor native build's test harness: the same game and host code as the
// APK's library, as a 32-bit ARM Linux program run with qemu-user, drawing
// with Mesa's software OpenGL ES into an off-screen buffer
// (docs/THOR_NATIVE.md, "Testing without the Thor"). In place of the app
// (main_android.cpp) it gives the frame code its state (android_host.h) and
// follows a script:
//
//     dqv_test DATA_DIR SCRIPT
//
// DATA_DIR holds dqv.nds (and dqv.sav). SCRIPT lines, one a game frame unless
// said otherwise:
//     keys HEX FRAMES   DS buttons held for FRAMES frames
//     wait FRAMES
//     shot NAME         the picture (NAME.bmp) and the DS's two screens (NAME_ds.bmp);
//                       follow it with "wait 3" (only frames around a shot are drawn)
//     hud NAME          the HD layer's description (NAME.txt)
//     ram NAME          main RAM (NAME.bin)
//     mash HEX COUNT GAP  the buttons pressed COUNT times, 4 frames each, every GAP frames
//     cheats HEX        the cheat switches (play::CHEAT_* bits)
//     light 0|1         gx3d::hd_lighting (the HD-2D lighting)
//     travel N          Zoom destination N (the Travel cheat: town::travel)
//     action N          a cheat action (play::CHEAT_*: 6 night, 4 day; shown from the next map)
//     battle ROW        a battle with that encounter table row's monsters (the hero free in the field)
//     field TYPE        out to a field type (0: the world map)
//     leave             the app is left and then ended for good: the process ends where the game
//                       would wait (ahost::pause_wait), nothing more written
//     block, unblock    dqv.sav cannot be written (a folder in its place), and can again
//     quit
// Progress goes to stderr and DATA_DIR/dqv_log.txt.
#include "pc_host.h"

#include "android_host.h"
#include "gl_present.h"
#include "gx3d.h"
#include "rt.h"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>

#include <sys/stat.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

namespace {
std::string g_dir;
struct Step {
    std::string cmd, arg;
    u32 keys = 0;
    long frames = 0;
};
std::vector<Step> g_script;
size_t g_pos;
long g_left;
u32 g_keys;
std::string g_shot, g_hud_req;
std::string g_hud_desc;
bool g_leave;  // (a `leave` line)
int g_draw = 2;  // frames still to draw each one of
int W = 960, H = 540;  // the output (DQV_TEST_SIZE=WxH; the Thor's top display is 1920x1080)

void load_script(const char* path) {
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        char cmd[32] = "", a[128] = "", b[32] = "";
        if (sscanf(line.c_str(), "%31s %127s %31s", cmd, a, b) < 1 || cmd[0] == '#') continue;
        Step s;
        s.cmd = cmd;
        if (s.cmd == "mash") {  // (as key and wait steps)
            char c[32] = "";
            sscanf(line.c_str(), "%*s %*s %*s %31s", c);
            Step k, w;
            k.cmd = "keys", k.keys = static_cast<u32>(strtoul(a, nullptr, 16)), k.frames = 4;
            w.cmd = "wait", w.frames = atol(c) > 4 ? atol(c) - 4 : 1;
            for (long i = 0; i < atol(b); i++) g_script.push_back(k), g_script.push_back(w);
            continue;
        }
        if (s.cmd == "keys") s.keys = static_cast<u32>(strtoul(a, nullptr, 16)), s.frames = atol(b);
        else if (s.cmd == "wait") s.frames = atol(a);
        else s.arg = a;
        g_script.push_back(s);
    }
}

void write_bmp(const std::string& path, const u8* bgra, int w, int h, bool bottom_up) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return;
    u8 hdr[54] = {'B', 'M'};
    u32 size = 54 + static_cast<u32>(w * h * 4), v = 54;
    memcpy(hdr + 2, &size, 4);
    memcpy(hdr + 10, &v, 4);
    v = 40;
    memcpy(hdr + 14, &v, 4);
    memcpy(hdr + 18, &w, 4);
    s32 nh = bottom_up ? h : -h;
    memcpy(hdr + 22, &nh, 4);
    u16 planes = 1, bpp = 32;
    memcpy(hdr + 26, &planes, 2);
    memcpy(hdr + 28, &bpp, 2);
    fwrite(hdr, 1, 54, f);
    fwrite(bgra, 4, static_cast<size_t>(w) * h, f);
    fclose(f);
}
}  // namespace

namespace ahost {
const std::string& dir() { return g_dir; }
// frames run per frame drawn: the software renderer is slow, so only the frames
// around a shot are drawn (as fast-forward draws every 4th)
int speed_now() { return g_draw > 0 ? 1 : 30; }
bool fast() { return true; }  // (no pacing: as fast as the emulation goes)
float zoom_axis() { return 0; }
bool dof() { return true; }
bool top_map() { return true; }
void stop(const char*) { exit(2); }  // (pc_stop logged why)
bool game_info() { return false; }

// once a game frame: the script's next step
u32 keys() {
    while (g_left == 0) {
        if (g_pos >= g_script.size()) {
            pc_log("script: done at frame %llu", static_cast<unsigned long long>(hw::frames()));
            pc_quit(0);
        }
        const Step& s = g_script[g_pos++];
        if (s.cmd == "keys") g_keys = s.keys, g_left = s.frames;
        else if (s.cmd == "wait") g_keys = 0, g_left = s.frames;
        else if (s.cmd == "shot") g_shot = s.arg, g_draw = 2;
        else if (s.cmd == "hud") g_hud_req = s.arg, g_draw = 2;
        else if (s.cmd == "ram") {
            if (FILE* f = fopen((g_dir + "/" + s.arg + ".bin").c_str(), "wb")) {
                fwrite(pcmem::ptr(pcmem::MAIN), 1, pcmem::MAIN_SIZE, f);
                fclose(f);
            }
        } else if (s.cmd == "cheats") {
            play::set_cheats(static_cast<int>(strtol(s.arg.c_str(), nullptr, 16)));
        } else if (s.cmd == "light") {
            gx3d::hd_lighting = atoi(s.arg.c_str()) != 0;
        } else if (s.cmd == "travel") {
            town::travel(atoi(s.arg.c_str()));
        } else if (s.cmd == "action") {
            play::action(atoi(s.arg.c_str()));
        } else if (s.cmd == "battle") {
            wide::force_battle = atoi(s.arg.c_str());
        } else if (s.cmd == "field") {
            wide::force_field = atoi(s.arg.c_str());
        } else if (s.cmd == "leave") {
            pc_log("script: left at frame %llu", static_cast<unsigned long long>(hw::frames()));
            g_leave = true;
        } else if (s.cmd == "block") {
            rename((g_dir + "/dqv.sav").c_str(), (g_dir + "/dqv.sav.aside").c_str());
            mkdir((g_dir + "/dqv.sav").c_str(), 0777);
        } else if (s.cmd == "unblock") {
            rmdir((g_dir + "/dqv.sav").c_str());
        } else if (s.cmd == "quit") {
            pc_log("script: quit at frame %llu", static_cast<unsigned long long>(hw::frames()));
            pc_quit(0);
        } else {
            pc_log("script: unknown command %s", s.cmd.c_str());
        }
        if (s.cmd != "keys" && s.cmd != "wait") pc_log("script: %s %s at frame %llu", s.cmd.c_str(), s.arg.c_str(),
                                                        static_cast<unsigned long long>(hw::frames()));
    }
    g_left--;
    return g_keys;
}
bool touch(int&, int&) { return false; }
void publish_hud(std::string& desc, const u32*, bool) { g_hud_desc.swap(desc); }
void debug_files() {}
void pause_wait() {
    std::string r = party::take_result();  // (what the app shows as a note)
    if (!r.empty()) pc_log("note: %s", r.c_str());
    if (!g_leave) return;
    pc_log("paused at frame %llu, ended there", static_cast<unsigned long long>(hw::frames()));
    _exit(0);
}
void pin_game_thread() {}
}  // namespace ahost

bool set_cores(u32) { return true; }

// frame_thor.cpp (DQ5_HEADLESS): the output's size, and the frame just drawn
namespace headless {
int width() { return W; }
int height() { return H; }
void after_present(const u32* top, const u32* bottom) {
    if (g_draw > 0) g_draw--;
    if (!g_hud_req.empty()) {
        if (FILE* f = fopen((g_dir + "/" + g_hud_req + ".txt").c_str(), "wb")) {
            fwrite(g_hud_desc.data(), 1, g_hud_desc.size(), f);
            fclose(f);
        }
        g_hud_req.clear();
    }
    if (g_shot.empty()) return;
    static std::vector<u8> px(static_cast<size_t>(W) * H * 4);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    for (size_t i = 0; i < px.size(); i += 4) std::swap(px[i], px[i + 2]);  // BGRA for the file
    write_bmp(g_dir + "/" + g_shot + ".bmp", px.data(), W, H, true);
    static u32 ds[256 * 384];
    memcpy(ds, top, 256 * 192 * 4);
    memcpy(ds + 256 * 192, bottom, 256 * 192 * 4);
    for (u32& c : ds) c = (c & 0xFF00FF00u) | (c >> 16 & 0xFF) | (c & 0xFF) << 16;  // RGBA to the file's BGRA
    write_bmp(g_dir + "/" + g_shot + "_ds.bmp", reinterpret_cast<const u8*>(ds), 256, 384, false);
    pc_log("shot %s: gl error %x", g_shot.c_str(), glGetError());
    g_shot.clear();
}
}  // namespace headless

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: dqv_test DATA_DIR SCRIPT\n");
        return 2;
    }
    g_dir = argv[1];
    if (const char* e = getenv("DQV_TEST_SIZE")) sscanf(e, "%dx%d", &W, &H);
    load_script(argv[2]);
    // an off-screen OpenGL ES 3.2 context (Mesa's surfaceless platform)
    EGLDisplay dpy = eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
    if (dpy == EGL_NO_DISPLAY || !eglInitialize(dpy, nullptr, nullptr)) {
        fprintf(stderr, "no EGL display (%x)\n", eglGetError());
        return 1;
    }
    const EGLint attrs[] = {EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
                            EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
                            EGL_DEPTH_SIZE, 24, EGL_STENCIL_SIZE, 8, EGL_NONE};
    EGLConfig cfg;
    EGLint n = 0;
    if (!eglChooseConfig(dpy, attrs, &cfg, 1, &n) || n < 1) {
        fprintf(stderr, "no EGL config\n");
        return 1;
    }
    eglBindAPI(EGL_OPENGL_ES_API);
    const EGLint ctx_attrs[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 2, EGL_NONE};
    EGLContext ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ctx_attrs);
    const EGLint pb[] = {EGL_WIDTH, W, EGL_HEIGHT, H, EGL_NONE};
    EGLSurface surf = eglCreatePbufferSurface(dpy, cfg, pb);
    if (ctx == EGL_NO_CONTEXT || surf == EGL_NO_SURFACE || !eglMakeCurrent(dpy, surf, surf, ctx)) {
        fprintf(stderr, "no OpenGL ES 3.2 context (%x)\n", eglGetError());
        return 1;
    }
    thor::run(g_dir);
}
