// PC host: the game's window (Win32): one resizable window (F11 or
// Alt+Enter: fullscreen), its picture (present.cpp) and the keyboard.
#include "pc_video.h"
#include "pc_gl.h"
#include "pc_present.h"
#include "pc_3d.h"
#include "pc_input.h"
#include "pc_screens.h"
#include "pc_panel.h"
#include "pc_sony.h"

#include "rt.h"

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
bool g_full;
WINDOWPLACEMENT g_place = {sizeof(WINDOWPLACEMENT)};
std::wstring g_shot;  // the next picture to this file

void fullscreen(HWND w, bool on) {
    if (on == g_full) return;
    g_full = on;
    if (on) {
        GetWindowPlacement(w, &g_place);
        MONITORINFO mi = {sizeof(mi)};
        GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTOPRIMARY), &mi);
        SetWindowLongW(w, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(w, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                     mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_FRAMECHANGED);
    } else {
        SetWindowLongW(w, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
        SetWindowPlacement(w, &g_place);
        SetWindowPos(w, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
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

LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
    case WM_ACTIVATEAPP:
        pcinput::set_focus(wp != 0);
        break;
    case WM_DEVICECHANGE:  // (a controller plugged in or paired: looked for at once)
        sonypad::devices_changed();
        break;
    case WM_CLOSE:
        g_closed = true;
        return 0;
    case WM_LBUTTONDOWN:
    case WM_MOUSEMOVE: {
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
            fullscreen(w, !g_full);
            return 0;
        }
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
            fullscreen(w, !g_full);
            return 0;
        }
        if (pcscreens::active()) {
            pcscreens::on_key(static_cast<int>(wp));
            return 0;
        }
        break;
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
    RECT r = {0, 0, 1280, 720};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    g_wnd = CreateWindowW(L"dqv_pc", L"Dragon Quest V Recompiled", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT,
                          r.right - r.left, r.bottom - r.top, nullptr, nullptr, wc.hInstance, nullptr);
    if (!g_wnd || !pcgl::init(g_wnd)) return false;
    pcpresent::init();
    pcscreens::set_redraw(redraw_screen);
    return true;
}

void shot_window(const std::wstring& path) { g_shot = path; }

// a waiting frame shown again with the app's screen over it (pcscreens::run)
bool redraw_screen() {
    RECT r;
    GetClientRect(g_wnd, &r);
    int w = r.right > 0 ? r.right : 1, h = r.bottom > 0 ? r.bottom : 1;
    pcpresent::redraw(w, h);
    take_shot(w, h);
    pcgl::swap();
    return pump();
}

bool pump() {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return !g_closed;
}

bool present(const u32* top, const u32* bottom) {
    RECT r;
    GetClientRect(g_wnd, &r);
    int w = r.right > 0 ? r.right : 1, h = r.bottom > 0 ? r.bottom : 1;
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
