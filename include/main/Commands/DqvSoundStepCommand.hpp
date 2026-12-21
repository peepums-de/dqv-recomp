#pragma once
#include "globaldefs.h"
#include "main/part/DqvPartManager.hpp"

// DQV: a trigger that steps data_020c3d30 while it is on (main 0x0208AC50-0x0208AC78,
// vtable 0x0209C7B0); ov001's part 1 (DqvTownPart02130704) holds one
struct DqvSoundStepCommand : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};
