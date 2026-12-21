// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/riseup/TownRiseupStorage.cpp, changed to DQV's
// DQV keeps six kinds: DQIV's four, a rising 3D effect (type 2) and 32 icon cells (type 5)
// copied onto the heap from one built on the stack.
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/dss/UnkMemory.hpp"

THUMB TownRiseupStorage::TownRiseupStorage()
{
}

THUMB TownRiseupStorage::~TownRiseupStorage()
{
}

// as DQIV-DECOMP: the one-pass loops (cubic_, medal_) stay loops only with this
#pragma push
#pragma opt_removeemptyloops off
THUMB void TownRiseupStorage::initialize()
{
    iconCounter_ = 0;
    spriteCounter_ = 0;
    cubicCounter_ = 0;
    scriptCounter_ = 0;
    type5Counter_ = 0;
    for (unsigned int i = 0; i < 4; i++) {
        icon_[i].enable_ = 0;
    }
    for (unsigned int i = 0; i < 16; i++) {
        sprite_[i].enable_ = 0;
    }
    for (unsigned int i = 0; i < 1; i++) {
        cubic_[i].enable_ = 0;
    }
    for (unsigned int i = 0; i < 2; i++) {
        script_[i].enable_ = 0;
    }
    for (unsigned int i = 0; i < 1; i++) {
        medal_[i].enable_ = 0;
    }
    DqvTownRiseup02129858 riseup;
    type5_ = (DqvTownRiseup02129858*)dssAlloc(&g_appHeap, sizeof(DqvTownRiseup02129858) * 32, 0x20);
    for (unsigned int i = 0; i < 32; i++) {
        dss::memcpy(&type5_[i], &riseup, sizeof(DqvTownRiseup02129858));
        type5_[i].enable_ = 0;
    }
}

#pragma pop

THUMB void TownRiseupStorage::terminate()
{
    dssFree(&g_appHeap, type5_);
}

THUMB TownRiseupBase* TownRiseupStorage::getContainer(int type)
{
    switch (type) {
    case 0:
        iconCounter_++;
        for (unsigned int i = 0; i < 4; i++) {
            if (icon_[i].enable_ == 0) {
                return &icon_[i];
            }
        }
        break;
    case 1:
        spriteCounter_++;
        for (unsigned int i = 0; i < 16; i++) {
            if (sprite_[i].enable_ == 0) {
                return &sprite_[i];
            }
        }
        break;
    case 2:
        cubicCounter_++;
        for (unsigned int i = 0; i < 1; i++) {
            if (cubic_[i].enable_ == 0) {
                return &cubic_[i];
            }
        }
        break;
    case 3:
        scriptCounter_++;
        for (unsigned int i = 0; i < 2; i++) {
            if (script_[i].enable_ == 0) {
                return &script_[i];
            }
        }
        break;
    case 4:
        medalCounter_++;
        for (unsigned int i = 0; i < 1; i++) {
            if (medal_[i].enable_ == 0) {
                return &medal_[i];
            }
        }
        break;
    case 5:
        type5Counter_++;
        for (unsigned int i = 0; i < 32; i++) {
            if (type5_[i].enable_ == 0) {
                return &type5_[i];
            }
        }
        break;
    }
    return NULL;
}

THUMB void TownRiseupStorage::restoreContainer(int type)
{
    switch (type) {
    case 0:
        iconCounter_--;
        break;
    case 1:
        spriteCounter_--;
        break;
    case 2:
        cubicCounter_--;
        break;
    case 3:
        scriptCounter_--;
        break;
    case 4:
        medalCounter_--;
        break;
    case 5:
        type5Counter_--;
        break;
    }
}
