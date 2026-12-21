// Dragon Quest V: from DQIV-DECOMP's src/main/status/HaveStatusInfo.cpp, rewritten in DQV's
// order (DQV's layout: the battle values before haveStatus_, a third flag word; the
// equipment is HaveItem's, HaveEquipment sums it; DQV's own icons, status kinds and
// equipment effects; the flag accessors named after DQIV's where the word and bit
// agree, else by address)
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/ActionDefence.hpp"
#include "main/status/UseItem.hpp"
#include "main/global/DqvGlobal.hpp"

dss::Flag status::HaveStatusInfo::globalFlag_;

THUMB status::HaveStatusInfo::HaveStatusInfo()
    : noDamage_(0), unk_dqv_9c(0), defenceChange_(0), agilityChange_(0), unk_dqv_428(0)
{
}

THUMB status::HaveStatusInfo::~HaveStatusInfo()
{
}

THUMB void status::HaveStatusInfo::setup(int index, int flag)
{
    this->index_ = index;
    this->haveBattleStatus_ = 0;
    this->effectValue_ = 0;
    this->effectValueMax_ = 0;
    this->effectValueMin_ = 0;
    this->flag_.flag_ = 0;
    this->flag2_.flag_ = 0;
    this->flag3_.flag_ = 0;

    if (flag) {
        this->characterType_ = PLAYER;
        this->haveStatus_.setup(this->index_ & 0xffff, 1);
        this->haveItem_.setup(this->index_);
        this->haveAction_.setup(this->index_, 1);
        this->haveEquipment_.setup(&this->haveItem_);
        setupActionDefencePlayer();
        this->statusChange_.setup(this->index_);
    } else {
        this->characterType_ = MONSTER;
        this->haveStatus_.setup(this->index_ & 0xffff, 0);
        this->haveItem_.setup(1);
        this->haveItem_.clear();
        this->haveEquipment_.setup(&this->haveItem_);
        this->actionDefence_.setup(this->index_ & 0xffff, MONSTER);
        this->statusChange_.unkfunc_dqv_02012c98();
    }
}

THUMB void status::HaveStatusInfo::setupMonster(int index)
{
    this->index_ = index;
    this->characterType_ = MONSTER;
    this->haveStatus_.setup(this->index_ & 0xffff, 0);
    this->haveItem_.setup(1);
    this->haveItem_.clear();
    this->haveEquipment_.setup(&this->haveItem_);
    this->actionDefence_.setup(this->index_ & 0xffff, MONSTER);
}

THUMB void status::HaveStatusInfo::store()
{
    if (this->characterType_ == PLAYER) {
        this->haveStatus_.store();
        this->haveItem_.store(this->index_);
        this->haveAction_.store(this->index_);
        this->statusChange_.store(this->index_);
    }
}

THUMB void status::HaveStatusInfo::setupStatus(int index, bool flag)
{
    this->index_ = index;
    if (flag == 1) {
        this->characterType_ = PLAYER;
        this->haveStatus_.setup(this->index_, (unsigned short)this->index_);
        this->actionDefence_.setup(this->index_ & 0xffff, PLAYER);
        return;
    }
    if (flag == 0) {
        this->characterType_ = MONSTER;
        this->haveStatus_.setup(this->index_ & 0xffff, 0);
        this->actionDefence_.setup(this->index_ & 0xffff, MONSTER);
    }
}

THUMB void status::HaveStatusInfo::setupActionDefencePlayer()
{
    this->actionDefence_.setup(this->index_ & 0xffff, PLAYER);
    if (this->haveStatus_.type_ == 3) {
        this->actionDefence_.setup(this->haveStatus_.unk_06, MONSTER);
        return;
    }
    if (this->haveStatus_.type_ == 5) {
        int monster = this->haveStatus_.unk_1b;
        this->actionDefence_.setup(monster, MONSTER);
        this->actionDefence_.mahotora_ = 3;
        if ((unsigned int)(this->haveStatus_.charaIndex_ - 0x3a) <= 1) {
            this->actionDefence_.setup(monster & 0xffff, PLAYER);
        }
    }
}

THUMB void status::HaveStatusInfo::setupActionDefence(int index, int flag)
{
    if (flag == 1) {
        this->actionDefence_.setup(index & 0xffff, PLAYER);
    } else if (flag == 0) {
        this->actionDefence_.setup(index & 0xffff, MONSTER);
    }
}

THUMB int status::HaveStatusInfo::getIconIndex()
{
    int playerIndex = this->haveStatus_.playerIndex_;
    if (playerIndex == 1) {
        if (data_020d4718.unk_04 == 1) {
            return 0xc8;
        }
        return 0xc9;
    }
    if (playerIndex == 7) {
        if (this->haveEquipment_.isEquipItem(0x45)) {
            return 0xdd;
        }
        return 0xde;
    }
    if (playerIndex == 0xd) {
        return unkfunc_dqv_0200e2ec();
    }
    if (playerIndex == 0xe) {
        return unkfunc_dqv_0200e32c();
    }
    return this->haveStatus_.getIconIndex();
}

THUMB int status::HaveStatusInfo::getUnk12()
{
    if (this->haveStatus_.playerIndex_ == 7 && this->haveEquipment_.isEquipItem(0x45)) {
        return 0x5f;
    }
    if (this->haveStatus_.playerIndex_ == 0xd) {
        return unkfunc_dqv_0200e26c();
    }
    if (this->haveStatus_.playerIndex_ == 0xe) {
        return unkfunc_dqv_0200e2ac();
    }
    return this->haveStatus_.getUnk12();
}

THUMB int status::HaveStatusInfo::unkfunc_dqv_0200e26c()
{
    if (data_020d432c.check(0xeb)) {
        return 0xd;
    }
    if (data_020d432c.check(0xec)) {
        return 0xe;
    }
    if (data_020d432c.check(0x259)) {
        return 0xf;
    }
    return 0xd;
}

THUMB int status::HaveStatusInfo::unkfunc_dqv_0200e2ac()
{
    if (data_020d432c.check(0xeb)) {
        return 0x10;
    }
    if (data_020d432c.check(0xec)) {
        return 0x11;
    }
    if (data_020d432c.check(0x259)) {
        return 0x12;
    }
    return 0x10;
}

THUMB int status::HaveStatusInfo::unkfunc_dqv_0200e2ec()
{
    if (data_020d432c.check(0xeb)) {
        return 0xd6;
    }
    if (data_020d432c.check(0xec)) {
        return 0xd7;
    }
    if (data_020d432c.check(0x259)) {
        return 0xe9;
    }
    return 0xd6;
}

THUMB int status::HaveStatusInfo::unkfunc_dqv_0200e32c()
{
    if (data_020d432c.check(0xeb)) {
        return 0xd8;
    }
    if (data_020d432c.check(0xec)) {
        return 0xd9;
    }
    if (data_020d432c.check(0x259)) {
        return 0xea;
    }
    return 0xd8;
}

THUMB void status::HaveStatusInfo::levelup(int level)
{
    if (level == 0) {
        this->haveStatus_.levelup(0);
        this->haveAction_.unkfunc_dqv_0200da78(this->index_, this->haveStatus_.level_, 1);
        return;
    }
    if (level > this->haveStatus_.levelMax_) {
        level = this->haveStatus_.levelMax_;
    }
    this->haveStatus_.debugLevelup(level);
    this->haveAction_.levelup(level);
}

THUMB unsigned short status::HaveStatusInfo::getStrength(int effect)
{
    if (effect & 1) {
        return this->haveStatus_.baseStatus_.strength_;
    }

    this->haveEquipment_.recalculateStats();
    unsigned short totalStrength = this->haveStatus_.baseStatus_.strength_ + this->haveEquipment_.strength_;

    if (this->characterType_ == PLAYER) {
        unsigned char limited = BaseStatus::getClampValue2(totalStrength, 0, 0xFF);
        return limited;
    }

    return totalStrength;
}

THUMB unsigned char status::HaveStatusInfo::getAgility(int effect)
{
    unsigned short agility;

    if (effect & 1) {
        return this->haveStatus_.getAgility();
    }

    this->haveEquipment_.recalculateStats();
    this->haveStatus_.getAgility();

    if (this->haveEquipment_.isEquipItem(0x9b)) {
        this->haveEquipment_.recalculateStats();
        unsigned char equipAgility = this->haveEquipment_.agility_;
        short agilityChange = this->getAgilityChange();
        short baseAgility = this->haveStatus_.getAgility();
        agility = agilityChange + (equipAgility + baseAgility * 2);
    } else {
        this->haveEquipment_.recalculateStats();
        unsigned char equipAgility = this->haveEquipment_.agility_;
        short agilityChange = this->getAgilityChange();
        short baseAgility = this->haveStatus_.getAgility();
        agility = agilityChange + (baseAgility + equipAgility);
    }
    if (this->haveEquipment_.isEquipItem(0x71)) {
        agility = 0;
    }
    if (this->haveEquipment_.isEquipItem(0x42)) {
        agility = 0x2b;
    }

    return status::BaseStatus::getClampValue2(agility, 0, 255);
}

THUMB short status::HaveStatusInfo::getAgilityChange()
{
    if (this->statusChange_.isEnable(StatusChange::StatusAgilityChange)) {
        return this->agilityChange_;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::clearAgilityChange()
{
    this->agilityChange_ = 0;
}

THUMB unsigned int status::HaveStatusInfo::getProtection(int effect)
{
    if (effect & 1) {
        return this->haveStatus_.baseStatus_.protection_;
    }

    unsigned short protection = this->haveStatus_.baseStatus_.protection_;
    if (this->characterType_ == PLAYER) {
        protection = BaseStatus::getClampValue2(protection, 0, 0xFF);
    }
    return protection;
}

THUMB unsigned int status::HaveStatusInfo::getWisdom(int effect)
{
    unsigned short total;

    if (effect & 1) {
        return this->haveStatus_.getWisdom();
    }

    this->haveEquipment_.recalculateStats();
    this->haveStatus_.getWisdom();
    if (this->haveEquipment_.isEquipItem(0x94)) {
        this->haveEquipment_.recalculateStats();
        unsigned char equipWisdom = this->haveEquipment_.wisdom_;
        unsigned char wisdom = this->haveStatus_.getWisdom();
        total = wisdom + equipWisdom + 0xf;
    } else {
        this->haveEquipment_.recalculateStats();
        unsigned char equipWisdom = this->haveEquipment_.wisdom_;
        unsigned char wisdom = this->haveStatus_.getWisdom();
        total = wisdom + equipWisdom;
    }

    return BaseStatus::getClampValue2(total, 0, 0xff) & 0xff;
}

THUMB unsigned char status::HaveStatusInfo::getLuck(int effect)
{
    if (effect & 1) {
        return this->haveStatus_.getLuck();
    }

    this->haveEquipment_.recalculateStats();
    unsigned char luck = this->haveEquipment_.luck_;
    unsigned char currentLuck = this->haveStatus_.getLuck();

    unsigned short total = currentLuck + luck;
    return BaseStatus::getClampValue2(total, 0, 0xFF);
}

THUMB int status::HaveStatusInfo::getExp()
{
    return this->haveStatus_.exp_;
}

THUMB void status::HaveStatusInfo::addExp(int exp)
{
    this->haveStatus_.addExp(exp);
}

THUMB int status::HaveStatusInfo::getLevelupExp()
{
    return this->haveStatus_.getLevelupExp();
}

THUMB int status::HaveStatusInfo::getGold()
{
    return this->haveStatus_.gold_;
}

THUMB void status::HaveStatusInfo::setHp(unsigned short hp)
{
    if (!this->noDamage_) {
        this->haveStatus_.setHp(hp);
        execDeath();
    }
}

THUMB short status::HaveStatusInfo::getHp()
{
    return this->haveStatus_.getHp();
}

THUMB void status::HaveStatusInfo::addBaseHp(int hp)
{
    if (this->noDamage_ == 0) {
        this->haveStatus_.addHp(hp);

        if (getHp() == 0) {
            if (this->haveEquipment_.isEquipItem(0x9c)) {
                unkfunc_dqv_020102ec(true);
                unkfunc_dqv_02010210(true);
            }
            if (this->haveItem_.isItem(0xb8)) {
                unkfunc_dqv_02010234(true);
            }
            unkfunc_dqv_0200ff9c(true);
            if (unkfunc_dqv_020101c4()) {
                this->haveStatus_.addHp(1);
            }
        }

        execDeath();
    }
}

THUMB void status::HaveStatusInfo::execDeath()
{
    if (getHp() == 0) {
        this->statusChange_.release(StatusChange::StatusSleep);
        this->statusChange_.release(StatusChange::StatusConfusion);
        this->statusChange_.release(StatusChange::StatusMahokanta);
        if (this->haveBattleStatus_ != 0) {
            this->haveBattleStatus_->changeMonsterReverse();
        }
    }
}

THUMB void status::HaveStatusInfo::setHpMax(unsigned short hp)
{
    this->haveStatus_.setHpMax(hp);
}

THUMB unsigned short status::HaveStatusInfo::getHpMax()
{
    if (this->characterType_ == PLAYER) {
        unsigned short hpmax = this->haveStatus_.getHpMax();
        return BaseStatus::getClampValue2(hpmax, 0, 0x3E7);
    }
    return this->haveStatus_.getHpMax();
}

THUMB void status::HaveStatusInfo::addHpMax(int hp)
{
    this->haveStatus_.addHpMax(hp);
    if (this->characterType_ == PLAYER && this->haveStatus_.getHpMax() > 999) {
        this->haveStatus_.setHpMax(999);
    }
}

THUMB void status::HaveStatusInfo::setMp(unsigned short mp)
{
    if (!this->noDamage_) {
        this->haveStatus_.setMp(mp);
    }
}

THUMB unsigned short status::HaveStatusInfo::getMp()
{
    return this->haveStatus_.getMp();
}

THUMB void status::HaveStatusInfo::addMp(int mp)
{
    if (!this->noDamage_) {
        this->haveStatus_.addMp(mp);
    }
}

THUMB void status::HaveStatusInfo::setMpMax(unsigned short mp)
{
    this->haveStatus_.setMpMax(mp);
}

THUMB unsigned short status::HaveStatusInfo::getMpMax()
{
    if (this->characterType_ == PLAYER) {
        unsigned short mpmax = this->haveStatus_.getMpMax();
        return BaseStatus::getClampValue2(mpmax, 0, 999);
    }
    return this->haveStatus_.getMpMax();
}

THUMB void status::HaveStatusInfo::clearHpInBattle()
{
    this->hp_[0] = getHp();
    this->hp_[1] = getHp();
    this->hp_[2] = getHp();
    this->hp_[3] = getHp();
}

THUMB void status::HaveStatusInfo::addHpInBattle(DiffStatus status, int hp)
{
    addBaseHp(hp);
}

THUMB void status::HaveStatusInfo::clearMpInBattle()
{
    this->mp_[0] = 0;
    this->mp_[1] = 0;
    this->mp_[2] = 0;
    this->mp_[3] = 0;
    addMpInBattle(BeforeAction, 0);
    addMpInBattle(ExecuteAction, 0);
    addMpInBattle(ResultAction, 0);
    addMpInBattle(SpecialAction, 0);
}

THUMB void status::HaveStatusInfo::addMpInBattle(DiffStatus status, int mp)
{
    addMp(mp);
}

THUMB void status::HaveStatusInfo::clearStatusChangeInBattle()
{
    this->status_[0].flag_ = 0;
    this->status_[1].flag_ = 0;
    this->status_[2].flag_ = 0;
    this->status_[3].flag_ = 0;
    setStatusChangeInBattle(BeforeAction);
    setStatusChangeInBattle(ExecuteAction);
    setStatusChangeInBattle(ResultAction);
    setStatusChangeInBattle(SpecialAction);
}

THUMB void status::HaveStatusInfo::setStatusChangeInBattle(DiffStatus status)
{
    unsigned int &flag = this->status_[status].flag_;

    flag &= ~1;
    if (this->statusChange_.isEnable(StatusChange::StatusManusa)) {
        flag |= 1;
    }
    flag &= ~2;
    if (this->statusChange_.isEnable(StatusChange::StatusMahoton)) {
        flag |= 2;
    }
    flag &= ~4;
    if (this->statusChange_.isEnable(StatusChange::StatusSleep)) {
        flag |= 4;
    }
    flag &= ~8;
    if (this->statusChange_.isEnable(StatusChange::StatusConfusion)) {
        flag |= 8;
    }
    flag &= ~0x10;
    if (this->statusChange_.isEnable(StatusChange::StatusSpazz)) {
        flag |= 0x10;
    }
    flag &= ~0x20;
    if (this->statusChange_.isEnable(StatusChange::StatusPoison)) {
        flag |= 0x20;
    }
}

THUMB unsigned short status::HaveStatusInfo::getAttack(int effect)
{
    unsigned short result;

    if (effect & 1) {
        return this->haveStatus_.baseStatus_.strength_;
    }

    if (this->haveEquipment_.isEquipItem(0x42)) {
        result = 0x45;
    } else {
        this->haveEquipment_.recalculateStats();
        unsigned short equipAttack = this->haveEquipment_.attack_;
        int attackChange = getAttackChange();
        int temp = getStrength(0);
        result = attackChange + (temp + equipAttack);
    }
    return BaseStatus::getClampValue2(result, 0, 0x270F);
}

THUMB unsigned int status::HaveStatusInfo::getBaseAttack()
{
    unsigned short result;

    if (this->haveEquipment_.isEquipItem(0x42)) {
        result = 0x45;
    } else {
        this->haveEquipment_.recalculateStats();
        unsigned short equipAttack = this->haveEquipment_.attack_;
        int strength = getStrength(0);
        result = strength + equipAttack;
    }
    return BaseStatus::getClampValue2(result, 0, 9999);
}

THUMB unsigned int status::HaveStatusInfo::setAttackChange()
{
    short baseAttack;
    int attackChange;
    int currentAttack;

    baseAttack = getBaseAttack();
    attackChange = baseAttack;
    currentAttack = getAttack(0);

    if (currentAttack == 9999) {
        attackChange = 0;
    } else {
        currentAttack = getAttack(0);
        if (9999 < attackChange + currentAttack) {
            currentAttack = getAttack(0);
            attackChange = (short)(9999 - currentAttack);
        }
    }

    if (this->attackChange_ == 0) {
        this->attackChange_ = this->attackChange_ + attackChange;
    }

    return attackChange;
}

THUMB short status::HaveStatusInfo::getAttackChange()
{
    return 0;
}

THUMB unsigned short status::HaveStatusInfo::getBaseDefence()
{
    this->haveEquipment_.recalculateStats();
    unsigned short equipDefence = this->haveEquipment_.defence_;
    unsigned int prot = getProtection(0);
    short defence = prot + equipDefence;
    if (this->haveEquipment_.isEquipItem(0x17)) {
        defence = 0;
    }
    if (this->haveEquipment_.isEquipItem(0x75)) {
        defence = 0;
    }
    if (this->haveEquipment_.isEquipItem(0x42)) {
        defence = 0x36;
    }
    return dss::clamp<short>(defence, 0, 9999);
}

THUMB unsigned short status::HaveStatusInfo::getDefence(int effect)
{
    short defence;

    if (effect & 1) {
        return this->haveStatus_.baseStatus_.protection_;
    }

    if (this->haveEquipment_.isEquipItem(0x17)) {
        defence = 0;
    } else if (this->haveEquipment_.isEquipItem(0x75)) {
        defence = 0;
    } else if (this->haveEquipment_.isEquipItem(0x42)) {
        defence = 0x36;
    } else {
        this->haveEquipment_.recalculateStats();
        unsigned short equipDefence = this->haveEquipment_.defence_;
        int defenceChange = getDefenceChange();
        unsigned int prot = getProtection(0);
        defence = defenceChange + (prot + equipDefence);
    }

    return dss::clamp<short>(defence, 0, 9999);
}

THUMB short status::HaveStatusInfo::setDefenceChange(int actionIndex)
{
    short delta = 0;
    short baseDefence = getBaseDefence();

    switch (actionIndex) {
    case 0x26:
        delta = -baseDefence;
        break;
    case 0x27:
    case 0x28:
        delta = -baseDefence / 2;
        break;
    case 0x29:
    case 0xe6:
        delta = baseDefence * 4 / 10;
        break;
    case 0x2a:
    case 0x2b:
        delta = baseDefence;
        break;
    case 0x2c:
        if (this->characterType_ == PLAYER) {
            delta = baseDefence * 2 / 10;
        }
        if (this->characterType_ == MONSTER) {
            delta = baseDefence * 5 / 10;
        }
        break;
    }

    if (delta > 0) {
        int most = baseDefence * 2;
        if (most == getDefence(0)) {
            delta = 0;
        }
        if (getDefence(0) == 0x1ff) {
            delta = 0;
        }
        if (delta + getDefence(0) > most) {
            delta = most - getDefence(0);
        }
        if (delta + getDefence(0) > 0x1ff) {
            delta = 0x1ff - getDefence(0);
        }
    }
    if (delta < 0) {
        if (getDefence(0) == 0) {
            delta = 0;
        } else if (delta + getDefence(0) < 0) {
            delta = -getDefence(0);
        }
    }

    this->defenceChange_ += delta;
    return delta;
}

THUMB short status::HaveStatusInfo::getDefenceChange()
{
    if (this->statusChange_.isEnable(StatusChange::StatusDefenceChange)) {
        return this->defenceChange_;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::clearDefenceChange()
{
    this->defenceChange_ = 0;
}

THUMB unsigned char status::HaveStatusInfo::getChangeStrength(int itemIndex)
{
    status::HaveEquipment haveEquipment = this->haveEquipment_;
    haveEquipment.unk_08 = itemIndex;
    haveEquipment.recalculateStats();
    unsigned int result = BaseStatus::getClampValue2(
        this->haveStatus_.baseStatus_.strength_ + haveEquipment.strength_, 0, 0xFF);
    return result;
}

THUMB unsigned char status::HaveStatusInfo::getChangeAgility(int itemIndex)
{
    status::HaveEquipment haveEquipment = this->haveEquipment_;
    unsigned short result;
    haveEquipment.unk_08 = itemIndex;
    if (itemIndex == 0x9b) {
        result = getAgility(0) * 2;
    } else {
        result = getAgility(0);
    }
    if (itemIndex == 0x71) {
        result = 0;
    }
    if (itemIndex == 0x42) {
        result = 0x2b;
    }
    unsigned int clampedResult = BaseStatus::getClampValue2(result, 0, 0xFF);
    return clampedResult;
}

THUMB unsigned char status::HaveStatusInfo::getChangeWisdom(int itemIndex)
{
    status::HaveEquipment haveEquipment = this->haveEquipment_;
    unsigned short total;
    haveEquipment.unk_08 = itemIndex;
    if (this->haveEquipment_.isEquipItem(0x94)) {
        haveEquipment.recalculateStats();
        unsigned char equipWisdom = haveEquipment.wisdom_;
        unsigned char wisdom = this->haveStatus_.getWisdom();
        total = wisdom + equipWisdom + 0xf;
    } else {
        haveEquipment.recalculateStats();
        unsigned char equipWisdom = haveEquipment.wisdom_;
        unsigned char wisdom = this->haveStatus_.getWisdom();
        total = wisdom + equipWisdom;
    }
    unsigned int result = BaseStatus::getClampValue2(total, 0, 0xFF);
    return result;
}

THUMB unsigned char status::HaveStatusInfo::getChangeLuck(int itemIndex)
{
    status::HaveEquipment haveEquipment = this->haveEquipment_;
    haveEquipment.unk_08 = itemIndex;
    haveEquipment.recalculateStats();
    unsigned char equipLuck = haveEquipment.luck_;
    unsigned char luck = this->haveStatus_.getLuck();
    unsigned short total = luck + equipLuck;
    unsigned int result = BaseStatus::getClampValue2(total, 0, 0xFF);
    return result;
}

THUMB short status::HaveStatusInfo::getChangeAttack(int itemIndex)
{
    status::HaveEquipment haveEquipment = this->haveEquipment_;
    int total;
    haveEquipment.unk_08 = itemIndex;
    if (itemIndex == 0x42) {
        total = 0x45;
    } else {
        haveEquipment.recalculateStats();
        total = this->haveStatus_.baseStatus_.strength_ + haveEquipment.attack_;
    }
    unsigned int result = dss::clamp<int>(total, 0, 9999);
    return result;
}

THUMB short status::HaveStatusInfo::getChangeDefence(int itemIndex)
{
    status::HaveEquipment haveEquipment = this->haveEquipment_;
    haveEquipment.unk_08 = itemIndex;
    haveEquipment.recalculateStats();
    int total = this->haveStatus_.baseStatus_.protection_ + haveEquipment.defence_;
    if (itemIndex == 0x17) {
        total = 0;
    }
    if (itemIndex == 0x75) {
        total = 0;
    }
    if (itemIndex == 0x42) {
        total = 0x36;
    }
    unsigned int result = dss::clamp<int>(total, 0, 9999);
    return result;
}

THUMB int status::HaveStatusInfo::setNearDeath()
{
    int hp = this->getHp();
    if (hp == 0) {
        return false;
    }
    int currentHp = this->getHp();
    unsigned int maxHp = this->getHpMax();
    if (currentHp <= (int)((maxHp >> 2) - 1)) {
        return true;
    }
    return false;
}

THUMB bool status::HaveStatusInfo::isDeath()
{
    if (this->getHp() == 0) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setDeath()
{
    setHp(0);
}

THUMB void status::HaveStatusInfo::rebirth()
{
    unsigned short maxHp = this->getHpMax();
    setHp(maxHp);
}

THUMB bool status::HaveStatusInfo::isPoison()
{
    if (this->statusChange_.isEnable(StatusChange::StatusPoison)) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setPoison()
{
    this->statusChange_.setup2(StatusChange::StatusPoison, false);
}

THUMB void status::HaveStatusInfo::detoxPoison()
{
    if (this->isPoison()) {
        this->statusChange_.release(StatusChange::StatusPoison);
    }
}

THUMB bool status::HaveStatusInfo::isSpell()
{
    if (this->statusChange_.isEnable(StatusChange::StatusCurse1)) {
        return true;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusCurse2)) {
        return true;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusCurse3)) {
        return true;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusCurse4)) {
        return true;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusCurse5)) {
        return true;
    }
    return false;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200f148()
{
    if (this->statusChange_.isEnable(StatusChange::StatusCurse1)) {
        this->statusChange_.unkfunc_dqv_02012c60(StatusChange::StatusCurse1);
    }
    if (this->statusChange_.isEnable(StatusChange::StatusCurse2)) {
        this->statusChange_.unkfunc_dqv_02012c60(StatusChange::StatusCurse2);
    }
    if (this->statusChange_.isEnable(StatusChange::StatusCurse3)) {
        this->statusChange_.unkfunc_dqv_02012c60(StatusChange::StatusCurse3);
    }
    if (this->statusChange_.isEnable(StatusChange::StatusCurse4)) {
        this->statusChange_.unkfunc_dqv_02012c60(StatusChange::StatusCurse4);
    }
    if (this->statusChange_.isEnable(StatusChange::StatusCurse5)) {
        this->statusChange_.unkfunc_dqv_02012c60(StatusChange::StatusCurse5);
    }
}

THUMB void status::HaveStatusInfo::setEquipment(int index)
{
    if (this->unk_dqv_9c == 0 && this->haveItem_.isEquipment(index)) {
        return;
    }

    switch (UseItem::getItemType(this->haveItem_.getItem(index))) {
    case ITEM_WEAPON:
        this->haveItem_.resetEquipmentWithItemIndex(this->haveItem_.getEquipItem(ITEM_WEAPON, 0));
        break;
    case ITEM_ARMOR:
        this->haveItem_.resetEquipmentWithItemIndex(this->haveItem_.getEquipItem(ITEM_ARMOR, 0));
        break;
    case ITEM_SHIELD:
        this->haveItem_.resetEquipmentWithItemIndex(this->haveItem_.getEquipItem(ITEM_SHIELD, 0));
        break;
    case ITEM_HELMET:
        this->haveItem_.resetEquipmentWithItemIndex(this->haveItem_.getEquipItem(ITEM_HELMET, 0));
        break;
    case ITEM_ACCESSORY:
        break;
    }

    this->haveItem_.sort(index);
}

THUMB void status::HaveStatusInfo::resetEquipment1(int index)
{
    unsigned int item = this->haveItem_.getItem(index);
    this->haveEquipment_.removeItem(item);
    this->haveItem_.sortEquipmentForTest(index);
}

THUMB void status::HaveStatusInfo::resetEquipment2(ItemType itemType)
{
    unsigned int item = this->haveEquipment_.getEquipItem(itemType, 0);
    this->haveEquipment_.removeItem(item);
    this->haveItem_.resetEquipmentWithItemIndex(item);
}

THUMB void status::HaveStatusInfo::clearAllItem()
{
    this->haveItem_.clear();
    this->haveEquipment_.clear();
}

THUMB int status::HaveStatusInfo::setItemEquipment(int itemId)
{
    if (itemId == 0) {
        return -1;
    }
    int index = this->haveItem_.add(itemId);
    this->setEquipment(index);
    return index;
}

THUMB bool status::HaveStatusInfo::isEquipEnable(int itemIndex)
{
    if (UseItem::isEquipEnable(this->haveStatus_.unk_1c, itemIndex, 0) != 0) {
        return true;
    }
    return false;
}

THUMB void status::HaveStatusInfo::execThrow(int index)
{
    unsigned int item = 0;
    if (this->haveItem_.isEquipment(index) != 0) {
        item = this->haveItem_.getItem(index);
    }
    this->haveItem_.del(index);
    this->haveEquipment_.removeItem(item);
}

THUMB void status::HaveStatusInfo::recovery()
{
    this->haveStatus_.setHp(this->haveStatus_.getHpMax());
    this->haveStatus_.setMp(this->haveStatus_.getMpMax());
    this->statusChange_.unkfunc_dqv_02012c98();
}

THUMB void status::HaveStatusInfo::revival()
{
    this->haveStatus_.setHp(this->haveStatus_.getHpMax());
    this->haveStatus_.setMp(this->haveStatus_.getMpMax());
}

THUMB void status::HaveStatusInfo::setUseActionEffectValue(int value)
{
    this->effectValue_ = value;
    if (isDamage() != 0) {
        if (this->effectValueMax_ < this->effectValue_) {
            this->effectValueMax_ = this->effectValue_;
        }
        if (this->effectValueMin_ > this->effectValue_) {
            this->effectValueMin_ = this->effectValue_;
        }
        this->effectCount_++;
    }
}

THUMB void status::HaveStatusInfo::setSpecialTargetDamage(int value)
{
    this->specialTargetDamage_ = value;
}

THUMB int status::HaveStatusInfo::getSpecialTargetDamage()
{
    return this->specialTargetDamage_;
}

THUMB void status::HaveStatusInfo::addSpTargetCount()
{
    this->spTargetCount_++;
}

THUMB int status::HaveStatusInfo::getSpTargetCount()
{
    return this->spTargetCount_;
}

THUMB void status::HaveStatusInfo::setFubahaFlag(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x2;
    }
}

THUMB bool status::HaveStatusInfo::isFubahaFlag()
{
    if (this->flag_.flag_ & 0x2) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setDisappearFlag(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x20;
    } else {
        this->flag_.flag_ &= ~0x20;
    }
}

THUMB bool status::HaveStatusInfo::isDisappearFlag()
{
    if (this->flag_.flag_ & 0x20) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMosyasExec(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x40;
    } else {
        this->flag_.flag_ &= ~0x40;
    }
}

THUMB bool status::HaveStatusInfo::isMosyasExec()
{
    if (this->flag_.flag_ & 0x40) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMosyasRelease(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x800;
    } else {
        this->flag_.flag_ &= ~0x800;
    }
}

THUMB bool status::HaveStatusInfo::isMosyasRelease()
{
    if (this->flag_.flag_ & 0x800) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200f4f8(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x100;
    } else {
        this->flag_.flag_ &= ~0x100;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200f524()
{
    if (this->flag_.flag_ & 0x100) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setSleepAttack(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x200;
    } else {
        this->flag_.flag_ &= ~0x200;
    }
}

THUMB bool status::HaveStatusInfo::isSleepAttack()
{
    if (this->flag_.flag_ & 0x200) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMultiAttack(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x400;
    } else {
        this->flag_.flag_ &= ~0x400;
    }
}

THUMB bool status::HaveStatusInfo::isMultiAttack()
{
    if (this->flag_.flag_ & 0x400) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setCallFriend(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x1000;
    } else {
        this->flag_.flag_ &= ~0x1000;
    }
}

THUMB bool status::HaveStatusInfo::isCallFriend()
{
    if (this->flag_.flag_ & 0x1000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setWeaponAddDamage(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x4000;
    } else {
        this->flag_.flag_ &= ~0x4000;
    }
}

THUMB bool status::HaveStatusInfo::isWeaponAddDamage()
{
    if (this->flag_.flag_ & 0x4000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setConfuseMissAttack(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x8000;
    } else {
        this->flag_.flag_ &= ~0x8000;
    }
}

THUMB bool status::HaveStatusInfo::isConfuseMissAttack()
{
    if (this->flag_.flag_ & 0x8000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setAddEffectSleep(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x20000;
    } else {
        this->flag_.flag_ &= ~0x20000;
    }
}

THUMB void status::HaveStatusInfo::setAddEffectSpazz(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x40000;
    } else {
        this->flag_.flag_ &= ~0x40000;
    }
}

THUMB void status::HaveStatusInfo::setAddEffectPoison(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x80000;
    } else {
        this->flag_.flag_ &= ~0x80000;
    }
}

THUMB void status::HaveStatusInfo::setAddEffectRecovery(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x100000;
    } else {
        this->flag_.flag_ &= ~0x100000;
    }
}

THUMB bool status::HaveStatusInfo::isAddEffectRecovery()
{
    if (this->flag_.flag_ & 0x100000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setAddEffectMahotora(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x200000;
    } else {
        this->flag_.flag_ &= ~0x200000;
    }
}

THUMB bool status::HaveStatusInfo::isAddEffectMahotora()
{
    if (this->flag_.flag_ & 0x200000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setAddEffectDamage(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x400000;
    } else {
        this->flag_.flag_ &= ~0x400000;
    }
}

THUMB bool status::HaveStatusInfo::isAddEffectDamage()
{
    if (this->flag_.flag_ & 0x400000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setTargetJouk(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x800000;
    } else {
        this->flag_.flag_ &= ~0x800000;
    }
}

THUMB bool status::HaveStatusInfo::isTargetJouk()
{
    if (this->flag_.flag_ & 0x800000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200f7fc(bool flag)
{
    if (flag) {
        this->flag3_.flag_ |= 0x1;
    } else {
        this->flag3_.flag_ &= ~0x1;
    }
}

THUMB void status::HaveStatusInfo::setKillMyself(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x10000;
    } else {
        this->flag_.flag_ &= ~0x10000;
    }
}

THUMB bool status::HaveStatusInfo::isKillMyself()
{
    if (this->flag_.flag_ & 0x10000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMonsterChange(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x1000000;
    } else {
        this->flag_.flag_ &= ~0x1000000;
    }
}

THUMB bool status::HaveStatusInfo::isMonsterChange()
{
    if (this->flag_.flag_ & 0x1000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setBaikirutoDisable(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x2000000;
    } else {
        this->flag_.flag_ &= ~0x2000000;
    }
}

THUMB void status::HaveStatusInfo::setFirstMosyas(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x4000000;
    } else {
        this->flag_.flag_ &= ~0x4000000;
    }
}

THUMB bool status::HaveStatusInfo::isFirstMosyas()
{
    if (this->flag_.flag_ & 0x4000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMahokantaCounter(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x8000000;
    } else {
        this->flag_.flag_ &= ~0x8000000;
    }
}

THUMB bool status::HaveStatusInfo::isMahokantaCounter()
{
    if (this->flag_.flag_ & 0x8000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setCounterDamage(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x10000000;
    } else {
        this->flag_.flag_ &= ~0x10000000;
    }
}

THUMB void status::HaveStatusInfo::setDamage(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x20000000;
    } else {
        this->flag_.flag_ &= ~0x20000000;
    }
}

THUMB bool status::HaveStatusInfo::isDamage()
{
    if (this->flag_.flag_ & 0x20000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setLastActor(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x40000000;
    } else {
        this->flag_.flag_ &= ~0x40000000;
    }
}

THUMB void status::HaveStatusInfo::setAddMahotoraExecute(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x80000000;
    } else {
        this->flag_.flag_ &= ~0x80000000;
    }
}

THUMB bool status::HaveStatusInfo::isAddMahotoraExecute()
{
    if (this->flag_.flag_ & 0x80000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setDamageMyself(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x8;
    } else {
        this->flag_.flag_ &= ~0x8;
    }
}

THUMB bool status::HaveStatusInfo::isDamageMyself()
{
    if (this->flag_.flag_ & 0x8) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setSelfImmolation(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x1;
    } else {
        this->flag2_.flag_ &= ~0x1;
    }
}

THUMB bool status::HaveStatusInfo::isSelfImmolation()
{
    if (this->flag2_.flag_ & 0x1) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setFirstKaishin(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x2;
    } else {
        this->flag2_.flag_ &= ~0x2;
    }
}

THUMB void status::HaveStatusInfo::setSecondKaishin(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x4;
    } else {
        this->flag2_.flag_ &= ~0x4;
    }
}

THUMB bool status::HaveStatusInfo::isSecondKaishin()
{
    if (this->flag2_.flag_ & 0x4) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setStatusChangeRelease(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x8;
    } else {
        this->flag2_.flag_ &= ~0x8;
    }
}

THUMB bool status::HaveStatusInfo::isStatusChangeRelease()
{
    if (this->flag2_.flag_ & 0x8) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setAstoron(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x10;
    } else {
        this->flag2_.flag_ &= ~0x10;
    }
}

THUMB bool status::HaveStatusInfo::isAstoron()
{
    if (this->flag2_.flag_ & 0x10) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMpFailure(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x20;
    } else {
        this->flag2_.flag_ &= ~0x20;
    }
}

THUMB bool status::HaveStatusInfo::isMpFailure()
{
    if (this->flag2_.flag_ & 0x20) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMahotoneFailure(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x40;
    } else {
        this->flag2_.flag_ &= ~0x40;
    }
}

THUMB void status::HaveStatusInfo::setMegazaruRebirth(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x80;
    } else {
        this->flag2_.flag_ &= ~0x80;
    }
}

THUMB bool status::HaveStatusInfo::isMegazaruRebirth()
{
    if (this->flag2_.flag_ & 0x80) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMegazaruRecovery(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x100;
    } else {
        this->flag2_.flag_ &= ~0x100;
    }
}

THUMB void status::HaveStatusInfo::setZaorikuRebirth(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x200;
    } else {
        this->flag2_.flag_ &= ~0x200;
    }
}

THUMB void status::HaveStatusInfo::setImmidiateDeath(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x400;
    } else {
        this->flag2_.flag_ &= ~0x400;
    }
}

THUMB bool status::HaveStatusInfo::isImmidiateDeath()
{
    if (this->flag2_.flag_ & 0x400) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setExecuteMeganteRing(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x1000;
    } else {
        this->flag2_.flag_ &= ~0x1000;
    }
}

THUMB bool status::HaveStatusInfo::isExecuteMeganteRing()
{
    if (this->flag2_.flag_ & 0x1000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMeganteRing(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x2000;
    } else {
        this->flag2_.flag_ &= ~0x2000;
    }
}

THUMB void status::HaveStatusInfo::setDisableTextureCache(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x8000;
    } else {
        this->flag2_.flag_ &= ~0x8000;
    }
}

THUMB bool status::HaveStatusInfo::isDisableTextureCache()
{
    if (this->flag2_.flag_ & 0x8000) {
        return 1;
    }
    return 0;
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200fd34()
{
    if (this->flag2_.flag_ & 0x10000) {
        return 1;
    }
    return 0;
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200fd48()
{
    if (this->flag2_.flag_ & 0x20000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200fd5c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x40000;
    } else {
        this->flag2_.flag_ &= ~0x40000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200fd88()
{
    if (this->flag2_.flag_ & 0x40000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200fd9c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x80000;
    } else {
        this->flag2_.flag_ &= ~0x80000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200fdc8()
{
    if (this->flag2_.flag_ & 0x80000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200fddc(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x100000;
    } else {
        this->flag2_.flag_ &= ~0x100000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200fe08()
{
    if (this->flag2_.flag_ & 0x100000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200fe1c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x200000;
    } else {
        this->flag2_.flag_ &= ~0x200000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200fe48()
{
    if (this->flag2_.flag_ & 0x200000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200fe5c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x400000;
    } else {
        this->flag2_.flag_ &= ~0x400000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200fe88()
{
    if (this->flag2_.flag_ & 0x400000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200fe9c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x800000;
    } else {
        this->flag2_.flag_ &= ~0x800000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200fec8()
{
    if (this->flag2_.flag_ & 0x800000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200fedc(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x1000000;
    } else {
        this->flag2_.flag_ &= ~0x1000000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200ff08()
{
    if (this->flag2_.flag_ & 0x1000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200ff1c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x4000000;
    } else {
        this->flag2_.flag_ &= ~0x4000000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200ff48()
{
    if (this->flag2_.flag_ & 0x4000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200ff5c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x8000000;
    } else {
        this->flag2_.flag_ &= ~0x8000000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200ff88()
{
    if (this->flag2_.flag_ & 0x8000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200ff9c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x10000000;
    } else {
        this->flag2_.flag_ &= ~0x10000000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0200ffc8()
{
    if (this->flag2_.flag_ & 0x10000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0200ffdc(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x20000000;
    } else {
        this->flag2_.flag_ &= ~0x20000000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_02010008()
{
    if (this->flag2_.flag_ & 0x20000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setMosyasTarget(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x1;
    } else {
        this->flag_.flag_ &= ~0x1;
    }
}

THUMB bool status::HaveStatusInfo::isMosyasTarget()
{
    if (this->flag_.flag_ & 0x1) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_02010050(bool flag)
{
    if (flag) {
        this->flag_.flag_ |= 0x2000000;
    } else {
        this->flag_.flag_ &= ~0x2000000;
    }
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_0201007c(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x40000000;
    } else {
        this->flag2_.flag_ &= ~0x40000000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_020100a8()
{
    if (this->flag2_.flag_ & 0x40000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_020100bc(bool flag)
{
    if (flag) {
        this->flag2_.flag_ |= 0x80000000;
    } else {
        this->flag2_.flag_ &= ~0x80000000;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_020100e8()
{
    if (this->flag2_.flag_ & 0x80000000) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setAllKaishin(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x1;
    } else {
        this->battleFlag_.flag_ &= ~0x1;
    }
}

THUMB bool status::HaveStatusInfo::isAllKaishin()
{
    if (this->battleFlag_.flag_ & 0x1) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_02010130(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x2;
    } else {
        this->battleFlag_.flag_ &= ~0x2;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_02010154()
{
    if (this->battleFlag_.flag_ & 0x2) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_02010168(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x4;
    } else {
        this->battleFlag_.flag_ &= ~0x4;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_0201018c()
{
    if (this->battleFlag_.flag_ & 0x4) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_020101a0(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x10;
    } else {
        this->battleFlag_.flag_ &= ~0x10;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_020101c4()
{
    if (this->battleFlag_.flag_ & 0x10) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_020101d8(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x8;
    } else {
        this->battleFlag_.flag_ &= ~0x8;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_020101fc()
{
    if (this->battleFlag_.flag_ & 0x8) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_02010210(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x20;
    } else {
        this->battleFlag_.flag_ &= ~0x20;
    }
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_02010234(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x400;
    } else {
        this->battleFlag_.flag_ &= ~0x400;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_02010260()
{
    if (this->battleFlag_.flag_ & 0x400) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_02010274(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x40;
    } else {
        this->battleFlag_.flag_ &= ~0x40;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_02010298()
{
    if (this->battleFlag_.flag_ & 0x40) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_020102ac(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x100;
    } else {
        this->battleFlag_.flag_ &= ~0x100;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_020102d8()
{
    if (this->battleFlag_.flag_ & 0x100) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_020102ec(bool flag)
{
    if (flag) {
        this->battleFlag_.flag_ |= 0x200;
    } else {
        this->battleFlag_.flag_ &= ~0x200;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_02010318()
{
    if (this->battleFlag_.flag_ & 0x200) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setGlbMeganteRing(bool flag)
{
    if (flag) {
        globalFlag_.flag_ |= 0x1;
    } else {
        globalFlag_.flag_ &= ~0x1;
    }
}

THUMB bool status::HaveStatusInfo::isGlbMeganteRing()
{
    if (globalFlag_.flag_ & 0x1) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::unkfunc_dqv_02010360(bool flag)
{
    if (flag) {
        globalFlag_.flag_ |= 0x4;
    } else {
        globalFlag_.flag_ &= ~0x4;
    }
}

THUMB bool status::HaveStatusInfo::unkfunc_dqv_02010380()
{
    if (globalFlag_.flag_ & 0x4) {
        return 1;
    }
    return 0;
}

THUMB void status::HaveStatusInfo::setDrawCtrlId(int id)
{
    if (id == -1) {
        this->haveStatus_.getHp();
    }
    this->drawCtrlId_ = id;
}

THUMB void status::HaveStatusInfo::releaseMosyas()
{
    int hp = this->getHp();
    int mp = this->getMp();
    this->haveStatus_.setup(this->index_ & 0xffff, 0);
    this->setHp(hp);
    this->setMp(mp);
}

THUMB void status::HaveStatusInfo::execStartOfBattle()
{
    this->flag_.flag_ = 0;
    this->flag2_.flag_ = 0;
    this->flag3_.flag_ = 0;
    this->clearHpInBattle();
    this->clearMpInBattle();
    this->clearStatusChangeInBattle();
    this->battleFlag_.flag_ = 0;
    globalFlag_.flag_ = 0;
    this->spTargetCount_ = 0;
    this->effectValueMax_ = 0;
    this->effectValueMin_ = 0;
    this->effectCount_ = 0;
}

THUMB int status::HaveStatusInfo::isActionEnable()
{
    if (this->isDeath() != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusSleep) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusSpazz) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusAstoron) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusRest) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusDragoram) == 0) {
        return 1;
    }
    return 0;
}

THUMB int status::HaveStatusInfo::isAttackEnable()
{
    if (isDeath() != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusSleep) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusSpazz) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusAstoron) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusRest) == 0) {
        return 1;
    }
    return 0;
}

THUMB int status::HaveStatusInfo::unkfunc_dqv_02010514()
{
    if (this->statusChange_.isEnable(StatusChange::StatusSleep) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusSpazz) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusAstoron) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusRest) == 0) {
        return 1;
    }
    return 0;
}

THUMB int status::HaveStatusInfo::unkfunc_dqv_0201056c()
{
    if (isDeath() != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusSleep) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusSpazz) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusAstoron) != 0) {
        return 0;
    }
    if (this->statusChange_.isEnable(StatusChange::StatusRest) == 0) {
        return 1;
    }
    return 0;
}
