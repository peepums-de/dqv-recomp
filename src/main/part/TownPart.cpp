// Dragon Quest V: from DQIV-DECOMP's src/main/part/TownPart.cpp, changed to DQV's:
// the town system is in ov001 (DQIV: ov000 and ov016), no reload of overlay 0
#include "main/part/TownPart.hpp"
#include "main/dss/Display.hpp"
#include "main/debug/DebugDisplay.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/dss/VramManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/MaterielMenuOverlay.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "nitro/gx.h"
#include "nitro/gx.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "nnsys/g3d.hpp"

extern "C" void ov001_entry(void);

TownPart g_TownPart;
static unsigned int s_minFreeSize = 0x100000;

ARM void TownPart::initialize()
{
    func_020648cc();
    func_020648b8();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_AB);
    g_VramTransfer.initVramManagers(0x40000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_DOUBLE3D);
    g_SoundSystem.unkfunc_020866d8();
    getTick();
    loadOverlay((int)&OVERLAY_1_ID);
    ov001_entry();
    unkfunc_dqv_02018e6c(1);
    unkfunc_dqv_ov018_0216f200();
    getTick();
    TownSystem::getSingleton()->initialize();
    TownWindowSystem::getSingleton()->initialize();
    func_0206dd70(1);
    data_0209d6cc.fadeIn(33);
    if (getAppHeapTotalFreeSize(&g_appHeap) < s_minFreeSize) {
        s_minFreeSize = getAppHeapTotalFreeSize(&g_appHeap);
    }
    initDebugDisplay();
}

ARM void TownPart::terminate()
{
    TownWindowSystem::getSingleton()->terminate();
    TownSystem::getSingleton()->terminate();
    g_SoundSystem.unkfunc_020866d8();
    getTick();
    g_MaterielOverlaySlot.unkfunc_02087564();
    unkfunc_dqv_02018eac();
    unloadOverlay((int)&OVERLAY_1_ID);
    g_VramTransfer.unkfunc_02086278();
}

ARM void TownPart::onExecutePart()
{
    TownSystem::getSingleton()->execute();
}

ARM void TownPart::onDrawPart()
{
    TownSystem::getSingleton()->draw();
}

ARM void TownPart::onWindowPart()
{
}

ARM void TownPart::onDebugPart()
{
    TownSystem::getSingleton()->unkfunc_dqv_0213cdcc();
    updateDebugDisplay();
}
