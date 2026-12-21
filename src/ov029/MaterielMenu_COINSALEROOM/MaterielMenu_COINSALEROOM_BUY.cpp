#include "ov029/MaterielMenu_COINSALEROOM/MaterielMenu_COINSALEROOM.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyGold();        // DQV: the party's gold
extern "C" void setPartyGold(unsigned int);    // DQV: sets the party's gold
extern "C" unsigned int getPartyCasinoCoins();        // DQV: the party's casino coins
extern "C" void setPartyCasinoCoins(unsigned int);    // DQV: sets the party's casino coins

THUMB void MaterielMenu_COINSALEROOM_BUY::menuSetup()
{
    setPartyMode(1);
}

THUMB void MaterielMenu_COINSALEROOM_BUY::menuDraw()
{
    setPartyMode(1);
    drawCoinSaleroomScreen(coin_, 0);
}

THUMB void MaterielMenu_COINSALEROOM_BUY::menuUpdate()
{
    setPartyMode(1);
    if (messageUpdata() == false) {
        buyCoinMessage();
    }
}

THUMB bool MaterielMenu_COINSALEROOM_BUY::messageUpdata()
{
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            yesMessage();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            close();
            gMaterielMenu_COINSALEROOM_ROOT.open();
            gMaterielMenu_COINSALEROOM_ROOT.mode_ = 1;
        }
        return true;
    }
    return false;
}

THUMB void MaterielMenu_COINSALEROOM_BUY::buyCoinMessage()
{
    int coin = coin_;
    if (getPartyGold() < 20 * coin) {
        showMessage(6, 0);
        mode_ = 0;
        return;
    }
    if (coin + getPartyCasinoCoins() > 9999999) {
        int maxCoin = 9999999 - getPartyCasinoCoins();
        TextAPI::setMACRO0(0x38, 0xf0000000, maxCoin);
        showMessage(9, 0);
        mode_ = 1;
        return;
    }
    int gold = coin_ * 20;
    TextAPI::setMACRO0(0x49, 0xf0000000, coin);
    TextAPI::setMACRO0(0x46, 0xf0000000, gold);
    showMessage(7, 8);
    g_TownMenuMessage.setYesNo();
    mode_ = 2;
}

THUMB void MaterielMenu_COINSALEROOM_BUY::yesMessage()
{
    g_TownMenuMessage.close();
    switch (mode_) {
    case 0:
        close();
        gMaterielMenu_COINSALEROOM_ROOT.open();
        gMaterielMenu_COINSALEROOM_ROOT.mode_ = 1;
        break;
    case 1: {
        int maxCoin = 9999999 - getPartyCasinoCoins();
        TextAPI::setMACRO0(0x38, 0xf0000000, maxCoin);
        TextAPI::setMACRO0(0x43, 0xf0000000, maxCoin * 20);
        showMessage(10, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        break;
    }
    case 2:
        getCasinoCoin();
        break;
    case 3:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void MaterielMenu_COINSALEROOM_BUY::getCasinoCoin()
{
    unsigned int coin = getPartyCasinoCoins();
    if (coin + coin_ > 9999999) {
        setPartyGold(getPartyGold() - (9999999 - coin) * 20);
        setPartyCasinoCoins(9999999);
    } else {
        setPartyGold(getPartyGold() - coin_ * 20);
        setPartyCasinoCoins(coin_ + getPartyCasinoCoins());
    }
    showMessage(11, 0);
    mode_ = 3;
}

THUMB void MaterielMenu_COINSALEROOM_BUY::showMessage(int message1, int message2)
{
    int id1 = CoinMessageData::getMessage(message1);
    int id2 = CoinMessageData::getMessage(message2);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(id1);
    if (id2 != 0) {
        g_TownMenuMessage.addMessage(id2);
    }
}
