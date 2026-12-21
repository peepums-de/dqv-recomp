// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ITEM/TownMenuItemUseManager.cpp, changed to DQV's
// DQV: the object is defined with the menus; four items close the menu by
// default; one more item check (unkfunc_dqv_ov019_021789b4) for the screens.
#include "ov016/TownMenu_ITEM/TownMenuItemUseManager.hpp"

THUMB TownMenuItemUseManager* TownMenuItemUseManager::getSingleton()
{
    return &gTownMenuItemUseManager;
}

THUMB bool TownMenuItemUseManager::getDefaultCloseMenuItem(int item)
{
    if (item == 0xa3) {
        return true;
    }
    if (item == 0xaa) {
        return true;
    }
    if (item == 0xc3) {
        return true;
    }
    if (item == 0xc6) {
        return true;
    }
    return false;
}

THUMB int unkfunc_dqv_ov019_021789b4(int item)
{
    if (item == 0xdd || item == 0xe2 || item == 0xec || item == 0xe1) {
        return 1;
    }
    return 0;
}
