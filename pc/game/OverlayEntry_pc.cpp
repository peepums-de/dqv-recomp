// PC build: main calls 0x0216F200 of whichever of ov018, ov019 and ov020 is
// loaded there (include/main/global/DqvGlobal.hpp): on the PC each overlay's
// function has its own address, so the call goes to the loaded one's.
#include <nitro/types.h>

void* unkfunc_dqv_ov018_0216f200();
void* unkfunc_dqv_ov019_0216f200();
void* unkfunc_dqv_ov020_0216f200();
extern "C" int PC_OverlayLoaded(u32 id);

void* pc_ov018_ov019_ov020_0216f200()
{
    if (PC_OverlayLoaded(20)) return unkfunc_dqv_ov020_0216f200();
    if (PC_OverlayLoaded(19)) return unkfunc_dqv_ov019_0216f200();
    if (PC_OverlayLoaded(18)) return unkfunc_dqv_ov018_0216f200();
    return 0;
}
