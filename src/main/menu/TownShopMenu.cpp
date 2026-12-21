// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownShopMenu/TownShopMenu.cpp, changed to DQV's
// DQV: in main; eight shop lists (status::g_Shop 2-5, 9, 10, 12, 11), the
// goods drawn by ov019's unkfunc_dqv_ov019_02173940; in two towns a list
// is left out until story flags are set (data_020d432c 0x53/0x65/0xD4,
// data_020d43ac 7).
#include "ov016/TownShopMenu/TownShopMenu.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/ShopList.hpp"

THUMB TownShopMenu::TownShopMenu()
{
}

THUMB TownShopMenu::~TownShopMenu()
{
}

THUMB void TownShopMenu::menuSetup()
{
    selectShopFrom(0);
}

THUMB void TownShopMenu::menuExecute()
{
}

THUMB void TownShopMenu::menuDraw()
{
    if (shopIndex_ != -1) {
        unkfunc_dqv_ov019_02173940(shopIndex_);
    }
}

THUMB void TownShopMenu::menuUpdate()
{
}

THUMB int TownShopMenu::selectShopFrom(int index)
{
    switch (index) {
    case 0:
        if (status::g_Shop.unkfunc_dqv_02031570(2)) {
            if (data_0209d6cc.mapType_ == 10 && data_020d4718.unk_04 == 1 && data_020d432c.check(0x53) && !data_020d432c.check(0x65)) {
            } else if (data_0209d6cc.mapType_ == 0x11 && data_020d4718.unk_04 == 2 && !data_020d432c.check(0xd4)) {
            } else {
                shopIndex_ = 0;
                redraw_ = 1;
                return 1;
            }
        }
    case 1:
        if (status::g_Shop.unkfunc_dqv_02031570(3)) {
            shopIndex_ = 1;
            redraw_ = 1;
            return 1;
        }
    case 2:
        if (status::g_Shop.unkfunc_dqv_02031570(4)) {
            if (data_0209d6cc.mapType_ == 10 && data_020d4718.unk_04 == 1 && !data_020d432c.check(0x53)) {
            } else if (data_0209d6cc.mapType_ == 10 && data_020d4718.unk_04 == 1 && data_020d432c.check(0x65)) {
            } else if (data_0209d6cc.mapType_ == 3 && data_020d4718.unk_04 == 2 && !data_020d43ac.check(7)) {
            } else if (data_0209d6cc.mapType_ == 0x11 && data_020d4718.unk_04 == 2 && !data_020d432c.check(0xd4)) {
            } else {
                shopIndex_ = 2;
                redraw_ = 1;
                return 1;
            }
        }
    case 3:
        if (status::g_Shop.unkfunc_dqv_02031570(5)) {
            shopIndex_ = 3;
            redraw_ = 1;
            return 1;
        }
    case 4:
        if (status::g_Shop.unkfunc_dqv_02031570(9)) {
            shopIndex_ = 4;
            redraw_ = 1;
            return 1;
        }
    case 5:
        if (status::g_Shop.unkfunc_dqv_02031570(10)) {
            shopIndex_ = 5;
            redraw_ = 1;
            return 1;
        }
    case 6:
        if (status::g_Shop.unkfunc_dqv_02031570(12)) {
            shopIndex_ = 6;
            redraw_ = 1;
            return 1;
        }
    case 7:
        if (status::g_Shop.unkfunc_dqv_02031570(11)) {
            shopIndex_ = 7;
            redraw_ = 1;
            return 1;
        }
    }
    shopIndex_ = -1;
    return 0;
}

THUMB int TownShopMenu::selectNextShop()
{
    if (selectShopFrom(shopIndex_ + 1)) {
        return 1;
    }
    return 0;
}
