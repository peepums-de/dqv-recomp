// Dragon Quest V: from DQIV-DECOMP's src/ov016/casino/MaterielMenuPoker/MaterielMenuPokerHiandlow.cpp,
// changed to DQV's: two cards are dealt, the player calls high or low on
// the second (PokerManager's select card), the cards move through
// DqvPokerCardMotion, and the winnings pay out on the screen
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerHiandlow.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerBetcoin.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "ov009/casino/PokerManager.hpp"
#include "ov009/casino/CasinoPokerDraw.hpp"
#include "ov012/DqvPokerCardMotion.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Pad.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyCasinoCoins();        // DQV: the party's casino coins
extern "C" void setPartyCasinoCoins(unsigned int);    // DQV: sets the party's casino coins

#define COIN_MAX 9999999                        // DQV: the most casino coins

THUMB void MaterielMenuPokerHiandlow::menuSetup()
{
    setPartyMode(1);
    menu_command_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    menu_command_.active_ = 0;
    cursor_command_.setupBase();
    PokerManager::getSingleton()->startSelectCard();
    gameMode_ = 0;
    doubleupCount_ = 0;
    getCoin_ = PokerManager::getSingleton()->getCoin_;
    int bet = PokerManager::getSingleton()->betCoin_;
    haveCoin_ = getPartyCasinoCoins() - bet;
    win_ = 0;
    isPlaySound_ = 0;
    moveMode_ = 1;
    CasinoPokerDraw::getSingleton()->showTwoCards();
    DqvPokerCardMotion::getSingleton()->setState(3);
    DqvPokerCardMotion::getSingleton()->deal_.mode_ = 1;
}

THUMB void MaterielMenuPokerHiandlow::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_POKER_HI_AND_LOW(&menu_command_, menu_command_.active_);
}

THUMB void MaterielMenuPokerHiandlow::menuDraw()
{
    if (isPlaySound_ != 0) {
        return;
    }
    setPartyMode(1);
    drawPokerDoubleUpScreen(gameMode_, haveCoin_, getCoin_, win_);
    if (gameMode_ == 1) {
        menu_command_.drawActive();
    }
    switch (DqvPokerCardMotion::getSingleton()->state_) {
    case 0:
    case 1:
        moveCardUpdate();
        break;
    case 2:
        openCardUpdate();
        break;
    case 3:
        gatherCardUpdate();
        break;
    }
}

THUMB void MaterielMenuPokerHiandlow::menuUpdate()
{
    setPartyMode(1);
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    isPlaySound_ = 0;
    if (!messageUpdate()) {
        statusUpdate();
    }
}

THUMB bool MaterielMenuPokerHiandlow::messageUpdate()
{
    if (DqvPokerCardMotion::getSingleton()->state_ != 4) {
        return true;
    }
    if (g_TownMenuMessage.isOpen()) {
        if (gameMode_ == 8) {
            payoutUpdate();
            return true;
        }
        int stat = g_TownMenuMessage.stat_;
        if (stat == MENUBASE_STAT_OK) {
            if (gameMode_ != 7) {
                g_TownMenuMessage.close();
            }
            messageOkUpdate();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            messageCancelUpdate();
        }
        return true;
    }
    if (gameMode_ == 0) {
        showMessage(0xc92dd, 0);
        return true;
    }
    if (gameMode_ == 11) {
        doubleupCount_++;
        getCoin_ *= 2;
        PokerManager::getSingleton()->setGetCoin(getCoin_);
        win_ = 1;
        if (haveCoin_ + getCoin_ > COIN_MAX) {
            getCoin_ = COIN_MAX - haveCoin_;
            TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
            showMessage(0xc92e0, 0xc92e0 + 3);
            g_TownMenuMessage.setYesNo();
            gameMode_ = 6;
            moveMode_ = 2;
        } else {
            TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
            showMessage(0xc92e0, 0);
            gameMode_ = 3;
            dss::Fix32Vector3 pos = CasinoPokerDraw::getSingleton()->getCardPosition(1);
            DqvPokerCardMotion::getSingleton()->slide_.direction_ = 3;
            DqvPokerCardMotion::getSingleton()->setTarget(pos);
            moveMode_ = 1;
        }
        return true;
    }
    return false;
}

THUMB void MaterielMenuPokerHiandlow::statusUpdate()
{
    int result = MenuUpdate_Assist::menuSelect(menu_command_, cursor_command_);
    cursor_command_.setup(1, 2, 2);
    if (result == 0) {
        return;
    }
    if (gameMode_ == 12) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        return;
    }
    if (result == 2) {
        gameMode_ = 2;
        DqvPokerCardMotion::getSingleton()->setState(0);
        moveMode_ = 0;
    }
    redraw_ = 1;
}

THUMB void MaterielMenuPokerHiandlow::messageOkUpdate()
{
    switch (gameMode_) {
    case 0:
        gameMode_ = 1;
        break;
    case 3:
        DqvPokerCardMotion::getSingleton()->setState(2);
        break;
    case 4:
    case 5:
        DqvPokerCardMotion::getSingleton()->setState(1);
        moveMode_ = 2;
        break;
    case 6: {
        gameMode_ = 3;
        dss::Fix32Vector3 pos = CasinoPokerDraw::getSingleton()->getCardPosition(1);
        DqvPokerCardMotion::getSingleton()->slide_.direction_ = 3;
        DqvPokerCardMotion::getSingleton()->setTarget(pos);
        DqvPokerCardMotion::getSingleton()->setState(2);
        break;
    }
    case 7:
        gameMode_ = 8;
        getPartyCasinoCoins();                        // its value unused (as shipped)
        break;
    case 9:
        gameMode_ = 0;
        win_ = 0;
        break;
    case 10:
        DqvPokerCardMotion::getSingleton()->setState(1);
        break;
    case 1:
    case 2:
    case 8:
    case 11:
    case 12:
    case 13:
        break;
    }
}

THUMB void MaterielMenuPokerHiandlow::messageCancelUpdate()
{
    switch (gameMode_) {
    case 0:
        gameMode_ = 1;
        break;
    case 4:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    case 6:
    case 9:
        menu_command_.active_ = 0;
        TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
        showMessage(0xc92ec, 0);
        gameMode_ = 7;
        break;
    case 10:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    case 1:
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
    case 11:
    case 12:
    case 13:
        break;
    }
}

THUMB void MaterielMenuPokerHiandlow::judgementHiAndLow()
{
    switch (PokerManager::getSingleton()->getSelectCard()) {
    case 0:
        gameMode_ = 11;
        setSoundNo();
        break;
    case 1: {
        getCoin_ = 0;
        PokerManager::getSingleton()->setGetCoin(0);
        PokerManager::getSingleton()->winningCombination_ = 0;
        int bet = PokerManager::getSingleton()->betCoin_;
        setPartyCasinoCoins(getPartyCasinoCoins() - bet);
        doubleupCount_ = 0;
        win_ = 0;
        showMessage(0xc92f0, 0xc92f0 + 4);
        g_TownMenuMessage.setYesNo();
        gameMode_ = 4;
        break;
    }
    case 2:
        doubleupCount_++;
        showMessage(0xc92e9, 0);
        gameMode_ = 5;
        break;
    }
    menu_command_.active_ = 0;
}

THUMB void MaterielMenuPokerHiandlow::showMessage(int mes1, int mes2)
{
    g_TownMenuMessage.openMessageForMENU();
    g_TownMenuMessage.addMessage(mes1);
    if (mes2 != 0) {
        g_TownMenuMessage.addMessage(mes2);
    }
}

// the winnings count into the coins, two a frame (A or Y: all at once)
THUMB void MaterielMenuPokerHiandlow::payoutUpdate()
{
    SoundManager::playSe(0x154, 0);
    if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
        setPartyCasinoCoins(getCoin_ + getPartyCasinoCoins());
        getCoin_ = 0;
        haveCoin_ = getPartyCasinoCoins();
        redraw_ = 1;
        if (haveCoin_ == COIN_MAX) {
            gameMode_ = 12;
        } else {
            showMessage(0xc92f4, 0);
            g_TownMenuMessage.setYesNo();
            gameMode_ = 10;
        }
    } else if (getCoin_ > 0) {
        if (getCoin_ == 1) {
            haveCoin_ += 1;
            getCoin_ = 0;
        } else {
            haveCoin_ += 2;
            getCoin_ -= 2;
        }
        redraw_ = 1;
    } else if (haveCoin_ == COIN_MAX) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
    } else {
        showMessage(0xc92f4, 0);
        g_TownMenuMessage.setYesNo();
        gameMode_ = 10;
    }
    setPartyCasinoCoins(haveCoin_);
}

THUMB void MaterielMenuPokerHiandlow::gatherCardUpdate()
{
    if (DqvPokerCardMotion::getSingleton()->isEnd() == 1) {
        DqvPokerCardMotion::getSingleton()->setState(4);
        if (gameMode_ == 3) {
            if (haveCoin_ + getCoin_ * 2 > COIN_MAX) {
                TextAPI::setMACRO0(0x45, 0xf0000000, COIN_MAX - haveCoin_);
            } else {
                TextAPI::setMACRO0(0x45, 0xf0000000, getCoin_ * 2);
            }
            TextAPI::setMACRO0(0x2e, 0xf0000000, doubleupCount_ + 1);
            showMessage(0xc92d9, 0);
            g_TownMenuMessage.setYesNo();
            gameMode_ = 9;
            return;
        }
        if (gameMode_ == 4) {
            gameMode_ = 10;
            CasinoPokerDraw::getSingleton()->setPoolPosition();
            for (int i = 0; i < 5; i++) {
                CasinoPokerDraw::getSingleton()->setCardAngle(i, 0);
                CasinoPokerDraw::getSingleton()->unkfunc_dqv_02129188(i, 0);
            }
            DqvPokerCardMotion::getSingleton()->setState(3);
            return;
        }
        if (gameMode_ == 10) {
            close();
            data_ov019_02184de0.open();
            return;
        }
        DqvPokerCardMotion::getSingleton()->setState(0);
        moveMode_ = 1;
        return;
    }
    if (gameMode_ == 3) {
        DqvPokerCardMotion::getSingleton()->setIndex(0);
        DqvPokerCardMotion::getSingleton()->execute();
        return;
    }
    int count = 5;
    if (gameMode_ == 4) {
        count = 2;
    }
    for (int i = 0; i < count; i++) {
        DqvPokerCardMotion::getSingleton()->setIndex(i);
        DqvPokerCardMotion::getSingleton()->execute();
    }
}

THUMB void MaterielMenuPokerHiandlow::moveCardUpdate()
{
    if (DqvPokerCardMotion::getSingleton()->isEnd() == 1) {
        DqvPokerCardMotion::getSingleton()->setState(4);
        if (gameMode_ == 0) {
            return;
        }
        if (gameMode_ == 2) {
            PokerManager::getSingleton()->setSelectCard(menu_command_.active_);
            judgementHiAndLow();
            return;
        }
        if (gameMode_ == 5) {
            gameMode_ = 0;
            DqvPokerCardMotion::getSingleton()->setState(0);
            moveMode_ = 1;
            return;
        }
        if (gameMode_ == 4 || gameMode_ == 10) {
            DqvPokerCardMotion::getSingleton()->setState(3);
            gameMode_ = 4;
        }
        return;
    }
    switch (moveMode_) {
    case 0:
        DqvPokerCardMotion::getSingleton()->setIndex(0);
        DqvPokerCardMotion::getSingleton()->execute();
        break;
    case 1:
        DqvPokerCardMotion::getSingleton()->setIndex(1);
        DqvPokerCardMotion::getSingleton()->execute();
        break;
    case 2:
        DqvPokerCardMotion::getSingleton()->setIndex(0);
        DqvPokerCardMotion::getSingleton()->execute();
        DqvPokerCardMotion::getSingleton()->setIndex(1);
        DqvPokerCardMotion::getSingleton()->execute();
        break;
    }
}

THUMB void MaterielMenuPokerHiandlow::openCardUpdate()
{
    if (DqvPokerCardMotion::getSingleton()->isEnd() == 1) {
        CasinoPokerDraw::getSingleton()->unkfunc_dqv_02129188(0, 0);
        CasinoPokerDraw::getSingleton()->showTwoCards();
        CasinoPokerDraw::getSingleton()->setCardAngle(1, 0);
        setCard(1, 1);
        CasinoPokerDraw::getSingleton()->setCardAngle(0, 0x8000);
        setCard(0, 0);
        DqvPokerCardMotion::getSingleton()->setState(3);
        return;
    }
    DqvPokerCardMotion::getSingleton()->setIndex(0);
    DqvPokerCardMotion::getSingleton()->execute();
}

THUMB void MaterielMenuPokerHiandlow::setCard(int index, int card)
{
    int type = PokerManager::getSingleton()->getSelectCardType(card);
    int no = 0;
    if (type != TYPE_JOKER) {
        no = PokerManager::getSingleton()->getSelectCardNo(card);
    }
    CasinoPokerDraw::getSingleton()->setCardTexture(index, type, no);
}

THUMB void MaterielMenuPokerHiandlow::setSoundNo()
{
    isPlaySound_ = 1;
    int getCoin = getCoin_ * 2;
    int sound = 8;
    if (getCoin >= 10000) {
        sound = 10;
    } else if (getCoin >= 500) {
        sound = 9;
    }
    data_020c3d30.unkfunc_dqv_02030944(sound, 0);
}
