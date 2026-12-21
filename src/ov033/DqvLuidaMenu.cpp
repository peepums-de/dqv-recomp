// Dragon Quest V: Luida's place, Luida's menu (overlay 33, DQV's own; the names are ours)
#include "ov033/DqvLuidaMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/MemberStore.hpp"
void drawLuidaCommands();              // draws Luida's commands
void unkfunc_dqv_ov019_0217d7e4(menu::MenuItem* item, int active);     // Luida's four commands

THUMB void DqvLuidaMenu::menuSetup()
{
    setPartyMode(1);
    data_020ef2f0.unk_10 = 0;
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = command_;
    navigator_.setupBase();
    mode_ = 0;
    chosen_ = 0;
    if (data_020ef2f0.unk_14 == 4) {
        close();
        data_ov019_02184a7c.open();
    } else if (data_020ef2f0.unk_14 == 5) {
        close();
        data_ov019_02183ef4.open();
    }
}

THUMB void DqvLuidaMenu::menuExecute()
{
    unkfunc_dqv_ov019_0217d7e4(&menuItem_, menuItem_.active_);
}

THUMB void DqvLuidaMenu::menuDraw()
{
    if (g_TownMenuMessage.isMessageWAITPROG() == 1) {
        setPartyMode(1);
        drawLuidaCommands();
        menuItem_.drawActive();
    }
}

THUMB void DqvLuidaMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            if (mode_ == 0 || mode_ == 1) {
                mode_ = 3;
                redraw_ = 1;
                return;
            }
            if (mode_ == 3) {
                navigator_.setup(1, 4, 4);
                int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
                if (result != 0) {
                    if (result == 3) {
                        selectQuit();
                    }
                    if (result == 2) {
                        switch (menuItem_.active_) {
                        case 0:
                            selectAdd();
                            break;
                        case 1:
                            selectRemove();
                            break;
                        case 2:
                            selectView();
                            break;
                        case 3:
                            selectQuit();
                            break;
                        }
                    }
                    redraw_ = 1;
                }
            }
        }
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (menuItem_.active_ == 3) {
                data_020ef2f0.unk_18 = 0;
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
                return;
            }
            if (mode_ == 4) {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessageNOWAIT(getMessage(0x1c));
                g_TownMenuMessage.addMessageWAITKEY();
                mode_ = 1;
                return;
            }
            if (chosen_ == 1) {
                close();
                switch (menuItem_.active_) {
                case 0:
                    data_ov019_02184a7c.open();
                    return;
                case 1:
                    data_ov019_02184b9c.open();
                    return;
                case 2:
                    data_ov019_021845fc.open();
                    return;
                case 3:
                    return;
                }
            }
        }
        return;
    }
    if (mode_ == 2) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(getMessage(3));
        g_TownMenuMessage.addMessageWAITKEY();
        mode_ = 1;
    }
    if (mode_ == 0) {
        showMessage(1, 2);
        mode_ = 2;
    }
}

THUMB void DqvLuidaMenu::selectAdd()
{
    setPartyMode(7);
    if (getPartyMemberCount(0) == 8) {
        showMessage(4, 5);
        mode_ = 4;
    } else if (countMemberStoreAtLuida() == 0) {
        showMessage(6, 0);
        mode_ = 4;
    } else {
        showMessage(7, 0);
        chosen_ = 1;
    }
    setPartyMode(1);
}

THUMB void DqvLuidaMenu::selectRemove()
{
    if (getPartyMemberCount(0) == 1) {
        showMessage(0xd, 0);
        mode_ = 4;
        return;
    }
    showMessage(0xe, 0);
    chosen_ = 1;
}

THUMB void DqvLuidaMenu::selectView()
{
    if (countMemberStoreAtLuida() == 0) {
        showMessage(0x19, 0);
        mode_ = 4;
        return;
    }
    showMessage(0x1a, 0);
    chosen_ = 1;
}

THUMB void DqvLuidaMenu::selectQuit()
{
    showMessage(0x1d, 0);
    g_TownMenuMessage.setMessageLastCursor(false);
    menuItem_.active_ = 3;
}

THUMB int DqvLuidaMenu::getMessage(int index)
{
    return LuidaMessageData::get(index)->message_;
}

THUMB void DqvLuidaMenu::showMessage(int message1, int message2)
{
    int id1 = getMessage(message1);
    int id2 = getMessage(message2);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(id1);
    if (id2 != 0) {
        g_TownMenuMessage.addMessage(id2);
    }
}
