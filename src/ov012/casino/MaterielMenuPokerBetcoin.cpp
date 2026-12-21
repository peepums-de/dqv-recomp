// Dragon Quest V: from DQIV-DECOMP's src/ov016/casino/MaterielMenuPoker/MaterielMenuPokerBetcoin.cpp,
// changed to DQV's: the bet is kept in PokerManager and counted against the
// party's coins, the bet blinks by its own counter, and there is no
// showMessage (its two lines are written out at each use)
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerBetcoin.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerChangecard.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "ov009/casino/PokerManager.hpp"
#include "ov009/casino/CasinoPokerDraw.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyCasinoCoins();        // DQV: the party's casino coins

THUMB void MaterielMenuPokerBetcoin::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    menuItem_.active_ = 0;
    messageMode_ = 0;
    blinkCount_ = 0;
    blink_ = 0;
    CasinoPokerDraw::getSingleton()->setPoolPosition();
    PokerManager::getSingleton()->winningCombination_ = 0;
}

THUMB void MaterielMenuPokerBetcoin::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_POKER_BET_COIN(&menuItem_, menuItem_.active_);
}

THUMB void MaterielMenuPokerBetcoin::menuDraw()
{
    setPartyMode(1);
    int bet = PokerManager::getSingleton()->betCoin_;
    int coin = getPartyCasinoCoins();
    if (coin < bet) {
        bet = coin;
    }
    drawPokerBetScreen(coin - bet, bet, blink_);
}

THUMB void MaterielMenuPokerBetcoin::menuUpdate()
{
    setPartyMode(1);
    if (updateBetInput() != true) {
        updateMessage();
    }
}

THUMB bool MaterielMenuPokerBetcoin::updateBetInput()
{
    if (messageMode_ == 0) {
        if (getPartyCasinoCoins() == 0) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xc92ca);
            messageMode_ = 4;
        } else {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessageNOWAIT(0xc92cd);
            g_TownMenuMessage.addMessageWAITKEY();
            messageMode_ = 2;
        }
        return true;
    }
    if (!g_TownMenuMessage.isOpen() || !g_TownMenuMessage.isMessageWAITPROG()) {
        return false;
    }
    updateBlink();
    cursor_.setup(1, 1, 1);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result != 0) {
        int bet = PokerManager::getSingleton()->betCoin_;
        switch (result) {
        case 4:
            if (bet == getPartyCasinoCoins() || bet == 10) {
                PokerManager::getSingleton()->setBetCoin(bet);
                PokerManager::getSingleton()->cardPosition_ = 0;
                g_TownMenuMessage.close();
                g_TownMenuMessage.clearMessageWAITPROG();
                close();
                data_ov019_021863c0.open();
            } else {
                bet++;
                SoundManager::playSe(0x154, 0);
            }
            break;
        case 5:
            if (bet > 0) {
                bet--;
                SoundManager::playSe(0x154, 0);
            }
            break;
        case 2:
            if (bet != 0) {
                PokerManager::getSingleton()->setBetCoin(bet);
                PokerManager::getSingleton()->cardPosition_ = 0;
                g_TownMenuMessage.close();
                g_TownMenuMessage.clearMessageWAITPROG();
                close();
                data_ov019_021863c0.open();
            }
            break;
        case 3:
            g_TownMenuMessage.close();
            g_TownMenuMessage.clearMessageWAITPROG();
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xc92f4);
            g_TownMenuMessage.setYesNo();
            messageMode_ = 3;
            bet = 0;
            blinkCount_ = 0;
            break;
        }
        PokerManager::getSingleton()->setBetCoin(bet);
        redraw_ = 1;
    }
    return true;
}

THUMB void MaterielMenuPokerBetcoin::updateMessage()
{
    int stat = g_TownMenuMessage.stat_;
    if (stat == MENUBASE_STAT_OK) {
        if (messageMode_ == 4) {
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        }
        if (messageMode_ == 3) {
            messageMode_ = 0;
        }
    } else if (stat == MENUBASE_STAT_CANCEL) {
        g_TownMenuMessage.close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
    }
}

// DQV: the bet shows for 20 frames, then blinks off until 30
THUMB void MaterielMenuPokerBetcoin::updateBlink()
{
    if (blinkCount_ > 30) {
        blinkCount_ = 0;
        blink_ = 1;
        redraw_ = 1;
        return;
    }
    if (blinkCount_ == 10) {
        blink_ = 0;
        redraw_ = 1;
    }
    blinkCount_++;
}
