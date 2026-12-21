// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_TACTICSMENU.cpp, changed to DQV's
// (the members come from the party; party members that grow, not the hero, take tactics)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/HaveStatusInfo.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status


THUMB void BattleMenu_TACTICSMENU::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    tacticsItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    prevPhase_ = 0;
    phase_ = 0;
    tacticsPos_ = getPartyMemberStatusInfo(0)->haveStatus_.battleCommand_;
    memberPos_ = 0;
    memberNum_ = 1;
    for (int i = 0; i < 10; i++) {
        memberList_[i] = -1;
    }
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(i);
        if (info->haveStatus_.isGrowType() && (int)info->haveStatus_.playerIndex_ > 1) {
            memberList_[memberNum_] = i;
            memberNum_++;
        }
    }
    memberList_[0] = -1;
    memberList_[memberNum_] = -1;
    tacticsNavigator_.setupBase();
}

THUMB void BattleMenu_TACTICSMENU::menuExecute()
{
    setPartyMode(2);
    tacticsNavigator_.setup(3, 2, 6);
    memberNavigator_.setup(5, 1, memberNum_);
    if (phase_ == 0) {
        MenuTemplate_battle::BATTLE_TACTICSCHANGE_5x1(&menuItem_, memberPos_, memberNum_);
    } else {
        MenuTemplate_battle::BATTLE_TACTICS_2x3(&tacticsItem_, tacticsPos_);
    }
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
}

THUMB void BattleMenu_TACTICSMENU::menuDraw()
{
    setPartyMode(2);
    if (phase_ == 0) {
        drawTacticsMemberMenu();
    } else {
        drawTacticsSelectMenu();
    }
    menuItem_.drawActive();
    tacticsItem_.drawActive();
}

THUMB void BattleMenu_TACTICSMENU::menuUpdate()
{
    setPartyMode(2);
    if (!unkfunc_0216fc4c() && !unkfunc_0216fb88()) {
        unkfunc_0216fbdc();
    }
    memberPos_ = memberNavigator_.getIndex(menuItem_.active_);
    tacticsPos_ = tacticsNavigator_.getIndex(tacticsItem_.active_);
    if (prevPhase_ != phase_) {
        if (phase_ == 0) {
            menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
            tacticsItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        } else {
            menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
            tacticsItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        }
        menuItem_.active_ = memberPos_;
        tacticsItem_.active_ = tacticsPos_;
        prevPhase_ = phase_;
    }
}

THUMB int BattleMenu_TACTICSMENU::unkfunc_0216fb88()
{
    int result = MenuUpdate_Assist::menuSelect(menuItem_, memberNavigator_);
    if (result != 0) {
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        redraw_ = 1;
        memberPos_ = memberNavigator_.getIndex(menuItem_.active_);
        unkfunc_0216fc98();
        if (result == 1) {
            phase_ = 0;
        } else if (result == 2) {
            phase_ = 1;
            tacticsItem_.active_ = tacticsPos_;
        }
        return 1;
    }
    return 0;
}

THUMB void BattleMenu_TACTICSMENU::unkfunc_0216fbdc()
{
    int result = MenuUpdate_Assist::menuSelect(tacticsItem_, tacticsNavigator_);
    if (result != 0) {
        if (result == 1) {
            phase_ = 1;
            redraw_ = 1;
            return;
        }
        if (result == 2) {
            if (phase_ == 0) {
                phase_ = 1;
            } else if (phase_ == 1) {
                unkfunc_0216fcec();
                phase_ = 0;
            }
            close();
            gBattleMenu_ROOT.open();
            gBattleMenu_ROOT.menuItem_.active_ = 0;
            tacticsItem_.result_ = 0;
            tacticsItem_.lastresult_ = 0;
            redraw_ = 1;
        }
    }
}

THUMB int BattleMenu_TACTICSMENU::unkfunc_0216fc4c()
{
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        cancelItem_.result_ = 0;
        cancelItem_.lastresult_ = 0;
        if (phase_ == 0) {
            close();
            gBattleMenu_ROOT.open();
            gBattleMenu_ROOT.menuItem_.active_ = 2;
        } else if (phase_ == 1) {
            phase_ = 0;
        }
        redraw_ = 1;
        return 1;
    }
    return 0;
}

THUMB void BattleMenu_TACTICSMENU::unkfunc_0216fc98()
{
    int chara = memberList_[memberPos_];
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = chara;
    tacticsPos_ = 0;
    if (memberPos_ > 0) {
        tacticsPos_ = getPartyMemberStatusInfo(chara)->haveStatus_.battleCommand_;
    } else if (memberList_[1] != -1) {
        tacticsPos_ = getPartyMemberStatusInfo(memberList_[1])->haveStatus_.battleCommand_;
    } else {
        tacticsPos_ = 0;
    }
}

THUMB void BattleMenu_TACTICSMENU::unkfunc_0216fcec()
{
    CommandType command[6] = {
        COMMAND_GANGANIKOUZE,
        COMMAND_BACCHIRIGANBARE,
        COMMAND_ORENIMAKASERO,
        COMMAND_JYUMONTUKAUNA,
        COMMAND_INOCHIDAIZINI,
        COMMAND_MEIREISASERO
    };
    if (memberPos_ != 0) {
        CommandType tactics = command[tacticsPos_];
        getPartyMemberStatusInfo(memberList_[memberPos_])->haveStatus_.battleCommand_ = tactics;
        return;
    }
    for (int i = 0; i < getPartyMemberCount(0); i++) {
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(i);
        if (info->haveStatus_.isGrowType() && info->haveStatus_.playerIndex_ != 1) {
            info->haveStatus_.battleCommand_ = command[tacticsPos_];
        }
    }
}
