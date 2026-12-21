// Dragon Quest V: the sugoroku board's second menu (overlay 28, DQV's own;
// the name is ours): two choices; the first turns a page (2-4, or 0-1 when
// partyMemberHasSpells(0) allows), B goes a page back or to the board menu.
#include "ov028/DqvSugorokuMenu.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/menu/MenuUpdateAssist.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int partyMemberHasSpells(int);

THUMB void DqvSugorokuMenu2::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    navigator_.setup(2, 1, 2);
    unkfunc_dqv_ov019_0217c5ac()->member_ = 0;
    page_ = 0;
}

THUMB void DqvSugorokuMenu2::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, 2, menuItem_.active_);
}

THUMB void DqvSugorokuMenu2::menuDraw()
{
    setPartyMode(1);
    unkfunc_dqv_ov019_0217c520(page_);
    menuItem_.drawActive();
}

THUMB void DqvSugorokuMenu2::menuUpdate()
{
    setPartyMode(1);
    int active = menuItem_.active_;
    navigator_.setup(2, 1, 2);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    int first = 0;
    if (menuItem_.active_ == 1) {
        first = 1;
    }
    if (result == 3) {
        page_ = page_ - 1;
        if (first == 1 && page_ == 0) {
            redraw_ = 1;
            return;
        }
        if (page_ >= 2) {
            redraw_ = 1;
            return;
        }
        close();
        data_ov019_021842a8.open();
    }
    if (result == 2) {
        if (first == 1) {
            page_ = page_ + 1;
            if (page_ > 4) {
                page_ = 2;
            }
        } else if (partyMemberHasSpells(0) == 1) {
            page_ = page_ + 1;
            if (page_ > 1) {
                page_ = 0;
            }
        }
    }
    if (first == 1) {
        unkfunc_dqv_ov019_0217c5ac()->member_ = -2;
    } else {
        int member = menuItem_.active_;
        unkfunc_dqv_ov019_0217c5ac()->member_ = member;
    }
    if (active != menuItem_.active_) {
        if (menuItem_.active_ == 0) {
            page_ = 0;
        } else {
            page_ = 2;
        }
    }
    redraw_ = 1;
}
