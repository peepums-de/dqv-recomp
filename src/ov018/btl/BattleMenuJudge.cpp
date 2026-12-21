// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenuJudge.cpp, changed to DQV's
// (the party through DQV's member accessors; judgeBattleArrayChange is main's, this one asks
// the party's count 1; a stopped-time check before commanding)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMonsterNamePlate.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/StatusChange.hpp"

extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" status::HaveBattleStatus* getPartyMemberBattleStatus(int index);  // DQV: the member's battle status


static ARM int getTimeStopType();

BattleMenuJudge gBattleMenuJudge;

THUMB void BattleMenuJudge::baseSetup()
{
    unk_00 = 0;
    unk_04 = 0;
    playerMaxNum_ = 0;
    minadeinFlag_ = 0;
}

THUMB void BattleMenuJudge::turnSetup()
{
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = -1;
    playerMaxNum_ = getPartyMemberCount(0);
    for (int i = 0; i < playerMaxNum_; i++) {
        getPartyMemberBattleStatus(i)->clearSelectCommand();
    }
}

THUMB BattleMenuJudge* BattleMenuJudge::getSingleton()
{
    return &gBattleMenuJudge;
}

THUMB bool BattleMenuJudge::judgeBackChara()
{
    bool result = true;
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    getPartyMemberBattleStatus(chara)->setSelectCommand(status::HaveBattleStatus::NoSelect, 0);
    for (;;) {
        if (--chara < 0) {
            result = false;
            break;
        }
        if (isCommandingPlayer(chara)) {
            getPartyMemberBattleStatus(chara)->setSelectCommand(status::HaveBattleStatus::NoSelect, 0);
            break;
        }
    }
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = chara;
    return result;
}

THUMB bool BattleMenuJudge::judgeNextChara()
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    bool result = true;
    for (;;) {
        chara++;
        if (chara >= getPartyMemberCount(2)) {
            result = false;
            break;
        }
        if (isCommandingPlayer(chara)) {
            break;
        }
    }
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = chara;
    return result;
}

THUMB void BattleMenuJudge::backActionMenu(int page)
{
    BattleMonsterNamePlate::getSingleton().init();
    BattleMonsterNamePlate::getSingleton().setMonster();
    gBattleMenu_ACTIONMENU.open();
    gBattleMenu_ACTIONMENU.pageItem_.active_ = page;
}

THUMB void BattleMenuJudge::setAttack(int group)
{
    status::HaveBattleStatus* battleStatus = getPartyMemberBattleStatus(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    battleStatus->setSelectCommand(status::HaveBattleStatus::Attack, 0);
    battleStatus->selectedGroup_ = group;
}

THUMB void BattleMenuJudge::setMagicEnemy(int magic, int group)
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    status::HaveBattleStatus* battleStatus = getPartyMemberBattleStatus(chara);
    battleStatus->setSelectCommand(status::HaveBattleStatus::UseAction, info->haveAction_.getAction(magic));
    battleStatus->selectedGroup_ = group;
}

THUMB void BattleMenuJudge::setMagicParty(int magic, int target)
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    status::HaveBattleStatus* battleStatus = getPartyMemberBattleStatus(chara);
    battleStatus->setSelectCommand(status::HaveBattleStatus::UseAction, info->haveAction_.getAction(magic));
    battleStatus->selectedGroup_ = 0;
    battleStatus->selectedTarget_ = target;
}

THUMB void BattleMenuJudge::setItemEnemy(int item, int group)
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    status::HaveBattleStatus* battleStatus = getPartyMemberBattleStatus(chara);
    battleStatus->setSelectCommand(status::HaveBattleStatus::UseItem, item);
    battleStatus->selectedGroup_ = group;
}

THUMB void BattleMenuJudge::setItemEnemyAll(int item)
{
    setItemEnemy(item, 0);
}

THUMB void BattleMenuJudge::setItemParty(int item, int target)
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    status::HaveBattleStatus* battleStatus = getPartyMemberBattleStatus(chara);
    battleStatus->setSelectCommand(status::HaveBattleStatus::UseItem, item);
    battleStatus->selectedGroup_ = 0;
    battleStatus->selectedTarget_ = target;
}

THUMB void BattleMenuJudge::setItemPartyAll(int item)
{
    status::HaveBattleStatus* battleStatus = getPartyMemberBattleStatus(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    setItemEnemy(item, 0);
    battleStatus->selectedTarget_ = -1;
}

THUMB int BattleMenuJudge::getMonsterTouchRect(TOUCHRECT* rect)
{
    int count = g_monster.getBattleCount();
    int num = 0;
    for (int i = 0; num < count; i++) {
        if (g_monster.getMonsterStatus(i)->isBattleEnable()) {
            int* monsterRect = BattleMonsterMask::getSingleton()->getMonsterTouchRect(i);
            touchRect_[num].group = monsterRect[0];
            touchRect_[num].x = monsterRect[1];
            touchRect_[num].y = monsterRect[2];
            touchRect_[num].width = monsterRect[3] - monsterRect[1];
            touchRect_[num].height = monsterRect[4] - monsterRect[2];
            rect[num].x = touchRect_[num].x;
            rect[num].y = touchRect_[num].y;
            rect[num].width = touchRect_[num].width;
            rect[num].height = touchRect_[num].height;
            rect[num].group = touchRect_[num].group;
            num++;
        }
    }
    return count;
}

THUMB int BattleMenuJudge::getLiveMonsterID()
{
    int i = 0;
    int count = g_monster.getCount();
    for (; i < count; i++) {
        if (g_monster.getMonsterStatus(i)->isEnable()) {
            break;
        }
    }
    return i;
}

THUMB bool BattleMenuJudge::judgeBattleArrayChange()
{
    return getPartyMemberCount(1) != 0;
}

THUMB void BattleMenuJudge::setNextPlayer()
{
    Ov018Singleton_02173f9c::getSingleton()->makePlayerHistory();
    if (getSingleton()->judgeNextChara()) {
        getSingleton()->backActionMenu(0);
        gBattleMenu_ACTIONMENU.activeCharacter_ = getSingleton()->getPlayerIndex();
        return;
    }
    Ov018Singleton_02173f9c::getSingleton()->activeChara_ = -1;
    BattleMonsterMask::getSingleton()->select(-1);
    gBattleMenuSub_HISTORY.commandChara_ = -1;
    gBattleMenu_ROOT.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
}

THUMB void BattleMenuJudge::setPrevPlayer()
{
    if (getSingleton()->judgeBackChara()) {
        getSingleton()->backActionMenu(0);
        gBattleMenu_ACTIONMENU.activeCharacter_ = getSingleton()->getPlayerIndex();
        gBattleMenuSub_HISTORY.select_ = getSingleton()->getPlayerIndex();
        return;
    }
    gBattleMenu_ROOT.open();
    gBattleMenuSub_HISTORY.commandChara_ = -1;
}

THUMB bool BattleMenuJudge::isCommandingPlayer(int index)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(index);
    int command = info->haveStatus_.battleCommand_;
    if (info->statusChange_.isEnable(status::StatusChange::StatusTimeStop)) {
        CharacterType type = info->characterType_;
        if (type == getTimeStopType()) {
            return false;
        }
    }
    if (command == COMMAND_MEIREISASERO
        && info->haveStatus_.isGrowType()
        && !info->isDeath()
        && !info->statusChange_.isEnable(status::StatusChange::StatusSleep)
        && !info->statusChange_.isEnable(status::StatusChange::StatusSpazz)
        && !info->statusChange_.isEnable(status::StatusChange::StatusRest)
        && !info->statusChange_.isEnable(status::StatusChange::StatusAstoron)
        && !info->statusChange_.isEnable(status::StatusChange::StatusDragoram)) {
        if (minadeinFlag_ != 0) {
            return false;
        }
        return true;
    }
    return false;
}

// DQV: the side whose turn time stops (the name is ours)
static ARM int getTimeStopType()
{
    return data_02093f94;
}
