#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"
#include "main/status/UseActionParam.hpp"

// town operation menu root
// DQV (ov019 0x02175620, vtable 0x021800F8): eight fixed commands; sorting
// is DqvItemSortMenu's and the equipment's member list DqvEquipMemberMenu;
// mode_ 1 is the full recovery, 7 the "quit and save" question; no cancel
// button
struct TownMenu_OPERATION_ROOT : menu::MenuBase
{
    unsigned char mode_;                    /* 0x1C */
    unsigned char abort_;                   /* 0x1D */
    unsigned char saveCount_;               /* 0x1E */
    unsigned char seCount_;                 /* 0x1F */
    unsigned short actionIndex_;            /* 0x20 */
    int saveResult_;                        /* 0x24 */
    int isMantan_;                          /* 0x28 */
    menu::MenuItem menuItem_;               /* 0x2C */
    CursorMoveGridLoop navigator_;          /* 0x90 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void useFullRecovery();
    void openShiftParty();
    void allRecoveryMessage(status::UseActionParam* useActionParam);
    void updateAbortSaveMessage();
};

extern TownMenu_OPERATION_ROOT gTownMenu_OPERATION_ROOT;
