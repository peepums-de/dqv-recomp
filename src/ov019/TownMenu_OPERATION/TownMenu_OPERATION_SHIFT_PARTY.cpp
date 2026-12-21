// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_OPERATION/TownMenu_OPERATION_SHIFT_PARTY.cpp, changed to DQV's
// DQV: only the members that can move are listed (list_, listCount_); one
// that cannot (fixedMember_) takes the first free place; a new order with
// nobody standing is refused; no cancel button (the pad's cancel takes the
// last choice back); the members through main's functions.
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_SHIFT_PARTY.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int func_0201cb74();                 // DQV: the carriage is there
extern "C" void reorderParty(int a, int b, int c, int d);  // DQV: the party's order
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state (2, 3: cannot change places)
extern "C" int isPartyMemberInState(int member, int);  // DQV: with 1, DQIV's isDeath

THUMB void TownMenu_OPERATION_SHIFT_PARTY::menuSetup()
{
    setPartyMode(6);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    carriageEnable_ = func_0201cb74();
    selectCharaMaxCount_ = 0;
    enableEnter_ = 0;
    navigator_.setupBase();
    listCount_ = 0;
    fixedMember_ = -1;
    int partyCount = getPartyMemberCount(0);
    for (int i = 0; i < 8; i++) {
        list_[i] = -1;
    }
    for (int i = 0; i < partyCount; i++) {
        if (isPartyMemberType(i, 2) == 0 && isPartyMemberType(i, 3) == 0) {
            list_[listCount_] = i;
            listCount_++;
        } else {
            fixedMember_ = i;
        }
    }
    for (int i = 0; i < 4; i++) {
        selectCharaAllocation_[i] = -1;
    }
}

THUMB void TownMenu_OPERATION_SHIFT_PARTY::menuExecute()
{
    setPartyMode(6);
    int selectCount = selectCharaMaxCount_;
    int count = listCount_ - selectCount;
    if (count == 0 && carriageEnable_ == 0) {
        count = 1;
    }
    if (selectCount != 0 && carriageEnable_ == 1) {
        count++;
    }
    MenuTemplate_town::TOWN_ICON32_5x2(&menuItem_, menuItem_.active_, count);
}

THUMB void TownMenu_OPERATION_SHIFT_PARTY::menuDraw()
{
    setPartyMode(6);
    if (g_TownMenuMessage.isOpen() == 1) {
        return;
    }
    char list[8] = { -1 };
    for (int i = 0; i < 8; i++) {
        list[i] = -1;
    }
    int found = 0;
    int count = 0;
    for (char i = 0; i < listCount_; i++) {
        for (char j = 0; j < selectCharaMaxCount_; j++) {
            if (list_[i] == selectCharaAllocation_[j]) {
                found = 1;
            }
        }
        if (!found) {
            list[count] = list_[i];
            count++;
        }
        found = 0;
    }
    drawShiftPartyScreen(selectCharaAllocation_, list, menuItem_.active_, count);
    menuItem_.drawActive();
}

THUMB void TownMenu_OPERATION_SHIFT_PARTY::menuUpdate()
{
    setPartyMode(6);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            menuItem_.active_ = 0;
            enableEnter_ = 0;
            selectCharaMaxCount_ = 0;
            for (int i = 0; i < 4; i++) {
                selectCharaAllocation_[i] = -1;
            }
        }
        return;
    }
    if (enableEnter_ == 1) {
        applyNewOrder();
        return;
    }
    int selectCount = selectCharaMaxCount_;
    int count = listCount_ - selectCount;
    if (selectCount != 0 && carriageEnable_ == 1) {
        count++;
    }
    navigator_.setup(5, 2, count);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 2) {
        selectMember();
    }
    if (result == 3) {
        if (selectCharaMaxCount_ == 0) {
            close();
            gTownMenu_OPERATION_ROOT.open();
        } else {
            selectCharaMaxCount_--;
            selectCharaAllocation_[selectCharaMaxCount_] = -1;
        }
    }
    redraw_ = 1;
}

THUMB void TownMenu_OPERATION_SHIFT_PARTY::selectMember()
{
    setPartyMode(6);
    int found = 0;
    char list[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        list[i] = 0;
    }
    int active = menuItem_.active_;
    int selectCount = selectCharaMaxCount_;
    int rest = listCount_ - selectCount;
    if (active == rest && selectCount != 0) {
        enableEnter_ = 1;
        return;
    }
    if (selectCount == 4 || rest == 0) {
        return;
    }
    int n = 0;
    for (char i = 0; i < listCount_; i++) {
        for (int j = 0; j < selectCharaMaxCount_; j++) {
            if (selectCharaAllocation_[j] == list_[i]) {
                found = 1;
            }
        }
        if (!found) {
            list[n] = list_[i];
            n++;
        }
        found = 0;
    }
    rest = listCount_ - selectCharaMaxCount_;
    if (active == rest && selectCharaMaxCount_ != 0) {
        enableEnter_ = 1;
        return;
    }
    selectCharaAllocation_[selectCharaMaxCount_] = list[active];
    selectCharaMaxCount_++;
    if (selectCharaMaxCount_ == 4 || listCount_ - selectCharaMaxCount_ == 0) {
        if (carriageEnable_ == 1) {
            menuItem_.active_ = listCount_ - selectCharaMaxCount_;
        } else {
            menuItem_.active_ = 0;
        }
    } else if (active == listCount_ - selectCharaMaxCount_) {
        menuItem_.active_ = active - 1;
    }
}

THUMB void TownMenu_OPERATION_SHIFT_PARTY::applyNewOrder()
{
    setPartyMode(6);
    int allDown = 1;
    for (int i = 0; i < selectCharaMaxCount_; i++) {
        if (isPartyMemberInState(selectCharaAllocation_[i], 0) == 1) {
            allDown = 0;
        }
    }
    if (allDown == 1) {
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc42a5);
        return;
    }
    if (fixedMember_ != -1) {
        for (int i = 0; i < 4; i++) {
            if (selectCharaAllocation_[i] == -1) {
                selectCharaAllocation_[i] = fixedMember_;
                break;
            }
        }
    }
    reorderParty(selectCharaAllocation_[0], selectCharaAllocation_[1], selectCharaAllocation_[2], selectCharaAllocation_[3]);
    close();
    gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
    if (g_GlobalDQ4.isPartId(6) == 1) {
        SoundManager::fieldPlay(unkfunc_dqv_ov005_02130d3c());
    }
    unkfunc_dqv_02034660();
}
