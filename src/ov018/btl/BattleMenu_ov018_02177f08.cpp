// Dragon Quest V: overlay 18's confirmation of a spell's enemy target (DQV's own; the names are
// ours). Shown with gBattleMenu_ov018_02178b1c, the target list
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" status::HaveBattleStatus* getPartyMemberBattleStatus(int index);  // DQV: the member's battle status

THUMB void BattleMenu_ov018_02177f08::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    activeMagicIndex_ = 0;
}

THUMB void BattleMenu_ov018_02177f08::menuExecute()
{
    MenuTemplate_battle::BATTLE_FIGHT_CANCEL(&menuItem_);
}

THUMB void BattleMenu_ov018_02177f08::menuDraw()
{
    setPartyMode(2);
    drawMagicOnEnemyMenu();
}

THUMB void BattleMenu_ov018_02177f08::menuUpdate()
{
    setPartyMode(2);
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    menuItem_.execInput();
    if (menuItem_.result_ == 3 || menuItem_.result_ == 4) {
        getPartyMemberBattleStatus(chara)->setSelectCommand(status::HaveBattleStatus::UseAction, -1);
        gBattleMenu_MAGIC.open();
        gBattleMenu_MAGIC.setActiveMagicPos(activeMagicPos_);
        gBattleMenu_ov018_02178b1c.closeRequest_ = 1;
        close();
        return;
    }
    if (menuItem_.result_ == 2) {
        redraw_ = 1;
        gBattleMenu_ov018_02178b1c.close();
        close();
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        if (getPartyMemberStatusInfo(chara)->haveAction_.getAction(activeMagicIndex_) == 0x12) {
            BattleMenuJudge::getSingleton()->minadeinFlag_ = 1;
        }
        BattleMenuJudge::getSingleton()->setMagicEnemy(activeMagicIndex_, gBattleMenu_ov018_02178b1c.touchRect_[gBattleMenu_ov018_02178b1c.menuItem_.active_].group);
        BattleMenuJudge::getSingleton()->setNextPlayer();
    }
}
