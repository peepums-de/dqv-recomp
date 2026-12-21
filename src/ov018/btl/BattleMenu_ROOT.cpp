// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_ROOT.cpp, changed to DQV's
// (always the four commands; the party through DQV's accessors; DQV's messages; running away
// only closes the menus)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuDrawCommon.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "ov003/btl/BattleActorManager2.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status

THUMB void BattleMenu_ROOT::menuSetup()
{
    setPartyMode(2);
    Ov018Singleton_02173f9c::getSingleton()->clear();
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = -1;
    BattleMenuJudge::getSingleton()->turnSetup();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    if (!gBattleMenuSub_HISTORY.isOpen()) {
        gBattleMenuSub_HISTORY.open();
        gBattleMenuSub_HISTORY.commandChara_ = -1;
    }
    gBattleMenuSub_HISTORY.update_ = 1;
    gBattleMenuSub_HISTORY.history_ = 1;
    navigator_.setupBase();
    isCancelWait_ = 0;
    cancelWait_ = 0;
}

THUMB void BattleMenu_ROOT::menuExecute()
{
    if (isCancelWait_ != 0) {
        cancelWait_--;
        menuItem_.active_ = 0;
        if (cancelWait_ <= 0) {
            cancelWait_ = 0;
            isCancelWait_ = 0;
            redraw_ = 1;
        }
        return;
    }
    navigator_.setup(2, 2, 4);
    MenuTemplate_battle::BATTLE_MENUICON2x2(&menuItem_, 4, menuItem_.active_);
    MenuTemplate_battle::BATTLE_RECT_ENEMY(&cancelItem_);
}

THUMB void BattleMenu_ROOT::menuDraw()
{
    if (isCancelWait_ == 0) {
        drawBattleRootMenu();
        menuItem_.drawActive();
    }
}

THUMB void BattleMenu_ROOT::menuUpdate()
{
    setPartyMode(2);
    if (isCancelWait_ == 0) {
        if (g_TownMenuMessage.isOpen()) {
            if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
                g_TownMenuMessage.close();
                return;
            }
        } else {
            cancelItem_.execInput();
            if (cancelItem_.result_ == 3) {
                isCancelWait_ = 1;
                cancelWait_ = CANCEL_WAIT_TIME;
                cancelItem_.result_ = 0;
                cancelItem_.lastresult_ = 0;
                redraw_ = 1;
                return;
            }
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result == 0) {
                return;
            }
            short active = menuItem_.active_;
            if (result != 2) {
                return;
            }
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            switch (active) {
            case 0:
                close();
                BattleMenuJudge::getSingleton()->setNextPlayer();
                break;
            case 1:
                setPartyMode(6);
                if (status::g_Party.getCount() > 1) {
                    close();
                    gBattleMenu_ARRAYMENU.open();
                    break;
                }
                close();
                gBattleMenu_NGMESSAGE.open();
                gBattleMenu_NGMESSAGE.messageID_ = 0xc3d3d;
                gBattleMenu_NGMESSAGE.returnPos_ = 1;
                gBattleMenu_NGMESSAGE.returnMenu_ = BattleMenu_NGMESSAGE::MENU_ROOT;
                break;
            case 2: {
                setPartyMode(6);
                int count = getPartyMemberCount(0);
                for (int i = 0; i < count; i++) {
                    status::HaveStatusInfo* info = getPartyMemberStatusInfo(i);
                    if (info->haveStatus_.isGrowType() && (int)info->haveStatus_.playerIndex_ > 2) {
                        close();
                        gBattleMenu_TACTICSMENU.open();
                        return;
                    }
                }
                close();
                gBattleMenu_NGMESSAGE.open();
                gBattleMenu_NGMESSAGE.messageID_ = 0xc3d3f;
                gBattleMenu_NGMESSAGE.returnPos_ = 2;
                gBattleMenu_NGMESSAGE.returnMenu_ = BattleMenu_NGMESSAGE::MENU_ROOT;
                break;
            }
            case 3:
                close();
                gBattleMenu_ROOT.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
                btl::BattleActorManager2::getSingleton()->setEscape(1);
                break;
            }
        }
    }
}
