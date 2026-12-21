#pragma once
#include "globaldefs.h"
#include "main/part/DqvPartManager.hpp"

// DQV: the town's encounter trigger (main 0x020373F0-0x02037464, vtable 0x0209702C);
// ov001's part 1 (DqvTownPart02130704) holds one
struct TownEncountStep : DqvTrigger {
    virtual int check();                        // a battle is due: the player stops
    virtual int isEnd();
    virtual void start();                       // the battle starts
};
