#pragma once
#include "globaldefs.h"

// DQV: two town objects that switch between two looks together (main
// 0x02041AE0-0x02041BB8); the minecart rails' switches (data_020f0cd0)
struct DqvTownObjectPair {
    int unk_00;                                 // 0x00  the rail point it throws
    int uidA_;                                  // 0x04
    int stateA_;                                // 0x08  1 or 3
    int uidB_;                                  // 0x0C
    int stateB_;                                // 0x10

    void setup(int unk, int uidA, int stateA, int uidB, int stateB);
    void toggle();
};
extern int data_020f0b24;
extern DqvTownObjectPair data_020f0cd0[];
