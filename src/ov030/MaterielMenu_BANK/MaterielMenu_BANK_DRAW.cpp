// Dragon Quest V: from DQIV-DECOMP's src/ov030/MaterielMenu_BANK/MaterielMenu_BANK_DRAW.cpp, changed to DQV's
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

THUMB void MaterielMenu_BANK_DRAW::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_UP);
    menuItem_.active_ = 2;
    navigator_.setupBase();
    bankMoney_ = func_0201caf0();
    money_ = 0;
    mode_ = 0;
}

THUMB void MaterielMenu_BANK_DRAW::menuExecute()
{
    setPartyMode(1);
    MenuTemplate_materiel::MATERIEL_MONEY_SELECT(&menuItem_, menuItem_.active_, 3);
}

THUMB void MaterielMenu_BANK_DRAW::menuDraw()
{
    setPartyMode(1);
    if (mode_ == 0) {
        drawMoneyAndPartyWindows();
        return;
    }
    int open = g_TownMenuMessage.isOpen();
    drawBankAmountScreen(open, 0, money_);
    if (open == 0) {
        menuItem_.drawActive();
    }
}

THUMB void MaterielMenu_BANK_DRAW::menuUpdate()
{
    setPartyMode(1);
    if (messageUpdate() == false) {
        bankUpdate();
    }
}

THUMB bool MaterielMenu_BANK_DRAW::messageUpdate()
{
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 2) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
            }
        }
        return true;
    }
    if (mode_ == 0) {
        if (bankMoney_ == 0) {
            showMessage(0xf, 0x16);
            mode_ = 2;
        } else {
            TextAPI::setMACRO0(0x30, 0xf0000000, bankMoney_);
            showMessage(0x10, 0);
            mode_ = 1;
        }
        return true;
    }
    return false;
}

THUMB void MaterielMenu_BANK_DRAW::bankUpdate()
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
            cancelDrawfrom();
            return;
        }
        if (result == 2) {
            if (money_ == 0) {
                cancelDrawfrom();
            } else {
                bankDraw();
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

THUMB void MaterielMenu_BANK_DRAW::bankDraw()
{
    menuItem_.active_ = 2;
    int money = money_;
    if (money > bankMoney_) {
        showMessage(0x11, 0);
        money_ = 0;
        mode_ = 0;
        return;
    }
    if (money + getPartyGold() > 999999) {
        showMessage(0x12, 0);
        money_ = 0;
        mode_ = 0;
        return;
    }
    func_0201cafc(bankMoney_ - money);
    setPartyGold(money_ + getPartyGold());
    TextAPI::setMACRO0(0x37, 0xf0000000, money_);
    if (func_0201caf0() == 0) {
        showMessage(0x13, 0x16);
    } else {
        TextAPI::setMACRO0(0x30, 0xf0000000, func_0201caf0());
        showMessage(0x13, 0x15);
    }
    mode_ = 2;
}

THUMB void MaterielMenu_BANK_DRAW::cancelDrawfrom()
{
    if (bankMoney_ == 0) {
        showMessage(0x14, 0x16);
    } else {
        TextAPI::setMACRO0(0x30, 0xf0000000, bankMoney_);
        showMessage(0x14, 0x15);
    }
    mode_ = 2;
}

THUMB void MaterielMenu_BANK_DRAW::showMessage(int message1, int message2)
{
    int id1 = BankMessageData::getMessage(message1);
    int id2 = BankMessageData::getMessage(message2);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(id1);
    if (id2 != 0) {
        g_TownMenuMessage.addMessage(id2);
    }
}
