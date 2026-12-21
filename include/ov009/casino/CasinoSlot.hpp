#pragma once
#include <globaldefs.h>
#include "ov009/casino/CasinoMiniGameBase.hpp"

// DQV: five reels and nine lines; the stage objects are CasinoStage's
struct CasinoSlot : CasinoMiniGameBase {
    int m_slot_type;                            // 0x08 (DS-only)
    int unk_0c;                                 // 0x0C
    int unk_10;                                 // 0x10
    int m_bingo_level;                          // 0x14  DQV: 1 a line of 100 coins or more, 2 of 10000 (the fanfare)
    int m_reel_id[5];                           // 0x18  DQV: the stage objects of the reels
    int m_bingo_line[9];                        // 0x2C
    int m_bingo_counter[9];                     // 0x50

    static char* stageSlot;                     // DQV: the 1-coin slots' stage
    static char* stageSlot10;                   // DQV: the 10-coin slots'
    static char* stageSlot100;                  // DQV: the 100-coin slot's

    CasinoSlot();
    ~CasinoSlot() {}
    static CasinoSlot* getSingleton();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
    void setSlotType(int type);
    void rotReel(int reel, unsigned short position);
    virtual char* getStageName();
    char* getSlotStageName(int minigame);   // DQV: the stage of this slot game (ov012 0x0212AB68)
    void setLineLampOn(int line);               // DQV (the name is ours): a won line's lamps, blinking
    void setLineLampOff(int line);              // DQV (the name is ours)
    void setReelDraw(int type, int draw);       // DQV (the name is ours): the five reels of a reel set
    void hideReels();                           // DQV (the name is ours)
    void setLineLamp(int line, bool flag);
    void setLineBingo(int line);
    int setBingoAnim(int image, int count);     // DQV: a line of count + 1 images; the row's animation
    void setBingoLevel(int level);              // DQV: raises m_bingo_level
    void unkfunc_dqv_0212ad78();                // DQV: the lamps of a 10000-coin line
    void stopEventAnim();
    void unkfunc_dqv_0212ac60();                // DQV: after a pull's result (the slot menu)
};
