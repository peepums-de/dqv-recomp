// PC host: the game's window (Win32): in a window, borderless or exclusive
// full screen (Settings > Display; F11 or Alt+Enter switch), its picture
// (present.cpp) and the keyboard's and mouse's messages.
#include "pc_video.h"
#include "pc_gl.h"
#include "pc_present.h"
#include "pc_3d.h"
#include "pc_audio.h"
#include "pc_input.h"
#include "pc_screens.h"
#include "pc_panel.h"
#include "pc_settings.h"
#include "pc_sony.h"
#include "pc_text.h"

#include "rt.h"
#include "version.h"

#include <windows.h>
#include <windowsx.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace pcvideo {
namespace {
HWND g_wnd;
bool g_closed;
bool g_pen;
int g_px, g_py;
std::wstring g_shot;  // the next picture to this file

// ---- how it is shown: a window, borderless (a window as large as the screen),
// exclusive (the screen's resolution changed while the game is in front)
Display g_d;
int g_last_full = BORDERLESS;  // what F11 and Alt+Enter go to
bool g_applying;               // the window is being changed here, not by the player
bool g_shown;
bool g_unsaved;                // the player moved or resized the window (saved a moment later)
u64 g_unsaved_at;
std::wstring g_taken;          // the screen whose resolution is the game's now
RECT g_place;                  // where the window was before full screen
bool g_placed;
bool g_hurry;
bool g_sync;                   // V-sync wanted and the screen fast enough for it
constexpr UINT WM_SHOW_AGAIN = WM_APP + 1;  // the display as g_d says, once the message under way is done

// test runs: the window far off the desktop, never in front (DQV_OFFSCREEN=1)
bool off_screen() {
    static const bool s_off = test_env("DQV_OFFSCREEN") != nullptr;
    return s_off;
}
constexpr int OFF_X = -20000;

struct ScreenAt {
    std::wstring name;
    RECT all, work;
    bool main;
};
BOOL CALLBACK add_screen(HMONITOR m, HDC, LPRECT, LPARAM out) {
    MONITORINFOEXW mi = {};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(m, &mi))
        reinterpret_cast<std::vector<ScreenAt>*>(out)->push_back(
            {mi.szDevice, mi.rcMonitor, mi.rcWork, (mi.dwFlags & MONITORINFOF_PRIMARY) != 0});
    return TRUE;
}
std::vector<ScreenAt> screens_now() {
    std::vector<ScreenAt> v;
    EnumDisplayMonitors(nullptr, nullptr, add_screen, reinterpret_cast<LPARAM>(&v));
    std::stable_sort(v.begin(), v.end(), [](const ScreenAt& a, const ScreenAt& b) { return a.main > b.main; });
    if (v.empty()) v.push_back({L"", {0, 0, 1280, 720}, {0, 0, 1280, 720}, true});
    return v;
}
// the screen by its name; one that is gone: the main one
ScreenAt screen_at(const std::wstring& name) {
    std::vector<ScreenAt> v = screens_now();
    for (const ScreenAt& s : v)
        if (s.name == name) return s;
    return v[0];
}
std::wstring screen_of_window() {
    MONITORINFOEXW mi = {};
    mi.cbSize = sizeof(mi);
    if (off_screen() || !GetMonitorInfoW(MonitorFromWindow(g_wnd, MONITOR_DEFAULTTONEAREST), &mi)) return g_d.screen;
    return mi.szDevice;
}

const wchar_t* device(const std::wstring& screen) { return screen.empty() ? nullptr : screen.c_str(); }

// a picture mode of the screen's: its colours in 32 bits, whole pictures (not every other line)
bool usable(const DEVMODEW& m) {
    return m.dmBitsPerPel == 32 && !(m.dmDisplayFlags & DM_INTERLACED) && m.dmPelsWidth >= 800 && m.dmPelsHeight >= 600;
}

void give_back() {  // the desktop's own resolution again
    if (g_taken.empty()) return;
    ChangeDisplaySettingsExW(g_taken.c_str(), nullptr, nullptr, 0, nullptr);
    g_taken.clear();
}

// the screen at that resolution, at the desktop's refresh rate or else the fastest it has there
bool take(const std::wstring& screen, Size s) {
    DEVMODEW desk = {}, best = {}, m = {};
    desk.dmSize = m.dmSize = sizeof(DEVMODEW);
    EnumDisplaySettingsExW(device(screen), ENUM_REGISTRY_SETTINGS, &desk, 0);
    for (DWORD i = 0; EnumDisplaySettingsExW(device(screen), i, &m, 0); i++) {
        if (!usable(m) || static_cast<int>(m.dmPelsWidth) != s.w || static_cast<int>(m.dmPelsHeight) != s.h) continue;
        if (best.dmPelsWidth && best.dmDisplayFrequency == desk.dmDisplayFrequency) break;
        if (!best.dmPelsWidth || m.dmDisplayFrequency == desk.dmDisplayFrequency ||
            m.dmDisplayFrequency > best.dmDisplayFrequency)
            best = m;
    }
    if (!best.dmPelsWidth) return false;
    best.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT | DM_BITSPERPEL | DM_DISPLAYFREQUENCY;
    LONG r = ChangeDisplaySettingsExW(device(screen), &best, nullptr, CDS_FULLSCREEN, nullptr);
    pc_log("display: %dx%d at %lu Hz: %s", s.w, s.h, best.dmDisplayFrequency, r == DISP_CHANGE_SUCCESSFUL ? "taken" : "refused");
    if (r != DISP_CHANGE_SUCCESSFUL) return false;
    g_taken = screen;
    return true;
}

// the window outside a picture of w x h, measured (its frame's width depends on the screen's scale)
void client_size(int x, int y, Size s) {
    SetWindowPos(g_wnd, nullptr, x, y, s.w, s.h, SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    RECT c;
    GetClientRect(g_wnd, &c);
    SetWindowPos(g_wnd, nullptr, x, y, s.w + (s.w - c.right), s.h + (s.h - c.bottom), SWP_NOZORDER | SWP_NOACTIVATE);
}

// the display as `d` says; false: the screen refused the resolution (then nothing is changed)
bool apply(Display d) {
    const ScreenAt was = screen_at(g_d.screen);
    ScreenAt s = screen_at(d.screen);
    d.screen = s.name;
    g_applying = true;
    if (g_shown && g_d.mode == WINDOWED && d.mode != WINDOWED) {  // where the window goes back to
        WINDOWPLACEMENT p = {};
        p.length = sizeof(p);
        GetWindowPlacement(g_wnd, &p);
        const int dx = was.work.left - was.all.left, dy = was.work.top - was.all.top;  // (its rectangle leaves the taskbar out)
        g_place = p.rcNormalPosition;
        OffsetRect(&g_place, dx, dy);
        g_placed = true;
    }
    if (d.mode == EXCLUSIVE) {
        const Size want = d.full.w > 0 ? d.full : desktop_size(d.screen);
        if (!off_screen()) {
            if (g_taken != d.screen) give_back();
            if (!take(d.screen, want)) {
                if (g_d.mode != EXCLUSIVE) give_back();
                g_applying = false;
                return false;
            }
            s = screen_at(d.screen);
        } else {
            s.all.right = s.all.left + want.w, s.all.bottom = s.all.top + want.h;
        }
    } else {
        give_back();
        s = screen_at(d.screen);
    }
    if (IsIconic(g_wnd) || IsZoomed(g_wnd)) ShowWindow(g_wnd, SW_SHOWNOACTIVATE);
    if (d.mode == WINDOWED) {
        SetWindowLongW(g_wnd, GWL_STYLE, WS_OVERLAPPEDWINDOW | (g_shown ? WS_VISIBLE : 0));
        if (d.window.w <= 0 || d.window.h <= 0) {  // (the first start: about 1280 x 720 at the screen's scale)
            HDC dc = GetDC(g_wnd);
            const int wide = MulDiv(1280, GetDeviceCaps(dc, LOGPIXELSX), 96);
            ReleaseDC(g_wnd, dc);
            d.window = {1280, 720};
            for (const Size& z : sizes(WINDOWED, d.screen))
                if (z.w <= wide && z.w * 9 / 16 == z.h) d.window = z;
        }
        const RECT& k = s.work;
        RECT now;
        GetWindowRect(g_wnd, &now);
        int x = now.left, y = now.top;
        if (g_shown && g_d.mode != WINDOWED && g_placed && was.name == s.name) x = g_place.left, y = g_place.top;
        const bool centre = !g_shown || was.name != s.name || (g_d.mode != WINDOWED && !g_placed);
        client_size(off_screen() ? OFF_X : x, off_screen() ? 0 : y, d.window);
        GetWindowRect(g_wnd, &now);
        const int w = now.right - now.left, h = now.bottom - now.top;
        if (centre) x = (k.left + k.right - w) / 2, y = (k.top + k.bottom - h) / 2;
        // its title bar stays in reach
        x = std::max<int>(k.left, std::min<int>(x, k.right - w)), y = std::max<int>(k.top, std::min<int>(y, k.bottom - h));
        if (!off_screen()) SetWindowPos(g_wnd, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        if (d.maximized && !off_screen()) ShowWindow(g_wnd, g_shown ? SW_MAXIMIZE : SW_SHOWMAXIMIZED);
    } else {
        SetWindowLongW(g_wnd, GWL_STYLE, WS_POPUP | (g_shown ? WS_VISIBLE : 0));
        SetWindowPos(g_wnd, HWND_TOP, off_screen() ? OFF_X : s.all.left, off_screen() ? 0 : s.all.top, s.all.right - s.all.left,
                     s.all.bottom - s.all.top, SWP_FRAMECHANGED | (off_screen() ? SWP_NOACTIVATE : 0));
    }
    if (!g_shown) {
        ShowWindow(g_wnd, off_screen() ? SW_SHOWNOACTIVATE : d.maximized && d.mode == WINDOWED ? SW_SHOWMAXIMIZED : SW_SHOW);
        if (!off_screen()) SetForegroundWindow(g_wnd);
        g_shown = true;
    }
    // V-sync only where the screen keeps up with the game (59.8 frames a second;
    // Windows says 59 for 59.94 Hz): a slower one would slow the game down
    DEVMODEW m = {};
    m.dmSize = sizeof(m);
    const bool known = EnumDisplaySettingsExW(device(d.screen), ENUM_CURRENT_SETTINGS, &m, 0) && m.dmDisplayFrequency > 1;
    g_sync = d.vsync && (!known || m.dmDisplayFrequency >= 59);
    g_d = d;
    g_applying = false;
    RECT c;
    GetClientRect(g_wnd, &c);
    static const char* const kNames[] = {"window", "borderless", "exclusive"};
    pc_log("display: %s, %ldx%ld on %s, V-sync %s", kNames[d.mode], c.right, c.bottom, pctext::U8(d.screen).c_str(),
           g_sync ? "on" : d.vsync ? "off (the screen is slower than the game)" : "off");
    return true;
}

void switch_full() {  // F11, Alt+Enter
    Display d = g_d;
    d.mode = d.mode == WINDOWED ? g_last_full : WINDOWED;
    if (g_d.mode == WINDOWED) d.screen = screen_of_window();
    if (!apply(d)) {
        d.mode = BORDERLESS;
        apply(d);
    }
    keep_display();
}

// the player moved, resized or maximized the window: how it is now, saved once it rests
void window_changed() {
    if (g_applying || !g_shown || g_d.mode != WINDOWED || IsIconic(g_wnd)) return;
    Display d = g_d;
    d.maximized = IsZoomed(g_wnd) != 0;
    RECT c;
    GetClientRect(g_wnd, &c);
    if (!d.maximized && c.right > 0 && c.bottom > 0) d.window = {static_cast<int>(c.right), static_cast<int>(c.bottom)};
    d.screen = screen_of_window();
    if (d == g_d) return;
    g_d = d;
    g_unsaved = true;
    g_unsaved_at = GetTickCount64();
}

// the mouse pointer: away in full screen once the mouse rests for two seconds
LPARAM g_mouse_at = -1;
u64 g_mouse_moved;
bool g_pointer_off;
void pointer(bool off) {
    if (off == g_pointer_off) return;
    g_pointer_off = off;
    POINT p;
    if (GetCursorPos(&p) && WindowFromPoint(p) == g_wnd) SetCursor(off ? nullptr : LoadCursor(nullptr, IDC_ARROW));
}

// a window point on the DS's lower screen (when the DS picture is shown:
// both screens stacked, as large as the window allows, as gl_present draws them)
bool to_touch(HWND w, int mx, int my, int& x, int& y) {
    RECT r;
    GetClientRect(w, &r);
    float s = std::min(r.right / 256.0f, r.bottom / 384.0f);
    if (s <= 0) return false;
    int vw = static_cast<int>(256 * s), vh = static_cast<int>(384 * s);
    float x0 = static_cast<float>((r.right - vw) / 2), y0 = static_cast<float>((r.bottom - vh) / 2);
    x = static_cast<int>((mx - x0) / s);
    y = static_cast<int>((my - y0) / s) - 192;
    return x >= 0 && x < 256 && y >= 0 && y < 192;
}

// (the same with the screens side by side: the lower one at the right, gx3d::render_two)
bool to_touch_two(HWND w, int mx, int my, int& x, int& y) {
    RECT r;
    GetClientRect(w, &r);
    pcpresent::View v;
    v.fit(r.right, r.bottom);
    float s = v.vw / 512;
    if (s <= 0) return false;
    x = static_cast<int>(std::floor((mx - v.vx - v.vw / 2) / s));
    y = static_cast<int>(std::floor((my - v.vy - v.vh / 20) / s));
    return x >= 0 && x < 256 && y >= 0 && y < 192;
}

// a key went down (or is held: Windows repeats the message): to the game's
// buttons, and to the app's screen when one is open
LRESULT key_down(int vk, LPARAM lp) {
    if (vk == VK_PROCESSKEY) vk = static_cast<int>(MapVirtualKeyW((lp >> 16) & 0xFF, MAPVK_VSC_TO_VK));  // (an input method took it)
    pcinput::key_event(vk, true);
    if (pcscreens::active()) pcscreens::on_key(vk, (lp & (1 << 30)) != 0);
    return 0;
}

LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
    case WM_ACTIVATEAPP:
        if (!wp) pcinput::keys_released();
        // exclusive full screen: another program in front has the desktop's own
        // resolution, the game minimized; back in front, the screen is taken again
        if (g_d.mode == EXCLUSIVE && g_shown && !g_applying && !off_screen()) {
            if (!wp) {
                give_back();
                ShowWindow(w, SW_MINIMIZE);
            } else if (g_taken.empty()) {
                PostMessageW(w, WM_SHOW_AGAIN, 0, 0);
            }
        }
        break;
    case WM_KILLFOCUS:
        pcinput::keys_released();
        break;
    case WM_SHOW_AGAIN:
        if (!apply(g_d)) {  // (the screen is another one now)
            Display d = g_d;
            d.mode = BORDERLESS;
            apply(d);
        }
        return 0;
    case WM_DISPLAYCHANGE:  // (the desktop's resolution changed, a screen came or went)
        if (g_d.mode == BORDERLESS && g_shown && !g_applying) PostMessageW(w, WM_SHOW_AGAIN, 0, 0);
        break;
    case WM_DPICHANGED:  // (a screen of another scale: the picture keeps its size in pixels)
        return 0;
    case WM_SIZE:
    case WM_EXITSIZEMOVE:
        window_changed();
        break;
    case WM_SETCURSOR:
        if (g_pointer_off && LOWORD(lp) == HTCLIENT) {
            SetCursor(nullptr);
            return TRUE;
        }
        break;
    case WM_SYSCOMMAND:  // Alt alone would open the window's menu, and the game would wait for it
        if ((wp & 0xFFF0) == SC_KEYMENU && lp == 0) return 0;
        break;
    case WM_DEVICECHANGE:  // (a controller plugged in or paired: looked for at once)
        sonypad::devices_changed();
        break;
    case WM_CLOSE:
        if (g_unsaved) keep_display();
        g_applying = true;  // (no more changes of the display)
        give_back();
        pc_log("window: closed");
        g_closed = true;
        return 0;
    case WM_LBUTTONDOWN:
    case WM_MOUSEMOVE: {
        if (m == WM_LBUTTONDOWN || lp != g_mouse_at) {  // (Windows also says "moved" when nothing did)
            g_mouse_at = lp;
            g_mouse_moved = GetTickCount64();
            pointer(false);
        }
        if (pcscreens::active()) {  // (the app's screens: in window pixels)
            pcscreens::on_mouse(static_cast<float>(GET_X_LPARAM(lp)), static_cast<float>(GET_Y_LPARAM(lp)),
                                m == WM_LBUTTONDOWN ? 1 : 0, 0);
            return 0;
        }
        if (m == WM_MOUSEMOVE && !(wp & MK_LBUTTON)) {
            g_pen = false;
            break;
        }
        if (m == WM_LBUTTONDOWN && pcpanel::visible()) {  // the panel's cards (in its picture's pixels)
            RECT r;
            GetClientRect(w, &r);
            pcpresent::View v;
            v.fit(r.right, r.bottom);
            float sx = pcpanel::width() / (v.vw > 0 ? v.vw : 1), sy = pcpanel::height() / (v.vh > 0 ? v.vh : 1);
            if (pcpanel::click((GET_X_LPARAM(lp) - v.vx) * sx, (GET_Y_LPARAM(lp) - v.vy) * sy)) return 0;
        }
        int x, y;
        // (a click is the DS's touch only where its screens are what is shown)
        if (pcpresent::ds_screens_shown()     ? to_touch(w, GET_X_LPARAM(lp), GET_Y_LPARAM(lp), x, y)
            : pcpresent::two_screens_shown() && to_touch_two(w, GET_X_LPARAM(lp), GET_Y_LPARAM(lp), x, y)) {
            g_pen = true;
            g_px = x;
            g_py = y;
        }
        if (m == WM_LBUTTONDOWN) SetCapture(w);
        return 0;
    }
    case WM_LBUTTONUP:
        g_pen = false;
        ReleaseCapture();
        return 0;
    case WM_SYSKEYDOWN:
        if (wp == VK_RETURN && (lp & (1 << 29))) {
            if (!(lp & (1 << 30))) switch_full();  // (once a press, however long it is held)
            return 0;
        }
        if (wp == VK_F4 && (lp & (1 << 29))) {
            close();
            return 0;
        }
        if (wp == VK_F10) return key_down(static_cast<int>(wp), lp);  // (Windows's menu key: a key like the others here)
        break;
    case WM_KEYUP:
    case WM_SYSKEYUP:
        pcinput::key_event(static_cast<int>(wp), false);
        if (wp == VK_F10) return 0;
        break;
    case WM_MOUSEWHEEL:
        if (pcscreens::active()) {
            POINT p = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(w, &p);
            pcscreens::on_mouse(static_cast<float>(p.x), static_cast<float>(p.y), 3, GET_WHEEL_DELTA_WPARAM(wp) / WHEEL_DELTA);
            return 0;
        }
        break;
    case WM_KEYDOWN:
        if (wp == VK_F11) {
            if (!(lp & (1 << 30))) switch_full();
            return 0;
        }
        return key_down(static_cast<int>(wp), lp);
    case WM_CHAR:
        if (pcscreens::active()) pcscreens::on_char(static_cast<wchar_t>(wp));
        return 0;
    case WM_PAINT:
        ValidateRect(w, nullptr);
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}
}  // namespace

bool redraw_screen();

// the window's picture to a .bmp when one was asked for (bottom-up rows: as BMP stores them)
void take_shot(int w, int h) {
    if (!g_shot.empty()) {
        // the window's picture to a .bmp (bottom-up rows: as BMP stores them)
        std::vector<u8> px(static_cast<size_t>(w) * h * 4);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(0, 0, w, h, GL_BGRA, GL_UNSIGNED_BYTE, px.data());
        FILE* f = _wfopen(g_shot.c_str(), L"wb");
        if (f) {
            u8 hdr[54] = {'B', 'M'};
            u32 size = 54 + static_cast<u32>(px.size()), v = 54, v40 = 40;
            memcpy(hdr + 2, &size, 4);
            memcpy(hdr + 10, &v, 4);
            memcpy(hdr + 14, &v40, 4);
            memcpy(hdr + 18, &w, 4);
            memcpy(hdr + 22, &h, 4);
            u16 planes = 1, bpp = 32;
            memcpy(hdr + 26, &planes, 2);
            memcpy(hdr + 28, &bpp, 2);
            fwrite(hdr, 1, 54, f);
            fwrite(px.data(), 1, px.size(), f);
            fclose(f);
        }
        g_shot.clear();
    }
}

bool init() {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(wc.hInstance, MAKEINTRESOURCEW(1));  // the logo (pc/dqv.rc)
    wc.lpszClassName = L"dqv_pc";
    RegisterClassW(&wc);
    // sizes in the screen's own pixels (else Windows draws the window smaller and
    // stretches it, blurred, where the desktop's scale is not 100%); this process
    // alone, the setup's window is laid out for the other way
    HMODULE user = GetModuleHandleW(L"user32.dll");
    auto aware = reinterpret_cast<BOOL(WINAPI*)(HANDLE)>(GetProcAddress(user, "SetProcessDpiAwarenessContext"));
    if (!aware || !aware(reinterpret_cast<HANDLE>(-4))) SetProcessDPIAware();  // (-4: each screen's own; Windows 10 1703 on)
    Display d;
    const std::string mode = pcsettings::text("video", "mode", "window");
    auto number = [](const char* k) { return atoi(pcsettings::text("video", k, "0").c_str()); };
    d.mode = mode == "borderless" ? BORDERLESS : mode == "exclusive" ? EXCLUSIVE : WINDOWED;
    d.window = {number("width"), number("height")};
    d.full = {number("fullWidth"), number("fullHeight")};
    d.maximized = number("maximized") != 0;
    d.vsync = number("vsync") != 0;
    d.screen = pctext::W(pcsettings::text("video", "screen", ""));
    if (pcsettings::text("video", "lastFull", "") == "exclusive") g_last_full = EXCLUSIVE;
    const RECT at = screen_at(d.screen).work;
    g_wnd = CreateWindowExW(off_screen() ? WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW : 0, L"dqv_pc", L"Dragon Quest V Recompiled",
                            WS_OVERLAPPEDWINDOW, off_screen() ? OFF_X : at.left, off_screen() ? 0 : at.top, 1280, 720, nullptr,
                            nullptr, wc.hInstance, nullptr);
    if (!g_wnd || !pcgl::init(g_wnd)) return false;
    pcpresent::init();
    if (!apply(d)) {  // (a resolution this screen does not have)
        d.mode = BORDERLESS;
        apply(d);
    }
    pcscreens::set_redraw(redraw_screen);
    return true;
}

void shot_window(const std::wstring& path) { g_shot = path; }

void close() { PostMessageW(g_wnd, WM_CLOSE, 0, 0); }

const Display& display() { return g_d; }
bool set_display(const Display& d) { return apply(d); }
void hurry(bool on) { g_hurry = on; }

void keep_display() {
    static const char* const kModes[] = {"window", "borderless", "exclusive"};
    auto keep = [](const char* k, const std::string& v) {
        if (pcsettings::text("video", k, "") != v) pcsettings::set_text("video", k, v);
    };
    if (g_d.mode != WINDOWED) g_last_full = g_d.mode;  // (only one the player kept)
    keep("mode", kModes[g_d.mode]);
    keep("lastFull", kModes[g_last_full]);
    keep("width", std::to_string(g_d.window.w));
    keep("height", std::to_string(g_d.window.h));
    keep("fullWidth", std::to_string(g_d.full.w));
    keep("fullHeight", std::to_string(g_d.full.h));
    keep("maximized", g_d.maximized ? "1" : "0");
    keep("vsync", g_d.vsync ? "1" : "0");
    keep("screen", pctext::U8(g_d.screen));
    g_unsaved = false;
}

std::vector<std::wstring> screen_names() {
    std::vector<std::wstring> v;
    for (const ScreenAt& s : screens_now()) v.push_back(s.name);
    return v;
}

Size desktop_size(const std::wstring& screen) {
    DEVMODEW m = {};
    m.dmSize = sizeof(m);
    if (EnumDisplaySettingsExW(device(screen), ENUM_REGISTRY_SETTINGS, &m, 0) && m.dmPelsWidth)
        return {static_cast<int>(m.dmPelsWidth), static_cast<int>(m.dmPelsHeight)};
    const RECT r = screen_at(screen).all;
    return {static_cast<int>(r.right - r.left), static_cast<int>(r.bottom - r.top)};
}

std::vector<Size> sizes(int mode, const std::wstring& screen) {
    std::vector<Size> v;
    if (mode == BORDERLESS) return {desktop_size(screen)};
    if (mode == WINDOWED) {  // the usual ones that fit beside the taskbar, with the window's title
        const RECT k = screen_at(screen).work;
        const int title = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFRAME);
        for (const Size& s : {Size{960, 540}, {1280, 720}, {1366, 768}, {1600, 900}, {1920, 1080}, {2560, 1440}, {3200, 1800}, {3840, 2160}})
            if (s.w <= k.right - k.left && s.h + title <= k.bottom - k.top) v.push_back(s);
        if (v.empty()) v.push_back({960, 540});
        return v;
    }
    DEVMODEW m = {};
    m.dmSize = sizeof(m);
    for (DWORD i = 0; EnumDisplaySettingsExW(device(screen), i, &m, 0); i++) {
        const Size s = {static_cast<int>(m.dmPelsWidth), static_cast<int>(m.dmPelsHeight)};
        if (usable(m) && std::find(v.begin(), v.end(), s) == v.end()) v.push_back(s);
    }
    if (v.empty()) v.push_back(desktop_size(screen));
    std::sort(v.begin(), v.end(), [](const Size& a, const Size& b) { return a.w != b.w ? a.w < b.w : a.h < b.h; });
    return v;
}

// the picture's size (minimized: as it was), and what goes with each picture shown
void picture_size(int& w, int& h) {
    static int s_w = 1280, s_h = 720;
    RECT r;
    GetClientRect(g_wnd, &r);
    if (r.right > 0 && r.bottom > 0) s_w = r.right, s_h = r.bottom;
    w = s_w, h = s_h;
    pcgl::swap_interval(g_sync && !g_hurry ? 1 : 0);
    const u64 t = GetTickCount64();
    pointer(g_d.mode != WINDOWED && t - g_mouse_moved > 2000);
    if (g_unsaved && t - g_unsaved_at > 1000) keep_display();
}

// a waiting frame shown again with the app's screen over it (pcscreens::run)
bool redraw_screen() {
    int w, h;
    picture_size(w, h);
    pcpresent::redraw(w, h);
    take_shot(w, h);
    pcgl::swap();
    return pump();
}

int g_test_front = -1;
void test_front(int f) { g_test_front = f; }
bool in_front() {
    if (g_test_front >= 0) return g_test_front != 0;
    return off_screen() || GetForegroundWindow() == g_wnd;
}

// What follows from being in front: the screen kept on (Windows does not count a controller
// as someone there), the sound off in the background when the player wants that
static void attend() {
    static int s_front = -1;
    const bool front = in_front();
    pcaudio::mute(!front && pcsettings::value("muteBackground") != 0);
    if (front == (s_front == 1) && s_front >= 0) return;
    s_front = front;
    SetThreadExecutionState(front ? ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED : ES_CONTINUOUS);
}

bool pump() {
    attend();
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return !g_closed;
}

bool present(const u32* top, const u32* bottom) {
    int w, h;
    picture_size(w, h);
    // the Thor's presenter (present.cpp): the view decided in the frame's
    // 3D pass (wide::update), the HD view's size kept for the next one
    pcpresent::View v;
    v.fit(w, h);
    pc3d::set_hd_size(static_cast<int>(v.vw), static_cast<int>(v.vh));
    pcpresent::draw(top, bottom, w, h);
    take_shot(w, h);
    pcgl::swap();
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return !g_closed;
}

// Parked 2026-11-05 (docs/REVIEW.md PC-1): the first, fixed keyboard map, replaced by
// input.cpp's rebindable actions (Settings > Controls). Out of the build, kept for reference.
#if 0
u32 keys() {
    if (GetForegroundWindow() != g_wnd) return 0;
    struct {
        int vk, bit;
    } map[] = {{'X', 0}, {'Z', 1}, {VK_BACK, 2}, {VK_RETURN, 3}, {VK_RIGHT, 4}, {VK_LEFT, 5}, {VK_UP, 6},
               {VK_DOWN, 7}, {'W', 8}, {'Q', 9}, {'S', 10}, {'A', 11}};
    u32 k = 0;
    for (auto& m : map)
        if (GetAsyncKeyState(m.vk) < 0) k |= 1u << m.bit;
    return k;
}
#endif

bool touch(int& x, int& y) {
    x = g_px;
    y = g_py;
    return g_pen;
}

void* window() { return g_wnd; }

}  // namespace pcvideo
