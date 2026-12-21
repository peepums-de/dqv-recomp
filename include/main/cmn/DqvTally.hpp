#pragma once
#include <globaldefs.h>

// Dragon Quest V: the slime race's betting slip (0x020F2F24): up to 50
// coins over the pairs of slimes (overlay 34's menus fill it, the race
// part reads it); DQV's, not in DQIV
struct DqvTally {
    struct Entry {
        unsigned short unk_00;                  // 0x00  the pair's odds?
        unsigned short count_;                  // 0x02  the coins on the pair
    };
    Entry entry_[15];                           // 0x00  one per pair
    unsigned int total_;                        // 0x3C  at most 50; after the race, the winning pair's coins
    int unk_40;                                 // 0x40
    int unk_44;                                 // 0x44
    unsigned char mode_;                        // 0x48  the slimes running (5 or 6)
    unsigned char unk_49;
    unsigned short pairIndex_;                  // 0x4A  the pair that came in
    unsigned short unk_4c;                      // 0x4C  that pair's unk_00
    int unk_50;                                 // 0x50  kept by the resets
    unsigned char won_;                         // 0x54  1: a bet was on the pair (0xFF: no race yet)
    unsigned char sixth_;                       // 0x55  mode 6: 1 or 2 when slime 6 came first or second

    DqvTally() { clear(); }
    void clear();
    void resetMode6();
    void resetMode5();
    void resetMode6Flag();
    int add(int i);
    int remove(int i);
};

extern DqvTally data_020f2f24;
