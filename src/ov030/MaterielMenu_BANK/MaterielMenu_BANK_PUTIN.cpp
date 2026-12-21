// Dragon Quest V: from DQIV-DECOMP's src/ov030/MaterielMenu_BANK/MaterielMenu_BANK_PUTIN.cpp, changed to DQV's
#include "ov030/MaterielMenu_BANK/MaterielMenu_BANK.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyGold();        // DQV: the party's gold
extern "C" void setPartyGold(unsigned int);    // DQV: sets the party's gold
extern "C" unsigned int func_0201caf0();        // DQV: the bank's money
extern "C" void func_0201cafc(unsigned int);    // DQV: sets the bank's money

THUMB void MaterielMenu_BANK_PUTIN::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_UP);
    menuItem_.active_ = 2;
    navigator_.setupBase();
    bankMoney_ = func_0201caf0();
    money_ = 0;
    mode_ = 0;
}

THUMB void MaterielMenu_BANK_PUTIN::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_MONEY_SELECT(&menuItem_, menuItem_.active_, 3);
}

THUMB void MaterielMenu_BANK_PUTIN::menuDraw()
{
    setPartyMode(1);
    if (mode_ == 0) {
        drawMoneyAndPartyWindows();
        return;
    }
    int open = g_TownMenuMessage.isOpen();
    drawBankAmountScreen(open, 1, money_);
    if (open == 0) {
        menuItem_.drawActive();
    }
}

THUMB void MaterielMenu_BANK_PUTIN::menuUpdate()
{
    setPartyMode(1);
    if (messageUpdate() == false) {
        bankUpdate();
    }
}

THUMB bool MaterielMenu_BANK_PUTIN::messageUpdate()
{
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            if (mode_ == 3) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
            }
            if (mode_ == 2) {
                // fill the bank up
                int money = 99999000 - bankMoney_;
                func_0201cafc(99999000);
                setPartyGold(getPartyGold() - money);
                TextAPI::setMACRO0(0x34, 0xf0000000, money);
                TextAPI::setMACRO0(0x30, 0xf0000000, 99999000);
                showMessage(0xd, 0x15);
                mode_ = 3;
            }
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            if (mode_ == 2) {
                mode_ = 0;
            }
        }
        return true;
    }
    if (mode_ == 0) {
        if (bankMoney_ >= 99999000) {
            TextAPI::setMACRO0(0x30, 0xf0000000, bankMoney_);
            showMessage(8, 0x15);
            mode_ = 3;
        } else {
            showMessage(9, 0);
            mode_ = 1;
        }
        return true;
    }
    return false;
}

THUMB void MaterielMenu_BANK_PUTIN::bankUpdate()
{
    int addMoney = 0;
    switch (menuItem_.active_) {
    case 0:
        addMoney = 100000;
        break;
    case 1:
        addMoney = 10000;
        break;
    case 2:
        addMoney = 1000;
        break;
    }
    navigator_.setup(3, 1, 3);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        if (result == 3) {
            cancelPutin();
        }
        if (result == 2) {
            if (money_ == 0) {
                cancelPutin();
            } else {
                bankPutin();
            }
        }
        if (result == 4) {
            money_ += addMoney;
            if (money_ > 999000) {
                money_ = 999000;
            }
        }
        if (result == 5) {
            money_ -= addMoney;
            if (money_ < 0) {
                money_ = 0;
            }
        }
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_BANK_PUTIN::bankPutin()
{
    menuItem_.active_ = 2;
    int money = money_;
    if (money > getPartyGold()) {
        showMessage(0xa, 0);
        money_ = 0;
        mode_ = 0;
        return;
    }
    if (money + bankMoney_ > 99999000) {
        TextAPI::setMACRO0(0x34, 0xf0000000, 99999000 - bankMoney_);
        showMessage(0xb, 0xc);
        g_TownMenuMessage.setYesNo();
        money_ = 0;
        mode_ = 2;
        return;
    }
    func_0201cafc(money + bankMoney_);
    setPartyGold(getPartyGold() - money_);
    TextAPI::setMACRO0(0x31, 0xf0000000, money_);
    TextAPI::setMACRO0(0x30, 0xf0000000, func_0201caf0());
    showMessage(0xe, 0x15);
    mode_ = 3;
}

THUMB void MaterielMenu_BANK_PUTIN::cancelPutin()
{
    g_TownMenuMessage.close();
    g_TownMenuMessage.openMessageForTALK();
    if (bankMoney_ == 0) {
        showMessage(0x14, 0x16);
    } else {
        TextAPI::setMACRO0(0x30, 0xf0000000, bankMoney_);
        showMessage(0x14, 0x15);
    }
    mode_ = 3;
}

THUMB void MaterielMenu_BANK_PUTIN::showMessage(int message1, int message2)
{
    int id1 = BankMessageData::getMessage(message1);
    int id2 = BankMessageData::getMessage(message2);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(id1);
    if (id2 != 0) {
        g_TownMenuMessage.addMessage(id2);
    }
}
