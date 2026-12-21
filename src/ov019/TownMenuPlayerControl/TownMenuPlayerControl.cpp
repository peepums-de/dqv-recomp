// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenuPlayerControl/TownMenuPlayerControl.cpp, changed to DQV's
// DQV: the object is defined with the menus (gTownMenuPlayerControl), the
// member's item checks are main's (PlayerItemInfo's, not named yet),
// initialize starts with DqvMenuSelection's clear, setActiveCommand and
// getActiveCommand ask for the show command once, and the bag only adds a
// member in the item menu's count; setTakanome is gone.
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov016/status/FukuroItemInfo.hpp"
#include "main/global/DqvGlobal.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int func_0201cbb8();                 // DQV: DQIV's PlayerItemInfo::ableToShow
extern "C" int getPartyMemberItemCount(int chara);        // DQV: DQIV's PlayerItemInfo::getItemMaxCount
extern "C" int canPartyMemberEquipIndex(int chara, int index);    // DQV: DQIV's PlayerItemInfo::ableToEqip

THUMB TownMenuPlayerControl* TownMenuPlayerControl::getSingleton()
{
    return &gTownMenuPlayerControl;
}

THUMB void TownMenuPlayerControl::initialize()
{
    if (initializeLock_ == 1) {
        initializeLock_ = 0;
        return;
    }
    unkfunc_dqv_ov019_0217d800();
    targetMember_ = 0;
    unk_0a = 0;
    activeItemPage_ = 0;
    activeFukuro_ = 0;
    targetItem_ = 0;
    targetItemPage_ = 0;
    targetFukuro_ = 0;
    activeCommand_ = 0;
    activeTactics_ = 0;
    unk_20 = 0;
    unk_21 = 0;
    targetPage_ = 0;
    unk_24 = 0;
    unk_25 = 0;
    unk_26 = 0;
}

THUMB short TownMenuPlayerControl::getActiveItemIndexToAll()
{
    if (activeFukuro_) {
        return status::FukuroItemInfo::getIndexToAll(index_, activeItemPage_);
    } else {
        int index = index_ + activeItemPage_ * 6;
        int maxCount = getPartyMemberItemCount(member_);
        return index;
    }
}

THUMB short TownMenuPlayerControl::getTargetItemIndexToAll()
{
    if (targetFukuro_) {
        return status::FukuroItemInfo::getIndexToAll(targetItem_, targetItemPage_);
    } else {
        int index = targetItem_ + targetItemPage_ * 6;
        int maxCount = getPartyMemberItemCount(targetMember_);
        return index;
    }
}

THUMB void TownMenuPlayerControl::setActiveCommand(unsigned char activeCommand)
{
    int show = func_0201cbb8();
    activeCommand_ = activeCommand;
    if (activeFukuro_) {
        if (show == 1 && activeCommand > 2) {
            activeCommand_ += 1;
        } else if (activeCommand > 2) {
            activeCommand_ += 2;
        }
        return;
    }
    short item = index_;
    char page = activeItemPage_;
    if (!canPartyMemberEquipIndex(member_, item + page * 6) && show == 0) {
        if (activeCommand > 2) {
            activeCommand_ += 2;
        }
    } else if (!canPartyMemberEquipIndex(member_, item + page * 6)) {
        if (activeCommand > 2) {
            activeCommand_ += 1;
        }
    } else if (show == 0) {
        if (activeCommand > 3) {
            activeCommand_ += 1;
        }
    }
}

THUMB unsigned char TownMenuPlayerControl::getActiveCommand()
{
    unsigned char command = activeCommand_;
    int show = 0;
    int equip = 0;
    if (activeFukuro_ == 0) {
        equip = canPartyMemberEquipIndex(member_, getActiveItemIndexToAll());
    }
    if (func_0201cbb8() == 1) {
        show = 1;
    }
    switch (command) {
    case 4:
        if (activeFukuro_ == 1 || equip == 0) {
            command -= 1;
        }
        break;
    case 5:
        if (activeFukuro_ == 1) {
            if (show == 1) {
                command -= 1;
            } else {
                command -= 2;
            }
        } else if (show == 0 && equip == 0) {
            command -= 2;
        } else if (show == 0 || equip == 0) {
            command -= 1;
        }
        break;
    }
    return command;
}

THUMB unsigned char TownMenuPlayerControl::getDrawCharaCount(int menuType)
{
    int count = getPartyMemberCount(0);
    if (menuType == 2) {
        count++;
    }
    if (data_020d432c.check(0x82) && !data_020d432c.check(0x84)) {
        count--;
    }
    return count;
}

THUMB void TownMenuPlayerControl::setPlayerActiveItemByChangeMax()
{
    setPartyMode(1);
    int maxCount = getPartyMemberItemCount(member_);
    if (index_ + activeItemPage_ * 6 >= maxCount) {
        index_--;
        if (activeItemPage_ == 1 && index_ < 0) {
            activeItemPage_ = 0;
            index_ = 5;
        }
        if (index_ < 0) {
            activeItemPage_ = 0;
            index_ = 0;
        }
    }
}

THUMB void TownMenuPlayerControl::setFukuroActiveItemByChangeMax()
{
    int pageMax = status::FukuroItemInfo::getPageMax();
    if (activeItemPage_ >= pageMax) {
        activeItemPage_ = pageMax - 1;
        index_ = (unsigned char)(status::FukuroItemInfo::getPageItemCount(activeItemPage_) - 1);
        return;
    }
    if (index_ >= status::FukuroItemInfo::getPageItemCount(activeItemPage_)) {
        index_--;
        if (index_ < 0) {
            activeItemPage_--;
            index_ = 5;
            if (activeItemPage_ < 0) {
                activeItemPage_ = 0;
                index_ = 0;
            }
        }
    }
}

THUMB void TownMenuPlayerControl::setPlayerTargetItemByChangeMax()
{
    setPartyMode(1);
    int maxCount = getPartyMemberItemCount(targetMember_);
    if (targetItem_ + targetItemPage_ * 6 >= maxCount) {
        targetItem_--;
        if (targetItemPage_ == 1 && targetItem_ < 0) {
            targetItemPage_ = 0;
            targetItem_ = 5;
        }
        if (targetItem_ < 0) {
            targetItemPage_ = 0;
            targetItem_ = 0;
        }
    }
}

THUMB void TownMenuPlayerControl::setFukuroTargetItemByChangeMax()
{
    int pageMax = status::FukuroItemInfo::getPageMax();
    if (targetItemPage_ >= pageMax) {
        targetItemPage_ = pageMax - 1;
        targetItem_ = (unsigned char)(status::FukuroItemInfo::getPageItemCount(targetItemPage_) - 1);
        return;
    }
    if (targetItem_ >= status::FukuroItemInfo::getPageItemCount(targetItemPage_)) {
        targetItem_--;
        if (targetItem_ < 0) {
            targetItemPage_--;
            targetItem_ = 5;
            if (targetItemPage_ < 0) {
                targetItemPage_ = 0;
                targetItem_ = 0;
            }
        }
    }
}
