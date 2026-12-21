// Dragon Quest V: from DQIV-DECOMP's src/main/status/HaveStatus.cpp, reworked as DQV has it
#include "main/status/HaveStatus.hpp"
#include "main/status/MemberStore.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"

extern "C" LevelEntry* func_02030d04(int chara, int level);  // a character's level table entry

extern "C" void _ZN6status10BaseStatus14getClampValue2Ettt();
extern "C" void _ZN6status10BaseStatusC1Ev();
extern "C" void _ZN6status10BaseStatusD1Ev();

int status::HaveStatus::unk_flag_;
status::BaseStatus status::HaveStatus::diffStatus_;

THUMB status::HaveStatus::HaveStatus() {
}

THUMB status::HaveStatus::~HaveStatus() {
}

THUMB void status::HaveStatus::setup(unsigned short playerIndex, int isPlayer) {
    if (isPlayer == 1) {
        setupPlayer(playerIndex);
        return;
    }
    setupMonster(playerIndex, true);
}

// DQV: from the member's saved record
THUMB void status::HaveStatus::setupPlayer(unsigned short index) {
    MemberStore* rec = &g_MemberStore[index];
    this->playerIndex_ = index;
    this->charaIndex_ = rec->charaIndex_;
    this->baseStatus_.strength_ = (unsigned char)rec->status_.strength_;
    this->baseStatus_.agility_ = rec->status_.agility_;
    this->baseStatus_.protection_ = (unsigned char)rec->status_.protection_;
    this->baseStatus_.wisdom_ = rec->status_.wisdom_;
    this->baseStatus_.luck_ = rec->status_.luck_;
    this->baseStatus_.hp_ = rec->status_.hp_;
    this->baseStatus_.hpMax_ = rec->status_.hpMax_;
    this->baseStatus_.mp_ = rec->status_.mp_;
    this->baseStatus_.mpMax_ = rec->status_.mpMax_;
    this->iconIndex_ = rec->getIconIndex();
    this->unk_06 = rec->getMonsterID();
    this->unk_12 = rec->unkfunc_02032c7c();
    this->unk_1c = rec->unkfunc_02032ccc();
    this->exp_ = rec->status_.exp_;
    this->level_ = rec->status_.level_;
    this->levelMax_ = rec->getLevelMax();
    this->unk_0e = rec->unkfunc_02032d94();
    this->unk_1b = rec->unkfunc_02032dc4();
    this->unk_10 = rec->unkfunc_02032df4();
    this->battleCommand_ = rec->unk_24;
    this->unk_21 = rec->unk_25;
    if (this->level_ < this->levelMax_) {
        this->baseStatus_.exp_ = getLevelupInfo(this->charaIndex_, this->level_ + 1)->exp;
    }
    switch (rec->getType()) {
    case 1:
        this->type_ = 1;
        break;
    case 2:
        this->type_ = 2;
        break;
    case 3:
        this->type_ = 3;
        break;
    case 4:
        this->type_ = 4;
        break;
    case 5:
        this->type_ = 5;
        break;
    }
    if (this->type_ == 4) {
        this->baseStatus_.hp_ = 10;
        this->baseStatus_.hpMax_ = 10;
    }
}

THUMB void status::HaveStatus::setupMonster(unsigned short index, bool flag) {
    MonsterDataRecord* data = MonsterLevelData::get(index);

    this->baseStatus_.strength_ = data->strength;
    this->baseStatus_.agility_ = data->agility;
    this->baseStatus_.protection_ = data->protection;
    this->baseStatus_.wisdom_ = 0;
    this->baseStatus_.luck_ = 0;
    this->baseStatus_.hp_ = data->hp;
    this->baseStatus_.hpMax_ = data->hp;
    this->baseStatus_.mp_ = data->mp;

    unsigned short mp = data->mp;
    this->baseStatus_.mpMax_ = mp;

    if (mp == 0xFF) {
        this->baseStatus_.mp_ = 1000;
        this->baseStatus_.mpMax_ = 1000;
    }

    if (flag != 0) {
        this->playerIndex_ = index;
        this->charaIndex_ = index;
        this->iconIndex_ = 0;
        this->unk_12 = 0;
        this->level_ = 0;
        this->exp_ = data->exp;
        this->gold_ = data->gold;
        this->type_ = 6;
        this->unk_16 = 0;
        this->unk_17 = 0;
        this->unk_18 = 0;
        this->unk_19 = 0;
        this->unk_1a = 0;
    }
}

THUMB void status::HaveStatus::store() {
    if (this->type_ != 6) {
        storeRecord();
    }
}

THUMB void status::HaveStatus::storeRecord() {
    MemberStore* rec = &g_MemberStore[this->playerIndex_];
    rec->status_.setStrength((unsigned char)this->baseStatus_.strength_);
    rec->status_.setAgility(this->baseStatus_.agility_);
    rec->status_.setProtection((unsigned char)this->baseStatus_.protection_);
    rec->status_.setWisdom(this->baseStatus_.wisdom_);
    rec->status_.setLuck(this->baseStatus_.luck_);
    rec->status_.setHp(this->baseStatus_.hp_);
    rec->status_.setHpMax(this->baseStatus_.hpMax_);
    rec->status_.setMp(this->baseStatus_.mp_);
    rec->status_.setMpMax(this->baseStatus_.mpMax_);
    rec->status_.exp_ = this->exp_;
    rec->status_.level_ = this->level_;
    rec->unk_24 = this->battleCommand_;
    rec->unk_25 = this->unk_21;
}

THUMB void status::HaveStatus::setupMonsterReward() {
    MonsterDataRecord* data = MonsterLevelData::get(this->playerIndex_);
    this->exp_ = data->exp;
    this->gold_ = data->gold;
}

THUMB bool status::HaveStatus::isLevelup()
{
    if (!isGrowType()) {
        return 0;
    }
    if (this->level_ == this->levelMax_) {
        return 0;
    }
    if (this->exp_ >= this->baseStatus_.exp_) {
        return 1;
    }
    return 0;
}

// (exp read once, right after the copy: DQV keeps it in r1 for the else branch)
THUMB void status::HaveStatus::debugLevelup(int level)
{
    if (this->levelMax_ == 0) {
        return;
    }
    if (level >= this->levelMax_) {
        level = this->levelMax_;
    }
    LevelEntry entry = *getLevelupInfo(this->charaIndex_, level);
    unsigned int exp = entry.exp;
    this->baseStatus_.strength_ = (unsigned char)entry.strength;
    this->baseStatus_.agility_ = entry.agility;
    this->baseStatus_.protection_ = (unsigned char)entry.protection;
    this->baseStatus_.wisdom_ = entry.wisdom;
    this->baseStatus_.luck_ = entry.luck;
    this->baseStatus_.hp_ = entry.hpMax;
    this->baseStatus_.hpMax_ = entry.hpMax;
    this->baseStatus_.mp_ = entry.mpMax;
    this->baseStatus_.mpMax_ = entry.mpMax;
    this->level_ = level;
    this->exp_ = exp;
    if (level < this->levelMax_) {
        LevelEntry next = *getLevelupInfo(this->charaIndex_, level + 1);
        this->baseStatus_.exp_ = next.exp;
    } else {
        this->baseStatus_.exp_ = exp;
    }
}

// (the byte-sized stats in 16-bit fields are narrowed with casts, as the differences above are)
THUMB void status::HaveStatus::levelup(int flag) {
    if (this->level_ >= this->levelMax_) {
        return;
    }
    this->level_++;
    if (flag != 0) {
        this->exp_ = this->baseStatus_.exp_;
    }

    status::BaseStatus localStatus;
    LevelEntry prev = *getLevelupInfo(this->charaIndex_, this->level_ - 1);
    LevelEntry cur = *getLevelupInfo(this->charaIndex_, this->level_);

    localStatus.strength_ = (unsigned char)(cur.strength - prev.strength);
    localStatus.agility_ = cur.agility - prev.agility;
    localStatus.protection_ = (unsigned char)(cur.protection - prev.protection);
    localStatus.wisdom_ = cur.wisdom - prev.wisdom;
    localStatus.luck_ = cur.luck - prev.luck;
    localStatus.hpMax_ = (unsigned char)(cur.hpMax - prev.hpMax);
    localStatus.mpMax_ = (unsigned char)(cur.mpMax - prev.mpMax);

    if (this->level_ < this->levelMax_) {
        LevelEntry next = *getLevelupInfo(this->charaIndex_, this->level_ + 1);
        this->baseStatus_.exp_ = next.exp;
    }

    // Strength
    diffStatus_.strength_ = (unsigned char)levelupAdd(localStatus.strength_);
    localStatus.strength_ = this->baseStatus_.strength_;
    this->baseStatus_.strength_ = (unsigned char)status::BaseStatus::getClampValue2(
        levelupAjust2(this->baseStatus_.strength_, diffStatus_.strength_, cur.strength), 0, 255);
    diffStatus_.strength_ = (unsigned char)(this->baseStatus_.strength_ - localStatus.strength_);

    // Agility
    diffStatus_.agility_ = levelupAdd(localStatus.agility_);
    localStatus.agility_ = this->baseStatus_.agility_;
    this->baseStatus_.agility_ = status::BaseStatus::getClampValue2(
        levelupAjust(this->baseStatus_.agility_, diffStatus_.agility_, cur.agility), 0, 255);
    diffStatus_.agility_ = this->baseStatus_.agility_ - localStatus.agility_;

    // Protection
    diffStatus_.protection_ = (unsigned char)levelupAdd(localStatus.protection_);
    localStatus.protection_ = this->baseStatus_.protection_;
    this->baseStatus_.protection_ = (unsigned char)status::BaseStatus::getClampValue2(
        levelupAjust(this->baseStatus_.protection_, diffStatus_.protection_, cur.protection), 0, 255);
    diffStatus_.protection_ = (unsigned char)(this->baseStatus_.protection_ - localStatus.protection_);

    // Wisdom
    diffStatus_.wisdom_ = levelupAdd(localStatus.wisdom_);
    localStatus.wisdom_ = this->baseStatus_.wisdom_;
    this->baseStatus_.wisdom_ = status::BaseStatus::getClampValue2(
        levelupAjust(this->baseStatus_.wisdom_, diffStatus_.wisdom_, cur.wisdom), 0, 255);
    diffStatus_.wisdom_ = this->baseStatus_.wisdom_ - localStatus.wisdom_;

    // Luck
    diffStatus_.luck_ = levelupAdd(localStatus.luck_);
    localStatus.luck_ = this->baseStatus_.luck_;
    this->baseStatus_.luck_ = status::BaseStatus::getClampValue2(
        levelupAjust(this->baseStatus_.luck_, diffStatus_.luck_, cur.luck), 0, 255);
    diffStatus_.luck_ = this->baseStatus_.luck_ - localStatus.luck_;

    // HP Max
    diffStatus_.hpMax_ = (unsigned char)levelupAdd(localStatus.hpMax_);
    localStatus.hpMax_ = this->baseStatus_.hpMax_;
    this->baseStatus_.hpMax_ = status::BaseStatus::getClampValue2(
        levelupAjust2(this->baseStatus_.hpMax_, diffStatus_.hpMax_, cur.hpMax), 0, 999);
    diffStatus_.hpMax_ = this->baseStatus_.hpMax_ - localStatus.hpMax_;

    // MP Max
    diffStatus_.mpMax_ = (unsigned char)levelupAdd(localStatus.mpMax_);
    localStatus.mpMax_ = this->baseStatus_.mpMax_;
    this->baseStatus_.mpMax_ = status::BaseStatus::getClampValue2(
        levelupAjust(this->baseStatus_.mpMax_, diffStatus_.mpMax_, cur.mpMax), 0, 999);
    diffStatus_.mpMax_ = this->baseStatus_.mpMax_ - localStatus.mpMax_;

    if (flag != 0) {
        this->baseStatus_.hp_ = this->baseStatus_.hpMax_;
        this->baseStatus_.mp_ = this->baseStatus_.mpMax_;
    }
}

THUMB unsigned int status::HaveStatus::levelupAdd(unsigned short value)
{
    unsigned short randomFactor = dssrand::rand(50) + 75;
    unsigned short numerator = value * randomFactor + 50;
   unsigned short result = numerator / 100;
    if (result < value) {
        result = value;
    }
    return result;
}

THUMB unsigned short status::HaveStatus::levelupAjust(unsigned short value, unsigned short diff, unsigned short normal) {

    unsigned short thresholdHigh = (normal * 150) / 100;
    unsigned short thresholdLow = (normal * 75) / 100;
    if (value > thresholdHigh) {
        return value + dssrand::rand(2);
    }
    int combined = value + diff;

    if (combined > thresholdHigh) {
        return value + dssrand::rand(2);
    }
    if (combined >= thresholdLow) {
        thresholdLow = combined;
    }

    return thresholdLow;
}

// DQV: strength and HP grow within other bounds
THUMB unsigned short status::HaveStatus::levelupAjust2(unsigned short value, unsigned short diff, unsigned short normal) {
    unsigned short thresholdHigh = (normal * 130) / 100 + 15;
    unsigned short limit = normal + 60;
    if (thresholdHigh >= limit) {
        thresholdHigh = limit;
    }
    short low1 = dss::clamp<int>((short)((normal * 86) / 100), 0, 1000);
    short low2 = dss::clamp<int>((short)(normal - 30), 0, 1000);
    if (low1 <= low2) {
        low1 = low2;
    }
    unsigned short thresholdLow = low1;
    if (value > thresholdHigh) {
        return value + dssrand::rand(2);
    }
    int combined = value + diff;

    if (combined > thresholdHigh) {
        return value + dssrand::rand(2);
    }
    if (combined >= thresholdLow) {
        thresholdLow = combined;
    }

    return thresholdLow;
}

THUMB void status::HaveStatus::setIconIndex(int icon) {
    this->iconIndex_ = icon;
}

THUMB unsigned short status::HaveStatus::getIconIndex() {
    if (this->playerIndex_ == 1 && unk_flag_ != 0) {
        return 0xc9;
    }
    return this->iconIndex_;
}

THUMB unsigned char status::HaveStatus::getUnk12() {
    if (this->playerIndex_ == 1 && unk_flag_ != 0) {
        return 2;
    }
    return this->unk_12;
}

THUMB void status::HaveStatus::addExp(int exp)
{
    int totalExp;

    if (this->exp_ != -1) {
        totalExp = this->exp_ + exp;
        this->exp_ = totalExp;
        totalExp = dss::clamp<int>(totalExp, 0, 0xffffff);
        this->exp_ = totalExp;
    }
}

THUMB void status::HaveStatus::setExp(int exp) {
    if (this->exp_ != -1) {
        this->exp_ = exp;
        this->exp_ = dss::clamp<int>(exp, 0, 0xffffff);
    }
}

THUMB int status::HaveStatus::getLevelupExp()
{
    return this->baseStatus_.exp_ - this->exp_;
}

THUMB int status::HaveStatus::unkfunc_dqv_0200d5f8() {
    if (this->unk_10 == 0x114) {
        return 0;
    }
    if (this->unk_10 == 0x115) {
        return 1;
    }
    return 2;
}

THUMB void status::HaveStatus::addStrength(char str) {
    this->baseStatus_.addStrength(str);
}

THUMB unsigned char status::HaveStatus::getAgility() {
    return status::BaseStatus::getClampValue2(this->baseStatus_.agility_, 0, 255);
}

THUMB void status::HaveStatus::AddAgility(char agi) {
    this->baseStatus_.addAgility(agi);
}

THUMB void status::HaveStatus::addProtection(char prot)
{
    this->baseStatus_.addProtection(prot);
}

THUMB unsigned char status::HaveStatus::getWisdom() {
    return status::BaseStatus::getClampValue2(this->baseStatus_.wisdom_, 0, 255);
}

THUMB void status::HaveStatus::addWisdom(char wisd)
{
    this->baseStatus_.addWisdom(wisd);
}

// DQV makes dss::clamp<short> here (other files call it); only for short, as
// clamp<int> lives elsewhere
namespace dss {
    template <> short max<short>(short a, short b);
    template <> short min<short>(short a, short b);
    template <> short clamp<short>(short a, short b, short c);
}

THUMB void status::HaveStatus::addLuck(short luck)
{
    this->baseStatus_.luck_ = dss::clamp<short>((short)(this->baseStatus_.luck_ + luck), 0, 255);
}

template <> THUMB short dss::clamp<short>(short a, short b, short c)
{
    return min(max(a, b), c);
}

template <> THUMB short dss::max<short>(short a, short b)
{
    return a > b ? a : b;
}

template <> THUMB short dss::min<short>(short a, short b)
{
    return a < b ? a : b;
}

THUMB unsigned char status::HaveStatus::getLuck()
{
    return status::BaseStatus::getClampValue2(this->baseStatus_.luck_, 0, 255);
}

THUMB void status::HaveStatus::setHp(unsigned short hp)
{
    this->baseStatus_.hp_ = status::BaseStatus::getClampValue2(hp, 0, this->baseStatus_.hpMax_);
}

THUMB unsigned short status::HaveStatus::getHp() {
    return status::BaseStatus::getClampValue2(this->baseStatus_.hp_, 0, 9999);
}

THUMB void status::HaveStatus::setHpMax(unsigned short hp) {
    this->baseStatus_.setHpMax(hp);
    this->baseStatus_.hp_ = status::BaseStatus::getClampValue2(this->baseStatus_.hp_, 1, this->baseStatus_.hpMax_);
}

THUMB unsigned short status::HaveStatus::getHpMax() {
    return status::BaseStatus::getClampValue2(this->baseStatus_.hpMax_, 0, 9999);
}

THUMB void status::HaveStatus::addHpMax(char hp)
{
    if (this->baseStatus_.mp_ != 1000) {
        this->baseStatus_.addHpMax(hp);
    }
}

THUMB void status::HaveStatus::setMp(unsigned short mp)
{
    this->baseStatus_.mp_ = status::BaseStatus::getClampValue2(mp, 0, this->baseStatus_.mpMax_);
}

THUMB unsigned short status::HaveStatus::getMp() {
    return status::BaseStatus::getClampValue2(this->baseStatus_.mp_, 0, 999);
}

THUMB void status::HaveStatus::setMpMax(unsigned short mp) {
    this->baseStatus_.setMpMax(mp);
    this->baseStatus_.mp_ = status::BaseStatus::getClampValue2(this->baseStatus_.mp_, 0, this->baseStatus_.mpMax_);
}

THUMB unsigned short status::HaveStatus::getMpMax() {
    return status::BaseStatus::getClampValue2(this->baseStatus_.mpMax_, 0, 999);
}

THUMB void status::HaveStatus::addMpMax(char mp)
{
    this->baseStatus_.addMpMax(mp);
}

THUMB unsigned short status::HaveStatus::getProtection() {
    return status::BaseStatus::getClampValue2(this->baseStatus_.protection_, 0, 9999);
}

THUMB void status::HaveStatus::addHp(int hp) {
    this->baseStatus_.hp_ = dss::clamp<int>(this->baseStatus_.hp_ + hp, 0, this->baseStatus_.hpMax_);
}

THUMB void status::HaveStatus::addMp(int mp) {
    if (this->baseStatus_.mp_ != 1000) {
        this->baseStatus_.mp_ = dss::clamp<int>(this->baseStatus_.mp_ + mp, 0, this->baseStatus_.mpMax_);
    }
}

// DQV: chara 7 shares 6's table, 8 and 15 have none
THUMB LevelEntry* status::HaveStatus::getLevelupInfo(int chara, int level) {
    switch (chara) {
    case 7:
        chara = 6;
        break;
    case 8:
        return 0;
    case 15:
        return 0;
    }
    return func_02030d04(chara, level);
}
