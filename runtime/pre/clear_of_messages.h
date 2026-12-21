// Memory clear of the game's message numbers (the Thor's native build).
//
// The game passes a menu text as one 32-bit value: a pointer to the string,
// or a message number, the type in the top four bits and the number in the
// rest (0xE00002EF "Continue your adventure.", 0xF0000000 + a sum of gold).
// MenuBgDraw.cpp's drawMenuText takes a value whose type is not 0 or whose
// number is under 0x00FFFFFF for a message, unless PC_IsHostAddress says it
// points into the program: the library's image, the game thread's stack, the
// fibers' stacks (thor/host/plat_posix.cpp). Android puts a 32-bit library
// at a different address each launch, often near 0xE0000000; when the
// library lay across 0xE0000000, every title menu message was taken for a
// pointer into it and its row came out empty (2026-11-26, on the Thor).
//
// So those three are placed by hand outside the first 16 MB of every 256 MB
// block (0x00000000-0x00FFFFFF ... 0xF0000000-0xF0FFFFFF): no message number
// is then ever inside the program. The library: runtime/pre/dq5pre.c.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>

#define DQ5_MSG_BLOCK 0x10000000ull   // a message type's block of addresses
#define DQ5_MSG_WINDOW 0x01000000ull  // its first 16 MB: the numbers

// the end of the first message window that [lo, hi) runs into, or 0 for none
static inline uint64_t dq5_msg_window_end(uint64_t lo, uint64_t hi)
{
    for (uint64_t w = lo & ~(DQ5_MSG_BLOCK - 1); w < hi; w += DQ5_MSG_BLOCK)
        if (lo < w + DQ5_MSG_WINDOW && hi > w) return w + DQ5_MSG_WINDOW;
    return 0;
}

// size bytes of fresh memory (prot) outside the message windows, or
// MAP_FAILED. A region twice the size and a window long always holds one:
// the windows are 240 MB apart.
static inline void* dq5_map_clear_of_messages(size_t size, int prot)
{
    size = (size + 0xFFF) & ~(size_t)0xFFF;
    size_t len = 2 * size + (size_t)DQ5_MSG_WINDOW;
    void* r = mmap(NULL, len, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (r == MAP_FAILED) return MAP_FAILED;
    uint64_t lo = (uintptr_t)r, end = lo + len, at = lo, next;
    while (at + size <= end && (next = dq5_msg_window_end(at, at + size)) != 0) at = next;
    if (at + size > end) {
        munmap(r, len);
        return MAP_FAILED;
    }
    if (at > lo) munmap(r, (size_t)(at - lo));
    if (at + size < end) munmap((void*)(uintptr_t)(at + size), (size_t)(end - at - size));
    void* p = (void*)(uintptr_t)at;
    if (prot != PROT_NONE && mmap(p, size, prot, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) {
        munmap(p, size);
        return MAP_FAILED;
    }
    return p;
}
