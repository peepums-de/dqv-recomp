// Dragon Quest V: the member list before the equipment menu (overlay 19,
// DQV's own; the name is ours). The cursor is the player control's member.
#include "ov019/DqvEquipMemberMenu.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_EQUIP.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size

THUMB void DqvEquipMemberMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->member_;
    navigator_.setupBase();
}

THUMB void DqvEquipMemberMenu::menuExecute()
{
    setPartyMode(1);
    int count = getPartyMemberCount(0);
    if (count < 6) {
        MenuTemplate_town::townMenuItemSelectHalfChara(&menuItem_, count, menuItem_.active_);
    } else {
        MenuTemplate_town::townMenuItemSelectChara(&menuItem_, count, menuItem_.active_);
    }
}

THUMB void DqvEquipMemberMenu::menuDraw()
{
    setPartyMode(1);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawEquipMemberScreen(messageOpen);
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void DqvEquipMemberMenu::menuUpdate()
{
    setPartyMode(1);
    navigator_.setup(5, 2, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    TownMenuPlayerControl::getSingleton()->setActiveChara(menuItem_.active_);
    if (result == 3) {
        close();
        gTownMenu_OPERATION_ROOT.open();
    }
    if (result == 2) {
        close();
        gTownMenu_OPERATION_EQUIP.open();
    }
    redraw_ = 1;
}
