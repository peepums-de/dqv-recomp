// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_MAGIC2PARTY.cpp, changed to DQV's
// (the party through DQV's accessors; a revival spell puts the cursor on the first fallen member)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberAction(int member, int index);    // DQV: the member's action
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" status::HaveBattleStatus* getPartyMemberBattleStatus(int index);  // DQV: the member's battle status

THUMB void BattleMenu_MAGIC2PARTY::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    partyMax_ = getPartyMemberCount(2);
    magic_ = Ov018Singleton_02173f9c::getSingleton()->activeMagic_;
    if (isReviveMagic(getPartyMemberAction(Ov018Singleton_02173f9c::getSingleton()->activeChara_, magic_))) {
        for (int i = 0; i < partyMax_; i++) {
            if (getPartyMemberStatusInfo(i)->isDeath()) {
                menuItem_.active_ = i;
                return;
            }
        }
    }
}

THUMB void BattleMenu_MAGIC2PARTY::menuExecute()
{
    setPartyMode(2);
    navigator_.setup(2, 2, partyMax_);
    MenuTemplate_battle::BATTLE_PARTY_2x2(&menuItem_, partyMax_);
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
}

THUMB void BattleMenu_MAGIC2PARTY::menuDraw()
{
    drawMagicOnPartyMenu();
    menuItem_.drawActive();
}

THUMB void BattleMenu_MAGIC2PARTY::menuUpdate()
{
    setPartyMode(2);
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        getPartyMemberBattleStatus(chara)->setSelectCommand(status::HaveBattleStatus::UseAction, -1);
        close();
        gBattleMenu_MAGIC.open();
        gBattleMenu_MAGIC.setActiveMagicPos(activeMagicPos_);
        return;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        redraw_ = 1;
        if (result == 2) {
            close();
            BattleMenuJudge::getSingleton()->setMagicParty(magic_, menuItem_.active_);
            BattleMenuJudge::getSingleton()->setNextPlayer();
        }
        int target = menuItem_.active_;
        Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
        return;
    }
    int target = menuItem_.active_;
    Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
}

// DQV: Zaoral and Zaoriku
THUMB bool BattleMenu_MAGIC2PARTY::isReviveMagic(int action)
{
    if (action == 0x3d) {
        return true;
    }
    if (action == 0x3e) {
        return true;
    }
    return false;
}
