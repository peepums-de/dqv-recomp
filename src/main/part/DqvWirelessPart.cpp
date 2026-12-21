// Dragon Quest V: a game part that runs overlay 2 (Slime Touch, not wireless
// code as first thought: the class name is ours) with overlay 19 loaded (a
// 0x80000-byte work buffer; what the game reports goes to data_020f3348);
// DQV's, not in DQIV
#include "main/global/GlobalGamePart.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/dss/VramManager.hpp"
#include "nitro/gx.h"
#include "nitro/gx.hpp"

#include "ov002/SlimeTouch.hpp"

#include "main/global/DqvSaveTargets.hpp"   // data_020f3348
#include "nnsys/g3d.hpp"
#include "nitro/os.hpp"

struct DqvUnk020f33c8 {
    unsigned char unk_00[0x58];
    int unk_58;                                 // 0x58  1: the report has been taken
};
extern DqvUnk020f33c8 data_020f33c8;

struct DqvWirelessPart : GlobalGamePart {
    virtual void initialize();
    virtual void terminate();
    virtual void onExecutePart();
    virtual void onDrawPart();
    virtual void onWindowPart();
    virtual void onDebugPart();
    virtual void onSwapBuffersPart();
};


DqvWirelessPart g_DqvWirelessPart;
static void* s_buffer;                         // the 0x80000-byte work buffer

THUMB void DqvWirelessPart::initialize()
{
    SlimeTouchParam info;
    func_020648cc();
    func_020648b8();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_AB);
    g_VramTransfer.initVramManagers(0x40000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_DOUBLE3D);
    getTick();
    loadOverlay((int)&OVERLAY_2_ID);
    loadOverlay((int)&OVERLAY_19_ID);
    unkfunc_dqv_ov018_0216f200();
    info.unk_00 = 6;
    info.unk_04 = 1;
    info.unk_08 = 0;
    s_buffer = dssAlloc(&g_appHeap, 0x80000, 0x20);
    slimeTouchStart(s_buffer, 0x80000, &info);
    func_0206dd70(1);
    OS_Wait();
    data_0209d6cc.fadeIn(30);
    data_020f33c8.unk_58 = 0;
    data_020f3348.unkfunc_dqv_02043a4c();
}

THUMB void DqvWirelessPart::terminate()
{
    dss::g_Pad.setMaskL(0);
    slimeTouchEnd();
    dssFree(&g_appHeap, s_buffer);
    s_buffer = 0;
    data_020ef2f0.unk_18 = 10;
    unloadOverlay((int)&OVERLAY_2_ID);
    unloadOverlay((int)&OVERLAY_19_ID);
    g_VramTransfer.unkfunc_02086278();
}

THUMB void DqvWirelessPart::onExecutePart()
{
    SlimeTouchParam info;
    slimeTouchExecute();
    if (slimeTouchResult(&info) != 0 && data_020f33c8.unk_58 == 0) {
        data_020f3348.unkfunc_dqv_02043a88(info.unk_0c, info.unk_10);
        for (int i = 0; i < 17; i++) {
            data_020f3348.entry_[i].unk_04 = info.unk_18[i];
        }
        data_0209d6cc.startTown(data_0209d6cc.prevMapNo_);
        data_020f33c8.unk_58 = 1;
    }
}

THUMB void DqvWirelessPart::onDrawPart()
{
    slimeTouchDraw();
}

THUMB void DqvWirelessPart::onWindowPart()
{
}

THUMB void DqvWirelessPart::onDebugPart()
{
}

THUMB void DqvWirelessPart::onSwapBuffersPart()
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
