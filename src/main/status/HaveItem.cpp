// Dragon Quest V: from DQIV-DECOMP's src/main/status/HaveItem.cpp, changed to DQV's
#include "main/status/HaveItem.hpp"
#include "main/status/ExcelParam.hpp"
#include "main/param/Param.hpp"
#include "main/status/UseItem.hpp"

#include "main/status/MemberStore.hpp"

int status::HaveItem::sortOn_ = 1;

THUMB status::HaveItem::HaveItem() {
    this->item_ = this->itemArray_;
    this->itemMax_ = 12;
    this->clear();
}

THUMB status::HaveItem::~HaveItem() {
    return;
}

// DQV: the member's items as saved (DQIV: the starting equipment)
THUMB void status::HaveItem::setup(int index) {
    this->clear();
    HaveItem* saved = &g_MemberStore[index].haveItem_;
    *this = *saved;
}

THUMB void status::HaveItem::store(int index) {
    g_MemberStore[index].haveItem_ = *this;
}

THUMB void status::HaveItem::clear()
{
    BaseHaveItem::clear();  // DQV: the entries' clear resets the flags too
}

THUMB int status::HaveItem::add(int index){
    return BaseHaveItem::addOne(index);
}

THUMB int status::HaveItem::del(int ctrlId)
{
  int iVar1 = delOne(ctrlId);
  sortEquipment();
  return iVar1;
}

#if 0  // not in DQV: never used, its linker removed it (isEquipment is in another file)
THUMB void status::HaveItem::sort(int index) {
    if (index != -1) {
        this->item_[index].equip_ = 1;
        sortEquipment();
    }
}

THUMB void status::HaveItem::setEquipmentForTest(int index)
{
    if (index != -1)
        this->item_[index].equip_ = 1;
}

THUMB void status::HaveItem::sortEquipmentForTest(int index) {
    item_[index].equip_ = 0;
    sortEquipment();
}

THUMB void status::HaveItem::resetEquipmentWithItemIndex(int itemIndex)
{
    int offset = 0;

    for (int i = 0; i < getCount(); i++, offset += 4) {
        ItemData* items = this->item_;
        if (items[i].equip_ != 0) {
            if (items[i].index_ == itemIndex) {
                sortEquipmentForTest(i);
                return;
            }
        }
    }
    return;
}

THUMB int status::HaveItem::isEquipment(int index)
{
    return this->item_[index].equip_;
}
#endif

THUMB void status::HaveItem::sortEquipment() {
    if (sortOn_ == 0) {
        return;
    }
    ItemData sp18[12];
    unsigned int targetIdx;

    for (int i = 0; i < 12; i++) {
        sp18[i].index_ = 0;
    }

    targetIdx = 0;
    for (int j = 0; j < 12; j++) {
        if (this->item_[j].index_ != 0 && this->item_[j].isEquip()) {
            if (status::UseItem::getItemType(this->item_[j].index_) == 0) {
                sp18[targetIdx++] = this->item_[j];
                this->item_[j].index_ = 0;
            }
        }
    }
    for (int j = 0; j < 12; j++) {
        if (this->item_[j].index_ != 0 && this->item_[j].isEquip()) {
            if (status::UseItem::getItemType(this->item_[j].index_) == 1) {
                sp18[targetIdx++] = this->item_[j];
                this->item_[j].index_ = 0;
            }
        }
    }
    for (int j = 0; j < 12; j++) {
        if (this->item_[j].index_ != 0 && this->item_[j].isEquip()) {
            if (status::UseItem::getItemType(this->item_[j].index_) == 2) {
                sp18[targetIdx++] = this->item_[j];
                this->item_[j].index_ = 0;
            }
        }
    }
    for (int j = 0; j < 12; j++) {
        if (this->item_[j].index_ != 0 && this->item_[j].isEquip()) {
            if (status::UseItem::getItemType(this->item_[j].index_) == 3) {
                sp18[targetIdx++] = this->item_[j];
                this->item_[j].index_ = 0;
            }
        }
    }
    for (int j = 0; j < 12; j++) {
        if (this->item_[j].index_ != 0 && this->item_[j].isEquip()) {
            if (status::UseItem::getItemType(this->item_[j].index_) == 4) {
                sp18[targetIdx++] = this->item_[j];
                this->item_[j].index_ = 0;
            }
        }
    }
    for (int j = 0; j < 12; j++) {
        if (this->item_[j].index_ != 0) {
            sp18[targetIdx++] = this->item_[j];
            this->item_[j].index_ = 0;
        }
    }
    for (int i = 0; i < 12; i++) {
        if (sp18[i].index_ != 0) {
            this->item_[i] = sp18[i];
        }
    }
}

// DQV: the nth equipped item of a type (0: none)
THUMB int status::HaveItem::getEquipItem(int type, int nth)
{
    int found = 0;
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (isEquipment(i)) {
            int item = getItem(i);
            if (type == status::UseItem::getItemType(item)) {
                if (found == nth) {
                    return item;
                }
                found++;
            }
        }
    }
    return 0;
}

// DQV: whether that item is equipped
THUMB bool status::HaveItem::isEquipItem(int itemIndex)
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (isEquipment(i) && itemIndex == getItem(i)) {
            return true;
        }
    }
    return false;
}

THUMB int status::HaveItem::isSpace() {
    if (getCount() < 0xC) {
        return 1;
    }
    return 0;
}

// DQV: whether any item carried is cursed
THUMB bool status::HaveItem::isCurseItem()
{
    for (int i = 0; i < itemMax_; i++) {
        if (item_[i].isCurse()) {
            return true;
        }
    }
    return false;
}
