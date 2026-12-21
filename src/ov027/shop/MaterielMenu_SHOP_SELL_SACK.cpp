// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_SELL_SACK.cpp, changed to DQV's
// (the bag's items, six a page; the cursor is kept in DqvMaterielMenuState)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/status/UseItem.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getSackItemCount();                 // DQV: how many items the bag holds
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" int getSackItemNumber(int index);        // DQV: how many of the bag's item

THUMB void MaterielMenu_SHOP_SELL_SACK::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(2, 3, getSackItemCount());
    navigator_.setPageNo(0);
    int count = getSackItemCount();
    int index = unkfunc_dqv_ov019_0217c5ac()->getItemIndex();
    int item = unkfunc_dqv_ov019_0217c5ac()->index_;
    int page = unkfunc_dqv_ov019_0217c5ac()->page_;
    // the item sold was the last: back to the one before
    if (index >= count) {
        do {
            item--;
            if (item < 0) {
                item = 0;
                page--;
                if (page < 0) {
                    page = 0;
                }
            }
            index = item + page * 6;
        } while (index != 0 && index >= count);
    }
    menuItem_.active_ = item;
    navigator_.setPageNo(page);
    unkfunc_dqv_ov019_0217c5ac()->index_ = item;
    unkfunc_dqv_ov019_0217c5ac()->page_ = page;
}

THUMB void MaterielMenu_SHOP_SELL_SACK::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void MaterielMenu_SHOP_SELL_SACK::menuDraw()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        drawShopScreen();
        return;
    }
    drawShopSellSackScreen();
    menuItem_.drawActive();
}

THUMB void MaterielMenu_SHOP_SELL_SACK::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return;
    }
    navigator_.setup(2, 3, getSackItemCount());
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        unkfunc_dqv_ov019_0217c5ac()->setIndex(menuItem_.active_);
        unkfunc_dqv_ov019_0217c5ac()->setPage(navigator_.getPageNo());
        if (result == 3) {
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
        }
        if (result == 2) {
            selectItem();
        }
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_SHOP_SELL_SACK::selectItem()
{
    int active = menuItem_.active_;
    int itemID = getSackItem(active, navigator_.getPageNo());
    close();
    if (status::UseItem::getSellType(itemID) == 1) {
        gMaterielMenu_SHOP_VALUE.open();
        return;
    }
    if (getSackItemNumber(navigator_.getIndex(menuItem_.active_)) == 1) {
        MaterielMenu_SHOP_MANAGER::getSingleton()->setSellQuantity(1);
        gMaterielMenu_SHOP_VALUE.open();
        return;
    }
    gMaterielMenu_SHOP_SELL_QUANTITY.open();
}
