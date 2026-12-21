// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleRootTask.cpp, changed to DQV's
// DQV: the tasks are DqvTasks run by a DqvTaskSwitcher (setNext, suspend and
// resume in place of DQIV's setNextTask, setNextTaskWithSleep and wakeup).
// The battle's end gives the party's EXP in a step of its own and has one
// more step after the spoils; the arena's messages are battle messages; the
// crusing and event tasks are gone.
#include "main/btl/BattleExecLevelup.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/dss/Pad.hpp"
#include "ov003/btl/BattleRootTask.hpp"
#include "ov003/btl/BattleRoot.hpp"
#include "ov003/btl/BattleRound.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleExecVictory.hpp"
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/status/MonsterParty.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"
#include "ov015/btl/BattleMenu.hpp"

static int endTaskIndex;
static int levelupBgmCount;
static int partyDemolition;     // DQV: the party fell in the round (RoundTask)
static int timeReverseBgm;      // DQV

THUMB void btl::EncountTask::start()
{
}

THUMB void btl::EncountTask::end()
{
}

THUMB void btl::EncountTask::update()
{
    if (!g_BattleExecEncount.execute()) {
        g_BattleTaskSwitcher.setNext(2);
    }
}

THUMB void btl::FirstAttackTask::start()
{
}

THUMB void btl::FirstAttackTask::end()
{
}

THUMB void btl::FirstAttackTask::update()
{
    if (!g_BattleExecFirstAttack.execute()) {
        g_BattleTaskSwitcher.setNext(1);
    }
}

THUMB void btl::StatusTask::start()
{
}

THUMB void btl::StatusTask::end()
{
}

THUMB void btl::StatusTask::update()
{
    if (!g_BattleExecStatus.execute()) {
        if (status::PartyStatus::getAliveCountOutsideCarriagePlayerOnly() == 0) {
            g_BattleTaskSwitcher.suspend(9);
            g_BattleTaskSwitcher.suspend(4);
            return;
        }
        if (BattleActorManager2::getSingleton()->getFirstAttack() == 2) {
            g_BattleTaskSwitcher.setNext(0x11);
            return;
        }
        BattleActorManager2::getSingleton()->getFirstAttack();
        g_BattleTaskSwitcher.setNext(3);
    }
}

THUMB void btl::FirstReorderTask::start()
{
}

THUMB void btl::FirstReorderTask::end()
{
}

THUMB void btl::FirstReorderTask::update()
{
    if (status::PartyStatus::getAliveCountOutsideCarriagePlayerOnly() == 0) {
        g_BattleTaskSwitcher.suspend(9);
        return;
    }
    g_BattleTaskSwitcher.setNext(4);
}

THUMB void btl::CommandTask::start()
{
    if (!status::PartyStatus::isPartyActionEnable()) {
        g_BattleTaskSwitcher.setNext(4);
        return;
    }
    if (status::PartyStatus::unkfunc_dqv_02033c24()) {
        g_BattleTaskSwitcher.setNext(4);
        return;
    }
    if (status::PartyStatus::unkfunc_dqv_02033c78()) {
        if (!status::PartyStatus::unkfunc_dqv_02033cc4()) {
            g_BattleTaskSwitcher.setNext(4);
            return;
        }
        MenuAPI::openBattleMenu();
        return;
    }
    if (!g_Global.fightStadiumFlag_) {
        MenuAPI::openBattleMenu();
    }
}

THUMB void btl::CommandTask::end()
{
}

THUMB void btl::CommandTask::update()
{
    if (status::PartyStatus::unkfunc_dqv_02034184() == 0) {
        g_BattleTaskSwitcher.suspend(9);
        return;
    }
    if (!status::PartyStatus::isPartyActionEnable()) {
        g_BattleTaskSwitcher.setNext(4);
        return;
    }
    if (MenuAPI::isFinishMenu()) {
        if (BattleActorManager2::getSingleton()->escape_) {
            g_BattleTaskSwitcher.setNext(0xf);
        } else {
            g_BattleTaskSwitcher.setNext(4);
        }
    }
    if (g_Global.fightStadiumFlag_) {
        g_BattleTaskSwitcher.setNext(4);
    }
}

THUMB void btl::RoundTask::start()
{
    if (!g_Global.fightStadiumFlag_ || !g_Global.unk_18) {
        battleRound_.initialize();
    }
    if (!g_Global.fightStadiumFlag_) {
        MenuAPI::openBattleStadiumAbort();
    }
    if (status::PartyStatus::unkfunc_dqv_02034184() == 0) {
        g_BattleTaskSwitcher.suspend(9);
    }
    waitFlag_ = 0;
}

THUMB void btl::RoundTask::end()
{
    if (!g_Global.fightStadiumFlag_ || !g_Global.unk_18) {
        battleRound_.terminate();
    }
    MenuAPI::closeBattleStadiumAbort();
}

THUMB void btl::RoundTask::update()
{
    if (g_Global.fightStadiumFlag_) {
        if (dss::g_Pad.edge() & 2) {
            waitFlag_ = 1;
        } else {
            g_Global.unk_18 = 0;
        }
    }
    partyDemolition = 0;
    if (battleRound_.isEnd()) {
        partyDemolition = 0;
        g_BattleTaskSwitcher.setNext(5);
    }
    if (battleRound_.getTurnEndFlag()) {
        if (status::BaseAction::timeReverseFlag_) {
            status::BaseAction::timeReverseFlag_ = 0;
            g_BattleTaskSwitcher.setNext(0xd);
            return;
        }
        if (waitFlag_) {
            g_BattleTaskSwitcher.suspend(0x13);
            g_Global.unk_18 = 1;
            waitFlag_ = 0;
            return;
        }
        if (status::PartyStatus::isDemolition()) {
            if (status::HaveStatusInfo::isGlbMeganteRing() && status::HaveStatusInfo::unkfunc_dqv_02010380()) {
                return;
            }
            if (status::HaveStatusInfo::unkfunc_dqv_02010380()) {
                return;
            }
            partyDemolition = 1;
            g_BattleTaskSwitcher.setNext(5);
            return;
        }
        if (status::PartyStatus::unkfunc_dqv_02034184() == 0) {
            if (status::HaveStatusInfo::isGlbMeganteRing()) {
                if (g_monster.getAliveCount() != 0) {
                    return;
                }
                status::HaveStatusInfo::setGlbMeganteRing(false);
            }
            if (status::HaveStatusInfo::unkfunc_dqv_02010380()) {
                return;
            }
            g_BattleTaskSwitcher.suspend(9);
        }
    }
}

THUMB void btl::RoundEndTask::start()
{
}

THUMB void btl::RoundEndTask::end()
{
}

THUMB void btl::RoundEndTask::update()
{
    if (g_Global.fightStadiumFlag_) {
        if (g_monster.getBattleCount() <= 1) {
            g_BattleTaskSwitcher.setNext(0x15);
            return;
        }
        if (status::g_BattleResult.battleTurnCount_ >= 10) {
            g_BattleTaskSwitcher.setNext(0x14);
            return;
        }
    }
    if (BattleActorManager2::getSingleton()->isBattleEnd(partyDemolition)) {
        gBattleMenuSub_HISTORY.update_ = 0;
        if (status::g_BattleResult.playerDemolition_) {
            if (status::g_BattleResult.isDisablePlayerDemolition()) {
                g_BattleTaskSwitcher.setNext(7);
                return;
            }
            g_BattleTaskSwitcher.setNext(0xa);
            return;
        }
        g_BattleTaskSwitcher.setNext(6);
        if (g_Global.fightStadiumFlag_) {
            g_BattleTaskSwitcher.setNext(7);
        }
    } else if (status::PartyStatus::isPartyActionEnable()) {
        g_BattleTaskSwitcher.setNext(3);
    } else {
        g_BattleTaskSwitcher.setNext(4);
    }
}

THUMB void btl::BattleEndTask::start()
{
    SoundManager::battleStop();
    SoundManager::playSe(0x199, 0);
    BattleActorManager2::getSingleton()->execEndOfBattle();
    int escapeCount = BattleActorManager2::getSingleton()->getMonsterEscapeCount();
    int deathCount = BattleActorManager2::getSingleton()->getMonsterDeathCount();
    if (BattleActorManager2::getSingleton()->getMonsterDisappearCount() != 0 && deathCount == 0) {
        endTaskIndex = 9;
        return;
    }
    if (escapeCount != 0 && deathCount == 0) {
        endTaskIndex = 0;
        return;
    }
    endTaskIndex = 1;
}

THUMB void btl::BattleEndTask::end()
{
    endTaskIndex = 0;
}

THUMB void btl::BattleEndTask::update()
{
    if (endTaskIndex == 0 && !g_BattleExecMonsterEscape.execute()) {
        g_BattleExecMonsterEscape.terminate();
        g_BattleTaskSwitcher.setNext(7);
    }
    if (endTaskIndex == 9 && !g_BattleExecMonsterDisappear.execute()) {
        g_BattleExecMonsterDisappear.terminate();
        g_BattleTaskSwitcher.setNext(7);
    }
    if (endTaskIndex == 1 && !g_BattleExecDefeatMonster.execute()) {
        g_BattleExecDefeatMonster.terminate();
        endTaskIndex = 8;
        if (status::g_Party.getBattleExp()) {
            status::PartyStatus::reflectBattleExp();
            endTaskIndex = 2;
        }
        if (status::PartyStatus::unkfunc_dqv_02033c24()) {
            SoundManager::battleStop();
            endTaskIndex = 8;
        }
        if (status::PartyStatus::unkfunc_dqv_02033c78() && !status::PartyStatus::unkfunc_dqv_02033cc4()) {
            SoundManager::battleStop();
            endTaskIndex = 8;
        }
    }
    if (endTaskIndex == 2 && !g_BattleExecExp.execute()) {
        g_BattleExecExp.terminate();
        if (status::PartyStatus::getLevelupPlayer() != -1) {
            endTaskIndex = 3;
            levelupBgmCount = 0;
            SoundManager::restart_ = 1;
            SoundManager::playBgm(0x2a, 0);
        } else {
            endTaskIndex = 5;
        }
    }
    if (endTaskIndex == 3) {
        if (++levelupBgmCount == 180) {
            endTaskIndex = 4;
        }
    }
    if (endTaskIndex == 4 && !g_BattleExecLevelup.execute()) {
        g_BattleExecLevelup.terminate();
        if (status::PartyStatus::getLevelupPlayer() != -1) {
            endTaskIndex = 4;
        } else {
            endTaskIndex = 5;
        }
    }
    if (endTaskIndex == 5 && !g_BattleExecGold.execute()) {
        g_BattleExecGold.terminate();
        endTaskIndex = 6;
    }
    if (endTaskIndex == 6) {
        if (g_monster.getDropItem()) {
            if (!g_BattleExecItem.execute()) {
                g_BattleExecItem.terminate();
                if (BattleActorManager2::getSingleton()->isMonsterJoinable()) {
                    endTaskIndex = 7;
                } else {
                    endTaskIndex = 8;
                }
            }
        } else if (BattleActorManager2::getSingleton()->isMonsterJoinable()) {
            endTaskIndex = 7;
        } else {
            endTaskIndex = 8;
        }
    }
    if (endTaskIndex == 7 && !g_BattleExecMonsterJoin.execute()) {
        g_BattleExecMonsterJoin.terminate();
        endTaskIndex = 8;
    }
    if (endTaskIndex == 8) {
        endTaskIndex = 10;
        g_BattleTaskSwitcher.setNext(7);
    }
}

THUMB void btl::ExitTask::start()
{
}

THUMB void btl::ExitTask::end()
{
    if (status::g_BattleResult.playerVictory_) {
        data_0209d6cc.endBattle(false);
    } else if (status::g_BattleResult.playerDemolition_) {
        if (status::g_BattleResult.isDisablePlayerDemolition()) {
            data_0209d6cc.endBattle(false);
        } else {
            SoundManager::stopAll(0);
            data_0209d6cc.endBattle(true);
        }
    } else {
        data_0209d6cc.endBattle(false);
    }
    SoundManager::unk_04_ = 0;
}

THUMB void btl::ExitTask::update()
{
    g_BattleTaskSwitcher.setNext(8);
}

THUMB void btl::ExitWaitTask::start()
{
    BattleActorManager2::getSingleton()->setEscape(0);
}

THUMB void btl::ExitWaitTask::end()
{
}

THUMB void btl::ExitWaitTask::update()
{
}

THUMB void btl::PartyReorderTask::start()
{
}

THUMB void btl::PartyReorderTask::end()
{
}

THUMB void btl::PartyReorderTask::update()
{
    if (!g_BattleExecReorder.execute()) {
        g_BattleTaskSwitcher.resume();
        if (g_BattleTaskSwitcher.getId() == 3) {
            MenuAPI::openBattleMenu();
        }
    }
}

THUMB void btl::DemolitionTask::start()
{
    SoundManager::battleStop();
}

THUMB void btl::DemolitionTask::end()
{
}

THUMB void btl::DemolitionTask::update()
{
    if (!g_BattleExecDemolition.execute()) {
        g_BattleExecDemolition.terminate();
        g_BattleTaskSwitcher.setNext(7);
    }
}

THUMB void btl::TimeReverseTask::start()
{
    timeReverseBgm = SoundManager::bgmIndex_;
    SoundManager::battleStop();
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        int ctrlId = g_monster.getMonsterStatus(i)->haveStatusInfo_.drawCtrlId_;
        if (ctrlId != -1) {
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0, 0x1f);
        }
    }
    counter_ = 0;
}

THUMB void btl::TimeReverseTask::end()
{
    status::MonsterParty* monster = &g_monster;
    monster->clear();
    SoundManager::battlePlay(timeReverseBgm);
}

THUMB void btl::TimeReverseTask::update()
{
    if (++counter_ > 30) {
        g_BattleTaskSwitcher.setNext(0xe);
    }
}

THUMB void btl::TimeReverseEndTask::start()
{
}

THUMB void btl::TimeReverseEndTask::end()
{
    BattleRoot::getSingleton()->cleanupMonster();
    BattleRoot::getSingleton()->restore();
    BattleRoot::getSingleton()->setupMonster();
    BattleActorManager2::getSingleton()->initialize();
}

THUMB void btl::TimeReverseEndTask::update()
{
    g_BattleTaskSwitcher.setNext(0);
}

THUMB void btl::EscapeTask::start()
{
}

THUMB void btl::EscapeTask::end()
{
}

THUMB void btl::EscapeTask::update()
{
    if (!g_BattleExecEscape.execute()) {
        if (BattleActorManager2::getSingleton()->escapeSuccess_) {
            g_BattleTaskSwitcher.setNext(7);
        } else {
            g_BattleTaskSwitcher.setNext(4);
        }
    }
}

THUMB void btl::StadiumEndTask::start()
{
}

THUMB void btl::StadiumEndTask::end()
{
}

THUMB void btl::StadiumEndTask::update()
{
    if (messageCount_ == 0) {
        if (g_Global.unk_08) {
            BattleMessage::openBattleMessage();
            BattleMessage::setMessage8(0xc8f04, 0, 0, 0, 0, 0, 0, 0);
            messageCount_ += 3;
        } else {
            g_TownMenuMessage.openMessageForBATTLE();
            g_TownMenuMessage.addMessage(0xc8efa);
            g_TownMenuMessage.setMessageCursor(false);
            g_TownMenuMessage.setYesNo(1);
            messageCount_++;
        }
    } else if (messageCount_ == 1) {
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            BattleMessage::openBattleMessage();
            BattleMessage::setMessage8(0xc8efd, 0, 0, 0, 0, 0, 0, 0);
            messageCount_++;
            messageCount_++;
        } else if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            BattleMessage::openBattleMessage();
            BattleMessage::setMessage(0xc8f01, 0, 0, 0);
            messageCount_++;
        }
    } else if (messageCount_ == 2) {
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL
            || BattleAutoFeed::isEndMessage()) {
            g_TownMenuMessage.close();
            g_BattleTaskSwitcher.resume();
            g_BattleTaskSwitcher.setNext(g_BattleTaskSwitcher.getId());
            messageCount_ = 0;
            return;
        }
    } else if (messageCount_ == 3) {
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL
            || BattleAutoFeed::isEndMessage()) {
            g_TownMenuMessage.close();
            g_Global.fightStadiumResult_ = 4;
            battleRound_.terminate();
            g_BattleTaskSwitcher.resume();
            g_BattleTaskSwitcher.setNext(7);
            return;
        }
    }
    g_BattleTaskSwitcher.setNext(0x13);
}

THUMB void btl::StadiumDrawTask::start()
{
}

THUMB void btl::StadiumDrawTask::end()
{
}

THUMB void btl::StadiumDrawTask::update()
{
    if (messageCount_ == 0) {
        int betOnIndex = g_Global.betOnIndex_;
        int draw = 1;
        for (int i = 0; i < g_monster.getCount(); i++) {
            if (betOnIndex == g_monster.getMonsterStatus(i)->characterGroup_ && g_monster.getMonsterStatus(i)->isBattleEnable()) {
                draw = 0;
            }
        }

        int playerIndex = 0;
        status::g_Party.setBattleMode();
        for (int i = 0; i < status::g_Party.getCount(); i++) {
            if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
                playerIndex = status::g_Party.getPlayerIndex(i);
                break;
            }
        }

        g_TownMenuMessage.openMessageForBATTLE();
        TextAPI::setMACRO0(0xc, 0x50000000, playerIndex);
        if (draw) {
            g_Global.fightStadiumResult_ = 2;
            BattleMessage::openBattleMessage();
            BattleMessage::setMessage8(0xc8f09, 0xc8f0a, 0, 0, 0, 0, 0, 0);
        } else {
            g_Global.fightStadiumResult_ = 3;
            BattleMessage::openBattleMessage();
            BattleMessage::setMessage8(0xc8f09, 0xc8f0a, 0xc8f0b, 0, 0, 0, 0, 0);
        }
        messageCount_++;
    } else if (BattleAutoFeed::isEndMessage()) {
        g_BattleTaskSwitcher.setNext(7);
        return;
    }
    g_BattleTaskSwitcher.setNext(0x14);
}

THUMB void btl::StadiumResultTask::start()
{
}

THUMB void btl::StadiumResultTask::end()
{
}

THUMB void btl::StadiumResultTask::update()
{
    if (messageCount_ == 0) {
        data_020c3d30.reset();
        int betOnIndex = g_Global.betOnIndex_;
        int monsterID = g_Global.betMonsterID_;
        int monsterSymbol = g_Global.betMonsterSymbol_;
        int lose = 1;
        for (int i = 0; i < g_monster.getCount(); i++) {
            if (g_monster.getMonsterStatus(i)->isBattleEnable() && betOnIndex == g_monster.getMonsterStatus(i)->characterGroup_) {
                lose = 0;
            }
        }

        g_TownMenuMessage.openMessageForBATTLE();
        if (monsterSymbol != -1) {
            TextAPI::setMACRO0(3, 0x60000000, monsterID, monsterSymbol);
        } else {
            TextAPI::setMACRO0(3, 0x60000000, monsterID);
        }
        if (lose) {
            g_Global.fightStadiumResult_ = 2;
            BattleMessage::openBattleMessage();
            BattleMessage::setMessage8(0xc8ef6, 0, 0, 0, 0, 0, 0, 0);
        } else {
            BattleMessage::openBattleMessage();
            BattleMessage::setMessage8(0xc8eec, 0, 0, 0, 0, 0, 0, 0);
            g_Global.fightStadiumResult_ = 1;
        }
        messageCount_++;
    } else if (BattleAutoFeed::isEndMessage()) {
        g_BattleTaskSwitcher.setNext(7);
        return;
    }
    g_BattleTaskSwitcher.setNext(0x15);
}
