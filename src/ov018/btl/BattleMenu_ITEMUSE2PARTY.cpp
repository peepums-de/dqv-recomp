// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_ITEMUSE2PARTY.cpp, changed to DQV's
// (the party through DQV's accessors; a reviving item puts the cursor on the first fallen member)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" status::HaveBattleStatus* getPartyMemberBattleStatus(int index);  // DQV: the member's battle status

THUMB void BattleMenu_ITEMUSE2PARTY::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    activeChara_ = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    activeItem_ = Ov018Singleton_02173f9c::getSingleton()->activeItem_;
    partyMax_ = getPartyMemberCount(2);
    if (isReviveItem(getPartyMemberItem(activeChara_, activeItem_))) {
        for (int i = 0; i < partyMax_; i++) {
            if (getPartyMemberStatusInfo(i)->isDeath()) {
                menuItem_.active_ = i;
                return;
            }
        }
    }
}

THUMB void BattleMenu_ITEMUSE2PARTY::menuExecute()
{
    setPartyMode(2);
    navigator_.setup(2, 2, partyMax_);
    MenuTemplate_battle::BATTLE_PARTY_2x2(&menuItem_, partyMax_);
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
}

THUMB void BattleMenu_ITEMUSE2PARTY::menuDraw()
{
    setPartyMode(2);
    drawItemUseOnPartyMenu();
    menuItem_.drawActive();
}

THUMB void BattleMenu_ITEMUSE2PARTY::menuUpdate()
{
    setPartyMode(2);
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
        int item = Ov018Singleton_02173f9c::getSingleton()->activeItem_;
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
        if (info->isEquipEnable(info->haveItem_.getItem(item))) {
            gUnkBattleMenu_0216cf44.open();
        } else {
            gBattleMenu_ITEM.open();
        }
        getPartyMemberBattleStatus(chara)->setSelectCommand(status::HaveBattleStatus::UseItem, -1);
        close();
        return;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        redraw_ = 1;
        if (result == 2) {
            close();
            BattleMenuJudge::getSingleton()->setItemParty(activeItem_, menuItem_.active_);
            BattleMenuJudge::getSingleton()->setNextPlayer();
        }
        int target = menuItem_.active_;
        Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
    }
    int target = menuItem_.active_;
    Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
}

// DQV: the Yggdrasil leaf and item 0xA5
THUMB bool BattleMenu_ITEMUSE2PARTY::isReviveItem(int item)
{
    if (item == 0x27) {
        return true;
    }
    if (item == 0xa5) {
        return true;
    }
    return false;
}
