// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_ITEMUSEEQUIP.cpp, changed to DQV's
// (the buttons side by side, left and right; the member's items through DQV's accessors; the curse sound is data_020c3d30's; equipping
// asks partyMemberWearsItem instead of DQIV's curse messages; enemy targets open DQV's list and
// confirmation)
#pragma ipa file
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/BattleMonsterNamePlate.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int partyMemberWearsItem(int member, int item);     // DQV: checked before equipping
extern "C" int canPartyMemberEquip(int member, int item);     // DQV: 1 if the member takes the item as it is
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" status::HaveBattleStatus* getPartyMemberBattleStatus(int index);  // DQV: the member's battle status

THUMB void BattleMenu_ITEMUSEEQUIP::menuSetup()
{
    setPartyMode(2);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    useEquipItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    BattleMonsterMask::getSingleton()->select(-1);
    activeItem_ = Ov018Singleton_02173f9c::getSingleton()->activeItem_;
    activeChara_ = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    unk_154 = 0;
}

THUMB void BattleMenu_ITEMUSEEQUIP::menuExecute()
{
    static MENUITEM_DATA menu[] = {
        {1, 2, 0x48, 0xa8, 0x38, 0x10},
        {1, 2, 0x90, 0xa8, 0x38, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    setPartyMode(2);
    MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(&menuItem_, 6, (activeItem_ - 1) % 6 + 1);
    unkfunc_0216d488();
    useEquipItem_.setMenuItem(menu, 2, 1, 2);
    MenuTemplate_battle::BATTLE_CANCEL(&cancelItem_);
}

THUMB void BattleMenu_ITEMUSEEQUIP::menuDraw()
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
        drawItemUseEquipMenu(items, count, Ov018Singleton_02173f9c::getSingleton()->activeItem_ / 6);
        useEquipItem_.drawActive();
    }
}

THUMB void BattleMenu_ITEMUSEEQUIP::menuUpdate()
{
    setPartyMode(2);
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        unk_154 = 1;
    } else if (unk_154 == 1) {
        close();
        gBattleMenu_ITEM.open();
        gBattleMenuSub_HISTORY.update_ = 1;
    }
    if (unkfunc_0216d0c0() == 0) {
        unkfunc_0216d0f0();
    }
    unkfunc_0216d488();
}

THUMB int BattleMenu_ITEMUSEEQUIP::unkfunc_0216d0c0()
{
    if (MenuUpdate_Assist::isCancel(cancelItem_)) {
        redraw_ = 1;
        close();
        gBattleMenu_ITEM.open();
        return 1;
    }
    return 0;
}

THUMB void BattleMenu_ITEMUSEEQUIP::unkfunc_0216d0f0()
{
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return;
    }
    useEquipItem_.execInput();
    switch (useEquipItem_.result_) {
    case menu::MenuItem::MENUITEM_RESULT_CHANGE:
        redraw_ = 1;
        return;
    case menu::MenuItem::MENUITEM_RESULT_OK:
        useEquipItem_.result_ = 0;
        useEquipItem_.lastresult_ = 0;
        redraw_ = 1;
        if (useEquipItem_.active_ == 0) {
            selectUseItem();
            return;
        }
        selectEquip();
        redraw_ = 1;
        if (unk_154 == 0) {
            close();
            gBattleMenu_ITEM.open();
        }
        return;
    case menu::MenuItem::MENUITEM_RESULT_LEFT:
        useEquipItem_.active_ = 1;
        return;
    case menu::MenuItem::MENUITEM_RESULT_RIGHT:
        useEquipItem_.active_ = 0;
        return;
    }
}

THUMB void BattleMenu_ITEMUSEEQUIP::selectUseItem()
{
    int action = status::UseItem::getBattleUseAction(getPartyMemberItem(activeChara_, activeItem_));
    status::UseItem::UseArea area = status::UseAction::getUseArea(action);
    switch (status::UseAction::getUseType(action)) {
    case status::UseItem::Myself:
        BattleMenuJudge::getSingleton()->setItemParty(activeItem_, activeChara_);
        BattleMenuJudge::getSingleton()->setNextPlayer();
        close();
        return;
    case status::UseItem::Friend:
        if (area == status::UseItem::One) {
            Ov018Singleton_02173f9c::getSingleton()->targetChara_ = 0;
            gBattleMenu_ITEMUSE2PARTY.open();
            int item = activeItem_;
            int chara = activeChara_;
            gBattleMenu_ITEMUSE2PARTY.activeChara_ = chara;
            gBattleMenu_ITEMUSE2PARTY.activeItem_ = item;
            close();
            return;
        }
        BattleMenuJudge::getSingleton()->setItemPartyAll(activeItem_);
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
                BattleMenuJudge::getSingleton()->setItemEnemy(activeItem_, group);
                BattleMenuJudge::getSingleton()->setNextPlayer();
            } else {
                BattleMonsterNamePlate::getSingleton().init();
                BattleMonsterNamePlate::getSingleton().setMonster();
                int target = BattleMenuJudge::getSingleton()->getLiveMonsterID();
                Ov018Singleton_02173f9c::getSingleton()->targetChara_ = target;
                gBattleMenu_ITEMUSE2ENEMY.open();
                gBattleMenu_ov018_02178b1c.open();
                gBattleMenu_ITEMUSE2ENEMY.setItem(activeChara_, activeItem_);
            }
            close();
            return;
        }
        BattleMenuJudge::getSingleton()->setItemEnemyAll(activeItem_);
        BattleMenuJudge::getSingleton()->setNextPlayer();
        close();
        return;
    default:
        getPartyMemberStatusInfo(activeChara_);
        getPartyMemberBattleStatus(activeChara_)->setSelectCommand(status::HaveBattleStatus::UseItem, activeItem_);
        BattleMenuJudge::getSingleton()->setNextPlayer();
        close();
        return;
    }
}

THUMB void BattleMenu_ITEMUSEEQUIP::selectEquip()
{
    getPartyMemberStatusInfo(activeChara_);
    if (!partyMemberWearsItem(activeChara_, getPartyMemberItem(activeChara_, activeItem_))) {
        getPartyMemberStatusInfo(activeChara_)->setEquipment(activeItem_);
    }
}

THUMB void BattleMenu_ITEMUSEEQUIP::unkfunc_0216d488()
{
    Ov018Singleton_02173f9c* control = Ov018Singleton_02173f9c::getSingleton();
    equipEnable_ = canPartyMemberEquip(activeChara_, getPartyMemberItem(activeChara_, control->activeItem_));
}
