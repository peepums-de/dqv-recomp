// Dragon Quest V: the game part of the slime race (overlay 3, with overlay 19
// loaded; a 0x80000-byte work buffer); not in DQIV. The class name is ours.
#include "main/global/GlobalGamePart.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/cmn/DqvTally.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/Random.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/dss/VramManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/text/TextHook.hpp"
#include "ov003/SlimeRace.hpp"
#include "nitro/gx.h"
#include "nitro/gx.hpp"
#include "nitro/os/cache.h"
#include "nnsys/g3d.hpp"
#include "nitro/os.hpp"


// overlay 3's entry points (src/ov003/SlimeRaceEntry.cpp)
void unkfunc_dqv_ov003_02130760(void* heap, unsigned int size, const SlimeRaceParam* param);
void unkfunc_dqv_ov003_021307ec();
void unkfunc_dqv_ov003_0213080c();
void unkfunc_dqv_ov003_02130818();
int unkfunc_dqv_ov003_02130838(SlimeRaceParam* param);

struct DqvSlimeRacePart : GlobalGamePart {
    virtual void initialize();
    virtual void terminate();
    virtual void onExecutePart();
    virtual void onDrawPart();
    virtual void onWindowPart();
    virtual void onDebugPart();
    virtual void onSwapBuffersPart();
};

DqvSlimeRacePart g_DqvSlimeRacePart;
static void* s_buffer;                         // the 0x80000-byte work buffer

THUMB void DqvSlimeRacePart::initialize()
{
    SlimeRaceParam info;
    func_020648cc();
    func_020648b8();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_AB);
    g_VramTransfer.initVramManagers(0x40000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_DOUBLE3D);
    setMenuPaletteColor(5, 0x1f, 0x10, 0x1f);
    setMenuPaletteColor(6, 6, 0x19, 0x1f);
    setMenuPaletteColor(7, 0x10, 0x1f, 0x10);
    setMenuPaletteColor(8, 0x1f, 0x18, 8);
    setMenuPaletteColor(9, 0x1f, 8, 8);
    setMenuPaletteColor(10, 8, 0xb, 0x1f);
    setMenuPaletteColor(11, 0x1f, 0x1f, 0);
    getTick();
    loadOverlay((int)&OVERLAY_3_ID);
    loadOverlay((int)&OVERLAY_19_ID);
    unkfunc_dqv_ov018_0216f200();
    int kinds[2] = {2, 4};
    info.unk_00[0] = status::g_Party.unk_24;
    info.unk_00[1] = 0;
    if (data_020f2f24.unk_44 == 0x98) {
        info.unk_00[2] = 0;
        if (data_020f2f24.mode_ == 6) {
            info.unk_00[2] = 1;
        }
    } else {
        info.unk_00[2] = kinds[dssrand::rand(2)];
        if (data_020f2f24.mode_ == 6) {
            info.unk_00[2] = 3;
        }
    }
    if (data_020f2f24.mode_ == 6) {
        info.unk_00[1] = 2;
    }
    if (data_020f2f24.unk_40 != 0) {
        info.unk_00[1] = 1;
    }
    info.unk_00[3] = 0;
    s_buffer = dssAlloc(&g_appHeap, 0x80000, 0x20);
    unkfunc_dqv_ov003_02130760(s_buffer, 0x80000, &info);
    func_0206dd70(1);
    OS_Wait();
    data_0209d6cc.fadeIn(30);
    MaterielMenu_WINDOW_MANAGER::getSingleton()->openMaterielWindow(0x25);
    DC_CleanAll();
}

THUMB void DqvSlimeRacePart::terminate()
{
    dss::g_Pad.setMaskL(0);
    unkfunc_dqv_ov003_02130818();
    dssFree(&g_appHeap, s_buffer);
    s_buffer = 0;
    unloadOverlay((int)&OVERLAY_3_ID);
    unloadOverlay((int)&OVERLAY_19_ID);
    g_VramTransfer.unkfunc_02086278();
}

THUMB void DqvSlimeRacePart::onExecutePart()
{
    SlimeRaceParam info;
    unkfunc_dqv_ov003_0213080c();
    if (unkfunc_dqv_ov003_02130838(&info)) {
        gTextHook.unk_78 = info.unk_00[7];
        gTextHook.unk_7c = info.unk_00[8];
    }
}

THUMB void DqvSlimeRacePart::onDrawPart()
{
    unkfunc_dqv_ov003_021307ec();
}

THUMB void DqvSlimeRacePart::onWindowPart()
{
}

THUMB void DqvSlimeRacePart::onDebugPart()
{
}

THUMB void DqvSlimeRacePart::onSwapBuffersPart()
{
    volatile unsigned short* ime = (volatile unsigned short*)0x04000208;
    unsigned short prev = *ime;
    *ime = 0;
#ifdef DQ5_PC  // a geometry command (pc/include/pc_gxport.h)
    PC_GxCommand(0x04000540, 0);
#else
    *(volatile unsigned int*)0x04000540 = 0;
#endif
    (void)*ime;
    *ime = prev;
}
