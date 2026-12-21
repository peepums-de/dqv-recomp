// Dragon Quest V: Slime Touch's entry points (main's game part calls them);
// DQV's own, like the slime race's (ov003 SlimeRaceEntry.cpp).
#include "ov002/SlimeTouch.hpp"
#include "nnsys/fnd.hpp"
#include "mem.h"

SlimeTouchTask g_slimeTouchTask = { 1 };
int g_slimeTouchResult;
SlimeTouchWork g_slimeTouchWork;

// DQV clears g_slimeTouchWork in place with the clear mwcc makes for a local
// `T x = {0}`: the compiler's own `__builtin__clear(address, size)`, called by
// name here. Which source form made mwcc clear a static in place is not known
// (docs/TODO.md): `g = T()`, placement new, a const zero, an initialised local,
// a compound literal, memset and a loop all build the value elsewhere or call.
ARM void slimeTouchStart(void* heap, unsigned int size, const SlimeTouchParam* param)
{
    data_ov002_02133a50 = heap;
    data_ov002_02133a54 = size;
#ifdef DQ5_PC
    memset(&g_slimeTouchWork, 0, sizeof(g_slimeTouchWork));
#else
    __builtin__clear(&g_slimeTouchWork, sizeof(g_slimeTouchWork));
#endif
    g_slimeTouchResult = 0;
    memcpy(&g_slimeTouchWork.param, param, sizeof(SlimeTouchParam));
    slimeTouchSetWork(&g_slimeTouchWork);
    slimeTouchTaskUpdate(&g_slimeTouchTask);
    slimeTouchTaskUpdate(&g_slimeTouchTask);
}

ARM void slimeTouchDraw()
{
    g_slimeTouchResult = slimeTouchTaskUpdate(&g_slimeTouchTask);
}

ARM void slimeTouchExecute()
{
    slimeTouchFreeVramCache();
}

ARM void slimeTouchEnd()
{
    slimeTouchFreeVramCache();
    slimeTouchUnloadModels();
    slimeTouchFreeAllTextures();
    func_0207e7cc(*slimeTouchHeap());
}

ARM int slimeTouchResult(SlimeTouchParam* param)
{
    memcpy(param, &g_slimeTouchWork.param, sizeof(SlimeTouchParam));
    return g_slimeTouchResult != 0;
}
