#pragma once
#include <globaldefs.h>
#include "ov009/casino/Casino_SlotReel.hpp"

// DQV: five reels on the slot_drum table; a line pays for three or more of
// one image from the left (no lot drawn before the reels stop)
struct Casino_SlotMachine {
    int m_slot_tbl_type;                        // 0x00
    int unk_04;                                 // 0x04
    int m_line_anim[3];                         // 0x08  DQV: each row's bingo animation (CasinoSlot::setBingoAnim)
    Casino_SlotReel m_reel[5];                  // 0x14

    static int bingoBonusTable_[30];            // DQV: by the count of matches after the first (x6), and the image

    Casino_SlotMachine();
    ~Casino_SlotMachine();
    void setupSlot(int type);
    void resetSlot();
    bool scrollSlot();
    void setStopPosition();                     // DQV: each reel stops at random
    int getResultCoin(int line);
};
