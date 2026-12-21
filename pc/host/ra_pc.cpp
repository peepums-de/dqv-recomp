// PC host: RetroAchievements (runtime/src/achievements.cpp, rcheevos'
// rc_client, casual mode) with its web requests done by WinHTTP on a worker
// thread (the Thor app does them in Java: Achievements.java); answers go
// back to rc_client on the game thread. The login keeps the user name and
// token in data\settings.ini [ra] (never the password), as the Thor app does.
#include "pc_text.h"
#include "pc_ra.h"
#include "pc_settings.h"

#include "hud/hud_native.h"

#include "achievements.h"
#include "rt.h"

#include <windows.h>
#include <winhttp.h>
#include <shlwapi.h>
#include <gdiplus.h>

#include <deque>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace pcra {
namespace {

// "Windows 11", "Windows 10" (the User-Agent's system): the real version, as
// RtlGetVersion tells it (GetVersionEx lies to programs without a manifest)
std::string windows_name() {
    typedef LONG(WINAPI * GetVersionFn)(OSVERSIONINFOW*);
    OSVERSIONINFOW v = {};
    v.dwOSVersionInfoSize = sizeof(v);
    auto get = reinterpret_cast<GetVersionFn>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")));
    if (!get || get(&v) != 0) return "Windows";
    if (v.dwMajorVersion == 10 && v.dwBuildNumber >= 22000) return "Windows 11";
    if (v.dwMajorVersion == 10) return "Windows 10";
    if (v.dwMajorVersion == 6 && v.dwMinorVersion == 3) return "Windows 8.1";
    if (v.dwMajorVersion == 6 && v.dwMinorVersion == 2) return "Windows 8";
    if (v.dwMajorVersion == 6 && v.dwMinorVersion == 1) return "Windows 7";
    return "Windows " + std::to_string(v.dwMajorVersion) + "." + std::to_string(v.dwMinorVersion);
}

struct Answer {
    int id, status;
    std::string body;
};
std::mutex g_lock;
std::deque<Answer> g_answers;
bool g_started;
std::string g_saved_token;
HINTERNET g_session;

// the badge pictures (Achievements.badge): loaded once by URL on their own
// thread; an empty entry while it loads (or when it failed)
struct Badge {
    bool done = false;
    std::vector<uint32_t> px;
    int w = 0, h = 0;
};
std::mutex g_badge_lock;
std::map<std::string, Badge> g_badges;
std::deque<std::string> g_badge_queue;
HANDLE g_badge_event;


// one request: status and body (status < 0: no connection, rc_client retries)
int http(HINTERNET session, const std::string& url, const std::string& post, const std::string& type, std::string& body) {
    std::wstring wurl = pctext::W(url);
    URL_COMPONENTS uc = {};
    uc.dwStructSize = sizeof(uc);
    wchar_t host[256] = {}, path[2048] = {};
    uc.lpszHostName = host;
    uc.dwHostNameLength = 256;
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = 2048;
    wchar_t extra[2048] = {};
    uc.lpszExtraInfo = extra;
    uc.dwExtraInfoLength = 2048;
    if (!WinHttpCrackUrl(wurl.c_str(), 0, 0, &uc)) return -1;
    std::wstring full = std::wstring(path) + extra;
    HINTERNET con = WinHttpConnect(session, host, uc.nPort, 0);
    if (!con) return -1;
    DWORD flags = uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET req = WinHttpOpenRequest(con, post.empty() ? L"GET" : L"POST", full.c_str(), nullptr, WINHTTP_NO_REFERER,
                                       WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    int status = -1;
    if (req) {
        std::wstring headers;
        if (!post.empty()) headers = L"Content-Type: " + pctext::W(type.empty() ? "application/x-www-form-urlencoded" : type);
        BOOL ok = WinHttpSendRequest(req, headers.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : headers.c_str(),
                                     headers.empty() ? 0 : static_cast<DWORD>(-1L),
                                     post.empty() ? WINHTTP_NO_REQUEST_DATA : const_cast<char*>(post.data()),
                                     static_cast<DWORD>(post.size()), static_cast<DWORD>(post.size()), 0) &&
                  WinHttpReceiveResponse(req, nullptr);
        if (ok) {
            DWORD code = 0, len = sizeof(code);
            WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                                &code, &len, WINHTTP_NO_HEADER_INDEX);
            status = static_cast<int>(code);
            for (;;) {
                DWORD avail = 0;
                if (!WinHttpQueryDataAvailable(req, &avail) || avail == 0) break;
                std::string chunk(avail, '\0');
                DWORD got = 0;
                if (!WinHttpReadData(req, &chunk[0], avail, &got) || got == 0) break;
                body.append(chunk.data(), got);
            }
        }
        WinHttpCloseHandle(req);
    }
    WinHttpCloseHandle(con);
    return status;
}

// rc_client's requests: three senders, as the Thor app has (a slow answer
// does not hold the others back)
void worker() {
    for (;;) {
        int id;
        std::string url, post, type, body;
        if (!ra::next_request(id, url, post, type)) continue;
        int status = g_session ? http(g_session, url, post, type, body) : -1;
        std::lock_guard<std::mutex> l(g_lock);
        g_answers.push_back({id, status, body});
    }
}

// a PNG from the server, decoded by GDI+ to ARGB words
bool decode(const std::string& data, Badge& b) {
    IStream* st = SHCreateMemStream(reinterpret_cast<const BYTE*>(data.data()), static_cast<UINT>(data.size()));
    if (!st) return false;
    bool ok = false;
    {
        Gdiplus::Bitmap bmp(st);
        if (bmp.GetLastStatus() == Gdiplus::Ok) {
            int w = static_cast<int>(bmp.GetWidth()), h = static_cast<int>(bmp.GetHeight());
            Gdiplus::Rect r(0, 0, w, h);
            Gdiplus::BitmapData d;
            if (w > 0 && h > 0 && bmp.LockBits(&r, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &d) == Gdiplus::Ok) {
                b.px.resize(static_cast<size_t>(w) * h);
                for (int y = 0; y < h; y++)
                    memcpy(&b.px[static_cast<size_t>(y) * w], static_cast<const char*>(d.Scan0) + y * d.Stride, w * 4);
                bmp.UnlockBits(&d);
                b.w = w, b.h = h;
                ok = true;
            }
        }
    }
    st->Release();
    return ok;
}

void badge_worker() {
    Gdiplus::GdiplusStartupInput in;
    ULONG_PTR token;
    Gdiplus::GdiplusStartup(&token, &in, nullptr);
    for (;;) {
        WaitForSingleObject(g_badge_event, INFINITE);
        for (;;) {
            std::string url;
            {
                std::lock_guard<std::mutex> l(g_badge_lock);
                if (g_badge_queue.empty()) break;
                url = g_badge_queue.front();
                g_badge_queue.pop_front();
            }
            std::string body;
            Badge b;
            if (!(g_session && http(g_session, url, "", "", body) == 200 && decode(body, b)))
                pc_log("RetroAchievements: badge failed: %s", url.c_str());
            b.done = true;
            std::lock_guard<std::mutex> l(g_badge_lock);
            g_badges[url] = std::move(b);
        }
    }
}

// the HUD's badge source (hud_native.cpp: native_ra_badge)
bool badge(const std::string& url, std::vector<uint32_t>& px, int& w, int& h) {
    if (url.empty()) return false;
    std::lock_guard<std::mutex> l(g_badge_lock);
    auto it = g_badges.find(url);
    if (it == g_badges.end()) {
        g_badges[url];
        g_badge_queue.push_back(url);
        SetEvent(g_badge_event);
        return false;
    }
    if (!it->second.done || it->second.px.empty()) return false;
    px = it->second.px, w = it->second.w, h = it->second.h;
    return true;
}

std::string events() { return ra::take_events(); }

// answers in, rc_client's frame or idle work, a new login kept
void tick(bool frame) {
    std::deque<Answer> a;
    {
        std::lock_guard<std::mutex> l(g_lock);
        a.swap(g_answers);
    }
    for (Answer& x : a) ra::response(x.id, x.status, x.body);
    if (frame)
        ra::frame();
    else
        ra::idle();
    // a new login's token kept (looked for twice a second: status() builds its text)
    static int s_n;
    if (++s_n % 30) return;
    std::string st = ra::status();
    if (st.size() > 2 && st[0] == '2') {
        size_t a1 = st.find('\t'), a2 = st.find('\t', a1 + 1), a3 = st.find('\t', a2 + 1);
        std::string user = st.substr(a1 + 1, a2 - a1 - 1), token = st.substr(a2 + 1, a3 - a2 - 1);
        if (!token.empty() && token != g_saved_token) {
            pcsettings::set_text("ra", "user", user);
            pcsettings::set_text("ra", "token", token);
            g_saved_token = token;
            pc_log("RetroAchievements: logged in as %s", user.c_str());
        }
    }
}

}  // namespace

void start() {
    ra::init(rt_dir());
    // the ROM the game runs from (data\dqv.nds, or --rom); its short name, as
    // rcheevos opens it with fopen (a narrow, ANSI path)
    wchar_t s[MAX_PATH];
    DWORD n = GetShortPathNameW(pcrom::path().c_str(), s, MAX_PATH);
    std::wstring w = n && n < MAX_PATH ? std::wstring(s, n) : pcrom::path();
    ra::set_rom(std::string(w.begin(), w.end()));
    g_started = true;
    std::wstring agent = pctext::W(ra::user_agent(windows_name()));  // "DQVRecompiled/0.1.0 (Windows 11) rcheevos/x.y"
    g_session = WinHttpOpen(agent.c_str(), WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
                            WINHTTP_NO_PROXY_BYPASS, 0);
    for (int i = 0; i < 3; i++) std::thread(worker).detach();
    g_badge_event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    std::thread(badge_worker).detach();
    pchud::set_ra_source(events, badge);
    std::string user = pcsettings::text("ra", "user", ""), token = pcsettings::text("ra", "token", "");
    g_saved_token = token;
    if (!user.empty() && !token.empty()) ra::login_token(user, token);
}

void frame() {
    if (g_started) tick(true);
}

void login(const std::string& user, const std::string& password) {
    if (g_started) ra::login(user, password);
}

void logout() {
    if (!g_started) return;
    ra::logout();
    pcsettings::set_text("ra", "user", "");
    pcsettings::set_text("ra", "token", "");
    g_saved_token.clear();
}

void idle() {
    if (g_started) tick(false);
}

}  // namespace pcra
