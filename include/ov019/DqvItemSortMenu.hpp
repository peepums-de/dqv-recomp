#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQV (ov019 0x02176CF8, vtable 0x021801CC; the name is ours): sorting the
// bag (mode_ 0: by kind or by name) or a member's items (mode_ 1, the last
// entry sorts everyone's); DQIV's TownMenu_OPERATION_ROOT asked itself
struct DqvItemSortMenu : menu::MenuBase
{
    short list_[9];                         /* 0x1C  the members who can sort, then the party's size */
    char count_;                            /* 0x2E */
    char mode_;                             /* 0x2F  0 the bag, 1 the members, 2 done */
    menu::MenuItem menuItem_;               /* 0x30 */
    CursorMoveGridLoop navigator_;          /* 0x94 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void sortSack();
    void sortCharaItems();
};

extern DqvItemSortMenu data_ov019_021836f8;
