// Dragon Quest V: script commands of main for battles (0x02034AAC-0x02034F7C,
// Thumb; DQV's own): a battle by script with the flags its end sets
// (DqvBattleEndFlag), encounters on and off, checks of the battle's round and
// turn, the battle's end, the party's order and members in battle, monsters
// that change, animate or join, and three command objects for the battle's
// messages and effects. Named by address (cmd_dqv_<address>) but for DQIV's
// cmd_set_encount_disable, cmd_set_encount_stage_disable and
// cmd_check_member_type.
#pragma ipa file
#pragma thumb on
#include "main/Commands/CommonCommand.hpp"
#include "main/Commands/DqvBattleEndFlag.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/encount/Encount.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/btl/BattleEffectManager.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/btl/BattleRoot.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"

// DQV: one message in the battle's window
struct DqvBattleMessageCommand : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

// DQV: one message of eight parts in the battle's window
struct DqvBattleMessage8Command : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

// DQV: a battle effect on a monster
struct DqvBattleEffectCommand : ScriptCommand {
    int effect_;                                // 0x04  the effect's unit (negative: none)

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

THUMB int cmd_dqv_02034aac(int* param)
{
    if (param[0] == 0) {
        encount::Encount::getSingleton()->forceBrew(param[1]);
    } else if (param[0] == 1) {
        encount::Encount::getSingleton()->forceEventBrew(param[1]);
    }
    data_020d4950.set(param[2], param[3], 0);
    data_020d4950.set(param[4], param[5], 1);
    return 1;
}

THUMB int cmd_dqv_02034af0(int* param)
{
    if (param[0] == 0) {
        encount::Encount::getSingleton()->forceBrew(param[1]);
    } else if (param[0] == 1) {
        encount::Encount::getSingleton()->forceEventBrew(param[1]);
    }
    ScriptSystem::getSingleton()->executeEnable_ = 0;
    return 1;
}

THUMB int cmd_dqv_02034b28(int* param)
{
    if (param[0] == 0) {
        encount::Encount::getSingleton()->forceBrew(param[1]);
    } else if (param[0] == 1) {
        encount::Encount::getSingleton()->forceEventBrew(param[1]);
    }
    data_020d4950.set(param[2], param[3], 0);
    ScriptSystem::getSingleton()->executeEnable_ = 0;
    return 1;
}

THUMB int cmd_dqv_02034b70()
{
    status::g_BattleResult.setDisablePlayerDemolition(1);
    return 1;
}

THUMB int cmd_set_encount_disable(int* param)
{
    int flag = param[0] == 0 ? 1 : 0;
    encount::Encount::getSingleton()->enable_ = flag;
    return 1;
}

THUMB int cmd_set_encount_stage_disable(int* param)
{
    g_Stage.setEncount(param[0] == 0 ? 1 : 0);
    return 1;
}

THUMB int cmd_dqv_02034bb8(int* param)
{
    unsigned int turn = status::g_BattleResult.battleTurnCount_;
    if (param[1] == 0) {
        if ((unsigned int)param[0] < turn) {
            return 1;
        }
        return 0;
    }
    if ((unsigned int)param[0] >= turn) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_02034be0(int* param)
{
    switch (param[0]) {
    case 0:
        if (btl::BattleRoot::getSingleton()->isRoundEndTask()) {
            return 1;
        }
        break;
    case 1:
        if (btl::BattleRoot::getSingleton()->isRoundAfterCommand()) {
            return 1;
        }
        break;
    case 2:
        if (btl::BattleRoot::getSingleton()->isPrevEncount()) {
            return 1;
        }
        break;
    case 3:
        if (btl::BattleRoot::getSingleton()->isPrevFirstAttack()) {
            return 1;
        }
        break;
    }
    return 0;
}

THUMB int cmd_dqv_02034c40(int* param)
{
    int enable = param[0];
    btl::BattleRoot::getSingleton()->enable_ = enable;
    return 1;
}

THUMB int cmd_dqv_02034c54(int* param)
{
    status::g_Party.add(param[0], 1);
    return 1;
}

THUMB int cmd_dqv_02034c6c(int* param)
{
    int order[4] = {-1, -1, -1, -1};
    if (param[0] != 4) {
        order[0] = param[0];
    }
    if (param[1] != 4) {
        order[1] = param[1];
    }
    if (param[2] != 4) {
        order[2] = param[2];
    }
    if (param[3] != 4) {
        order[3] = param[3];
    }
    status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    return 1;
}

THUMB int cmd_dqv_02034cbc(int* param)
{
    btl::BattleRoot::getSingleton()->setExitTask();
    switch (param[0]) {
    case 0:
        status::g_BattleResult.playerVictory_ = 1;
        status::g_BattleResult.playerDemolition_ = 0;
        status::g_BattleResult.playerFirstAttack_ = 0;
        break;
    case 1:
        status::g_BattleResult.playerVictory_ = 0;
        status::g_BattleResult.playerDemolition_ = 1;
        status::g_BattleResult.playerFirstAttack_ = 1;
        break;
    }
    return 1;
}

THUMB int cmd_check_member_type(int* param)
{
    return btl::BattleRoot::getSingleton()->findItemUser(param[0]);
}

THUMB int cmd_dqv_02034d08(int* param)
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (param[0] == status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_) {
            int index = param[1];
            status::g_Party.getPlayerStatus(i)->haveBattleStatus_.index_ = index;
            status::g_Party.getPlayerStatus(i)->haveBattleStatus_.setupMonster();
            status::g_Party.getPlayerStatus(i)->haveBattleStatus_.multi_ = 0;
        }
    }
    return 1;
}

THUMB int cmd_dqv_02034d7c(int* param)
{
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        if (param[0] == g_monster.getMonsterStatus(i)->characterIndex_) {
            g_monster.getMonsterStatus(i)->unkfunc_dqv_02129d80(param[1]);
            break;
        }
    }
    return 1;
}

THUMB int cmd_dqv_02034dc4(int* param)
{
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        if (param[0] == g_monster.getMonsterStatus(i)->characterIndex_) {
            status::MonsterStatus* monster = g_monster.getMonsterStatus(i);
            btl::BattleMonsterDraw2::getSingleton()->startAnimationWithLoop(monster->haveStatusInfo_.drawCtrlId_, param[1], param[2]);
            break;
        }
    }
    return 1;
}

THUMB int cmd_dqv_02034e18(int* param)
{
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        if (param[0] == g_monster.getMonsterStatus(i)->characterIndex_) {
            g_monster.getMonsterStatus(i);
            break;
        }
    }
    return 1;
}

THUMB int cmd_dqv_02034e58(int* param)
{
    if (param[0] != 0) {
        btl::BattleActorManager2::getSingleton()->eventType_ = btl::BattleActorManager2::Velorinman;
    } else {
        btl::BattleActorManager2::getSingleton()->eventType_ = btl::BattleActorManager2::EventNone;
    }
    return 1;
}

THUMB void DqvBattleMessageCommand::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setExecuteMessage();
    btl::BattleMessage::setMessage(param[0], 0, 0, 0);
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::disableAutoFeed();
}

THUMB void DqvBattleMessageCommand::execute()
{
}

THUMB int DqvBattleMessageCommand::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend() != 0) {
        return 1;
    } else {
        return 0;
    }
}

THUMB void DqvBattleMessage8Command::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setExecuteMessage();
    btl::BattleMessage::setMessage8(param[0], param[1], param[2], param[3], param[4], param[5], param[6], param[7]);
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::disableAutoFeed();
}

THUMB void DqvBattleMessage8Command::execute()
{
}

THUMB int DqvBattleMessage8Command::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend() != 0) {
        return 1;
    } else {
        return 0;
    }
}

THUMB void DqvBattleEffectCommand::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    effect_ = btl::BattleEffectManager::getSingleton()->setupEffect(param[1]);
    if (effect_ >= 0) {
        btl::BattleEffectManager::getSingleton()->setSpecialTarget(effect_, param[0], 1);
    }
}

THUMB void DqvBattleEffectCommand::execute()
{
}

THUMB int DqvBattleEffectCommand::isEnd()
{
    if (effect_ < 0) {
        return 1;
    }
    if (btl::BattleEffectManager::getSingleton()->isEnd()) {
        return 1;
    }
    return 0;
}

DqvBattleMessageCommand data_020d491c;
DqvBattleMessage8Command data_020d4920;
DqvBattleEffectCommand data_020d4924;
