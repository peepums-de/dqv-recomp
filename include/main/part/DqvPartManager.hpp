#pragma once
#include "globaldefs.h"

struct DemoPart;

// DQV: an event a scene checks for each frame (main: the base's constructor
// 0x0205537C, destructor 0x0205538C, vtable 0x0209A540). Names are this project's.
struct DqvTrigger {
    virtual int check() = 0;                    // 0x00  1: it happens (start follows)
    virtual int isEnd() = 0;                    // 0x04
    virtual void start() = 0;                   // 0x08

    DqvTrigger();
    ~DqvTrigger();
};

// DQV: 64 triggers; execute waits for the running one's isEnd, then starts the
// first whose check is true (main 0x020552C8-0x0205537C, ARM)
struct DqvTriggerList {
    DqvTrigger* trigger_[64];                   // 0x000
    int current_;                               // 0x100

    DqvTriggerList();                           // 0x020552C8
    ~DqvTriggerList();                          // 0x020552E4
    void clear();                               // 0x020552E8
    void set(DqvTrigger* trigger, int index);   // 0x02055304
    void execute();                             // 0x0205530C
};

// DQV: runs a scene's parts (main 0x02055390-0x020555b0, ARM; the world map's
// FieldSystem registers its ten). 64 slots in execute order and 64 in draw
// order; the timings of the last frame are kept per slot. Not in DQIV: the
// method names are this project's (from what they do), the class is a placeholder.
struct DqvPartManager {
    DemoPart* execPart_[64];                    // 0x000
    DemoPart* drawPart_[64];                    // 0x100
    int flag_[64];                              // 0x200  1: run only while enabled
    int execEnable_[64];                        // 0x300
    int drawEnable_[64];                        // 0x400
    short execTick_[64];                        // 0x500
    short drawTick_[64];                        // 0x580

    DqvPartManager();                           // 0x02055390
    ~DqvPartManager();                          // 0x02055394
    static DqvPartManager* getSingleton();      // 0x02055398
    void setPart(DemoPart* part, int execIndex, int drawIndex, int flag);   // 0x020553EC
    void setExecEnable(int execIndex, int flag);    // 0x02055408
    void setDrawEnable(int drawIndex, int flag);    // 0x02055414
    void clear();                               // 0x02055420
    void initialize();                          // 0x02055468: every part's initialize
    void terminate();                           // 0x0205549C: every part's terminate, last first
    void execute();                             // 0x020554CC
    void draw();                                // 0x0205553C
};
