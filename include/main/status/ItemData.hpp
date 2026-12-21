#pragma once
#include <globaldefs.h>

namespace status{
    struct ItemData {
        unsigned short index_;                  // DQV: 16 bits (DQIV: a byte, then equip_, count_ a short)
        unsigned char count_;
        unsigned char equip_;
        ItemData();
        ~ItemData();
        void clear();
        void setEquip(bool on);                 // DQV: equip_ holds flags; bit 0 equipped
        bool isEquip();
        void setCurse(bool on);                 // DQV: bit 1, cursed
        bool isCurse();

    };
}