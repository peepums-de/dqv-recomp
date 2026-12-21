// Dragon Quest V: the game part of the opening (overlay 4's OpeningDirector,
// with overlay 19 loaded); not in DQIV, ARM. The class name is ours.
#include "main/global/GlobalGamePart.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/debug/DebugDisplay.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/VramManager.hpp"
#include "ov004/Opening.hpp"
#include "nitro/gx.h"
#include "nitro/gx.hpp"

extern unsigned int OVERLAY_4_ID;

struct DqvOpeningPart : GlobalGamePart {
    virtual void initialize();
    virtual void terminate();
    virtual void onExecutePart();
    virtual void onDrawPart();
    virtual void onWindowPart();
    virtual void onDebugPart();
    virtual void onSwapBuffersPart();
};

DqvOpeningPart g_DqvOpeningPart;

ARM void DqvOpeningPart::initialize()
{
    func_020648cc();
    func_020648b8();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_AB);
    g_VramTransfer.initVramManagers(0x40000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_DOUBLE3D);
    setBackgroundGradientEnable(0);
    loadOverlay((int)&OVERLAY_4_ID);
    ov004_entry();
    loadOverlay((int)&OVERLAY_19_ID);
    unkfunc_dqv_ov018_0216f200();
    OpeningDirector::getSingleton()->initialize();
    data_0209d6cc.fadeIn(30);
    initDebugDisplay();
}

ARM void DqvOpeningPart::terminate()
{
    OpeningDirector::getSingleton()->terminate();
    unloadOverlay((int)&OVERLAY_4_ID);
    unloadOverlay((int)&OVERLAY_19_ID);
    dss::g_Pad.setMaskL(0);
    g_VramTransfer.unkfunc_02086278();
}

ARM void DqvOpeningPart::onExecutePart()
{
    OpeningDirector::getSingleton()->execute();
}

ARM void DqvOpeningPart::onDrawPart()
{
    OpeningDirector::getSingleton()->draw();
}

ARM void DqvOpeningPart::onWindowPart()
{
}

ARM void DqvOpeningPart::onDebugPart()
{
    updateDebugDisplay();
}

ARM void DqvOpeningPart::onSwapBuffersPart()
{
    volatile unsigned short* ime = (volatile unsigned short*)0x04000208;
    unsigned short prev = *ime;
    *ime = 0;
#ifdef DQ5_PC  // a geometry command (pc/include/pc_gxport.h)
    PC_GxCommand(0x04000540, 1);
#else
    *(volatile unsigned int*)0x04000540 = 1;
#endif
    (void)*ime;
    *ime = prev;
}
