#pragma once
#include "main/dss/DssUtils.hpp"
// Dragon Quest V: the sugoroku (T 'n' T board) state in main's .bss, as the
// board's script commands (overlay 28) use it. Not named yet: members by
// offset.

// a board square (0x020DC090 on: 0x34 bytes each, after data_020dc07c's
// 0x14; the board's own walking commands read them). Its own functions are
// src/main/status/DqvNode.cpp.
struct DqvSugorokuSquare {
    unsigned short id_;                         // 0x00
    unsigned short panel_;                      // 0x02 (its SugorokuPanelData record - 1; 0: the start)
    dss::Fix32Vector3 pos_;                     // 0x04
    DqvSugorokuSquare* next_[3];                // 0x10 (the squares ahead: [0] the next, [1] a fork's other)
    DqvSugorokuSquare* prev_[3];                // 0x1C (the squares that lead here, filled from [1])
    DqvSugorokuSquare* unk_28;                  // 0x28 (the square behind)
    unsigned short exitMap_;                    // 0x2C (a way off the board: the map, 0 none)
    unsigned short exitSquare_;                 // 0x2E (and the square to come back to)
    unsigned short kind_;                       // 0x30 (3: a fork)

    void set(unsigned short id, unsigned short panel, unsigned short kind, unsigned short exitMap, unsigned short exitSquare);
    void setNext(int way, DqvSugorokuSquare* square);   // and this one into its prev_
    void addPrev(DqvSugorokuSquare* square);
    void clear();
    int getPanelNo() { return panel_ + 0x1b; }
    dss::Fix32Vector3& getPos() { return pos_; }  // the panel's number as the board's scripts use it
};

// 0x020DE3BC: the chance square being read (an index into
// SugorokuChanceData), then what it does
struct DqvUnk020de3bc {
    unsigned short chance_;                     // 0x00
    unsigned short points_;                     // 0x02 (the board's points, up to 999)
    unsigned char unk_04;                       // 0x04
    signed char unk_05;                         // 0x05 (the squares left to walk)
    signed char unk_06;                         // 0x06 (the die's number)
    signed char unk_07;                         // 0x07 (a number for the next die roll, 0 none)

    int getPoints() { return points_; }
};

// 0x020DC07C: the board's state (main 0x0203828C-0x02038768,
// src/main/global/DqvSugorokuState.cpp): the squares, the walk and the
// squares walked. Files decompiled before it reach its members by dsd's
// names (the structs below; config/eur/aliases.txt)
struct DqvUnk020dc07c {
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
    unsigned int unk_0c;                        // 0x0C (the board's state: 4 before a board battle, 7 timed)
    unsigned short unk_10;                      // 0x10 (the battle's monster group)
    DqvSugorokuSquare squares_[160];            // 0x14
    int squareCount_;                           // 0x2094 (the squares set up)
    DqvSugorokuSquare* route_[60];              // 0x2098 (the squares walked, by step)
    DqvSugorokuSquare* history_[60];            // 0x2188 (the square now, then the ones before it)
    int steps_;                                 // 0x2278 (route_'s count)
    DqvSugorokuSquare* unk_227c;                // 0x227C (the square the player stands on)
    int unk_2280;                               // 0x2280
    DqvSugorokuSquare now_;                     // 0x2284 (a copy of history_[0])
    int savedBoard_;                            // 0x22B8 (the board left: DqvGameStart::setExtraLinkTown)
    dss::Fix32Vector3 savedPos_;                // 0x22BC (where it was left)
    short savedDir_;                            // 0x22C8 (and the direction)
    int unk_22cc;                               // 0x22CC
    int unk_22d0;                               // 0x22D0 (1: the die rolls 1-3)
    signed char unk_22d4;                       // 0x22D4 (how many times)
    int unk_22d8;                               // 0x22D8
    int unk_22dc;                               // 0x22DC
    int unk_22e0;                               // 0x22E0
    int unk_22e4;                               // 0x22E4 (the board's map number)
    int unk_22e8;                               // 0x22E8 (the square's id)
    int unk_22ec;                               // 0x22EC
    dss::Fix32Vector3 unk_22f0;                 // 0x22F0 (where the board's end puts the player)
    int unk_22fc;                               // 0x22FC
    int unk_2300;                               // 0x2300 (the board menu's choice; DqvUnk020de37c's view)
    int unk_2304;                               // 0x2304 (the town the board was entered from: its map)
    int unk_2308;                               // 0x2308 (and the square)
    int unk_230c;                               // 0x230C
    int unk_2310;                               // 0x2310 (the board's way out: DqvGameStart's map)
    int unk_2314;                               // 0x2314 (and the square to come back to)
    int leftMap_;                               // 0x2318 (the board's map when it was left)
    int leftSquare_;                            // 0x231C (and the square)
    int unk_2320;                               // 0x2320 (DqvUnk020de37c's unk_20)
    int unk_2324;                               // 0x2324 (DqvUnk020de37c's unk_24)
    DqvSugorokuSquare* marked_[4];              // 0x2328 (the four marked squares, once walked)
    unsigned short markId_[4];                  // 0x2338 (their ids)
    DqvUnk020de3bc chance_;                     // 0x2340

    DqvUnk020dc07c();
    void reset();                               // a new board (keeps the walk in a board battle)
    void addSquare(unsigned short id, unsigned short panel, unsigned short kind, unsigned short exitMap, unsigned short exitSquare, dss::Fix32Vector3* pos);
    void linkNext(int square, int way, int next);
    void linkBack(int square, int back);
    int getSteps();                             // the squares walked
    void step(DqvSugorokuSquare* square);       // one more
    void stepBack();                            // one back
    int getSavedBoard();
    dss::Fix32Vector3* getSavedPos();
    short getSavedDir();
    void startWalk();
    void endWalk();
    void push(DqvSugorokuSquare* square);       // into history_, and now_ a copy
    void pop();
    int isStarted();                            // unk_0c set
    int isMarkWalked(int id);                   // 1: the marked square with that id was walked
    DqvSugorokuSquare* getMarked(int id);
};
extern DqvUnk020dc07c data_020dc07c;

// 0x020DE0FC: the board's squares
struct DqvUnk020de0fc {
    unsigned char unk_00[0x14];                 // 0x00
    int squareCount_;                           // 0x14
    DqvSugorokuSquare* route_[90];              // 0x18 (the squares walked; data_020de27c.unk_78 counts them)
};
extern DqvUnk020de0fc data_020de0fc;

extern DqvSugorokuSquare* data_020de2f8;        // the square the player stands on
extern int data_020de360;                       // the board's map number
extern dss::Fix32Vector3 data_020de36c;         // where the board's end puts the player
// data_020de2fc's unk_04: the arrows reach it by its own address (dsd's data_020de300)
extern unsigned short data_020de300;
extern int data_020de364;                       // the square's id


// 0x020DE27C
struct DqvUnk020de27c {
    unsigned char unk_00[0x78];                 // 0x00
    int unk_78;                                 // 0x78 (the squares walked: data_020de0fc.route_)
    DqvSugorokuSquare* unk_7c;                  // 0x7C (the square reached)
};
extern DqvUnk020de27c data_020de27c;

// 0x020DE2FC
struct DqvUnk020de2fc {
    unsigned char unk_00[4];                    // 0x00
    unsigned short unk_04;                      // 0x04 (a fork square's id: the way back)
    unsigned char unk_06[0x38 - 6];
    int unk_38;                                 // 0x38 (the map left for the board: a script command, 0x0202ED28)
    dss::Fix32Vector3 unk_3c;                   // 0x3C (and the player's place there)
    short unk_48;                               // 0x48 (and direction)
    unsigned char unk_4a[2];
    int unk_4c;                                 // 0x4C
    int unk_50;                                 // 0x50
    int unk_54;                                 // 0x54
    int unk_58;                                 // 0x58
    int unk_5c;                                 // 0x5C
    int unk_60;                                 // 0x60
    int unk_64;                                 // 0x64 (a way off the board: the map)
    int unk_68;                                 // 0x68 (and the square)
    int unk_6c;                                 // 0x6C (the map the board's end goes to)
    unsigned char unk_70[0x7c - 0x70];
    int unk_7c;                                 // 0x7C
};
extern DqvUnk020de2fc data_020de2fc;

// 0x020DE33C
struct DqvUnk020de33c {
    unsigned char unk_00[0x14];                 // 0x00
    unsigned char unk_14;                       // 0x14
};
extern DqvUnk020de33c data_020de33c;

extern DqvUnk020de3bc data_020de3bc;
// data_020de3bc's unk_07: the die reaches it by its own address (dsd's data_020de3c3)
extern signed char data_020de3c3;
extern int data_020de34c;                       // 1: the die rolls 1-3 (data_020de350 times)
extern signed char data_020de350;

// the board's level data records (main/data/LevelData.hpp's Sugoroku*Data)
struct DqvSugorokuChanceRecord {                // SugorokuChanceData (SugorokuPanelData's records start the same)
    int message_;                               // 0x00 (the square's message; + 1 the next)
    int unk_04;                                 // 0x04
    char unk_08;                                // 0x08
    signed char boards_[2];                     // 0x09 (a bit for each board, 1-14, the square appears on)
};

struct DqvSugorokuChangeRecord {                // SugorokuChangeData
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04 (a message)
    int unk_08;                                 // 0x08 (a message)
};

struct DqvSugorokuSpecialRecord {               // SugorokuSpecialData: messages
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04 (record 1: even roll)
    int unk_08;                                 // 0x08 (record 1: odd roll)
    int unk_0c;                                 // 0x0C
    int unk_10;                                 // 0x10
    int unk_14;                                 // 0x14
    int unk_18;                                 // 0x18
    int unk_1c;                                 // 0x1C
};

struct DqvSugorokuSquareRecord {                // SugorokuData: a square's entry in its group
    unsigned short goldLo_;                     // 0x00 (a gold prize: from)
    unsigned short goldHi_;                     // 0x02 (to)
    unsigned short unk_04;                      // 0x04 (a prize's riseup type; 0 ends the prizes)
    unsigned short weight_;                     // 0x06 (a prize's weight)
    unsigned char last_;                        // 0x08 (1: the group's last entry)
    unsigned char unk_09;                       // 0x09
    unsigned char unk_0a;                       // 0x0A (a prize kind's weight, by 8)
    unsigned char group0_;                      // 0x0B (monster groups by battle kind; 0 ends them)
    unsigned char group1_;                      // 0x0C
    unsigned char group2_;                      // 0x0D
    unsigned char group3_;                      // 0x0E
};

// data_020de3bc's points_: the board commands reach it by its own address
// (dsd's data_020de3be), not through data_020de3bc
extern unsigned short data_020de3be;

// a prize being given on the board (the panel commands)
struct DqvSugorokuPrize {
    int riseup_;                                // 0x00 (TownRiseupManager's, while it shows)
    int value_;                                 // 0x04 (the gold, or the item's riseup type; -1 none)
    int room_;                                  // 0x08 (how much more gold fitted)
    int message_;                               // 0x0C
    int message2_;                              // 0x10 (0 none)
};

// SugorokuStageData: a square of a board map
struct DqvSugorokuStageRecord {
    unsigned short mapNo_;                      // 0x00  the board's map
    unsigned short uid_;                        // 0x02  the map object it stands on
    unsigned short panel_;                      // 0x04  its panel + 1
    unsigned short next_[3];                    // 0x06  the squares ahead (0: the next one; 999 the board's loop)
    unsigned short back_;                       // 0x0C  the square behind
    unsigned short exitMap_;                    // 0x0E
    unsigned short exitSquare_;                 // 0x10
    unsigned short kind_;                       // 0x12
    unsigned short first_;                      // 0x14  the board's first record (the ids are counted from it)
};

// SugorokuDropData: where a board's way off drops the player in town
struct DqvSugorokuDropRecord {
    int x_;                                     // 0x00
    int y_;                                     // 0x04
    int z_;                                     // 0x08
    unsigned short mapNo_;                      // 0x0C  the town's map
    unsigned short square_;                     // 0x0E  the square to start from
};

// FurnitureData's record as the board's treasure squares read it
struct DqvFurnitureRecord {
    unsigned char unk_00[6];                    // 0x00
    unsigned short item_;                       // 0x06 (an item's riseup type, 0 none)
    unsigned short gold_;                       // 0x08 (gold, 0 none)
    unsigned char unk_0a[4];                    // 0x0A
    unsigned short flag_;                       // 0x0E (the flag kept once taken)
};

