// Dragon Quest V: the slime race's bet grid (overlay 34, DQV's own; the names are ours)
#include "ov034/DqvSlimeRaceMenu.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/dss/Pad.hpp"
#include "main/cmn/DqvTally.hpp"
#include "main/global/DqvSaveTargets.hpp"

int unkfunc_dqv_ov003_02130860();               // the race's state (3: running)
void unkfunc_dqv_ov003_0213086c(int state);
int* unkfunc_dqv_ov003_02130878();              // the race's odds, one per pair (0 skipped)
int* unkfunc_dqv_ov003_02130884();              // the race's bets, one per pair
void unkfunc_dqv_ov019_0217d5a8(menu::MenuItem* item, int count);  // the grid for five slimes
void unkfunc_dqv_ov019_0217d60c(menu::MenuItem* item, int count);  // the grid for six
void unkfunc_dqv_ov019_0217c1e0(int mode, int racing);  // draws the grid
void unkfunc_dqv_ov019_0217c2a4();              // draws the result

THUMB void DqvSlimeRaceBetMenu::menuSetup()
{
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.enableSE_ = 0;
    if (data_020f2f24.mode_ == 5) {
        count_ = 10;
        rows_ = 6;
        unk_24 = 4;
    } else {
        count_ = 15;
        rows_ = 8;
        unk_24 = 5;
    }
    int* odds = unkfunc_dqv_ov003_02130878();
    for (int i = 0; i < count_; i++) {
        if (*odds == 0) {
            odds++;
        }
        data_020f2f24.entry_[i].unk_00 = *odds;
        odds++;
    }
    navigator_.setup(2, rows_, count_ + 1);
    holdMode_ = 0;
    holdCount_ = 0;
    unk_a4 = 0;
    state_ = 0;
    if (data_020f2f24.unk_40 != 0) {
        state_ = 1;
    }
}

THUMB void DqvSlimeRaceBetMenu::menuExecute()
{
    if (state_ == 0) {
        if (data_020f2f24.mode_ == 5) {
            unkfunc_dqv_ov019_0217d5a8(&menuItem_, count_ + 1);
        } else {
            unkfunc_dqv_ov019_0217d60c(&menuItem_, count_ + 1);
        }
    }
}

THUMB void DqvSlimeRaceBetMenu::menuDraw()
{
    switch (state_) {
    case 0:
        unkfunc_dqv_ov019_0217c1e0(data_020f2f24.mode_, 0);
        menuItem_.drawActive();
        break;
    case 2:
        unkfunc_dqv_ov019_0217c1e0(data_020f2f24.mode_, 1);
        break;
    case 3:
        unkfunc_dqv_ov019_0217c2a4();
        unkfunc_dqv_ov019_0217c1e0(data_020f2f24.mode_, 1);
        break;
    }
}

THUMB void DqvSlimeRaceBetMenu::menuUpdate()
{
    if (state_ == 0) {
        navigator_.setup(2, rows_, count_ + 1);
        updateInput();
    }
    if (state_ == 1) {
        if (unkfunc_dqv_ov003_02130860() == 3) {
            state_ = 2;
            redraw_ = 1;
        }
    }
    if (state_ == 3) {
        if (dss::g_Pad.edge() == 1) {
            state_ = 4;
            redraw_ = 1;
        }
    }
}

THUMB void DqvSlimeRaceBetMenu::updateInput()
{
    if (updateHold() != 0) {
        return;
    }
    holdMode_ = 0;
    holdCount_ = 0;
    int active = menuItem_.active_;
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        skipCursor(active, result);
        if (result == 2) {
            if (isConfirm()) {
                if (data_020f2f24.total_ == 0) {
                    menuItem_.result_ = 0;
                    menuItem_.lastresult_ = 0;
                    return;
                }
                for (int i = 0; i < count_; i++) {
                    unkfunc_dqv_ov003_02130884()[i] = data_020f2f24.entry_[i].count_;
                }
                unkfunc_dqv_ov003_0213086c(1);
                state_ = 1;
            } else if (addCoin()) {
                holdMode_ = 1;
            }
            redraw_ = 1;
        }
        if (result == 3) {
            if (!isConfirm()) {
                if (removeCoin()) {
                    holdMode_ = 2;
                }
                redraw_ = 1;
            }
        }
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
    }
}

// the five-slime grid has gaps the cursor jumps over
THUMB void DqvSlimeRaceBetMenu::skipCursor(int active, int result)
{
    int cursor = menuItem_.active_;
    if (data_020f2f24.mode_ != 6) {
        if (active == 8 && cursor == active + 1) {
            menuItem_.active_ = active - 1;
        }
        if (active == 10 && (result == 6 || result == 7)) {
            menuItem_.active_ = active - 1;
        }
        if (active == 9 && cursor == active - 1) {
            menuItem_.active_ = active + 1;
        }
    }
}

// held A adds, held B takes back a coin every frame after half a second
THUMB int DqvSlimeRaceBetMenu::updateHold()
{
    unsigned int coins = status::g_Party.unk_24;
    switch (holdMode_) {
    case 1:
        if (dss::g_Pad.pad() == 1) {
            if (holdCount_ >= 30) {
                if (coins == 0 || !addCoin()) {
                    break;
                }
                holdCount_--;
                redraw_ = 1;
            } else {
                holdCount_++;
            }
            return 1;
        }
        break;
    case 2:
        if (dss::g_Pad.pad() == 2) {
            if (holdCount_ >= 30) {
                if (!removeCoin()) {
                    break;
                }
                holdCount_--;
                redraw_ = 1;
            } else {
                holdCount_++;
            }
            return 1;
        }
        break;
    }
    return 0;
}

THUMB int DqvSlimeRaceBetMenu::addCoin()
{
    unsigned int coins = status::g_Party.unk_24;
    if (coins == 0) {
        return 0;
    }
    if (data_020f2f24.add(menuItem_.active_ / 2 + rows_ * (menuItem_.active_ % 2))) {
        status::g_Party.setCasinoCoin(coins - 1);
        return 1;
    }
    return 0;
}

THUMB int DqvSlimeRaceBetMenu::removeCoin()
{
    unsigned int coins = status::g_Party.unk_24;
    if (data_020f2f24.remove(menuItem_.active_ / 2 + rows_ * (menuItem_.active_ % 2))) {
        status::g_Party.setCasinoCoin(coins + 1);
        return 1;
    }
    return 0;
}

// the grid's last square starts the race
THUMB int DqvSlimeRaceBetMenu::isConfirm()
{
    if (data_020f2f24.mode_ == 5) {
        if (menuItem_.active_ == 9) {
            return 1;
        }
    } else if (menuItem_.active_ == 15) {
        return 1;
    }
    return 0;
}
