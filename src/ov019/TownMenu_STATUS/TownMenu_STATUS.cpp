// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_STATUS/TownMenu_STATUS.cpp, changed to DQV's
// DQV: one page number (page_) for a member's two pages and the bag
// entry's three, the member kept in the player control, the pad's cancel
// steps back through the pages; the battle history is gone.
#include "ov016/TownMenu_STATUS/TownMenu_STATUS.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int partyMemberHasSpells(int member);       // DQV: 1 if the member knows a spell

THUMB void TownMenu_STATUS::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    page_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, getPartyMemberCount(0) + 1);
    updateSelectSound();
}

THUMB void TownMenu_STATUS::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void TownMenu_STATUS::menuDraw()
{
    setPartyMode(2);
    int page = navigator_.getPageNo();
    switch (page_) {
    case 0:
        drawStatusMainPage(page);
        break;
    case 1:
        drawStatusSpellPage(page);
        break;
    case 2:
        drawStatusMoneyScreen(page);
        break;
    case 3:
        drawStatusPartySummaryScreen(-2, 1, page);
        break;
    case 4:
        drawStatusPartySummaryScreen(-2, 0, page);
        break;
    }
    menuItem_.drawActive();
}

THUMB void TownMenu_STATUS::menuUpdate()
{
    setPartyMode(2);
    int bag = 0;
    int index = navigator_.getIndex(menuItem_.active_);
    int chara = TownMenuPlayerControl::getSingleton()->member_;
    if (chara == getPartyMemberCount(0)) {
        bag = 1;
    }
    navigator_.setup(5, 1, getPartyMemberCount(0) + 1);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        page_--;
        if (bag == 1 && page_ >= 2) {
            redraw_ = 1;
            return;
        }
        if (bag == 0 && page_ >= 0) {
            redraw_ = 1;
            return;
        }
        close();
        gTownMenu_ROOT.open();
        gTownMenu_ROOT.menuItem_.active_ = TownMenu_ROOT::ROOT_STATUS;
        return;
    }
    if (result == 2) {
        if (bag == 1) {
            page_++;
            if (page_ > 4) {
                page_ = 2;
            }
        } else if (partyMemberHasSpells(TownMenuPlayerControl::getSingleton()->member_) == 1) {
            page_++;
            if (page_ > 1) {
                page_ = 0;
            }
        }
    }
    TownMenuPlayerControl::getSingleton()->setActiveChara(navigator_.getIndex(menuItem_.active_));
    if (index != TownMenuPlayerControl::getSingleton()->member_) {
        chara = TownMenuPlayerControl::getSingleton()->member_;
        if (chara == getPartyMemberCount(0)) {
            page_ = 2;
        } else {
            page_ = 0;
        }
    }
    updateSelectSound();
    redraw_ = 1;
}

THUMB void TownMenu_STATUS::updateSelectSound()
{
    int index = TownMenuPlayerControl::getSingleton()->member_;
    int se = 0;
    if (index == getPartyMemberCount(0)) {
        se = 1;
    } else if (partyMemberHasSpells(index) == 1) {
        se = 1;
    }
    menuItem_.enableSE_ = se;
}
