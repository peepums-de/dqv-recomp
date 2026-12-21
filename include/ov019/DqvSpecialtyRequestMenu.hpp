#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// Dragon Quest V (overlay 19, DQV's own; the names are ours): someone in a
// town asks for a specialty (items 0xC8, 0xD6, 0xFB); the town's own
// specialty (data_020f2490) decides the answer
struct DqvSpecialtyRequestMenu : menu::MenuBase {
    int again_;                                 // 0x1C  1: show message_ next
    int town_;                                  // 0x20  the town's index in data_020f2490
    int message_;                               // 0x24  the next message, 0 none
    short item_;                                // 0x28  the town's specialty, 0 none
    short wanted_;                              // 0x2A  the item asked for
    menu::MenuItem menuItem_;                   // 0x2C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int findRecord();
};

extern DqvSpecialtyRequestMenu data_ov019_0218324c;
