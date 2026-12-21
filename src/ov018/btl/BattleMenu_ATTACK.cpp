// Dragon Quest V: DQIV-DECOMP's src/ov015/btl/BattleMenu_ATTACK.cpp rewritten for DQV: the enemy
// list moved to gBattleMenu_ov018_02178b1c, this menu only confirms the attack's target
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

THUMB void BattleMenu_ATTACK::menuSetup()
{
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
}

THUMB void BattleMenu_ATTACK::menuExecute()
{
    MenuTemplate_battle::BATTLE_FIGHT_CANCEL(&menuItem_);
}

THUMB void BattleMenu_ATTACK::menuDraw()
{
    setPartyMode(2);
    drawAttackTargetMenu();
}

THUMB void BattleMenu_ATTACK::menuUpdate()
{
    setPartyMode(2);
    menuItem_.execInput();
    if (menuItem_.result_ == 3 || menuItem_.result_ == 4) {
        gBattleMenu_ACTIONMENU.open();
        gBattleMenu_ACTIONMENU.pageItem_.active_ = 0;
        BattleMonsterMask::getSingleton()->select(-1);
        close();
        return;
    }
    if (menuItem_.result_ == 2) {
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        decide();
    }
}

THUMB void BattleMenu_ATTACK::decide()
{
    BattleMenuJudge::getSingleton()->setAttack(gBattleMenu_ov018_02178b1c.touchRect_[gBattleMenu_ov018_02178b1c.menuItem_.active_].group);
    BattleMenuJudge::getSingleton()->setNextPlayer();
    BattleMonsterMask::getSingleton()->select(-1);
    redraw_ = 1;
    gBattleMenu_ov018_02178b1c.closeRequest_ = 1;
    close();
}
