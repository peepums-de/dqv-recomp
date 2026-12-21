#pragma once
#include "globaldefs.h"

// DQV: not in DQIV (not named yet; its singleton is ov001 0x021296D0, the object at
// 0x02152790). On map type 0x5D it shows each town's specialty (data_020f2490) as a
// rising icon cell over its map object; up to 32 marks.
struct DqvTownUnk021296d0 {
    struct Mark {
        int handle_;                            // 0x00  TownRiseupManager's slot
        int uid_;                               // 0x04  the map object (0: free)
    };

    Mark mark_[32];                             // 0x00

    DqvTownUnk021296d0();
    ~DqvTownUnk021296d0();
    static DqvTownUnk021296d0* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void draw();
    int getMarkIndex(int uid);          // the mark on uid (-1: none)
    void showMark(int uid, int icon);   // shows icon over uid
    void hideMark(int uid);         // fades the mark on uid out
};
