// PC host: the DS's address ranges in this (32-bit) process, at the DS's own
// addresses (docs/PC.md, "Address space"). Plain memory: the game's code and
// the host read and write them directly.
#include "pc_host.h"

#include <windows.h>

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
    {0x06000000, 0x008B0000, "VRAM"},
    {0x07000000, 0x00010000, "OAM"},
};

}  // namespace

// Reserves the ranges in a process started suspended (before its loader
// and runtime put anything there)
bool reserve_in(void* process) {
    for (const Range& r : kRanges) {
        void* want = reinterpret_cast<void*>(static_cast<uintptr_t>(r.addr));
        if (VirtualAllocEx(process, want, r.size, MEM_RESERVE, PAGE_READWRITE) != want) return false;
    }
    return true;
}

bool reserve() {
    for (const Range& r : kRanges) {
        void* want = reinterpret_cast<void*>(static_cast<uintptr_t>(r.addr));
        // (reserved already by the parent process when it started this one: commit)
        MEMORY_BASIC_INFORMATION pre = {};
        VirtualQuery(want, &pre, sizeof(pre));
        DWORD how = pre.State == MEM_RESERVE && pre.AllocationBase == want ? MEM_COMMIT : MEM_RESERVE | MEM_COMMIT;
        void* got = VirtualAlloc(want, r.size, how, PAGE_READWRITE);
        if (got != want) {
            MEMORY_BASIC_INFORMATION mi = {};
            VirtualQuery(want, &mi, sizeof(mi));
            pc_log("cannot reserve %s at %08x (+%x): error %lu; there: base %p state %lx", r.what, r.addr, r.size,
                   GetLastError(), mi.AllocationBase, mi.State);
            if (got) VirtualFree(got, 0, MEM_RELEASE);
            for (char* q = nullptr; reinterpret_cast<uintptr_t>(q) < 0x08000000 && VirtualQuery(q, &mi, sizeof(mi));
                 q = static_cast<char*>(mi.BaseAddress) + mi.RegionSize)
                if (mi.State != MEM_FREE && reinterpret_cast<uintptr_t>(mi.BaseAddress) >= 0x00A00000)
                    pc_log("  %p +%08lx state %lx type %lx", mi.BaseAddress, static_cast<unsigned long>(mi.RegionSize), mi.State, mi.Type);
            return false;
        }
    }
    return true;
}

}  // namespace pcmem
