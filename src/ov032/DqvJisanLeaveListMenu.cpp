// Dragon Quest V: choosing the member to leave with the monster keeper (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
void drawMemberList(int page, int pageMax, int a, int b);  // draws the list

THUMB void DqvJisanLeaveListMenu::menuSetup()
{
    setPartyMode(4);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    cursor_.setup(5, 1, getPartyMemberCount(0));
    mode_ = 0;
}

THUMB void DqvJisanLeaveListMenu::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, cursor_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvJisanLeaveListMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(4);
        int page = cursor_.getPageNo();
        int last = cursor_.getPageMaxCount() - 1;
        drawMemberList(page, last, 0, 0);
        menuItem_.drawActive();
    }
}

THUMB void DqvJisanLeaveListMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 1) {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessageNOWAIT(getMessage(0x48));
                g_TownMenuMessage.addMessageWAITKEY();
                close();
                data_ov019_021850c4.command_ = 0;
                data_ov019_021850c4.open();
            }
        }
        return;
    }
    cursor_.setup(5, 1, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result != 0) {
        int index = cursor_.getIndex(menuItem_.active_);
        int page = cursor_.getPageNo();
        unkfunc_dqv_ov019_0217c5ac()->member_ = index;
        unkfunc_dqv_ov019_0217c5ac()->page2_ = page;
        if (result == 3) {
            mode_ = 1;
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x47));
        }
        if (result == 2) {
            close();
            data_ov019_02183e54.open();
        }
        redraw_ = 1;
    }
}

THUMB int DqvJisanLeaveListMenu::getMessage(int index)
{
    return JisanMessageData::get(index)->message_;
}
