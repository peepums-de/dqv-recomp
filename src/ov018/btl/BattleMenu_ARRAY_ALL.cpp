// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_ARRAY_ALL.cpp, reworked in DQV:
// members of type 3 keep their place in front; the carriage counts only while the leader is
// not under status 0x23; an order where nobody in front can act is refused. The member
// functions after menuUpdate are DQV's (names ours)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int func_0201cb74();                 // DQV: the carriage is there
extern "C" void reorderParty(int a, int b, int c, int d);  // DQV: the party's order
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status

THUMB void BattleMenu_ARRAY_ALL::menuSetup()
{
    setPartyMode(6);
    gBattleMenuSub_HISTORY.close();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    selectNum_ = 0;
    fixedNum_ = 0;
    newOrder_[0] = -1;
    newOrder_[1] = -1;
    newOrder_[2] = -1;
    newOrder_[3] = -1;
    navigator_.setupBase();
    int out = getPartyMemberCount(2);
    for (int i = 0; i < out; i++) {
        if (getPartyMemberStatusInfo(i)->haveStatus_.type_ == 3) {
            newOrder_[i] = i;
            selectNum_++;
            fixedNum_++;
        }
    }
}

THUMB void BattleMenu_ARRAY_ALL::menuExecute()
{
    setPartyMode(6);
    int num = selectNum_;
    int count = getMemberCount() - num;
    if (num - fixedNum_ > 0 && isCarriageUsable()) {
        count++;
    }
    navigator_.setup(5, 2, count);
    MenuTemplate_battle::BATTLE_ARRAYALL_5x2(&menuItem_, menuItem_.active_, count);
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
}

THUMB void BattleMenu_ARRAY_ALL::menuDraw()
{
    if (g_TownMenuMessage.isOpen()) {
        drawSpells();
        return;
    }
    drawList();
    drawSpells();
}

THUMB void BattleMenu_ARRAY_ALL::drawList()
{
    int list[8] = {-1};
    for (int i = 0; i < 8; i++) {
        list[i] = -1;
    }
    setPartyMode(6);
    getPartyMemberCount(2);
    int count = getMemberCount();
    int num = 0;
    for (int i = 0; i < count; i++) {
        int free = 1;
        for (int j = 0; j < 4; j++) {
            if (i == newOrder_[j]) {
                free = 0;
            }
        }
        if (free) {
            if (num == menuItem_.active_) {
                Ov018Singleton_02173f9c::getSingleton()->targetChara_ = i;
            }
            list[num] = i;
            num++;
        }
    }
    if (selectNum_ - fixedNum_ > 0 && isCarriageUsable()) {
        if (num == menuItem_.active_) {
            Ov018Singleton_02173f9c::getSingleton()->targetChara_ = count;
        }
        list[num] = -1;
        num++;
    }
    drawFormationAllMenu(list, num, newOrder_, selectNum_);
    menuItem_.drawActive();
    cancelItem_.drawActive();
}

THUMB void BattleMenu_ARRAY_ALL::drawSpells()
{
    setPartyMode(6);
    getPartyMemberCount(2);
    int count = getMemberCount();
    int actionCount;
    int chara = Ov018Singleton_02173f9c::getSingleton()->targetChara_;
    if (chara != count) {
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
        actionCount = info->haveAction_.getCount();
        int actionNum = 0;
        int actions[20] = {0};
        for (int i = 0; i < 20; i++) {
            actions[i] = 0;
        }
        for (int i = 0; i < actionCount; i++) {
            if (status::UseAction::func_02021c08(info->haveAction_.getAction(i))) {
                actions[actionNum] = info->haveAction_.getAction(i);
                actionNum++;
            }
        }
        drawCharaBattleSpellList(actions, actionNum, chara);
    }
}

THUMB void BattleMenu_ARRAY_ALL::menuUpdate()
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
        if (selectNum_ - fixedNum_ == 0) {
            close();
            gBattleMenu_ARRAYMENU.open();
            gBattleMenu_ARRAYMENU.cursorPos_ = 1;
        } else {
            removeLast();
        }
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        redraw_ = 1;
        return;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        redraw_ = 1;
        if (result == 2) {
            int used = 0;
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            int list[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
            for (int i = 0; i < 10; i++) {
                list[i] = 0;
            }
            int num = 0;
            int active = menuItem_.active_;
            int count = getMemberCount();
            for (int i = 0; i < count; i++) {
                for (int j = 0; j < 4; j++) {
                    if (i == newOrder_[j]) {
                        used = 1;
                    }
                }
                if (!used) {
                    list[num] = i;
                    num++;
                }
                used = 0;
            }
            if (num - 1 == active) {
                menuItem_.active_ = active - 1;
            }
            if (active == count - selectNum_ && selectNum_ - fixedNum_ != 0) {
                decide();
                return;
            }
            addOrder(list[active]);
            int max = getMemberCount();
            if (max > 4) {
                max = 4;
            }
            if (selectNum_ == max) {
                decide();
            }
        }
    }
}

THUMB void ChangeParty(BattleMenu_ARRAY_ALL* self)
{
    reorderParty(self->newOrder_[0], self->newOrder_[1], self->newOrder_[2], self->newOrder_[3]);
    Ov018Singleton_02173f9c::getSingleton()->clearTargetMonsterGroup();
}

THUMB bool BattleMenu_ARRAY_ALL::isCarriageUsable()
{
    if (!func_0201cb74()) {
        return false;
    }
    if (!status::g_Party.getPlayerStatus(0)->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x23)) {
        return true;
    }
    return false;
}

THUMB int BattleMenu_ARRAY_ALL::getMemberCount()
{
    if (isCarriageUsable()) {
        return getPartyMemberCount(0);
    }
    return getPartyMemberCount(2);
}

THUMB void BattleMenu_ARRAY_ALL::addOrder(int member)
{
    for (int i = 0; i < 4; i++) {
        if (newOrder_[i] == -1) {
            newOrder_[i] = member;
            selectNum_++;
            return;
        }
    }
}

THUMB void BattleMenu_ARRAY_ALL::removeLast()
{
    for (int i = 0; i < 4; i++) {
        int k = 3 - i;
        if (newOrder_[k] != -1 && getPartyMemberStatusInfo(newOrder_[k])->haveStatus_.type_ != 3) {
            newOrder_[k] = -1;
            selectNum_--;
            return;
        }
    }
}

THUMB void BattleMenu_ARRAY_ALL::decide()
{
    if (canAct()) {
        ChangeParty(this);
        close();
        gBattleMenu_ROOT.open();
        gBattleMenu_ROOT.menuItem_.active_ = 0;
        return;
    }
    g_TownMenuMessage.openMessageForBATTLE();
    g_TownMenuMessage.addMessage(0xc3d50);
    g_TownMenuMessage.setMessageLastCursor(false);
    removeLast();
}

THUMB int BattleMenu_ARRAY_ALL::canAct()
{
    int ok = 0;
    for (int i = 0; i < 4; i++) {
        int member = newOrder_[i];
        if (member != -1 && !getPartyMemberStatusInfo(member)->isDeath() && getPartyMemberStatusInfo(member)->isGrowType()
            && !getPartyMemberStatusInfo(member)->statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
            ok = 1;
        }
    }
    return ok;
}
