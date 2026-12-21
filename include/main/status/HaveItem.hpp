#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/BaseHaveItem.hpp"
#include "main/status/ItemData.hpp"

namespace status{
    struct HaveItem : BaseHaveItem {
        ItemData itemArray_[12];
        static int sortOn_;                     // DQV: sortEquipment does nothing while 0 (ov019 sets it)
        HaveItem();
        ~HaveItem();
        void setup(int index);                  // DQV: from the saved party member's items
        void store(int index);                  // DQV: back into them
        virtual void clear();
        virtual int add(int index);
        virtual int del(int ctrlId);
        virtual void sortEquipment();           // DQV: virtual (BaseHaveItem's fourth)
        int getEquipItem(int type, int nth);    // DQV: the nth equipped item of a type
        bool isEquipItem(int itemIndex);        // DQV: whether that item is equipped
        int isSpace();
        bool isCurseItem();                     // DQV: any item carried cursed

    };
}
