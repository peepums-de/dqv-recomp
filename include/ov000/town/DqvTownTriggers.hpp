#pragma once
#include "globaldefs.h"
#include "main/part/DqvPartManager.hpp"
#include "main/dss/DssUtils.hpp"

// DQV: the town's triggers (TownSystem's trigger list, part 1; placeholders after
// their check's address).

// waking up in the church after a church save was loaded (data_020d4678.unk_54):
// the music if the leader is down, then after 30 frames the priest's or the
// sister's greeting (dq5ds_church_message.dat records 0x2A and 0x2B)
struct DqvTownTrigger02129c08 : DqvTrigger {
    int count_;                                 // 0x04

    DqvTownTrigger02129c08();
    ~DqvTownTrigger02129c08();
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// The town's triggers in ov001 0x0212FDAC-0x02130698 (DqvTownTriggers1.cpp), the
// world map's in ov005's DqvFieldTriggers1.cpp. DQV's .data has their vtables
// in the reverse of this order (no `#pragma ipa file`):

// the shop list after the town map
struct DqvTownTrigger0213060c : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// A: talk
struct DqvTownTrigger021305d4 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// A: search
struct DqvTownTrigger021304f0 : DqvTrigger {
    int found_;                                 // 0x04
    int script_;                                // 0x08
    int link_;                                  // 0x0C

    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the leader's status messages
struct DqvTownTrigger021303c4 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// B: the menu (data_020ef2f0.unk_18 4)
struct DqvTownTrigger02130378 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// g_cmnPartyInfo's request 7 (search from the menu)
struct DqvTownTrigger02130210 : DqvTrigger {
    int found_;                                 // 0x04  a map object in front
    int script_;                                // 0x08  the player manager found a script
    int link_;                                  // 0x0C  a link: its message only

    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// at first: 15 frames
struct DqvTownTrigger021301f0 : DqvTrigger {
    int active_;                                // 0x04
    int count_;                                 // 0x08

    DqvTownTrigger021301f0();
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// a part change (data_0209d6cc partChangeFlag_)
struct DqvTownTrigger021300e4 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// g_cmnPartyInfo's request 6
struct DqvTownTrigger021300b4 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// Y: the town map, then (Y again) the shop list
struct DqvTownTrigger0212ffe0 : DqvTrigger {
    int closing_;                               // 0x04
    int count_;                                 // 0x08

    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// characters set up event-locked (TownSystem's event count)
struct DqvTownTrigger0212ffc0 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// a map change started (TownPlayerManager mapLinkStarted_)
struct DqvTownTrigger0212ff94 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// a field menu request (data_020ef2f0.unk_18): the shop menu's screens
struct DqvTownTrigger0212fdcc : DqvTrigger {
    int partOn_;                                // 0x04  1: part 0xB runs meanwhile
    int opened_;                                // 0x08  0: still waiting (part 5 stops)
    int count_;                                 // 0x0C

    DqvTownTrigger0212fdcc();
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// The two triggers of DqvTownPart0212d8bc.cpp (part 3, the screen effects),
// declared in the reverse of their vtables' order:

// a screen effect running (ScreenEffectManager active_): stopped when it ends
struct DqvTownTrigger0212d880 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the characters' animations stop while the scene is not drawn, or while the
// rename circle (DqvTownUnk02128074) runs
struct DqvTownTrigger0212d84c : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// DqvTownTrigger0212c004.cpp's trigger, and the one at the end of action 19's rails
// file (0x0212AF30-0x0212BFE0, not decompiled yet; its vtable comes first in .data):

// after a wipe-out (BattleResult playerDemolitionMessage_ not 2): the party revived
// and sorted in the church (the hero first, then the others, the wagon's last), the
// priest's or the sister's words after 30 frames, the vehicles put back
struct DqvTownTrigger0212c004 : DqvTrigger {
    int count_;                                 // 0x04

    DqvTownTrigger0212c004();
    ~DqvTownTrigger0212c004();
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the menu closed by a request (data_020ef2f0.unk_18 4)
struct DqvTownTrigger0212bfa0 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// g_cmnPartyInfo's request 0x13 (DqvTownTrigger021286b0.cpp): the player to the
// map's origin with the camera turned and drawn farther (s_clipFar), until a
// button press takes the player back (DqvGameStart's 0xA9) and the default
// distance; start re-enables two parts. The second is in a file not decompiled
// yet (ov001 0x02129270, vtable 0x02150618).
struct DqvTownTrigger021286b0 : DqvTrigger {
    static short s_cameraAngle[3];              // the camera's angle (DQV defines these
    static const dss::Fix32 s_clipFar;          // after the functions)
    static const dss::Fix32 s_clipDefault;      // FLDObject's 60

    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the hero revived after a wipe-out where the map's carriage record allows it
// (DqvTownTrigger02129270.cpp)
struct DqvTownTrigger02129270 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// The eight triggers of DqvTownPart02130704.cpp (part 1, the trigger list). That file
// has `#pragma ipa file`: the size sort puts the vtables in .data as ea0, d24, f78, e14,
// e70, e4c, e88, d78, then the part's, from this declaration order:

// the player's actions: a menu action (g_cmnPartyInfo unk_a0), the booby traps (map
// type 0x33), the sliding blocks (map 0x16C), then the actions and the map links
struct DqvTownTrigger02130ea0 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// data_020ef2f0's check (as the world map's DqvFieldTrigger0212adbc)
struct DqvTownTrigger02130f78 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// X: the menu
struct DqvTownTrigger02130d24 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// a message asked (TownWindowSystem town_message_); when it closes after a fade
// request (data_020d46f8[0]) the screen fades back in and the town's music plays
struct DqvTownTrigger02130d78 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the shop menu asked (data_020d9af0 state_ 7) until it closes (8)
struct DqvTownTrigger02130e14 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// DqvTownUnk0214baa8's first check (TownFallAction's landing)
struct DqvTownTrigger02130e70 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the player locked
struct DqvTownTrigger02130e4c : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// DqvTownUnk0214baa8's second check (TownFallAction's counter)
struct DqvTownTrigger02130e88 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};
