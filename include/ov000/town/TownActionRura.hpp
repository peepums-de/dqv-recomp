#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/ActionBase.hpp"

/* vtable 0x02147d08 */
// DQV: no getSingleton (TownPlayerManager keeps the actions)
struct TownActionRura : cmn::ActionBase {
    dss::Fix32Vector3 tempPos_;                 // 0x04
    dss::Fix32Vector3 startPos_;                // 0x10
    int counter_;                               // 0x1C  DQV: frames since the take-off
    int sparkle_;                               // 0x20  DQV: sparkles behind (when texture VRAM is free)

    virtual int setup();
    virtual void execute();
    virtual int update();
    int startCheck();
};
