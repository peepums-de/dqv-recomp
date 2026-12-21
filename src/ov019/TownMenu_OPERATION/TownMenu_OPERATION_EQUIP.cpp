// Dragon Quest V: the equipment page of the town operation menu (overlay 19).
// DQV's own layout: one member (the player control's) at a time, a page per
// item type from weapon to accessory, then back to the menu. The list holds
// the member's item positions; main's equipPartyMemberItem equips. Accessories may
// be worn together: choosing one puts it on or takes it off, and the
// buttons under the list remove them all or finish. The equipment sort is
// off while the accessory page is up (HaveItem::sortOn_).
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_EQUIP.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov019/DqvEquipMemberMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int equipPartyMemberItem(int member, int index, int itemType);  // DQV: equips the item (1: the one worn is cursed, 2: worn already)
extern "C" void sortPartyMemberEquipmentForTest(int member, int index);   // DQV: takes the item off
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status

static inline void sortEquipment(int member)
{
    status::HaveItem::sortOn_ = 1;
    getPartyMemberStatusInfo(member)->haveItem_.sortEquipment();
}

THUMB void TownMenu_OPERATION_EQUIP::menuSetup()
{
    setPartyMode(1);
    itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    buttonItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    itemNavigator_.setupBase();
    buttonNavigator_.setupBase();
    itemType_ = ITEM_WEAPON;
    itemCount_ = 0;
    button_ = 1;
    for (int i = 0; i < 12; i++) {
        itemPosList_[i] = 0;
    }
    setItemTypeList();
    itemNavigator_.setup(2, 3, itemCount_);
}

THUMB void TownMenu_OPERATION_EQUIP::menuExecute()
{
    setPartyMode(1);
    MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(&itemItem_, itemNavigator_.getCountInPage(), itemItem_.active_);
    MenuTemplate_town::townMenuTwoButtons(&buttonItem_);
}

THUMB void TownMenu_OPERATION_EQUIP::menuDraw()
{
    setPartyMode(1);
    if (!g_TownMenuMessage.isOpen()) {
        drawEquipScreen(itemPosList_, itemCount_, itemType_, button_);
        itemItem_.drawActive();
        buttonItem_.drawActive();
    }
}

THUMB void TownMenu_OPERATION_EQUIP::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
        }
        return;
    }
    itemNavigator_.setup(2, 3, itemCount_);
    int result = MenuUpdate_Assist::menuSelect(itemItem_, itemNavigator_);
    if (result != 0) {
        TownMenuPlayerControl::getSingleton()->setActiveItemPage(itemNavigator_.getPageNo());
        TownMenuPlayerControl::getSingleton()->setActiveItem(itemItem_.active_);
        if (result == 3) {
            itemType_--;
            if (itemType_ < ITEM_WEAPON) {
                close();
                data_ov019_021831c0.open();
                return;
            }
            setItemTypeList();
            itemItem_.active_ = 0;
            itemNavigator_.setPageNo(0);
            TownMenuPlayerControl::getSingleton()->setActiveItemPage(0);
        }
        if (result == 2) {
            if (itemType_ >= ITEM_WEAPON && itemType_ < ITEM_ACCESSORY) {
                setEquip();
            } else if (itemType_ == ITEM_ACCESSORY) {
                setAccessory();
            } else if (itemType_ > ITEM_ACCESSORY) {
                sortEquipment(TownMenuPlayerControl::getSingleton()->member_);
                close();
                gTownMenu_ROOT.open();
                gTownMenu_ROOT.menuItem_.active_ = TownMenu_ROOT::ROOT_OPERATION;
            }
        }
        if (result == 4 || result == 5) {
            int active = itemItem_.active_;
            itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
            buttonItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
            if (itemType_ == ITEM_ACCESSORY) {
                if (active % 2 == 1) {
                    buttonItem_.active_ = 1;
                    button_ = 1;
                } else {
                    buttonItem_.active_ = 0;
                    button_ = 0;
                }
            }
            TownMenuPlayerControl::getSingleton()->setActiveItem(-1);
        }
        redraw_ = 1;
        return;
    }
    if (itemType_ == ITEM_ACCESSORY) {
        buttonNavigator_.setup(2, 1, 2);
    } else {
        buttonNavigator_.setup(1, 1, 1);
    }
    int lastButton = buttonItem_.active_;
    result = MenuUpdate_Assist::menuSelect(buttonItem_, buttonNavigator_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        itemType_--;
        if (itemType_ < ITEM_WEAPON) {
            sortEquipment(TownMenuPlayerControl::getSingleton()->member_);
            close();
            data_ov019_021831c0.open();
            return;
        }
        setItemTypeList();
    }
    if (result == 2) {
        if (itemType_ >= ITEM_WEAPON && itemType_ < ITEM_ACCESSORY) {
            sortEquipment(TownMenuPlayerControl::getSingleton()->member_);
            removeEquipment();
        } else if (itemType_ >= ITEM_ACCESSORY) {
            if (buttonItem_.active_ == 0) {
                for (int i = 0; i < itemCount_; i++) {
                    sortPartyMemberEquipmentForTest(TownMenuPlayerControl::getSingleton()->member_, itemPosList_[i]);
                }
            } else {
                sortEquipment(TownMenuPlayerControl::getSingleton()->member_);
                close();
                gTownMenu_ROOT.open();
                gTownMenu_ROOT.menuItem_.active_ = TownMenu_ROOT::ROOT_OPERATION;
                return;
            }
        }
    }
    if (result == 4 && itemCount_ != 0) {
        int button = buttonItem_.active_;
        int active = 4;
        itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        buttonItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        while (active >= itemCount_ - itemNavigator_.getIndex(itemItem_.active_)) {
            active -= 2;
        }
        if (itemType_ == ITEM_ACCESSORY) {
            int page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
            if (button == 1) {
                int count = itemCount_ - page * 6;
                if (active + 1 < count) {
                    active++;
                } else if (count != 1) {
                    active--;
                }
            }
        }
        itemItem_.active_ = active;
        TownMenuPlayerControl::getSingleton()->setActiveItem(active);
        button_ = 0;
    }
    if (result == 5 && itemCount_ != 0) {
        int button = buttonItem_.active_;
        itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        buttonItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        if (itemType_ == ITEM_ACCESSORY) {
            int page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
            if (button == 1 && itemCount_ - page * 6 >= 2) {
                itemItem_.active_ = 1;
            }
        }
        TownMenuPlayerControl::getSingleton()->setActiveItem(itemItem_.active_);
    }
    if (result == 7 || (itemType_ < ITEM_ACCESSORY && lastButton < buttonItem_.active_)) {
        if (itemType_ < ITEM_ACCESSORY) {
            buttonItem_.active_ = 0;
        }
        if (itemCount_ > 6) {
            int page = TownMenuPlayerControl::getSingleton()->activeItemPage_ + 1 > 1 ? 0 : 1;
            TownMenuPlayerControl::getSingleton()->setActiveItemPage(page);
            buttonNavigator_.setPageNo(page);
            itemNavigator_.setPageNo(page);
            button_ = 0;
        }
    }
    if (result == 6 && itemCount_ > 6) {
        int page = TownMenuPlayerControl::getSingleton()->activeItemPage_ - 1 < 0 ? 1 : 0;
        TownMenuPlayerControl::getSingleton()->setActiveItemPage(page);
        buttonNavigator_.setPageNo(page);
        itemNavigator_.setPageNo(page);
    }
    if (itemType_ == ITEM_ACCESSORY && buttonItem_.active_ == 1) {
        button_ = 1;
    } else {
        button_ = 0;
    }
    redraw_ = 1;
}

THUMB void TownMenu_OPERATION_EQUIP::setItemTypeList()
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int count = getPartyMemberItemCount(member);
    int page;
    int active = itemItem_.active_;
    page = itemNavigator_.getPageNo();
    itemCount_ = 0;
    for (int i = 0; i < 12; i++) {
        itemPosList_[i] = 0;
    }
    for (int i = 0; i < count; i++) {
        if (itemType_ == status::UseItem::getItemType(getPartyMemberItem(member, i))) {
            itemPosList_[itemCount_] = i;
            itemCount_++;
        }
    }
    if (itemCount_ == 0) {
        itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        buttonItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        TownMenuPlayerControl::getSingleton()->setActiveItem(-1);
    } else {
        itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        buttonItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        TownMenuPlayerControl::getSingleton()->setActiveItem(0);
        if (itemType_ == ITEM_ACCESSORY) {
            itemItem_.active_ = active;
            TownMenuPlayerControl::getSingleton()->setActiveItem(active);
        }
    }
    if (itemType_ == ITEM_ACCESSORY) {
        if (itemCount_ != 0) {
            TownMenuPlayerControl::getSingleton()->setActiveItem(active);
        }
        TownMenuPlayerControl::getSingleton()->setActiveItemPage(page);
        status::HaveItem::sortOn_ = 0;
    } else {
        status::HaveItem::sortOn_ = 1;
    }
}

THUMB void TownMenu_OPERATION_EQUIP::setEquip()
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int index = itemPosList_[itemNavigator_.getIndex(itemItem_.active_)];
    if (equipPartyMemberItem(member, index, itemType_) == 1) {
        int item = getPartyMemberItem(member, index);
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(member));
        TextAPI::setMACRO0(10, 0x40000000, item);
        g_TownMenuMessage.addMessage(0xc4227);
    } else {
        itemType_++;
        setItemTypeList();
    }
    itemItem_.active_ = 0;
    itemNavigator_.setPageNo(0);
    TownMenuPlayerControl::getSingleton()->setActiveItemPage(0);
}

THUMB void TownMenu_OPERATION_EQUIP::removeEquipment()
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int index = itemPosList_[itemNavigator_.getIndex(itemItem_.active_)];
    if (itemType_ == status::UseItem::getItemType(getPartyMemberItem(member, index))) {
        sortPartyMemberEquipmentForTest(member, index);
    }
    itemType_++;
    setItemTypeList();
    itemItem_.active_ = 0;
    itemNavigator_.setPageNo(0);
    TownMenuPlayerControl::getSingleton()->setActiveItemPage(0);
}

THUMB void TownMenu_OPERATION_EQUIP::setAccessory()
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int index = itemPosList_[itemNavigator_.getIndex(itemItem_.active_)];
    switch (equipPartyMemberItem(member, index, ITEM_ACCESSORY)) {
    case 1: {
        int item = getPartyMemberItem(member, index);
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(member));
        TextAPI::setMACRO0(10, 0x40000000, item);
        g_TownMenuMessage.addMessage(0xc4227);
        break;
    }
    case 2:
        sortPartyMemberEquipmentForTest(member, index);
        break;
    }
    setItemTypeList();
}
