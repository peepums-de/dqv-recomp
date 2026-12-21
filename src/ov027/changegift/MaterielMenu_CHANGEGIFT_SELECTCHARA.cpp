// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT_SELECTCHARA.cpp, changed to DQV's
// (no cancel item; the member is DqvMaterielMenuState's)
#include "ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
void unkfunc_dqv_ov019_0217be90(int a, int b);  // draws the members

THUMB void MaterielMenu_CHANGEGIFT_SELECTCHARA::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    count_ = getPartyMemberCount(0) + 1;
    navigator_.setupBase();
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTCHARA::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, count_);
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTCHARA::menuDraw()
{
    setPartyMode(1);
    unkfunc_dqv_ov019_0217be90(1, 0);
    menuItem_.drawActive();
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTCHARA::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return;
    }
    navigator_.setup(5, 2, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        unkfunc_dqv_ov019_0217c5ac()->setMember((signed char)menuItem_.active_);
        if (result == 3) {
            cancelChange();
        }
        if (result == 2) {
            close();
            gMaterielMenu_CHANGEGIFT_EQUIPCHECK.open();
        }
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_CHANGEGIFT_SELECTCHARA::cancelChange()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(gMaterielMenu_CHANGEGIFT_ROOT.getMessage(19));
    g_TownMenuMessage.setYesNo();
    close();
    gMaterielMenu_CHANGEGIFT_ROOT.open();
    gMaterielMenu_CHANGEGIFT_ROOT.mode_ = 3;
}
