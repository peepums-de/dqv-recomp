// The Thor's native build: the game thread. The game itself is compiled from
// the decompiled source into this library (docs/THOR_NATIVE.md); the DS's
// hardware is the Windows build's layer (pc/host: cpu, arm7, vram, ds2d, gx,
// modules, rom) with this folder's Android parts (plat_posix.cpp, the frame
// in frame_thor.cpp).
#include "pc_host.h"
#include "pc_plat.h"

#include "android_host.h"
#include "gl_present.h"
#include "rt.h"

#ifdef __ANDROID__
#include <android/log.h>
#endif

#include <csignal>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void dq_game_main();  // the game's main (src/main/main.cpp, renamed by pc/include/pc_prefix.h)

namespace {
std::wstring g_data;
FILE* g_log;

void vlog(bool fatal, const char* fmt, va_list ap) {
    char buf[2048];
    vsnprintf(buf, sizeof(buf), fmt, ap);
#ifdef __ANDROID__
    __android_log_write(fatal ? ANDROID_LOG_FATAL : ANDROID_LOG_INFO, "DQ5", buf);
#else
    fprintf(stderr, "%s%s\n", fatal ? "FATAL: " : "", buf);
#endif
    if (g_log) {
        fprintf(g_log, "%s%s\n", fatal ? "FATAL: " : "", buf);
        fflush(g_log);
    }
}

void game_fiber(void*) {
    dq_game_main();
    pc_fatal("the game's main returned");
}
}  // namespace

void pc_log(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vlog(false, fmt, ap);
    va_end(ap);
}

void pc_fatal(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vlog(true, fmt, ap);
    va_end(ap);
    abort();
}

// (the app shows it and ends the game: MainActivity.stopMessage)
void pc_stop(const char* why) {
    pc_log("stopped: %s", why);
    ahost::stop(why);
}

std::wstring pc_data_dir() { return g_data; }
void pc_frame_done() {}

extern "C" void pc_not_ported(const char* name, unsigned addr) { pc_fatal("not ported: %s (retail %08x)", name, addr); }

namespace thor {
void frame_init();  // frame_thor.cpp

void run(const std::string& dir) {
    for (char c : dir) g_data += static_cast<wchar_t>(static_cast<unsigned char>(c));
    // the log of this run, beside the save (the system log has it too); the
    // run before's kept as dqv_log_previous.txt (a crash's log survives the
    // next start: Settings > General > Copy a bug report sends both)
    rename((dir + "/dqv_log.txt").c_str(), (dir + "/dqv_log_previous.txt").c_str());
    g_log = fopen((dir + "/dqv_log.txt").c_str(), "w");
    pc_log("native build: the game from the decompiled source (no emulator)");
    ahost::pin_game_thread();
    if (!pcmem::reserve())
        pc_stop("Android has put something of its own at a memory address the game needs. "
                "Restart your device, then start the game again: Android picks new addresses at each restart.");
    std::string err;
    // the retail ROM: the game's files (the game's code is this library)
    if (!pcrom::open(g_data + L"/dqv.nds", err)) pc_fatal("%s", err.c_str());
    pccpu::init();
    pcarm7::load_save();
    if (!glp::init())
        pc_stop("The game needs OpenGL ES 3.2, and this device's graphics do not offer it. A system update may help; "
                "without one the game cannot run on this device.");
    frame_init();
    // the save as it was before this build first ran, kept once beside it
    {
        std::vector<u8> sav;
        FILE* kept = fopen((dir + "/dqv.sav.before_native").c_str(), "rb");
        if (kept) fclose(kept);
        else if (pcplat::read_file(g_data + L"/dqv.sav", sav) && !sav.empty() &&
                 pcplat::write_file(g_data + L"/dqv.sav.before_native", sav))
            pc_log("save: a copy kept as dqv.sav.before_native");
    }
    pcarm7::init();
    if (!pcmod::boot(err)) pc_fatal("%s", err.c_str());
    pc_log("booted; the game's main");
    // the game's main on a fiber with a large stack of its own
    void* game = pcplat::fiber_create(16 * 1024 * 1024, game_fiber, nullptr);
    pcplat::fiber_switch(game);
    pc_fatal("the game's fiber came back");
}
}  // namespace thor
