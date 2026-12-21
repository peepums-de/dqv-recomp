// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleRoot.cpp, changed to DQV's.
// DQV: no cruising menu; the tasks run on a DqvTaskSwitcher (g_BattleTaskSwitcher)
// once initialize is done; setupMonster first copies the party, three flag sets,
// the battle record and the encounter (store) so that a battle can be fought again
// (restore); the party's backup is freed by cleanupBattle. The file also defines
// battleRound_ (BattleRound's constructor is a function here, called by the static
// initializer; its destructor is the compiler's) and a few questions main's script
// commands ask (BattleRoot members: they call getSingleton first). The task and
// task set destructors the compiler emits are inline in DQV (config/eur/dropped.txt).
#pragma ipa file
#include "ov003/btl/BattleRoot.hpp"
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "ov015/btl/BattleMenu.hpp"
#include "ov032/DqvJisanMenu.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/Random.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/object/GameMonster.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StatusChange.hpp"

void unkfunc_dqv_0203cec8();                   // DQV: at the battle's end (main base_action.cpp)

// not in DQV's ROM (dropped at link): it takes part in the data order and puts the
// three destructor records of the .bss in DQV's order (battleRound_'s, the
// singleton's, the switcher's)
int g_unkBattleRootUnused[3] = {0};
btl::BattleRound battleRound_;
DqvTaskSwitcher g_BattleTaskSwitcher;

THUMB btl::BattleRoot::BattleRoot()
{
}

THUMB btl::BattleRoot::~BattleRoot()
{
}

THUMB btl::BattleRoot* btl::BattleRoot::getSingleton()
{
    static BattleRoot m_singleton;
    return &m_singleton;
}

THUMB void btl::BattleRoot::initialize()
{
    status::HaveAction::setBattleMode();
    setupBattle();
    unkfunc_0207e7e4();
    enable_ = 1;
}

THUMB void btl::BattleRoot::terminate()
{
    cleanupBattle();
    switch (g_SpriteFade.state_) {
    case GlobalFade::FADE_NONE:
        g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
        break;
    case GlobalFade::FADE_IN_BLACK:
        g_SpriteFade.state_ = GlobalFade::FADE_OUT_WHITE;
        break;
    default:
        g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
        break;
    }
    g_SpriteFade.count_ = 0;
    g_SpriteFade.frames_ = 3;
    g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
}

THUMB void btl::BattleRoot::execute()
{
    if (enable_) {
        g_BattleTaskSwitcher.update();
        unkfunc_0207e7e4();
    }
}

THUMB void btl::BattleRoot::draw()
{
}

THUMB void btl::BattleRoot::setupBattle()
{
    backupPartyStatus_ = (status::PartyStatus*)dssAlloc(&g_appHeap, sizeof(status::PartyStatus), 0x20);
    BattleActorManager2::getSingleton()->initialize();
    eventEncount_ = encount::Encount::getSingleton()->tile_.eventEncount_;
    int eventType = encount::Encount::getSingleton()->tile_.eventType_;
    BattleActorManager2::getSingleton()->eventType_ = (BattleActorManager2::EventType)eventType;
    setupMonster();

    g_BattleTaskSwitcher.set(0, &encountTask_);
    g_BattleTaskSwitcher.set(1, &statusTask_);
    g_BattleTaskSwitcher.set(2, &firstAttackTask_);
    g_BattleTaskSwitcher.set(3, &commandTask_);
    g_BattleTaskSwitcher.set(4, &roundTask_);
    g_BattleTaskSwitcher.set(5, &roundEndTask_);
    g_BattleTaskSwitcher.set(6, &battleEndTask_);
    g_BattleTaskSwitcher.set(7, &exitTask_);
    g_BattleTaskSwitcher.set(8, &exitWaitTask_);
    g_BattleTaskSwitcher.set(9, &partyReorderTask_);
    g_BattleTaskSwitcher.set(10, &demolitionTask_);
    g_BattleTaskSwitcher.set(13, &timeReverseTask_);
    g_BattleTaskSwitcher.set(14, &timeReverseEndTask_);
    g_BattleTaskSwitcher.set(15, &escapeTask_);
    g_BattleTaskSwitcher.set(17, &firstReorderTask_);
    g_BattleTaskSwitcher.reset();
    g_BattleTaskSwitcher.setNext(0);
    if (g_Global.fightStadiumFlag_) {
        g_BattleTaskSwitcher.set(19, &stadiumEndTask_);
        g_BattleTaskSwitcher.set(20, &stadiumDrawTask_);
        g_BattleTaskSwitcher.set(21, &stadiumResultTask_);
        stadiumEndTask_.messageCount_ = 0;
        stadiumDrawTask_.messageCount_ = 0;
        stadiumResultTask_.messageCount_ = 0;
        roundTask_.waitFlag_ = 0;
    }
    else {
        Ov018Singleton_02173f9c::getSingleton()->clearTargetMonsterGroup();
        Ov018Singleton_02173f9c::getSingleton()->setup();
        Ov018Singleton_02173f9c::getSingleton()->activeChara_ = -1;
    }
    if (!g_Global.fightStadiumFlag_) {
        BattleMonsterMask::getSingleton()->setup();
    }
}

THUMB void btl::BattleRoot::cleanupBattle()
{
    cleanupMonster();
    status::PartyStatus::unkfunc_dqv_02033d08();
    if (status::g_BattleResult.playerDemolition_) {
        if (status::g_BattleResult.isDisablePlayerDemolition()) {
            status::PartyStatus::unkfunc_dqv_0203470c();
            status::g_BattleResult.playerDemolitionMessage_ = 1;
            status::g_BattleResult.setDisablePlayerDemolition(false);
            status::g_Party.getPlayerStatus(0)->haveStatusInfo_.revival();
        }
        else if (data_020d4718.unk_04 == 1) {
            status::PartyStatus::allRecovery();
        }
    }
    else {
        status::PartyStatus::unkfunc_dqv_02033d08();
    }
    status::g_BattleResult.setDisablePlayerDemolition(false);
    dssFree(&g_appHeap, backupPartyStatus_);
}

THUMB void btl::BattleRoot::setupMonster()
{
    store();
    status::StatusChange::unkfunc_dqv_020131c0();
    g_monster.clear();
    status::MonsterParty::initializeSortIndex();
    BattleMonsterDraw2::getSingleton()->setup();

    if (!g_Global.fightStadiumFlag_) {
        int monsterIndex[4] = {0};
        int monsterCount[4] = {0};
        for (int i = 0; i < 4; i++) {
            monsterIndex[i] = encount::Encount::getSingleton()->monsterIndex_[i];
            monsterCount[i] = encount::Encount::getSingleton()->monsterCount_[i];
            for (int j = 0; j < monsterCount[i]; j++) {
                if (monsterIndex[i] != 0) {
                    int k = status::g_BattleResult.findMonster(monsterIndex[i]);
                    if (k != -1) {
                        status::g_BattleResult.setEncount(k, 1);
                    }
                }
            }
        }
    }

    if (eventEncount_ == 0) {
        int count = g_monster.getCount();
        for (int i = 0; i < count; i++) {
            unsigned short hpMax = g_monster.getMonsterStatus(i)->haveStatusInfo_.getHpMax();
            unsigned short hp = hpMax * (unsigned short)(dssrand::rand(25) + 76) / 100;
            if (hp == 0) {
                hp = 1;
            }
            g_monster.getMonsterStatus(i)->haveStatusInfo_.setHp(hp);
        }
    }

    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        if (g_monster.getMonsterStatus(i)->characterIndex_ == 0x36) {
            g_monster.getMonsterStatus(i)->haveStatusInfo_.setMp(3);
        }
    }
    int count2 = g_monster.getCount();
    for (int i = 0; i < count2; i++) {
        g_monster.getMonsterStatus(i)->setStartStatus();
    }

    status::g_Party.setBattleMode();
    count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        int noDamage = status::PartyStatus::noDamageEnable_;
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.noDamage_ = noDamage;
    }
    g_monster.unkfunc_dqv_0212a750(status::PartyStatus::noDamageEnableForMonster_);

    int tileId = encount::Encount::getSingleton()->tileId_;
    status::HaveBattleStatus::eventFlag_ = eventEncount_;
    BattleActorManager2::getSingleton()->setEventBattle(eventEncount_, tileId);
    status::BaseAction::eventBattle_ = eventEncount_;
    status::BaseActionStatus::eventBattle_ = eventEncount_;
    status::PartyStatus::startBattle();
    encount::Encount::getSingleton()->tile_.unkfunc_dqv_02035430();

    BattleActorManager2::getSingleton()->setFirstAttack((FirstAttack)encount::Encount::getSingleton()->unkfunc_dqv_02023d04());
    if ((eventEncount_ || g_Global.fightStadiumFlag_) && status::g_BattleResult.unk_4f8 != 1) {
        BattleActorManager2::getSingleton()->setFirstAttack((FirstAttack)0);
    }
#ifdef DQ5_PC
    // Cheats > Always strike first: the party takes the first turn of every
    // battle the game rolls for (not event battles or the arena, which have none)
    else if (PC_CheatOn(PC_CHEAT_FIRST)) {
        BattleActorManager2::getSingleton()->setFirstAttack(FirstAttackPlayer);
    }
#endif

    status::g_Party.battleExp_ = 0;
    status::g_Party.battleMonsterCount_ = 0;
    status::g_Party.battleGold_ = 0;
    status::g_BattleResult.playerVictory_ = 0;
    status::g_BattleResult.playerDemolition_ = 0;
    status::g_BattleResult.playerFirstAttack_ = 0;
    status::g_BattleResult.battleTurnCount_ = 0;
    BattleActorManager2::getSingleton()->execStartOfBattle();
}

THUMB void btl::BattleRoot::cleanupMonster()
{
    BattleActorManager2::getSingleton()->execEndOfBattle();
    unkfunc_dqv_0203cec8();
    status::g_BattleResult.setDisablePlayerDemolition(false);
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.noDamage_ = 0;
    }
    BattleMonsterDraw2::getSingleton()->cleanup();
    g_monster.clear();
    GameMonster::func_02057d1c();
}

THUMB void btl::BattleRoot::store()
{
    dss::memcpy(backupPartyStatus_, &status::g_Party, sizeof(status::PartyStatus));
    dss::memcpy(&backupFlag432c_, &data_020d432c, sizeof(status::GameFlag));
    dss::memcpy(&backupFlag42ac_, &data_020d42ac, sizeof(status::GameFlag));
    dss::memcpy(&backupFlag43ac_, &data_020d43ac, sizeof(status::GameFlag));
    dss::memcpy(&backupBattleResult_, &status::g_BattleResult, sizeof(status::BattleResult));
    for (int i = 0; i < 4; i++) {
        monsterIndex_[i] = encount::Encount::getSingleton()->monsterIndex_[i];
        monsterCount_[i] = encount::Encount::getSingleton()->monsterCount_[i];
    }
}

THUMB void btl::BattleRoot::restore()
{
    dss::memcpy(&status::g_Party, backupPartyStatus_, sizeof(status::PartyStatus));
    dss::memcpy(&data_020d432c, &backupFlag432c_, sizeof(status::GameFlag));
    dss::memcpy(&data_020d42ac, &backupFlag42ac_, sizeof(status::GameFlag));
    dss::memcpy(&data_020d43ac, &backupFlag43ac_, sizeof(status::GameFlag));
    dss::memcpy(&status::g_BattleResult, &backupBattleResult_, sizeof(status::BattleResult));
    for (int i = 0; i < 4; i++) {
        int index = monsterIndex_[i];
        encount::Encount::getSingleton()->monsterIndex_[i] = index;
        int count = monsterCount_[i];
        encount::Encount::getSingleton()->monsterCount_[i] = count;
    }
}

THUMB int btl::BattleRoot::isRoundEndTask()
{
    if (btl::BattleActorManager2::getSingleton()->isBattleEnd(0) && status::g_BattleResult.playerDemolition_) {
        return 0;
    }
    if (g_BattleTaskSwitcher.isId(5)) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleRoot::isRoundAfterCommand()
{
    if (g_BattleTaskSwitcher.isId(4) && g_BattleTaskSwitcher.getPrevId() == 3) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleRoot::isPrevFirstAttack()
{
    if (g_BattleTaskSwitcher.getPrevId() == 2) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleRoot::isPrevEncount()
{
    if (g_BattleTaskSwitcher.getPrevId() == 0) {
        return 1;
    }
    return 0;
}

THUMB void btl::BattleRoot::setExitTask()
{
    g_BattleTaskSwitcher.setNext(7);
}

THUMB int btl::BattleRoot::findItemUser(int item)
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveBattleStatus_.getSelectCommand() == status::HaveBattleStatus::UseItem
            && item == status::g_Party.getPlayerStatus(i)->haveBattleStatus_.selectItem_) {
            data_020ef2f0.unk_40.unk_10 = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
            return 1;
        }
    }
    return 0;
}

THUMB btl::BattleRound::BattleRound()
{
}
