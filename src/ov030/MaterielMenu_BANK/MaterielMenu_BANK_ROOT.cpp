// Dragon Quest V: from DQIV-DECOMP's src/ov030/MaterielMenu_BANK/MaterielMenu_BANK_ROOT.cpp, changed to DQV's
#include "ov030/MaterielMenu_BANK/MaterielMenu_BANK.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int func_0201caf0();        // DQV: the bank's money

THUMB void MaterielMenu_BANK_ROOT::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    mode_ = 0;
}

THUMB void MaterielMenu_BANK_ROOT::menuExecute()
{
    setPartyMode(1);
    MenuTemplate_materiel::MATERIEL_SHOP_ROOT(&menuItem_, menuItem_.active_);
}

THUMB void MaterielMenu_BANK_ROOT::menuDraw()
{
    if (g_TownMenuMessage.isMessageWAITPROG()) {
        setPartyMode(1);
        drawBankRootScreen();
        menuItem_.drawActive();
    }
}

THUMB void MaterielMenu_BANK_ROOT::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            if (mode_ == 0) {
                mode_ = 1;
                redraw_ = 1;
                return;
            }
            if (mode_ == 1) {
                navigator_.setup(1, 3, 3);
                int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
                if (result == 0) {
                    return;
                }
                if (result == 3) {
                    closeBank();
                }
                if (result == 2) {
                    g_TownMenuMessage.close();
                    switch (menuItem_.active_) {
                    case 0:
                        gMaterielMenu_BANK_PUTIN.open();
                        close();
                        break;
                    case 1:
                        gMaterielMenu_BANK_DRAW.open();
                        close();
                        break;
                    case 2:
                        closeBank();
                        break;
                    }
                }
                redraw_ = 1;
                return;
            }
        }
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 2) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
            }
        }
    } else if (mode_ == 0) {
        g_TownMenuMessage.openMessageForTALK();
        if (data_020d4718.isUseBank() == 0) {
            data_020d4718.setUseBank(1);
            for (int i = 0; i < 4; i++) {
                g_TownMenuMessage.addMessage(getMessage(i + 1));
            }
            g_TownMenuMessage.addMessageWAITKEY();
        } else if (func_0201caf0() == 0) {
            g_TownMenuMessage.addMessage(getMessage(5));
            g_TownMenuMessage.addMessageNOWAIT(getMessage(6));
            g_TownMenuMessage.addMessageWAITKEY();
        } else {
            TextAPI::setMACRO0(0x30, 0xf0000000, func_0201caf0());
            g_TownMenuMessage.addMessage(getMessage(5));
            g_TownMenuMessage.addMessageNOWAIT(getMessage(7));
            g_TownMenuMessage.addMessageWAITKEY();
        }
    }
}

THUMB void MaterielMenu_BANK_ROOT::closeBank()
{
    g_TownMenuMessage.openMessageForTALK();
    if (func_0201caf0() == 0) {
        g_TownMenuMessage.addMessage(getMessage(0x16));
    } else {
        TextAPI::setMACRO0(0x30, 0xf0000000, func_0201caf0());
        g_TownMenuMessage.addMessage(getMessage(0x15));
    }
    mode_ = 2;
}

THUMB int MaterielMenu_BANK_ROOT::getMessage(int index)
{
    return BankMessageData::getMessage(index);
}
