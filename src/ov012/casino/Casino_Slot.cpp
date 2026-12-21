// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/Casino_Slot.cpp, changed to DQV's:
// Thumb, bets of m_coin_unit coins on up to 9 lines, no lot drawn (the
// reels stop at random and the lines are read after), coins up to 9999999
#include "ov009/casino/Casino_Slot.hpp"
#include "ov009/casino/CasinoSlot.hpp"
#include "ov009/casino/CasinoCamera.hpp"
#include "main/sound/SoundManager.hpp"

static short unk_0212ced4[6] = {0, 0, 0, 0, -910, 0};

THUMB Casino_Slot* Casino_Slot::getSingleton()
{
    static Casino_Slot casinoSlot;
    return &casinoSlot;
}

THUMB Casino_Slot::Casino_Slot()
{
    m_result_coin = 1;
    m_bet_coin = 0;
    m_slot_tbl_type = -1;
    m_roll_se_player = 0;
}

THUMB Casino_Slot::~Casino_Slot()
{
}

THUMB void Casino_Slot::setSlotType(int type)
{
    m_slot_tbl_type = type;
    m_bet_coin = 0;
    m_result_coin = 0;
    m_slot_machine.setupSlot(type);
}

THUMB void Casino_Slot::resetSlot()
{
    m_bet_coin = 0;
    m_result_coin = 0;
    m_slot_machine.resetSlot();
    CasinoSlot::getSingleton()->unkfunc_dqv_0212ac60();
}

THUMB void Casino_Slot::addCoin(int& coin)
{
    int bet = m_bet_coin;
    if (bet >= 9) {
        return;
    }
    if (coin < m_coin_unit) {
        return;
    }
    CasinoSlot::getSingleton()->setLineLamp(bet, true);
    SoundManager::playSe(0x156, 0);
    coin -= m_coin_unit;
    m_bet_coin++;
}

THUMB void Casino_Slot::addBets(int& coin, int count)
{
    bool added = false;
    for (int i = 0; i < count; i++) {
        int bet = m_bet_coin;
        if (bet < 9 && coin >= m_coin_unit) {
            CasinoSlot::getSingleton()->setLineLamp(bet, true);
            coin -= m_coin_unit;
            m_bet_coin++;
            added = true;
        }
    }
    if (added) {
        SoundManager::playSe(0x156, 0);
    }
}

THUMB void Casino_Slot::subCoin(int& coin)
{
    if (m_bet_coin <= 0) {
        return;
    }
    coin += m_coin_unit;
    m_bet_coin--;
    CasinoSlot::getSingleton()->setLineLamp(m_bet_coin, false);
    SoundManager::playSe(0x157, 0);
}

// the lines' coins are read per row: line i pays row i % 3's (as shipped)
THUMB int Casino_Slot::getResultAllCoin()
{
    int coin[9] = {0};
    for (int i = 0; i < 9; i++) {
        coin[i] = 0;
    }
    m_effect_flag = 0;
    int row = 0;
    for (int i = 0; i < m_bet_coin; i++) {
        coin[i] = m_slot_machine.getResultCoin(i);
    }
    CasinoSlot::getSingleton()->unkfunc_dqv_0212ac60();
    if (CasinoSlot::getSingleton()->m_bingo_level == 2) {
        CasinoSlot::getSingleton()->unkfunc_dqv_0212ad78();
        m_effect_flag = 1;
    }
    for (int i = 0; i < m_bet_coin; i++) {
        m_result_coin += coin[row];
        row++;
        if (row >= 3) {
            row -= 3;
        }
    }
    m_result_coin *= m_coin_unit;
    return m_result_coin;
}

THUMB bool Casino_Slot::runningSlot()
{
    bool stop = m_slot_machine.scrollSlot();
    if (stop) {
        SoundManager::stopSeWithIndex(0x158, 0);
    }
    return stop;
}

THUMB void Casino_Slot::cashCoin(int& coin)
{
    if (m_result_coin <= 0) {
        return;
    }
    coin++;
    if (coin > 9999999) {
        coin = 9999999;
    }
    SoundManager::playSe(0x154, 0);
    m_result_coin--;
}

THUMB void Casino_Slot::cashAllCoin(int& coin)
{
    coin += m_result_coin;
    if (coin > 9999999) {
        coin = 9999999;
    }
    m_result_coin = 0;
}

THUMB int Casino_Slot::startSlot()
{
    m_slot_machine.resetSlot();
    m_slot_machine.setStopPosition();
    m_result_coin = 0;
    m_roll_se_player = SoundManager::playSe(0x158, 0);
    return 0;
}

THUMB bool Casino_Slot::showEffect()
{
    if (m_effect_flag) {
        if (m_effect_counter < 240) {
            int angle = -0x50000;
            if (m_effect_counter < 120) {
                angle = (m_effect_counter << 14) - 0x50000;
                if (angle >= 0x10000) {
                    angle = 0x10000;
                }
            } else {
                int down = 0x10000 - ((m_effect_counter - 120) << 14);
                if (down > angle) {
                    angle = down;
                }
            }
            CasinoCamera::getSingleton()->camera_.setRotXYZ(dss::Vector3<short>(angle / 360, unk_0212ced4[3], unk_0212ced4[1]));
            m_effect_counter++;
        } else if (m_result_coin == 0) {
            CasinoCamera::getSingleton()->camera_.setRotXYZ(dss::Vector3<short>(unk_0212ced4[4], unk_0212ced4[2], unk_0212ced4[0]));
            m_effect_counter = 0;
            CasinoSlot::getSingleton()->stopEventAnim();
            return true;
        }
    } else {
        if (m_effect_counter >= 90 && m_result_coin == 0) {
            m_effect_counter = 0;
            CasinoSlot::getSingleton()->stopEventAnim();
            return true;
        }
        if (m_effect_counter < 90) {
            m_effect_counter++;
        }
    }
    return false;
}
