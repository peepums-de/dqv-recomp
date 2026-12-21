#include "main/menu/MenuTemplate_Common.hpp"

// DQV: COMMON_ITEM_ICON32_5x1's layout (in DQV's data before COMMON_ITEM_ICON32_2x3's)
static MENUITEM_DATA s_icon32_5x1[] = {
    {1, 2, 0x14, 0x80, 0x20, 0x18},
    {1, 2, 0x3c, 0x80, 0x20, 0x18},
    {1, 2, 0x64, 0x80, 0x20, 0x18},
    {1, 2, 0x8c, 0x80, 0x20, 0x18},
    {1, 2, 0xb4, 0x80, 0x20, 0x18},
    {-1, -1, 0x00, 0x00, 0x00, 0x00},
};

#if 0  // not in DQV: never used, its linker removed it
THUMB void MenuTemplate_Common::TOWN_PAGE_1x1(menu::MenuItem* menuitem, int active, int maxPage, int x, int y)
{
    static MENUITEM_DATA menu[] = {
        {1, 2, 0x06, 0x06, 0x1c, 0x1c},
        {-1, -1, 0x00, 0x00, 0x00, 0x00},
    };
    menuitem->setMenuItem(menu, 1, 1, 1);
    if (maxPage == 0) {
        menuitem->setMenuItem(menu, 1, 1, 0);
        return;
    }
    menuitem->active_ = active;
    menuitem->setBaseXY(x, y);
}
#endif

THUMB void MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(menu::MenuItem* menuitem, int itemMaxCount, int active)
{
    static MENUITEM_DATA menu[] = {
        {1, 2, 0x14, 0x0c, 0x68, 0x18},
        {1, 2, 0x8c, 0x0c, 0x68, 0x18},
        {1, 2, 0x14, 0x2c, 0x68, 0x18},
        {1, 2, 0x8c, 0x2c, 0x68, 0x18},
        {1, 2, 0x14, 0x4c, 0x68, 0x18},
        {1, 2, 0x8c, 0x4c, 0x68, 0x18},
        {-1, -1, 0x00, 0x00, 0x00, 0x00},
    };
    menuitem->setMenuItem(menu, 2, 3, itemMaxCount);
    menuitem->active_ = active;
}

// DQV: five 32x24 icons in a row
THUMB void MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(menu::MenuItem* menuitem, int itemMaxCount, int active)
{
    menuitem->setMenuItem(s_icon32_5x1, 5, 1, itemMaxCount);
    menuitem->active_ = active;
}
