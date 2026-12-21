// Dragon Quest V: from DQIV-DECOMP's src/main/status/ItemData.cpp, changed to DQV's
#include "main/status/ItemData.hpp"


THUMB status::ItemData::ItemData()

{
  this->index_ = '\0';
  this->count_ = 0;
  this->equip_ = '\0';
  return;
}

THUMB status::ItemData::~ItemData()
{
  return;
}

THUMB void status::ItemData::clear()
{
	this->index_ = 0;
	this->count_ = 0;
	this->equip_ = 0;
	return;
}

// DQV: equip_ holds flags; bit 0 equipped
THUMB void status::ItemData::setEquip(bool on)
{
    if (on) {
        this->equip_ |= 1;
    } else {
        this->equip_ &= ~1;
    }
}

THUMB bool status::ItemData::isEquip()
{
    return (this->equip_ & 1) ? true : false;
}

// DQV: bit 1, cursed
THUMB void status::ItemData::setCurse(bool on)
{
    if (on) {
        this->equip_ |= 2;
    } else {
        this->equip_ &= ~2;
    }
}

THUMB bool status::ItemData::isCurse()
{
    if (this->equip_ & 2) {
        return true;
    }
    return false;
}
