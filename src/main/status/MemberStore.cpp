// Dragon Quest V: not in DQIV (main 0x02032718-0x02032FEC). A party
// member's saved record (g_MemberStore): filled from the character's init
// data, its stats as the menus show them, its curse and poison flags.
#include "main/status/MemberStore.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/DssUtils.hpp"

THUMB MemberStore::MemberStore()
    : unk_26(0)
{
}

THUMB MemberStore::~MemberStore()
{
}

THUMB void MemberStore::setup(int name, int kind, int index, int copy)
{
    if (kind == 0) {
        return;
    }
    unk_26 = 0;
    unk_00 = index;
    charaIndex_ = kind;
    CharacterInitRecord* record = CharacterInitData::get(charaIndex_);
    status_.clear();
    if (record->unk_04 != 0) {
        unsigned char text = copy + record->unk_04;
        unk_02 = text;
        if (name) {
            setCopyName(charaIndex_, copy);
        }
    } else {
        unsigned char text = index;
        unk_02 = text;
        if (name) {
            if (index != kind && (kind == 0x3A || kind == 0x3B || kind == 0x52)) {
                unk_02 = kind;
            }
            TextAPI::extractText(name_, 0x200, 0x50000000, unk_02 + 0x1F4);
            int stat = TextAPI::getMacroStat();
            if (stat & 1) {
                unk_20 = 0;
            }
            if (stat & 2) {
                unk_20 = 1;
            }
        }
    }
    unsigned char level = record->level_;
    status_.level_ = level;
    status_.setStrength((unsigned char)record->strength_);
    status_.setAgility((unsigned char)record->agility_);
    status_.setProtection((unsigned char)record->protection_);
    status_.setWisdom((unsigned char)record->wisdom_);
    status_.setLuck((unsigned char)record->luck_);
    unsigned short hp = record->hp_;
    status_.setHpMax(hp);
    status_.setHp(hp);
    unsigned short mp = record->mp_;
    status_.setMpMax(mp);
    status_.setMp(mp);
    status_.exp_ = record->exp_;
    haveItem_.clear();
    if (record->item_[0]) {
        haveItem_.sort(haveItem_.add(record->item_[0]));
    }
    if (record->item_[1]) {
        haveItem_.sort(haveItem_.add(record->item_[1]));
    }
    if (record->item_[2]) {
        haveItem_.sort(haveItem_.add(record->item_[2]));
    }
    if (record->item_[3]) {
        haveItem_.sort(haveItem_.add(record->item_[3]));
    }
    haveAction_.clear();
    haveAction_.setup(unk_00, 1);
    haveAction_.level_ = level;
    int battle;
    int usually;
    battle = record->battleAction_[0];
    usually = record->usuallyAction_[0];
    if (battle || usually) {
        haveAction_.add(battle, usually, 1);
    }
    battle = record->battleAction_[1];
    usually = record->usuallyAction_[1];
    if (battle || usually) {
        haveAction_.add(battle, usually, 1);
    }
    battle = record->battleAction_[2];
    usually = record->usuallyAction_[2];
    if (battle || usually) {
        haveAction_.add(battle, usually, 1);
    }
    battle = record->battleAction2_[0];
    usually = record->usuallyAction2_[0];
    if (battle || usually) {
        haveAction_.add(battle, usually, 1);
    }
    battle = record->battleAction2_[1];
    usually = record->usuallyAction2_[1];
    if (battle || usually) {
        haveAction_.add(battle, usually, 1);
    }
    battle = record->battleAction2_[2];
    usually = record->usuallyAction2_[2];
    if (battle || usually) {
        haveAction_.add(battle, usually, 1);
    }
    battle = record->battleAction2_[3];
    usually = record->usuallyAction2_[3];
    if (battle || usually) {
        haveAction_.add(battle, usually, 1);
    }
    battle = record->battleAction2_[4];
    usually = record->usuallyAction2_[4];
    if (battle || usually) {
        haveAction_.add(battle, usually, 1);
    }
    haveEquipment_.setup(&haveItem_);
    unk_24 = 5;
}

THUMB void MemberStore::setCopyName(int kind, int copy)
{
    if (kind == 0x3A || kind == 0x3B || kind == 0x52) {
        return;
    }
    unk_02 = copy + CharacterInitData::get(kind)->unk_04;
    TextAPI::extractText(name_, 0x200, 0x50000000, unk_02 + 0x258);
    int stat = TextAPI::getMacroStat();
    if (stat & 1) {
        unk_20 = 0;
    }
    if (stat & 2) {
        unk_20 = 1;
    }
}

THUMB void MemberStore::setName(const char* name)
{
    dss::strcpy(name_, name);
}

THUMB int MemberStore::getAttack()
{
    haveEquipment_.recalculateStats();
    int attack = status_.strength_ + haveEquipment_.attack_;
    if (haveEquipment_.isEquipItem(0x42)) {
        attack = 0x45;
    }
    return attack;
}

THUMB int MemberStore::getDefence()
{
    haveEquipment_.recalculateStats();
    int defence = status_.protection_ + haveEquipment_.defence_;
    if (haveEquipment_.isEquipItem(0x17)) {
        defence = 0;
    }
    if (haveEquipment_.isEquipItem(0x75)) {
        defence = 0;
    }
    if (haveEquipment_.isEquipItem(0x42)) {
        defence = 0x36;
    }
    return defence;
}

THUMB int MemberStore::getStrength()
{
    haveEquipment_.recalculateStats();
    return dss::clamp(0, status_.strength_ + haveEquipment_.strength_, 0xFF);
}

THUMB int MemberStore::getAgility()
{
    haveEquipment_.recalculateStats();
    int agility = status_.agility_ + haveEquipment_.agility_;
    if (haveEquipment_.isEquipItem(0x71)) {
        agility = 0;
    }
    if (haveEquipment_.isEquipItem(0x42)) {
        agility = 0x2B;
    }
    if (haveEquipment_.isEquipItem(0x9B)) {
        int base = status_.agility_;
        haveEquipment_.recalculateStats();
        agility = haveEquipment_.agility_ + base * 2;
    }
    return dss::clamp(0, agility, 0xFF);
}

THUMB int MemberStore::getProtection()
{
    return dss::clamp(0, (int)status_.protection_, 0xFF);
}

THUMB int MemberStore::getWisdom()
{
    haveEquipment_.recalculateStats();
    int wisdom = status_.wisdom_ + haveEquipment_.wisdom_;
    if (haveEquipment_.isEquipItem(0x94)) {
        haveEquipment_.recalculateStats();
        wisdom = status_.wisdom_ + haveEquipment_.wisdom_ + 15;
    }
    return dss::clamp(0, wisdom, 0xFF);
}

THUMB int MemberStore::getLuck()
{
    haveEquipment_.recalculateStats();
    return dss::clamp(0, status_.luck_ + haveEquipment_.luck_, 0xFF);
}

THUMB int MemberStore::getIconIndex()
{
    CharacterInitRecord* record = CharacterInitData::get(charaIndex_);
    if (charaIndex_ == 1) {
        if (data_020d4718.unk_04 == 1) {
            return 0xC8;
        }
        return 0xC9;
    }
    if (charaIndex_ == 7 && haveEquipment_.isEquipItem(0x45)) {
        return 0xDD;
    }
    if (charaIndex_ == 0xD) {
        return status::HaveStatusInfo::unkfunc_dqv_0200e2ec();
    }
    if (charaIndex_ == 0xE) {
        return status::HaveStatusInfo::unkfunc_dqv_0200e32c();
    }
    return record->unk_30;
}

THUMB int MemberStore::unkfunc_02032c7c()
{
    CharacterInitRecord* record = CharacterInitData::get(charaIndex_);
    if (charaIndex_ == 0xD) {
        return status::HaveStatusInfo::unkfunc_dqv_0200e26c();
    }
    if (charaIndex_ == 0xE) {
        return status::HaveStatusInfo::unkfunc_dqv_0200e2ac();
    }
    return record->unk_4f;
}

THUMB int MemberStore::unkfunc_02032ccc()
{
    return CharacterInitData::get(charaIndex_)->unk_4e;
}

THUMB int MemberStore::getType()
{
    return CharacterInitData::get(charaIndex_)->getType();
}

THUMB unsigned char MemberStore::getLevelMax()
{
    return CharacterInitData::get(charaIndex_)->levelMax_;
}

THUMB unsigned short MemberStore::getMonsterID()
{
    return CharacterInitData::get(charaIndex_)->monsterID;
}

THUMB unsigned short MemberStore::unkfunc_02032d94()
{
    return CharacterInitData::get(charaIndex_)->unk_32;
}

THUMB int MemberStore::unkfunc_02032dc4()
{
    return CharacterInitData::get(charaIndex_)->unk_38;
}

THUMB unsigned short MemberStore::unkfunc_02032df4()
{
    return CharacterInitData::get(charaIndex_)->unk_34;
}

THUMB void MemberStore::setCurse1(int flag)
{
    if (flag) {
        unk_26 |= 1;
    } else {
        unk_26 &= ~1;
    }
}

THUMB int MemberStore::isCurse1()
{
    return (unk_26 & 1) != 0;
}

THUMB void MemberStore::setCurse2(int flag)
{
    if (flag) {
        unk_26 |= 2;
    } else {
        unk_26 &= ~2;
    }
}

THUMB int MemberStore::isCurse2()
{
    return (unk_26 & 2) ? 1 : 0;
}

THUMB void MemberStore::setPoison(int flag)
{
    if (flag) {
        unk_26 |= 4;
    } else {
        unk_26 &= ~4;
    }
}

THUMB int MemberStore::isPoison()
{
    return (unk_26 & 4) ? 1 : 0;
}

THUMB void MemberStore::setPoison2(int flag)
{
    if (flag) {
        unk_26 |= 8;
    } else {
        unk_26 &= ~8;
    }
}

THUMB int MemberStore::isPoison2()
{
    return (unk_26 & 8) ? 1 : 0;
}

THUMB void MemberStore::setCopy(int copy, int flag)
{
    if (flag) {
        switch (copy) {
        case 0:
            unk_26 |= 0x10;
            break;
        case 1:
            unk_26 |= 0x20;
            break;
        case 2:
            unk_26 |= 0x40;
            break;
        case 3:
            unk_26 |= 0x80;
            break;
        }
    } else {
        switch (getCopy()) {
        case 0:
            unk_26 &= ~0x10;
            break;
        case 1:
            unk_26 &= ~0x20;
            break;
        case 2:
            unk_26 &= ~0x40;
            break;
        case 3:
            unk_26 &= ~0x80;
            break;
        }
    }
}

THUMB int MemberStore::getCopy()
{
    if (unk_26 & 0x10) {
        return 0;
    }
    if (unk_26 & 0x20) {
        return 1;
    }
    if (unk_26 & 0x40) {
        return 2;
    }
    if (unk_26 & 0x80) {
        return 3;
    }
    return 0;
}
