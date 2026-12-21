// Dragon Quest V: from DQIV-DECOMP's src/main/part/BattlePart.cpp, changed to DQV's
// (main 0x02008F30-0x02009060): the battle overlay is ov000 (DQV loads no
// second one); unkfunc_dqv_02018e6c(2) and ov018/019/020's entry at
// 0x0216F200 come in, the window system is DQV's empty one.
#include "main/part/BattlePart.hpp"
#include "main/dss/Display.hpp"
#include "main/debug/DebugDisplay.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/VramManager.hpp"
#include "nitro/gx.h"
#include "nitro/gx.hpp"
#include "nnsys/g3d.hpp"
#include "ov003/btl/BattleSystem2.hpp"
#include "ov003/btl/BattleWindowSystem.hpp"
#include "main/menu/MaterielMenuOverlay.hpp"

void unkfunc_dqv_ov000_0212bae4();              // ov000's empty entry, called right after loading it

BattlePart g_BattlePart;

ARM void BattlePart::initialize()
{
    func_020648cc();
    func_020648b8();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_ABCD);
    g_VramTransfer.initVramManagers(0x80000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_SINGLE3D);
    loadOverlay((int)&OVERLAY_0_ID);
    unkfunc_dqv_ov000_0212bae4();
    unkfunc_dqv_02018e6c(2);
    unkfunc_dqv_ov018_0216f200();
    g_MaterielOverlaySlot.unkfunc_02087564();
    btl::BattleSystem2::getSingleton()->initialize();
    BattleWindowSystem::getSingleton()->initialize();
    func_0206dd70(1);
    data_0209d6cc.fadeIn(30);
    dss::g_Pad.setMaskL(0);
    initDebugDisplay();
}

ARM void BattlePart::terminate()
{
    dss::g_Pad.setMaskL(0);
    BattleWindowSystem::getSingleton()->terminate();
    btl::BattleSystem2::getSingleton()->terminate();
    unkfunc_dqv_02018eac();
    unloadOverlay((int)&OVERLAY_0_ID);
    g_VramTransfer.unkfunc_02086278();
}

ARM void BattlePart::onExecutePart()
{
    btl::BattleSystem2::getSingleton()->execute();
}

ARM void BattlePart::onDrawPart()
{
    btl::BattleSystem2::getSingleton()->draw();
}

ARM void BattlePart::onWindowPart()
{
    BattleWindowSystem::getSingleton()->execute();
    BattleWindowSystem::getSingleton()->draw();
}

ARM void BattlePart::onDebugPart()
{
    updateDebugDisplay();
}
