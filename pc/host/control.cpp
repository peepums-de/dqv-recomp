// PC host: a test channel into the running game (debug), so checks need no
// restart: with DQV_CONTROL=1 the game reads data\control.txt (written by a
// test script) a few times a second, runs its lines, deletes it, and writes
// "done <line> @<frame>" for each to data\control_log.txt. Lines:
//   keys HEX FRAMES    hold the DS's buttons (A 1 B 2 Sel 4 Start 8 R 10 L 20
//                      U 40 D 80 R 100 L 200 X 400 Y 800) for FRAMES frames
//   stick X Y FRAMES   the controller's right stick (-1 .. 1, right and up) for FRAMES frames
//   pad HEX FRAMES     the controller's buttons (XInput's bits: A 1000, B 2000, D-pad 1 2 4 8) for FRAMES frames
//   front 1|0|-1       the window in front, another program in front, or as it is
//   wait FRAMES        nothing for FRAMES frames (the next lines wait too)
//   shot NAME          the window's picture to data\NAME.bmp (next frame shown)
//   dsshot NAME        both DS screens as the game draws them to data\NAME.bmp (256x384)
//   screen NAME        open an app screen (settings, book, give, travel, ...)
//   nav LETTERS        on the open screen: U D L R A B, one a tick
//   panel              the Panel key (full, compact, off)
//   light 0|1          the lighting (gx3d::hd_lighting) off or on, until a setting changes
//   water N            the HD water's debug view (gx3d::water_debug; -1: the game's own water, 0: as it is)
//   ids NAME           the next HD frame's batches, each in its own colour, to data\gxids_NAME.* (gx3d::ids_dump)
//   travel N           Zoom destination N (the Travel cheat)
//   action N           a cheat action (play::CHEAT_*: 4 day, 6 night; shown from the next map)
//   give ITEM          one of an item (its number) into the bag
//   menu TYPE          a town menu by its number (hex), as a counter opens it
//   slot TYPE          a slot machine (1-9)
//   press X Y, release the mouse's button at a window pixel (the DS's stylus)
//   warp MAP EXIT      the hero into that map (the Thor's files/warp.txt)
//   script CMD P0 ...  a game script command (number in hex, then its parameters; the Thor's
//                      files/script.txt); lines in a row run in one frame
//   where              the hero's place (fx32 x y z) into the log
//   taps VK N HELD GAP N presses of a keyboard key (virtual-key code, decimal) by the window's
//                      messages, HELD ms each, at uneven moments about GAP ms apart; after each,
//                      an app screen that is open is counted and closed (Escape); the log's "TAPS"
//   key VK down|up|held  one message of a keyboard key (held: Windows's repeat of it)
//   close              the window's close button (altf4: that key)
//   state              what the single keys switch, into the log's "STATE"
//   quit               end the game
#include "pc_control.h"
#include "pc_audio.h"
#include "pc_screens.h"
#include "pc_panel.h"
#include "pc_video.h"

#include "dqv_eur.h"
#include "gx3d.h"
#include "rt.h"
#include "version.h"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <string>

namespace pccontrol {
namespace {
bool g_on;
std::deque<std::string> g_lines;
u32 g_keys;
long g_hold, g_wait;
float g_stick_x, g_stick_y;
long g_stick;  // frames left of them
u32 g_pad;
long g_pad_left;
u64 g_frame;
int g_poll;

std::wstring path(const wchar_t* name) { return pc_data_dir() + L"\\" + name; }

struct Taps {
    int vk, count, held, gap;
};
DWORD WINAPI tap_keys(void* p) {
    const Taps t = *static_cast<Taps*>(p);
    HWND w = static_cast<HWND>(pcvideo::window());
    srand(GetTickCount());
    int opened = 0;
    auto press = [&](int vk, int ms) {
        PostMessageW(w, WM_KEYDOWN, vk, 1);
        Sleep(ms);
        PostMessageW(w, WM_KEYUP, vk, 0xC0000001);
    };
    for (int i = 0; i < t.count; i++) {
        Sleep(t.gap + rand() % 40);
        for (volatile int spin = rand() * 8; spin > 0; spin = spin - 1) {}  // (anywhere in a frame)
        press(t.vk, t.held);
        Sleep(150);
        if (pcscreens::active()) {
            opened++;
            press(VK_ESCAPE, 20);
            Sleep(80);
        }
    }
    pc_log("TAPS vk %d held %d ms: %d presses, a screen open after %d", t.vk, t.held, t.count, opened);
    return 0;
}

void log_done(const std::string& line) {
    FILE* f = _wfopen(path(L"control_log.txt").c_str(), L"a");
    if (!f) return;
    fprintf(f, "done %s @%llu\n", line.c_str(), static_cast<unsigned long long>(g_frame));
    fclose(f);
}

void read_file() {
    std::wstring p = path(L"control.txt");
    if (GetFileAttributesW(p.c_str()) == INVALID_FILE_ATTRIBUTES) return;
    FILE* f = _wfopen(p.c_str(), L"r");
    if (!f) return;
    char buf[512];
    while (fgets(buf, sizeof(buf), f)) {
        std::string s = buf;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ')) s.pop_back();
        if (!s.empty()) g_lines.push_back(s);
    }
    fclose(f);
    DeleteFileW(p.c_str());
}

// the next lines, until one takes frames (keys, wait)
void run_lines() {
    while (!g_lines.empty() && g_hold <= 0 && g_wait <= 0) {
        std::string line = g_lines.front();
        g_lines.pop_front();
        std::string cmd = line.substr(0, line.find(' ')), arg = line.find(' ') == std::string::npos ? "" : line.substr(line.find(' ') + 1);
        if (cmd == "keys") {
            g_keys = static_cast<u32>(strtoul(arg.c_str(), nullptr, 16));
            size_t sp = arg.find(' ');
            g_hold = sp == std::string::npos ? 1 : atol(arg.c_str() + sp + 1);
        } else if (cmd == "stick") {
            g_stick = 0;
            sscanf(arg.c_str(), "%f %f %ld", &g_stick_x, &g_stick_y, &g_stick);
            g_wait = g_stick;
        } else if (cmd == "pad") {
            g_pad_left = 0;
            sscanf(arg.c_str(), "%x %ld", &g_pad, &g_pad_left);
            g_wait = g_pad_left;
        } else if (cmd == "front") {
            pcvideo::test_front(atoi(arg.c_str()));
        } else if (cmd == "wait") {
            g_wait = atol(arg.c_str());
        } else if (cmd == "shot") {
            pcvideo::shot_window(path((std::wstring(arg.begin(), arg.end()) + L".bmp").c_str()));
        } else if (cmd == "dsshot") {
            pcframe::shot_ds(path((std::wstring(arg.begin(), arg.end()) + L".bmp").c_str()));
        } else if (cmd == "screen") {
            pcscreens::debug_open(arg);
        } else if (cmd == "nav") {
            pcscreens::debug_nav(arg);
        } else if (cmd == "key") {
            int vk = 0;
            char what[8] = "";
            sscanf(arg.c_str(), "%d %7s", &vk, what);
            const bool up = strcmp(what, "up") == 0, held = strcmp(what, "held") == 0;
            PostMessageW(static_cast<HWND>(pcvideo::window()), up ? WM_KEYUP : WM_KEYDOWN, vk, up ? 0xC0000001 : held ? 0x40000001 : 1);
        } else if (cmd == "close") {
            PostMessageW(static_cast<HWND>(pcvideo::window()), WM_SYSCOMMAND, SC_CLOSE, 0);
        } else if (cmd == "altf4") {
            PostMessageW(static_cast<HWND>(pcvideo::window()), WM_SYSKEYDOWN, VK_F4, 0x20000001);
        } else if (cmd == "state") {
            pc_log("STATE screen %d, panel %d, fast %d, display mode %d, in front %d, muted %d", pcscreens::active(), pcpanel::visible(),
                   sound::fast ? 1 : 0, pcvideo::display().mode, pcvideo::in_front(), pcaudio::muted());
        } else if (cmd == "taps") {
            static Taps t;
            t = {VK_ESCAPE, 1, 60, 200};
            sscanf(arg.c_str(), "%d %d %d %d", &t.vk, &t.count, &t.held, &t.gap);
            CloseHandle(CreateThread(nullptr, 0, tap_keys, &t, 0, nullptr));
        } else if (cmd == "panel") {
            pcpanel::toggle();
        } else if (cmd == "light") {
            gx3d::hd_lighting = atoi(arg.c_str()) != 0;
        } else if (cmd == "water") {
            gx3d::water_debug = atoi(arg.c_str());
        } else if (cmd == "ids") {
            gx3d::ids_dump = "data/gxids_" + arg;
        } else if (cmd == "travel") {
            town::travel(atoi(arg.c_str()));
        } else if (cmd == "field") {  // out of this town to the world map (the Thor's files/field.txt)
            wide::force_field = atoi(arg.c_str());
        } else if (cmd == "battle") {  // an encounter table row, fought next frame in the field
            wide::force_battle = atoi(arg.c_str());
        } else if (cmd == "mgcmd") {  // mgcmd P0 [P1]
            int a = 0, b = 0;
            sscanf(arg.c_str(), "%d %d", &a, &b);
            town::minigame_cmd(a, b);
        } else if (cmd == "press" || cmd == "release") {  // press X Y, release: the mouse's button at a window pixel
            int x = 0, y = 0;
            sscanf(arg.c_str(), "%d %d", &x, &y);
            PostMessageW(static_cast<HWND>(pcvideo::window()), cmd == "press" ? WM_LBUTTONDOWN : WM_LBUTTONUP, MK_LBUTTON,
                         MAKELPARAM(x, y));
        } else if (cmd == "menu") {  // menu TYPE (hex): a town menu (MaterielMenu_WINDOW_MANAGER's types), as a counter opens it
            mem::at<s32>(0x020d9af0 + 0x8) = static_cast<s32>(strtol(arg.c_str(), nullptr, 16));
            mem::at<s32>(0x020d9af0 + dqv::SHOPCTRL_STATE) = 7;
        } else if (cmd == "where") {
            const u32 pos = dqv::g_cmnPartyInfo + 0x60;  // position_
            rt_log("control: where %d %d %d", mem::at<s32>(pos), mem::at<s32>(pos + 4), mem::at<s32>(pos + 8));
        } else if (cmd == "slot") {  // slot TYPE (1-4: 1 token, 5-8: 10, 9: 100)
            town::slot_cmd(atoi(arg.c_str()));
        } else if (cmd == "part") {  // part ADDRESS (hex): a DqvGlobal part-start function
            town::start_part(static_cast<u32>(strtoul(arg.c_str(), nullptr, 16)));
        } else if (cmd == "warp") {  // warp MAP [EXIT]
            int m = 0, e = 0;
            sscanf(arg.c_str(), "%d %d", &m, &e);
            town::warp(m, e);
        } else if (cmd == "script") {  // script CMD [P0 P1 ...]: a script command (hex number, C numbers)
            std::vector<s32> w;
            const char* s = arg.c_str();
            for (char* e = nullptr;; s = e) {
                long v = strtol(s, &e, w.empty() ? 16 : 0);
                if (e == s) break;
                w.push_back(static_cast<s32>(v));
            }
            if (!w.empty()) town::script_cmds({w});
        } else if (cmd == "give") {  // give ITEM: one into the bag (the Give items cheat)
            party::give(atoi(arg.c_str()), 1);
        } else if (cmd == "action") {
            play::action(atoi(arg.c_str()));
        } else if (cmd == "quit") {
            log_done(line);
            pc_quit(0);
        }
        log_done(line);
    }
}
}  // namespace

void init() {
    g_on = test_env("DQV_CONTROL") != nullptr;
    if (g_on) DeleteFileW(path(L"control.txt").c_str());
}

u32 frame(u64 frame) {
    if (!g_on) return 0;
    g_frame = frame;
    if (++g_poll % 10 == 0) read_file();
    if (g_hold > 0 && --g_hold == 0) g_keys = 0;
    if (g_wait > 0) g_wait--;
    run_lines();
    return g_hold > 0 ? g_keys : 0;
}

void pad(u32* buttons) {
    if (!g_on || g_pad_left <= 0) return;
    g_pad_left--;
    *buttons |= g_pad;
}

void stick(float* x, float* y) {
    if (!g_on || g_stick <= 0) return;
    g_stick--;
    *x = g_stick_x, *y = g_stick_y;
}

void idle() {  // (a tick: 1/60 s, as a frame)
    if (!g_on) return;
    if (++g_poll % 10 == 0) read_file();
    if (g_hold > 0 && --g_hold == 0) g_keys = 0;
    if (g_wait > 0) g_wait--;
    run_lines();
}

}  // namespace pccontrol
