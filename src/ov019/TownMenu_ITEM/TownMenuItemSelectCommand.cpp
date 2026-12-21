// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ITEM/TownMenuItemSelectCommand.cpp, changed to DQV's
// DQV: no cancel button (the pad's cancel goes back to the item list), the
// throw question and its answers are handled here (DQIV's
// TownMenuItemMessage), using an item with no target opens DqvItemUseMenu,
// equipping equips at once, showing an item says who can equip it with the
// item's own message slots; the tarot cards and the result messages are
// gone. The members' items through main's functions (not named yet).
#include "ov016/TownMenu_ITEM/TownMenuItemSelectCommand.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_USE.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov016/status/FukuroItemInfo.hpp"
#include "ov019/DqvItemUseMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"
#include "main/text/TextHook.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int canPartyMemberEquip(int member, int item);     // DQV: 1 if the member takes the item as it is
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" int getPartyMemberItemFlags(int member, int slot);     // DQV: DQIV's PlayerItemInfo::getItemPlayerCommandFlag
extern "C" void equipPartyMemberItem(int member, int slot, int type);  // DQV: equips the member's item
extern "C" int isPartyMemberInState(int member, int);  // DQV: with 1, DQIV's isDeath
extern "C" int getSackItemCount();                 // DQV: DQIV's FukuroItemInfo::getItemMaxCount
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" int getSackItemFlags();                 // DQV: DQIV's FukuroItemInfo::getItemFukuroCommandFlag

THUMB void TownMenuItemSelectCommand::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->getActiveCommand();
    activeChara_ = 0;
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
        char page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
        itemID_ = getSackItem(TownMenuPlayerControl::getSingleton()->index_, page);
    } else {
        activeChara_ = TownMenuPlayerControl::getSingleton()->member_;
        itemID_ = getPartyMemberItem(activeChara_, TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll());
    }
    navigator_.setupBase();
    mode_ = 3;
}

THUMB void TownMenuItemSelectCommand::menuExecute()
{
    setPartyMode(1);
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_) {
        commandFlag_ = getSackItemFlags();
    } else {
        commandFlag_ = getPartyMemberItemFlags(activeChara_, TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll());
    }
    MenuTemplate_town::townMenuItemCommand(&menuItem_, commandFlag_, menuItem_.active_);
}

THUMB void TownMenuItemSelectCommand::menuDraw()
{
    setPartyMode(1);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawItemCommandScreen(messageOpen, 0, itemID_, TownMenuPlayerControl::getSingleton()->activeItemPage_);
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void TownMenuItemSelectCommand::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            switch (mode_) {
            case 0:
                // thrown away
                if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
                    short item = TownMenuPlayerControl::getSingleton()->index_;
                    status::FukuroItemInfo::getItemId(item, TownMenuPlayerControl::getSingleton()->activeItemPage_);
                    TownMenuPlayerControl::getSingleton()->setFukuroActiveItemByChangeMax();
                    if (getSackItemCount() == 0) {
                        close();
                        gTownMenuItemSelectChara.fromMateriel_ = 0;
                        gTownMenuItemSelectChara.open();
                    }
                } else {
                    throwPartyMemberItem(activeChara_, TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll());
                    TownMenuPlayerControl::getSingleton()->setPlayerActiveItemByChangeMax();
                    if (getPartyMemberItemCount(activeChara_) == 0) {
                        close();
                        gTownMenuItemSelectChara.fromMateriel_ = 0;
                        gTownMenuItemSelectChara.open();
                    }
                }
                g_TownMenuMessage.openMessageForMENU();
                TextAPI::setMACRO0(10, 0x40000000, itemID_);
                g_TownMenuMessage.addMessage(0xc4230);
                TownMenuPlayerControl::getSingleton()->setActiveCommand(0);
                mode_ = 3;
                return;
            case 1:
                g_TownMenuMessage.openMessageForMENU();
                TextAPI::setMACRO0(10, 0x40000000, itemID_);
                g_TownMenuMessage.addMessage(0xc4232);
                g_TownMenuMessage.setYesNo();
                mode_ = 0;
                return;
            case 2:
                g_TownMenuMessage.close();
                mode_ = 3;
                return;
            default:
                openItemListOrCharaSelect();
                return;
            }
        }
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            mode_ = 3;
        }
        return;
    }
    navigator_.setup(3, 2, getCommandCount());
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    TownMenuPlayerControl::getSingleton()->setActiveCommand(menuItem_.active_);
    if (result == 3) {
        close();
        gTownMenuItemSelectItem.fromMateriel_ = 0;
        gTownMenuItemSelectItem.open();
    }
    if (result == 2) {
        unsigned char command = TownMenuPlayerControl::getSingleton()->activeCommand_;
        if (command != TownMenuPlayerControl::getSingleton()->unk_26) {
            TownMenuPlayerControl::getSingleton()->targetMember_ = 0;
            TownMenuPlayerControl::getSingleton()->targetPage_ = 0;
        }
        TownMenuPlayerControl::getSingleton()->unk_26 = command;
        if (command != 5 && unkfunc_dqv_ov019_0216fba8() == 1) {
            return;
        }
        switch (command) {
        case 0:
            judgeUseItem();
            return;
        case 1:
            close();
            gTownMenuItemSelectTargetChara.open();
            return;
        case 2:
            judgeThrowItem();
            return;
        case 3:
            judgeEquipItem();
            return;
        case 4:
            setItemShowAction();
            return;
        case 5:
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            return;
        }
        return;
    }
    redraw_ = 1;
}

THUMB void TownMenuItemSelectCommand::judgeUseItem()
{
    setPartyMode(1);
    int targetChara = TownMenuPlayerControl::getSingleton()->targetMember_;
    if (targetChara >= getPartyMemberCount(0)) {
        TownMenuPlayerControl::getSingleton()->targetMember_ = 0;
    }
    int fukuro = TownMenuPlayerControl::getSingleton()->activeFukuro_;
    if (fukuro == 0 && isPartyMemberInState(activeChara_, 1) == 1) {
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(activeChara_));
        TextAPI::setMACRO0(10, 0x40000000, itemID_);
        g_TownMenuMessage.addMessage(0xc40dc);
        return;
    }
    if (status::UseItem::getUseArea(itemID_) == status::UseItem::One && status::UseItem::getUseType(itemID_) != status::UseItem::Myself) {
        close();
        gTownMenu_ITEM_USE.open();
        return;
    }
    if (itemID_ == 0xa8 && fukuro == 1) {
        close();
        gTownMenu_ITEM_USE.open();
        return;
    }
    if (itemID_ == 0xfe) {
        if (g_GlobalDQ4.isPartId(6) == 1) {
            close();
            g_cmnPartyInfo.unk_dqv_9c = 1;
            data_0209d6cc.unk_048 = 0;
            data_0209d6cc.unkfunc_dqv_02009ce8();
            return;
        }
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc41eb);
        return;
    }
    close();
    data_ov019_02182fc0.open();
}

THUMB void TownMenuItemSelectCommand::judgeEquipItem()
{
    setPartyMode(1);
    int activeItem = TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll();
    equipPartyMemberItem(activeChara_, activeItem, status::UseItem::getItemType(itemID_));
    g_TownMenuMessage.openMessageForMENU();
    TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(activeChara_));
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    if (isPartyMemberInState(activeChara_, 1) == 1) {
        g_TownMenuMessage.addMessage(0xc421f);
    } else {
        g_TownMenuMessage.addMessage(0xc421d);
    }
    TownMenuPlayerControl::getSingleton()->setActiveCommand(0);
    menuItem_.active_ = 0;
}

THUMB void TownMenuItemSelectCommand::setItemShowAction()
{
    setPartyMode(1);
    int itemValue = status::UseItem::getBuyPrice(itemID_);
    int equipMemberCount = 0;
    g_TownMenuMessage.openMessageForMENU();
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    TextAPI::setMACRO0(0x4b, 0xf0000000, itemValue);
    if (status::UseItem::getItemType(itemID_) <= 4) {
        gTextHook.resetEQUIPABLE_PC();
        for (int i = 0; i < getPartyMemberCount(0); i++) {
            if (canPartyMemberEquip(i, itemID_) == 1) {
                gTextHook.setEQUIPABLE_PC(getPartyMemberIndex(i));
                equipMemberCount++;
            }
        }
    }
    switch (itemID_) {
    case 0xac:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0x11c);
        break;
    case 0xad:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0x11e);
        break;
    case 0xae:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0xd9);
        break;
    case 0xaf:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0xda);
        break;
    }
    g_TownMenuMessage.addMessage(status::UseItem::getJudgeMessage(itemID_, 0));
    for (int i = 1; i < 5; i++) {
        int message = status::UseItem::getJudgeMessage(itemID_, i);
        if (message != 0) {
            g_TownMenuMessage.addMessage(message);
        }
    }
    if (equipMemberCount == 0) {
        int message = status::UseItem::getJudgeMessage(itemID_, 5);
        if (message != 0) {
            g_TownMenuMessage.addMessage(message);
        }
    } else if (equipMemberCount == getPartyMemberCount(0)) {
        int message = status::UseItem::getJudgeMessage(itemID_, 6);
        if (message != 0) {
            g_TownMenuMessage.addMessage(message);
        }
    } else {
        int message = status::UseItem::getJudgeMessage(itemID_, 7);
        if (message != 0) {
            g_TownMenuMessage.addMessage(message);
        }
    }
    int message = status::UseItem::getJudgeMessage(itemID_, 8);
    if (message != 0) {
        g_TownMenuMessage.addMessage(message);
    }
}

THUMB void TownMenuItemSelectCommand::judgeThrowItem()
{
    g_TownMenuMessage.openMessageForMENU();
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    switch (status::UseItem::getThrowType(itemID_)) {
    case status::UseItem::THROW_OK:
        g_TownMenuMessage.addMessage(0xc422d);
        g_TownMenuMessage.setYesNo();
        mode_ = 0;
        return;
    case status::UseItem::THROW_NG:
        g_TownMenuMessage.addMessage(0xc4235);
        mode_ = 3;
        return;
    case status::UseItem::THROW_DIFFICULT:
        g_TownMenuMessage.addMessage(0xc422d);
        g_TownMenuMessage.setYesNo();
        mode_ = 1;
        return;
    }
}

THUMB int TownMenuItemSelectCommand::getCommandCount()
{
    switch (commandFlag_) {
        case 1:
        case 2:
            return 5;
        case 3:
            return 6;
    }
    return 4;
}

THUMB void TownMenuItemSelectCommand::openItemListOrCharaSelect()
{
    int count = getSackItemCount();
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 0) {
        count = getPartyMemberItemCount(activeChara_);
    }
    close();
    if (count == 0) {
        gTownMenuItemSelectChara.fromMateriel_ = 0;
        gTownMenuItemSelectChara.open();
    } else {
        gTownMenuItemSelectItem.fromMateriel_ = 0;
        gTownMenuItemSelectItem.open();
    }
}

THUMB int TownMenuItemSelectCommand::unkfunc_dqv_ov019_0216fba8()
{
    int result = 0;
    if (data_020d432c.check(0x82) && !data_020d432c.check(0x84)) {
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc42a8);
        result = 1;
    }
    return result;
}
