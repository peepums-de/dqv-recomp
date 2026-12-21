// Dragon Quest V: from DQIV-DECOMP's src/ov016/casino/MaterielMenuPoker/MaterielMenuPokerChangecard.cpp,
// changed to DQV's: the cards move through DqvPokerCardMotion, a won hand
// names its combination, YES pays the winnings out on the screen and NO
// goes to the double-up, and the coins stop at COIN_MAX
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerChangecard.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerBetcoin.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerHiandlow.hpp"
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
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDraw.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyCasinoCoins();        // DQV: the party's casino coins
extern "C" void setPartyCasinoCoins(unsigned int);    // DQV: sets the party's casino coins

#define COIN_MAX 9999999                        // DQV: the most casino coins

THUMB void MaterielMenuPokerChangecard::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem2_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_NONE);
    menuItem_.active_ = 0;
    menuItem2_.active_ = 0;
    cursor_.setupBase();
    cursor2_.setupBase();
    gameMode_ = 0;
    animation_ = 1;
    combination_ = -1;
    blink_ = 0;
    isPlaySound_ = 0;
    reverse_ = 0;
    betCoin_ = PokerManager::getSingleton()->betCoin_;
    getCoin_ = 0;
    haveCoin_ = getPartyCasinoCoins() - betCoin_;
    ang_ = 0x8000;
    gyre_ = 0;
    index_ = 0;
    distance_ = CasinoPokerDraw::getSingleton()->getDistance();
    DqvPokerCardMotion::getSingleton()->init();
    DqvPokerCardMotion::getSingleton()->setIndex(index_);
    DqvPokerCardMotion::getSingleton()->deal_.mode_ = 0;
    PokerManager::getSingleton()->dealCard(-1);
    for (int i = 0; i < 5; i++) {
        change_[i] = 0;
    }
}

THUMB void MaterielMenuPokerChangecard::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_POKER_SELECT_CARD(&menuItem_, menuItem_.active_);
    MenuTemplate_materiel::MATERIEL_POKER_SELECT_DEAL(&menuItem2_, menuItem2_.active_);
}

THUMB void MaterielMenuPokerChangecard::menuDraw()
{
    setPartyMode(1);
    int labels = 0;
    if (isPlaySound_ == 0) {
        switch (animation_) {
        case 0:
            // always true (shipped as in DQIV)
            if (gameMode_ != 3 || gameMode_ != 4) {
                labels = 1;
                menuItem_.drawActive();
                menuItem2_.drawActive();
            }
            break;
        case 1:
            pokerDealCard();
            break;
        case 2:
            pokerChangeCard();
            break;
        case 4:
            pokerReverseCard(false);
            break;
        case 5:
            pokerReverseCard(true);
            break;
        case 6:
            pokerGatherCard();
            break;
        }
    }
    int coin = betCoin_;
    if (blink_ == 1) {
        coin = getCoin_;
    }
    drawPokerCardsScreen(labels, haveCoin_, coin, change_, blink_);
}

THUMB void MaterielMenuPokerChangecard::menuUpdate()
{
    setPartyMode(1);
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    isPlaySound_ = 0;
    if (blink_ == 1 && animation_ == 0) {
        updateEffect();
    }
    if (animation_ == 1 || animation_ == 2) {
        return;
    }
    if (!messageUpdata()) {
        menuUpdata();
    }
}

THUMB bool MaterielMenuPokerChangecard::messageUpdata()
{
    if (g_TownMenuMessage.isOpen()) {
        if (gameMode_ == 6) {
            payoutUpdate();
            return true;
        }
        int stat = g_TownMenuMessage.stat_;
        if (stat == MENUBASE_STAT_OK) {
            messageOkUpdate();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            messageCancelUpdate();
        }
        return true;
    }
    if (gameMode_ == 0) {
        showMessage(0xc92d1, -1);
        gameMode_ = 1;
    }
    if ((gameMode_ == 2 && animation_ == 2) || animation_ == 4) {
        return true;
    }
    if (gameMode_ == 2 && animation_ == 3) {
        combination_ = PokerManager::getSingleton()->judgementCombination();
        if (combination_ == 0) {
            combination_ = -1;
            blink_ = 0;
            showMessage(0xc92f0, 0xc92f0 + 4);
            g_TownMenuMessage.setYesNo();
            gameMode_ = 4;
            setPartyCasinoCoins(haveCoin_);
            PokerManager::getSingleton()->setBetCoin(betCoin_);
            getCoin_ = 0;
        } else {
            blink_ = 1;
            getCoin_ = PokerManager::getSingleton()->getMultiple() * betCoin_;
            if (haveCoin_ + getCoin_ > COIN_MAX) {
                getCoin_ = COIN_MAX - haveCoin_;
            }
            if (haveCoin_ + getCoin_ * 2 > COIN_MAX) {
                TextAPI::setMACRO0(0x45, 0xf0000000, COIN_MAX - haveCoin_);
            } else {
                TextAPI::setMACRO0(0x45, 0xf0000000, getCoin_ * 2);
            }
            TextAPI::setMACRO0(0x84, 0xe0000000, unkfunc_dqv_ov019_02178f7c(combination_) + 0x20000000);
            TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
            TextAPI::setMACRO0(0x2e, 0xf0000000, 1);
            showMessage(0xc92d7, 0xc92d7 + 2);
            g_TownMenuMessage.setYesNo();
            gameMode_ = 3;
            PokerManager::getSingleton()->setGetCoin(getCoin_);
        }
        animation_ = 0;
    }
    return false;
}

THUMB void MaterielMenuPokerChangecard::menuUpdata()
{
    cursor_.setup(5, 1, 5);
    if (gameMode_ == 1) {
        int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
        if (result != 0) {
            if (result == 4 || result == 5) {
                int active = menuItem_.active_;
                PokerManager::getSingleton()->cardPosition_ = active;
                menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_NONE);
                menuItem2_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
                menuItem2_.result_ = 0;
                menuItem2_.lastresult_ = 0;
                gameMode_ = 2;
            } else if (result == 2) {
                change_[menuItem_.active_] = change_[menuItem_.active_] == 0 ? 1 : 0;
            }
            redraw_ = 1;
            return;
        }
    }
    cursor2_.setup(1, 1, 1);
    if (gameMode_ == 2) {
        int result = MenuUpdate_Assist::menuSelect(menuItem2_, cursor2_);
        if (result != 0) {
            if (result == 4 || result == 5) {
                menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
                menuItem2_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_NONE);
                menuItem_.active_ = PokerManager::getSingleton()->cardPosition_;
                menuItem_.result_ = 0;
                menuItem_.lastresult_ = 0;
                gameMode_ = 1;
            } else if (result == 2) {
                menuItem2_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_NONE);
                changeCard();
            }
            redraw_ = 1;
        }
    }
}

THUMB void MaterielMenuPokerChangecard::changeCard()
{
    for (int i = 0; i < 5; i++) {
        if (change_[i] == 0) {
            PokerManager::getSingleton()->dealCard(i);
        }
    }
    PokerManager::getSingleton()->clearDebugCard(-1);
    animation_ = 2;
    DqvPokerCardMotion::getSingleton()->setState(1);
}

THUMB void MaterielMenuPokerChangecard::showMessage(int mes1, int mes2)
{
    g_TownMenuMessage.openMessageForMENU();
    g_TownMenuMessage.addMessage(mes1);
    if (mes2 != -1) {
        g_TownMenuMessage.addMessage(mes2);
    }
}

THUMB void MaterielMenuPokerChangecard::pokerDealCard()
{
    DqvPokerCardMotion::getSingleton()->execute();
    if (DqvPokerCardMotion::getSingleton()->isEnd() == 1) {
        index_++;
        DqvPokerCardMotion::getSingleton()->setIndex(index_);
        if (index_ > 4) {
            index_ = 0;
            animation_ = 0;
            combination_ = PokerManager::getSingleton()->judgementCombination();
            if (combination_ != 0) {
                getCoin_ = PokerManager::getSingleton()->getMultiple() * betCoin_;
                data_020c3d30.unkfunc_dqv_02030944(8, 0);
                isPlaySound_ = 1;
                blink_ = 1;
            }
        }
    }
}

// the new cards are dealt face down, then all of them turn over (reverse_)
THUMB void MaterielMenuPokerChangecard::pokerChangeCard()
{
    while (change_[index_] != 0) {
        index_++;
        if (index_ > 4) {
            index_ = 0;
            if (reverse_ == 1) {
                reverse_ = 0;
                animation_ = 3;
                if (PokerManager::getSingleton()->judgementCombination()) {
                    setSoundNo();
                }
                DqvPokerCardMotion::getSingleton()->setState(1);
                return;
            }
            reverse_ = 1;
            DqvPokerCardMotion::getSingleton()->setState(0);
            return;
        }
    }
    DqvPokerCardMotion::getSingleton()->setIndex(index_);
    DqvPokerCardMotion::getSingleton()->execute();
    if (reverse_ == 1) {
        if (DqvPokerCardMotion::getSingleton()->isEnd() == 1) {
            index_++;
            if (index_ > 4) {
                index_ = 0;
                reverse_ = 0;
                animation_ = 3;
                if (PokerManager::getSingleton()->judgementCombination()) {
                    setSoundNo();
                }
                DqvPokerCardMotion::getSingleton()->setState(1);
                return;
            }
        }
    } else {
        if (DqvPokerCardMotion::getSingleton()->isEnd() == 1) {
            index_++;
            if (index_ > 4) {
                index_ = 0;
                reverse_ = 1;
                DqvPokerCardMotion::getSingleton()->setState(0);
            }
        }
    }
}

THUMB void MaterielMenuPokerChangecard::pokerReverseCard(bool doubleupNext)
{
    DqvPokerCardMotion::getSingleton()->setIndex(index_);
    DqvPokerCardMotion::getSingleton()->execute();
    if (DqvPokerCardMotion::getSingleton()->isEnd() == 1) {
        index_++;
        if (index_ > 4) {
            if (doubleupNext) {
                animation_ = 6;
                DqvPokerCardMotion::getSingleton()->setState(3);
                return;
            }
            close();
            data_ov019_02184de0.open();
        }
    }
}

THUMB void MaterielMenuPokerChangecard::pokerGatherCard()
{
    if (DqvPokerCardMotion::getSingleton()->isEnd() == 1) {
        close();
        data_ov019_0218599c.open();
        return;
    }
    for (int i = 0; i < 5; i++) {
        DqvPokerCardMotion::getSingleton()->setIndex(i);
        DqvPokerCardMotion::getSingleton()->execute();
    }
}

THUMB void MaterielMenuPokerChangecard::setSoundNo()
{
    isPlaySound_ = 1;
    int getCoin = PokerManager::getSingleton()->getMultiple() * betCoin_;
    int sound = 8;
    if (getCoin >= 10000) {
        sound = 10;
    } else if (getCoin >= 500) {
        sound = 9;
    }
    data_020c3d30.unkfunc_dqv_02030944(sound, 0);
}

THUMB void MaterielMenuPokerChangecard::updateEffect()
{
    if (effectCount_ > 90) {
        for (int i = 0; i < 5; i++) {
            if (PokerManager::getSingleton()->combinationCard_[i] == 1) {
                CasinoPokerDraw::getSingleton()->setEffect(i);
            }
        }
        effectCount_ = 0;
    } else {
        effectCount_++;
    }
}

// the winnings count into the coins, two a frame (A or Y: all at once)
THUMB void MaterielMenuPokerChangecard::payoutUpdate()
{
    SoundManager::playSe(0x154, 0);
    if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
        setPartyCasinoCoins(getCoin_ + getPartyCasinoCoins());
        getCoin_ = 0;
        haveCoin_ = getPartyCasinoCoins();
        gameMode_ = 8;
        redraw_ = 1;
    } else if (getCoin_ > 0) {
        if (getCoin_ == 1) {
            haveCoin_ += 1;
            getCoin_ = 0;
        } else {
            haveCoin_ += 2;
            getCoin_ -= 2;
        }
        redraw_ = 1;
    } else {
        gameMode_ = 8;
    }
    setPartyCasinoCoins(haveCoin_);
}

THUMB void MaterielMenuPokerChangecard::messageOkUpdate()
{
    switch (gameMode_) {
    case 5:
        gameMode_ = 6;
        break;
    case 3:
        g_TownMenuMessage.close();
        animation_ = 5;
        break;
    case 4:
        g_TownMenuMessage.close();
        animation_ = 4;
        redraw_ = 1;
        break;
    case 8:
        g_TownMenuMessage.close();
        showMessage(0xc92f4, -1);
        g_TownMenuMessage.setYesNo();
        betCoin_ = 0;
        getCoin_ = 0;
        blink_ = 0;
        PokerManager::getSingleton()->winningCombination_ = 0;
        gameMode_ = 4;
        redraw_ = 1;
        break;
    case 7:
        g_TownMenuMessage.close();
        gameMode_ = 3;
        if (getCoin_ + getPartyCasinoCoins() - betCoin_ > COIN_MAX) {
            getCoin_ = COIN_MAX - getPartyCasinoCoins();
        }
        PokerManager::getSingleton()->setGetCoin(getCoin_);
        TextAPI::setMACRO0(0x45, 0xf0000000, getCoin_ * 2);
        TextAPI::setMACRO0(0x2e, 0xf0000000, 1);
        showMessage(0xc92d9, -1);
        g_TownMenuMessage.setYesNo();
        break;
    default:
        g_TownMenuMessage.close();
        break;
    }
}

THUMB void MaterielMenuPokerChangecard::messageCancelUpdate()
{
    g_TownMenuMessage.close();
    if (gameMode_ == 3 || gameMode_ == 7) {
        TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
        showMessage(0xc92ec, -1);
        gameMode_ = 5;
        if (haveCoin_ + getCoin_ >= COIN_MAX) {
            betCoin_ = 0;
        }
    } else if (gameMode_ == 4) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
    }
}
