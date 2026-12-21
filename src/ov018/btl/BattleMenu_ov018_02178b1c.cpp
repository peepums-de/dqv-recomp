// Dragon Quest V: overlay 18's enemy list (DQV's; from DQIV-DECOMP's BattleMenu_MAGIC2ENEMY,
// whose cursor loops became nextTarget and prevTarget, names ours). It stays open under the
// attack, spell and item confirmations, which set closeRequest_ when they close
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/BattleMonsterNamePlate.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include "main/menu/MenuUpdateAssist.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

THUMB void BattleMenu_ov018_02178b1c::menuSetup()
{
    setPartyMode(2);
    enemyNumMax_ = 0;
    group_ = 0;
    oldActive_ = 0;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_NONE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    menuItem_.active_ = 0;
    menuItem_.enableSE_ = 0;
    cancelItem_.enableSE_ = 0;
    enemyNumMax_ = BattleMenuJudge::getSingleton()->getMonsterTouchRect(touchRect_);
    for (int i = 0; i < enemyNumMax_; i++) {
        if (touchRect_[i].group == Ov018Singleton_02173f9c::getSingleton()->getTargetGroup()) {
            menuItem_.active_ = i;
            break;
        }
    }
    int group = touchRect_[menuItem_.active_].group;
    Ov018Singleton_02173f9c::getSingleton()->targetChara_ = group;
    Ov018Singleton_02173f9c::getSingleton()->setTargetGroup(touchRect_[menuItem_.active_].group);
    monsterMask_ = 1;
    closeRequest_ = 0;
}

THUMB void BattleMenu_ov018_02178b1c::menuExecute()
{
    if (closeRequest_ == 0) {
        BattleMonsterMask::getSingleton()->execute();
        enemyNumMax_ = BattleMenuJudge::getSingleton()->getMonsterTouchRect(touchRect_);
        MenuTemplate_battle::BATTLE_ICON_ENEMY(&menuItem_, menuItem_.active_, touchRect_, enemyNumMax_);
        MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
        if (monsterMask_ == 1) {
            BattleMonsterMask::getSingleton()->select(touchRect_[menuItem_.active_].group);
        } else {
            BattleMonsterMask::getSingleton()->select(-1);
        }
    }
}

THUMB void BattleMenu_ov018_02178b1c::menuDraw()
{
    if (closeRequest_ == 0) {
        setPartyMode(2);
        drawEnemyListMenu(touchRect_[menuItem_.active_].group);
    }
}

THUMB void BattleMenu_ov018_02178b1c::menuUpdate()
{
    if (closeRequest_ != 0) {
        close();
        return;
    }
    setPartyMode(2);
    group_ = touchRect_[menuItem_.active_].group;
    oldActive_ = menuItem_.active_;
    if (checkCancel()) {
        select();
    }
}

THUMB void BattleMenu_ov018_02178b1c::nextTarget(int i)
{
    while (i != oldActive_) {
        if (i == enemyNumMax_) {
            i = 0;
        } else {
            if (group_ != touchRect_[i].group) {
                menuItem_.active_ = i;
                return;
            }
            i++;
        }
    }
}

THUMB void BattleMenu_ov018_02178b1c::prevTarget(int i)
{
    while (i != oldActive_) {
        if (i == -1) {
            i = enemyNumMax_ - 1;
        } else {
            if (group_ != touchRect_[i].group) {
                menuItem_.active_ = i;
                return;
            }
            i--;
        }
    }
}

THUMB void BattleMenu_ov018_02178b1c::select()
{
    menuItem_.execInput();
    switch (menuItem_.result_) {
    case 1:
        redraw_ = 1;
        if (group_ != touchRect_[menuItem_.active_].group) {
            break;
        }
        if (oldActive_ < menuItem_.active_) {
            nextTarget(menuItem_.active_);
        } else {
            prevTarget(menuItem_.active_);
        }
        break;
    case 2:
        redraw_ = 1;
        break;
    case 5:
    case 7:
        redraw_ = 1;
        prevTarget(enemyNumMax_ - 1);
        break;
    case 6:
    case 8:
        redraw_ = 1;
        nextTarget(0);
        break;
    }
    menuItem_.result_ = 0;
    menuItem_.lastresult_ = 0;
    BattleMonsterNamePlate::getSingleton().maxPriority(touchRect_[menuItem_.active_].group);
    int target = touchRect_[menuItem_.active_].group;
    Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
    Ov018Singleton_02173f9c::getSingleton()->setTargetGroup(touchRect_[menuItem_.active_].group);
}

THUMB int BattleMenu_ov018_02178b1c::checkCancel()
{
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        monsterMask_ = 0;
        close();
        return 0;
    }
    return 1;
}
