#pragma once
#include "nitro/pm.h"   // PM_GoSleepMode, PM_SetLCDPower

// sleep callback of the PM library
struct UnkPmSleepCallback {
    void (*func_)(void* arg);                   // 0x00
    void* arg_;                                 // 0x04
    UnkPmSleepCallback* next_;                  // 0x08
};

// PM functions (NitroSDK names; DQIV called them by address)
extern "C" {
    int PM_GetLCDPower(void);                    // LCD power state
    u32 func_0207c0d8(void);                     // DQV: the LCD power state (1: on)
    void PM_AppendPreSleepCallback(UnkPmSleepCallback* info);   // add a pre-sleep callback
    void PM_AppendPostSleepCallback(UnkPmSleepCallback* info);   // add a post-sleep callback
}
