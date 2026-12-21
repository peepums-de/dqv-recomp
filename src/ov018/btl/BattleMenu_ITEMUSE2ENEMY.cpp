// Dragon Quest V: DQIV-DECOMP's src/ov015/btl/BattleMenu_ITEMUSE2ENEMY.cpp rewritten for DQV: the
// enemy list moved to gBattleMenu_ov018_02178b1c (as for spells), this menu only confirms. The
// names of the functions after menuUpdate are ours
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

THUMB void BattleMenu_ITEMUSE2ENEMY::menuSetup()
{
    setPartyMode(2);
    activeChara_ = 0;
    activeItem_ = 0;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    closed_ = 0;
}

THUMB void BattleMenu_ITEMUSE2ENEMY::menuExecute()
{
    setPartyMode(2);
    MenuTemplate_battle::BATTLE_FIGHT_CANCEL(&menuItem_);
}

THUMB void BattleMenu_ITEMUSE2ENEMY::menuDraw()
{
    setPartyMode(2);
    drawItemUseOnEnemyMenu();
}

THUMB void BattleMenu_ITEMUSE2ENEMY::menuUpdate()
{
    setPartyMode(2);
    active_ = menuItem_.active_;
    if (checkCancel() && closed_ == 0) {
        select();
    }
}

THUMB void BattleMenu_ITEMUSE2ENEMY::decide()
{
    unk_15c = 0;
    BattleMenuJudge::getSingleton()->setItemEnemy(activeItem_, gBattleMenu_ov018_02178b1c.touchRect_[gBattleMenu_ov018_02178b1c.menuItem_.active_].group);
    BattleMenuJudge::getSingleton()->setNextPlayer();
    gBattleMenu_ov018_02178b1c.closeRequest_ = 1;
    close();
    closed_ = 1;
}

THUMB void BattleMenu_ITEMUSE2ENEMY::select()
{
    menuItem_.execInput();
    int result = menuItem_.result_;
    if (result != 0) {
        if (result == 2) {
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            redraw_ = 1;
            decide();
        }
    }
}

THUMB int BattleMenu_ITEMUSE2ENEMY::checkCancel()
{
    if (menuItem_.result_ == 3 || menuItem_.result_ == 4) {
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        unk_15c = 0;
        close();
        closed_ = 1;
        gBattleMenu_ITEM.open();
        return 0;
    }
    return 1;
}

THUMB void BattleMenu_ITEMUSE2ENEMY::setItem(int chara, int item)
{
    activeChara_ = chara;
    activeItem_ = item;
}
