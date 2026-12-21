// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_SELL_QUANTITY.cpp, changed to DQV's
// (how many of a bag item to sell; the item is DqvMaterielMenuState's)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" int getSackItemNumber(int index);        // DQV: how many of the bag's item

THUMB void MaterielMenu_SHOP_SELL_QUANTITY::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    quantity_ = 1;
    listShown_ = 0;
    int index = unkfunc_dqv_ov019_0217c5ac()->index_;
    TextAPI::setMACRO0(0xa, 0x40000000, getSackItem(index, unkfunc_dqv_ov019_0217c5ac()->page_));
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageNOWAIT(MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->sellHowMany());
    g_TownMenuMessage.addMessageWAITKEY();
}

THUMB void MaterielMenu_SHOP_SELL_QUANTITY::menuExecute()
{
    MenuTemplate_materiel::shopSellQuantity(&menuItem_, menuItem_.active_);
}

THUMB void MaterielMenu_SHOP_SELL_QUANTITY::menuDraw()
{
    if (g_TownMenuMessage.isMessageWAITPROG() == 1) {
        setPartyMode(1);
        drawShopSellQuantityScreen(quantity_);
        menuItem_.drawActive();
    }
}

THUMB void MaterielMenu_SHOP_SELL_QUANTITY::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.isMessageWAITPROG() == 1) {
            if (listShown_ == 0) {
                redraw_ = 1;
                listShown_ = 1;
                return;
            }
            navigator_.setup(1, 1, 1);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result != 0) {
                if (result == 3) {
                    int mes[2] = {0, 0};
                    for (int i = 0; i < 2; i++) {
                        mes[i] = 0;
                    }
                    g_TownMenuMessage.clearMessageWAITPROG();
                    close();
                    MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()->celectNo(false, mes);
                    g_TownMenuMessage.openMessageForTALK();
                    g_TownMenuMessage.addMessage(mes[0], mes[1]);
                    g_TownMenuMessage.setMessageLastCursor(true);
                    gMaterielMenu_SHOP_SELL_SACK.open();
                }
                if (result == 2) {
                    g_TownMenuMessage.clearMessageWAITPROG();
                    MaterielMenu_SHOP_MANAGER::getSingleton()->setSellQuantity(quantity_);
                    close();
                    int index = unkfunc_dqv_ov019_0217c5ac()->index_;
                    getSackItem(index, unkfunc_dqv_ov019_0217c5ac()->page_);
                    gMaterielMenu_SHOP_VALUE.open();
                }
                if (result == 7) {
                    changeQuantity(true);
                }
                if (result == 6) {
                    changeQuantity(false);
                }
                redraw_ = 1;
            }
        } else if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
    }
}

THUMB void MaterielMenu_SHOP_SELL_QUANTITY::changeQuantity(bool add)
{
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    int count = getSackItemNumber(state->index_ + state->page_ * 6);
    if (add == true) {
        quantity_++;
        if (quantity_ > count) {
            quantity_ = 1;
        }
    } else {
        quantity_--;
        if (quantity_ < 1) {
            quantity_ = count;
        }
    }
}
