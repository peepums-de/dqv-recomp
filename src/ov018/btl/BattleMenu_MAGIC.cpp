// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_MAGIC.cpp, changed to DQV's
// (the member through DQV's accessor; enemy targets in their own function, which opens two
// of DQV's menus; the name goes into the messages)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/BattleMonsterNamePlate.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/text/TextAPI.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status

THUMB void BattleMenu_MAGIC::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    pageItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    BattleMonsterMask::getSingleton()->select(-1);
    count_ = 0;
    for (int i = 0; i < BTL_ACT_MAX; i++) {
        haveAction_[i] = -1;
        haveActionIndex_[i] = -1;
    }
    unkfunc_0216ded8();
    navigator_.setupBase();
    navigator_.setup(2, 3, count_);
    int pos = Ov018Singleton_02173f9c::getSingleton()->getMagicPosition();
    int magic = haveActionIndex_[pos];
    Ov018Singleton_02173f9c::getSingleton()->activeMagic_ = magic;
    int page = pos / 6;
    pos = pos % 6;
    menuItem_.active_ = pos;
    navigator_.setPageNo(page);
}

THUMB void BattleMenu_MAGIC::setActiveMagicPos(int pos)
{
    int active = pos;
    active %= 6;
    menuItem_.active_ = active;
    navigator_.setPageNo(pos / 6);
}

THUMB void BattleMenu_MAGIC::menuExecute()
{
    navigator_.setup(2, 3, count_);
    MenuTemplate_battle::BATTLE_MAGIC_2x3(&menuItem_, navigator_.getCountInPage());
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
    int max = navigator_.getPageMaxCount() - 1;
    MenuTemplate_Common::TOWN_PAGE_1x1(&pageItem_, navigator_.getIndex(pageItem_.active_), max, 0xd8, 0x78);
}

THUMB void BattleMenu_MAGIC::menuDraw()
{
    setPartyMode(2);
    if (!g_TownMenuMessage.isOpen()) {
        drawMagicMenu(haveAction_, count_, navigator_.getPageNo());
        menuItem_.drawActive();
        cancelItem_.drawActive();
    }
}

THUMB void BattleMenu_MAGIC::menuUpdate()
{
    setPartyMode(2);
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    short pos = navigator_.getIndex(menuItem_.active_);
    int action = haveAction_[pos];
    int magic = haveActionIndex_[navigator_.getIndex(menuItem_.active_)];
    status::HaveStatusInfo* info = getPartyMemberStatusInfo((short)chara);
    TextAPI::setMACRO0(1, 0x50000000, info->haveStatus_.playerIndex_);
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            return;
        }
    } else {
        if (MenuUpdate_Assist::isCancel(cancelItem_)) {
            BattleMenuJudge::getSingleton()->backActionMenu(1);
            close();
            return;
        }
        int active = menuItem_.active_;
        if (MenuUpdate_Assist::isPageFlipOne(pageItem_, navigator_, active)) {
            menuItem_.active_ = active;
            redraw_ = 1;
            return;
        }
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result != 0) {
            redraw_ = 1;
            if (result == 2) {
                menuItem_.result_ = 0;
                menuItem_.lastresult_ = 0;
                if (!status::UseAction::isUse(action, info)) {
                    g_TownMenuMessage.openMessageForBATTLE();
                    g_TownMenuMessage.addMessage(0xc3b73);
                    g_TownMenuMessage.setMessageLastCursor(false);
                    Ov018Singleton_02173f9c::getSingleton()->activeMagic_ = magic;
                    return;
                }
                if (action == 0x12 && !status::PartyStatus::isExecMinadein()) {
                    g_TownMenuMessage.openMessageForBATTLE();
                    g_TownMenuMessage.addMessage(0xc3948);
                    g_TownMenuMessage.setMessageLastCursor(false);
                    Ov018Singleton_02173f9c::getSingleton()->activeMagic_ = magic;
                    return;
                }
                Ov018Singleton_02173f9c::getSingleton()->setMagicPosition(pos);
                switch (status::UseAction::getUseType(action)) {
                case status::UseItem::Enemy:
                    selectEnemyTarget(action, magic);
                    break;
                case status::UseItem::Friend:
                    if (status::UseAction::getUseArea(action) == status::UseItem::One) {
                        BattleMenuJudge::getSingleton()->setMagicParty(magic, -1);
                        Ov018Singleton_02173f9c::getSingleton()->targetChara_ = 0;
                        close();
                        if (getPartyMemberCount(2) > 1) {
                            Ov018Singleton_02173f9c::getSingleton()->activeMagic_ = magic;
                            gBattleMenu_MAGIC2PARTY.open();
                            gBattleMenu_MAGIC2PARTY.activeMagicPos_ = navigator_.getIndex(menuItem_.active_);
                        } else {
                            BattleMenuJudge::getSingleton()->setMagicParty(magic, 0);
                            BattleMenuJudge::getSingleton()->setNextPlayer();
                        }
                    } else {
                        setMagicTargetFree(magic);
                    }
                    break;
                default:
                    setMagicTargetFree(magic);
                    break;
                }
            }
        }
        Ov018Singleton_02173f9c::getSingleton()->activeMagic_ = magic;
    }
}

THUMB void BattleMenu_MAGIC::selectEnemyTarget(int action, int magic)
{
    if (status::UseAction::getUseArea(action) == status::UseItem::Group || status::UseAction::getUseArea(action) == status::UseItem::One) {
        if (g_monster.getGroupCount() > 1) {
            BattleMenuJudge::getSingleton()->setMagicEnemy(magic, -1);
            int target = BattleMenuJudge::getSingleton()->getLiveMonsterID();
            Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
            close();
            BattleMonsterNamePlate::getSingleton().init();
            BattleMonsterNamePlate::getSingleton().setMonster();
            Ov018Singleton_02173f9c::getSingleton()->activeMagic_ = magic;
            gBattleMenu_ov018_02178b1c.open();
            gBattleMenu_ov018_02177f08.open();
            gBattleMenu_ov018_02177f08.activeMagicPos_ = navigator_.getIndex(menuItem_.active_);
            gBattleMenu_ov018_02177f08.activeMagicIndex_ = magic;
        } else {
            if (action == 0x12) {
                BattleMenuJudge::getSingleton()->minadeinFlag_ = 1;
            }
            close();
            int group = 0;
            for (int i = 0; i < g_monster.getCount(); i++) {
                if (g_monster.getMonsterStatus(i)->isEnable()) {
                    group = g_monster.getMonsterGroup(i);
                    break;
                }
            }
            BattleMenuJudge::getSingleton()->setMagicEnemy(magic, group);
            BattleMenuJudge::getSingleton()->setNextPlayer();
        }
    } else {
        setMagicTargetFree(magic);
    }
}

THUMB void BattleMenu_MAGIC::unkfunc_0216ded8()
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    int count = info->haveAction_.getCount();
    int num = 0;
    count_ = num;
    for (int i = 0; i < BTL_ACT_MAX; i++) {
        haveAction_[i] = -1;
        haveActionIndex_[i] = -1;
    }
    for (int i = 0; i < count; i++) {
        int action = info->haveAction_.getAction(i);
        if (status::UseAction::func_02021c08(action)) {
            haveAction_[num] = action;
            haveActionIndex_[num] = i;
            num++;
        }
    }
    count_ = num;
}

THUMB void BattleMenu_MAGIC::setMagicTargetFree(int magic)
{
    close();
    BattleMenuJudge::getSingleton()->setMagicParty(magic, -1);
    BattleMenuJudge::getSingleton()->setNextPlayer();
}
