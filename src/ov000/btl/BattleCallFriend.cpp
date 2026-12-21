// Dragon Quest V only (names ours): a called friend joins the battle, see
// include/ov003/btl/BattleCallFriend.hpp.
#pragma ipa file
#include "ov003/btl/BattleCallFriend.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/dss/Random.hpp"
#include "main/encount/Encount.hpp"
#include "main/status/BaseAction.hpp"
#include "main/text/TextAPI.hpp"

THUMB void btl::DqvCallFriendTask::setup()
{
    int group = status::BaseAction::getCallFriendGroup();
    int monster = status::BaseAction::getCallFriendMonster();
    if (!BattleMonsterDraw2::getSingleton()->isCallFriend(monster)) {
        status::BaseAction::setCallFriend(0, 0, 0);
        return;
    }
    int found = 0;
    if (!g_monster.getMonsterCountInGroupExist(0)) {
        group = 0;
        found = 1;
    }
    else if (!g_monster.getMonsterCountInGroupExist(1)) {
        group = 1;
        found = 1;
    }
    else if (!g_monster.getMonsterCountInGroupExist(2)) {
        group = 2;
        found = 1;
    }
    else if (!g_monster.getMonsterCountInGroupExist(3)) {
        group = 3;
        found = 1;
    }
    if (found) {
        status::BaseAction::setCallFriend(0, 0, 0);
        int index = g_monster.add(group, monster, 0);
        unsigned short hpMax = g_monster.getMonsterStatus(index)->haveStatusInfo_.getHpMax();
        unsigned short hp = hpMax * (unsigned short)(dssrand::rand(25) + 76) / 100;
        if (hp == 0) {
            hp = 1;
        }
        g_monster.getMonsterStatus(index)->haveStatusInfo_.setHp(hp);
        int ctrlId = g_monster.getMonsterStatus(index)->haveStatusInfo_.drawCtrlId_;
        BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0x20);
        if (g_monster.getMonsterCountDeadOrAlive(monster) == 1 && !encount::Encount::getSingleton()->getMonsterCountName(monster)) {
            TextAPI::setMACRO0(0x12, 0x60000000, monster);
        }
        else {
            TextAPI::setMACRO0(0x12, 0x60000000, monster, g_monster.getMonsterStatus(index)->sortIndex_);
        }
        BattleMessage::setMessage(0xc3a14, 0, 0, 0);
        BattleAutoFeed::setCursor();
        BattleAutoFeed::setMessage();
    }
}

THUMB void btl::DqvCallFriendTask::cleanup() {}

THUMB bool btl::DqvCallFriendTask::isEnd()
{
    return BattleAutoFeed::isEndResultMessage();
}

THUMB void btl::DqvCallFriendManager::setupTasks()
{
    if (status::BaseAction::isCallFriend()) {
        resister(0, &task_);
    }
}

THUMB void btl::DqvCallFriendManager::cleanupTasks() {}

btl::DqvCallFriendManager btl::g_DqvCallFriendManager;
