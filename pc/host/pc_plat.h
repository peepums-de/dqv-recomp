// The host's operating system, for the files the Windows build (pc/host) and
// the Thor's native build (thor/host) share: time, fibers, files, the clock.
// Windows: plat_win.cpp; Android and Linux: thor/host/plat_posix.cpp.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

// How the host names the game's symbols, and a hooked function's two halves
// (Windows: tools/pc_objfix.py renames the function __real_<name> and the
// hook takes the name; ELF: the link wraps it, --wrap=<name>)
#ifdef _WIN32
#define PC_GAME_SYM(sym) __asm__("_" sym)
#define PC_REAL_SYM(sym) __asm__("___real_" sym)
#define PC_HOOK_SYM(sym) __asm__("_" sym)
#define PC_THISCALL __attribute__((thiscall))
#else
#define PC_GAME_SYM(sym) __asm__(sym)
#define PC_REAL_SYM(sym) __asm__("__real_" sym)
#define PC_HOOK_SYM(sym) __asm__("__wrap_" sym)
#define PC_THISCALL  // (ARM: `this` is the first argument word)
#endif

namespace pcplat {
// ---- time: a steady counter and its rate
uint64_t ticks();
uint64_t ticks_per_second();
void sleep_ms(unsigned ms);
// the local date and time (wday: 0 Sunday)
struct LocalTime {
    int year, month, day, wday, hour, minute, second;
};
LocalTime local_time();

// ---- fibers: the game's threads, each on its own stack, switched by hand
void* fiber_from_thread();  // the calling thread becomes a fiber (once)
void* fiber_create(size_t stack_bytes, void (*fn)(void*), void* arg);  // fn never returns
void fiber_switch(void* fiber);
void* fiber_current();
void fiber_delete(void* fiber);  // not the running one

// ---- files (whole, the write through a temporary file and a rename)
bool read_file(const std::wstring& path, std::vector<uint8_t>& out);
// ... telling a file that is not there from one that cannot be read now (locked, no rights)
enum class Read { OK, MISSING, FAILED };
Read read_file_or_why(const std::wstring& path, std::vector<uint8_t>& out);
// the save cannot be written and the game is about to end: true to try again
// (Windows asks the player; Android has nobody to ask by then)
bool ask_save_again();
bool write_file(const std::wstring& path, const std::vector<uint8_t>& bytes);
FILE* open_file(const std::wstring& path, const char* mode);
// a file mapped read-only; null: could not
const uint8_t* map_file(const std::wstring& path, uint32_t& size);
std::string narrow_path(const std::wstring& path);  // for fopen (Windows: the short name)

// ---- the process
[[noreturn]] void exit_process(int code);
// an address in the program's own image or on the running fiber's stack
// (not the DS's ranges): the game's string constants and stack texts
bool is_host_address(uint32_t address);
}  // namespace pcplat
