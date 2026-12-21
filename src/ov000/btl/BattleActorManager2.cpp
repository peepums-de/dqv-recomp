// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleActorManager2.cpp, changed to DQV's
// DQV: no event battles (Velorinman and the priests) and no Megazaru/Megante ring
// rounds; actors under status 0x22 get an action of their own (setupExplodeActors);
// after each turn the monsters' and members' turn flags are cleared and some monsters
// change (unkfunc_dqv_02134ff4); a monster may join the party after the battle
// (isMonsterJoinable); the death count is kept per monster.
#pragma ipa file
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/btl/AutoActionParam.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/Global.hpp"
#include "main/object/GameMonster.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/BattleResult.hpp"
#include "main/Commands/DqvBattleEndFlag.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/MemberStore.hpp"


THUMB btl::BattleActorManager2::BattleActorManager2()
{
    escape_ = 0;
    escapeSuccess_ = 0;
    escapeCount_ = 0;
}

THUMB btl::BattleActorManager2::~BattleActorManager2()
{
}

THUMB btl::BattleActorManager2* btl::BattleActorManager2::getSingleton()
{
    static BattleActorManager2 singleton;
    return &singleton;
}

THUMB void btl::BattleActorManager2::initialize()
{
    deathLog_ = 0;
    g_monster.setDropItem(0);
    g_monster.setDropItemMonster(-1);
}

THUMB void btl::BattleActorManager2::selectActor()
{
    actorCount_ = 0;
    selectActorPlayer();
    selectActorMonster();
    clearFirstAttack();
}

THUMB void btl::BattleActorManager2::selectActorPlayer()
{
    if (!g_Global.fightStadiumFlag_ && getFirstAttack() != 2 && escape_ == 0) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCarriageOutCount();
        int found = 0;

        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath())
                continue;
            if (status::g_Party.getPlayerStatus(i)->haveBattleStatus_.getSelectCommand() != 2)
                continue;
            if (status::g_Party.getPlayerStatus(i)->haveBattleStatus_.selectIndex_ != 0x12)
                continue;

            found = 1;
            actor_[actorCount_++].setup(status::g_Party.getPlayerStatus(i));
        }

        if (found == 0) {
            for (int i = 0; i < count; i++) {
                if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath())
                    continue;

                status::g_Party.getPlayerStatus(i)->print();
                actor_[actorCount_++].setup(status::g_Party.getPlayerStatus(i));
            }
        }
    }
}

THUMB void btl::BattleActorManager2::selectActorMonster()
{
    if (getFirstAttack() != FirstAttackPlayer || escape_ != 0) {
        if (eventFlag_ != 0) {
            int count = g_monster.getCount();
            for (int i = 0; i < count; i++) {
                if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath())
                    continue;
                g_monster.getMonsterStatus(i)->print();
                actor_[actorCount_++].setup(g_monster.getMonsterStatus(i));
            }
        }
        else {
            int count = g_monster.getCount();
            for (int i = 0; i < count; i++) {
                if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath())
                    continue;
                g_monster.getMonsterStatus(i)->print();
                actor_[actorCount_++].setup(g_monster.getMonsterStatus(i));
            }
        }
    }
}

THUMB btl::BattleActor2* btl::BattleActorManager2::add(status::CharacterStatus* chara)
{
    int actorCount = actorCount_++;
    actor_[actorCount].setup(chara);
    return &actor_[actorCount];
}

// DQV: the actors under status 0x22 act on their own (action 0x1DE)
THUMB void btl::BattleActorManager2::setupExplodeActors()
{
    actorCount_ = 0;
    if (!g_Global.fightStadiumFlag_) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCarriageOutCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath())
                continue;
            if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2))
                continue;
            status::g_Party.getPlayerStatus(i)->haveBattleStatus_.clearSelectCommand();
            status::g_Party.getPlayerStatus(i)->haveBattleStatus_.setActionIndex(0x1de);
            status::g_Party.getPlayerStatus(i)->haveStatusInfo_.setStatusChangeRelease(false);
            status::g_Party.getPlayerStatus(i)->haveStatusInfo_.setMeganteRing(true);
            actor_[actorCount_++].setup(status::g_Party.getPlayerStatus(i));
        }
    }

    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath())
            continue;
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2))
            continue;
        g_monster.getMonsterStatus(i)->haveBattleStatus_.clearSelectCommand();
        g_monster.getMonsterStatus(i)->haveBattleStatus_.setActionIndex(0x1de);
        g_monster.getMonsterStatus(i)->haveStatusInfo_.setStatusChangeRelease(false);
        g_monster.getMonsterStatus(i)->haveStatusInfo_.setMeganteRing(true);
        actor_[actorCount_++].setup(g_monster.getMonsterStatus(i));
    }
}

THUMB void btl::BattleActorManager2::setActorOrder(int first)
{
    if (first) {
        for (int i = 0; i < actorCount_; i++) {
            switch (actor_[i].characterStatus_->haveBattleStatus_.actionIndex_) {
            case 0x49:
            case 0x4a:
                if (!actor_[i].characterStatus_->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusConfusion)) {
                    actor_[i].agility_ = 100000;
                }
                break;
            }
        }
    }

    for (int j = 0; j < actorCount_ - 1; j++) {
        for (int i = 0; i < actorCount_ - 1; i++) {
            if (actor_[i].agility_ < actor_[i + 1].agility_) {
                dss::swap(&actor_[i], &actor_[i + 1]);
            }
        }
    }
}


THUMB void btl::BattleActorManager2::setActorAction()
{
    for (int i = 0; i < actorCount_; i++) {
        actor_[i].setAction();
    }
}

THUMB int btl::BattleActorManager2::getActorCount()
{
    return actorCount_;
}

THUMB btl::BattleActor2* btl::BattleActorManager2::getBattleActor(int index)
{
    return &actor_[index];
}

THUMB void btl::BattleActorManager2::execStartOfRound()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.setUseActionEffectValue(0);
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.unk_dqv_90 = 0;
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.setStatusChangeRelease(false);
        status::g_Party.getPlayerStatus(i)->haveBattleStatus_.execStartOfRound();
        status::g_Party.getPlayerStatus(i)->setNoneAnimation();
        status::g_Party.getPlayerStatus(i)->damageSound_ = status::CharacterStatus::NoSe;
        status::g_Party.getPlayerStatus(i)->execStartOfRound();
    }

    for (int i = 0; i < g_monster.getCount(); i++) {
        g_monster.getMonsterStatus(i)->haveStatusInfo_.setUseActionEffectValue(0);
        g_monster.getMonsterStatus(i)->haveStatusInfo_.unk_dqv_90 = 0;
        g_monster.getMonsterStatus(i)->haveStatusInfo_.setStatusChangeRelease(false);
        g_monster.getMonsterStatus(i)->haveBattleStatus_.execStartOfRound();
        g_monster.getMonsterStatus(i)->setNoneAnimation();
        g_monster.getMonsterStatus(i)->damageSound_ = status::CharacterStatus::NoSe;
        g_monster.getMonsterStatus(i)->execStartOfRound();
    }
}

THUMB void btl::BattleActorManager2::execEndOfRound()
{
    status::g_Party.setBattleMode();

    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.execEndOfRound();
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.print();
        ((status::HaveBattleStatus*)status::g_Party.getPlayerStatus(i))->clearGroupControl();
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusTame)) {
            status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.unkfunc_dqv_02012d9c(status::StatusChange::StatusTame, 1);
        }
    }
    status::g_Party.getPlayerStatus(0)->haveStatusInfo_.statusChange_.unkfunc_dqv_02012eb4();

    for (int i = 0; i < g_monster.getCount(); i++) {
        status::MonsterStatus* monster = g_monster.getMonsterStatus(i);
        g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.execEndOfRound();
        ((status::HaveBattleStatus*)g_monster.getMonsterStatus(i))->clearGroupControl();
        g_monster.getMonsterStatus(i)->naturalRecovery();
        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusTame)) {
            g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.unkfunc_dqv_02012d9c(status::StatusChange::StatusTame, 1);
        }
        if (monster->haveStatusInfo_.statusChange_.isRelease() == status::StatusChange::StatusDefence) {
            int drawCtrlId = monster->haveStatusInfo_.drawCtrlId_;
            btl::BattleMonsterDraw2* draw = btl::BattleMonsterDraw2::getSingleton();
            draw->monsters_[drawCtrlId].startAnimation(0x10);
            btl::BattleMonsterDraw2::getSingleton()->monsters_[drawCtrlId].setFirstAnimationIndex(0);
        }
    }

    status::g_BattleResult.battleTurnCount_++;
    escape_ = 0;
    escapeSuccess_ = 0;
}

// DQV: after each turn: the monsters' turn flags, the monsters that change after a
// turn (0xE8 -> 0xE9 -> 0xEA; 0xE7 hurts them all), then the members' turn flags
THUMB void btl::BattleActorManager2::unkfunc_dqv_02134ff4()
{
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        status::MonsterStatus* monster = g_monster.getMonsterStatus(i);
        if (monster->haveStatusInfo_.unkfunc_dqv_0200ffc8()) {
            if (monster->characterIndex_ == 0xe8) {
                monster->characterIndex_ = 0xe9;
                monster->haveStatusInfo_.setupMonster(0xe9);
                monster->haveBattleStatus_.setup(MONSTER, 0, 0xe9);
                monster->haveStatusInfo_.unkfunc_dqv_0200ff9c(false);
                monster->haveStatusInfo_.unkfunc_dqv_020101a0(true);
                continue;
            }
            if (monster->characterIndex_ == 0xe9) {
                monster->characterIndex_ = 0xea;
                monster->haveStatusInfo_.setupMonster(0xea);
                monster->haveBattleStatus_.setup(MONSTER, 0, 0xea);
                monster->haveStatusInfo_.unkfunc_dqv_0200ff9c(false);
                monster->haveStatusInfo_.unkfunc_dqv_020101a0(false);
                continue;
            }
            if (g_monster.getMonsterStatus(i)->characterIndex_ == 0xe7) {
                int n = g_monster.getCount();
                for (int j = 0; j < n; j++) {
                    g_monster.getMonsterStatus(j)->haveStatusInfo_.addBaseHp(-0x3ff);
                }
                break;
            }
            monster->haveStatusInfo_.unkfunc_dqv_0200ff9c(false);
            int drawCtrlId = monster->haveStatusInfo_.drawCtrlId_;
            if (drawCtrlId != -1) {
                btl::BattleMonsterDraw2::getSingleton()->monsters_[drawCtrlId].startAnimation(0x21);
                btl::BattleMonsterDraw2::getSingleton()->removeFromArray(drawCtrlId);
                btl::BattleMonsterDraw2::getSingleton()->cleanup(drawCtrlId);
                monster->haveStatusInfo_.setDrawCtrlId(-1);
                monster->haveStatusInfo_.setDrawCtrlId(-1);
            }
            if (monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
                GameMonster::cleanupTexture(monster->unk_dqv_518);
                monster->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusMosyasu);
                monster->setMosyasRelease();
            }
            if (monster->haveStatusInfo_.unkfunc_dqv_02010154()) {
                monster->haveStatusInfo_.unkfunc_dqv_02010130(false);
                monster->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusUnk23);
            }
            if (monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDefence)) {
                monster->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusDefence);
                int ctrlId = monster->haveStatusInfo_.drawCtrlId_;
                if (ctrlId != -1) {
                    btl::BattleMonsterDraw2* draw = btl::BattleMonsterDraw2::getSingleton();
                    draw->monsters_[ctrlId].startAnimation(0x10);
                    btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].setFirstAnimationIndex(0);
                }
            }
            g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c98();
        }
        if (monster->haveStatusInfo_.unkfunc_dqv_02010154() &&
            !monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusUnk23)) {
            monster->haveStatusInfo_.unkfunc_dqv_02010130(false);
        }
        monster->haveStatusInfo_.unkfunc_dqv_0200ff5c(false);
        monster->haveStatusInfo_.unkfunc_dqv_0200fe9c(false);
        monster->haveStatusInfo_.unkfunc_dqv_0201007c(false);
        monster->haveStatusInfo_.unkfunc_dqv_0200f4f8(false);
        monster->haveStatusInfo_.setMahokantaCounter(false);
        monster->haveStatusInfo_.unkfunc_dqv_0201007c(false);
        monster->haveStatusInfo_.setMpFailure(false);
        monster->haveStatusInfo_.unkfunc_dqv_0200fe5c(false);
        monster->haveStatusInfo_.setAddEffectDamage(false);
        monster->haveStatusInfo_.unk_dqv_90 = 0;
        monster->haveStatusInfo_.setAddEffectSleep(false);
        monster->haveStatusInfo_.setMeganteRing(false);
        monster->haveStatusInfo_.setMosyasExec(false);
        monster->clearEscapeAnimation();
        monster->clearRebirthAnimation();
        monster->clearDeathAnimation();
        monster->clearDisappearAnimation();
        monster->clearDamageAnimation();
        monster->damageSound_ = status::CharacterStatus::NoSe;
        monster->damageSound_ = status::CharacterStatus::NoSe;
        monster->clearAddDamageAnimation();
    }

    status::g_Party.setBattleMode();
    count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::PlayerStatus* player = status::g_Party.getPlayerStatus(i);
        if (player->haveStatusInfo_.unkfunc_dqv_0200ffc8()) {
            status::HaveStatusInfo* info = &player->haveStatusInfo_;
            info->flag_.flag_ = 0;
            info->flag2_.flag_ = 0;
            info->flag3_.flag_ = 0;
            player->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c98();
        }
        player->haveStatusInfo_.unkfunc_dqv_0200ff5c(false);
        player->haveStatusInfo_.unkfunc_dqv_0200fe9c(false);
        player->haveStatusInfo_.unkfunc_dqv_0201007c(false);
        player->haveStatusInfo_.unkfunc_dqv_0200f4f8(false);
        player->haveStatusInfo_.setMahokantaCounter(false);
        player->haveStatusInfo_.setSleepAttack(false);
        player->haveStatusInfo_.unkfunc_dqv_0201007c(false);
        player->haveStatusInfo_.setMpFailure(false);
        player->haveStatusInfo_.unkfunc_dqv_0200fe5c(false);
        player->haveStatusInfo_.setCounterDamage(false);
        player->haveStatusInfo_.unk_dqv_90 = 0;
        player->haveStatusInfo_.setAddEffectSleep(false);
        player->haveStatusInfo_.setMultiAttack(false);
        player->haveStatusInfo_.setMeganteRing(false);
        player->haveStatusInfo_.setMosyasExec(false);
        player->damageSound_ = status::CharacterStatus::NoSe;
        player->damageSound_ = status::CharacterStatus::NoSe;
    }
}

THUMB void btl::BattleActorManager2::retireActor()
{
    int count = g_monster.getCount();
    if (g_monster.getBattleCount() == 1) {
        checkDeathMonster();
    }
    else if (g_monster.getBattleCount() != 0) {
        checkDeathMonster();
    }
    else {
        execMonsterDeathForItem();
        checkDeathMonster();

        int ctrlIds[12];
        for (int i = 0; i < 12; i++) {
            ctrlIds[i] = -1;
        }
        for (int i = 0; i < count; i++) {
            ctrlIds[i] = g_monster.getCtrlId(i);
        }
        for (int i = 0; i < count; i++) {
            if (ctrlIds[i] != -1) {
                ((status::MonsterPartyWithDraw&)g_monster).status::MonsterPartyWithDraw::del(ctrlIds[i]);
            }
        }
    }
}

THUMB void btl::BattleActorManager2::checkDeathMonster()
{
    short log = 0;

    for (int i = 0; i < g_monster.getCount(); i++) {
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
            continue;
        }

        int bit = 1 << g_monster.getCtrlId(i);
        log |= bit;

        if (deathLog_ & bit) {
            continue;
        }

        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020102d8()) {
            addMonsterEscapeCount(1);
        }
        else if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDisappearFlag()) {
            addMonsterDisappearCount(1);
        }
        else if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
            if (!g_monster.getMonsterStatus(i)->unkfunc_dqv_02129d70()) {
                addMonsterDeathCount(1);
                execMonsterDeath(i);
                g_monster.getMonsterStatus(i)->unkfunc_dqv_02129d50(true);
            }

            int w = winningStatus_;
            unsigned short index = w;

            switch (w & 0xffff0000) {
            case 0x10000:
                if (index != g_monster.getMonsterIndex(i)) {
                    winningStatus_ = 0x20000 | g_monster.getMonsterIndex(i);
                }
                break;
            case 0x20000:
                break;
            case 0x40000:
                if (index != g_monster.getMonsterIndex(i)) {
                    winningStatus_ = 0x20000 | g_monster.getMonsterIndex(i);
                }
                else {
                    winningStatus_ = 0x10000 | g_monster.getMonsterIndex(i);
                }
                break;
            default:
                winningStatus_ = 0x40000 | g_monster.getMonsterIndex(i);
                break;
            }
        }
    }

    deathLog_ = log;

    if (status::isCallMonster()) {
        clearDeadMonster(1);
        status::setCallMonster(0);
    }
}

THUMB void btl::BattleActorManager2::clearDeadMonster(int all)
{
    int ctrlIds[12] = { -1 };
    for (int i = 0; i < 12; i++) {
        ctrlIds[i] = -1;
    }

    int count = g_monster.getCount();
    for (int i = 0; i < 12; i++) {
        ctrlIds[i] = -1;
    }

    for (int i = 0; i < count; i++) {
        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
            ctrlIds[i] = g_monster.getCtrlId(i);
            if (all == 0) {
                if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020102d8()) {
                    if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDisappearFlag()) {
                        ctrlIds[i] = -1;
                    }
                }
            }
            if (g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020102d8() ||
                g_monster.getMonsterStatus(i)->haveStatusInfo_.isDisappearFlag()) {
                g_monster.getMonsterStatus(ctrlIds[i])->haveStatusInfo_.unkfunc_dqv_020102ac(false);
                g_monster.getMonsterStatus(ctrlIds[i])->haveStatusInfo_.setDisappearFlag(false);
            }
        }
    }

    for (int i = 0; i < count; i++) {
        if (ctrlIds[i] != -1) {
            ((status::MonsterPartyWithDraw&)g_monster).status::MonsterPartyWithDraw::del(ctrlIds[i]);
            if (deathLog_ & (1 << ctrlIds[i])) {
                deathLog_ ^= 1 << ctrlIds[i];
            }
        }
    }
}

// DQV: whether a defeated monster asks to join the party
THUMB int btl::BattleActorManager2::isMonsterJoinable()
{
    if (status::g_Party.basha_ == 0) {
        return 0;
    }
    if (!data_020d432c.check(0x8a)) {
        return 0;
    }
    if (encount::Encount::getSingleton()->tile_.unk_08 == 0) {
        return 0;
    }
    if (countMemberStoreInUseExceptStory() >= 0x4c) {
        return 0;
    }
    int level = status::PartyStatus::unkfunc_dqv_02033258();
    if (level < encount::Encount::getSingleton()->tile_.level_ - 7) {
        return 0;
    }
    int monster = g_monster.unkfunc_dqv_0212a734();
    if (monster == 0) {
        return 0;
    }
    if (g_monster.unkfunc_dqv_0212a740(countMemberStoreKindInUse(MonsterLevelData::get(monster)->unk1e))) {
        return 1;
    }
#ifdef DQ5_PC
    if (PC_CheatOn(PC_CHEAT_JOIN)) {  // Cheats > Monsters always want to join (the roll's failure ignored)
        return 1;
    }
#endif
    return 0;
}

THUMB void btl::BattleActorManager2::execStartOfBattle()
{
    status::g_Party.setMemberShiftMode();

    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.execStartOfBattle();
    }

    count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        g_monster.getMonsterStatus(i)->haveStatusInfo_.execStartOfBattle();
    }
    for (int i = 0; i < count; i++) {
        if (g_monster.getMonsterStatus(i)->characterIndex_ == 0xe8) {
            g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020101a0(true);
        }
    }

    monsterDeathCount_ = 0;
    monsterEscapeCount_ = 0;
    monsterDisappearCount_ = 0;
    winningStatus_ = 0;
}

THUMB void btl::BattleActorManager2::execEndOfBattle()
{
    status::g_Party.setMemberShiftMode();

    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i)->haveBattleStatus_.changeMonsterReverse();
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.execEndOfBattle();
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
            status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c98();
        }
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.actionDefence_.unk00_ = 0;
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.clearDefenceChange();
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.clearAgilityChange();
    }

    int monsterCount = g_monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        status::MonsterStatus* monster = g_monster.getMonsterStatus(i);
        if (monster->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
            GameMonster::cleanupTexture(monster->unk_dqv_518);
            monster->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusMosyasu);
            monster->setMosyasRelease();
        }
        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
            g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c98();
        }
    }

    for (int i = 0; i < 4; i++) {
        btl::AutoActionParam::usedActionFlag_[i].clear();
    }
}

THUMB int btl::BattleActorManager2::isBattleEnd(int demolition)
{
    if (status::PartyStatus::isDemolition() || demolition) {
        status::g_BattleResult.playerDemolition_ = 1;
        status::g_BattleResult.playerFirstAttack_ = 1;
        status::g_BattleResult.playerVictory_ = 0;
        data_020d4950.execute();
        return 1;
    }

    int count = 0;
    for (int i = 0; i < g_monster.getCount(); i++) {
        if (g_monster.getMonsterStatus(i)->isBattleEnable()) {
            count++;
        }
        if (g_monster.getMonsterStatus(i)->characterIndex_ == 0xe7 && g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
            count = 0;
            break;
        }
    }

    if (count == 0) {
        status::g_BattleResult.playerDemolition_ = 0;
        status::g_BattleResult.playerFirstAttack_ = 0;
        status::g_BattleResult.playerVictory_ = 1;
        data_020d4950.execute();
        return 1;
    }

    return 0;
}

THUMB void btl::BattleActorManager2::execMonsterDeath(int index)
{
    status::g_Party.battleMonsterCount_++;

    status::MonsterStatus* monster = g_monster.getMonsterStatus(index);
    status::g_Party.battleExp_ += monster->haveStatusInfo_.getExp();
    status::g_Party.battleGold_ += monster->haveStatusInfo_.getGold();

    if (monster->haveStatusInfo_.unkfunc_dqv_020102d8() == 1) {
        return;
    }
    if (monster->haveStatusInfo_.isDisappearFlag() == 1) {
        return;
    }

    int found = status::g_BattleResult.findMonster(monster->characterIndex_);
    if (found != -1) {
        status::g_BattleResult.addMonsterCount(found);
        status::g_BattleResult.regenesisLevel(found, status::PartyStatus::getMaxLevel());
    }
}

THUMB void btl::BattleActorManager2::execMonsterDeathForItem()
{
    int found = status::g_BattleResult.findMonster(g_monster.getDropItemMonster());
    if (g_monster.getDropItem() != 0 && found != -1) {
        status::g_BattleResult.addItemCount(found);
    }
}

THUMB void btl::BattleActorManager2::setFirstAttack(FirstAttack firstAttack)
{
    firstAttack_ = firstAttack;
}

THUMB btl::FirstAttack btl::BattleActorManager2::getFirstAttack()
{
    return firstAttack_;
}

THUMB void btl::BattleActorManager2::clearFirstAttack()
{
    firstAttack_ = FirstAttackNone;
}

THUMB void btl::BattleActorManager2::setEscape(int escape)
{
    escape_ = escape;
    if (eventFlag_ != 0 && eventType_ != EventNone) {
        escapeSuccess_ = 0;
        return;
    }
    if (getFirstAttack() == FirstAttackPlayer) {
        escapeSuccess_ = 1;
        return;
    }

#ifdef DQ5_PC
    if (PC_CheatOn(PC_CHEAT_FLEE)) {  // Cheats > Always run away (the Thor patches the test below)
        escapeSuccess_ = 1;
        return;
    }
#endif
    int count = g_monster.getCount();
    int disabled = 0;
    for (int i = 0; i < count; i++) {
        if (!g_monster.getMonsterStatus(i)->isActionEnable()) {
            disabled++;
        }
    }
    if (disabled == count) {
        escapeSuccess_ = 1;
        return;
    }

    int level = encount::Encount::getSingleton()->tile_.level_;
    int heroLevel = status::PartyStatus::unkfunc_dqv_02033258();
    switch (escapeCount_) {
    case 0:
        if (dssrand::rand(2) == 0) {
            escapeSuccess_ = 1;
        }
        break;
    case 1:
        if (dssrand::rand(2) == 0) {
            escapeSuccess_ = 1;
        }
        break;
    case 2:
        if (dssrand::rand(4) != 3) {
            escapeSuccess_ = 1;
        }
        break;
    case 3:
    default:
        if (dssrand::rand(8) != 7) {
            escapeSuccess_ = 1;
        }
        break;
    }
    if (heroLevel >= level + 5) {
        escapeSuccess_ = 1;
    }
    escapeCount_++;
}

THUMB void btl::BattleActorManager2::setEventBattle(int flag, int tile)
{
    eventFlag_ = flag;
    eventTile_ = tile;
    eventEnd_ = 0;
}

THUMB void btl::BattleActorManager2::addMonsterDeathCount(int count)
{
    monsterDeathCount_ += count;
}

THUMB int btl::BattleActorManager2::getMonsterDeathCount()
{
    return monsterDeathCount_;
}

THUMB void btl::BattleActorManager2::addMonsterEscapeCount(int count)
{
    monsterEscapeCount_ += count;
}

THUMB int btl::BattleActorManager2::getMonsterEscapeCount()
{
    return monsterEscapeCount_;
}

THUMB void btl::BattleActorManager2::addMonsterDisappearCount(int count)
{
    monsterDisappearCount_ += count;
}

THUMB int btl::BattleActorManager2::getMonsterDisappearCount()
{
    return monsterDisappearCount_;
}
