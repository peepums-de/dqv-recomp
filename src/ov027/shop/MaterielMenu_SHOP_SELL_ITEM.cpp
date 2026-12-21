// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_SELL_ITEM.cpp, changed to DQV's
// (the member's items, six a page; the cursor starts after the equipped ones)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item stays with the member

THUMB void MaterielMenu_SHOP_SELL_ITEM::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
    unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    int count = getPartyMemberItemCount(member);
    int equipped = 0;
    navigator_.setupBase();
    navigator_.setup(2, 3, count);
    navigator_.setPageNo(0);
    for (int i = 0; i < count; i++) {
        if (isPartyMemberItemEquipped(member, i) == 1) {
            equipped++;
        }
    }
    if (equipped == count) {
        equipped = 0;
    }
    if (equipped >= 6) {
        unkfunc_dqv_ov019_0217c5ac()->page_ = 1;
        navigator_.setPageNo(1);
    }
    int active = equipped - navigator_.getPageNo() * 6;
    active = dss::clamp<int>(0, active, 5);
    unkfunc_dqv_ov019_0217c5ac()->index_ = active;
    menuItem_.active_ = active;
}

THUMB void MaterielMenu_SHOP_SELL_ITEM::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void MaterielMenu_SHOP_SELL_ITEM::menuDraw()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        drawShopScreen();
        return;
    }
    drawShopSellItemScreen(0);
    menuItem_.drawActive();
}

THUMB void MaterielMenu_SHOP_SELL_ITEM::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return;
    }
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    navigator_.setup(2, 3, getPartyMemberItemCount(member));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        unkfunc_dqv_ov019_0217c5ac()->setIndex(menuItem_.active_);
        unkfunc_dqv_ov019_0217c5ac()->setPage(navigator_.getPageNo());
        if (result == 3) {
            unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
            unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
        }
        if (result == 2) {
            getPartyMemberItem(member, navigator_.getIndex(menuItem_.active_));
            MaterielMenu_SHOP_MANAGER::getSingleton()->setSellQuantity(1);
            close();
            gMaterielMenu_SHOP_VALUE.open();
        }
        redraw_ = 1;
    }
}
