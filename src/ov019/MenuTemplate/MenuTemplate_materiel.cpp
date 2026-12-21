// Dragon Quest V: from DQIV-DECOMP's src/ov016/MenuTemplate/MenuTemplate_materiel.cpp, changed to DQV's
// (YESNO_BUTTON, PAGE_2x1, CELECT_SELL, CHENGEGIFT_5x2, the shop arrows, SelectSex and SelectAetas
// are gone; the unkfunc_dqv_ov019_* templates are DQV's, suretigaiSelectChiaus is DQV's new one.
// MATERIEL_SEXUALITY, MATERIEL_CANCEL, surechigaiViewCommand, DQIV's suretigaiSelectChiaus
// (unkfunc_unused_suretigaiSelectChiaus) and surechigaiSelectSkill are not called: the linker drops
// their code, their tables stay in .data. Their places and the const locals of the last two
// templates give mwcc's .data order, see docs/DECOMP.md)
#pragma ipa file
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

THUMB void MenuTemplate_materiel::MATERIEL_SHOP_ROOT(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[4] = {
        {1, 2, 0xa4, 8, 0x54, 0x10},
        {1, 2, 0xa4, 0x20, 0x54, 0x10},
        {1, 2, 0xa4, 0x38, 0x54, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 3, 3);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_CHURCH_ROOT(menu::MenuItem* menuitem, int maxCommand, int active)
{
    const int x = 68, y = 12, ox = 96, oy = 24, w = 80, h = 16;
    static MENUITEM_DATA menu[7] = {
        {1, 2, x, y, w, h},
        {1, 2, x + ox, y, w, h},
        {1, 2, x, y + oy, w, h},
        {1, 2, x + ox, y + oy, w, h},
        {1, 2, x, y + oy * 2, w, h},
        {1, 2, x + ox, y + oy * 2, w, h},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 3, maxCommand);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_ICON32_5x2_CHURCH(menu::MenuItem* menuitem, int active, int max)
{
    const int X = 20;
    const int Y = 44;
    const int W = 32;
    const int H = 24;
    const int OFFSET_X = 40;
    const int OFFSET_Y = 40;
    static MENUITEM_DATA menu[11] = {
        {1, 2, X, Y, W, H},
        {1, 2, X + OFFSET_X, Y, W, H},
        {1, 2, X + OFFSET_X * 2, Y, W, H},
        {1, 2, X + OFFSET_X * 3, Y, W, H},
        {1, 2, X + OFFSET_X * 4, Y, W, H},
        {1, 2, X, Y + OFFSET_Y, W, H},
        {1, 2, X + OFFSET_X, Y + OFFSET_Y, W, H},
        {1, 2, X + OFFSET_X * 2, Y + OFFSET_Y, W, H},
        {1, 2, X + OFFSET_X * 3, Y + OFFSET_Y, W, H},
        {1, 2, X + OFFSET_X * 4, Y + OFFSET_Y, W, H},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 5, 2, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_BET_COIN(menu::MenuItem* menuitem, int active, int max, int x, int y)
{
    int tab = x - (max - 1) * 8;
    static MENUITEM_DATA menu[7] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 6; i++) {
        menu[i].h = 14;
        menu[i].w = 8;
        menu[i].x = tab + i * 8;
        menu[i].y = y;
    }
    menuitem->setMenuItem(menu, 6, 1, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_POKER_SELECT_CARD(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[6] = {
        {1, 2, 0xc, 0x7a, 0x21, 0x10},
        {1, 2, 0x3c, 0x7a, 0x21, 0x10},
        {1, 2, 0x6c, 0x7a, 0x21, 0x10},
        {1, 2, 0x9c, 0x7a, 0x21, 0x10},
        {1, 2, 0xcc, 0x7a, 0x21, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 5, 1, 5);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_POKER_SELECT_DEAL(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[2] = {
        {1, 2, 0x6d, 0x90, 0x21, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 1, 1);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_POKER_BET_COIN(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[2] = {
        {1, 2, 0xf0, 0x18, 0xa, 0xa},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 1, 2);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_POKER_HI_AND_LOW(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[3] = {
        {1, 2, 0x68, 0x90, 0x20, 0x10},
        {1, 2, 0x68, 0xa8, 0x20, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 2, 2);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_MONSTER_LIST(menu::MenuItem* menuitem, int active, int max)
{
    static MENUITEM_DATA menu[5] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 4; i++) {
        menu[i].x = 12;
        menu[i].y = 14 + i * 24;
        menu[i].w = 162;
        menu[i].h = 16;
    }
    menuitem->setMenuItem(menu, 1, 4, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_GET_UPDOWN(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[3] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 1, 2);
}

THUMB void MenuTemplate_materiel::MATERIEL_DIARY_MENU(menu::MenuItem* menuitem, int num)
{
    static MENUITEM_DATA menu3[4] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    static MENUITEM_DATA menu4[5] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    if (num == 3) {
        for (int i = 0; i < 3; i++) {
            menu3[i].x = 18;
            menu3[i].y = 16 + i * 14;
            menu3[i].w = 140;
            menu3[i].h = 12;
        }
        menuitem->setMenuItem(menu3, 1, 3, 3);
    }
    if (num == 4) {
        for (int i = 0; i < 4; i++) {
            menu4[i].x = 18;
            menu4[i].y = 16 + i * 14;
            menu4[i].w = 140;
            menu4[i].h = 12;
        }
        menuitem->setMenuItem(menu4, 1, 4, 4);
    }
}

THUMB void MenuTemplate_materiel::MATERIEL_DIARY_SELECT(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[4] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 3; i++) {
        menu[i].x = 18;
        menu[i].y = 34 + i * 26;
        menu[i].w = 224;
        menu[i].h = 12;
    }
    menuitem->setMenuItem(menu, 1, 3, 3);
}

THUMB void MenuTemplate_materiel::MATERIEL_DIARY_LOAD(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[4] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 3; i++) {
        menu[i].x = 18;
        menu[i].y = 90 + i * 26;
        menu[i].w = 224;
        menu[i].h = 12;
    }
    menuitem->setMenuItem(menu, 1, 3, 3);
}

// DQV: one line across the bottom screen (the name entry's text, it seems)
THUMB void unkfunc_dqv_ov019_0217d0b8(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[2] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    menu[0].x = 18;
    menu[0].y = 90;
    menu[0].w = 224;
    menu[0].h = 12;
    menuitem->setMenuItem(menu, 1, 1, 1);
}

THUMB void MenuTemplate_materiel::MATERIEL_KEYBOARD_JAP(menu::MenuItem* menuitem)
{
    static const int keyX[11] = {19, 35, 51, 67, 83, 107, 123, 139, 155, 171, 195};
    static int keyY[6] = {85, 97, 109, 121, 133, 145};
    static MENUITEM_DATA menu[67] = {
        {1, 2, keyX[0], keyY[0] - 1, 14, 12},
        {1, 2, keyX[1], keyY[0] - 1, 14, 12},
        {1, 2, keyX[2], keyY[0] - 1, 14, 12},
        {1, 2, keyX[3], keyY[0] - 1, 14, 12},
        {1, 2, keyX[4], keyY[0] - 1, 14, 12},
        {1, 2, keyX[5], keyY[0] - 1, 14, 12},
        {1, 2, keyX[6], keyY[0] - 1, 14, 12},
        {1, 2, keyX[7], keyY[0] - 1, 14, 12},
        {1, 2, keyX[8], keyY[0] - 1, 14, 12},
        {1, 2, keyX[9], keyY[0] - 1, 14, 12},
        {1, 2, keyX[10], keyY[0] - 1, 14, 12},
        {1, 2, keyX[0], keyY[1] - 1, 14, 12},
        {1, 2, keyX[1], keyY[1] - 1, 14, 12},
        {1, 2, keyX[2], keyY[1] - 1, 14, 12},
        {1, 2, keyX[3], keyY[1] - 1, 14, 12},
        {1, 2, keyX[4], keyY[1] - 1, 14, 12},
        {1, 2, keyX[5], keyY[1] - 1, 14, 12},
        {1, 2, keyX[6], keyY[1] - 1, 14, 12},
        {1, 2, keyX[7], keyY[1] - 1, 14, 12},
        {1, 2, keyX[8], keyY[1] - 1, 14, 12},
        {1, 2, keyX[9], keyY[1] - 1, 14, 12},
        {1, 2, keyX[10], keyY[1] - 1, 14, 12},
        {1, 2, keyX[0], keyY[2] - 1, 14, 12},
        {1, 2, keyX[1], keyY[2] - 1, 14, 12},
        {1, 2, keyX[2], keyY[2] - 1, 14, 12},
        {1, 2, keyX[3], keyY[2] - 1, 14, 12},
        {1, 2, keyX[4], keyY[2] - 1, 14, 12},
        {1, 2, keyX[5], keyY[2] - 1, 14, 12},
        {1, 2, keyX[6], keyY[2] - 1, 14, 12},
        {1, 2, keyX[7], keyY[2] - 1, 14, 12},
        {1, 2, keyX[8], keyY[2] - 1, 14, 12},
        {1, 2, keyX[9], keyY[2] - 1, 14, 12},
        {1, 2, keyX[10], keyY[2] - 1, 14, 12},
        {1, 2, keyX[0], keyY[3] - 1, 14, 12},
        {1, 2, keyX[1], keyY[3] - 1, 14, 12},
        {1, 2, keyX[2], keyY[3] - 1, 14, 12},
        {1, 2, keyX[3], keyY[3] - 1, 14, 12},
        {1, 2, keyX[4], keyY[3] - 1, 14, 12},
        {1, 2, keyX[5], keyY[3] - 1, 14, 12},
        {1, 2, keyX[6], keyY[3] - 1, 14, 12},
        {1, 2, keyX[7], keyY[3] - 1, 14, 12},
        {1, 2, keyX[8], keyY[3] - 1, 14, 12},
        {1, 2, keyX[9], keyY[3] - 1, 14, 12},
        {1, 2, keyX[10], keyY[3] - 1, 14, 12},
        {1, 2, keyX[0], keyY[4] - 1, 14, 12},
        {1, 2, keyX[1], keyY[4] - 1, 14, 12},
        {1, 2, keyX[2], keyY[4] - 1, 14, 12},
        {1, 2, keyX[3], keyY[4] - 1, 14, 12},
        {1, 2, keyX[4], keyY[4] - 1, 14, 12},
        {1, 2, keyX[5], keyY[4] - 1, 14, 12},
        {1, 2, keyX[6], keyY[4] - 1, 14, 12},
        {1, 2, keyX[7], keyY[4] - 1, 14, 12},
        {1, 2, keyX[8], keyY[4] - 1, 14, 12},
        {1, 2, keyX[9], keyY[4] - 1, 14, 12},
        {1, 2, keyX[10], keyY[4] - 1, 14, 12},
        {1, 2, keyX[0], keyY[5] - 1, 14, 12},
        {1, 2, keyX[1], keyY[5] - 1, 14, 12},
        {1, 2, keyX[2], keyY[5] - 1, 14, 12},
        {1, 2, keyX[3], keyY[5] - 1, 14, 12},
        {1, 2, keyX[4], keyY[5] - 1, 14, 12},
        {1, 2, keyX[5], keyY[5] - 1, 14, 12},
        {1, 2, keyX[6], keyY[5] - 1, 14, 12},
        {1, 2, keyX[7], keyY[5] - 1, 14, 12},
        {1, 2, keyX[8], keyY[5] - 1, 14, 12},
        {1, 2, keyX[9], keyY[5] - 1, 14, 12},
        {1, 2, keyX[10], keyY[5] - 1, 14, 12},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 11, 6, 66);
}

THUMB void MenuTemplate_materiel::MATERIEL_KEYBOARD_JAP_MESSAGE(menu::MenuItem* menuitem)
{
    static const int keyX[11] = {19, 35, 51, 67, 83, 107, 123, 139, 155, 171, 195};
    static int keyY[6] = {109, 121, 133, 145, 157, 169};
    static MENUITEM_DATA menu[67] = {
        {1, 2, keyX[0], keyY[0] - 1, 14, 12},
        {1, 2, keyX[1], keyY[0] - 1, 14, 12},
        {1, 2, keyX[2], keyY[0] - 1, 14, 12},
        {1, 2, keyX[3], keyY[0] - 1, 14, 12},
        {1, 2, keyX[4], keyY[0] - 1, 14, 12},
        {1, 2, keyX[5], keyY[0] - 1, 14, 12},
        {1, 2, keyX[6], keyY[0] - 1, 14, 12},
        {1, 2, keyX[7], keyY[0] - 1, 14, 12},
        {1, 2, keyX[8], keyY[0] - 1, 14, 12},
        {1, 2, keyX[9], keyY[0] - 1, 14, 12},
        {1, 2, keyX[10], keyY[0] - 1, 14, 12},
        {1, 2, keyX[0], keyY[1] - 1, 14, 12},
        {1, 2, keyX[1], keyY[1] - 1, 14, 12},
        {1, 2, keyX[2], keyY[1] - 1, 14, 12},
        {1, 2, keyX[3], keyY[1] - 1, 14, 12},
        {1, 2, keyX[4], keyY[1] - 1, 14, 12},
        {1, 2, keyX[5], keyY[1] - 1, 14, 12},
        {1, 2, keyX[6], keyY[1] - 1, 14, 12},
        {1, 2, keyX[7], keyY[1] - 1, 14, 12},
        {1, 2, keyX[8], keyY[1] - 1, 14, 12},
        {1, 2, keyX[9], keyY[1] - 1, 14, 12},
        {1, 2, keyX[10], keyY[1] - 1, 14, 12},
        {1, 2, keyX[0], keyY[2] - 1, 14, 12},
        {1, 2, keyX[1], keyY[2] - 1, 14, 12},
        {1, 2, keyX[2], keyY[2] - 1, 14, 12},
        {1, 2, keyX[3], keyY[2] - 1, 14, 12},
        {1, 2, keyX[4], keyY[2] - 1, 14, 12},
        {1, 2, keyX[5], keyY[2] - 1, 14, 12},
        {1, 2, keyX[6], keyY[2] - 1, 14, 12},
        {1, 2, keyX[7], keyY[2] - 1, 14, 12},
        {1, 2, keyX[8], keyY[2] - 1, 14, 12},
        {1, 2, keyX[9], keyY[2] - 1, 14, 12},
        {1, 2, keyX[10], keyY[2] - 1, 14, 12},
        {1, 2, keyX[0], keyY[3] - 1, 14, 12},
        {1, 2, keyX[1], keyY[3] - 1, 14, 12},
        {1, 2, keyX[2], keyY[3] - 1, 14, 12},
        {1, 2, keyX[3], keyY[3] - 1, 14, 12},
        {1, 2, keyX[4], keyY[3] - 1, 14, 12},
        {1, 2, keyX[5], keyY[3] - 1, 14, 12},
        {1, 2, keyX[6], keyY[3] - 1, 14, 12},
        {1, 2, keyX[7], keyY[3] - 1, 14, 12},
        {1, 2, keyX[8], keyY[3] - 1, 14, 12},
        {1, 2, keyX[9], keyY[3] - 1, 14, 12},
        {1, 2, keyX[10], keyY[3] - 1, 14, 12},
        {1, 2, keyX[0], keyY[4] - 1, 14, 12},
        {1, 2, keyX[1], keyY[4] - 1, 14, 12},
        {1, 2, keyX[2], keyY[4] - 1, 14, 12},
        {1, 2, keyX[3], keyY[4] - 1, 14, 12},
        {1, 2, keyX[4], keyY[4] - 1, 14, 12},
        {1, 2, keyX[5], keyY[4] - 1, 14, 12},
        {1, 2, keyX[6], keyY[4] - 1, 14, 12},
        {1, 2, keyX[7], keyY[4] - 1, 14, 12},
        {1, 2, keyX[8], keyY[4] - 1, 14, 12},
        {1, 2, keyX[9], keyY[4] - 1, 14, 12},
        {1, 2, keyX[10], keyY[4] - 1, 14, 12},
        {1, 2, keyX[0], keyY[5] - 1, 14, 12},
        {1, 2, keyX[1], keyY[5] - 1, 14, 12},
        {1, 2, keyX[2], keyY[5] - 1, 14, 12},
        {1, 2, keyX[3], keyY[5] - 1, 14, 12},
        {1, 2, keyX[4], keyY[5] - 1, 14, 12},
        {1, 2, keyX[5], keyY[5] - 1, 14, 12},
        {1, 2, keyX[6], keyY[5] - 1, 14, 12},
        {1, 2, keyX[7], keyY[5] - 1, 14, 12},
        {1, 2, keyX[8], keyY[5] - 1, 14, 12},
        {1, 2, keyX[9], keyY[5] - 1, 14, 12},
        {1, 2, keyX[10], keyY[5] - 1, 14, 12},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 11, 6, 66);
}

// DQV: four rows
THUMB void unkfunc_dqv_ov019_0217d53c(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[5] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 4; i++) {
        menu[i].x = 12;
        menu[i].y = 9 + i * 15;
        menu[i].w = 148;
        menu[i].h = 10;
    }
    menuitem->setMenuItem(menu, 1, 4, 4);
}

THUMB void MenuTemplate_materiel::MATERIEL_SEXUALITY(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[3] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 3; i++) {
        menu[i].x = 108;
        menu[i].y = 90 + i * 16;
        menu[i].w = 32;
        menu[i].h = 10;
    }
    menuitem->setMenuItem(menu, 1, 2, 2);
}

// DQV: four squares in a row
THUMB void unkfunc_dqv_ov019_0217d574(menu::MenuItem* menuitem, int max)
{
    static MENUITEM_DATA menu[5] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 4; i++) {
        menu[i].x = 16 + i * 40;
        menu[i].y = 90;
        menu[i].w = 16;
        menu[i].h = 16;
    }
    menuitem->setMenuItem(menu, 4, 1, max);
}

// DQV: two columns of six small boxes
THUMB void unkfunc_dqv_ov019_0217d5a8(menu::MenuItem* menuitem, int max)
{
    static MENUITEM_DATA menu[13] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int j = 0; j < 6; j++) {
        for (int i = 0; i < 2; i++) {
            menu[j * 2 + i].x = 12 + i * 120;
            menu[j * 2 + i].y = 122 + j * 10;
            menu[j * 2 + i].w = 8;
            menu[j * 2 + i].h = 8;
        }
    }
    menu[9].y += 10;
    menuitem->setMenuItem(menu, 2, 6, max);
}

// DQV: two columns of eight small boxes
THUMB void unkfunc_dqv_ov019_0217d60c(menu::MenuItem* menuitem, int max)
{
    static MENUITEM_DATA menu[17] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int j = 0; j < 8; j++) {
        for (int i = 0; i < 2; i++) {
            menu[j * 2 + i].x = 12 + i * 120;
            menu[j * 2 + i].y = 106 + j * 10;
            menu[j * 2 + i].w = 8;
            menu[j * 2 + i].h = 8;
        }
    }
    menuitem->setMenuItem(menu, 2, 8, max);
}

// DQV: four small boxes in a column
THUMB void unkfunc_dqv_ov019_0217d660(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[5] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 4; i++) {
        menu[i].x = 10;
        menu[i].y = 10 + i * 15;
        menu[i].w = 8;
        menu[i].h = 8;
    }
    menuitem->setMenuItem(menu, 1, 4, 4);
}

THUMB void MenuTemplate_materiel::MATERIEL_CELECT_BUY(menu::MenuItem* menuitem, int active, int max)
{
    static MENUITEM_DATA menu[7] = {
        {1, 2, 0x10, 0xc, 0xe8, 0x10},
        {1, 2, 0x10, 0x24, 0xe8, 0x10},
        {1, 2, 0x10, 0x3c, 0xe8, 0x10},
        {1, 2, 0x10, 0x54, 0xe8, 0x10},
        {1, 2, 0x10, 0x6c, 0xe8, 0x10},
        {1, 2, 0x10, 0x84, 0xe8, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 6, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_ICON32_5x2(menu::MenuItem* menuitem, int active, int max)
{
    const int SHOP_X = 20;
    const int SHOP_Y = 84;
    const int SHOP_W = 32;
    const int SHOP_H = 24;
    const int SHOP_OFFSET_X = 40;
    const int SHOP_OFFSET_Y = 40;
    static MENUITEM_DATA menu[11] = {
        {1, 2, SHOP_X, SHOP_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X + SHOP_OFFSET_X, SHOP_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X + SHOP_OFFSET_X * 2, SHOP_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X + SHOP_OFFSET_X * 3, SHOP_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X + SHOP_OFFSET_X * 4, SHOP_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X, SHOP_Y + SHOP_OFFSET_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X + SHOP_OFFSET_X, SHOP_Y + SHOP_OFFSET_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X + SHOP_OFFSET_X * 2, SHOP_Y + SHOP_OFFSET_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X + SHOP_OFFSET_X * 3, SHOP_Y + SHOP_OFFSET_Y, SHOP_W, SHOP_H},
        {1, 2, SHOP_X + SHOP_OFFSET_X * 4, SHOP_Y + SHOP_OFFSET_Y, SHOP_W, SHOP_H},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 5, 2, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_MONEY_SELECT(menu::MenuItem* menuitem, int active, int digit)
{
    static MENUITEM_DATA menu[7] = {
        {1, 2, 0xb8, 0x59, 0xa, 0xe},
        {1, 2, 0xc2, 0x59, 0xa, 0xe},
        {1, 2, 0xcc, 0x59, 0xa, 0xe},
        {1, 2, 0xd6, 0x59, 0xa, 0xe},
        {1, 2, 0xe0, 0x59, 0xa, 0xe},
        {1, 2, 0xea, 0x59, 0xa, 0xe},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 6, 1, digit);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_COIN_SELECT(menu::MenuItem* menuitem, int active, int digit)
{
    static MENUITEM_DATA menu[7] = {
        {1, 2, 0xb8, 9, 0xa, 0xe},
        {1, 2, 0xc2, 9, 0xa, 0xe},
        {1, 2, 0xcc, 9, 0xa, 0xe},
        {1, 2, 0xd6, 9, 0xa, 0xe},
        {1, 2, 0xe0, 9, 0xa, 0xe},
        {1, 2, 0xea, 9, 0xa, 0xe},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 6, 1, digit);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_PICTUREBOOK_SELECT(menu::MenuItem* menuitem, int active, int max)
{
    const int PICTUREBOOK_RX = 136;
    const int PICTUREBOOK_LX = 24;
    const int PICTUREBOOK_W = 80;
    const int PICTUREBOOK_H = 12;
    static MENUITEM_DATA menu[17] = {
        {1, 2, PICTUREBOOK_LX, 29, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_RX, 29, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_LX, 45, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_RX, 45, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_LX, 61, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_RX, 61, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_LX, 77, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_RX, 77, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_LX, 93, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_RX, 93, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_LX, 109, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_RX, 109, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_LX, 125, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_RX, 125, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_LX, 141, PICTUREBOOK_W, PICTUREBOOK_H},
        {1, 2, PICTUREBOOK_RX, 141, PICTUREBOOK_W, PICTUREBOOK_H},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 8, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_PICTUREBOOK_MONSTERANIME(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[2] = {
        {1, 2, 0xa, 0x2a, 0x80, 0x80},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 1, 1);
    menuitem->active_ = 0;
}

THUMB void MenuTemplate_materiel::MATERIEL_CANCEL(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[2] = {
        {2, -1, 0xe2, 0xa6, 0x1c, 0x1c},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 1, 1);
}

THUMB void MenuTemplate_materiel::shopSellQuantity(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[2] = {
        {1, 2, 0xa4, 0x5c, 0x54, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 1, 1);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::surechigaiRoot(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[6] = {
        {1, 2, 0xc, 0xc, 0x90, 0x10},
        {1, 2, 0xc, 0x20, 0x90, 0x10},
        {1, 2, 0xc, 0x34, 0x90, 0x10},
        {1, 2, 0xc, 0x48, 0x90, 0x10},
        {1, 2, 0xc, 0x5c, 0x90, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 5, 5);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::surechigaiViewCommand(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[3] = {
        {1, 2, 0xc, 0x88, 0x50, 0x10},
        {1, 2, 0x68, 0x88, 0x50, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 1, 2);
    menuitem->active_ = active;
}

THUMB void unkfunc_unused_suretigaiSelectChiaus(menu::MenuItem* menuitem, int active, int max)
{
    static MENUITEM_DATA menu[9] = {
        {1, 2, 0x14, 0x2c, 0x68, 0x18},
        {1, 2, 0x8c, 0x2c, 0x68, 0x18},
        {1, 2, 0x14, 0x4c, 0x68, 0x18},
        {1, 2, 0x8c, 0x4c, 0x68, 0x18},
        {1, 2, 0x14, 0x6c, 0x68, 0x18},
        {1, 2, 0x8c, 0x6c, 0x68, 0x18},
        {1, 2, 0x14, 0x8c, 0x68, 0x18},
        {1, 2, 0x8c, 0x8c, 0x68, 0x18},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 4, max);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::surechigaiSelectObject(menu::MenuItem* menuitem, int active, int max)
{
    static MENUITEM_DATA menu[13] = {
        {1, 2, 0xc, 0x30, 0x20, 0x18},
        {1, 2, 0x34, 0x30, 0x20, 0x18},
        {1, 2, 0x5c, 0x30, 0x20, 0x18},
        {1, 2, 0x84, 0x30, 0x20, 0x18},
        {1, 2, 0xac, 0x30, 0x20, 0x18},
        {1, 2, 0xd4, 0x30, 0x20, 0x18},
        {1, 2, 0xc, 0x58, 0x20, 0x18},
        {1, 2, 0x34, 0x58, 0x20, 0x18},
        {1, 2, 0x5c, 0x58, 0x20, 0x18},
        {1, 2, 0x84, 0x58, 0x20, 0x18},
        {1, 2, 0xac, 0x58, 0x20, 0x18},
        {1, 2, 0xd4, 0x58, 0x20, 0x18},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 6, 2, max);
    menuitem->active_ = active;
}

// DQV: two columns of four
THUMB void MenuTemplate_materiel::suretigaiSelectChiaus(menu::MenuItem* menuitem, int active, int max)
{
    static MENUITEM_DATA menu[9] = {
        {1, 2, 20, 92, 96, 16},
        {1, 2, 140, 92, 96, 16},
        {1, 2, 20, 116, 96, 16},
        {1, 2, 140, 116, 96, 16},
        {1, 2, 20, 140, 96, 16},
        {1, 2, 140, 140, 96, 16},
        {1, 2, 20, 164, 96, 16},
        {1, 2, 140, 164, 96, 16},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 4, max);
    menuitem->active_ = active;
}

// DQV: six digits
THUMB void unkfunc_dqv_ov019_0217d7ac(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[7] = {
        {1, 2, 96, 88, 10, 14},
        {1, 2, 106, 88, 10, 14},
        {1, 2, 116, 88, 10, 14},
        {1, 2, 126, 88, 10, 14},
        {1, 2, 136, 88, 10, 14},
        {1, 2, 146, 88, 10, 14},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 6, 1, 6);
    menuitem->active_ = active;
}

// DQV: four rows on the left
THUMB void unkfunc_dqv_ov019_0217d7c8(menu::MenuItem* menuitem, int active)
{
    const int X = 12;
    const int W = 84;
    const int H = 16;
    static MENUITEM_DATA menu[5] = {
        {1, 2, X, 32, W, H},
        {1, 2, X, 56, W, H},
        {1, 2, X, 80, W, H},
        {1, 2, X, 104, W, H},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 4, 4);
    menuitem->active_ = active;
}

// DQV: four rows on the right
THUMB void unkfunc_dqv_ov019_0217d7e4(menu::MenuItem* menuitem, int active)
{
    const int X = 154;
    const int W = 88;
    const int H = 16;
    static MENUITEM_DATA menu[5] = {
        {1, 2, X, 10, W, H},
        {1, 2, X, 34, W, H},
        {1, 2, X, 58, W, H},
        {1, 2, X, 82, W, H},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 4, 4);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::surechigaiSelectSkill(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[9] = {
        {1, 2, 0x10, 0x5c, 0x70, 0x10},
        {1, 2, 0x88, 0x5c, 0x70, 0x10},
        {1, 2, 0x10, 0x74, 0x70, 0x10},
        {1, 2, 0x88, 0x74, 0x70, 0x10},
        {1, 2, 0x10, 0x8c, 0x70, 0x10},
        {1, 2, 0x88, 0x8c, 0x70, 0x10},
        {1, 2, 0x10, 0xa4, 0x70, 0x10},
        {1, 2, 0x88, 0xa4, 0x70, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 4, 8);
    menuitem->active_ = active;
}
