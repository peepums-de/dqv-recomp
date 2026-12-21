// Dragon Quest V: the gold window (overlay 19, DQV's own; the name is ours)
#include "ov019/DqvMoneyMenu.hpp"
#include "main/menu/MenuCommonDraw.hpp"

THUMB void DqvMoneyMenu::menuDraw()
{
    if (hidden_ == 0) {
        drawMoneyWindow(-1, -1, 0);
    }
}

ARM void DqvMoneyMenu::menuUpdate()
{
}

ARM void DqvMoneyMenu::menuExecute()
{
}

ARM void DqvMoneyMenu::menuSetup()
{
}
