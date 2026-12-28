// PC host: the parts of the DS the game's PC build needs, on Windows
// (docs/PC.md). Internal interface between the host's files.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

extern "C" {
#include "pc_platform.h"
}

// ------------------------------------------------------------------ memory
namespace pcmem {
constexpr u32 MAIN = 0x02000000, MAIN_SIZE = 0x400000;
constexpr u32 DTCM = 0x027E0000, SYS = 0x027F0000;
constexpr u32 OAM = 0x07000000;
bool reserve();  // the DS's address ranges in this process (call first)
bool reserve_in(void* process);  // ... in a child process started suspended
template <class T> inline T& at(u32 addr) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(addr)); }
inline u8* ptr(u32 addr) { return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr)); }
inline u32& reg32(u32 addr) { return at<u32>(addr); }
inline u16& reg16(u32 addr) { return at<u16>(addr); }
}  // namespace pcmem

// --------------------------------------------------------------------- ROM
namespace pcrom {
bool open(const std::wstring& path, std::string& error);  // maps the ROM file
const std::wstring& path();  // the file open() mapped
const u8* data();
bool read(u32 offset, void* dst, u32 len);
// The game's files by their path in the ROM's file system ("data/x.bin")
bool file(const std::string& path, std::vector<u8>& out);
bool file_range(u32 id, u32& start, u32& end);
}  // namespace pcrom

// ----------------------------------------------------------------- modules
namespace pcmod {
bool boot(std::string& error);  // ARM9 image, autoloads, system area, main's globals and constructors
}

// --------------------------------------------------------------------- CPU
namespace pccpu {
void init();  // the main fiber
u64 cycles();             // DS bus cycles (33.514 MHz) since boot
void add_cycles(u64 c);   // time passes (the frame boundary)
constexpr u64 CYCLES_PER_FRAME = 560190;  // 263 lines x 2130 cycles
}  // namespace pccpu

// ------------------------------------------------------------------- frame
namespace pcframe {
void begin();  // the frame boundary (PC_Halt): time to the VBlank, input, its interrupt requested
void end();    // after the VBlank's handlers: the picture
u64 count();    // frames since boot (the runtime's hw::frames)
void shot_ds(const std::wstring& path);  // the next frame's two DS screens, to a .bmp
}

// ------------------------------------------------------------------- ARM7
namespace pcarm7 {
void load_save();  // dqv.sav, before anything is shown; stops (pc_stop) when it is there but cannot be read
void init();
bool save_pending();  // the game wrote to its save a moment ago: more may follow, the file is not written yet
void save_retry();    // while no frames run (a screen open, the app away): a save that failed, tried again
bool recv(u32& word);  // a word for the ARM9's receive FIFO
void post(u32 tag, u32 data, bool err = false);  // queues a reply and requests the IPC interrupt
void frame();  // once a frame (touch, sound)
}

// Ends the game process (the save written first, if it changed)
[[noreturn]] void pc_quit(int code);

// -------------------------------------------------------------------- log
void pc_log(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
[[noreturn]] void pc_fatal(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
// The game cannot start, for a reason the player can act on: told on the screen (both systems)
[[noreturn]] void pc_stop(const char* why);
std::wstring pc_data_dir();  // where the built files and the save live
void pc_frame_done();         // the watchdog's sign of life (main.cpp), once a frame
// The game process's exit code that has the outer process start it again
// (the game waits to be switched off: the Thor app restarts there)
constexpr int PC_EXIT_RESTART = 0x5253;
// ... that has it show the setup first (Settings > General > Run the setup again)
constexpr int PC_EXIT_SETUP = 0x5354;
// ... that has it put a downloaded update in place and start it (update.cpp)
constexpr int PC_EXIT_UPDATE = 0x5550;
// ... after a crash (main.cpp on_crash; pc_fatal's is 2, with its own message)
constexpr int PC_EXIT_CRASH = 3;
