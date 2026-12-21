// Dragon Quest V: the slime race's entry points (main's race part and ov034
// call them); DQV's own.
#include "ov003/SlimeRace.hpp"
#include "nnsys/fnd.hpp"
#include "mem.h"

int unkfunc_dqv_ov003_02130860();

SlimeRaceTask g_slimeRaceTask;
SlimeRaceWork g_slimeRaceWork;

// the race's start: its heap, its work cleared and the parameters copied in.
// The clear is in place: `__builtin__clear`, mwcc's own routine (what a local
// `T x = {0}` uses); its source form is not known.
ARM void unkfunc_dqv_ov003_02130760(void* heap, unsigned int size, const SlimeRaceParam* param)
{
    data_ov003_02131ab4 = heap;
    data_ov003_02131a9c = size;
#ifdef DQ5_PC
    memset(&g_slimeRaceWork, 0, sizeof(g_slimeRaceWork));
#else
    __builtin__clear(&g_slimeRaceWork, sizeof(g_slimeRaceWork));
#endif
    g_slimeRaceTask.result = 0;
    memcpy(&g_slimeRaceWork.param, param, sizeof(SlimeRaceParam));
    slimeRaceSetWork(&g_slimeRaceWork);
    slimeRaceTaskUpdate(&g_slimeRaceTask);
}

ARM void unkfunc_dqv_ov003_021307ec()
{
    g_slimeRaceTask.result = slimeRaceTaskUpdate(&g_slimeRaceTask);
}

ARM void unkfunc_dqv_ov003_0213080c()
{
    slimeRaceFreeVramCache();
}

ARM void unkfunc_dqv_ov003_02130818()
{
    slimeRaceFreeVramCache();
    slimeRaceEndObjects();
    slimeRaceFreeAllTextures();
    func_0207e7cc(*slimeRaceHeap());
}

ARM int unkfunc_dqv_ov003_02130838(SlimeRaceParam* param)
{
    memcpy(param, &g_slimeRaceWork.param, sizeof(SlimeRaceParam));
    return unkfunc_dqv_ov003_02130860() == 5;
}

ARM int unkfunc_dqv_ov003_02130860()
{
    return slimeRaceGetState();
}

ARM void unkfunc_dqv_ov003_0213086c(int state)
{
    slimeRaceSetState(state);
}

ARM void* unkfunc_dqv_ov003_02130878()
{
    return slimeRaceGetOdds();
}

ARM void* unkfunc_dqv_ov003_02130884()
{
    return slimeRaceGetBets();
}
