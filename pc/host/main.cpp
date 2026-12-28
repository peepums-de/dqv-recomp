// PC host: entry point. Reserves the DS's address ranges, maps the ROM,
// sets up the game's modules and runs the game's main on this thread (a
// fiber; the game's other threads are fibers too). See docs/PC.md.
//   dqv.exe [--rom FILE] [--data DIR]
// Without --rom, the launcher comes first (pc_launcher.h).
#include "pc_host.h"
#include "pc_launcher.h"
#include "pc_video.h"
#include "pc_audio.h"
#include "pc_input.h"
#include "pc_settings.h"
#include "pc_apply.h"
#include "pc_ra.h"
#include "pc_control.h"
#include "pc_update.h"
#include "pc_text.h"
#include "version.h"

#include <windows.h>
#include <shellapi.h>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <string>

void dq_game_main();

namespace {
FILE* g_log;
std::wstring g_data;
HANDLE g_main_thread;
volatile LONG g_frames;

void vlog(const char* prefix, const char* fmt, va_list ap) {
    char buf[2048];
    vsnprintf(buf, sizeof(buf), fmt, ap);
    fprintf(stderr, "%s%s\n", prefix, buf);
    if (g_log) {
        fprintf(g_log, "%s%s\n", prefix, buf);
        fflush(g_log);
    }
}

void dump_context(const CONTEXT& c, const char* why) {
    pc_log("%s: eip %08lx esp %08lx ebp %08lx eax %08lx ecx %08lx edx %08lx", why, c.Eip, c.Esp, c.Ebp, c.Eax, c.Ecx, c.Edx);
    // the frame pointer chain (tools/pc_sym.py names them)
    std::string chain;
    u32 bp = c.Ebp;
    MEMORY_BASIC_INFORMATION mb;
    for (int i = 0; i < 40 && bp; i++) {
        if (!VirtualQuery(reinterpret_cast<void*>(static_cast<uintptr_t>(bp)), &mb, sizeof(mb)) || mb.State != MEM_COMMIT) break;
        const u32* f = reinterpret_cast<const u32*>(static_cast<uintptr_t>(bp));
        char b[16];
        snprintf(b, sizeof(b), " %08x", f[1]);
        chain += b;
        if (f[0] <= bp) break;
        bp = f[0];
    }
    pc_log("  frames:%s", chain.c_str());
    // the return addresses on the stack that point into the exe (symbolize with llvm-symbolizer)
    std::string calls;
    const u32* sp = reinterpret_cast<const u32*>(static_cast<uintptr_t>(c.Esp));
    MEMORY_BASIC_INFORMATION mi;
    for (int i = 0, n = 0; i < 4096 && n < 24; i++) {
        if (!VirtualQuery(sp + i, &mi, sizeof(mi)) || mi.State != MEM_COMMIT) break;
        u32 v = sp[i];
        if (v >= 0x10001000 && v < 0x11000000) {
            char b[16];
            snprintf(b, sizeof(b), " %08x", v);
            calls += b;
            n++;
        }
    }
    pc_log("  stack:%s", calls.c_str());
}

// The DS's division routines (_s32_div_f, _u32_div_f) divide by zero without
// a fault: the quotient is the dividend, the remainder 0; so does INT_MIN / -1.
// x86's div and idiv trap there: give the game the DS's result and go on.
// (32-bit div and idiv, F7 /6 and /7; anything else still crashes.)
LONG WINAPI on_divide(EXCEPTION_POINTERS* e) {
    DWORD code = e->ExceptionRecord->ExceptionCode;
    if (code != EXCEPTION_INT_DIVIDE_BY_ZERO && code != EXCEPTION_INT_OVERFLOW) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT& c = *e->ContextRecord;
    const u8* p = reinterpret_cast<const u8*>(static_cast<uintptr_t>(c.Eip));
    u32 len = 0;
    while (len < 4 && (p[len] == 0x26 || p[len] == 0x2E || p[len] == 0x36 || p[len] == 0x3E || p[len] == 0x64 || p[len] == 0x65))
        len++;  // segment prefixes
    if (p[len] != 0xF7) return EXCEPTION_CONTINUE_SEARCH;
    u8 modrm = p[len + 1], mod = modrm >> 6, reg = (modrm >> 3) & 7, rm = modrm & 7;
    if (reg != 6 && reg != 7) return EXCEPTION_CONTINUE_SEARCH;
    len += 2;
    if (mod != 3) {
        if (rm == 4) {
            u8 sib = p[len++];
            if (mod == 0 && (sib & 7) == 5) len += 4;
        } else if (mod == 0 && rm == 5) {
            len += 4;
        }
        len += mod == 1 ? 1 : mod == 2 ? 4 : 0;
    }
    static int logged;
    if (logged++ < 16) pc_log("division %s at %08lx: the DS's result", code == EXCEPTION_INT_OVERFLOW ? "overflow" : "by zero", c.Eip);
    c.Edx = 0;  // the remainder; the quotient (eax) is the dividend
    c.Eip += len;
    return EXCEPTION_CONTINUE_EXECUTION;
}

LONG WINAPI on_crash(EXCEPTION_POINTERS* e) {
    pc_log("crash: exception %08lx at %p (address %p)", e->ExceptionRecord->ExceptionCode,
           e->ExceptionRecord->ExceptionAddress,
           e->ExceptionRecord->NumberParameters > 1 ? reinterpret_cast<void*>(e->ExceptionRecord->ExceptionInformation[1]) : nullptr);
    dump_context(*e->ContextRecord, "crash");
    if (g_log) fflush(g_log);
    TerminateProcess(GetCurrentProcess(), PC_EXIT_CRASH);  // (the outer process says so: wmain)
    return EXCEPTION_EXECUTE_HANDLER;
}

// Reports where the game is when no frame came for a while
DWORD WINAPI watchdog(void*) {
    LONG last = -1;
    int still = 0;
    for (;;) {
        Sleep(1000);
        LONG f = g_frames;
        if (f == last) {
            if (++still == 3) {
                SuspendThread(g_main_thread);
                CONTEXT c = {};
                c.ContextFlags = CONTEXT_FULL;
                GetThreadContext(g_main_thread, &c);
                dump_context(c, "no frame for 3 s");
                ResumeThread(g_main_thread);
            }
        } else {
            still = 0;
        }
        last = f;
    }
}

void* g_host_fiber;
void WINAPI game_fiber(void*) {
    dq_game_main();
    pc_log("the game's main returned");
    SwitchToFiber(g_host_fiber);
}

std::wstring exe_dir() {
    wchar_t p[MAX_PATH];
    GetModuleFileNameW(nullptr, p, MAX_PATH);
    std::wstring s = p;
    return s.substr(0, s.find_last_of(L"\\/"));
}

bool is_file(const std::wstring& path) {
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
bool is_dir(const std::wstring& path) {
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

// The data folder (the ROM, the save, settings, the log; docs/PC.md):
// %LOCALAPPDATA%\DQV Recompiled, which every user can write (Program Files
// cannot be written); data\ next to the exe when portable.txt is there (the
// zip version, and test builds: tools/configure_pc.py writes one)
std::wstring data_folder() {
    const std::wstring exe = exe_dir();
    if (is_file(exe + L"\\portable.txt")) return exe + L"\\data";
    wchar_t local[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH);
    if (n == 0 || n >= MAX_PATH || !is_dir(local)) return exe + L"\\data";
    return std::wstring(local) + L"\\DQV Recompiled";
}

// An older version kept its data in data\ next to the exe: moved over on the
// first start, unless the new folder has a ROM or a save already (then both
// stay as they are)
void move_old_data(const std::wstring& to) {
    const std::wstring from = exe_dir() + L"\\data";
    if (to == from || !is_dir(from) || is_file(to + L"\\dqv.nds") || is_file(to + L"\\dqv.sav")) return;
    if (!is_file(from + L"\\dqv.nds") && !is_file(from + L"\\dqv.sav")) return;
    RemoveDirectoryW(to.c_str());  // (an empty one only)
    if (!is_dir(to) && MoveFileExW(from.c_str(), to.c_str(), 0)) return;
    // another drive, or the folder has files already: the shell moves what is in it
    CreateDirectoryW(to.c_str(), nullptr);
    std::wstring src = from + L"\\*", dst = to;
    src.push_back(L'\0');
    dst.push_back(L'\0');
    SHFILEOPSTRUCTW op = {};
    op.wFunc = FO_MOVE;
    op.pFrom = src.c_str();
    op.pTo = dst.c_str();
    op.fFlags = FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR | FOF_NOERRORUI | FOF_SILENT;
    if (SHFileOperationW(&op) == 0) RemoveDirectoryW(from.c_str());
}

}  // namespace

void pc_log(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vlog("", fmt, ap);
    va_end(ap);
}

void pc_fatal(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vlog("FATAL: ", fmt, ap);
    va_end(ap);
    CONTEXT c = {};
    RtlCaptureContext(&c);
    dump_context(c, "fatal");
    char buf[512];
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    // (no box under the test channel: test runs do not wait on a dialog)
    if (!test_env("DQV_CONTROL")) {
        const std::wstring m = L"Dragon Quest V Recompiled had to stop:\n\n" + pctext::W(buf) +
                               L"\n\nThe details are in dqv_log.txt in this folder:\n" + g_data;
        MessageBoxW(nullptr, m.c_str(), L"Dragon Quest V Recompiled", MB_ICONERROR);
    }
    ExitProcess(2);
}

void pc_stop(const char* why) { pc_fatal("%s", why); }

std::wstring pc_data_dir() { return g_data; }

void pc_frame_done() { InterlockedIncrement(&g_frames); }

extern "C" void pc_not_ported(const char* name, unsigned addr) {
    pc_fatal("not ported: %s (retail %08x)", name, addr);
}

// Windows maps files into a new process's low addresses before main runs;
// the game process is this exe started again, suspended, with the DS's
// ranges reserved in it before it runs
int run_child() {
    wchar_t* cmd = GetCommandLineW();
    std::wstring line = cmd;
    SetEnvironmentVariableW(L"DQV_GAME_PROCESS", L"1");
    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};
    if (!CreateProcessW(nullptr, &line[0], nullptr, nullptr, TRUE, CREATE_SUSPENDED, nullptr, nullptr, &si, &pi)) return -1;
    if (!pcmem::reserve_in(pi.hProcess)) {
        TerminateProcess(pi.hProcess, 1);
        return -2;
    }
    ResumeThread(pi.hThread);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    return static_cast<int>(code);
}

int wmain(int argc, wchar_t** argv) {
    if (!GetEnvironmentVariableW(L"DQV_GAME_PROCESS", nullptr, 0)) {
        // the setup (launcher.cpp): builds dqv.nds in the data folder from the
        // owner's ROM, imports a save; skipped while the ROM is built and
        // checked, unless Shift is held. --rom FILE skips it (development)
        bool rom_given = false, data_given = false;
        std::wstring data = data_folder();
        for (int i = 1; i < argc; i++) {
            std::wstring a = argv[i];
            if (a == L"--rom" && i + 1 < argc) rom_given = true, i++;
            else if (a == L"--data" && i + 1 < argc) data = argv[++i], data_given = true;
        }
        pcupdate::clean_up();
        if (!data_given) move_old_data(data);
        if (!rom_given && !launcher_run(data, (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0)) return 0;
        for (;;) {
            int r = run_child();
            if (r == PC_EXIT_RESTART) continue;  // the game asked to be switched off and on (the Thor app's restart)
            if (r == PC_EXIT_SETUP) {             // Settings > General > Run the setup again
                if (!launcher_run(data, true)) return 0;
                continue;
            }
            if (r == PC_EXIT_UPDATE) {            // a downloaded update, ready (update.cpp)
                std::string why;
                if (pcupdate::apply(data, why)) return 0;  // the new version is running
                const std::wstring m = L"The update could not be installed. " + pctext::W(why) +
                                       L"\n\nNothing was changed: the game starts again as it was. You can also download the new "
                                       L"version from github.com/peepums-de/dqv-recomp/releases.";
                MessageBoxW(nullptr, m.c_str(), L"Dragon Quest V Recompiled", MB_OK | MB_ICONWARNING);
                continue;
            }
            if (r == PC_EXIT_CRASH) {
                const std::wstring m =
                    L"Dragon Quest V Recompiled stopped because of an error.\n\n"
                    L"Your last save is kept. To report the problem, start the game again and choose "
                    L"Settings > General > Copy a bug report, or send the file dqv_log_previous.txt from this folder:\n\n" +
                    data;
                MessageBoxW(nullptr, m.c_str(), L"Dragon Quest V Recompiled", MB_OK | MB_ICONERROR);
            }
            if (r >= 0) return r;
            break;
        }
    }
    // the DS's addresses first, before anything else takes them
    if (!pcmem::reserve()) {
        MessageBoxA(nullptr, "Could not reserve the game's memory addresses.", "Dragon Quest V Recompiled", MB_ICONERROR);
        return 1;
    }
    std::wstring rom;
    g_data = data_folder();
    for (int i = 1; i < argc; i++) {
        std::wstring a = argv[i];
        if (a == L"--rom" && i + 1 < argc) rom = argv[++i];
        else if (a == L"--data" && i + 1 < argc) g_data = argv[++i];
    }
    CreateDirectoryW(g_data.c_str(), nullptr);
    // the last run's log kept (a crash's, for the bug report)
    const std::wstring log = g_data + L"\\dqv_log.txt";
    MoveFileExW(log.c_str(), (g_data + L"\\dqv_log_previous.txt").c_str(), MOVEFILE_REPLACE_EXISTING);
    g_log = _wfopen(log.c_str(), L"w");
    pc_log("Dragon Quest V Recompiled %s", DQV_VERSION_TEXT);
    pc_log("data folder: %s", pctext::U8(g_data).c_str());
    SetUnhandledExceptionFilter(on_crash);
    AddVectoredExceptionHandler(1, on_divide);
    // the game before background work (a media server's transcoding, a build):
    // a frame late is a stutter and a gap in the sound
    SetPriorityClass(GetCurrentProcess(), ABOVE_NORMAL_PRIORITY_CLASS);
    if (rom.empty()) rom = g_data + L"\\dqv.nds";

    std::string err;
    if (!pcrom::open(rom, err)) pc_fatal("%s", err.c_str());
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_main_thread, 0, FALSE,
                    DUPLICATE_SAME_ACCESS);
    CreateThread(nullptr, 0, watchdog, nullptr, 0, nullptr);

    pccpu::init();
    pcsettings::load(g_data);
    pcarm7::load_save();  // (before the window: a message is not under a full screen)
    if (!pcvideo::init()) pc_fatal("could not open the window");
    pcapply::settings();
    pcinput::init();
    pcarm7::init();
    pcaudio::init();
    pcra::start();
    pcupdate::start();
    pccontrol::init();
    if (!pcmod::boot(err)) pc_fatal("%s", err.c_str());
    pc_log("booted; the game's main");
    // the game's main on a fiber with a large stack (the thread's own is small,
    // so that it stays clear of the DS's addresses)
    g_host_fiber = GetCurrentFiber();
    void* game = CreateFiberEx(256 * 1024, 16 * 1024 * 1024, FIBER_FLAG_FLOAT_SWITCH, game_fiber, nullptr);
    SwitchToFiber(game);
    return 0;
}
