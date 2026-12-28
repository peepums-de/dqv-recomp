// PC host: the setup (docs/PC.md, docs/RELEASE.md 1.3). Runs in the parent
// process before the game process starts (main.cpp): a wizard of five pages
// (Welcome, the ROM, a save, the controls, Play). The ROM is checked and made
// into the cartridge's image by runtime/src/romcheck (a .zip unpacked, a
// trimmed dump filled back), copied into the data folder as dqv.nds with a
// small manifest (build.txt: the SHA-1, the size and the copy's last-write
// time) so that later starts can trust it without hashing 128 MB again. A
// save from elsewhere is converted by runtime/src/saves. A plain window built
// in code (no resource file); comctl32 (the progress bar) is loaded at run
// time, with visual styles through shell32's manifest.
#include "pc_launcher.h"
#include "pc_host.h"
#include "pc_input.h"
#include "pc_settings.h"
#include "pc_sony.h"
#include "pc_text.h"
#include "romcheck.h"
#include "saves.h"
#include "version.h"

#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <xinput.h>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#ifndef WM_DPICHANGED
#define WM_DPICHANGED 0x02E0
#endif

namespace {

using pctext::U8;
using pctext::W;

const wchar_t kTitle[] = L"Dragon Quest V Recompiled";
const wchar_t kWindowTitle[] = L"Dragon Quest V Recompiled " DQV_VERSION_TEXT;  // (version.h)

// ------------------------------------------------------------------ files

struct Handle {
    HANDLE h;
    explicit Handle(HANDLE x) : h(x) {}
    ~Handle() { close(); }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    void close() {
        if (*this) CloseHandle(h);
        h = INVALID_HANDLE_VALUE;
    }
    explicit operator bool() const { return h != INVALID_HANDLE_VALUE && h != nullptr; }
};

struct FileStamp {
    u64 size;
    u64 time;  // last write (FILETIME)
};

bool stamp(const std::wstring& path, FileStamp& s) {
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a) || (a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        return false;
    s.size = (static_cast<u64>(a.nFileSizeHigh) << 32) | a.nFileSizeLow;
    s.time = (static_cast<u64>(a.ftLastWriteTime.dwHighDateTime) << 32) | a.ftLastWriteTime.dwLowDateTime;
    return true;
}

bool exists(const std::wstring& path) {
    FileStamp s;
    return stamp(path, s);
}

std::wstring file_name(const std::wstring& path) {
    size_t p = path.find_last_of(L"\\/");
    return p == std::wstring::npos ? path : path.substr(p + 1);
}

std::wstring rom_path(const std::wstring& dir) { return dir + L"\\dqv.nds"; }
std::wstring manifest_path(const std::wstring& dir) { return dir + L"\\build.txt"; }
std::wstring save_path(const std::wstring& dir) { return dir + L"\\dqv.sav"; }

bool write_all(const std::wstring& path, const void* data, DWORD len) {
    Handle f(CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
    DWORD put = 0;
    return f && WriteFile(f.h, data, len, &put, nullptr) && put == len;
}

// Writes a file next to its place, then moves it over the old one
bool replace_file(const std::wstring& path, const void* data, DWORD len) {
    const std::wstring part = path + L".part";
    if (!write_all(part, data, len) || !MoveFileExW(part.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(part.c_str());
        return false;
    }
    return true;
}

// Both paths name the same file (the owner chose the copy in the data folder)
bool same_file(HANDLE a, const std::wstring& path) {
    Handle b(CreateFileW(path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr));
    BY_HANDLE_FILE_INFORMATION ia, ib;
    return b && GetFileInformationByHandle(a, &ia) && GetFileInformationByHandle(b.h, &ib) &&
           ia.dwVolumeSerialNumber == ib.dwVolumeSerialNumber && ia.nFileIndexHigh == ib.nFileIndexHigh &&
           ia.nFileIndexLow == ib.nFileIndexLow;
}

// --------------------------------------------------------------- manifest

// build.txt: "sha1 <hex>", "size <bytes>", "time <last write of dqv.nds, FILETIME>"
bool read_manifest(const std::wstring& dir, std::string& sha1, FileStamp& s) {
    Handle f(CreateFileW(manifest_path(dir).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr));
    char buf[1024];
    DWORD got = 0;
    if (!f || !ReadFile(f.h, buf, sizeof(buf) - 1, &got, nullptr)) return false;
    buf[got] = 0;
    bool have_size = false, have_time = false;
    sha1.clear();
    for (char* line = buf; *line;) {
        char* end = line;
        while (*end && *end != '\n') end++;
        const char next = *end;
        *end = 0;
        if (end > line && end[-1] == '\r') end[-1] = 0;
        if (char* sp = strchr(line, ' ')) {
            *sp = 0;
            const char* v = sp + 1;
            if (!strcmp(line, "sha1")) sha1 = v;
            else if (!strcmp(line, "size")) s.size = strtoull(v, nullptr, 10), have_size = true;
            else if (!strcmp(line, "time")) s.time = strtoull(v, nullptr, 10), have_time = true;
        }
        line = next ? end + 1 : end;
    }
    return !sha1.empty() && have_size && have_time;
}

bool write_manifest(const std::wstring& dir, const FileStamp& s) {
    std::string t = "# Dragon Quest V Recompiled: the ROM the setup checked and copied to dqv.nds.\r\n"
                    "# Delete this file to have the setup check dqv.nds again.\r\n";
    t += "sha1 " + std::string(romcheck::ROM_SHA1) + "\r\n";
    t += "size " + std::to_string(s.size) + "\r\n";
    t += "time " + std::to_string(s.time) + "\r\n";
    return replace_file(manifest_path(dir), t.data(), static_cast<DWORD>(t.size()));
}

// dqv.nds is there and is the file the manifest describes
bool rom_ready(const std::wstring& dir) {
    std::string sha1;
    FileStamp m, f;
    return read_manifest(dir, sha1, m) && sha1 == romcheck::ROM_SHA1 && stamp(rom_path(dir), f) &&
           f.size == romcheck::ROM_SIZE && f.size == m.size && f.time == m.time;
}

// -------------------------------------------------------------------- ROM

enum Outcome { kReady, kWrongFile, kFailed, kCancelled };

// Where the work reports to: the setup window (or nothing). Progress is
// mapped into lo..hi of the bar.
struct Reporter : romcheck::Progress {
    HWND wnd = nullptr;
    UINT progress_msg = 0, phase_msg = 0;
    volatile LONG cancel = 0;
    int last = -1, lo = 0, hi = 1000;
    void range(int a, int b) { lo = a, hi = b; }
    void phase(const char* text) override {
        if (wnd) PostMessageW(wnd, phase_msg, 0, reinterpret_cast<LPARAM>(text));  // (texts that stay: literals)
    }
    void progress(int permille) override {
        const int v = lo + (hi - lo) * permille / 1000;
        if (v == last) return;
        last = v;
        if (wnd) PostMessageW(wnd, progress_msg, static_cast<WPARAM>(v), 0);
    }
    bool cancelled() override { return cancel != 0; }
};

// The whole file into data (progress 0-1000 of rep's range)
bool read_file(HANDLE in, u64 size, std::vector<u8>& data, Reporter& rep, std::wstring& message) {
    const DWORD chunk = 1u << 20;
    data.resize(static_cast<size_t>(size));
    for (u64 done = 0; done < size;) {
        if (rep.cancelled()) return false;
        DWORD want = static_cast<DWORD>(size - done < chunk ? size - done : chunk), got = 0;
        if (!ReadFile(in, data.data() + done, want, &got, nullptr) || got == 0) {
            message = L"Could not read the file.";
            return false;
        }
        done += got;
        rep.progress(static_cast<int>(1000 * done / size));
    }
    return true;
}

// Checks src (.nds or .zip) and puts the cartridge's image in place as
// dir\dqv.nds (src may be dir\dqv.nds itself: then it is only checked),
// then writes the manifest. note: what was done to the file (a trimmed dump
// filled back), for the status line.
Outcome build_rom(const std::wstring& src, const std::wstring& dir, Reporter& rep, std::wstring& message, std::wstring& note) {
    const std::wstring dst = rom_path(dir);
    note.clear();
    Handle in(CreateFileW(src.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                          FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
    LARGE_INTEGER size;
    if (!in || !GetFileSizeEx(in.h, &size)) {
        message = L"Could not open " + file_name(src) + L".";
        return kFailed;
    }
    if (static_cast<u64>(size.QuadPart) > (512u << 20)) {
        message = L"This is not the Dragon Quest V (Europe) ROM: " + file_name(src) +
                  L" is larger than any DS game.\n\nPlease choose another file.";
        return kWrongFile;
    }
    const bool same = same_file(in.h, dst);
    std::vector<u8> data;
    rep.phase("Reading the file...");
    rep.range(0, 250);
    if (!read_file(in.h, size.QuadPart, data, rep, message)) return rep.cancelled() ? kCancelled : kFailed;
    in.close();
    std::string why, n;
    if (romcheck::is_zip(data.data(), data.size())) {
        std::vector<u8> nds;
        rep.range(250, 500);
        if (!romcheck::unzip_nds(data.data(), data.size(), nds, why, &rep)) {
            if (rep.cancelled()) return kCancelled;
            message = W(why);
            return kWrongFile;
        }
        data.swap(nds);
    }
    rep.range(0, 1000);
    const romcheck::Outcome r = romcheck::check(data, U8(file_name(src)), why, n, &rep, 500, 800);
    if (r == romcheck::CANCELLED) return kCancelled;
    if (r != romcheck::READY) {
        if (same) DeleteFileW(manifest_path(dir).c_str());
        message = W(why);
        return kWrongFile;
    }
    note = W(n);

    if (!same || !note.empty()) {
        rep.phase("Copying the ROM into the game's data folder...");
        DeleteFileW(manifest_path(dir).c_str());
        const std::wstring part = dst + L".part";
        Handle out(CreateFileW(part.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,
                               nullptr));
        if (!out) {
            message = L"Could not write the game file into the data folder:\n" + dir;
            return kFailed;
        }
        const DWORD chunk = 1u << 20;
        bool ok = true;
        for (u64 done = 0; ok && done < romcheck::ROM_SIZE;) {
            if (rep.cancelled()) ok = false;
            DWORD put = 0;
            if (ok && (!WriteFile(out.h, data.data() + done, chunk, &put, nullptr) || put != chunk)) {
                message = GetLastError() == ERROR_DISK_FULL ? L"There is not enough free space on the disk. The game needs 128 MB."
                                                            : L"Could not write the game file into the data folder.";
                ok = false;
            }
            done += chunk;
            rep.progress(800 + static_cast<int>(200 * done / romcheck::ROM_SIZE));
        }
        if (ok && !FlushFileBuffers(out.h)) {
            message = L"Could not write the game file into the data folder.";
            ok = false;
        }
        out.close();
        if (!ok) {
            DeleteFileW(part.c_str());
            return rep.cancelled() ? kCancelled : kFailed;
        }
        if (!MoveFileExW(part.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            DeleteFileW(part.c_str());
            message = L"Could not put the game file in place in the data folder:\n" + dir;
            return kFailed;
        }
    }
    FileStamp s;
    if (!stamp(dst, s) || !write_manifest(dir, s)) {
        message = L"Could not write the game's files into the data folder:\n" + dir;
        return kFailed;
    }
    rep.progress(1000);
    return kReady;
}

// ------------------------------------------------------------------- save

std::wstring two(int v) { return std::wstring(1, static_cast<wchar_t>(L'0' + v / 10 % 10)) + static_cast<wchar_t>(L'0' + v % 10); }

// Puts src in place as dir\dqv.sav (converted: runtime/src/saves), keeping
// the old one in dir\saves. message: what happened, or why the save was
// refused (then false)
bool import_save(const std::wstring& src, const std::wstring& dir, std::wstring& message) {
    Handle in(CreateFileW(src.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr));
    LARGE_INTEGER size;
    if (!in || !GetFileSizeEx(in.h, &size)) {
        message = L"Could not open " + file_name(src) + L".";
        return false;
    }
    if (size.QuadPart > (4 << 20)) {
        message = file_name(src) + L" is too large to be a save.\n\nNothing was changed.";
        return false;
    }
    std::vector<u8> data(static_cast<size_t>(size.QuadPart));
    DWORD got = 0;
    if (!data.empty() && (!ReadFile(in.h, data.data(), static_cast<DWORD>(data.size()), &got, nullptr) || got != data.size())) {
        message = L"Could not read " + file_name(src) + L". Nothing was changed.";
        return false;
    }
    in.close();
    std::vector<u8> save;
    std::string kind, why;
    if (!saves::convert(data.data(), data.size(), save, kind, why)) {
        message = W(why) + L"\n\nNothing was changed.";
        return false;
    }

    const std::wstring dst = save_path(dir);
    std::wstring kept;
    if (exists(dst)) {
        const std::wstring folder = dir + L"\\saves";
        CreateDirectoryW(folder.c_str(), nullptr);
        SYSTEMTIME t;
        GetLocalTime(&t);
        const std::wstring base = L"dqv_" + std::to_wstring(t.wYear) + two(t.wMonth) + two(t.wDay) + L"_" + two(t.wHour) +
                                  two(t.wMinute) + two(t.wSecond);
        kept = base + L".sav";
        for (int n = 2; exists(folder + L"\\" + kept); n++) kept = base + L"_" + std::to_wstring(n) + L".sav";
        if (!CopyFileW(dst.c_str(), (folder + L"\\" + kept).c_str(), TRUE)) {
            message = L"Could not keep a copy of your current save, so nothing was changed.";
            return false;
        }
    }
    if (!replace_file(dst, save.data(), static_cast<DWORD>(save.size()))) {
        message = L"Could not write the save into the data folder. Your current save is unchanged.";
        return false;
    }
    message = L"Save imported (" + W(kind) + L").";
    if (!kept.empty()) message += L" Your previous save was kept as saves\\" + kept + L" in the data folder.";
    return true;
}

// ----------------------------------------------------------------- controls

// A connected controller's name, or empty
std::wstring controller_found() {
    typedef DWORD(WINAPI * GetStateFn)(DWORD, XINPUT_STATE*);
    static GetStateFn get = [] {
        HMODULE x = LoadLibraryW(L"xinput1_4.dll");
        if (!x) x = LoadLibraryW(L"xinput9_1_0.dll");
        return x ? reinterpret_cast<GetStateFn>(reinterpret_cast<void*>(GetProcAddress(x, "XInputGetState"))) : nullptr;
    }();
    if (const char* s = sonypad::present()) return W(s);
    if (get)
        for (DWORD i = 0; i < 4; i++) {
            XINPUT_STATE st;
            if (get(i, &st) == ERROR_SUCCESS) return L"an Xbox controller";
        }
    return std::wstring();
}

// A controller button's name for the page (PlayStation names when one is there)
std::wstring pad_label(const std::string& n, bool ps) { return n.empty() ? L"-" : W(pcinput::pad_label(n, ps)); }

// The Controls page's table: three columns of lines
void controls_table(bool ps, std::wstring& what, std::wstring& keys, std::wstring& pad) {
    // the actions as pcinput numbers them: A B Select Start Right Left Up Down R L X Y, then the extras
    enum { A, B, SELECT, START, RIGHT, LEFT, UP, DOWN, R, L, X, Y, FAST, RUN, ZOOM_IN, ZOOM_OUT, SETTINGS, PANEL };
    what = keys = pad = L"";
    auto row = [&](const wchar_t* label, const std::wstring& k, const std::wstring& p) {
        what += std::wstring(label) + L"\n";
        keys += k + L"\n";
        pad += p + L"\n";
    };
    auto key = [](int a) { std::string k = pcinput::key_text(a); return k.empty() ? std::wstring(L"-") : W(k); };
    auto btn = [&](int a) { return pad_label(pcinput::pad_name(a), ps); };
    const bool arrows = pcinput::key_name(UP) == "Up" && pcinput::key_name(DOWN) == "Down" &&
                        pcinput::key_name(LEFT) == "Left" && pcinput::key_name(RIGHT) == "Right";
    const bool dpad = pcinput::pad_name(UP) == "DpadUp" && pcinput::pad_name(DOWN) == "DpadDown" &&
                      pcinput::pad_name(LEFT) == "DpadLeft" && pcinput::pad_name(RIGHT) == "DpadRight";
    row(L"Move", arrows ? L"Arrow keys" : key(UP) + L", " + key(DOWN) + L", " + key(LEFT) + L", " + key(RIGHT),
        dpad ? L"D-pad or left stick" : btn(UP) + L", " + btn(DOWN) + L", " + btn(LEFT) + L", " + btn(RIGHT));
    row(L"A (confirm, talk)", key(A), btn(A));
    row(L"B (back)", key(B), btn(B));
    row(L"X", key(X), btn(X));
    row(L"Y", key(Y), btn(Y));
    row(L"L, R", key(L) + L", " + key(R), btn(L) + L", " + btn(R));
    row(L"Start, Select", key(START) + L", " + key(SELECT), btn(START) + L", " + btn(SELECT));
    row(L"Fast-forward", key(FAST), btn(FAST));
    row(L"Run", key(RUN), btn(RUN));
    row(L"Camera zoom", key(ZOOM_IN) + L", " + key(ZOOM_OUT), btn(ZOOM_IN) == L"Right stick up" ? L"Right stick" : btn(ZOOM_IN) + L", " + btn(ZOOM_OUT));
    row(L"Settings", key(SETTINGS), btn(SETTINGS));
    row(L"Panel (map, party)", key(PANEL), btn(PANEL));
}

// ----------------------------------------------------------------- window

// High-DPI and visual-style helpers (looked up at run time: older Windows lacks them)
template <class F> F user32_fn(const char* name) {
    return reinterpret_cast<F>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"user32.dll"), name)));
}

void set_dpi_awareness() {
    typedef BOOL(WINAPI * SetContext)(HANDLE);
    typedef BOOL(WINAPI * SetAware)();
    if (SetContext f = user32_fn<SetContext>("SetProcessDpiAwarenessContext"))
        if (f(reinterpret_cast<HANDLE>(static_cast<intptr_t>(-4)))) return;  // per monitor v2
    if (SetAware f = user32_fn<SetAware>("SetProcessDPIAware")) f();
}

UINT window_dpi(HWND wnd) {
    typedef UINT(WINAPI * GetDpi)(HWND);
    if (GetDpi f = user32_fn<GetDpi>("GetDpiForWindow"))
        if (UINT d = f(wnd)) return d;
    HDC dc = GetDC(nullptr);
    const int d = GetDeviceCaps(dc, LOGPIXELSY);
    ReleaseDC(nullptr, dc);
    return d > 0 ? static_cast<UINT>(d) : 96;
}

// The message font at this DPI; scale > 1 and bold for the page's heading
HFONT make_font(UINT dpi, float scale = 1.0f, bool bold = false) {
    typedef BOOL(WINAPI * SpiForDpi)(UINT, UINT, PVOID, UINT, UINT);
    NONCLIENTMETRICSW m = {};
    m.cbSize = sizeof(m);
    LOGFONTW lf;
    if (SpiForDpi f = user32_fn<SpiForDpi>("SystemParametersInfoForDpi"); f && f(SPI_GETNONCLIENTMETRICS, sizeof(m), &m, 0, dpi)) {
        lf = m.lfMessageFont;
    } else {
        lf = {};
        lf.lfHeight = -MulDiv(9, static_cast<int>(dpi), 72);
        lf.lfCharSet = DEFAULT_CHARSET;
        lf.lfQuality = CLEARTYPE_QUALITY;
        wcscpy(lf.lfFaceName, L"Segoe UI");
    }
    lf.lfHeight = static_cast<LONG>(lf.lfHeight * scale);
    if (bold) {  // (Android's setup has a bold serif there)
        lf.lfWeight = FW_BOLD;
        wcscpy(lf.lfFaceName, L"Georgia");
    }
    return CreateFontIndirectW(&lf);
}

void adjust_rect(RECT& r, DWORD style, DWORD ex, UINT dpi) {
    typedef BOOL(WINAPI * AdjustForDpi)(LPRECT, DWORD, BOOL, DWORD, UINT);
    if (AdjustForDpi f = user32_fn<AdjustForDpi>("AdjustWindowRectExForDpi"))
        if (f(&r, style, FALSE, ex, dpi)) return;
    AdjustWindowRectEx(&r, style, FALSE, ex);
}

// The window's title bar dark (Windows 10 2004 on: DWMWA_USE_IMMERSIVE_DARK_MODE)
void dark_caption(HWND wnd) {
    typedef HRESULT(WINAPI * SetAttribute)(HWND, DWORD, LPCVOID, DWORD);
    HMODULE m = LoadLibraryW(L"dwmapi.dll");  // kept loaded
    if (!m) return;
    if (SetAttribute f = reinterpret_cast<SetAttribute>(reinterpret_cast<void*>(GetProcAddress(m, "DwmSetWindowAttribute")))) {
        const BOOL on = TRUE;
        f(wnd, 20, &on, sizeof(on));
    }
}

// A control without its visual style
void plain_control(HWND c) {
    typedef HRESULT(WINAPI * SetTheme)(HWND, LPCWSTR, LPCWSTR);
    HMODULE m = LoadLibraryW(L"uxtheme.dll");  // kept loaded
    if (!m) return;
    if (SetTheme f = reinterpret_cast<SetTheme>(reinterpret_cast<void*>(GetProcAddress(m, "SetWindowTheme")))) f(c, L"", L"");
}

// comctl32 version 6 (themed buttons and progress bar) without a manifest in
// the exe: shell32.dll's own manifest (resource 124) asks for it
struct VisualStyles {
    HANDLE ctx = INVALID_HANDLE_VALUE;
    ULONG_PTR cookie = 0;
    bool active = false;
    VisualStyles() {
        wchar_t sys[MAX_PATH];
        const UINT n = GetSystemDirectoryW(sys, MAX_PATH);
        if (!n || n >= MAX_PATH) return;
        const std::wstring dll = std::wstring(sys) + L"\\shell32.dll";
        ACTCTXW ac = {};
        ac.cbSize = sizeof(ac);
        ac.dwFlags = ACTCTX_FLAG_RESOURCE_NAME_VALID;
        ac.lpSource = dll.c_str();
        ac.lpResourceName = MAKEINTRESOURCEW(124);
        ctx = CreateActCtxW(&ac);
        if (ctx != INVALID_HANDLE_VALUE) active = ActivateActCtx(ctx, &cookie) != FALSE;
    }
    ~VisualStyles() {
        if (active) DeactivateActCtx(0, cookie);
        if (ctx != INVALID_HANDLE_VALUE) ReleaseActCtx(ctx);
    }
};

void init_common_controls() {
    typedef BOOL(WINAPI * InitEx)(const INITCOMMONCONTROLSEX*);
    HMODULE cc = LoadLibraryW(L"comctl32.dll");  // kept loaded
    if (!cc) return;
    if (InitEx f = reinterpret_cast<InitEx>(reinterpret_cast<void*>(GetProcAddress(cc, "InitCommonControlsEx")))) {
        INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES};
        f(&icc);
    }
}

bool pick_file(HWND owner, const wchar_t* filter, const wchar_t* title, std::wstring& out) {
    wchar_t buf[4096] = L"";
    OPENFILENAMEW o = {};
    o.lStructSize = sizeof(o);
    o.hwndOwner = owner;
    o.lpstrFilter = filter;
    o.lpstrFile = buf;
    o.nMaxFile = sizeof(buf) / sizeof(buf[0]);
    o.lpstrTitle = title;
    o.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&o)) return false;
    out = buf;
    return true;
}

enum : UINT { WM_PROGRESS = WM_APP + 1, WM_PHASE, WM_JOB_DONE, WM_ASK_ROM };
enum { ID_HEAD = 100, ID_BODY, ID_STATUS, ID_BAR, ID_ACTION, ID_COL1, ID_COL2, ID_COL3, ID_BACK, ID_NEXT = IDOK, ID_QUIT = IDCANCEL };
enum Page { P_WELCOME, P_ROM, P_SAVE, P_CONTROLS, P_PLAY, P_COUNT };
const UINT_PTR kPadTimer = 1;

// The layout, in pixels at 96 DPI
const int kWidth = 800, kHeight = 580, kMargin = 28;

// The look of Android's setup (SetupActivity, DqStyle): white on black, the heading and the chosen button gold
const COLORREF kGround = RGB(0, 0, 0), kText = RGB(0xF8, 0xF8, 0xF8), kDim = RGB(0x9A, 0x9A, 0xA0),
               kGold = RGB(0xF8, 0xD0, 0x48), kGrey = RGB(0xBA, 0xB2, 0xB2), kButton = RGB(0x30, 0x30, 0x48),
               kButtonDown = RGB(0x50, 0x50, 0x68), kButtonOff = RGB(0x18, 0x18, 0x20), kLineOff = RGB(0x40, 0x40, 0x48),
               kTextOff = RGB(0x60, 0x60, 0x68);
const float kFont = 1.35f, kHeadFont = 2.3f;
const int kButtonH = 42;

const wchar_t kWelcome[] =
    L"Dragon Quest V: The Hand of the Heavenly Bride, rebuilt to run on Windows. The game itself is not included: "
    L"it is made from your own copy.\n\n"
    L"What you need:\n"
    L"\x2022  Your dump of the European DS cartridge (game code YV5P), as a .nds file or a .zip file holding it.\n"
    L"\x2022  A controller (Xbox, DualSense or DualShock 4), or the keyboard.\n"
    L"\x2022  Graphics that support OpenGL 4.3 (most PCs from 2013 on).\n\n"
    L"The next pages take your ROM, bring in a save if you have one, and show the controls.";
const wchar_t kReadyText[] = L"Your ROM is checked and in place.";

struct Launcher {
    std::wstring dir;
    HWND wnd = nullptr, head = nullptr, body = nullptr, status = nullptr, bar = nullptr, action = nullptr;
    HWND col1 = nullptr, col2 = nullptr, col3 = nullptr, back = nullptr, next = nullptr, quit = nullptr;
    HFONT font = nullptr, head_font = nullptr;
    HBRUSH ground = nullptr;
    UINT dpi = 96;
    Page page = P_WELCOME;
    HANDLE worker = nullptr;
    Reporter rep;
    std::wstring job_src;
    bool job_check = false;   // the job checks the dqv.nds already in the data folder
    bool auto_start = false;  // ... and the game starts when it is good
    bool busy = false, closing = false, start = false;
    Outcome outcome = kFailed;  // the job's result (written by the worker before WM_JOB_DONE)
    std::wstring message, note, save_status, pad_seen;

    int px(int v) const { return MulDiv(v, static_cast<int>(dpi), 96); }

    HWND child(const wchar_t* cls, const wchar_t* text, DWORD style, int id) {
        return CreateWindowExW(0, cls, text, WS_CHILD | style, 0, 0, 0, 0, wnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                               GetModuleHandleW(nullptr), nullptr);
    }

    void layout() {
        const int w = kWidth - 2 * kMargin, by = kHeight - kMargin - kButtonH, bw = 124, gap = 12;
        // the body as tall as the page's text needs; the ROM and save pages' button, bar and status under it
        const int bh = page == P_CONTROLS ? 52 : page == P_ROM || page == P_SAVE ? 110 : 360, ay = kMargin + 58 + bh + 14;
        MoveWindow(head, px(kMargin), px(kMargin), px(w), px(46), TRUE);
        MoveWindow(body, px(kMargin), px(kMargin + 58), px(w), px(bh), TRUE);
        MoveWindow(action, px(kMargin), px(ay), px(210), px(kButtonH), TRUE);
        MoveWindow(bar, px(kMargin), px(ay + 58), px(w), px(18), TRUE);
        MoveWindow(status, px(kMargin), px(page == P_ROM ? ay + 90 : ay + 58), px(w), px(110), TRUE);
        const int ty = kMargin + 114, th = by - ty - 10;
        MoveWindow(col1, px(kMargin), px(ty), px(190), px(th), TRUE);
        MoveWindow(col2, px(kMargin + 200), px(ty), px(250), px(th), TRUE);
        MoveWindow(col3, px(kMargin + 460), px(ty), px(w - 460), px(th), TRUE);
        MoveWindow(back, px(kWidth - kMargin - 3 * bw - 2 * gap), px(by), px(bw), px(kButtonH), TRUE);
        MoveWindow(next, px(kWidth - kMargin - 2 * bw - gap), px(by), px(bw), px(kButtonH), TRUE);
        MoveWindow(quit, px(kWidth - kMargin - bw), px(by), px(bw), px(kButtonH), TRUE);
        for (HWND c : {body, status, bar, action, col1, col2, col3, back, next, quit})
            SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        SendMessageW(head, WM_SETFONT, reinterpret_cast<WPARAM>(head_font), TRUE);
    }

    bool create();
    void set_status(const std::wstring& text) { SetWindowTextW(status, text.c_str()); }
    void set_bar(int permille) { SendMessageW(bar, PBM_SETPOS, static_cast<WPARAM>(permille), 0); }
    void show(HWND c, bool on) { ShowWindow(c, on ? SW_SHOW : SW_HIDE); }

    std::wstring save_text() {
        FileStamp s;
        if (!stamp(save_path(dir), s)) return L"There is no save here yet: the game starts fresh.";
        FILETIME ft = {static_cast<DWORD>(s.time), static_cast<DWORD>(s.time >> 32)}, local;
        SYSTEMTIME t;
        FileTimeToLocalFileTime(&ft, &local);
        FileTimeToSystemTime(&local, &t);
        wchar_t when[64];
        swprintf(when, 64, L"%04u-%02u-%02u %02u:%02u", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute);
        return std::wstring(L"A save is here already (last written ") + when +
               L"). It stays unless you import another; a replaced save is always kept in the saves folder.";
    }

    // The page's texts and which controls it shows
    void open(Page p) {
        page = p;
        static const wchar_t* heads[P_COUNT] = {L"Welcome to Dragon Quest V Recompiled", L"Your ROM", L"Your save (optional)",
                                                 L"Controls", L"Ready to play"};
        SetWindowTextW(head, heads[p]);
        std::wstring b;
        switch (p) {
        case P_WELCOME: b = kWelcome; break;
        case P_ROM:
            b = L"Choose your Dragon Quest V (Europe) ROM: the .nds file, or a .zip file holding it. A trimmed dump is "
                L"filled back. It is checked, then copied into the game's folder:\n" + dir;
            break;
        case P_SAVE:
            b = L"To go on with an adventure from another device, import its save: the Thor app's dqv.sav, a melonDS "
                L".sav, a cartridge save dump or a DeSmuME .dsv file. Otherwise press Next.";
            break;
        case P_CONTROLS: break;  // (refresh_pad)
        case P_PLAY:
            b = L"Everything is set. Press Play to start.\n\nLater, Settings > General (in the game) has this setup "
                L"again (another ROM, a save to import), an export of your save, and the game's data folder.";
            break;
        default: break;
        }
        if (p != P_CONTROLS) SetWindowTextW(body, b.c_str());
        show(action, p == P_ROM || p == P_SAVE);
        SetWindowTextW(action, p == P_ROM ? L"Choose ROM..." : L"Import a save...");
        show(bar, p == P_ROM);
        show(status, p == P_ROM || p == P_SAVE);
        if (p == P_ROM && !busy) {
            set_bar(rom_ready(dir) ? 1000 : 0);
            set_status(rom_ready(dir) ? (note.empty() ? std::wstring(kReadyText) : std::wstring(kReadyText) + L" " + note)
                                      : L"No ROM yet.");
        }
        if (p == P_SAVE) set_status(save_status.empty() ? save_text() : save_status);
        for (HWND c : {col1, col2, col3}) show(c, p == P_CONTROLS);
        if (p == P_CONTROLS) {
            pad_seen = L"?";
            refresh_pad();
            SetTimer(wnd, kPadTimer, 1500, nullptr);
        } else {
            KillTimer(wnd, kPadTimer);
        }
        show(back, p != P_WELCOME);
        SetWindowTextW(next, p == P_PLAY ? L"Play" : L"Next >");
        layout();
        refresh();
        SetFocus(p == P_ROM && !rom_ready(dir) ? action : next);
    }

    // The Controls page: the controller found and the bindings (looked at again on a timer)
    void refresh_pad() {
        const std::wstring found = controller_found();
        if (found == pad_seen) return;
        pad_seen = found;
        const bool ps = found == L"DualSense" || found == L"DualShock 4";
        std::wstring b = found.empty() ? L"No controller found: plug one in (Xbox, DualSense, DualShock 4), or play with the keyboard."
                                       : L"Found: " + found + L". The keyboard works too.";
        b += L" Change any of these in Settings > Controls.";
        SetWindowTextW(body, b.c_str());
        std::wstring what, keys, pad;
        controls_table(ps, what, keys, pad);
        SetWindowTextW(col1, (L"\n" + what).c_str());
        SetWindowTextW(col2, (L"Keyboard\n" + keys).c_str());
        SetWindowTextW(col3, (std::wstring(ps ? L"PlayStation controller" : L"Controller") + L"\n" + pad).c_str());
    }

    // Buttons enabled for the state; keeps the keyboard focus on an enabled one
    void refresh() {
        const bool ready = rom_ready(dir);
        EnableWindow(action, !busy);
        EnableWindow(back, !busy);
        EnableWindow(next, !busy && (page != P_ROM || ready) && (page != P_PLAY || ready));
        HWND f = GetFocus();
        if (!f || !IsWindowEnabled(f) || !IsWindowVisible(f) || GetParent(f) != wnd)
            SetFocus(IsWindowEnabled(next) ? next : IsWindowVisible(action) && !busy ? action : quit);
    }

    void draw_button(const DRAWITEMSTRUCT& d) {
        const bool off = d.itemState & ODS_DISABLED, down = d.itemState & ODS_SELECTED, on = !off && (d.itemState & ODS_FOCUS);
        RECT r = d.rcItem;
        FillRect(d.hDC, &r, ground);
        const int line = on ? px(3) : std::max(1, px(1)), round = px(10);
        HPEN pen = CreatePen(PS_INSIDEFRAME, line, off ? kLineOff : on ? kGold : kGrey);
        HBRUSH fill = CreateSolidBrush(off ? kButtonOff : down ? kButtonDown : kButton);
        HGDIOBJ old_pen = SelectObject(d.hDC, pen), old_fill = SelectObject(d.hDC, fill), old_font = SelectObject(d.hDC, font);
        RoundRect(d.hDC, r.left, r.top, r.right, r.bottom, round, round);
        wchar_t t[64];
        GetWindowTextW(d.hwndItem, t, 64);
        SetBkMode(d.hDC, TRANSPARENT);
        SetTextColor(d.hDC, off ? kTextOff : kText);
        DrawTextW(d.hDC, t, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(d.hDC, old_pen), SelectObject(d.hDC, old_fill), SelectObject(d.hDC, old_font);
        DeleteObject(pen), DeleteObject(fill);
    }

    void go_next() {
        if (busy || !IsWindowEnabled(next)) return;
        if (page == P_PLAY) {
            play_now();
            return;
        }
        open(static_cast<Page>(page + 1));
    }

    void start_job(const std::wstring& src, bool check) {
        job_src = src;
        job_check = check;
        rep.wnd = wnd;
        rep.progress_msg = WM_PROGRESS;
        rep.phase_msg = WM_PHASE;
        rep.cancel = 0;
        rep.last = -1;
        busy = true;
        set_bar(0);
        set_status(check ? L"Checking the game file..." : L"Reading the file...");
        refresh();
        worker = CreateThread(nullptr, 0, job_thread, this, 0, nullptr);
        if (!worker) {
            busy = false;
            set_status(L"Could not start checking the file.");
            refresh();
        }
    }

    static DWORD WINAPI job_thread(void* p) {
        Launcher* l = static_cast<Launcher*>(p);
        l->outcome = build_rom(l->job_src, l->dir, l->rep, l->message, l->note);
        PostMessageW(l->wnd, WM_JOB_DONE, 0, 0);
        return 0;
    }

    void job_done() {
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
        worker = nullptr;
        busy = false;
        if (closing) {
            DestroyWindow(wnd);
            return;
        }
        switch (outcome) {
        case kReady:
            set_bar(1000);
            if (job_check && auto_start) {
                start = true;
                DestroyWindow(wnd);
                return;
            }
            set_status(note.empty() ? std::wstring(kReadyText) + L" Press Next." : std::wstring(kReadyText) + L" " + note);
            refresh();
            SetFocus(next);
            break;
        case kWrongFile:
            set_bar(0);
            refresh();
            if (job_check) {
                set_status(L"The game file in the data folder is not the right ROM. Choose your Dragon Quest V (Europe) ROM.");
                PostMessageW(wnd, WM_ASK_ROM, 0, 0);
            } else {
                set_status(L"That file is not the right ROM. Choose another file.");
                MessageBoxW(wnd, message.c_str(), kTitle, MB_OK | MB_ICONWARNING);
                SetFocus(action);
            }
            break;
        case kFailed:
            set_bar(rom_ready(dir) ? 1000 : 0);
            refresh();
            set_status(message);
            MessageBoxW(wnd, message.c_str(), kTitle, MB_OK | MB_ICONERROR);
            break;
        case kCancelled:
            set_bar(rom_ready(dir) ? 1000 : 0);
            set_status(L"Stopped.");
            refresh();
            break;
        }
    }

    void choose_rom() {
        std::wstring f;
        if (pick_file(wnd, L"DS ROM (*.nds, *.zip)\0*.nds;*.zip\0All files (*.*)\0*.*\0", L"Choose your Dragon Quest V (Europe) ROM",
                      f)) {
            start_job(f, false);
        } else if (!rom_ready(dir)) {
            set_status(L"No ROM yet. Choose your Dragon Quest V (Europe) ROM to go on.");
        }
    }

    void choose_save() {
        std::wstring f, msg;
        if (!pick_file(wnd, L"DS save (*.sav, *.dsv)\0*.sav;*.dsv\0All files (*.*)\0*.*\0", L"Import a Dragon Quest V save", f))
            return;
        if (import_save(f, dir, msg)) {
            save_status = msg;
            set_status(msg);
        } else {
            set_status(L"The save was not imported.");
            MessageBoxW(wnd, msg.c_str(), kTitle, MB_OK | MB_ICONWARNING);
        }
        refresh();
    }

    void play_now() {
        if (busy || !rom_ready(dir)) return;
        start = true;
        DestroyWindow(wnd);
    }

    void close() {
        if (busy) {
            InterlockedExchange(&rep.cancel, 1);
            closing = true;
            set_status(L"Stopping...");
            return;
        }
        DestroyWindow(wnd);
    }

    static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
};

Launcher* g_launcher;

LRESULT CALLBACK Launcher::proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    Launcher* l = g_launcher;
    if (!l || !l->wnd) return DefWindowProcW(h, msg, wp, lp);
    switch (msg) {
    case WM_COMMAND:
        if (HIWORD(wp) != BN_CLICKED && HIWORD(wp) != BN_DOUBLECLICKED) break;  // (a fast second click)
        switch (LOWORD(wp)) {
        case ID_ACTION:
            if (l->page == P_ROM) l->choose_rom();
            else l->choose_save();
            return 0;
        case ID_BACK:
            if (!l->busy && l->page > P_WELCOME) l->open(static_cast<Page>(l->page - 1));
            return 0;
        case ID_NEXT: l->go_next(); return 0;
        case ID_QUIT: l->close(); return 0;
        }
        break;
    case WM_TIMER:
        if (wp == kPadTimer && l->page == P_CONTROLS) l->refresh_pad();
        return 0;
    case WM_PROGRESS: l->set_bar(static_cast<int>(wp)); return 0;
    case WM_PHASE: l->set_status(W(reinterpret_cast<const char*>(lp))); return 0;
    case WM_JOB_DONE: l->job_done(); return 0;
    case WM_ASK_ROM:
        if (!l->busy) l->choose_rom();
        return 0;
    case WM_CTLCOLORSTATIC: {
        HDC dc = reinterpret_cast<HDC>(wp);
        const HWND c = reinterpret_cast<HWND>(lp);
        SetTextColor(dc, c == l->head ? kGold : c == l->col1 ? kDim : kText);
        SetBkColor(dc, kGround);
        return reinterpret_cast<LRESULT>(l->ground);
    }
    case WM_CTLCOLORBTN: return reinterpret_cast<LRESULT>(l->ground);
    case WM_DRAWITEM: l->draw_button(*reinterpret_cast<const DRAWITEMSTRUCT*>(lp)); return TRUE;
    case DM_GETDEFID: {  // Enter: the button in gold (IsDialogMessageW asks)
        HWND f = GetFocus();
        const int id = f && GetParent(f) == h ? GetDlgCtrlID(f) : 0;
        return MAKELRESULT(id ? id : ID_NEXT, DC_HASDEFID);
    }
    case WM_DPICHANGED: {
        l->dpi = HIWORD(wp);
        HFONT old = l->font, old_head = l->head_font;
        l->font = make_font(l->dpi, kFont);
        l->head_font = make_font(l->dpi, kHeadFont, true);
        const RECT* r = reinterpret_cast<const RECT*>(lp);
        SetWindowPos(h, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        l->layout();
        if (old) DeleteObject(old);
        if (old_head) DeleteObject(old_head);
        return 0;
    }
    case WM_CLOSE: l->close(); return 0;
    case WM_DESTROY:
        KillTimer(h, kPadTimer);
        l->wnd = nullptr;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

bool Launcher::create() {
    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));  // the logo (pc/dqv.rc)
    ground = CreateSolidBrush(kGround);  // (the class's too: kept)
    wc.hbrBackground = ground;
    wc.lpszClassName = L"DqvLauncher";
    RegisterClassExW(&wc);

    // on the monitor with the mouse, at that monitor's DPI
    POINT pt;
    GetCursorPos(&pt);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi);
    const RECT& wa = mi.rcWork;
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, ex = WS_EX_CONTROLPARENT;
    wnd = CreateWindowExW(ex, wc.lpszClassName, kWindowTitle, style, (wa.left + wa.right) / 2, (wa.top + wa.bottom) / 2, 1, 1, nullptr,
                          nullptr, inst, nullptr);
    if (!wnd) return false;
    dark_caption(wnd);
    dpi = window_dpi(wnd);
    // (a small screen at a large scale: the whole window still on it)
    dpi = std::min(dpi, static_cast<UINT>(std::max(96L, (wa.bottom - wa.top - 60) * 96 / kHeight)));
    font = make_font(dpi, kFont);
    head_font = make_font(dpi, kHeadFont, true);
    RECT r = {0, 0, px(kWidth), px(kHeight)};
    adjust_rect(r, style, ex, dpi);
    const int w = r.right - r.left, h = r.bottom - r.top;
    SetWindowPos(wnd, nullptr, wa.left + (wa.right - wa.left - w) / 2, wa.top + (wa.bottom - wa.top - h) / 2, w, h,
                 SWP_NOZORDER | SWP_NOACTIVATE);

    head = child(L"STATIC", L"", WS_VISIBLE | SS_LEFT | SS_NOPREFIX, ID_HEAD);
    body = child(L"STATIC", L"", WS_VISIBLE | SS_LEFT | SS_NOPREFIX, ID_BODY);
    action = child(L"BUTTON", L"", WS_TABSTOP | BS_OWNERDRAW, ID_ACTION);
    bar = child(PROGRESS_CLASSW, L"", PBS_SMOOTH, ID_BAR);
    status = child(L"STATIC", L"", SS_LEFT | SS_NOPREFIX, ID_STATUS);
    col1 = child(L"STATIC", L"", SS_LEFT | SS_NOPREFIX, ID_COL1);
    col2 = child(L"STATIC", L"", SS_LEFT | SS_NOPREFIX, ID_COL2);
    col3 = child(L"STATIC", L"", SS_LEFT | SS_NOPREFIX, ID_COL3);
    back = child(L"BUTTON", L"< Back", WS_TABSTOP | BS_OWNERDRAW, ID_BACK);
    next = child(L"BUTTON", L"Next >", WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, ID_NEXT);
    quit = child(L"BUTTON", L"Quit", WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, ID_QUIT);
    SendMessageW(bar, PBM_SETRANGE32, 0, 1000);
    plain_control(bar);  // (the theme's bar takes no colours)
    SendMessageW(bar, PBM_SETBARCOLOR, 0, static_cast<LPARAM>(kGold));
    SendMessageW(bar, PBM_SETBKCOLOR, 0, static_cast<LPARAM>(kButtonOff));
    layout();
    return true;
}

}  // namespace

bool launcher_run(const std::wstring& data_dir, bool force) {
    CreateDirectoryW(data_dir.c_str(), nullptr);
    if (!force && rom_ready(data_dir)) return true;

    set_dpi_awareness();
    VisualStyles styles;
    init_common_controls();
    pcsettings::load(data_dir);  // (the Controls page shows the bindings)
    pcinput::load_bindings();
    Launcher l;
    l.dir = data_dir;
    g_launcher = &l;
    if (!l.create()) {
        g_launcher = nullptr;
        MessageBoxW(nullptr, L"Could not open the setup window.", kTitle, MB_OK | MB_ICONERROR);
        return false;
    }
    ShowWindow(l.wnd, SW_SHOW);
    SetForegroundWindow(l.wnd);
    if (!force && exists(rom_path(data_dir))) {
        // a copy that changed since it was checked (or was never checked): checked again, then the game starts
        l.open(P_ROM);
        l.auto_start = true;
        l.start_job(rom_path(data_dir), true);
    } else {
        l.open(P_WELCOME);
    }

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        if (l.wnd && IsDialogMessageW(l.wnd, &m)) continue;
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    if (l.worker) {  // (not normally: the window waits for the job)
        InterlockedExchange(&l.rep.cancel, 1);
        WaitForSingleObject(l.worker, INFINITE);
        CloseHandle(l.worker);
    }
    if (l.font) DeleteObject(l.font);
    if (l.head_font) DeleteObject(l.head_font);
    g_launcher = nullptr;
    // the game's window may come to the front
    if (l.start) AllowSetForegroundWindow(ASFW_ANY);
    return l.start;
}
