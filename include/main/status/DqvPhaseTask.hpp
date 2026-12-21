#pragma once
#include <globaldefs.h>
#include "main/debug/DqvDrawStats.hpp"

// DQV's small task base (run() at 0x02038248 calls onUpdate while the phase is 2);
// DqvPlayerSweep and two other debug tasks, run by updateDebugDisplay
struct DqvPhaseTask {
    virtual void run();
    virtual void start() = 0;  // (every DqvPhaseTask is a subclass's: DQV's -dead link drops this vtable)
    virtual void onUnk08();
    virtual void onUpdate() = 0;
    virtual void onUnk10();

    int nextPhase_;                             // 0x04
    int phase_;                                 // 0x08
    int phaseCount_;                            // 0x0C

    void setPhase(int phase)
    {
        nextPhase_ = phase;
        phase_ = 0;
    }
};

// DQV: moves the player over a grid of spots (src/main/status/DqvPlayerSweep.cpp)
struct DqvPlayerSweep : DqvPhaseTask {
    int active_;                                // 0x10
    int wait_;                                  // 0x14
    int spot_;                                  // 0x18

    DqvPlayerSweep();
    virtual void start();
    virtual void onUpdate();
};
extern DqvPlayerSweep data_020f3520;

// DQV: visits every floor of the floor list at each time of day and keeps
// the draw times and free memory of each (src/main/status/DqvFloorTour.cpp;
// a debug aid). The times are bits 0-5 of timeMask_ (6: the first four,
// 7: all), the two kinds bits 6-7 of kindMask_
struct DqvFloorTour : DqvPhaseTask {
    int wait_;                                  // 0x10  frames a floor is measured (0x40)
    int first_;                                 // 0x14  the first floor (1)
    int last_;                                  // 0x18  the last floor
    int unk_1c;                                 // 0x1C
    int time_;                                  // 0x20  which times of day (getTimeBit)
    int kind_;                                  // 0x24  which kinds (getKindBit)
    int sweep_;                                 // 0x28  1: DqvPlayerSweep on each floor
    int timeMask_;                              // 0x2C
    int kindMask_;                              // 0x30
    int floor_;                                 // 0x34  the floor list's record
    int hour_;                                  // 0x38  the time of day (0-5)
    int kindNo_;                                // 0x3C  the kind (0-1)
    DqvDrawStats stats_;                        // 0x40

    DqvFloorTour();
    virtual void start();
    virtual void onUnk08();                     // the end: the records are printed
    virtual void onUpdate();
    virtual void onUnk10();                     // "FINISH"
    void visit();                               // into the floor's town
    void next();                                // the next kind, time of day and floor
    void find();                                // from the floor on, the next one to visit
    int isVisitable();
    int getTimeBit(int time);
    int getKindBit(int kind);
    int isSkipped(int mapNo);                   // floors the tour leaves out
};
extern DqvFloorTour data_020d8800;

// DQV: warps to every town map in turn, mapNo_ + 1 from first_ to last_,
// one every wait_ frames (src/main/status/DqvMapSweep.cpp; a debug aid)
struct DqvMapSweep : DqvPhaseTask {
    int wait_;                                  // 0x10  frames a map is shown (60)
    int first_;                                 // 0x14
    int last_;                                  // 0x18
    int end_;                                   // 0x1C  the same as last_
    int mapNo_;                                 // 0x20  the map's number - 1

    DqvMapSweep();
    virtual void start();
    virtual void onUpdate();
    void next();
    void warp();
};
typedef DqvMapSweep DqvTask020dc058;            // the name it had before
extern DqvMapSweep data_020dc058;
