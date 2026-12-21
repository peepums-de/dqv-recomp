// Dragon Quest V: from DQIV-DECOMP's src/main/part/MenuPart.cpp, changed to DQV's
// (Thumb): the boot logos (part 0), a file per region (Japan too), drawn through
// a Render of their own; after 4 s (2 s in Japan) the staff roll starts
#pragma ipa file
#include "main/part/MenuPart.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/Render.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/dss/UnkLanguage.hpp"
#include "main/dss/VramManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "nitro/gx.h"
#include "nitro/gx.hpp"

#pragma thumb on  // (the logos' array destructor, generated here, is Thumb)
static int s_frame;
MenuPart g_MenuPart;
static int s_isEnd;
static Render s_render;
static MenuSprite s_logo[2];

THUMB void MenuPart::initialize()
{
    func_020648cc();
    func_020648b8();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_AB);
    g_VramTransfer.initVramManagers(0x40000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_DOUBLE3D);
    s_render.setupRender();
    if (unkfunc_dqv_020464e8() == 1) {
        s_logo[0].loadFile("data/2d/sqex_logo.tex", 0);
    }
    if (unkfunc_dqv_020464e8() == 2) {
        s_logo[0].loadFile("data/2d/sqex_logo_na.tex", 0);
    }
    if (unkfunc_dqv_020464e8() == 3) {
        s_logo[0].loadFile("data/2d/sqex_logo_eu.tex", 0);
    }
    s_logo[0].attachRender(&s_render);
    s_logo[0].setSubScreen();
    s_logo[0].setPolygonID(1);
    s_logo[0].setAlpha(0x1f);
    if (unkfunc_dqv_020464e8() == 1) {
        s_logo[1].loadFile("data/2d/arte_logo.tex", 0);
    }
    if (unkfunc_dqv_020464e8() == 2) {
        s_logo[1].loadFile("data/2d/arte_logo_na.tex", 0);
    }
    if (unkfunc_dqv_020464e8() == 3) {
        s_logo[1].loadFile("data/2d/arte_logo_eu.tex", 0);
    }
    s_logo[1].attachRender(&s_render);
    s_logo[1].setMainScreen();
    s_logo[1].setPolygonID(1);
    s_logo[1].setAlpha(0x1f);
    s_isEnd = 0;
    s_frame = 0;
    data_0209d6cc.fadeInBlack(60);
}

THUMB void MenuPart::terminate()
{
    s_logo[0].unload();
    s_logo[1].unload();
    s_render.cleanupRender();
    g_VramTransfer.unkfunc_02086278();
}

THUMB void MenuPart::onExecutePart()
{
    s_frame++;
    if (s_isEnd == 0 && s_frame > (unkfunc_dqv_020464e8() == 1 ? 120 : 240)) {
        data_0209d6cc.startStaffRoll();
        s_isEnd = 1;
    }
}

THUMB void MenuPart::onDrawPart()
{
    s_render.drawAll();
}

THUMB void MenuPart::onWindowPart()
{
}

THUMB void MenuPart::onDebugPart()
{
}
