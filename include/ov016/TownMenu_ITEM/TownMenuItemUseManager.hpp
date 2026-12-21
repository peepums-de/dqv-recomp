#pragma once
#include "globaldefs.h"

// town item menu: event item used from the item menu (checked by the town scripts)
// DQV (ov019 0x02178988): four items close the menu by default
struct TownMenuItemUseManager
{
    unsigned char eventItem_;               /* 0x0 */
    int eventItemFlag_;                     /* 0x4 */
    int closeMenuFlag_;                     /* 0x8 */

    static TownMenuItemUseManager* getSingleton();
    void setEventItem(unsigned char item) { eventItem_ = item; }
    bool getDefaultCloseMenuItem(int item);
};

extern TownMenuItemUseManager gTownMenuItemUseManager;

int unkfunc_dqv_ov019_021789b4(int item);       // DQV: 1 for items 0xDD, 0xE2, 0xEC and 0xE1 (the town menu screens ask)
