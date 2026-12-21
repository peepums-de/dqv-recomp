// Dragon Quest V: Luida's place, choosing a member to remove (overlay 33, DQV's own; the names are ours)
#include "ov033/DqvLuidaMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/data/LevelData.hpp"

THUMB void DqvLuidaRemoveMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, getPartyMemberCount(0));
    mode_ = 0;
}

THUMB void DqvLuidaRemoveMenu::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvLuidaRemoveMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(1);
        int page = navigator_.getPageNo();
        int maxPage = navigator_.getPageMaxCount() - 1;
        drawMemberList(page, maxPage, 7, 0);
        menuItem_.drawActive();
    }
}

THUMB void DqvLuidaRemoveMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 1) {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessageNOWAIT(getMessage(0x1c));
                g_TownMenuMessage.addMessageWAITKEY();
                close();
                data_ov019_02184f9c.command_ = 1;
                data_ov019_02184f9c.open();
            }
        }
        return;
    }
    navigator_.setup(5, 1, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int active = menuItem_.active_;
        int page = navigator_.getPageNo();
        int index = navigator_.getIndex(active);
        unkfunc_dqv_ov019_0217c5ac()->member_ = index;
        unkfunc_dqv_ov019_0217c5ac()->page2_ = page;
        if (result == 3) {
            mode_ = 1;
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x18));
        }
        if (result == 2) {
            close();
            data_ov019_02183ef4.open();
        }
        redraw_ = 1;
    }
}

THUMB int DqvLuidaRemoveMenu::getMessage(int index)
{
    return LuidaMessageData::get(index)->message_;
}
