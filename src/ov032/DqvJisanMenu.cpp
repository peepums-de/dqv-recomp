// Dragon Quest V: the monster keeper's main menu (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/MemberStore.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
namespace MenuTemplate_materiel {
    void MATERIEL_CHURCH_ROOT(menu::MenuItem* menuitem, int maxCommand, int active);
}
void unkfunc_dqv_ov019_0217c378();              // draws the commands

THUMB void DqvJisanMenu::menuSetup()
{
    setPartyMode(4);
    data_020ef2f0.unk_10 = 0;
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = command_;
    cursor_.setupBase();
    chosen_ = 0;
    mode_ = 0;
    if (data_020ef2f0.unk_14 == 1) {
        close();
        data_ov019_02184cbc.open();
    } else if (data_020ef2f0.unk_14 == 2) {
        close();
        data_ov019_02183e54.open();
    } else if (data_020ef2f0.unk_14 == 3) {
        close();
        data_ov019_0218471c.open();
    }
}

THUMB void DqvJisanMenu::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_CHURCH_ROOT(&menuItem_, 6, menuItem_.active_);
}

THUMB void DqvJisanMenu::menuDraw()
{
    if (g_TownMenuMessage.isMessageWAITPROG() == 1) {
        setPartyMode(1);
        unkfunc_dqv_ov019_0217c378();
        menuItem_.drawActive();
    }
}

THUMB void DqvJisanMenu::menuUpdate()
{
    setPartyMode(4);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            if (mode_ == 0) {
                mode_ = 1;
                redraw_ = 1;
                return;
            }
            if (mode_ == 1) {
                cursor_.setup(2, 3, 6);
                int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
                if (result != 0) {
                    if (result == 3) {
                        g_TownMenuMessage.close();
                        selectRename(0);
                        menuItem_.active_ = 5;
                    }
                    if (result == 2) {
                        g_TownMenuMessage.close();
                        switch (menuItem_.active_) {
                        case 0:
                            selectLeave();
                            break;
                        case 1:
                            selectTake();
                            break;
                        case 2:
                            selectView();
                            break;
                        case 3:
                            selectFarewell();
                            break;
                        case 4:
                            selectRename(1);
                            break;
                        case 5:
                            selectRename(0);
                            break;
                        }
                    }
                    redraw_ = 1;
                }
            }
        }
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 0) {
                showMessages(1, 0x48, 0, 0);
                return;
            }
            if (menuItem_.active_ == 5) {
                data_020ef2f0.unk_18 = 0;
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
                return;
            }
            if (chosen_ == 1) {
                unkfunc_dqv_ov019_0217c5ac()->index_ = 0;
                unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
                close();
                switch (menuItem_.active_) {
                case 0:
                    data_ov019_02184b0c.open();
                    break;
                case 1:
                    data_ov019_02184cbc.open();
                    break;
                case 2:
                    data_ov019_021844dc.open();
                    break;
                case 3:
                    data_ov019_0218543c.open();
                    break;
                case 4:
                    data_ov019_0218628c.open();
                    break;
                }
            }
        }
    } else if (mode_ == 0) {
        showMessages(2, 1, 2, 0);
    }
}

THUMB int DqvJisanMenu::getMessage(int index)
{
    return JisanMessageData::get(index)->message_;
}

// the first count - 1 messages, then the last one waiting for a key
THUMB void DqvJisanMenu::showMessages(int count, int message1, int message2, int message3)
{
    int message[3];
    message[0] = getMessage(message1);
    message[1] = getMessage(message2);
    message[2] = getMessage(message3);
    g_TownMenuMessage.openMessageForTALK();
    for (int i = 0; i < count - 1; i++) {
        g_TownMenuMessage.addMessage(message[i]);
    }
    g_TownMenuMessage.addMessageNOWAIT(message[count - 1]);
    g_TownMenuMessage.addMessageWAITKEY();
}

THUMB void DqvJisanMenu::selectLeave()
{
    g_TownMenuMessage.openMessageForTALK();
    if (countMemberStoreAtJisan() >= 80) {
        mode_ = 0;
        g_TownMenuMessage.addMessage(getMessage(3), getMessage(4));
        return;
    }
    if (getPartyMemberCount(0) == 1) {
        mode_ = 0;
        g_TownMenuMessage.addMessage(getMessage(5));
        return;
    }
    g_TownMenuMessage.addMessage(getMessage(6));
    chosen_ = 1;
}

THUMB void DqvJisanMenu::selectTake()
{
    g_TownMenuMessage.openMessageForTALK();
    if (getPartyMemberCount(0) >= 8) {
        mode_ = 0;
        g_TownMenuMessage.addMessage(getMessage(0x13), getMessage(0x14));
    } else if (countMemberStoreAtJisan() == 0) {
        mode_ = 0;
        g_TownMenuMessage.addMessage(getMessage(0x15));
    } else {
        g_TownMenuMessage.addMessage(getMessage(0x16));
        chosen_ = 1;
    }
    setPartyMode(1);
}

THUMB void DqvJisanMenu::selectView()
{
    g_TownMenuMessage.openMessageForTALK();
    if (countMemberStoreAtJisan() == 0) {
        mode_ = 0;
        g_TownMenuMessage.addMessage(getMessage(0x1b));
        return;
    }
    g_TownMenuMessage.addMessage(getMessage(0x1c), getMessage(0x1d));
    chosen_ = 1;
}

THUMB void DqvJisanMenu::selectFarewell()
{
    g_TownMenuMessage.openMessageForTALK();
    if (countMemberStoreAtJisan() == 0) {
        mode_ = 0;
        g_TownMenuMessage.addMessage(getMessage(0x1f), getMessage(0x20));
        return;
    }
    g_TownMenuMessage.addMessage(getMessage(0x21), getMessage(0x22), getMessage(0x23));
    chosen_ = 1;
}

// 1: renaming, 0: leaving
THUMB void DqvJisanMenu::selectRename(int rename)
{
    g_TownMenuMessage.openMessageForTALK();
    if (rename == 1) {
        g_TownMenuMessage.addMessage(getMessage(0x2c));
        chosen_ = 1;
        return;
    }
    g_TownMenuMessage.addMessage(getMessage(0x49));
}
