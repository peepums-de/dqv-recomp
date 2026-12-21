// Dragon Quest V: the sugoroku board menu (overlay 28, DQV's own; the name is
// ours): four choices. 0 and 1 close the window and leave the choice in
// data_020de37c (0 also takes a point off data_020de3bc's), 2 opens the
// second menu, 3 asks YES/NO (1 closes the window with choice 2).
#include "ov028/DqvSugorokuMenu.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

THUMB void DqvSugorokuMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = unkfunc_dqv_ov019_0217c5ac()->index_;
    navigator_.setupBase();
    navigator_.setup(1, 4, 4);
}

THUMB void DqvSugorokuMenu::menuExecute()
{
    unkfunc_dqv_ov019_0217d7c8(&menuItem_, menuItem_.active_);
}

THUMB void DqvSugorokuMenu::menuDraw()
{
    if (!g_TownMenuMessage.isOpen()) {
        setPartyMode(1);
        unkfunc_dqv_ov019_0217c518();
        menuItem_.drawActive();
    }
}

THUMB void DqvSugorokuMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        int answer = g_TownMenuMessage.stat_;
        if (answer == menu::MenuBase::MENUBASE_STAT_OK || answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
                data_020de37c.unk_00 = 2;
            }
        }
        return;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result != 2) {
        return;
    }
    int active = menuItem_.active_;
    unkfunc_dqv_ov019_0217c5ac()->index_ = active;
    switch (menuItem_.active_) {
    case 0:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        data_020de37c.unk_00 = 0;
        data_020de3bc.points_--;
        return;
    case 1:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        data_020de37c.unk_00 = 1;
        return;
    case 2:
        close();
        data_ov019_0218483c.open();
        return;
    case 3:
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc9e96);
        g_TownMenuMessage.setYesNo(1);
        break;
    }
}
