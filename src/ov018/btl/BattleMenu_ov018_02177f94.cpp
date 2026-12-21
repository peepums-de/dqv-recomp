// Dragon Quest V: overlay 18's own battle menu (DQV's; the names are ours), opened by
// the monster-join menu (gBattleMenu_ov018_02177dbc): a row of five icons, the first plus one for each member of
// type 5, paged; the pick goes to the player control
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/MemberStore.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

THUMB void BattleMenu_ov018_02177f94::menuSetup()
{
    setPartyMode(4);
    count_ = 1;
    int count = status::g_Party.getCarriageOutCount() + status::g_Party.getCarriageCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ == 5) {
            count_++;
        }
    }
    selected_ = 0;
    cancelled_ = 0;
    decided_ = 0;
    for (int i = 0; i < 8; i++) {
        list_[i] = -1;
    }
    monster_ = g_monster.unkfunc_dqv_0212a734();
    monsterKind_ = MonsterLevelData::get(monster_)->unk1e;
    unk_24 = peekMemberStoreRecord(monsterKind_);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, count_);
    unk_58 = 0;
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = 0;
}

THUMB void BattleMenu_ov018_02177f94::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void BattleMenu_ov018_02177f94::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        int page = navigator_.getPageNo();
        int max = navigator_.getPageMaxCount() - 1;
        drawBattleStatusScreen(page, max, unk_24);
        menuItem_.drawActive();
    }
}

THUMB void BattleMenu_ov018_02177f94::menuUpdate()
{
    select();
}

THUMB void BattleMenu_ov018_02177f94::select()
{
    navigator_.setup(5, 1, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int active = menuItem_.active_;
        selected_ = active + navigator_.getPageNo() * 5;
        if (result == 3) {
            cancelled_ = 1;
        }
        if (result == 2) {
            decided_ = 1;
        }
        int chara = selected_;
        Ov018Singleton_02173f9c::getSingleton()->activeChara_ = chara;
        redraw_ = 1;
    }
}
