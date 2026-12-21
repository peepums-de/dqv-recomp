#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// Dragon Quest V (overlay 19, DQV's own; the name is ours): naming the
// hero for a new adventure (g_MemberStore[1]), then back to the load menu
struct DqvHeroNameMenu : menu::MenuBase {
    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};
