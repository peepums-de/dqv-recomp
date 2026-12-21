// Dragon Quest V: from DQIV-DECOMP's src/ov016/casino/MaterielMenu_SLOT/MaterielMenu_SLOT.cpp, changed to DQV's
#include "ov016/casino/MaterielMenu_SLOT/MaterielMenu_SLOT.hpp"
#include "main/dss/Pad.hpp"
#include "ov009/casino/Casino_Slot.hpp"
#include "ov009/casino/CasinoSlot.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/sound/MenuSoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/cmn/CommonCounterInfo.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

// DQV: the game number picks the coin's worth and the reel set (1-4: 1
// coin, 5-8: 10 coins, 9 and on, and 0: 100 coins, reel set 4)
THUMB void MaterielMenu_SLOT::menuSetup()
{
    status::g_Party.setPlayerMode();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    int game = data_0209d6cc.getGameStatus();
    int reels;
    if (game < 5) {
        coinUnit_ = 1;
        slotType_ = game - 1;
        reels = slotType_;
    } else if (game < 9) {
        coinUnit_ = 10;
        slotType_ = game - 5;
        reels = slotType_;
    } else {
        coinUnit_ = 100;
        slotType_ = 4;
        reels = 0;
    }
    if (game == 0) {
        coinUnit_ = 100;
        slotType_ = 4;
        reels = 0;
    }
    Casino_Slot::getSingleton()->setSlotType(slotType_);
    CasinoSlot::getSingleton()->setSlotType(reels);
    int unit = coinUnit_;
    Casino_Slot::getSingleton()->m_coin_unit = unit;
    status_ = SLOT_START;
    messageCount_ = -1;
    haveCoin_ = 0;
    betCoin_ = 0;
}

#if 0  // not in DQV: DQV's linker removed it
THUMB void MaterielMenu_SLOT::setSlotType(int type)
{
    slotType_ = type;
}
#endif

THUMB void MaterielMenu_SLOT::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_GET_UPDOWN(&menuItem_);
}

THUMB void MaterielMenu_SLOT::menuDraw()
{
    drawSlotCoins(haveCoin_, 0);
}

THUMB void MaterielMenu_SLOT::menuUpdate()
{
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    if (!messageUpdate()) {
        statusUpdate();
    }
}

THUMB bool MaterielMenu_SLOT::messageUpdate()
{
    if (!g_TownMenuMessage.isOpen()) {
        return false;
    }
    int stat = g_TownMenuMessage.stat_;
    if (status_ == SLOT_RETRY && messageCount_ == 0) {
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            status_ = SLOT_START;
            messageCount_ = -1;
            g_TownMenuMessage.close();
        } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            status_ = SLOT_END;
            messageCount_ = -1;
            g_TownMenuMessage.close();
        }
    }
    closeMessage();
    return true;
}

THUMB void MaterielMenu_SLOT::statusUpdate()
{
    switch (status_) {
    case SLOT_START:
        if (messageCount_ == -1) {
            haveCoin_ = status::g_Party.unk_24;
            if (status::g_Party.unk_24 == 0) {
                showMessage(0xc96af);
                status_ = SLOT_END;
                messageCount_ = -1;
                return;
            }
            if (status::g_Party.unk_24 < coinUnit_) {
                showMessage(0xc96c5);           // DQV: fewer coins than one bet is worth
                status_ = SLOT_END;
                messageCount_ = -1;
                return;
            }
            showMessage(0xc96b2);
            menuItem_.active_ = 0;
            messageCount_++;
            Casino_Slot::getSingleton()->resetSlot();
            Casino_Slot::getSingleton()->addBets(haveCoin_, betCoin_);
            betCoin_ = Casino_Slot::getSingleton()->m_bet_coin;
        } else {
            inputUpdate();
        }
        break;
    case SLOT_GAME:
        gameUpdate();
        break;
    case SLOT_RESULT:
        if (resultCoin_ > 0) {
            TextAPI::setMACRO0(0x48, 0xf0000000, resultCoin_);
            showMessage(0xc96b7);
            status_ = SLOT_RESULT_EFFECT;
            messageCount_ = -1;
            // DQV: the fanfare by the slot's win
            if (CasinoSlot::getSingleton()->m_bingo_level == 2) {
                data_020c3d30.unkfunc_dqv_02030944(10, 0);
            } else if (CasinoSlot::getSingleton()->m_bingo_level == 1) {
                data_020c3d30.unkfunc_dqv_02030944(9, 0);
            } else {
                data_020c3d30.unkfunc_dqv_02030944(8, 0);
            }
        } else {
            showMessage(0xc96bd);
            status::g_Party.setCasinoCoin(haveCoin_);   // DQV: DqvPartyMoney::unkfunc_dqv_020330c8
            CasinoSlot::getSingleton()->unkfunc_dqv_0212ac60();
            status_ = SLOT_RETRY;
            messageCount_ = -1;
        }
        break;
    case SLOT_RESULT_EFFECT:
        resultEffectUpdate();
        status::g_Party.setCasinoCoin(haveCoin_);
        break;
    case SLOT_RETRY:
        if (messageCount_ == -1) {
            showMessage(0xc96c0);
            g_TownMenuMessage.setYesNo();
            messageCount_++;
        }
        break;
    case SLOT_END:
        g_TownMenuMessage.close();
        close();
        stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void MaterielMenu_SLOT::inputUpdate()
{
    menuItem_.execInput();
    switch (menuItem_.result_) {
    case 3:
    case 4:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        status_ = SLOT_END;
        messageCount_ = -1;
        break;
    case 2:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        if (betCoin_ > 0) {
            Casino_Slot::getSingleton()->startSlot();
            status_ = SLOT_GAME;
            messageCount_ = -1;
        }
        break;
    case 5:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        if (betCoin_ == 9) {            // DQV (DQIV: 5)
            Casino_Slot::getSingleton()->startSlot();
            status_ = SLOT_GAME;
            messageCount_ = -1;
        } else {
            Casino_Slot::getSingleton()->addCoin(haveCoin_);
            betCoin_ = Casino_Slot::getSingleton()->m_bet_coin;
            redraw_ = 1;
        }
        break;
    case 6:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        Casino_Slot::getSingleton()->subCoin(haveCoin_);
        betCoin_ = Casino_Slot::getSingleton()->m_bet_coin;
        redraw_ = 1;
        break;
    }
}

THUMB void MaterielMenu_SLOT::resultEffectUpdate()
{
    int oldCoin = haveCoin_;
    if (Casino_Slot::getSingleton()->showEffect()) {
        Casino_Slot::getSingleton()->cashAllCoin(haveCoin_);
        status::g_Party.setCasinoCoin(haveCoin_);   // DQV: DqvPartyMoney::unkfunc_dqv_020330c8
        CasinoSlot::getSingleton()->unkfunc_dqv_0212ac60();
        resultCoin_ = 0;
        status_ = SLOT_RETRY;
        messageCount_ = -1;
    }
    if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
        Casino_Slot::getSingleton()->cashAllCoin(haveCoin_);
        status::g_Party.setCasinoCoin(haveCoin_);
        resultCoin_ = 0;
    }
    Casino_Slot::getSingleton()->cashCoin(haveCoin_);
    if (oldCoin < haveCoin_) {
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_SLOT::gameUpdate()
{
    if (Casino_Slot::getSingleton()->runningSlot()) {
        resultCoin_ = 0;
        resultCoin_ = Casino_Slot::getSingleton()->getResultAllCoin();
        status_ = SLOT_RESULT;
        messageCount_ = -1;
    }
}

THUMB void MaterielMenu_SLOT::showMessage(int messageID)
{
    g_TownMenuMessage.openMessageForMENU();
    g_TownMenuMessage.addMessage(messageID);
}

THUMB void MaterielMenu_SLOT::closeMessage()
{
    if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
        g_TownMenuMessage.close();
    }
}
