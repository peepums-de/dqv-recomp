// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/Casino_SlotMachine.cpp, changed to DQV's:
// Thumb, five reels whose images come from the slot_drum table, the reels
// stop at random (no lot or reel tables), and a line pays by how many of
// one image run from the left
#include "ov009/casino/Casino_SlotMachine.hpp"
#include "ov009/casino/CasinoSlot.hpp"
#include "main/dss/Random.hpp"

// six images for each count of matches after the first
int Casino_SlotMachine::bingoBonusTable_[30] = {
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    100, 20, 10, 8, 5, 3,
    1000, 200, 100, 50, 20, 6,
    10000, 2000, 1000, 200, 100, 20,
};

THUMB Casino_SlotMachine::Casino_SlotMachine()
{
}

THUMB Casino_SlotMachine::~Casino_SlotMachine()
{
}

THUMB void Casino_SlotMachine::setupSlot(int type)
{
    for (int i = 0; i < 5; i++) {
        m_reel[i].setReel(type);
        m_reel[i].m_reel_no = i;
    }
    m_slot_tbl_type = type;
    for (int i = 0; i < 3; i++) {
        m_line_anim[i] = 0;
    }
    CasinoSlot::getSingleton()->m_bingo_level = 0;
}

THUMB void Casino_SlotMachine::resetSlot()
{
    for (int i = 0; i < 5; i++) {
        m_reel[i].resetReel();
    }
    for (int i = 0; i < 3; i++) {
        m_line_anim[i] = 0;
    }
    CasinoSlot::getSingleton()->m_bingo_level = 0;
}

THUMB bool Casino_SlotMachine::scrollSlot()
{
    int stop = 0;
    m_reel[0].deBoostFlag_ = 1;
    for (int i = 0; i < 5; i++) {
        int state = m_reel[i].scrollReel();
        if (state == Casino_SlotReel::BRAKE) {
            if (i < 4) {
                m_reel[i + 1].deBoostFlag_ = 1;
            }
        } else if (state == Casino_SlotReel::STOP) {
            stop++;
        }
        CasinoSlot::getSingleton()->rotReel(i, m_reel[i].m_roll_pos);
    }
    return stop == 5;
}

THUMB void Casino_SlotMachine::setStopPosition()
{
    for (int i = 0; i < 5; i++) {
        m_reel[i].setStopImageNum(dssrand::rand(Casino_SlotReel::REEL_IMG_NUM));
    }
}

// lines 0-8 run along rows 0-2 (the middle, above, below)
THUMB int Casino_SlotMachine::getResultCoin(int line)
{
    int image[5] = {0};
    for (int i = 0; i < 5; i++) {
        image[i] = 0;
    }
    int rows[9] = {0, 1, 2, 0, 1, 2, 0, 1, 2};
    int count = 0;
    int last = -1;
    int coin = 0;
    int row = line % 3;
    for (int i = 0; i < 5; i++) {
        image[i] = m_reel[i].getImageNum(rows[row]);
        image[i] = m_reel[i].getImage(image[i]);
        if (last == image[i]) {
            count++;
        } else {
            if (count >= 2) {
                break;
            }
            count = 0;
            last = image[i];
        }
    }
    if (count >= 2) {
        coin = bingoBonusTable_[count * 6 + last];
        m_line_anim[row] = CasinoSlot::getSingleton()->setBingoAnim(last, count);
        CasinoSlot::getSingleton()->setBingoLevel(0);
        if (coin >= 100) {
            CasinoSlot::getSingleton()->setBingoLevel(1);
        }
        if (coin >= 10000) {
            CasinoSlot::getSingleton()->setBingoLevel(2);
        }
    }
    if (coin > 0) {
        CasinoSlot::getSingleton()->setLineBingo(line);
    }
    return coin;
}
