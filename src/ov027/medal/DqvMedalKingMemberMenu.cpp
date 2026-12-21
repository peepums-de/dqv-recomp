// Dragon Quest V: who gets the medal king's prize (overlay 27, DQV's own; the names are ours)
#include "ov027/DqvMedalKing.hpp"
#include "main/dss/Display.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" unsigned int func_0201cb0c();        // DQV: the party's mini medals
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int partyMemberHasItemRoom(int member);       // DQV: 1 if the member's items can make room
extern "C" void sortOutSackWithMember(int member);      // DQV: makes room in the member's items
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
void unkfunc_dqv_ov019_0217be90(int a, int b);  // draws the members

THUMB void DqvMedalKingMemberMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    mode_ = 0;
}

THUMB void DqvMedalKingMemberMenu::menuExecute()
{
    setPartyMode(1);
    MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, getPartyMemberCount(0) + 1);
}

THUMB void DqvMedalKingMemberMenu::menuDraw()
{
    setPartyMode(1);
    if (!g_TownMenuMessage.isOpen()) {
        unkfunc_dqv_ov019_0217be90(2, 0);
        menuItem_.drawActive();
    }
}

THUMB void DqvMedalKingMemberMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        TextAPI::setMACRO0(0xa, 0x40000000, DqvMedalKing::getPrizeItem());
        int stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            selectYes();
        }
        if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            selectNo();
        }
        return;
    }
    navigator_.setup(5, 2, getPartyMemberCount(0) + 1);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        unkfunc_dqv_ov019_0217c5ac()->setMember((signed char)menuItem_.active_);
        if (result == 3) {
            DqvMedalKing::showMessage(18, 0, 0);
            g_TownMenuMessage.setYesNo();
            mode_ = 4;
        }
        if (result == 2) {
            int member = menuItem_.active_;
            if (member == getPartyMemberCount(0)) {
                giveToBag();
            } else if (getPartyMemberItemCount(menuItem_.active_) == 12) {
                TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(menuItem_.active_));
                DqvMedalKing::showMessage(9, 0, 0);
                g_TownMenuMessage.setYesNo();
                mode_ = 2;
            } else {
                close();
                data_ov019_02183eb4.open();
            }
        }
        redraw_ = 1;
    }
}

THUMB void DqvMedalKingMemberMenu::selectYes()
{
    g_TownMenuMessage.close();
    switch (mode_) {
    case 0:
        break;
    case 1:
        close();
        data_ov019_02183eb4.open();
        break;
    case 2:
        // the member's items are full
        if (partyMemberHasItemRoom(menuItem_.active_) == 1) {
            sortOutSackWithMember(menuItem_.active_);
            DqvMedalKing::showMessage(12, 0, 0);
            mode_ = 1;
        } else {
            TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(menuItem_.active_));
            DqvMedalKing::showMessage(10, 11, 0);
            g_TownMenuMessage.setYesNo();
            mode_ = 3;
        }
        break;
    case 3:
        break;
    case 4:
        close();
        data_ov019_021848cc.open();
        break;
    case 5:
        resetCaptureOffset();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvMedalKingMemberMenu::selectNo()
{
    g_TownMenuMessage.close();
    switch (mode_) {
    case 0:
    case 1:
        break;
    case 2:
        DqvMedalKing::showMessage(11, 0, 0);
        mode_ = 3;
        break;
    case 3:
        DqvMedalKing::showMessage(18, 0, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 4;
        break;
    case 4:
        DqvMedalKing::showMessage(19, 0, 0);
        mode_ = 5;
        break;
    case 5:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

// the prize goes in the bag; another one?
THUMB void DqvMedalKingMemberMenu::giveToBag()
{
    DqvMedalKing::givePrize();
    if (func_0201cb0c() < DqvMedalKing::getPrizePrice(0)) {
        DqvMedalKing::showMessage(17, 19, 0);
        mode_ = 5;
        return;
    }
    DqvMedalKing::showMessage(17, 18, 0);
    g_TownMenuMessage.setYesNo();
    mode_ = 4;
}
