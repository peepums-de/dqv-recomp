// Dragon Quest V: from DQIV-DECOMP's src/main/window/ShoplistControl.cpp, changed to DQV's
// DQV: eight shop lists (ov019's TownShopMenu), the caption is ov019's,
// and the control ends in RELEASE_WAIT instead of handing over to the
// next phase. Its instance is defined here.
#pragma ipa file
#include "main/window/ShoplistControl.hpp"
#include "main/dss/Pad.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "ov016/TownMenuMapCaption/TownMenuMapCaption.hpp"
#include "ov016/TownShopMenu/TownShopMenu.hpp"

extern TownShopMenu data_ov019_02182f2c;        // ov019's

window::ShoplistControl data_020dc048;

THUMB window::ShoplistControl::ShoplistControl()
{
    unk_08 = 0;
}

THUMB void window::ShoplistControl::setup()
{
    state_ = TOWNMAP_WAIT_OPEN;
    if (g_GlobalDQ4.isPartId(4)) {
        BillboardCharacter::setAllCharaAnim(false);
    } else if (g_GlobalDQ4.isPartId(6)) {
        SpriteCharacter::setAllCharaAnim(false);
    }
    openList();
    playerLock(true);
}

THUMB void window::ShoplistControl::execute()
{
    switch (state_) {
        case TOWNMAP_WAIT_OPEN:
            if (imageMap_->isOpen()) {
                state_ = TOWNMAP_VIEWING;
            }
            break;
        case TOWNMAP_VIEWING:
            if (dss::g_Pad.edge() & 0x800) {
                if (!selectNextShop()) {
                    closeList();
                    state_ = TOWMMAP_WAIT_CLOSE;
                    unk_08 = 0;
                } else {
                    state_ = TOWNMAP_WAIT_CLOSE_TO_MAP;
                }
            } else if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 2)) {
                closeList();
                state_ = TOWMMAP_WAIT_CLOSE;
            } else {
                dss::g_Pad.edge();
            }
            break;
        case TOWMMAP_WAIT_CLOSE:
            if (imageMap_->isClose()) {
                data_ov019_02182f0c.unkfunc_02178aa8(0);
                state_ = TOWMMAP_CLOSE;
            }
            break;
        case TOWMMAP_CLOSE:
            if (g_GlobalDQ4.isPartId(4)) {
                BillboardCharacter::setAllCharaAnim(true);
            } else if (g_GlobalDQ4.isPartId(6)) {
                SpriteCharacter::setAllCharaAnim(true);
            }
            playerLock(false);
            state_ = RELEASE_WAIT;
            break;
        case TOWNMAP_MESSAGE:
            if (g_TownMenuMessage.isOpen()) {
                if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                    g_TownMenuMessage.close();
                    closeListMessage();
                    state_ = TOWNMAP_VIEWING;
                }
            }
            break;
        case TOWNMAP_WAIT_CLOSE_TO_MAP:
            state_ = TOWNMAP_VIEWING;
            break;
    }
}

THUMB void window::ShoplistControl::openList()
{
    data_ov019_02182f0c.unkfunc_02178aa8(2);
    for (int i = 0; i < 8; i++) {
        if (data_ov019_02182f2c.selectShopFrom(i)) {
            if (prev_ == PHASE_MAP) {
                imageMap_->openBlack();
            } else {
                imageMap_->open();
            }
            data_ov019_02182f2c.open();
            return;
        }
    }
}

THUMB void window::ShoplistControl::closeList()
{
    imageMap_->close();
    data_ov019_02182f2c.close();
    setupIcon();
    state_ = TOWMMAP_WAIT_CLOSE;
    unk_08 = 0;
}

THUMB int window::ShoplistControl::selectNextShop()
{
    return data_ov019_02182f2c.selectNextShop();
}

THUMB void window::ShoplistControl::closeListMessage()
{
}

THUMB void window::ShoplistControl::registShopList(ImageMap* shoplist)
{
    imageMap_ = shoplist;
}

ARM int window::ShoplistControl::getPhase()
{
    return PHASE_SHOPLIST;
}

ARM window::ShoplistControl::~ShoplistControl()
{
}

// the static initializer (made at the end of the file) is Thumb
THUMB
