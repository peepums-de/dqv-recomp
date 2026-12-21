// PC host: the Thor runtime's hooks on game functions (hooks_pc.cpp) and its
// calls into the game by retail address (callgame_pc.cpp)
#pragma once
#include "pc_host.h"

namespace pchooks {
// Each hooked function's *_original (rt.h) holds a magic number on the PC:
// ORIGINAL_BASE + 0x10 * n. A handler resuming there, or dq_call_game on
// it, runs the real function (its __real_ name). r: the four argument
// words, stack: the rest (may be null for functions of four or fewer).
constexpr u32 ORIGINAL_BASE = 0xF0000000u, ORIGINAL_END = 0xF0001000u;
bool call_original(u32 pc, const u32* r, const u32* stack, u32* result);  // false: not an original
// Handlers running now (nested: a handler's game call reaching another hook);
// os::game_sp gives each level its own scratch (runtime_glue.cpp)
extern int depth;
}  // namespace pchooks
