// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_ACTIONMENU.cpp, changed to DQV's
// (no attack by touching the enemies; the menu drawn lower for members whose record says so;
// a weapon that hits a group or all skips the enemy list; magic starts on the first battle
// spell; DQV's messages)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuDrawCommon.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/UseAction.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" status::HaveBattleStatus* getPartyMemberBattleStatus(int index);  // DQV: the member's battle status

THUMB void BattleMenu_ACTIONMENU::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    pageItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    BattleMonsterMask::getSingleton()->select(-1);
    activeCharacter_ = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    gBattleMenuSub_HISTORY.commandChara_ = activeCharacter_;
    getPartyMemberBattleStatus(activeCharacter_)->setSelectCommand(status::HaveBattleStatus::NoSelect, 0);
    unk_14c = -1;
    navigator_.setupBase();
}

THUMB void BattleMenu_ACTIONMENU::menuExecute()
{
    navigator_.setup(2, 2, 4);
    MenuTemplate_battle::BATTLE_RECT_ENEMY(&menuItem_);
    MenuTemplate_battle::BATTLE_MENUICON2x2(&pageItem_, 4, pageItem_.active_);
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
}

THUMB void BattleMenu_ACTIONMENU::menuDraw()
{
    setPartyMode(2);
    int flag = 0xf0;
    int chara = activeCharacter_;
    if (Ov018Singleton_02173f9c::getSingleton()->records_[chara].flag != 0) {
        flag += 0xe0;
    }
    drawBattleActionMenu(flag);
    pageItem_.drawActive();
}

THUMB void BattleMenu_ACTIONMENU::menuUpdate()
{
    setPartyMode(2);
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return;
    }
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        close();
        BattleMenuJudge::getSingleton()->setPrevPlayer();
        return;
    }
    int result = MenuUpdate_Assist::menuSelect(pageItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 1) {
        if (unk_14c == -1) {
            gBattleMenuSub_HISTORY.select_ = BattleMenuJudge::getSingleton()->getPlayerIndex();
        }
        unk_14c = pageItem_.active_;
    }
    if (result == 2) {
        if (unk_14c == -1) {
            gBattleMenuSub_HISTORY.select_ = BattleMenuJudge::getSingleton()->getPlayerIndex();
        }
        pageItem_.result_ = 0;
        pageItem_.lastresult_ = 0;
        switch (pageItem_.active_) {
        case 0:
            selectAttack();
            return;
        case 1:
            selectMagic();
            return;
        case 2:
            selectItem();
            return;
        case 3:
            selectDefence();
            return;
        }
    }
}

THUMB int BattleMenu_ACTIONMENU::getUseActionNum(int* first)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    int count = info->haveAction_.getCount();
    int num = 0;
    for (int i = 0; i < count; i++) {
        if (status::UseAction::func_02021c08(info->haveAction_.getAction(i))) {
            num++;
        }
        if (num == 1) {
            *first = i;
        }
    }
    return num;
}

THUMB void BattleMenu_ACTIONMENU::selectAttack()
{
    int groupCount = g_monster.getGroupCount();
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    int weapon = getPartyMemberStatusInfo(chara)->haveEquipment_.getEquipItem(0, 0);
    if (groupCount > 1 && !isAllTargetWeapon(weapon)) {
        close();
        status::HaveBattleStatus* battleStatus = getPartyMemberBattleStatus(chara);
        battleStatus->setSelectCommand(status::HaveBattleStatus::Attack, 0);
        battleStatus->selectedGroup_ = -1;
        int target = Ov018Singleton_02173f9c::getSingleton()->getTargetGroup();
        Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
        gBattleMenu_ov018_02178b1c.open();
        gBattleMenu_ATTACK.open();
        return;
    }
    close();
    BattleMenuJudge::getSingleton()->setAttack(g_monster.getMonsterGroup(0));
    BattleMenuJudge::getSingleton()->setNextPlayer();
}

THUMB void BattleMenu_ACTIONMENU::selectMagic()
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    int first = 0;
    if (getUseActionNum(&first)) {
        close();
        int magic = first;
        Ov018Singleton_02173f9c::getSingleton()->activeMagic_ = magic;
        getPartyMemberBattleStatus(chara)->setSelectCommand(status::HaveBattleStatus::UseAction, -1);
        gBattleMenu_MAGIC.open();
        return;
    }
    if (getPartyMemberStatusInfo(chara)->haveStatus_.type_ == 5) {
        close();
        gBattleMenu_NGMESSAGE.open();
        gBattleMenu_NGMESSAGE.messageID_ = 0xc3d61;
        gBattleMenu_NGMESSAGE.returnPos_ = 1;
        gBattleMenu_NGMESSAGE.returnMenu_ = BattleMenu_NGMESSAGE::MENU_ACTIONMENU;
        return;
    }
    close();
    gBattleMenu_NGMESSAGE.open();
    gBattleMenu_NGMESSAGE.messageID_ = 0xc3b75;
    gBattleMenu_NGMESSAGE.returnPos_ = 1;
    gBattleMenu_NGMESSAGE.returnMenu_ = BattleMenu_NGMESSAGE::MENU_ACTIONMENU;
}

THUMB void BattleMenu_ACTIONMENU::selectItem()
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    if (getPartyMemberStatusInfo(chara)->haveItem_.getCount() > 0) {
        close();
        Ov018Singleton_02173f9c::getSingleton()->activeItem_ = -1;
        getPartyMemberBattleStatus(chara)->setSelectCommand(status::HaveBattleStatus::UseItem, -1);
        gBattleMenu_ITEM.open();
        return;
    }
    close();
    gBattleMenu_NGMESSAGE.open();
    gBattleMenu_NGMESSAGE.messageID_ = 0xc3b7b;
    gBattleMenu_NGMESSAGE.returnPos_ = 2;
    gBattleMenu_NGMESSAGE.returnMenu_ = BattleMenu_NGMESSAGE::MENU_ACTIONMENU;
}

THUMB void BattleMenu_ACTIONMENU::selectDefence()
{
    close();
    getPartyMemberBattleStatus(Ov018Singleton_02173f9c::getSingleton()->activeChara_)->setSelectCommand(status::HaveBattleStatus::Defence, 0);
    BattleMenuJudge::getSingleton()->setNextPlayer();
}

// DQV: weapons that strike a group or all the enemies (the name is ours)
THUMB bool BattleMenu_ACTIONMENU::isAllTargetWeapon(int item)
{
    switch (item) {
    case 0x17:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x3d:
        return true;
    }
    return false;
}
