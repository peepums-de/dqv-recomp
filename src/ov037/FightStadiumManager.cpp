// Dragon Quest V: from DQIV-DECOMP's src/ov016/casino/FightStadiumManager.cpp, changed to DQV's
#include "ov016/casino/FightStadiumManager.hpp"
#include "main/dss/Random.hpp"
#include "main/encount/Encount.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/DqvUnk020efb2c.hpp"
#include "main/text/TextAPI.hpp"
#include "main/data/LevelData.hpp"

FightStadiumManager g_FightStadiumManager;

THUMB void FightStadiumManager::setup()
{
    for (int i = 0; i < MAX_GROUP_NUM; i++) {
        monster_[i] = 0;
        diameter_[i] = -1;
    }
    encount_ = 0;
    int index = dssrand::rand(getCardCount());
    int no = index + 1;
    encount_ = no + 0xbd;
    monster_[0] = StadiumCardData::get(no)->monster_[0];
    monster_[1] = StadiumCardData::get(no)->monster_[1];
    monster_[2] = StadiumCardData::get(no)->monster_[2];
    monster_[3] = StadiumCardData::get(no)->monster_[3];
    diameter_[0] = StadiumCardData::getOdds(no, 1) * 10 + dssrand::rand(3);
    diameter_[1] = StadiumCardData::getOdds(no, 2) * 10 + dssrand::rand(3);
    diameter_[2] = StadiumCardData::getOdds(no, 3) * 10 + dssrand::rand(3);
    diameter_[3] = StadiumCardData::getOdds(no, 0) * 10 + dssrand::rand(3);
    cardCount_ = 0;
    while (cardCount_ < MAX_GROUP_NUM && monster_[cardCount_] != 0) {
        cardCount_++;
    }
    for (int i = 0; i < MAX_GROUP_NUM; i++) {
        orderNumber_[i] = -1;
    }
    for (int i = 0; i < cardCount_; i++) {
        short count = 0;
        for (int j = 0; j < cardCount_; j++) {
            if (monster_[i] == monster_[j]) {
                count++;
                if (i > j) {
                    orderNumber_[i]++;
                }
            }
        }
        if (count > 1) {
            orderNumber_[i]++;
        }
    }
}

// how many cards the party's best level allows
THUMB int FightStadiumManager::getCardCount()
{
    int i;
    status::g_Party.setPlayerMode();
    int level = 0;
    for (i = 0; i < status::g_Party.getCount(); i++) {
        if (level < status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.level_) {
            level = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.level_;
        }
    }
    unsigned int count = StadiumCardData::s_table.count_;
    for (i = 1; i < count; i++) {
        if (level < StadiumCardData::get(i)->level_) {
            return i - 1;
        }
    }
    return count - 1;
}

THUMB int FightStadiumManager::getMonsterID(int index)
{
    return monster_[index];
}

THUMB int FightStadiumManager::getOrderCount(int index)
{
    return orderNumber_[index];
}

THUMB int FightStadiumManager::getDiameter(int index)
{
    return diameter_[index];
}

THUMB void FightStadiumManager::setMonsterMacro()
{
    int index = g_Global.betOnIndex_;
    if (orderNumber_[index] != -1) {
        int orderCount = getOrderCount(index);
        TextAPI::setMACRO0(3, 0x60000000, getMonsterID(index), orderCount);
    } else {
        TextAPI::setMACRO0(3, 0x60000000, getMonsterID(index));
    }
}

THUMB void FightStadiumManager::battleStart()
{
    g_Stage.setBtlMapName("btlmd1");
    encount::Encount::getSingleton()->tile_.level_ = 99;
    g_Global.fightStadiumResult_ = 1;
    g_Global.fightStadiumFlag_ = 1;
    encount::Encount::getSingleton()->forceEventBrew(encount_);
}
