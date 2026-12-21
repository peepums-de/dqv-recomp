// PC host: Settings > General (pc_general.h)
#include "pc_general.h"
#include "pc_host.h"
#include "pc_text.h"
#include "pc_video.h"
#include "saves.h"
#include "version.h"

#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>

#include <cstdio>
#include <string>

namespace pcgeneral {
namespace {

using pctext::U8;
using pctext::W;

// The end of a text file (at most max bytes, from a line start), or ""
std::string file_tail(const std::wstring& path, size_t max) {
    FILE* f = _wfopen(path.c_str(), L"rb");
    if (!f) return std::string();
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    long from = n > static_cast<long>(max) ? n - static_cast<long>(max) : 0;
    fseek(f, from, SEEK_SET);
    std::string s(static_cast<size_t>(n - from), '\0');
    s.resize(fread(&s[0], 1, s.size(), f));
    fclose(f);
    if (from > 0) {
        size_t nl = s.find('\n');
        s = "(... the start left out)\n" + (nl == std::string::npos ? s : s.substr(nl + 1));
    }
    return s;
}

std::string windows_version() {
    typedef LONG(WINAPI * GetVersionFn)(OSVERSIONINFOW*);
    OSVERSIONINFOW v = {};
    v.dwOSVersionInfoSize = sizeof(v);
    auto get = reinterpret_cast<GetVersionFn>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")));
    if (!get || get(&v) != 0) return "Windows (version unknown)";
    char b[96];
    snprintf(b, sizeof(b), "Windows %lu.%lu build %lu%s", v.dwMajorVersion, v.dwMinorVersion, v.dwBuildNumber,
             v.dwBuildNumber >= 22000 ? " (Windows 11)" : "");
    return b;
}

// settings.ini without its [ra] section (the RetroAchievements sign-in)
std::string settings_text() {
    std::string s = file_tail(pc_data_dir() + L"\\settings.ini", 64 << 10), out;
    bool skip = false;
    for (size_t i = 0; i < s.size();) {
        size_t j = s.find('\n', i);
        if (j == std::string::npos) j = s.size();
        std::string line = s.substr(i, j - i);
        if (!line.empty() && line[0] == '[') skip = line.compare(0, 4, "[ra]") == 0;
        if (!skip) out += line + "\n";
        i = j + 1;
    }
    return out;
}

bool to_clipboard(const std::wstring& text) {
    HWND owner = static_cast<HWND>(pcvideo::window());
    if (!OpenClipboard(owner)) return false;
    EmptyClipboard();
    const size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    bool ok = false;
    if (mem) {
        memcpy(GlobalLock(mem), text.c_str(), bytes);
        GlobalUnlock(mem);
        ok = SetClipboardData(CF_UNICODETEXT, mem) != nullptr;
        if (!ok) GlobalFree(mem);
    }
    CloseClipboard();
    return ok;
}

DWORD g_setup_asked;  // when the first press of "Run the setup again" was (GetTickCount)

}  // namespace

std::string export_save() {
    const std::wstring src = pc_data_dir() + L"\\dqv.sav";
    if (GetFileAttributesW(src.c_str()) == INVALID_FILE_ATTRIBUTES) return "There is no save yet: save at a church first";
    SYSTEMTIME t;
    GetLocalTime(&t);
    std::wstring name = W(saves::dated_name(t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond));
    wchar_t buf[MAX_PATH];
    lstrcpynW(buf, name.c_str(), MAX_PATH);
    OPENFILENAMEW o = {};
    o.lStructSize = sizeof(o);
    o.hwndOwner = static_cast<HWND>(pcvideo::window());
    o.lpstrFilter = L"DS save (*.sav)\0*.sav\0";
    o.lpstrFile = buf;
    o.nMaxFile = MAX_PATH;
    o.lpstrDefExt = L"sav";
    o.lpstrTitle = L"Export your Dragon Quest V save";
    o.Flags = OFN_EXPLORER | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    if (!GetSaveFileNameW(&o)) return std::string();
    if (!CopyFileW(src.c_str(), buf, FALSE)) return "Could not write the copy there";
    return "Save exported: " + U8(buf);
}

std::string open_folder() {
    const std::wstring dir = pc_data_dir();
    ShellExecuteW(nullptr, L"open", dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    return "The data folder is open in Explorer";
}

std::string copy_report() {
    std::string r = "Dragon Quest V Recompiled " DQV_VERSION_TEXT "\n" + windows_version() + "\n";
    r += "\n--- settings.ini (the RetroAchievements sign-in left out)\n" + settings_text();
    r += "\n--- dqv_log.txt (this run)\n" + file_tail(pc_data_dir() + L"\\dqv_log.txt", 96 << 10);
    std::string prev = file_tail(pc_data_dir() + L"\\dqv_log_previous.txt", 96 << 10);
    if (!prev.empty()) r += "\n--- dqv_log_previous.txt (the run before)\n" + prev;
    std::wstring w = W(r);
    // (line ends as Windows' text boxes want them)
    std::wstring crlf;
    crlf.reserve(w.size() + w.size() / 40);
    for (wchar_t c : w) {
        if (c == L'\n' && (crlf.empty() || crlf.back() != L'\r')) crlf += L'\r';
        crlf += c;
    }
    if (!to_clipboard(crlf)) return "Could not use the clipboard";
    return "A bug report is on the clipboard: paste it into your report";
}

std::string setup_again() {
    const DWORD now = GetTickCount();
    if (g_setup_asked == 0 || now - g_setup_asked > 5000) {
        g_setup_asked = now ? now : 1;
        return "Press again to close the game and open the setup (unsaved progress is lost)";
    }
    pc_quit(PC_EXIT_SETUP);
}

}  // namespace pcgeneral
