// Dragon Quest V: from DQIV-DECOMP's src/main/part/GameStartPart.cpp, changed to DQV's (Thumb; overlay 19, the menu overlay load, DqvGlobal fade, its music)
#include "main/part/GameStartPart.hpp"
#include "main/dss/Display.hpp"
#include "main/global/Global.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/Sound.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov016/MaterielMenu_LOAD/MaterielMenu_LOAD.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/MaterielMenuOverlay.hpp"

GameStartPart g_GameStartPart;
static int active;

THUMB void GameStartPart::initialize()
{
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_SINGLE3D);
    Sound::unkfunc_02055998(0);
    SoundManager::stop(0);
    data_0209d6cc.fadeIn(30);  // DQIV: g_Global.fadeIn
    loadOverlay((int)&OVERLAY_19_ID);  // DQIV: 16
    cardcheck_ = profile::SaveLoad::isCardOK();
    if (cardcheck_ == 0) {
        return;
    }
    loadMaterielMenuOverlay(14);  // DQV
    MenuAPI::openMenu(&gMaterielMenu_LOAD);
    active = 1;
    SoundManager::play(0x17, 5);  // DQIV: (4, 15)
}

THUMB void GameStartPart::terminate()
{
    SoundManager::stop(0);
    unloadOverlay((int)&OVERLAY_19_ID);
}

THUMB void GameStartPart::onExecutePart()
{
    if (cardcheck_ == 0) {
        if (g_TownMenuMessage.isOpen()) {
            return;
        }
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xcb60b);
        return;
    }
    if (active == 0) {
        return;
    }
    if (gMaterielMenu_LOAD.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        gMaterielMenu_LOAD.close();
        cardcheck_ = 0;
        active = 0;
    }
    if (gMaterielMenu_LOAD.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        gMaterielMenu_LOAD.close();
        data_0209d6cc.startDebugTown();  // DQIV: g_Global.startDebugTown()
        active = 0;
    }
}

THUMB void GameStartPart::onDrawPart()
{
}

THUMB void GameStartPart::onWindowPart()
{
}

THUMB void GameStartPart::onDebugPart()
{
}
