// Forced into every game file of the PC build (tools/configure_pc.py).
#pragma once
#define DQ5_PC 1
// parked functions: their C (the asm bodies are ARM)
#define NONMATCHING 1
// the game's main (src/main/main.cpp: void main(void)), called by the PC host
#define main dq_game_main
// the PC platform functions (pc/include/pc_platform.h)
#include "pc_platform.h"
// a game function the PC host hooks (pc/hooks.txt) stays a call: never inlined
#define PC_HOOKABLE __attribute__((noinline, used))  // (used: a static one keeps the C calling convention)
// The DS's division routines (_s32_div_f, _u32_div_f) divide by zero without
// a fault: the quotient is the dividend, the remainder 0. x86 traps, so game
// code the PC reaches with a zero divisor uses these (under #ifdef DQ5_PC).
static inline int PC_DsMod(int a, int b) { return b == 0 || b == -1 ? 0 : a % b; }
