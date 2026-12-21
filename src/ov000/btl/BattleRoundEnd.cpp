// Dragon Quest V only (names ours): the end of a round, see
// include/ov003/btl/BattleRoundEnd.hpp. BattleRound holds the task set.
#pragma ipa file
#pragma thumb on
#include "ov003/btl/BattleRoundEnd.hpp"
#include "ov003/btl/BattleActorMacro.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "main/dss/Random.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/Global.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/text/TextAPI.hpp"

THUMB void btl::DqvPoisonPlayerTask::setup()
{
    TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.haveStatus_.playerIndex_);
    int damage = status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.getHpMax() / 6;
    status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.addBaseHp(-damage);
    TextAPI::setMACRO0(0x2b, 0xf0000000, damage);
    if (status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.isDeath()) {
        BattleMessage::setMessage(0xc3b92, 0xc3926, 0, 0);
    }
    else {
        BattleMessage::setMessage(0xc3b92, 0xc3921, 0, 0);
    }
    waitAll_ = 1;
}

// the poison step's helpers (DQV calls them, and the accessors below, out of
// line in the monster's step: it is compiled without inlining)
static status::HaveStatusInfo& getInfo(status::MonsterStatus* monster)
{
    return monster->haveStatusInfo_;
}

static void setWaitAll(ExecTask2* task, int flag)
{
    task->waitAll_ = flag;
}

inline int getMosyasIndex(status::MonsterStatus monster)
{
    return monster.mosyasIndex_;
}

#pragma dont_inline on
THUMB void btl::DqvPoisonMonsterTask::setup()
{
    int monster = g_monster.getMonsterStatus(index_)->getCharacterIndex();
    if (g_monster.getMonsterCountDeadOrAlive(monster) == 1 && !encount::Encount::getSingleton()->getMonsterCountName(monster)) {
        TextAPI::setMACRO0(0x12, 0x60000000, monster);
        if (getInfo(g_monster.getMonsterStatus(index_)).getStatusChange().isEnable(status::StatusChange::StatusMosyasu)) {
            int mosyas = getMosyasIndex(*g_monster.getMonsterStatus(index_));
            TextAPI::setMACRO0(0x12, 0x50000000, mosyas, 1, -1);
        }
    }
    else {
        TextAPI::setMACRO0(0x12, 0x60000000, monster, g_monster.getMonsterStatus(index_)->getSortIndex());
        if (getInfo(g_monster.getMonsterStatus(index_)).getStatusChange().isEnable(status::StatusChange::StatusMosyasu)) {
            int mosyas = getMosyasIndex(*g_monster.getMonsterStatus(index_));
            TextAPI::setMACRO0(0x12, 0x50000000, mosyas, 1, -1);
        }
    }
    int damage = getInfo(g_monster.getMonsterStatus(index_)).getHpMax() / 6;
    getInfo(g_monster.getMonsterStatus(index_)).addBaseHp(-damage);
    TextAPI::setMACRO0(0x2b, 0xf0000000, damage);
    if (getInfo(g_monster.getMonsterStatus(index_)).isDeath()) {
        g_monster.checkDropItem(index_);
        BattleMessage::setMessage(0xc3d2c, 0, 0, 0);
        int ctrlId = getInfo(g_monster.getMonsterStatus(index_)).getDrawCtrlId();
        BattleMonsterDraw2::getSingleton()->getMonster(ctrlId).startAnimation(0, 0x1f);
    }
    else {
        BattleMessage::setMessage(0xc3b92, 0, 0, 0);
    }
    setWaitAll(this, 1);
}
#pragma dont_inline reset

// the members out of the wagon (not in the arena) and the monsters, alive and poisoned
THUMB void btl::DqvPoisonManager::setupTasks()
{
    int n = 0;
    if (!g_Global.fightStadiumFlag_) {
        int players = 0;
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (!status::g_Party.isInsideCarriage(i)
                && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
                && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
                resister(n, &playerTasks_[players]);
                playerTasks_[players].index_ = i;
                n++;
                players++;
            }
        }
    }
    int count = g_monster.getCount();
    int monsters = 0;
    for (int i = 0; i < count; i++) {
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()
            && g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
            resister(n, &monsterTasks_[monsters]);
            monsterTasks_[monsters].index_ = i;
            n++;
            monsters++;
        }
    }
}

THUMB void btl::DqvHealTask10::setup()
{
    int hpMax = status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.getHpMax();
    if (status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.getHp() < hpMax) {
        status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.addBaseHp(10);
    }
    TextAPI::setMACRO0(1, 0x50000000, status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.haveStatus_.playerIndex_);
    BattleMessage::setMessage(0xc3cd2, 0, 0, 0);
    waitAll_ = 1;
    SoundManager::playSe(0x1f5, 0);
}

THUMB void btl::DqvHealTask10::cleanup() {}

THUMB void btl::DqvHealManager10::setupTasks()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int n = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.isInsideCarriage(i)
            && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
            && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveEquipment_.isEquipItem(0xa0)) {
            resister(n, &tasks_[n]);
            tasks_[n].index_ = i;
            n++;
        }
    }
}

THUMB void btl::DqvHealManager10::cleanupTasks() {}

THUMB void btl::DqvHealTask30::setup()
{
    int hpMax = status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.getHpMax();
    if (status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.getHp() < hpMax) {
        status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.addBaseHp(30);
    }
    TextAPI::setMACRO0(1, 0x50000000, status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.haveStatus_.playerIndex_);
    BattleMessage::setMessage(0xc3cd2, 0, 0, 0);
    waitAll_ = 1;
    SoundManager::playSe(0x1f5, 0);
}

THUMB void btl::DqvHealTask30::cleanup() {}

THUMB void btl::DqvHealManager30::setupTasks()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int n = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.isInsideCarriage(i)
            && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
            && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveEquipment_.isEquipItem(0x6e)) {
            resister(n, &tasks_[n]);
            tasks_[n].index_ = i;
            n++;
        }
    }
}

THUMB void btl::DqvHealManager30::cleanupTasks() {}

THUMB void btl::DqvHealTaskRandom::setup()
{
    int hpMax = status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.getHpMax();
    if (status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.getHp() < hpMax) {
        int hp = dssrand::rand(6) + 10;
        status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.addBaseHp(hp);
    }
    TextAPI::setMACRO0(1, 0x50000000, status::g_Party.getPlayerStatus(index_)->haveStatusInfo_.haveStatus_.playerIndex_);
    BattleMessage::setMessage(0xc3cd2, 0, 0, 0);
    waitAll_ = 1;
    SoundManager::playSe(0x1f5, 0);
}

THUMB void btl::DqvHealTaskRandom::cleanup() {}

THUMB void btl::DqvHealManagerRandom::setupTasks()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int n = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.isInsideCarriage(i)
            && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
            && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveEquipment_.isEquipItem(0xe2)) {
            resister(n, &tasks_[n]);
            tasks_[n].index_ = i;
            n++;
        }
    }
}

THUMB void btl::DqvHealManagerRandom::cleanupTasks() {}

THUMB void btl::DqvPoisonRunner::setup() {}

THUMB void btl::DqvPoisonRunner::cleanup() {}

THUMB bool btl::DqvPoisonRunner::isEnd()
{
    if (!manager_.execute()) {
        return true;
    }
    return false;
}

THUMB int btl::DqvPoisonRunner::isEnable()
{
    int count = 0;
    status::g_Party.setBattleMode();
    int partyCount = status::g_Party.getCount();
    for (int i = 0; i < partyCount; i++) {
        if (!status::g_Party.isInsideCarriage(i)
            && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
            && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
            count++;
        }
    }
    int monsterCount = g_monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()
            && g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    return 1;
}

THUMB void btl::DqvHealRunner10::setup() {}

THUMB void btl::DqvHealRunner10::cleanup() {}

THUMB bool btl::DqvHealRunner10::isEnd()
{
    if (!manager_.execute()) {
        return true;
    }
    return false;
}

THUMB int btl::DqvHealRunner10::isEnable()
{
    status::g_Party.setBattleMode();
    int partyCount = status::g_Party.getCount();
    int count = 0;
    for (int i = 0; i < partyCount; i++) {
        if (!status::g_Party.isInsideCarriage(i)
            && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
            && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveEquipment_.isEquipItem(0xa0)) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    return 1;
}

THUMB void btl::DqvHealRunner30::setup() {}

THUMB void btl::DqvHealRunner30::cleanup() {}

THUMB bool btl::DqvHealRunner30::isEnd()
{
    if (!manager_.execute()) {
        return true;
    }
    return false;
}

THUMB int btl::DqvHealRunner30::isEnable()
{
    int partyCount = status::g_Party.getCount();
    int count = 0;
    for (int i = 0; i < partyCount; i++) {
        if (!status::g_Party.isInsideCarriage(i)
            && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
            && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveEquipment_.isEquipItem(0x6e)) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    return 1;
}

THUMB void btl::DqvHealRunnerRandom::setup() {}

THUMB void btl::DqvHealRunnerRandom::cleanup() {}

THUMB bool btl::DqvHealRunnerRandom::isEnd()
{
    if (!manager_.execute()) {
        return true;
    }
    return false;
}

THUMB int btl::DqvHealRunnerRandom::isEnable()
{
    int partyCount = status::g_Party.getCount();
    int count = 0;
    for (int i = 0; i < partyCount; i++) {
        if (!status::g_Party.isInsideCarriage(i)
            && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
            && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveEquipment_.isEquipItem(0xe2)) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    return 1;
}

// DQV: a monster whose Astron has one turn left takes its form again
THUMB void btl::DqvAstronEndTask::setup()
{
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        status::MonsterStatus* monster = g_monster.getMonsterStatus(i);
        if (monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusAstoron)
            && monster->haveStatusInfo_.statusChange_.unkfunc_dqv_02012da8(status::StatusChange::StatusAstoron) == 1) {
            BattleActorMacro::setMacroActor(g_monster.getMonsterStatus(i), 0x31);
            TextAPI::setMACRO0(0x19, 0x70000000, 0x31);
            BattleMessage::setMessage(0xc3c68, 0, 0, 0);
            int ctrlId = g_monster.getMonsterStatus(i)->haveStatusInfo_.drawCtrlId_;
            BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].loadPaletteAnim(0);
        }
    }
    waitAll_ = 1;
}

THUMB void btl::DqvAstronEndTask::cleanup() {}

THUMB int btl::DqvAstronEndTask::isEnable()
{
    int count = 0;
    int monsterCount = g_monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusAstoron)) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    return 1;
}

// in the arena: poison and Astron; elsewhere: the healing items
THUMB void btl::DqvRoundEndManager::setupTasks()
{
    if (g_Global.fightStadiumFlag_) {
        int n = 0;
        if (poison_.isEnable()) {
            resister(n, &poison_);
            n++;
        }
        if (astronEnd_.isEnable()) {
            resister(n, &astronEnd_);
        }
    }
    else {
        int n = 0;
        if (heal10_.isEnable()) {
            resister(n, &heal10_);
            n++;
        }
        if (heal30_.isEnable()) {
            resister(n, &heal30_);
            n++;
        }
        if (healRandom_.isEnable()) {
            resister(n, &healRandom_);
        }
    }
}

THUMB void btl::DqvRoundEndManager::cleanupTasks() {}
