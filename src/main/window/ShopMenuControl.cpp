// Dragon Quest V: from DQIV-DECOMP's src/main/window/ShopMenuControl.cpp, changed to DQV's
// DQV: the town pauses through TownStageManager, the world map's sprites
// through unkfunc_dqv_02045638; the control ends in state CLOSED instead
// of handing over to the next phase. Its instance is defined here.
#pragma ipa file
#include "main/window/ShopMenuControl.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov001/fld/FieldStage.hpp"

window::ShopMenuControl data_020d9af0;

// not in the ROM (dropped at link); it puts the instance ahead of its
// destructor record in the data order (docs/DECOMP.md, "Statics order")
int g_shopMenuControlUnused;


THUMB void window::ShopMenuControl::setup()
{
    if (g_GlobalDQ4.isPartId(4)) {
        BillboardCharacter::setAllCharaAnim(false);
        TownStageManager::getSingleton()->unkfunc_dqv_02141be0(1);
    } else if (g_GlobalDQ4.isPartId(6)) {
        fld::FieldStage::getSingleton()->fieldData.pause_ = 1;
        unkfunc_dqv_02045638()->unk_08 = 1;
        SpriteCharacter::setAllCharaAnim(false);
    }
    playerLock(true);
    state_ = OPEN_SETUP;
}

THUMB void window::ShopMenuControl::execute()
{
    switch (state_) {
        case OPEN_SETUP:
            MenuAPI::clearMenuAll();
            state_ = OPEN_SETUP1;
            break;
        case OPEN_SETUP1:
            state_ = OPEN_SETUP2;
            break;
        case OPEN_SETUP2:
            state_ = OPEN_WAIT;
            MenuAPI::changeMenuModeExtra();
            break;
        case OPEN_WAIT:
            if (MenuAPI::isMenuModeExtra()) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->openMaterielWindow(menuType_);
                state_ = OPEN;
            }
            break;
        case OPEN:
            if (MaterielMenu_WINDOW_MANAGER::getSingleton()->endWindow_) {
                MenuAPI::changeMenuModeNormal();
                state_ = CLOSE_WAIT;
            }
            break;
        case CLOSE_WAIT:
            if (MenuAPI::isMenuModeNormal()) {
                setupIcon();
                state_ = RELEASE_WAIT;
            }
            break;
        case RELEASE_WAIT:
            if (g_GlobalDQ4.isPartId(4)) {
                TownStageManager::getSingleton()->unkfunc_dqv_02141be0(0);
                BillboardCharacter::setAllCharaAnim(true);
            } else {
                fld::FieldStage::getSingleton()->fieldData.pause_ = 0;
                unkfunc_dqv_02045638()->unk_08 = 0;
                SpriteCharacter::setAllCharaAnim(true);
            }
            playerLock(false);
            state_ = CLOSED;
            break;
    }
}

ARM int window::ShopMenuControl::getPhase()
{
    return PHASE_SHOPMENU;
}

ARM window::ShopMenuControl::~ShopMenuControl()
{
}

// the static initializer (made at the end of the file) is Thumb
THUMB
