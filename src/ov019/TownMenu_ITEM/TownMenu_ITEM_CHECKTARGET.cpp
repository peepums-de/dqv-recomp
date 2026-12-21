// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ITEM/TownMenu_ITEM_CHECKTARGET.cpp, changed to DQV's
// DQV: no curse checks or sound and no lead member in the messages; the
// message's arguments are collected in a list and shown after the items
// moved; the members' items through main's functions (not named yet).
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_CHECKTARGET.hpp"
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_EQUIPCHECK.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetItem.hpp"
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" void drawPartyStatusWindows();                // DQV: draws the menu screen
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: DQIV's HaveItem::isEquipment
extern "C" int isPartyMemberInState(int member, int);  // DQV: with 1, DQIV's isDeath
extern "C" int getSackItemCount();                 // DQV: DQIV's FukuroItemInfo::getItemMaxCount
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" void movePartyMemberItem(int from, int slot, int to, int toSlot);  // DQV: gives a member's item to a member
extern "C" void givePartyMemberItemToSack(int from, int slot);      // DQV: puts a member's item in the bag
extern "C" void giveSackItemToMember(int index, int to, int toSlot);   // DQV: gives the bag's item to a member

THUMB void TownMenu_ITEM_CHECKTARGET::menuSetup()
{
    setPartyMode(1);
    activeFukuro_ = TownMenuPlayerControl::getSingleton()->activeFukuro_;
    targetFukuro_ = TownMenuPlayerControl::getSingleton()->targetFukuro_;
    fromActiveChara_ = TownMenuPlayerControl::getSingleton()->member_;
    toActiveChara_ = TownMenuPlayerControl::getSingleton()->targetMember_;
    activeItem_ = TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll();
    if (TownMenuPlayerControl::getSingleton()->targetItem_ == -1) {
        isSpace_ = 1;
        targetItem_ = -1;
    } else {
        isSpace_ = 0;
        if (!targetFukuro_) {
            targetItem_ = TownMenuPlayerControl::getSingleton()->getTargetItemIndexToAll();
        }
    }
}

THUMB void TownMenu_ITEM_CHECKTARGET::menuDraw()
{
    setPartyMode(1);
    drawPartyStatusWindows();
}

THUMB void TownMenu_ITEM_CHECKTARGET::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            close();
            returnToItemList();
        }
        return;
    }
    int actor = 0;
    int fromIname = 0;
    int target = 0;
    int toMaxIname = 0;
    int fukuroIname = 0;
    // the message: actor, target, item, item 1, item 2, then the message
    int message[6] = {0, 0, 0, 0, 0, 0};
    for (int i = 0; i < 6; i++) {
        message[i] = 0;
    }
    if (!activeFukuro_) {
        actor = getPartyMemberIndex(fromActiveChara_);
        curseItemID_ = getPartyMemberItem(fromActiveChara_, activeItem_);
        fromIname = getPartyMemberItem(fromActiveChara_, activeItem_);
    }
    if (!targetFukuro_) {
        target = getPartyMemberIndex(toActiveChara_);
        if (isSpace_ == 0) {
            toMaxIname = getPartyMemberItem(toActiveChara_, targetItem_);
        }
    }
    if (activeFukuro_ == 1) {
        short item = TownMenuPlayerControl::getSingleton()->index_;
        char page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
        curseItemID_ = getSackItem(item, page);
        fukuroIname = getSackItem(item, page);
    }
    if (activeFukuro_ == 1 && targetFukuro_ == 1) {
        message[2] = fukuroIname;
        message[5] = 0xc421a;
    } else if (fromActiveChara_ == toActiveChara_ && !activeFukuro_ && !targetFukuro_) {
        message[0] = actor;
        message[2] = fromIname;
        if (isPartyMemberInState(fromActiveChara_, 1) == 1) {
            message[1] = target;
            message[5] = 0xc4218;
        } else {
            message[5] = 0xc4216;
        }
        changeItem(0x10);
    } else {
        unsigned int flag = checkGiveFlag();
        switch (flag) {
        case 2:
            message[0] = actor;
            message[2] = fromIname;
            message[5] = 0xc4206;
            break;
        case 6:
            message[0] = actor;
            message[2] = fromIname;
            message[5] = 0xc4208;
            break;
        case 8:
            message[1] = target;
            if (isSpace_) {
                message[2] = fukuroIname;
                message[5] = 0xc420a;
            } else {
                message[3] = fukuroIname;
                message[4] = toMaxIname;
                message[5] = 0xc4210;
            }
            break;
        case 9:
            message[1] = target;
            if (isSpace_) {
                message[2] = fukuroIname;
                message[5] = 0xc420d;
            } else {
                message[3] = fukuroIname;
                message[4] = toMaxIname;
                message[5] = 0xc4213;
            }
            break;
        case 1:
            message[0] = actor;
            message[1] = target;
            if (isSpace_) {
                message[2] = fromIname;
                message[5] = 0xc41fa;
            } else {
                message[3] = fromIname;
                message[4] = toMaxIname;
                message[5] = 0xc4200;
            }
            break;
        case 4:
            message[0] = actor;
            message[1] = target;
            if (isSpace_) {
                message[2] = fromIname;
                message[5] = 0xc41f7;
            } else {
                message[3] = fromIname;
                message[4] = toMaxIname;
                message[5] = 0xc4200;
            }
            break;
        case 5:
            message[0] = actor;
            message[1] = target;
            if (isSpace_) {
                message[2] = fromIname;
                message[5] = 0xc41fd;
            } else {
                message[3] = fromIname;
                message[4] = toMaxIname;
                message[5] = 0xc4203;
            }
            break;
        default:
            message[0] = actor;
            message[1] = target;
            if (isSpace_) {
                message[2] = fromIname;
                message[5] = 0xc41f4;
            } else {
                message[3] = fromIname;
                message[4] = toMaxIname;
                message[5] = 0xc4200;
            }
            break;
        }
        changeItem(flag);
    }
    g_TownMenuMessage.openMessageForMENU();
    if (message[0] != 0) {
        TextAPI::setMACRO0(1, 0x50000000, message[0]);
    }
    if (message[1] != 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, message[1]);
    }
    if (message[2] != 0) {
        TextAPI::setMACRO0(10, 0x40000000, message[2]);
    }
    if (message[3] != 0) {
        TextAPI::setMACRO1(10, 0x40000000, message[3]);
    }
    if (message[4] != 0) {
        TextAPI::setMACRO2(10, 0x40000000, message[4]);
    }
    g_TownMenuMessage.addMessage(message[5]);
}

THUMB unsigned int TownMenu_ITEM_CHECKTARGET::checkGiveFlag()
{
    unsigned int giveFlag = 0;
    if (!targetFukuro_ && isPartyMemberInState(toActiveChara_, 1) == 1) {
        giveFlag |= 1;
    }
    if (!activeFukuro_ && isPartyMemberInState(fromActiveChara_, 1) == 1) {
        giveFlag |= 4;
    }
    if (targetFukuro_ == 1) {
        giveFlag |= 2;
    }
    if (activeFukuro_ == 1) {
        giveFlag |= 8;
    }
    return giveFlag;
}

THUMB void TownMenu_ITEM_CHECKTARGET::changeItem(unsigned int flag)
{
    switch (flag) {
    case 2:
    case 6:
        givePartyMemberItemToSack(fromActiveChara_, activeItem_);
        TownMenuPlayerControl::getSingleton()->setPlayerActiveItemByChangeMax();
        TownMenuPlayerControl::getSingleton()->setFukuroTargetItemByChangeMax();
        break;
    case 8:
    case 9:
        giveSackItemToMember(activeItem_, toActiveChara_, targetItem_);
        TownMenuPlayerControl::getSingleton()->setFukuroActiveItemByChangeMax();
        TownMenuPlayerControl::getSingleton()->setPlayerTargetItemByChangeMax();
        setTargetItem();
        close();
        gTownMenu_ITEM_EQUIPCHECK.open();
        break;
    default:
        movePartyMemberItem(fromActiveChara_, activeItem_, toActiveChara_, targetItem_);
        TownMenuPlayerControl::getSingleton()->setPlayerActiveItemByChangeMax();
        TownMenuPlayerControl::getSingleton()->setPlayerTargetItemByChangeMax();
        setTargetItem();
        if (flag != 0x10) {
            close();
            gTownMenu_ITEM_EQUIPCHECK.open();
        }
        break;
    }
}

THUMB void TownMenu_ITEM_CHECKTARGET::setTargetItem()
{
    int itemCount = getPartyMemberItemCount(toActiveChara_);
    for (unsigned char i = 0; i < itemCount; i++) {
        if (curseItemID_ == getPartyMemberItem(toActiveChara_, i) && !isPartyMemberItemEquipped(toActiveChara_, i)) {
            if (i > 6) {
                TownMenuPlayerControl::getSingleton()->targetItem_ = (unsigned char)(i - 6);
                TownMenuPlayerControl::getSingleton()->targetItemPage_ = 1;
            } else {
                TownMenuPlayerControl::getSingleton()->targetItem_ = i;
                TownMenuPlayerControl::getSingleton()->targetItemPage_ = 0;
            }
            return;
        }
    }
}

THUMB void TownMenu_ITEM_CHECKTARGET::returnToItemList()
{
    gTownMenuItemSelectTargetChara.close();
    gTownMenuItemSelectTargetItem.close();
    int count;
    if (activeFukuro_ == 1) {
        count = getSackItemCount();
    } else {
        count = getPartyMemberItemCount(fromActiveChara_);
    }
    if (count == 0) {
        gTownMenuItemSelectChara.fromMateriel_ = 0;
        gTownMenuItemSelectChara.open();
    } else {
        gTownMenuItemSelectItem.fromMateriel_ = 0;
        gTownMenuItemSelectItem.open();
    }
}
