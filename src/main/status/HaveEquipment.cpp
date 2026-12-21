// Dragon Quest V: from DQIV-DECOMP's src/main/status/HaveEquipment.cpp, rewritten as DQV's
// (the equipped items are HaveItem's; recalculateStats sums the four kinds and the
// seven accessories, leaving out one item (unk_04) or counting another in place of
// its type's (unk_08))
#include "main/status/HaveEquipment.hpp"
#include "main/status/HaveItem.hpp"
#include "main/status/UseItem.hpp"

THUMB status::HaveEquipment::HaveEquipment()
{
    this->strength_ = 0;
    this->agility_ = 0;
    this->protection_ = 0;
    this->wisdom_ = 0;
    this->luck_ = 0;
    this->attack_ = 0;
    this->defence_ = 0;
}

THUMB status::HaveEquipment::~HaveEquipment()
{
}

THUMB void status::HaveEquipment::setup(HaveItem* items)
{
    this->haveItem_ = items;
    this->unk_04 = 0;
    this->unk_08 = 0;
}

THUMB void status::HaveEquipment::clear()
{
    this->strength_ = 0;
    this->agility_ = 0;
    this->protection_ = 0;
    this->wisdom_ = 0;
    this->luck_ = 0;
    this->attack_ = 0;
    this->defence_ = 0;
}

THUMB void status::HaveEquipment::removeItem(unsigned int itemIndex)
{
}

THUMB int status::HaveEquipment::getEquipItem(int type, int nth)
{
    return this->haveItem_->getEquipItem(type, nth);
}

THUMB int status::HaveEquipment::isEquipItem(int itemIndex)
{
    return this->haveItem_->isEquipItem(itemIndex);
}

THUMB void status::HaveEquipment::recalculateStats()
{
    this->strength_ = 0;
    this->agility_ = 0;
    this->wisdom_ = 0;
    this->luck_ = 0;
    this->attack_ = 0;
    this->defence_ = 0;
    calcEffect(this->haveItem_->getEquipItem(ITEM_WEAPON, 0), ITEM_WEAPON);
    calcEffect(this->haveItem_->getEquipItem(ITEM_ARMOR, 0), ITEM_ARMOR);
    calcEffect(this->haveItem_->getEquipItem(ITEM_SHIELD, 0), ITEM_SHIELD);
    calcEffect(this->haveItem_->getEquipItem(ITEM_HELMET, 0), ITEM_HELMET);
    calcEffect(this->haveItem_->getEquipItem(ITEM_ACCESSORY, 0), ITEM_ACCESSORY);
    calcEffect(this->haveItem_->getEquipItem(ITEM_ACCESSORY, 1), ITEM_ACCESSORY);
    calcEffect(this->haveItem_->getEquipItem(ITEM_ACCESSORY, 2), ITEM_ACCESSORY);
    calcEffect(this->haveItem_->getEquipItem(ITEM_ACCESSORY, 3), ITEM_ACCESSORY);
    calcEffect(this->haveItem_->getEquipItem(ITEM_ACCESSORY, 4), ITEM_ACCESSORY);
    calcEffect(this->haveItem_->getEquipItem(ITEM_ACCESSORY, 5), ITEM_ACCESSORY);
    calcEffect(this->haveItem_->getEquipItem(ITEM_ACCESSORY, 6), ITEM_ACCESSORY);
}

THUMB void status::HaveEquipment::calcEffect(int itemIndex, int type)
{
    if (this->unk_04 != 0 && this->unk_04 == itemIndex) {
        this->unk_04 = 0;
        return;
    }
    if (this->unk_08 != 0) {
        if (UseItem::getItemType(itemIndex) == UseItem::getItemType(this->unk_08)) {
            itemIndex = this->unk_08;
            this->unk_08 = 0;
        }
        if (itemIndex == 0 && type == UseItem::getItemType(this->unk_08)) {
            itemIndex = this->unk_08;
            this->unk_08 = 0;
        }
    }
    if (itemIndex == 0) {
        return;
    }

    EquipType equipType = UseItem::getEquipType(itemIndex);
    int equipValue = UseItem::getEquipValue(itemIndex);

    switch (equipType) {
    case Strength:
        this->strength_ += equipValue;
        break;
    case Agility:
        if (getAbsoluteValue(equipValue) != 10000) {
            this->agility_ += equipValue;
        }
        break;
    case Wisdom:
        this->wisdom_ += equipValue;
        break;
    case Luck:
        this->luck_ += equipValue;
        break;
    case Attack:
        this->attack_ += equipValue;
        break;
    case Defence:
        this->defence_ += equipValue;
        break;
    }
}

THUMB int status::HaveEquipment::getAbsoluteValue(int value)
{
    if (value < 0) {
        value = -value;
    }
    return value;
}
