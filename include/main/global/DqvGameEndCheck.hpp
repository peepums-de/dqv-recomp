#pragma once
#include "globaldefs.h"

// Dragon Quest V: a global object (4 bytes at 0x020EFB48) asking whether the game
// runs part 4 (DQIV's GAME_END_PART); DQV's, not in DQIV
struct DqvGameEndCheck {
    int unk_00;
    DqvGameEndCheck();
    ~DqvGameEndCheck();
    bool isGameEndPart();
};

extern DqvGameEndCheck data_020efb48;
