// Dragon Quest V: from DQIV-DECOMP's src/main/window/MenuControl.cpp, changed to DQV's
#include "main/window/MenuControl.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"

// DQV's town menus the menu opens on (ov018/ov019), not decompiled yet
struct DqvTownMenu_02183658 : menu::MenuBase {
    int unk_1c;
    int unk_20;                                 // 0x20
};
struct DqvTownMenu_02183524 : menu::MenuBase {
    int unk_1c;                                 // 0x1C
};
extern menu::MenuBase data_ov019_02183490;      // DQIV: the magic menu
extern DqvTownMenu_02183658 gTownMenuItemSelectItem;    // DQIV: the item menu
extern DqvTownMenu_02183524 gTownMenuItemSelectChara;    // DQIV: the item's character menu
extern menu::MenuBase gTownMenu_PARTY_TALK;      // DQV

int unkfunc_dqv_ov005_02130d3c();               // ov005: the field's music

int window::MenuControl::menu_;

THUMB window::MenuControl::MenuControl()
{
}

THUMB window::MenuControl::~MenuControl()
{
}

window::MenuControl window::g_MenuControl;

THUMB void window::MenuControl::unkfunc_dqv_02018f60()
{
    setup();
}

THUMB void window::MenuControl::setup()
{
    if (g_GlobalDQ4.isPartId(4)) {
        TownStageManager::getSingleton()->unkfunc_dqv_02141be0(1);
        BillboardCharacter::setAllCharaAnim(false);
    } else if (g_GlobalDQ4.isPartId(6)) {
        fld::FieldStage::getSingleton()->fieldData.pause_ = 1;
        unkfunc_dqv_02045638()->unk_08 = 1;
        SpriteCharacter::setAllCharaAnim(false);
    }
    playerLock(true);
    state_ = OPEN_SETUP;
    regist_ = PHASE_NORMAL;
}

THUMB void window::MenuControl::execute()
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
                openMenu();
                state_ = OPEN;
            }
            break;
        case OPEN:
            if (MenuAPI::isFinishMenu()) {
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
            if (regist_ == PHASE_MENU) {
                setup();
            }
            state_ = RELEASE_WAIT + 1;
            break;
    }
}

THUMB void window::MenuControl::openMenu()
{
    int open = 0;
    MenuAPI::openTownMenu();
    switch (menu_) {
        case OPEN_MENU_MAGIC:
            gTownMenu_ROOT.close();
            data_ov019_02183490.open();
            open = 1;
            break;
        case OPEN_MENU_ITEM:
            gTownMenu_ROOT.close();
            gTownMenuItemSelectItem.unk_20 = 0;
            gTownMenuItemSelectItem.open();
            open = 1;
            break;
        case OPEN_MENU_ITEM_CHARA:
            gTownMenu_ROOT.close();
            gTownMenuItemSelectChara.unk_1c = 0;
            gTownMenuItemSelectChara.open();
            open = 1;
            break;
        case 4:
            gTownMenu_ROOT.close();
            gTownMenu_PARTY_TALK.open();
            open = 1;
            break;
        default:
            if (g_GlobalDQ4.isPartId(4) || g_GlobalDQ4.isPartId(6)) {
                SoundManager::playSe(0x12c, 0);
            }
            break;
    }
    if (g_GlobalDQ4.isPartId(6) && open == 1) {
        SoundManager::fieldPlay(unkfunc_dqv_ov005_02130d3c());
    }
    menu_ = OPEN_MENU_ROOT;
}

ARM int window::MenuControl::getPhase()
{
    return PHASE_MENU;
}

// the static initializer is Thumb in DQV
#pragma thumb on
