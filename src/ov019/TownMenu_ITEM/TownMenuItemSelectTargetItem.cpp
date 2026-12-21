// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ITEM/TownMenuItemSelectTargetItem.cpp, changed to DQV's
// DQV: only a member's items (the bag goes to ITEM_CHECKTARGET straight
// from the member list), no cancel or page buttons, no lock or sound;
// choosing a slot opens ITEM_CHECKTARGET after closing this menu.
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetItem.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_CHECKTARGET.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberItemCount(int chara);        // DQV: DQIV's PlayerItemInfo::getItemMaxCount

THUMB void TownMenuItemSelectTargetItem::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->targetItem_;
    navigator_.setupBase();
    navigator_.setPageNo(TownMenuPlayerControl::getSingleton()->targetItemPage_);
    if (getPartyMemberItemCount(TownMenuPlayerControl::getSingleton()->targetMember_) < 12) {
        TownMenuPlayerControl::getSingleton()->targetItem_ = -1;
    }
}

THUMB void TownMenuItemSelectTargetItem::menuExecute()
{
    setPartyMode(1);
    int targetChara = TownMenuPlayerControl::getSingleton()->targetMember_;
    char page = TownMenuPlayerControl::getSingleton()->targetItemPage_;
    int count;
    if (getPartyMemberItemCount(targetChara) > 5) {
        count = getPartyMemberItemCount(targetChara) - page * 6 + 1;
        if (count > 6) {
            count = 6;
        }
    } else {
        count = getPartyMemberItemCount(targetChara) + 1;
    }
    MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(&menuItem_, count, menuItem_.active_);
}

THUMB void TownMenuItemSelectTargetItem::menuDraw()
{
    setPartyMode(1);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawItemTargetItemScreen(messageOpen);
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void TownMenuItemSelectTargetItem::menuUpdate()
{
    setPartyMode(1);
    int targetChara = TownMenuPlayerControl::getSingleton()->targetMember_;
    if (getPartyMemberItemCount(targetChara) < 12) {
        navigator_.setup(2, 3, getPartyMemberItemCount(targetChara) + 1);
    } else {
        navigator_.setup(2, 3, 12);
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        TownMenuPlayerControl::getSingleton()->setTargetItemPage(navigator_.getPageNo());
        if (isEmptySlotSelected(navigator_.getPageNo()) == 1) {
            TownMenuPlayerControl::getSingleton()->targetItem_ = -1;
        } else {
            TownMenuPlayerControl::getSingleton()->setTargetItem(menuItem_.active_);
        }
        if (result == 3) {
            close();
            gTownMenuItemSelectTargetChara.open();
        }
        if (result == 2) {
            close();
            gTownMenu_ITEM_CHECKTARGET.open();
        }
        redraw_ = 1;
    }
}

THUMB int TownMenuItemSelectTargetItem::isEmptySlotSelected(int page)
{
    short targetChara = TownMenuPlayerControl::getSingleton()->targetMember_;
    if (getPartyMemberItemCount(targetChara) != 12 && getPartyMemberItemCount(targetChara) == page * 6 + menuItem_.getActive()) {
        return 1;
    }
    return 0;
}
