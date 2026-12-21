#pragma once
#include "globaldefs.h"
// Dragon Quest V: the slime race (overlay 3, DQV's own). Main's race part
// starts it with a heap and the race's parameters, steps it every frame and
// reads the result back at the end.

// the race's parameters (main's race part fills them; read back at the end)
struct SlimeRaceParam {
    int unk_00[13];                             // 0x00
};

// the race's task: its step and what the last update returned
struct SlimeRaceTask {
    int step;                                   // 0x00 (0 not set up yet)
    int result;                                 // 0x04 (1 once the race is over)
};

struct SlimeRaceWork {
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04
    SlimeRaceParam param;                       // 0x08
    int unk_3c[10];                             // 0x3C
};

// the race's heap (SlimeRace.cpp)
extern void* data_ov003_02131ab4;               // its memory
extern unsigned int data_ov003_02131a9c;        // its size

// SlimeRace.cpp
void** slimeRaceHeap();           // the race's heap (made on first use)
void slimeRaceSetWork(SlimeRaceWork* work);
int slimeRaceTaskUpdate(SlimeRaceTask* task);    // one frame: 1 once over
void slimeRaceFreeAllTextures();
void slimeRaceFreeVramCache();
void slimeRaceEndObjects();            // ends the race's two field objects
int slimeRaceGetState();
void slimeRaceSetState(int state);
void* slimeRaceGetOdds();
void* slimeRaceGetBets();
