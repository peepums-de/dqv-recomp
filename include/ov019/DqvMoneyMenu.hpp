#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// Dragon Quest V (overlay 19, DQV's own; the name is ours): shows the
// party's gold in a window while it is open
struct DqvMoneyMenu : menu::MenuBase {
    signed char hidden_;                        // 0x1C  1: not drawn

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};
