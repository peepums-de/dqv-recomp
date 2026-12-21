#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

namespace status{
    struct HaveItem;

    // DQV: 0x20 bytes (0x0200dcc8-0x0200ded0); the equipment itself is kept in
    // HaveItem (haveItem_), this sums what it adds to the stats
    struct HaveEquipment {
        int unk_00;                             // 0x00
        int unk_04;                             // 0x04 an equipped item the sums leave out once
        int unk_08;                             // 0x08 an item the sums count in place of one of its type
        unsigned char strength_;                // 0x0C
        unsigned char agility_;                 // 0x0D
        unsigned char protection_;              // 0x0E
        unsigned char wisdom_;                  // 0x0F
        unsigned char luck_;                    // 0x10
        unsigned short unk_12;                  // 0x12
        unsigned short unk_14;                  // 0x14
        unsigned short attack_;                 // 0x16
        unsigned short defence_;                // 0x18
        HaveItem* haveItem_;                    // 0x1C
        HaveEquipment();
        ~HaveEquipment();
        void setup(HaveItem* items);
        void clear();
        void removeItem(unsigned int itemIndex);
        int getEquipItem(int type, int nth);    // haveItem_'s
        int isEquipItem(int itemIndex);         // haveItem_'s
        void recalculateStats();
        void calcEffect(int itemIndex, int type);
        static int getAbsoluteValue(int value);
    };
}
