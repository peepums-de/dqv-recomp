// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_ARRAY_CHANGE.cpp, changed to DQV's
// (the party through DQV's accessors; nothing is drawn under a message; a new order where
// nobody in front can act is refused with a message)
#pragma ipa file
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/UseAction.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" void reorderParty(int a, int b, int c, int d);  // DQV: the party's order
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status

THUMB void BattleMenu_ARRAY_CHANGE::menuSetup()
{
    setPartyMode(6);
    gBattleMenuSub_HISTORY.close();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    targetItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    pageItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    prevPhase_ = 0;
    phase_ = 0;
    targetPos_ = 0;
    memberNavigator_.setupBase();
    targetNavigator_.setupBase();
}

THUMB void BattleMenu_ARRAY_CHANGE::menuExecute()
{
    setPartyMode(6);
    if (phase_ == 0) {
        int out = getPartyMemberCount(2);
        memberNavigator_.setup(4, 1, out);
        MenuTemplate_battle::BATTLE_ARRAYCHANGE_5x2(&menuItem_, Ov018Singleton_02173f9c::getSingleton()->activeChara_, out);
    } else {
        int count = getPartyMemberCount(0) - getPartyMemberCount(2);
        targetNavigator_.setup(4, 1, count);
        int num = count - targetNavigator_.getMaxCountInPage() * targetNavigator_.getPageNo();
        int page;
        int last = targetNavigator_.getPageMaxCount() - 1;
        page = targetNavigator_.getPageNo();
        if (page != last) {
            num = targetNavigator_.getMaxCountInPage();
        }
        MenuTemplate_battle::BATTLE_ARRAYCHANGE_TO_5x2(&targetItem_, targetPos_, num);
        int max = targetNavigator_.getPageMaxCount() - 1;
        MenuTemplate_Common::TOWN_PAGE_1x1(&pageItem_, pageItem_.active_, max, 0xc4, 0x88);
    }
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
}

THUMB void BattleMenu_ARRAY_CHANGE::menuDraw()
{
    setPartyMode(6);
    if (g_TownMenuMessage.isOpen()) {
        return;
    }
    if (phase_ == 0) {
        drawFormationChangeMemberMenu();
    } else {
        int list[8] = {-1};
        for (int i = 0; i < 8; i++) {
            list[i] = -1;
        }
        int out = getPartyMemberCount(2);
        int num = 0;
        for (int i = out; i < getPartyMemberCount(0); i++) {
            list[num] = i;
            num++;
        }
        int target = out + targetNavigator_.getIndex(targetPos_);
        Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
        drawFormationChangeTargetMenu(list, num, targetNavigator_.getPageNo());
    }
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    if (phase_ != 0) {
        chara = Ov018Singleton_02173f9c::getSingleton()->targetChara_;
    }
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    int count = info->haveAction_.getCount();
    int num = 0;
    int actions[20] = {0};
    for (int i = 0; i < 20; i++) {
        actions[i] = 0;
    }
    for (int i = 0; i < count; i++) {
        if (status::UseAction::func_02021c08(info->haveAction_.getAction(i))) {
            actions[num] = info->haveAction_.getAction(i);
            num++;
        }
    }
    drawCharaBattleSpellList(actions, num, chara);
    menuItem_.drawActive();
    targetItem_.drawActive();
}

THUMB void BattleMenu_ARRAY_CHANGE::menuUpdate()
{
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return;
    }
    if (!unkfunc_0216f4cc()) {
        if (phase_ == 0) {
            unkfunc_0216f37c();
        } else {
            unkfunc_0216f3c4();
        }
    }
    if (prevPhase_ != phase_) {
        if (phase_ == 0) {
            menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
            targetItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
            menuItem_.active_ = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
            targetItem_.active_ = 0;
        } else {
            menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
            targetItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
            menuItem_.active_ = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
            targetItem_.active_ = targetPos_;
        }
        prevPhase_ = phase_;
    }
}

THUMB int BattleMenu_ARRAY_CHANGE::unkfunc_0216f37c()
{
    int result = MenuUpdate_Assist::menuSelect(menuItem_, memberNavigator_);
    if (result != 0) {
        redraw_ = 1;
        if (result == 1) {
            phase_ = 0;
        }
        if (result == 2) {
            phase_ = 1;
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
        }
        int chara = menuItem_.active_;
        Ov018Singleton_02173f9c::getSingleton()->activeChara_ = chara;
        return 1;
    }
    int chara = menuItem_.active_;
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = chara;
    return 0;
}

THUMB int BattleMenu_ARRAY_CHANGE::unkfunc_0216f3c4()
{
    int result = MenuUpdate_Assist::menuSelect(targetItem_, targetNavigator_);
    if (result != 0) {
        redraw_ = 1;
        targetPos_ = targetItem_.active_;
        if (result == 1) {
            phase_ = 1;
        }
        if (result == 2) {
            int out = getPartyMemberCount(2);
            int nobodyActs = 1;
            int order[4] = {-1};
            for (int i = 0; i < 4; i++) {
                order[i] = -1;
            }
            for (int i = 0; i < out; i++) {
                order[i] = i;
                if (i == Ov018Singleton_02173f9c::getSingleton()->activeChara_) {
                    int target = Ov018Singleton_02173f9c::getSingleton()->targetChara_;
                    order[i] = target;
                    if (!getPartyMemberStatusInfo(target)->isDeath() && !getPartyMemberStatusInfo(target)->statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                        nobodyActs = 0;
                    }
                } else {
                    if (!getPartyMemberStatusInfo(i)->isDeath() && !getPartyMemberStatusInfo(i)->statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                        nobodyActs = 0;
                    }
                }
            }
            if (nobodyActs) {
                g_TownMenuMessage.openMessageForBATTLE();
                g_TownMenuMessage.addMessage(0xc3d50);
                g_TownMenuMessage.setMessageLastCursor(false);
                targetItem_.result_ = 0;
                targetItem_.lastresult_ = 0;
                redraw_ = 1;
                return 1;
            }
            reorderParty(order[0], order[1], order[2], order[3]);
            targetItem_.result_ = 0;
            targetItem_.lastresult_ = 0;
            redraw_ = 1;
            Ov018Singleton_02173f9c::getSingleton()->clearTargetMonsterGroup();
            close();
            gBattleMenu_ROOT.open();
            gBattleMenu_ROOT.menuItem_.active_ = 0;
        }
        return 1;
    }
    targetPos_ = targetItem_.active_;
    int active = targetItem_.active_;
    if (MenuUpdate_Assist::isPageFlipOne(pageItem_, targetNavigator_, active)) {
        targetItem_.active_ = active;
        targetPos_ = active;
        redraw_ = 1;
        return 1;
    }
    return 0;
}

THUMB int BattleMenu_ARRAY_CHANGE::unkfunc_0216f4cc()
{
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        if (phase_ == 0) {
            close();
            gBattleMenu_ARRAYMENU.open();
            gBattleMenu_ARRAYMENU.cursorPos_ = 0;
        } else if (phase_ == 1) {
            phase_ = 0;
        }
        redraw_ = 1;
        return 1;
    }
    return 0;
}
