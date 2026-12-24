// PC host: updates from the port's GitHub releases (pc_update.h)
#include "pc_update.h"
#include "pc_settings.h"
#include "pc_text.h"
#include "romcheck.h"
#include "version.h"

#include <windows.h>
#include <bcrypt.h>
#include <winhttp.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

namespace pcupdate {
namespace {

using pctext::U8;
using pctext::W;

const char LATEST[] = "https://api.github.com/repos/peepums-de/dqv-recomp/releases/latest";
const char DOWNLOADS[] = "https://github.com/peepums-de/dqv-recomp/releases/download/";
const char ASSET_END[] = "-windows.zip";
const long long EVERY = 6 * 60 * 60;       // seconds between launch checks
const size_t MAX_BYTES = 256u << 20;       // (a release is about 2 MB)
const size_t NOTE_LINES = 8, NOTE_CHARS = 140;

struct Release {
    std::string version, notes, url, sha256;
    u64 size = 0;
};

std::mutex g_lock;  // g_info, g_release
Info g_info;
Release g_release;
std::atomic<bool> g_cancel;
bool g_at_launch;  // the running check is the launch's (main thread)

// ------------------------------------------------------------------- JSON
// Just enough to read the API's answer: a tree of values
struct Json {
    char type = 0;  // { [ " or a plain word's first letter
    std::string text;
    std::vector<std::pair<std::string, Json>> items;
    const Json* get(const char* key) const {
        for (const auto& i : items)
            if (i.first == key) return &i.second;
        return nullptr;
    }
    std::string str(const char* key) const {
        const Json* j = get(key);
        return j && j->type == '"' ? j->text : std::string();
    }
};

struct Reader {
    const char *p, *end;
    void space() {
        while (p < end && (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t')) p++;
    }
    bool hex4(unsigned& v) {
        if (end - p < 4) return false;
        v = 0;
        for (int i = 0; i < 4; i++) {
            char c = *p++;
            int d = c >= '0' && c <= '9' ? c - '0' : (c | 32) >= 'a' && (c | 32) <= 'f' ? (c | 32) - 'a' + 10 : -1;
            if (d < 0) return false;
            v = v * 16 + static_cast<unsigned>(d);
        }
        return true;
    }
    bool string(std::string& s) {
        if (p >= end || *p != '"') return false;
        p++;
        while (p < end && *p != '"') {
            if (*p != '\\') {
                s += *p++;
                continue;
            }
            if (++p >= end) return false;
            char c = *p++;
            if (c == 'n') s += '\n';
            else if (c == 't') s += ' ';
            else if (c == 'r' || c == 'b' || c == 'f') continue;
            else if (c == 'u') {
                unsigned v;
                if (!hex4(v)) return false;
                if (v < 0x80) s += static_cast<char>(v);  // (others left out: notes are shown in plain letters)
            } else s += c;
        }
        if (p >= end) return false;
        p++;
        return true;
    }
    bool value(Json& j, int depth) {
        space();
        if (p >= end || depth > 32) return false;
        j.type = *p;
        if (*p == '"') return string(j.text);
        if (*p == '{' || *p == '[') {
            const char close = *p == '{' ? '}' : ']';
            p++;
            space();
            if (p < end && *p == close) return p++, true;
            for (;;) {
                std::pair<std::string, Json> item;
                space();
                if (close == '}') {
                    if (!string(item.first)) return false;
                    space();
                    if (p >= end || *p++ != ':') return false;
                }
                if (!value(item.second, depth + 1)) return false;
                j.items.push_back(std::move(item));
                space();
                if (p >= end) return false;
                char c = *p++;
                if (c == close) return true;
                if (c != ',') return false;
            }
        }
        const char* from = p;  // a number, true, false, null
        while (p < end && !strchr(",]} \n\r\t", *p)) p++;
        j.text.assign(from, p);
        return p > from;
    }
};

// ---------------------------------------------------------------- versions
void parts(const std::string& v, int out[3]) {
    const char* s = v.c_str();
    if (*s == 'v' || *s == 'V') s++;
    for (int i = 0; i < 3; i++) {
        out[i] = 0;
        while (*s >= '0' && *s <= '9' && out[i] < 100000000) out[i] = out[i] * 10 + (*s++ - '0');
        while (*s && *s != '.') s++;
        if (*s) s++;
    }
}

bool newer(const std::string& a, const std::string& b) {
    int x[3], y[3];
    parts(a, x);
    parts(b, y);
    for (int i = 0; i < 3; i++)
        if (x[i] != y[i]) return x[i] > y[i];
    return false;
}

// the release's notes cut to a few plain lines (markdown's marks taken off)
std::string plain_notes(const std::string& body) {
    std::string out;
    size_t n = 0;
    for (std::string l : pctext::split(body, '\n')) {
        std::string s;
        for (char c : l)
            if (c >= ' ' && c < 0x7F && c != '`' && c != '*') s += c;
        size_t from = s.find_first_not_of("# ");
        if (from == std::string::npos) continue;
        s = s.substr(from);
        if (l.compare(0, 2, "* ") == 0) s = "- " + s;
        if (s.size() > NOTE_CHARS) s = s.substr(0, NOTE_CHARS - 3) + "...";
        if (n++ == NOTE_LINES) return out + "\n...";
        out += (out.empty() ? "" : "\n") + s;
    }
    return out;
}

// -------------------------------------------------------------------- HTTP
struct Internet {
    HINTERNET h;
    explicit Internet(HINTERNET x) : h(x) {}
    ~Internet() {
        if (h) WinHttpCloseHandle(h);
    }
    Internet(const Internet&) = delete;
    Internet& operator=(const Internet&) = delete;
};

// GET url into body; total (may be 0) is for the progress. The HTTP status,
// or -1 (no connection, cut off, cancelled, more than limit bytes)
int get(const std::string& url, std::string& body, size_t limit, u64 total) {
    std::wstring wurl = W(url);
    wchar_t host[256] = {}, path[2048] = {}, extra[2048] = {};
    URL_COMPONENTS uc = {};
    uc.dwStructSize = sizeof(uc);
    uc.lpszHostName = host, uc.dwHostNameLength = 256;
    uc.lpszUrlPath = path, uc.dwUrlPathLength = 2048;
    uc.lpszExtraInfo = extra, uc.dwExtraInfoLength = 2048;
    if (!WinHttpCrackUrl(wurl.c_str(), 0, 0, &uc)) return -1;
    Internet session(WinHttpOpen(L"DQVRecompiled/" L"" DQV_VERSION, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                 WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session.h) return -1;
    WinHttpSetTimeouts(session.h, 15000, 15000, 30000, 30000);
    Internet con(WinHttpConnect(session.h, host, uc.nPort, 0));
    if (!con.h) return -1;
    Internet req(WinHttpOpenRequest(con.h, L"GET", (std::wstring(path) + extra).c_str(), nullptr, WINHTTP_NO_REFERER,
                                    WINHTTP_DEFAULT_ACCEPT_TYPES,
                                    uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0));
    if (!req.h || !WinHttpSendRequest(req.h, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
        !WinHttpReceiveResponse(req.h, nullptr))
        return -1;
    DWORD status = 0, len = sizeof(status);
    WinHttpQueryHeaders(req.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                        &status, &len, WINHTTP_NO_HEADER_INDEX);
    for (;;) {
        DWORD avail = 0, got = 0;
        if (g_cancel || !WinHttpQueryDataAvailable(req.h, &avail)) return -1;
        if (avail == 0) return static_cast<int>(status);
        std::string chunk(avail, '\0');
        if (!WinHttpReadData(req.h, &chunk[0], avail, &got)) return -1;
        if (got == 0) return static_cast<int>(status);
        body.append(chunk.data(), got);
        if (body.size() > limit) return -1;
        if (total) {
            std::lock_guard<std::mutex> l(g_lock);
            g_info.got = body.size();
        }
    }
}

std::string sha256_hex(const std::string& s) {
    unsigned char d[32];
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    bool ok = BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) == 0 &&
              BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0) == 0 &&
              BCryptHashData(hash, reinterpret_cast<PUCHAR>(const_cast<char*>(s.data())), static_cast<ULONG>(s.size()), 0) == 0 &&
              BCryptFinishHash(hash, d, sizeof(d), 0) == 0;
    if (hash) BCryptDestroyHash(hash);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    std::string out;
    char b[3];
    for (int i = 0; ok && i < 32; i++) {
        snprintf(b, sizeof(b), "%02x", d[i]);
        out += b;
    }
    return out;
}

// ------------------------------------------------------------------- files
std::wstring zip_path(const std::wstring& data) { return data + L"\\update.zip"; }

bool read_file(const std::wstring& path, std::vector<uint8_t>& out) {
    FILE* f = _wfopen(path.c_str(), L"rb");
    if (!f) return false;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    out.resize(n > 0 ? static_cast<size_t>(n) : 0);
    bool ok = n > 0 && fread(out.data(), 1, out.size(), f) == out.size();
    fclose(f);
    return ok;
}

bool write_file(const std::wstring& path, const void* p, size_t n) {
    FILE* f = _wfopen(path.c_str(), L"wb");
    if (!f) return false;
    bool ok = fwrite(p, 1, n, f) == n;
    ok = fclose(f) == 0 && ok;
    if (!ok) DeleteFileW(path.c_str());
    return ok;
}

std::wstring exe_path() {
    wchar_t b[2048];
    DWORD n = GetModuleFileNameW(nullptr, b, 2048);
    return n > 0 && n < 2048 ? std::wstring(b, n) : std::wstring();
}

// ----------------------------------------------------------------- workers
const char* test_url() { return test_env("DQV_UPDATE_URL"); }  // (test builds: another address to ask)

void check_worker() {
    std::string body;
    Release r;
    Json j;
    int status = get(test_url() ? test_url() : LATEST, body, 4u << 20, 0);
    Reader in = {body.data(), body.data() + body.size()};
    bool ok = status == 200 && in.value(j, 0) && j.type == '{';
    if (ok) {
        r.version = j.str("tag_name");
        if (!r.version.empty() && (r.version[0] == 'v' || r.version[0] == 'V')) r.version.erase(0, 1);
        r.notes = plain_notes(j.str("body"));
        if (const Json* assets = j.get("assets"))
            for (const auto& i : assets->items) {
                const std::string name = i.second.str("name"), digest = i.second.str("digest");
                const size_t e = strlen(ASSET_END);
                if (name.size() < e || name.compare(name.size() - e, e, ASSET_END) != 0) continue;
                r.url = i.second.str("browser_download_url");
                if (const Json* size = i.second.get("size")) r.size = strtoull(size->text.c_str(), nullptr, 10);
                if (digest.compare(0, 7, "sha256:") == 0) r.sha256 = digest.substr(7);
                break;
            }
        ok = !r.version.empty();
    }
    const bool update = ok && newer(r.version, DQV_VERSION);
    // only from this project's releases, and only with a size and checksum to check it by
    const bool usable = (test_url() || r.url.compare(0, strlen(DOWNLOADS), DOWNLOADS) == 0) && r.sha256.size() == 64 &&
                        r.size > 0 && r.size <= MAX_BYTES;
    pc_log("update: this is %s, the latest is %s (status %d%s)", DQV_VERSION, ok ? r.version.c_str() : "unknown", status,
           update && !usable ? ", no download for Windows" : "");
    std::lock_guard<std::mutex> l(g_lock);
    g_release = r;
    g_info.version = r.version;
    g_info.notes = r.notes;
    g_info.total = r.size;
    g_info.state = !ok ? CHECK_FAILED : update && usable ? AVAILABLE : UP_TO_DATE;
}

void download_worker(Release r, std::wstring data) {
    std::string body, error;
    int status = get(r.url, body, static_cast<size_t>(r.size), r.size);
    if (g_cancel) {
        std::lock_guard<std::mutex> l(g_lock);
        g_info.state = AVAILABLE;
        return;
    }
    if (status != 200) error = status < 0 ? "The download was cut off." : "The server answered " + std::to_string(status) + ".";
    else if (body.size() != r.size || sha256_hex(body) != r.sha256) error = "The download is damaged (its checksum is wrong).";
    else if (!write_file(zip_path(data), body.data(), body.size())) error = "The download could not be written to the data folder.";
    pc_log("update: download of %s: %s", r.version.c_str(), error.empty() ? "ok" : error.c_str());
    std::lock_guard<std::mutex> l(g_lock);
    g_info.error = error;
    g_info.state = error.empty() ? READY : DOWNLOAD_FAILED;
}

void begin_check() {
    char now[32];
    snprintf(now, sizeof(now), "%lld", static_cast<long long>(time(nullptr)));
    pcsettings::set_text("update", "last_check", now);
    {
        std::lock_guard<std::mutex> l(g_lock);
        g_info = Info();
        g_info.state = CHECKING;
    }
    g_cancel = false;
    std::thread(check_worker).detach();
}

}  // namespace

bool enabled() { return kRelease || test_url(); }

Info info() {
    std::lock_guard<std::mutex> l(g_lock);
    return g_info;
}

void start() {
    if (!enabled()) return;
    const long long now = time(nullptr), last = strtoll(pcsettings::text("update", "last_check", "0").c_str(), nullptr, 10);
    if (last <= now && now - last < EVERY) return;
    g_at_launch = true;
    begin_check();
}

bool take_offer() {
    if (!g_at_launch) return false;
    const Info i = info();
    if (i.state == CHECKING) return false;
    g_at_launch = false;
    return i.state == AVAILABLE && pcsettings::text("update", "skipped", "") != i.version;
}

void check() {
    g_at_launch = false;
    const State s = info().state;
    if (s != CHECKING && s != DOWNLOADING && s != READY) begin_check();
}

void download() {
    Release r;
    {
        std::lock_guard<std::mutex> l(g_lock);
        if (g_info.state != AVAILABLE && g_info.state != DOWNLOAD_FAILED) return;
        g_info.state = DOWNLOADING;
        g_info.got = 0;
        r = g_release;
    }
    g_cancel = false;
    std::thread(download_worker, r, pc_data_dir()).detach();
}

void cancel() { g_cancel = true; }

void skip() { pcsettings::set_text("update", "skipped", info().version); }

void install() { pc_quit(PC_EXIT_UPDATE); }

// ------------------------------------------------------- the outer process
void clean_up() {
    const std::wstring old = exe_path() + L".old";
    // (just after an update the replaced program may still be closing)
    for (int i = 0; i < 20 && GetFileAttributesW(old.c_str()) != INVALID_FILE_ATTRIBUTES && !DeleteFileW(old.c_str()); i++)
        Sleep(100);
}

bool apply(const std::wstring& data, std::string& why) {
    const std::wstring exe = exe_path(), fresh = exe + L".new", old = exe + L".old", zip = zip_path(data);
    std::vector<uint8_t> z, file;
    std::string ignored;
    if (exe.empty() || !read_file(zip, z) || !romcheck::unzip_file(z.data(), z.size(), "/dqv.exe", MAX_BYTES, file, ignored) ||
        file.size() < 2 || file[0] != 'M' || file[1] != 'Z') {
        DeleteFileW(zip.c_str());
        why = "The downloaded update could not be opened.";
        return false;
    }
    DeleteFileW(old.c_str());
    // a running program can be renamed, not written over
    if (!write_file(fresh, file.data(), file.size())) {
        why = "The game's folder cannot be written to.";
        return false;
    }
    if (!MoveFileExW(exe.c_str(), old.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(fresh.c_str());
        why = "The game's program file could not be replaced.";
        return false;
    }
    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};
    std::wstring line = GetCommandLineW();
    SetEnvironmentVariableW(L"DQV_GAME_PROCESS", nullptr);  // (run_child set it for the game's process)
    if (!MoveFileExW(fresh.c_str(), exe.c_str(), 0) ||
        !CreateProcessW(exe.c_str(), &line[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        MoveFileExW(old.c_str(), exe.c_str(), MOVEFILE_REPLACE_EXISTING);  // back as it was
        DeleteFileW(fresh.c_str());
        why = "The new version could not be started.";
        return false;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    // the texts that come with it (portable.txt is left out: it decides where
    // the saves are, and the owner may have removed it)
    const std::wstring dir = exe.substr(0, exe.find_last_of(L"\\/") + 1);
    for (const char* name : {"README.txt", "LICENSE.txt", "THIRD_PARTY_NOTICES.txt"})
        if (romcheck::unzip_file(z.data(), z.size(), (std::string("/") + name).c_str(), 16u << 20, file, ignored))
            write_file(dir + W(name), file.data(), file.size());
    DeleteFileW(zip.c_str());
    return true;
}

}  // namespace pcupdate
