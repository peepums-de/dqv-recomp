#pragma once
#include <globaldefs.h>

// Dragon Quest V: g_Global (0x020EFB2C): in DQV only 0x1C bytes, the arena's
// bet (Global.hpp declares this one, not DQIV's Global)
struct DqvUnk020efb2c {
    unsigned int betCoin_;                      // 0x00  (not cleared)
    int fightStadiumFlag_;                      // 0x04  an arena battle
    int unk_08;                                 // 0x08
    unsigned short diameter_;                   // 0x0C  the bet monster's odds
    unsigned short betMonsterID_;               // 0x0E
    unsigned char betOnIndex_;                  // 0x10
    signed char betMonsterSymbol_;              // 0x11  -1: none (BattleRoot's StadiumResultTask)
    unsigned char fightStadiumResult_;          // 0x12
    char unk_13;
    int doubleUpFlag_;                          // 0x14  (not cleared)
    int unk_18;                                 // 0x18
    DqvUnk020efb2c() { initialize(); }
    void initialize();                          // also the arena's new round
};
extern DqvUnk020efb2c g_Global;
