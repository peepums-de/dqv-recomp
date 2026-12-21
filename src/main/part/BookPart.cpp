// Dragon Quest V: from DQIV-DECOMP's src/main/part/BookPart.cpp, changed to DQV's
// (Thumb; the monster book is overlays 9 and 19, and the fade is DqvGlobal's)
#include "main/part/BookPart.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/VramManager.hpp"
#include "ov006/BookSystem.hpp"
#include "nitro/gx.h"
#include "nitro/gx.hpp"
#include "nnsys/g3d.hpp"
#include "nitro/os.hpp"


BookPart g_BookPart;

THUMB void BookPart::initialize()
{
    func_020648cc();
    func_020648b8();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_AB);
    g_VramTransfer.initVramManagers(0x40000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_DOUBLE3D);
    getTick();
    loadOverlay((int)&OVERLAY_9_ID);
    BookSystem::onOverlayLoad();
    loadOverlay((int)&OVERLAY_19_ID);
    unkfunc_dqv_ov018_0216f200();
    BookSystem::getSingleton()->initialize();
    func_0206dd70(1);
    OS_Wait();
    data_0209d6cc.fadeIn(30);
}

THUMB void BookPart::terminate()
{
    dss::g_Pad.setMaskL(0);
    BookSystem::getSingleton()->terminate();
    unloadOverlay((int)&OVERLAY_9_ID);
    unloadOverlay((int)&OVERLAY_19_ID);
    g_VramTransfer.unkfunc_02086278();
}

THUMB void BookPart::onExecutePart()
{
    BookSystem::getSingleton()->execute();
}

THUMB void BookPart::onDrawPart()
{
    BookSystem::getSingleton()->draw();
}

THUMB void BookPart::onWindowPart()
{
}

THUMB void BookPart::onDebugPart()
{
}
