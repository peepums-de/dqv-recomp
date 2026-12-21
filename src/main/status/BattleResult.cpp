// Dragon Quest V: from DQIV-DECOMP's src/main/status/BattleResult.cpp, changed to DQV's
#include "main/status/BattleResult.hpp"
#include "main/data/LevelData.hpp"

status::BattleResult status::g_BattleResult;


THUMB status::BattleResult::BattleResult()
{
}


THUMB status::BattleResult::~BattleResult()

{
  return;
}

// DQV: no monster numbers kept (the book's data gives them)
THUMB void status::BattleResult::initialize() {
    for (int i = 0; i < 202; i++) {
        this->result_[i].monsterCount_ = 0;
        this->result_[i].itemCount_ = 0;
        this->result_[i].level_ = 0;
        setEncount(i, 0);
    }

    this->playerVictory_ = 0;
    this->playerDemolition_ = 0;
    this->playerDemolitionMessage_ = 2;
    this->disablePlayerDemolition_ = 0;
    this->battleExecute_ = 0;
    this->playerFirstAttack_ = 0;
    this->monsterFirstAttack_ = 2;
    this->unk_4f8 = 2;
    this->battleTurnCount_ = 0;
}

THUMB void status::BattleResult::addMonsterCount(unsigned int monsterIndex)
{
    this->result_[monsterIndex].monsterCount_ = this->result_[monsterIndex].monsterCount_ + 1;
    this->result_[monsterIndex].monsterCount_ = BaseStatus::getClampValue2(this->result_[monsterIndex].monsterCount_, 0, 999);
    return;
}

THUMB void status::BattleResult::addItemCount(unsigned int monsterIndex) {
    this->result_[monsterIndex].itemCount_++;
    this->result_[monsterIndex].itemCount_ = BaseStatus::getClampValue2(
        this->result_[monsterIndex].itemCount_,
        0,
        999
    );
    return;
}

// DQV: from the monsters' data
THUMB unsigned int status::BattleResult::getMaxExp(unsigned int monsterIndex) {
    return MonsterLevelData::get(getMonsterNo(monsterIndex))->exp;
}

THUMB unsigned int status::BattleResult::getMaxGold(unsigned int monsterIndex)
{
    return MonsterLevelData::get(getMonsterNo(monsterIndex))->gold;
}

THUMB void status::BattleResult::regenesisLevel(unsigned int monsterIndex, unsigned char level)
{
    if (this->result_[monsterIndex].level_ == 0) {
        this->result_[monsterIndex].level_ = level;
        this->result_[monsterIndex].level_ = BaseStatus::getClampValue(this->result_[monsterIndex].level_, 1, 99);
        return;
    }
    return;
}

THUMB void status::BattleResult::setEncount(unsigned int monsterIndex, int flag)
{
    if (flag == 1) {
        this->encountFlag_.flag_[monsterIndex >> 5].flag_ =
            this->encountFlag_.flag_[monsterIndex >> 5].flag_ | 1 << (monsterIndex & 0x1f);
        return;
    }
    else {
        this->encountFlag_.flag_[monsterIndex >> 5].flag_ =
            this->encountFlag_.flag_[monsterIndex >> 5].flag_ & ~(1 << (monsterIndex & 0x1f));
        return;
    }
    return;
}


THUMB bool status::BattleResult::isEncount(unsigned int monsterIndex)
{
    unsigned int bit = monsterIndex & 0x1f;
    unsigned int mask = 1 << bit;
    unsigned int flag = this->encountFlag_.flag_[monsterIndex >> 5].flag_;
    return (flag & mask);
}

THUMB int status::BattleResult::getEncountCount()
{
    int result = 0;
    for (unsigned int i = 0; i < 210; i++) {  // DQV: still DQIV's 210
        unsigned int bit = i & 0x1f;
        unsigned int mask = 1 << bit;
        unsigned int flag = this->encountFlag_.flag_[i >> 5].flag_;
        int found = (flag & mask) != 0;
        if (found == 1) {
            result++;
        }
    }
    return result;
}

THUMB unsigned int status::BattleResult::getExpTotal(unsigned int monsterIndex) {
    return getMaxExp(monsterIndex) * this->result_[monsterIndex].monsterCount_;
}

THUMB unsigned int status::BattleResult::getGoldTotal(unsigned int monsterIndex)
{
    return getMaxGold(monsterIndex) * this->result_[monsterIndex].monsterCount_;
}

// DQV: the item it drops, shown once one has dropped or after more than 10 kills (-1: not yet)
THUMB int status::BattleResult::getItemIndex(unsigned int monsterIndex) {
    int item = -1;
    int no = getMonsterNo(monsterIndex);
    if (no == -1) {
        return 0;
    }
    if (this->result_[monsterIndex].itemCount_ == 0) {
        if (this->result_[monsterIndex].monsterCount_ > 10) {
            item = MonsterLevelData::get(no)->item;
        }
    } else {
        item = MonsterLevelData::get(no)->item;
    }
    return item;
}

// DQV: the book entry's monster (the book's record 0 is none)
THUMB int status::BattleResult::getMonsterNo(unsigned int monsterIndex)
{
    return BookData::get(monsterIndex + 1)->monsterNo;
}

THUMB int status::BattleResult::getBookUnk02(unsigned int monsterIndex)
{
    return BookData::get(monsterIndex + 1)->unk02;
}

// DQV: the book entry of a monster (-1: none)
THUMB int status::BattleResult::findMonster(int monsterNo)
{
    unsigned int count = BookData::s_table.count_;
    for (unsigned int i = 0; i < count; i++) {
        if (monsterNo == BookData::get(i)->monsterNo) {
            return i - 1;
        }
    }
    return -1;
}

THUMB void status::BattleResult::setDisablePlayerDemolition(int flag) {
    this->disablePlayerDemolition_ = flag;
    return;
}

THUMB int status::BattleResult::isDisablePlayerDemolition()
{
    return this->disablePlayerDemolition_;
}
