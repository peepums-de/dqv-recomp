#include "ov029/MaterielMenu_COINSALEROOM/MaterielMenu_COINSALEROOM.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyCasinoCoins();        // DQV: the party's casino coins

THUMB void MaterielMenu_COINSALEROOM_ROOT::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_UP);
    menuItem_.active_ = 5;
    navigator_.setupBase();
    mode_ = 0;
    blink_ = 0;
    blinkCount_ = 0;
    coin_ = 0;
}

THUMB void MaterielMenu_COINSALEROOM_ROOT::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_COIN_SELECT(&menuItem_, menuItem_.active_, 6);
}

THUMB void MaterielMenu_COINSALEROOM_ROOT::menuDraw()
{
    if (g_TownMenuMessage.isMessageWAITPROG()) {
        setPartyMode(1);
        drawCoinSaleroomScreen(coin_, 1);
        if (blink_ != 0) {
            if (blinkCount_ > 15) {
                menuItem_.drawActive();
            }
            if (blinkCount_ == 0 || blinkCount_ == 16) {
                redraw_ = 1;
            }
            blinkCount_++;
            if (blinkCount_ > 30) {
                blinkCount_ = 0;
            }
        } else {
            menuItem_.drawActive();
        }
    }
}

THUMB void MaterielMenu_COINSALEROOM_ROOT::menuUpdate()
{
    setPartyMode(1);
    if (messageUpdata() == false) {
        buyCoinUpdata();
    }
}

THUMB bool MaterielMenu_COINSALEROOM_ROOT::messageUpdata()
{
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (getPartyCasinoCoins() == 9999999) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
                return true;
            }
        }
        return false;
    }
    switch (mode_) {
    case 0:
        if (getPartyCasinoCoins() == 9999999) {
            showMessage(1, 2, 3);
            mode_ = 3;
        } else {
            TextAPI::setMACRO0(0x2a, 0xf0000000, getPartyCasinoCoins());
            showMessage(1, 4, 5);
            g_TownMenuMessage.setMessageLastCursor(true);
            g_TownMenuMessage.addMessageWAITKEY();
            blink_ = 1;
        }
        break;
    case 1:
        TextAPI::setMACRO0(0x2a, 0xf0000000, getPartyCasinoCoins());
        showMessage(4, 5, 0);
        g_TownMenuMessage.setMessageLastCursor(true);
        g_TownMenuMessage.addMessageWAITKEY();
        blink_ = 1;
        break;
    case 3:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        return true;
    }
    return false;
}

THUMB void MaterielMenu_COINSALEROOM_ROOT::buyCoinUpdata()
{
    if (g_TownMenuMessage.isOpen() == 1 && g_TownMenuMessage.isMessageWAITPROG() == 1) {
        if (mode_ <= 1) {
            redraw_ = 1;
            mode_ = 2;
            return;
        }
        int addCoin = 0;
        switch (menuItem_.active_) {
        case 0:
            addCoin = 100000;
            break;
        case 1:
            addCoin = 10000;
            break;
        case 2:
            addCoin = 1000;
            break;
        case 3:
            addCoin = 100;
            break;
        case 4:
            addCoin = 10;
            break;
        case 5:
            addCoin = 1;
            break;
        }
        navigator_.setup(6, 1, 6);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result != 0) {
            if (result == 3) {
                showMessage(12, 0, 0);
                mode_ = 3;
            }
            if (result == 2) {
                if (coin_ == 0) {
                    showMessage(12, 0, 0);
                    mode_ = 3;
                } else {
                    g_TownMenuMessage.close();
                    close();
                    gMaterielMenu_COINSALEROOM_BUY.coin_ = coin_;
                    gMaterielMenu_COINSALEROOM_BUY.open();
                }
            }
            if (result == 4) {
                coin_ += addCoin;
                if (coin_ > 99999) {
                    coin_ = 99999;
                }
            }
            if (result == 5) {
                coin_ -= addCoin;
                if (coin_ < 0) {
                    coin_ = 0;
                }
            }
            if (result == 7) {
                menuItem_.active_ = 1;
            }
            if (menuItem_.active_ == 0) {
                menuItem_.active_ = 5;
            }
            redraw_ = 1;
        }
    }
}

THUMB void MaterielMenu_COINSALEROOM_ROOT::showMessage(int message1, int message2, int message3)
{
    int id1 = CoinMessageData::getMessage(message1);
    int id2 = CoinMessageData::getMessage(message2);
    int id3 = CoinMessageData::getMessage(message3);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(id1);
    if (id2 != 0) {
        g_TownMenuMessage.addMessage(id2);
    }
    if (id3 != 0) {
        g_TownMenuMessage.addMessage(id3);
    }
}
