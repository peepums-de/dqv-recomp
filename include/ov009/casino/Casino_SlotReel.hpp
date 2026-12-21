#pragma once
#include <globaldefs.h>

// DQV: five reels on the slot_drum table (main's SlotDrumData), all of one
// size (DQIV: a type 4 reel set had 32 smaller images)
struct Casino_SlotReel {
    enum SLOT_ROLL_STATE {
        ROLLING = 0,
        BRAKE = 1,
        STOP = 2,
    };
    enum {
        REEL_IMG_NUM = 16,
        REEL_IMG_SIZE = 0x1000,
        ROLL_TOP_SPD = 0x555,
        ROLL_UNDER_SPD = 0xac,
    };

    signed char m_reel_no;                      // 0x00  DQV: 0-4 (set by Casino_SlotMachine)
    int m_roll_count;                           // 0x04
    int m_sub_roll_count;                       // 0x08
    int m_roll_pos;                             // 0x0C
    int m_roll_first_pos;                       // 0x10
    int m_roll_stop_pos;                        // 0x14
    int deBoostPosition_;                       // 0x18
    int deBoostFlag_;                           // 0x1C
    int m_drum_top;                             // 0x20  DQV: the reel set's first SlotDrumData record
    int m_roll_spd;                             // 0x24
    int m_slot_tbl_type;                        // 0x28
    SLOT_ROLL_STATE m_roll_state;               // 0x2C

    Casino_SlotReel();
    ~Casino_SlotReel();
    void setReel(int type);
    void setStopImageNum(int num);
    void setStopPosition(int position);
    void resetReel();
    SLOT_ROLL_STATE scrollReel();
    void rollSpeedUp();
    void rollSpeedDown();
    void reelRolling();
    bool checkPassingPoint(int point);
    int getImageNum(int row);                   // DQV: row 0 the middle, 1 the one above, 2 below
    int searchDeBoost(int speed);
    struct SlotDrumRecord* getDrum(int offset); // DQV
    int getImage(int num);                      // DQV: the image at a position of this reel
};
