// The Thor's native build: pc_plat.h on Android (and Linux, for the test
// harness), and the DS's address ranges in this process (pcmem::reserve).
#include "pc_plat.h"
#include "pc_host.h"
#include "../../runtime/pre/clear_of_messages.h"

#include <dlfcn.h>
#include <fcntl.h>
#include <link.h>
#include <pthread.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <mutex>

#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif

namespace pcplat {

namespace {
std::string utf8(const std::wstring& w) {
    std::string s;
    for (wchar_t c : w) {
        unsigned u = static_cast<unsigned>(c);
        if (u < 0x80) s += static_cast<char>(u);
        else if (u < 0x800) s += static_cast<char>(0xC0 | u >> 6), s += static_cast<char>(0x80 | (u & 0x3F));
        else if (u < 0x10000)
            s += static_cast<char>(0xE0 | u >> 12), s += static_cast<char>(0x80 | ((u >> 6) & 0x3F)),
                s += static_cast<char>(0x80 | (u & 0x3F));
        else
            s += static_cast<char>(0xF0 | u >> 18), s += static_cast<char>(0x80 | ((u >> 12) & 0x3F)),
                s += static_cast<char>(0x80 | ((u >> 6) & 0x3F)), s += static_cast<char>(0x80 | (u & 0x3F));
    }
    return s;
}
}  // namespace

uint64_t ticks() {
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<uint64_t>(ts.tv_sec) * 1000000000ull + static_cast<uint64_t>(ts.tv_nsec);
}

uint64_t ticks_per_second() { return 1000000000ull; }

void sleep_ms(unsigned ms) {
    timespec ts{static_cast<time_t>(ms / 1000), static_cast<long>(ms % 1000) * 1000000L};
    nanosleep(&ts, nullptr);
}

LocalTime local_time() {
    time_t now = time(nullptr);
    tm t;
    localtime_r(&now, &t);
    return {t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_wday, t.tm_hour, t.tm_min, t.tm_sec};
}

// ---- fibers (fiber_arm.S)
struct Fiber {
    void* sp = nullptr;       // while it does not run
    void* stack = nullptr;    // its mapping (null: the thread's own stack)
    size_t size = 0;
    void (*fn)(void*) = nullptr;
    void* arg = nullptr;
};

extern "C" {
void dq_fiber_switch(void** save_sp, void* load_sp);
void dq_fiber_boot();
[[noreturn]] void dq_fiber_start(Fiber* f) {
    f->fn(f->arg);
    pc_fatal("a fiber's function returned");
}
}

namespace {
Fiber* g_current;
constexpr size_t GUARD = 0x4000;
constexpr int MAX_FIBERS = 64;
Fiber* g_fibers[MAX_FIBERS];  // those with a stack of their own (is_host_address)
uintptr_t g_thread_lo, g_thread_hi;  // the game thread's own stack
}  // namespace

void* fiber_from_thread() {
    Fiber* f = new Fiber;
    g_current = f;
    pthread_attr_t attr;
    if (pthread_getattr_np(pthread_self(), &attr) == 0) {
        void* base = nullptr;
        size_t size = 0;
        pthread_attr_getstack(&attr, &base, &size);
        pthread_attr_destroy(&attr);
        g_thread_lo = reinterpret_cast<uintptr_t>(base);
        g_thread_hi = g_thread_lo + size;
    }
    return f;
}

void* fiber_create(size_t stack_bytes, void (*fn)(void*), void* arg) {
    Fiber* f = new Fiber;
    f->size = (stack_bytes + GUARD + 0xFFF) & ~static_cast<size_t>(0xFFF);
    // (clear of the message numbers: a menu text on the stack is told from one)
    f->stack = dq5_map_clear_of_messages(f->size, PROT_READ | PROT_WRITE);
    if (f->stack == MAP_FAILED) pc_fatal("no memory for a thread's stack (%zu bytes)", f->size);
    mprotect(f->stack, GUARD, PROT_NONE);  // (an overflow faults instead of writing below)
    f->fn = fn;
    f->arg = arg;
    // the first switch pops d8-d15, r4-r11 and lr: r4 the fiber, lr the boot code
    uint32_t* top = reinterpret_cast<uint32_t*>(static_cast<char*>(f->stack) + f->size);
    uint32_t* sp = top - 25;  // 16 words of d8-d15, 8 of r4-r11, lr
    memset(sp, 0, 25 * 4);
    sp[16] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(f));
    sp[24] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&dq_fiber_boot));
    f->sp = sp;
    for (Fiber*& s : g_fibers)
        if (!s) {
            s = f;
            break;
        }
    return f;
}

void fiber_switch(void* fiber) {
    Fiber* to = static_cast<Fiber*>(fiber);
    Fiber* from = g_current;
    if (to == from) return;
    g_current = to;
    dq_fiber_switch(&from->sp, to->sp);
}

void* fiber_current() { return g_current; }

void fiber_delete(void* fiber) {
    Fiber* f = static_cast<Fiber*>(fiber);
    for (Fiber*& s : g_fibers)
        if (s == f) s = nullptr;
    if (f->stack) munmap(f->stack, f->size);
    delete f;
}

// ---- files
Read read_file_or_why(const std::wstring& path, std::vector<uint8_t>& out) {
    FILE* f = fopen(utf8(path).c_str(), "rb");
    if (!f) {
        const int e = errno;
        if (e == ENOENT) return Read::MISSING;
        pc_log("cannot open %s: %s", utf8(path).c_str(), strerror(e));
        return Read::FAILED;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    bool ok = size >= 0 && size <= 64 * 1024 * 1024;
    if (ok) {
        out.resize(static_cast<size_t>(size));
        ok = out.empty() || fread(out.data(), 1, out.size(), f) == out.size();
    }
    fclose(f);
    return ok ? Read::OK : Read::FAILED;
}

bool read_file(const std::wstring& path, std::vector<uint8_t>& out) { return read_file_or_why(path, out) == Read::OK; }

bool ask_save_again() { return false; }

bool write_file(const std::wstring& path, const std::vector<uint8_t>& bytes) {
    std::string p = utf8(path), tmp = p + ".tmp";
    int fd = open(tmp.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0660);
    if (fd < 0) return false;
    size_t done = 0;
    bool ok = true;
    while (ok && done < bytes.size()) {
        ssize_t n = write(fd, bytes.data() + done, bytes.size() - done);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) ok = false;
        else done += static_cast<size_t>(n);
    }
    ok = ok && fsync(fd) == 0;
    close(fd);
    if (ok) ok = rename(tmp.c_str(), p.c_str()) == 0;
    if (!ok) unlink(tmp.c_str());
    return ok;
}

FILE* open_file(const std::wstring& path, const char* mode) { return fopen(utf8(path).c_str(), mode); }

const uint8_t* map_file(const std::wstring& path, uint32_t& size) {
    int fd = open(utf8(path).c_str(), O_RDONLY);
    if (fd < 0) return nullptr;
    struct stat st;
    if (fstat(fd, &st) != 0 || st.st_size <= 0) {
        close(fd);
        return nullptr;
    }
    void* p = mmap(nullptr, static_cast<size_t>(st.st_size), PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);
    if (p == MAP_FAILED) return nullptr;
    size = static_cast<uint32_t>(st.st_size);
    return static_cast<const uint8_t*>(p);
}

std::string narrow_path(const std::wstring& path) { return utf8(path); }

void exit_process(int code) { _exit(code); }

// ---- the program's own image (the library this code is in) and stacks
namespace {
uintptr_t g_image_lo, g_image_hi;
int find_image(dl_phdr_info* info, size_t, void* self) {
    uintptr_t lo = ~static_cast<uintptr_t>(0), hi = 0, me = reinterpret_cast<uintptr_t>(self);
    for (int i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)& ph = info->dlpi_phdr[i];
        if (ph.p_type != PT_LOAD) continue;
        uintptr_t a = info->dlpi_addr + ph.p_vaddr;
        lo = a < lo ? a : lo;
        hi = a + ph.p_memsz > hi ? a + ph.p_memsz : hi;
    }
    if (me < lo || me >= hi) return 0;
    g_image_lo = lo, g_image_hi = hi;
    return 1;
}
}  // namespace

bool is_host_address(uint32_t address) {
    if (!g_image_hi) {
        dl_iterate_phdr(find_image, reinterpret_cast<void*>(&find_image));
        // over the game's message numbers, a menu's texts come out empty
        // (runtime/pre/clear_of_messages.h; libdq5pre.so places the image)
        bool clash = dq5_msg_window_end(g_image_lo, g_image_hi) != 0;
        pc_log("the program's image at %08x-%08x%s", static_cast<u32>(g_image_lo), static_cast<u32>(g_image_hi),
               clash ? ": over the message numbers, menu texts will be missing" : "");
    }
    uintptr_t a = address;
    if (a >= g_image_lo && a < g_image_hi) return true;
    if (a >= g_thread_lo && a < g_thread_hi) return true;
    for (Fiber* f : g_fibers)
        if (f && a >= reinterpret_cast<uintptr_t>(f->stack) && a < reinterpret_cast<uintptr_t>(f->stack) + f->size) return true;
    return false;
}

}  // namespace pcplat

// ------------------------------------------------------------------ memory
namespace pcmem {
namespace {
struct Range {
    u32 addr, size;
    const char* what;
};
const Range kRanges[] = {
    {0x01FF0000, 0x00010000, "ITCM"},
    {0x02000000, 0x00400000, "main RAM"},
    {0x027E0000, 0x00020000, "DTCM and the system area"},
    {0x04000000, 0x00010000, "registers"},
    {0x04100000, 0x00010000, "registers (IPC, card)"},
    {0x05000000, 0x00010000, "palettes"},
    // VRAM: only where the DS has some (GBATEK, "DS Memory Control - VRAM"; kVramGaps below)
    {0x06000000, 0x00080000, "VRAM, engine A's backgrounds"},
    {0x06200000, 0x00020000, "VRAM, engine B's backgrounds"},
    {0x06400000, 0x00040000, "VRAM, engine A's sprites"},
    {0x06600000, 0x00020000, "VRAM, engine B's sprites"},
    {0x06800000, 0x000B0000, "VRAM, the banks themselves"},
    {0x07000000, 0x00010000, "OAM"},
};
// The unused addresses between VRAM's parts: taken too where they are free. Android's own
// 32-bit program (app_process32) lies at an address chosen when the device starts, the
// same for every app until the next restart, and it can be here (seen on the Thor,
// 2026-12-29, at 061d0000: the game stopped at every start until this was a gap).
struct Gap {
    u32 from, to;
};
const Gap kVramGaps[] = {
    {0x06080000, 0x06200000}, {0x06220000, 0x06400000}, {0x06440000, 0x06600000}, {0x06620000, 0x06800000},
};

// What holds the addresses lo to hi, into the log (/proc/self/maps)
void log_there(u32 lo, u32 hi) {
    FILE* f = fopen("/proc/self/maps", "r");
    if (!f) return;
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        unsigned long a = 0, b = 0;
        if (sscanf(line, "%lx-%lx", &a, &b) != 2 || a >= hi || b <= lo) continue;
        line[strcspn(line, "\n")] = 0;
        pc_log("  there: %s", line);
    }
    fclose(f);
}
}  // namespace

bool reserve() {
    for (const Range& r : kRanges) {
        void* want = reinterpret_cast<void*>(static_cast<uintptr_t>(r.addr));
        void* got = mmap(want, r.size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (got == MAP_FAILED && errno == EINVAL)  // (a kernel before MAP_FIXED_NOREPLACE: the address as a hint)
            got = mmap(want, r.size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (got != want) {
            pc_log("cannot reserve %s at %08x (+%x): %s (got %p)", r.what, r.addr, r.size, strerror(errno), got);
            if (got != MAP_FAILED) munmap(got, r.size);
            log_there(r.addr, r.addr + r.size);
            return false;
        }
    }
    constexpr u32 STEP = 0x10000;
    int kept_out = 0;
    for (const Gap& g : kVramGaps)
        for (u32 a = g.from; a < g.to; a += STEP) {
            void* want = reinterpret_cast<void*>(static_cast<uintptr_t>(a));
            void* got = mmap(want, STEP, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
            if (got == want) continue;
            if (got != MAP_FAILED) munmap(got, STEP);
            if (!kept_out++) log_there(a, a + STEP);
        }
    if (kept_out) pc_log("%d of VRAM's unused 64 KB pieces are taken; the game does not use them", kept_out);
    return true;
}

bool reserve_in(void*) { return false; }  // (Windows: a child process)

}  // namespace pcmem
