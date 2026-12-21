// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_ARRAYMENU.cpp, changed to DQV's
// (setPartyMode(6); choosing a formation page asks judgeArray and judgeArrayInCarriage, our
// names, which refuse with message 0xc3b71)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int func_0201cb74();                 // DQV: the carriage is there
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status

THUMB void BattleMenu_ARRAYMENU::menuSetup()
{
    setPartyMode(6);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    if (!gBattleMenuSub_HISTORY.isOpen()) {
        Ov018Singleton_02173f9c::getSingleton()->clear();
        Ov018Singleton_02173f9c::getSingleton()->activeChara_ = -1;
        gBattleMenuSub_HISTORY.open();
        gBattleMenuSub_HISTORY.commandChara_ = -1;
    }
    gBattleMenuSub_HISTORY.history_ = 1;
    gBattleMenuSub_HISTORY.update_ = 1;
    gBattleMenuSub_HISTORY.select_ = 0;
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = -1;
    cursorPos_ = 0;
}

THUMB void BattleMenu_ARRAYMENU::menuExecute()
{
    MenuTemplate_battle::BATTLE_ARRAYMENU_2x1(&menuItem_, cursorPos_);
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
}

THUMB void BattleMenu_ARRAYMENU::menuDraw()
{
    if (!g_TownMenuMessage.isOpen()) {
        drawFormationMenu();
        menuItem_.drawActive();
    }
}

THUMB int BattleMenu_ARRAYMENU::judgeArray()
{
    if (!BattleMenuJudge::getSingleton()->judgeBattleArrayChange() && menuItem_.active_ == 0) {
        return 1;
    }
    if (func_0201cb74()) {
        return judgeArrayInCarriage();
    }
    if (menuItem_.active_ == 1) {
        int count = status::g_Party.getCount();
        int num = 0;
        for (int i = 0; i < count; i++) {
            if (getPartyMemberStatusInfo(i)->isGrowType()) {
                num++;
            }
        }
        if (num > 1) {
            return 0;
        }
    }
    return 1;
}

THUMB int BattleMenu_ARRAYMENU::judgeArrayInCarriage()
{
    status::g_Party.setBattleMode();
    if (status::g_Party.getCount() == 1) {
        return 1;
    }
    if (status::g_Party.getPlayerStatus(0)->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x23)) {
        if (menuItem_.active_ == 1 && status::g_Party.getCarriageOutCount() > 1) {
            return 0;
        }
        return 2;
    }
    return 0;
}

THUMB void BattleMenu_ARRAYMENU::menuUpdate()
{
    setPartyMode(6);
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return;
    }
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        cancelItem_.result_ = 0;
        cancelItem_.lastresult_ = 0;
        close();
        gBattleMenu_ROOT.open();
        gBattleMenu_ROOT.menuItem_.active_ = 1;
        redraw_ = 1;
        return;
    }
    menuItem_.execInput();
    switch (menuItem_.result_) {
    case 1:
        cursorPos_ = menuItem_.active_;
        break;
    case 2:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        redraw_ = 1;
        selectArray();
        break;
    case 7:
        cursorPos_ = 1;
        menuItem_.active_ = 1;
        break;
    case 8:
        cursorPos_ = 0;
        menuItem_.active_ = 0;
        break;
    }
}

THUMB void BattleMenu_ARRAYMENU::selectArray()
{
    switch (judgeArray()) {
    case 0:
        close();
        Ov018Singleton_02173f9c::getSingleton()->activeChara_ = 0;
        if (menuItem_.active_ == 0) {
            gBattleMenu_ARRAY_CHANGE.open();
        } else {
            gBattleMenu_ARRAY_ALL.open();
        }
        break;
    case 1:
        g_TownMenuMessage.openMessageForBATTLE();
        g_TownMenuMessage.addMessage(0xc3b71);
        g_TownMenuMessage.setMessageLastCursor(false);
        break;
    case 2:
        g_TownMenuMessage.openMessageForBATTLE();
        g_TownMenuMessage.addMessage(0xc3b71);
        g_TownMenuMessage.setMessageLastCursor(false);
        break;
    }
}
