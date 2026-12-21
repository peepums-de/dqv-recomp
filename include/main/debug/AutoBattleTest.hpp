#pragma once
#include <globaldefs.h>

// automatic battle test: plays the encounters of the tiles firstTile_..lastTile_, playCount_ times
// DQV: 0x6C long; a field at 0x04, the tactics commands 7-11 and a fixed
// group (monster_, count_) when unk_00 is set
struct AutoBattleTest {
    int unk_00;                                 // 0x00  DQV: 1: battle monster_/count_ (the tiles are 0)
    int unk_04;                                 // 0x04  DQV
    int firstTile_;                             // 0x08
    int lastTile_;                              // 0x0C
    int playCount_;                             // 0x10
    int command_;                               // 0x14 battle command of the player 1 (DQV: 7-11 tactics 6 with 0-4)
    int command2_;                              // 0x18 battle command of the other players
    int noDamage_;                              // 0x1C
    int hpRate_;                                // 0x20 % of the max HP at the battle start
    int noDamageTurn_;                          // 0x24 monsters take no damage until this turn
    int endTurn_;                               // 0x28 the battle is stopped after this turn
    int state_;                                 // 0x2C
    int counter_;                               // 0x30 frames in the state
    int tile_;                                  // 0x34
    int play_;                                  // 0x38
    int unk_3c;                                 // 0x3C
    int unk_40;                                 // 0x40
    int unk_44;                                 // 0x44
    int act_;                                   // 0x48
    int monster_[4];                            // 0x4C  DQV
    int count_[4];                              // 0x5C  DQV

    AutoBattleTest();
    void update();                    // update
};

extern AutoBattleTest g_AutoBattleTest;
