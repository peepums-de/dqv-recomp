// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_OPERATION/TownMenu_OPERATION_SETTING.cpp,
// changed to DQV's (ov019): the three rows (battle speed, music volume, sound
// volume) share one update function, the cursor moves on a grid, no cancel row.
#pragma ipa file
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_SETTING.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/status/OptionStatus.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);         // DQV: called first by each menu step

static MenuPartsEntry s_parts[] = {
    { 0x15, 0xb5, 0, 0, 0, 0x20, 0, 0 },
    { 0x15, 0xb5, 0, 0, 0, 0x3c, 0, 0 },
    { 0x15, 0xb5, 0, 0, 0, 0x4e, 0, 0 },
    { 0x15, 0xb4, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0, 0, 0, 0, 0, 0, 0 },
};

THUMB void TownMenu_OPERATION_SETTING::menuSetup()
{
    setPartyMode(1);
    bgmItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    seItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    speedItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    cursor_.setupBase();
    bgmItem_.enableSE_ = 0;
    seItem_.enableSE_ = 0;
    speedItem_.enableSE_ = 0;
    mode_ = 0;
    prevMode_ = 0;
    loadOptionValues();
}

THUMB void TownMenu_OPERATION_SETTING::menuExecute()
{
    setPartyMode(1);
    MenuTemplate_town::TOWN_OP_BGMVOL(&bgmItem_, bgmItem_.active_);
    MenuTemplate_town::TOWN_OP_EFFECTVOL(&seItem_, seItem_.active_);
    MenuTemplate_town::TOWN_OP_BATTLE(&speedItem_, speedItem_.active_);
}

THUMB void TownMenu_OPERATION_SETTING::menuDraw()
{
    setPartyMode(1);
    drawSettingScreen();
    drawSettingCursors();
    bgmItem_.drawActive();
    seItem_.drawActive();
    speedItem_.drawActive();
}

THUMB void TownMenu_OPERATION_SETTING::menuUpdate()
{
    setPartyMode(1);
    cursor_.setup(1, 1, 1);
    if (!updateItem(speedItem_, 0)) {
        return;
    }
    if (!updateItem(bgmItem_, 1)) {
        return;
    }
    if (!updateItem(seItem_, 2)) {
        return;
    }
    if (mode_ == prevMode_) {
        return;
    }
    switch (mode_) {
    case 1:
        bgmItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
        seItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        speedItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        break;
    case 2:
        bgmItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        seItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
        speedItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        break;
    case 0:
        bgmItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        seItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        speedItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
        break;
    }
    bgmItem_.enableSE_ = 0;
    seItem_.enableSE_ = 0;
    speedItem_.enableSE_ = 0;
    loadOptionValues();
    prevMode_ = mode_;
}

THUMB void TownMenu_OPERATION_SETTING::loadOptionValues()
{
    bgmItem_.active_ = g_Option.getBgmVolume();
    seItem_.active_ = g_Option.getSeVolume();
    speedItem_.active_ = g_Option.getBattleSpeed();
}

// DQV: one row's input (row 0 battle speed, 1 music, 2 sounds); 0 when the
// menu closed
THUMB int TownMenu_OPERATION_SETTING::updateItem(menu::MenuItem& item, int row)
{
    int result = MenuUpdate_Assist::menuSelect(item, cursor_);
    if (result != 0) {
        if (result == 1) {
            if (row == 1) {
                mode_ = 1;
                g_Option.setBgmVolume(item.active_);
            }
            if (row == 2) {
                mode_ = 2;
                g_Option.setSeVolume(item.active_);
            }
            if (row == 0) {
                mode_ = 0;
                g_Option.setBattleSpeed(item.active_);
            }
            redraw_ = 1;
        }
        if (result == 4) {
            if (row == 1) {
                mode_ = 0;
            }
            if (row == 2) {
                mode_ = 1;
            }
            if (row == 0) {
                mode_ = 2;
            }
        }
        if (result == 5) {
            if (row == 1) {
                mode_ = 2;
            }
            if (row == 2) {
                mode_ = 0;
            }
            if (row == 0) {
                mode_ = 1;
            }
        }
        if (result == 7) {
            item.active_ = 4;
        }
        if (result == 6) {
            item.active_ = 0;
        }
        if (result == 3) {
            close();
            gTownMenu_OPERATION_ROOT.open();
            return 0;
        }
    }
    return 1;
}

THUMB void TownMenu_OPERATION_SETTING::drawSettingCursors()
{
    s_parts[0].x_ = speedItem_.active_ * 0x18 + 0x6e;
    s_parts[1].x_ = bgmItem_.active_ * 0x18 + 0x6e;
    s_parts[2].x_ = seItem_.active_ * 0x18 + 0x6e;
    s_parts[3].x_ = 0xc;
    switch (mode_) {
    case 0:
        s_parts[3].y_ = 0x20;
        break;
    case 1:
        s_parts[3].y_ = 0x3c;
        break;
    case 2:
        s_parts[3].y_ = 0x4e;
        break;
    }
    drawMenuPartsAt(s_parts, 0, 0, 0);
}
