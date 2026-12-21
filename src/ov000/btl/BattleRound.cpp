// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleRound.cpp, changed to DQV's.
// DQV: isEnd runs the round in steps (a called friend joins first, then the
// turns, then the round's end: poison, healing items, Astron); DQIV's isEnd is
// isTurnEnd. When the last turn is over, the actors are picked once more
// (selectAgain). The Megante and Megazaru rings are DQV's flags; no silver
// tarot, parupunte or monster change here.
#include "ov003/btl/BattleRound.hpp"
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/btl/BattleCallFriend.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/global/Global.hpp"


static int s_roundEndCount;

THUMB void btl::BattleRound::initialize()
{
    BattleActorManager2::getSingleton()->selectActor();
    BattleActorManager2::getSingleton()->setActorOrder(0);
    BattleActorManager2::getSingleton()->setActorAction();
    BattleActorManager2::getSingleton()->setActorOrder(1);
    countBattleTurn_ = BattleActorManager2::getSingleton()->getActorCount();
    for (int i = 0; i < countBattleTurn_; i++) {
        battleTurn_[i].setBattleActor2(BattleActorManager2::getSingleton()->getBattleActor(i));
    }
    currentBattleTurn_ = 0;
    BattleActorManager2::getSingleton()->execStartOfRound();
    turnEndFlag_ = 0;
    secondPass_ = 0;
    state_ = 0;
}

THUMB void btl::BattleRound::terminate()
{
    BattleActorManager2::getSingleton()->execEndOfRound();
    BattleActorManager2::getSingleton()->retireActor();
    status::PartyStatus::execOfRoundInCarriage();
}

THUMB int btl::BattleRound::isEnd()
{
    if (state_ == 0) {
        if (!g_DqvCallFriendManager.execute()) {
            state_ = 1;
        }
    }
    else if (state_ == 1) {
        battleTurn_[currentBattleTurn_].execute();
        if (isTurnEnd()) {
            state_ = 2;
        }
    }
    else if (state_ == 2) {
        if (BattleActorManager2::getSingleton()->isBattleEnd(0)) {
            state_ = 3;
        }
        else {
            if (!roundEnd_.execute()) {
                state_ = 3;
                s_roundEndCount = 0;
            }
            s_roundEndCount++;
        }
    }
    else if (state_ == 3) {
        return 1;
    }
    return 0;
}

THUMB int btl::BattleRound::isTurnEnd()
{
    turnEndFlag_ = 0;
    if (battleTurn_[currentBattleTurn_].isEnd()) {
        turnEndFlag_ = 1;
        for (int i = 0; i < countBattleTurn_; i++) {
            if (i != currentBattleTurn_ && battleTurn_[i].battleActor_
                && battleTurn_[i].battleActor_->characterStatus_->haveStatusInfo_.isDeath()) {
                battleTurn_[i].setBattleActor2(NULL);
            }
        }
        if (status::BaseAction::timeReverseFlag_) {
            return 1;
        }
        if (status::BaseActionStatus::execCallFriend_) {
            status::BaseActionStatus::execCallFriend_ = 0;
            if (status::getCallMonsterCount()) {
                add(status::getCallMonsterStatus(0));
            }
        }
        if (status::BaseActionStatus::kingSlimeFlag_) {
            status::BaseActionStatus::kingSlimeFlag_ = 0;
            int count = g_monster.getCount();
            for (int i = 0; i < count; i++) {
                if (g_monster.getMonsterStatus(i)->characterIndex_ == 0x6b) {
                    add(g_monster.getMonsterStatus(i));
                    break;
                }
            }
        }
        if (execMeganteRing()) {
            currentBattleTurn_++;
            return 0;
        }
        if (execMegazaruRing()) {
            currentBattleTurn_++;
            return 0;
        }
        if (BattleActorManager2::getSingleton()->isBattleEnd(0)) {
            return 1;
        }
        if (!status::PartyStatus::unkfunc_dqv_02034184()) {
            return 0;
        }
        if (g_Global.fightStadiumFlag_ && g_monster.getBattleCount() <= 1) {
            return 1;
        }
        if (battleTurn_[currentBattleTurn_].battleActor_
            && battleTurn_[currentBattleTurn_].battleActor_->characterStatus_->haveBattleStatus_.isMultiAction()) {
            battleTurn_[currentBattleTurn_].battleActor_->characterStatus_->haveBattleStatus_.setMultiAction();
            battleTurn_[currentBattleTurn_].battleActor_->characterStatus_->haveBattleStatus_.multiExecCount_++;
            if (battleTurn_[currentBattleTurn_].battleActor_->characterStatus_->haveBattleStatus_.multiExecCount_ < 2) {
                if (battleTurn_[currentBattleTurn_].battleActor_->isActionEnable()) {
                    battleTurn_[currentBattleTurn_].reattack();
                    return 0;
                }
            }
            else {
                battleTurn_[currentBattleTurn_].battleActor_->characterStatus_->haveBattleStatus_.multiExecCount_ = 0;
            }
        }
        do {
            do {
                currentBattleTurn_++;
                if (currentBattleTurn_ >= countBattleTurn_) {
                    if (!selectAgain()) {
                        return 1;
                    }
                    return 0;
                }
            } while (!battleTurn_[currentBattleTurn_].battleActor_);
            if (currentBattleTurn_ == countBattleTurn_ - 1) {
                battleTurn_[currentBattleTurn_].battleActor_->characterStatus_->haveStatusInfo_.setLastActor(true);
            }
        } while ((battleTurn_[currentBattleTurn_].battleActor_->characterStatus_->characterType_ == 0
                  && status::PartyStatus::isInsideCarriageForPlayerIndex(battleTurn_[currentBattleTurn_].battleActor_->characterStatus_->haveStatusInfo_.haveStatus_.playerIndex_))
                 || !battleTurn_[currentBattleTurn_].battleActor_->isActionEnable());
    }
    return 0;
}

THUMB int btl::BattleRound::getTurnEndFlag()
{
    return turnEndFlag_;
}

THUMB int btl::BattleRound::selectAgain()
{
    if (secondPass_) {
        return 0;
    }
    secondPass_ = 1;
    BattleActorManager2::getSingleton()->setupExplodeActors();
    countBattleTurn_ = BattleActorManager2::getSingleton()->getActorCount();
    for (int i = 0; i < countBattleTurn_; i++) {
        battleTurn_[i].setBattleActor2(BattleActorManager2::getSingleton()->getBattleActor(i));
    }
    currentBattleTurn_ = 0;
    if (countBattleTurn_ != 0) {
        return 1;
    }
    return 0;
}

THUMB btl::BattleActor2* btl::BattleRound::add(status::CharacterStatus* chara)
{
    for (int i = countBattleTurn_ - 1; i > currentBattleTurn_; i--) {
        battleTurn_[i + 1] = battleTurn_[i];
    }
    BattleActor2* actor = BattleActorManager2::getSingleton()->add(chara);
    battleTurn_[currentBattleTurn_ + 1].setBattleActor2(actor);
    countBattleTurn_++;
    return actor;
}

THUMB int btl::BattleRound::execMeganteRing()
{
    if (g_monster.getAliveCount() == 0) {
        return 0;
    }
    if (status::HaveStatusInfo::isGlbMeganteRing()) {
        status::g_Party.setPlayerMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            status::PlayerStatus* player = status::g_Party.getPlayerStatus(i);
            if (player->haveStatusInfo_.unkfunc_dqv_02010318()) {
                player->haveStatusInfo_.unkfunc_dqv_020102ec(false);
                player->haveStatusInfo_.setStatusChangeRelease(false);
                BattleActor2* actor = add(player);
                player->haveBattleStatus_.setActionIndex(0x1ec);
                actor->meganteRing();
                return 1;
            }
        }
    }
    return 0;
}

THUMB int btl::BattleRound::execMegazaruRing()
{
    if (status::HaveStatusInfo::unkfunc_dqv_02010380()) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            status::PlayerStatus* player = status::g_Party.getPlayerStatus(i);
            if (player->haveStatusInfo_.unkfunc_dqv_02010260()) {
                player->haveStatusInfo_.unkfunc_dqv_02010234(false);
                player->haveStatusInfo_.setStatusChangeRelease(false);
                BattleActor2* actor = add(player);
                player->haveStatusInfo_.setHp(0);
                actor->megazaruRing();
                status::HaveStatusInfo* info = &player->haveStatusInfo_;
                int itemCount = info->haveItem_.getCount();
                for (int j = 0; j < itemCount; j++) {
                    if (info->haveItem_.getItem(j) == 0xb8) {
                        info->execThrow(j);
                        break;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
