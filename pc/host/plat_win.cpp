// PC host: pc_plat.h on Windows.
#include "pc_plat.h"
#include "pc_host.h"

#include "version.h"

#include <windows.h>

namespace pcplat {

uint64_t ticks() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return static_cast<uint64_t>(t.QuadPart);
}

uint64_t ticks_per_second() {
    static LARGE_INTEGER f;
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    return static_cast<uint64_t>(f.QuadPart);
}

void sleep_ms(unsigned ms) { Sleep(ms); }

LocalTime local_time() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    return {t.wYear, t.wMonth, t.wDay, t.wDayOfWeek, t.wHour, t.wMinute, t.wSecond};
}

// ---- fibers
namespace {
struct Start {
    void (*fn)(void*);
    void* arg;
};
void WINAPI fiber_entry(void* p) {
    Start s = *static_cast<Start*>(p);
    delete static_cast<Start*>(p);
    s.fn(s.arg);
    pc_fatal("a fiber's function returned");
}
}  // namespace

void* fiber_from_thread() { return ConvertThreadToFiber(nullptr); }

void* fiber_create(size_t stack_bytes, void (*fn)(void*), void* arg) {
    void* f = CreateFiberEx(64 * 1024, stack_bytes, FIBER_FLAG_FLOAT_SWITCH, fiber_entry, new Start{fn, arg});
    if (!f) pc_fatal("CreateFiberEx failed (%lu)", GetLastError());
    return f;
}

void fiber_switch(void* fiber) { SwitchToFiber(fiber); }
void* fiber_current() { return GetCurrentFiber(); }
void fiber_delete(void* fiber) { DeleteFiber(fiber); }

// ---- files
bool write_file(const std::wstring& path, const std::vector<uint8_t>& bytes) {
    std::wstring tmp = path + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD done = 0;
    bool ok = WriteFile(h, bytes.data(), static_cast<DWORD>(bytes.size()), &done, nullptr) && done == bytes.size();
    ok = ok && FlushFileBuffers(h);
    CloseHandle(h);
    if (ok) ok = MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
    if (!ok) DeleteFileW(tmp.c_str());
    return ok;
}

Read read_file_or_why(const std::wstring& path, std::vector<uint8_t>& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                           nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        const DWORD e = GetLastError();
        if (e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND) return Read::MISSING;
        pc_log("cannot open %ls: error %lu", path.c_str(), e);
        return Read::FAILED;
    }
    LARGE_INTEGER size;
    bool ok = GetFileSizeEx(h, &size) && size.QuadPart <= 64 * 1024 * 1024;
    if (ok) {
        out.resize(static_cast<size_t>(size.QuadPart));
        DWORD done = 0;
        ok = out.empty() || (ReadFile(h, out.data(), static_cast<DWORD>(out.size()), &done, nullptr) && done == out.size());
    }
    CloseHandle(h);
    return ok ? Read::OK : Read::FAILED;
}

bool read_file(const std::wstring& path, std::vector<uint8_t>& out) { return read_file_or_why(path, out) == Read::OK; }

bool ask_save_again() {
    if (test_env("DQV_CONTROL")) return false;  // (test runs do not wait on a box)
    const std::wstring m = L"Your save could not be written to this folder:\n\n" + pc_data_dir() +
                           L"\n\nIf you close the game now, what you saved last is lost. Check that the disk is not full "
                           L"and that no other program is using dqv.sav, then choose Retry.";
    return MessageBoxW(nullptr, m.c_str(), L"Dragon Quest V Recompiled",
                       MB_RETRYCANCEL | MB_ICONWARNING | MB_TOPMOST | MB_SETFOREGROUND) == IDRETRY;
}

FILE* open_file(const std::wstring& path, const char* mode) {
    std::wstring m;
    for (const char* c = mode; *c; c++) m += static_cast<wchar_t>(*c);
    return _wfopen(path.c_str(), m.c_str());
}

const uint8_t* map_file(const std::wstring& path, uint32_t& size) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return nullptr;
    LARGE_INTEGER sz;
    GetFileSizeEx(f, &sz);
    HANDLE m = CreateFileMappingW(f, nullptr, PAGE_READONLY, 0, 0, nullptr);
    CloseHandle(f);
    if (!m) return nullptr;
    const uint8_t* p = static_cast<const uint8_t*>(MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0));
    CloseHandle(m);
    size = static_cast<uint32_t>(sz.QuadPart);
    return p;
}

// The path as the runtime's narrow (fopen) calls take it: its short name, so
// a folder with non-ASCII characters still works; the long name where the
// volume keeps no short names
std::string narrow_path(const std::wstring& path) {
    std::wstring w = path;
    wchar_t s[MAX_PATH];
    DWORD n = GetShortPathNameW(w.c_str(), s, MAX_PATH);
    if (n && n < MAX_PATH) w.assign(s, n);
    for (wchar_t c : w)
        if (c > 127) {
            pc_log("data folder: %ls has characters the runtime's files cannot use (no short name)", w.c_str());
            break;
        }
    return std::string(w.begin(), w.end());
}

void exit_process(int code) { ExitProcess(static_cast<UINT>(code)); }

bool is_host_address(uint32_t address) {
    MEMORY_BASIC_INFORMATION a, s;
    if (!VirtualQuery(reinterpret_cast<void*>(static_cast<uintptr_t>(address)), &a, sizeof(a)) || a.State != MEM_COMMIT)
        return false;
    if (a.AllocationBase == GetModuleHandleW(nullptr)) return true;
    VirtualQuery(&s, &s, sizeof(s));  // the stack this runs on (the game's fiber)
    return a.AllocationBase == s.AllocationBase;
}

}  // namespace pcplat
