// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_ITEM.cpp, changed to DQV's
// (the member's items through DQV's accessors; enemy targets open DQV's list and confirmation)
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
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int canPartyMemberEquip(int member, int item);     // DQV: 1 if the member takes the item as it is
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" status::HaveBattleStatus* getPartyMemberBattleStatus(int index);  // DQV: the member's battle status

THUMB void BattleMenu_ITEM::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    pageItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    int i;
    activeChara_ = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    navigator_.setupBase();
    navigator_.setup(2, 3, info->haveItem_.getCount());
    int pos = 0;
    for (i = 0; i < info->haveItem_.getCount(); i++) {
        if (info->haveItem_.isEquipment(i) == 0) {
            pos = i;
            break;
        }
    }
    if (Ov018Singleton_02173f9c::getSingleton()->activeItem_ != -1) {
        pos = Ov018Singleton_02173f9c::getSingleton()->activeItem_;
    } else {
        Ov018Singleton_02173f9c::getSingleton()->activeItem_ = pos;
    }
    int page = pos / 6;
    pos = pos % 6;
    menuItem_.active_ = pos;
    navigator_.setPageNo(page);
    BattleMonsterMask::getSingleton()->select(-1);
}

THUMB void BattleMenu_ITEM::menuExecute()
{
    setPartyMode(2);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    int count = info->haveItem_.getCount();
    navigator_.setup(2, 3, info->haveItem_.getCount());
    int num = (count - 1) % 6 + 1;
    int page;
    int last = navigator_.getPageMaxCount() - 1;
    page = navigator_.getPageNo();
    if (page != last) {
        num = 6;
    }
    MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(&menuItem_, num, menuItem_.active_);
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
    int max = navigator_.getPageMaxCount() - 1;
    MenuTemplate_Common::TOWN_PAGE_1x1(&pageItem_, pageItem_.active_, max, 0xd8, 0x78);
}

THUMB void BattleMenu_ITEM::menuDraw()
{
    setPartyMode(2);
    if (!g_TownMenuMessage.isOpen()) {
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
        int count = info->haveItem_.getCount();
        int items[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        for (int i = 0; i < 12; i++) {
            items[i] = 0;
        }
        for (int i = 0; i < count; i++) {
            items[i] = info->haveItem_.getItem(i);
        }
        drawItemMenu(items, count, navigator_.getPageNo());
        menuItem_.drawActive();
    }
}

THUMB void BattleMenu_ITEM::menuUpdate()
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
        BattleMenuJudge::getSingleton()->backActionMenu(2);
        return;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        redraw_ = 1;
        if (result == 2) {
            if (isSelectEquipEnable()) {
                close();
                gUnkBattleMenu_0216cf44.open();
            } else {
                selectUseItem();
            }
            int item = navigator_.getIndex(menuItem_.active_);
            Ov018Singleton_02173f9c::getSingleton()->activeItem_ = item;
            return;
        }
        int item = navigator_.getIndex(menuItem_.active_);
        Ov018Singleton_02173f9c::getSingleton()->activeItem_ = item;
    }
    int active = menuItem_.active_;
    if (MenuUpdate_Assist::isPageFlipOne(pageItem_, navigator_, active) == 2) {
        menuItem_.active_ = active;
        int item = navigator_.getIndex(menuItem_.active_);
        Ov018Singleton_02173f9c::getSingleton()->activeItem_ = item;
        redraw_ = 1;
    }
}

THUMB void BattleMenu_ITEM::selectUseItem()
{
    int index = navigator_.getIndex(menuItem_.active_);
    int action = status::UseItem::getBattleUseAction(getPartyMemberItem(activeChara_, index));
    status::UseItem::UseArea area = status::UseAction::getUseArea(action);
    switch (status::UseAction::getUseType(action)) {
    case status::UseItem::Myself:
        BattleMenuJudge::getSingleton()->setItemParty(index, activeChara_);
        BattleMenuJudge::getSingleton()->setNextPlayer();
        close();
        return;
    case status::UseItem::Friend:
        if (area == status::UseItem::One) {
            Ov018Singleton_02173f9c::getSingleton()->targetChara_ = 0;
            gBattleMenu_ITEMUSE2PARTY.open();
            gBattleMenu_ITEMUSE2PARTY.activeChara_ = activeChara_;
            gBattleMenu_ITEMUSE2PARTY.activeItem_ = index;
            BattleMenuJudge::getSingleton()->setItemParty(index, -1);
            close();
            return;
        }
        BattleMenuJudge::getSingleton()->setItemPartyAll(index);
        BattleMenuJudge::getSingleton()->setNextPlayer();
        close();
        return;
    case status::UseItem::Enemy:
        if (area != status::UseItem::All) {
            if (g_monster.getGroupCount() == 1) {
                int group = 0;
                for (int i = 0; i < g_monster.getCount(); i++) {
                    if (g_monster.getMonsterStatus(i)->isBattleEnable()) {
                        group = g_monster.getMonsterGroup(i);
                        break;
                    }
                }
                BattleMenuJudge::getSingleton()->setItemEnemy(index, group);
                BattleMenuJudge::getSingleton()->setNextPlayer();
            } else {
                BattleMonsterNamePlate::getSingleton().init();
                BattleMonsterNamePlate::getSingleton().setMonster();
                int target = BattleMenuJudge::getSingleton()->getLiveMonsterID();
                Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
                gBattleMenu_ITEMUSE2ENEMY.open();
                gBattleMenu_ov018_02178b1c.open();
                gBattleMenu_ITEMUSE2ENEMY.setItem(activeChara_, index);
            }
            close();
            return;
        }
        BattleMenuJudge::getSingleton()->setItemEnemyAll(index);
        BattleMenuJudge::getSingleton()->setNextPlayer();
        close();
        return;
    default:
        getPartyMemberStatusInfo(activeChara_);
        getPartyMemberBattleStatus(activeChara_);
        BattleMenuJudge::getSingleton()->setItemPartyAll(index);
        BattleMenuJudge::getSingleton()->setNextPlayer();
        close();
        return;
    }
}

THUMB int BattleMenu_ITEM::isSelectEquipEnable()
{
    Ov018Singleton_02173f9c* control = Ov018Singleton_02173f9c::getSingleton();
    return canPartyMemberEquip(activeChara_, getPartyMemberItem(activeChara_, control->activeItem_));
}
