#pragma once
#include "globaldefs.h"

// DQV: the arena's line-up (overlay 37). DQV draws the card from the
// stadium_card table (StadiumCardData) by the party's best level; DQIV had a
// card list in the code.
struct FightStadiumManager {
    enum {
        MAX_GROUP_NUM = 4,
    };

    short monster_[4];          /* 0x00  0: none */
    short orderNumber_[4];      /* 0x08  -1: the only one of its kind */
    short diameter_[4];         /* 0x10  the odds, in tenths */
    short encount_;             /* 0x18 */
    short cardCount_;           /* 0x1A */

    FightStadiumManager() {}
    void setup();
    int getCardCount();
    int getMonsterID(int index);
    int getOrderCount(int index);
    int getDiameter(int index);
    void setMonsterMacro();     // the chosen monster's name for TextAPI
    void battleStart();
};

extern FightStadiumManager g_FightStadiumManager;
