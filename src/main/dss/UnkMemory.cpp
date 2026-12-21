// Dragon Quest V: from DQIV-DECOMP's src/main/dss/UnkMemory.cpp, changed to DQV's: three heap
// modes, roundUp and getAppHeap here; no touch panel state; the heap log and the archive
// functions follow in files of their own
#include "main/dss/UnkMemory.hpp"
#include "main/dss/HeapLog.hpp"
#include "main/object/DSSAObject.hpp"
#include "nitro/os.hpp"

ARM void setCompressedData(void* src)
{
    g_compressedDataPtrs[0] = src;
}

ARM void uncompressData(void* dst)
{
    g_compressedDataPtrs[1] = dst;
    switch (*(unsigned int*)g_compressedDataPtrs[0] & 0xf0) {
    case 0x10:
        MI_UncompressLZ8(g_compressedDataPtrs[0], dst);
        break;
    case 0x20:
        MI_UncompressHuffman(g_compressedDataPtrs[0], dst);
        break;
    case 0x30:
        MI_UncompressRL8(g_compressedDataPtrs[0], dst);
        break;
    }
    DC_CleanAll();
}

ARM unsigned int getUncompressedSize(void* src)
{
    if (src == NULL) {
        src = g_compressedDataPtrs[0];
    }
    return *(unsigned int*)src >> 8;
}

ARM int isCompressed(void* data)
{
    switch (*(int*)data & 0xf0) {
    case 0x10:
    case 0x20:
    case 0x30:
    case 0x80:
        return 1;
    }
    return 0;
}

ARM void* uncompressAlloc(void* data)
{
    setCompressedData(data);
    void* dst = dssAlloc(&g_appHeap, getUncompressedSize(data), 4);
    uncompressData(dst);
    return dst;
}

ARM void initHeap(DssHeap* heap, unsigned int size0, unsigned int size1, unsigned int size2, int mode)
{
    void* memory0;
    void* memory1;
    void* memory2 = NULL;
    memory0 = OS_AllocFromArenaLo(0, size0, 0x20);
    memory1 = OS_AllocFromArenaLo(0, size1, 0x20);
    int lo = roundUp((unsigned int)OS_GetArenaLo(0), 0x20);
    unsigned int size = roundDown((unsigned int)OS_GetArenaHi(0), 0x20) - lo;
    // DQV: three modes (DQIV: main RAM, or the app heap in the extended arena)
    switch (mode) {
    case 0:
        memory2 = OS_AllocFromArenaLo(0, size, 0x20);
        break;
    case 1:
        memory0 = OS_AllocFromArenaLo(2, size0, 0x20);
        memory1 = OS_AllocFromArenaLo(2, size1, 0x20);
        size = size2;
        memory2 = OS_AllocFromArenaLo(2, size2, 0x20);
        break;
    case 2:
        memory0 = OS_AllocFromArenaLo(2, size0, 0x20);
        memory1 = OS_AllocFromArenaLo(2, size1, 0x20);
        size += 0x19000;
        memory2 = OS_AllocFromArenaLo(2, size, 0x20);
        break;
    }
    heap->heap0_ = func_020685e0(memory0, size0, 2);
    heap->heap1_ = func_020685e0(memory1, size1, 2);
    heap->heap2_ = func_020685e0(memory2, size, 1);
    func_02068a44(&heap->allocator0_, (int)heap->heap0_, 0x20);
    func_02068a44(&heap->allocator1_, (int)heap->heap1_, 0x20);
    func_02068a44(&heap->allocator2_, (int)heap->heap2_, 0x20);
    heap->size0_ = size0;
    heap->size1_ = size1;
    heap->size2_ = size;
    heap->free0_ = getHeap0FreeSize(heap);
    heap->free1_ = getSystemHeapFreeSize(heap);
    heap->free2_ = getAppHeapFreeSize(heap);
    if ((unsigned int)memory0 - 0x02000000 > 0x100000) {
        debugPrintfStub("Program Memory Over!!!! : 0x%08x\n", (unsigned int)memory0 - 0x02000000);
    }
    heap->programSize_ = (int)memory0 - 0x02000000;
    g_HeapLog.unkfunc_02089214();
}

// DQV: here (DQIV: in DssCore.cpp)
ARM unsigned int roundUp(unsigned int value, unsigned int align)
{
    return (value + (align - 1)) & ~(align - 1);
}

ARM void freeSystemHeap(DssHeap* heap, void* p)
{
    register void* caller = 0;
#ifdef DQ5_PC
    caller = __builtin_return_address(0);
#else
    asm { mov caller, lr }
#endif
    func_02068648(heap->heap1_, p);
    g_HeapLog.unkfunc_020892cc("SYS", p, caller, &heap->heap1_);
}

ARM void* allocAppHeap(DssHeap* heap, int size, int align)
{
    register void* caller = 0;
#ifdef DQ5_PC
    caller = __builtin_return_address(0);
#else
    asm { mov caller, lr }
#endif
    register void* p = 0;
    p = func_02068618(heap->heap2_, size, align);
    g_HeapLog.unkfunc_02089250("APP", p, size, caller, &heap->heap2_);
    return p;
}

ARM void freeAppHeap(DssHeap* heap, void* p)
{
    register void* caller = 0;
#ifdef DQ5_PC
    caller = __builtin_return_address(0);
#else
    asm { mov caller, lr }
#endif
    func_02068648(heap->heap2_, p);
    g_HeapLog.unkfunc_020892cc("APP", p, caller, &heap->heap2_);
}

ARM void* dssAlloc(DssHeap* heap, int size, int align)
{
    return allocAppHeap(heap, size, align);
}

ARM void dssFree(DssHeap* heap, void* p)
{
    freeAppHeap(heap, p);
}

ARM unsigned int getHeap0FreeSize(DssHeap* heap)
{
    return func_02068684(heap->heap0_);
}

ARM unsigned int getSystemHeapFreeSize(DssHeap* heap)
{
    return func_02068684(heap->heap1_);
}

ARM unsigned int getAppHeapFreeSize(DssHeap* heap)
{
    return func_02068684(heap->heap2_);
}

ARM unsigned int getAppHeapTotalFreeSize(DssHeap* heap)
{
    return func_02068684(heap->heap2_);
}

ARM void** getHeap0(DssHeap* heap)
{
    return &heap->heap0_;
}

ARM void** getSystemHeap(DssHeap* heap)
{
    return &heap->heap1_;
}

ARM void** getAppHeap(DssHeap* heap)
{
    return &heap->heap2_;
}

ARM void markHeapBlocks(DssHeap* heap)
{
    g_HeapLog.unkfunc_020893e0();
}

ARM void freeSystemMemory(void* p)
{
    freeSystemHeap(&g_appHeap, p);
}

void* g_compressedDataPtrs[2];
DssHeap g_appHeap;
