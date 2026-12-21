// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ITEM/TownMenu_ITEM_EQUIPCHECK.cpp, changed to DQV's
// DQV: the member's items through main's functions (not named yet), no
// curse checks or sound (equipping tells a fallen member apart), a
// draw step, and the item menus get a flag cleared before they open.
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_EQUIPCHECK.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetItem.hpp"
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" void drawPartyStatusWindows();                // DQV: draws the menu screen
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int canPartyMemberEquip(int member, int item);     // DQV: 1 if the member takes the item as it is
extern "C" void equipPartyMemberItem(int member, int slot, int type);  // DQV: equips the member's item
extern "C" int isPartyMemberInState(int member, int);  // DQV: with 1, DQIV's isDeath
extern "C" int getSackItemCount();                 // DQV: DQIV's FukuroItemInfo::getItemMaxCount

THUMB void TownMenu_ITEM_EQUIPCHECK::menuSetup()
{
    setPartyMode(1);
    target_ = TownMenuPlayerControl::getSingleton()->targetMember_;
    if (TownMenuPlayerControl::getSingleton()->targetItem_ == -1) {
        targetItem_ = (char)(getPartyMemberItemCount(target_) - 1);
    } else {
        targetItem_ = TownMenuPlayerControl::getSingleton()->getTargetItemIndexToAll();
    }
    itemID_ = getPartyMemberItem(target_, targetItem_);
    mode_ = 0;
}

THUMB void TownMenu_ITEM_EQUIPCHECK::menuDraw()
{
    setPartyMode(1);
    drawPartyStatusWindows();
}

THUMB void TownMenu_ITEM_EQUIPCHECK::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            equipItem();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            close();
            openItemRoot();
        }
        return;
    }
    if (mode_ == 2) {
        openItemRoot();
    }
}

THUMB void TownMenu_ITEM_EQUIPCHECK::equipItem()
{
    switch (mode_) {
    case 0:
        if (canPartyMemberEquip(target_, itemID_)) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xc4229);
            g_TownMenuMessage.setYesNo();
            mode_ = 1;
        } else {
            openItemRoot();
        }
        break;
    case 1:
        mode_ = 2;
        equipPartyMemberItem(target_, targetItem_, status::UseItem::getItemType(itemID_));
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(target_));
        TextAPI::setMACRO0(10, 0x40000000, itemID_);
        if (isPartyMemberInState(target_, 1) == 1) {
            g_TownMenuMessage.addMessage(0xc421f);
        } else {
            g_TownMenuMessage.addMessage(0xc421d);
        }
        break;
    case 2:
        openItemRoot();
        break;
    }
}

THUMB void TownMenu_ITEM_EQUIPCHECK::openItemRoot()
{
    close();
    gTownMenuItemSelectTargetChara.close();
    gTownMenuItemSelectTargetItem.close();
    int count;
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_) {
        count = getSackItemCount();
    } else {
        count = getPartyMemberItemCount(TownMenuPlayerControl::getSingleton()->member_);
    }
    if (count == 0) {
        gTownMenuItemSelectChara.fromMateriel_ = 0;
        gTownMenuItemSelectChara.open();
    } else {
        gTownMenuItemSelectItem.fromMateriel_ = 0;
        gTownMenuItemSelectItem.open();
    }
}
