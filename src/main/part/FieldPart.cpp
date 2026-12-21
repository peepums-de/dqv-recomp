// Dragon Quest V: from DQIV-DECOMP's src/main/part/FieldPart.cpp, changed to DQV's
#include "main/part/FieldPart.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/Display.hpp"
#include "main/debug/DebugDisplay.hpp"
#include "main/global/Global.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/VramManager.hpp"
#include "main/menu/MenuManager.hpp"
#include "nitro/gx.h"
#include "nitro/gx.hpp"
#include "nitro/os.hpp"
#include "nnsys/g3d.hpp"
#include <nitro/os/interrupt.h>
#include "ov001/fld/FieldSystem.hpp"
#include "ov001/window/FieldWindowSystem.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/global/DqvGlobal.hpp"

extern "C" void ov005_entry(void);                 // DQV: the field system is in ov005

FieldPart g_FieldPart;

ARM void FieldPart::initialize()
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
    loadOverlay((int)&OVERLAY_5_ID);
    ov005_entry();
    unkfunc_dqv_02018e6c(1);
    unkfunc_dqv_ov018_0216f200();
    FieldSystem::getSingleton()->initialize();
    FieldWindowSystem::getSingleton()->initialize();
    data_0209d6cc.fadeIn(30);
    initDebugDisplay();
}

ARM void FieldPart::terminate()
{
    FieldWindowSystem::getSingleton()->terminate();
    FieldSystem::getSingleton()->terminate();
    unkfunc_dqv_02018eac();
    unloadOverlay((int)&OVERLAY_5_ID);
    dss::g_Pad.setMaskL(0);
    g_VramTransfer.unkfunc_02086278();
}

ARM void FieldPart::onExecutePart()
{
    FieldSystem::getSingleton()->execute();
    FieldWindowSystem::getSingleton()->execute();
}

ARM void FieldPart::onDrawPart()
{
    FieldSystem::getSingleton()->draw();
    FieldWindowSystem::getSingleton()->draw();
}

ARM void FieldPart::onWindowPart()
{
}

ARM void FieldPart::onDebugPart()
{
    updateDebugDisplay();
}

ARM void FieldPart::onSwapBuffersPart()
{
    BOOL enable = OS_DisableIME();
    REG_GFX_FIFO_SWAP_BUFFERS = 1;
    OS_RestoreIME(enable);
}
