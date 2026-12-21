// Dragon Quest V: from DQIV-DECOMP's src/ov016/MenuTemplate/MenuTemplate_town.cpp, changed to
// DQV's (ov019): the item command and party layouts moved, five DQIV
// layouts gone.
#pragma ipa file
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"

// DQV: the layouts, defined in the order that makes mwcc (a heapsort by size)
// lay them out as DQV has them (tools/heap_order.py)
static MENUITEM_DATA s_TOWN_OP_EFFECTVOL_menu[] = {
    {1, 2, 88, 66, 16, 16},
    {1, 2, 120, 66, 16, 16},
    {1, 2, 152, 66, 16, 16},
    {1, 2, 184, 66, 16, 16},
    {1, 2, 216, 66, 16, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuItemSelectHalfChara_menu[] = {
    {1, 2, 20, 128, 32, 24},
    {1, 2, 60, 128, 32, 24},
    {1, 2, 100, 128, 32, 24},
    {1, 2, 140, 128, 32, 24},
    {1, 2, 180, 128, 32, 24},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuItemSelectChara_menu[] = {
    {1, 2, 20, 88, 32, 24},
    {1, 2, 60, 88, 32, 24},
    {1, 2, 100, 88, 32, 24},
    {1, 2, 140, 88, 32, 24},
    {1, 2, 180, 88, 32, 24},
    {1, 2, 20, 128, 32, 24},
    {1, 2, 60, 128, 32, 24},
    {1, 2, 100, 128, 32, 24},
    {1, 2, 140, 128, 32, 24},
    {1, 2, 180, 128, 32, 24},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuItemCommand_menuOnlyShow[] = {
    {1, 2, 16, 112, 64, 16},
    {1, 2, 96, 112, 64, 16},
    {1, 2, 176, 112, 64, 16},
    {1, 2, 16, 136, 64, 16},
    {1, 2, 96, 136, 64, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuItemCommand_menuALL[] = {
    {1, 2, 16, 112, 64, 16},
    {1, 2, 96, 112, 64, 16},
    {1, 2, 176, 112, 64, 16},
    {1, 2, 16, 136, 64, 16},
    {1, 2, 96, 136, 64, 16},
    {1, 2, 176, 136, 64, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuTacticsSelectTC_menu[] = {
    {1, 2, 28, 8, 56, 24},
    {1, 2, 92, 8, 56, 24},
    {1, 2, 156, 8, 56, 24},
    {1, 2, 28, 40, 56, 24},
    {1, 2, 92, 40, 56, 24},
    {1, 2, 156, 40, 56, 24},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuRootIcon_menu[] = {
    {1, 2, 64, 96, 72, 32},
    {1, 2, 136, 96, 72, 32},
    {1, 2, 64, 128, 72, 32},
    {1, 2, 136, 128, 72, 32},
    {1, 2, 64, 160, 72, 32},
    {1, 2, 136, 160, 72, 32},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuTacticsSelectChara_menu[] = {
    {1, 2, 20, 88, 32, 24},
    {1, 2, 60, 88, 32, 24},
    {1, 2, 100, 88, 32, 24},
    {1, 2, 140, 88, 32, 24},
    {1, 2, 180, 88, 32, 24},
    {1, 2, 20, 128, 32, 24},
    {1, 2, 60, 128, 32, 24},
    {1, 2, 100, 128, 32, 24},
    {1, 2, 140, 128, 32, 24},
    {1, 2, 180, 128, 32, 24},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuTacticsSelectHalfChara_menu[] = {
    {1, 2, 20, 128, 32, 24},
    {1, 2, 60, 128, 32, 24},
    {1, 2, 100, 128, 32, 24},
    {1, 2, 140, 128, 32, 24},
    {1, 2, 180, 128, 32, 24},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuPageTargetChara_menu[] = {
    {1, 2, 12, 12, 112, 56},
    {1, 2, 132, 12, 112, 56},
    {1, 2, 12, 76, 112, 56},
    {1, 2, 132, 76, 112, 56},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuTacticsBoxUp_menu[] = {
    {1, 2, 16, 136, 86, 16},
    {1, 2, 112, 136, 86, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuSelectCharaIcon_menu[] = {
    {1, 2, 20, 12, 104, 24},
    {1, 2, 140, 12, 104, 24},
    {1, 2, 20, 44, 104, 24},
    {1, 2, 140, 44, 104, 24},
    {1, 2, 20, 76, 104, 24},
    {1, 2, 140, 76, 104, 24},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuItemCommand_menuOnlyEq[] = {
    {1, 2, 16, 112, 64, 16},
    {1, 2, 96, 112, 64, 16},
    {1, 2, 176, 112, 64, 16},
    {1, 2, 16, 136, 64, 16},
    {1, 2, 96, 136, 64, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_TOWN_OPERATION_menu_op[] = {
    {1, 2, 32, 60, 86, 16},
    {1, 2, 128, 60, 86, 16},
    {1, 2, 32, 84, 86, 16},
    {1, 2, 128, 84, 86, 16},
    {1, 2, 32, 108, 86, 16},
    {1, 2, 128, 108, 86, 16},
    {1, 2, 32, 132, 86, 16},
    {1, 2, 128, 132, 86, 16},
    {1, 2, 32, 156, 86, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_TOWN_OP_BGMVOL_menu[] = {
    {1, 2, 88, 42, 16, 16},
    {1, 2, 120, 42, 16, 16},
    {1, 2, 152, 42, 16, 16},
    {1, 2, 184, 42, 16, 16},
    {1, 2, 216, 42, 16, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuItemCommand_menuNone[] = {
    {1, 2, 16, 112, 64, 16},
    {1, 2, 96, 112, 64, 16},
    {1, 2, 176, 112, 64, 16},
    {1, 2, 16, 136, 64, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_TOWN_OP_BATTLE_menu[] = {
    {1, 2, 88, 138, 16, 16},
    {1, 2, 120, 138, 16, 16},
    {1, 2, 152, 138, 16, 16},
    {1, 2, 184, 138, 16, 16},
    {1, 2, 216, 138, 16, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuSelectMagic_menu[] = {
    {1, 2, 20, 12, 96, 16},
    {1, 2, 140, 12, 96, 16},
    {1, 2, 20, 36, 96, 16},
    {1, 2, 140, 36, 96, 16},
    {1, 2, 20, 60, 96, 16},
    {1, 2, 140, 60, 96, 16},
    {1, 2, 20, 84, 96, 16},
    {1, 2, 140, 84, 96, 16},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_townMenuTwoButtons_menu[] = {
    {1, 2, 20, 108, 104, 24},
    {1, 2, 140, 108, 104, 24},
    {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_TOWN_ICON32_5x2_menu[] = {
    {1, 2, 20, 116, 32, 24},
    {1, 2, 60, 116, 32, 24},
    {1, 2, 100, 116, 32, 24},
    {1, 2, 140, 116, 32, 24},
    {1, 2, 180, 116, 32, 24},
    {1, 2, 20, 156, 32, 24},
    {1, 2, 60, 156, 32, 24},
    {1, 2, 100, 156, 32, 24},
    {1, 2, 140, 156, 32, 24},
    {1, 2, 180, 156, 32, 24},
    {0xff, 0xff, 0, 0, 0, 0},
};

THUMB void MenuTemplate_town::TOWN_OPERATION(menu::MenuItem* menuitem, int active, int max)
{
    menuitem->setMenuItem(s_TOWN_OPERATION_menu_op, 2, 5, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::TOWN_ICON32_5x2(menu::MenuItem* menuitem, int active, int max)
{
    menuitem->setMenuItem(s_TOWN_ICON32_5x2_menu, 5, 2, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::TOWN_OP_BGMVOL(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_TOWN_OP_BGMVOL_menu, 5, 1, 5);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::TOWN_OP_EFFECTVOL(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_TOWN_OP_EFFECTVOL_menu, 5, 1, 5);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::TOWN_OP_BATTLE(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_TOWN_OP_BATTLE_menu, 5, 1, 5);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::townMenuRootIcon(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_townMenuRootIcon_menu, 2, 3, 6);
    menuitem->active_ = active;
}

// DQV: not called (its layout stays in the overlay)
THUMB void MenuTemplate_town::townMenuSelectCharaIcon(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_townMenuSelectCharaIcon_menu, 2, 3, 6);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::townMenuItemCommand(menu::MenuItem* menuitem, int flagItemCommand, int active)
{
    switch (flagItemCommand) {
        case 0:
            menuitem->setMenuItem(s_townMenuItemCommand_menuNone, 3, 2, 4);
            menuitem->active_ = active;
            break;
        case 1:
            menuitem->setMenuItem(s_townMenuItemCommand_menuOnlyEq, 3, 2, 5);
            menuitem->active_ = active;
            break;
        case 2:
            menuitem->setMenuItem(s_townMenuItemCommand_menuOnlyShow, 3, 2, 5);
            menuitem->active_ = active;
            break;
        case 3:
            menuitem->setMenuItem(s_townMenuItemCommand_menuALL, 3, 2, 6);
            menuitem->active_ = active;
            break;
    }
}

THUMB void MenuTemplate_town::townMenuTacticsSelectChara(menu::MenuItem* menuitem, int max, int active, int x, int y)
{
    if (x != -1 && y != -1) {
        for (int i = 0; i < 10; i++) {
            setMenuItemPosition(&s_townMenuTacticsSelectChara_menu[i], x, y);
        }
    }
    menuitem->setMenuItem(s_townMenuTacticsSelectChara_menu, 5, 2, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::townMenuTacticsSelectHalfChara(menu::MenuItem* menuitem, int max, int active, int x, int y)
{
    if (x != -1 && y != -1) {
        for (int i = 0; i < 10; i++) {
            setMenuItemPosition(&s_townMenuTacticsSelectHalfChara_menu[i], x, y);
        }
    }
    menuitem->setMenuItem(s_townMenuTacticsSelectHalfChara_menu, 5, 1, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::townMenuItemSelectChara(menu::MenuItem* menuitem, int max, int active)
{
    menuitem->setMenuItem(s_townMenuItemSelectChara_menu, 5, 2, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::townMenuItemSelectHalfChara(menu::MenuItem* menuitem, int max, int active)
{
    menuitem->setMenuItem(s_townMenuItemSelectHalfChara_menu, 5, 1, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::townMenuTacticsSelectTC(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_townMenuTacticsSelectTC_menu, 3, 2, 6);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::townMenuPageTargetChara(menu::MenuItem* menuitem, int max, int active)
{
    menuitem->setMenuItem(s_townMenuPageTargetChara_menu, 2, 2, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_town::townMenuTacticsBoxUp(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_townMenuTacticsBoxUp_menu, 2, 1, 2);
    menuitem->active_ = active;
}

// DQV: two wide buttons side by side
THUMB void MenuTemplate_town::townMenuTwoButtons(menu::MenuItem* menuitem)
{
    menuitem->setMenuItem(s_townMenuTwoButtons_menu, 2, 1, 2);
}

THUMB void MenuTemplate_town::townMenuSelectMagic(menu::MenuItem* menuitem, int max, int active)
{
    menuitem->setMenuItem(s_townMenuSelectMagic_menu, 2, 4, max);
    menuitem->active_ = active;
}
