#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// equipment page of the town operation menu
// DQV (ov019 0x02175DFC, vtable 0x02180130): one member's equipment, a
// page per item type (weapon to accessory, then done); the member is the
// player control's, the list holds the member's item positions. Two
// buttons under the list: remove (accessories: remove all, done).
struct TownMenu_OPERATION_EQUIP : menu::MenuBase
{
    int button_;                            /* 0x1C */ // the button the cursor is on (accessories: 1 = done)
    short itemPosList_[12];                 /* 0x20 */
    char itemCount_;                        /* 0x38 */
    char itemType_;                         /* 0x39 */
    menu::MenuItem itemItem_;               /* 0x3C */
    menu::MenuItem buttonItem_;             /* 0xA0 */
    CursorMoveGridLoop itemNavigator_;      /* 0x104 */
    CursorMoveGridLoop buttonNavigator_;    /* 0x110 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setItemTypeList();
    void setEquip();
    void removeEquipment();
    void setAccessory();
};

extern TownMenu_OPERATION_EQUIP gTownMenu_OPERATION_EQUIP;
