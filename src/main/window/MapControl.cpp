// Dragon Quest V: from DQIV-DECOMP's src/main/window/MapControl.cpp, changed to DQV's
// DQV: the map opens three frames after setup; the B and Y handling is
// gone from execute (the town's part reads the pad and calls closeMap),
// the caption is ov019's, and the control ends in MAP_CLOSED instead of
// handing over to the next phase. Its instance is defined here.
#pragma ipa file
#include "main/window/MapControl.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "ov016/TownMenuMapCaption/TownMenuMapCaption.hpp"

window::MapControl data_020dc02c;

THUMB void window::MapControl::setup()
{
    state_ = MAP_DELAY;
    if (g_GlobalDQ4.isPartId(4)) {
        BillboardCharacter::setAllCharaAnim(false);
    } else if (g_GlobalDQ4.isPartId(6)) {
        SpriteCharacter::setAllCharaAnim(false);
    }
    playerLock(true);
    openDelay_ = 0;
}

THUMB void window::MapControl::execute()
{
    switch (state_) {
        case MAP_DELAY:
            if (++openDelay_ > 2) {
                openMap();
                state_ = MAP_WAIT_OPEN;
            }
            break;
        case MAP_WAIT_OPEN:
            if (imageMap_->isOpen()) {
                state_ = MAP_VIEWING;
            }
            break;
        case MAP_VIEWING:
            break;
        case MAP_WAIT_CLOSE:
            if (imageMap_->isClose()) {
                if (g_GlobalDQ4.isPartId(4)) {
                    BillboardCharacter::setAllCharaAnim(true);
                } else {
                    SpriteCharacter::setAllCharaAnim(true);
                }
                state_ = MAP_CLOSED;
                playerLock(false);
            }
            break;
        case MAP_MESSAGE:
            if (g_TownMenuMessage.isOpen()) {
                if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                    g_TownMenuMessage.close();
                    closeMapMessage();
                    state_ = MAP_VIEWING;
                }
            }
            break;
        case MAP_CLOSED:
            break;
    }
}

THUMB void window::MapControl::registImageMap(ImageMap* imageMap)
{
    imageMap_ = imageMap;
}

THUMB void window::MapControl::openMap()
{
    imageMap_->open();
    data_ov019_02182f0c.unkfunc_02178aa8(1);
}

THUMB void window::MapControl::closeMap()
{
    imageMap_->close();
    data_ov019_02182f0c.unkfunc_02178aa8(0);
    setupIcon();
    state_ = MAP_WAIT_CLOSE;
}

THUMB void window::MapControl::closeMapMessage()
{
    data_ov019_02182f0c.unkfunc_02178aa8(1);
}

THUMB bool window::MapControl::isClosed()
{
    return state_ == MAP_CLOSED;
}

ARM int window::MapControl::getPhase()
{
    return PHASE_MAP;
}

ARM window::MapControl::~MapControl()
{
}

// the static initializer (made at the end of the file) is Thumb
THUMB
