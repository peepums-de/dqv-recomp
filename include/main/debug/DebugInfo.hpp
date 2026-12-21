#pragma once
#include <globaldefs.h>
#include "main/debug/DebugDisplay.hpp"
#include "main/status/GameFlag.hpp"

// Debug info page: position, flags, message IDs, world/play time, heap and dss array warnings.
// DQV's layout (0x590 bytes): no walk counter switch, a log of 24 lines, a museum page and
// the companion counts
struct DebugInfo : DebugDisplay {
    // vtable                                   // 0x000
    int showPosition_;                          // 0x004
    int showWorldTime_;                         // 0x008
    int showPlayTime_;                          // 0x00C
    int showMessageID_;                         // 0x010
    int showFlag_;                              // 0x014
    int showHeap_;                              // 0x018
    int showArrayWarning_;                      // 0x01C
    int showLog_;                               // 0x020  DQV
    int unk_24;                                 // 0x024  DQV (1 at start)
    int showMuseum_;                            // 0x028  DQV
    int showFriends_;                           // 0x02C  DQV
    int areaFlagIndex_;                         // 0x030  first flag shown
    int globalFlagIndex_;                       // 0x034
    int localFlagIndex_;                        // 0x038
    status::GameFlag areaFlag_;                 // 0x03C  previous flags (changed ones blink)
    status::GameFlag localFlag_;                // 0x0BC
    status::GameFlag globalFlag_;               // 0x13C
    short lastDir_;                             // 0x1BC
    int lastX_;                                 // 0x1C0
    int lastY_;                                 // 0x1C4
    int lastZ_;                                 // 0x1C8
    char dirText_[0x20];                        // 0x1CC
    char xText_[0x20];                          // 0x1EC
    char yText_[0x20];                          // 0x20C
    char zText_[0x20];                          // 0x22C
    int messageID_[16];                         // 0x24C
    int logCount_;                              // 0x28C  DQV: lines written (the newest is logCount_ - 1, mod 24)
    char log_[24][0x20];                        // 0x290  DQV

    DebugInfo();                                // DQV: not inline
    virtual void initialize();
    virtual void draw();
    void drawArrayWarnings(int x, int y);        // dss array warnings
    void drawPosition(int x, int y);        // party position and direction, map, exit and walk counter
    void clearMessageIDs();                    // clear the message IDs
    void addMessageID(int messageID);       // add a message ID
    void drawMessageIDs(int x, int y);        // message IDs
    void drawMessageIDs2(int x, int y);       // DQV: the first 6 (the battle page uses it)
    void drawFlags(int x, int y);        // game flags
    void drawFlagTable(int x, int y, char name, status::GameFlag* flag, int index, int lines, status::GameFlag* prev);
    void drawWorldTime(int x, int y);        // world time
    void drawPlayTime(int x, int y);        // play time (DQV: and the frame count)
    void drawMuseum(int x, int y);          // DQV
    void drawHeap(int x, int y);        // heap and VRAM
    void drawFriends(int x, int y);         // DQV: the companion counts
    void setShowArrayWarning(int show);            // show the array warnings
    void clearLog();                        // DQV
    void drawLog(int x, int y);             // DQV: the last 16 lines
};

extern DebugInfo g_DebugInfo;
