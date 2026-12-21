#pragma once
#include "globaldefs.h"
#include "main/global/DemoPart.hpp"
#include "ov001/window/FieldImageMap.hpp"
#include "main/part/DqvPartManager.hpp"
#include "ov005/fld/DqvFieldEffect.hpp"
#include "main/dss/Camera.hpp"

// Dragon Quest V (ov005): the world map's ten parts, FieldSystem's members from
// +0x620, run by DqvPartManager (FieldSystem::initialize registers them). Not in
// DQIV (its FieldSystem called the managers itself); the names are placeholders
// after each constructor's address.

// +0x620, part 1 (0x021347E4)
// The world map's triggers (part 1's list; placeholders after their check's
// address). The declaration order gives DQV's vtable order in each file.

// the leader's status messages (0x2B, 0x2C, 0x2F); never starts
// a field menu request (data_020ef2f0.unk_18 4)
struct DqvFieldTrigger02128330 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// a screen effect running (stopped when it ends)
struct DqvFieldTrigger02128974 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

struct DqvFieldTrigger0212a894 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the field menu's request (data_020ef2f0.unk_18): 2 and 13 lock the player first
struct DqvFieldTrigger0212a654 : DqvTrigger {
    int count_;                                 // 0x04

    DqvFieldTrigger0212a654();
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// A
struct DqvFieldTrigger0212a73c : DqvTrigger {
    int found_;                                 // 0x04  1: the player manager found something

    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// g_cmnPartyInfo's unk_a0 7
struct DqvFieldTrigger0212a7b8 : DqvTrigger {
    int found_;                                 // 0x04

    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// Y: the large map (field type 0)
struct DqvFieldTrigger0212aa58 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the player moves (g_cmnPartyInfo's unk_a0 set: the player manager takes it)
struct DqvFieldTrigger0212ae3c : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// part 9's
struct DqvFieldTrigger0212accc : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// data_020d9af0 asked
struct DqvFieldTrigger0212acec : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the menu button: the field menu
struct DqvFieldTrigger0212ad24 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// an encounter due
struct DqvFieldTrigger02134ba8 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// FieldWindowSystem's message
struct DqvFieldTrigger0212ad78 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// data_020ef2f0's
struct DqvFieldTrigger0212adbc : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// the global's part change
struct DqvFieldTrigger0212add8 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// B: the menu (MenuControl::menu_ 4)
struct DqvFieldTrigger0212adf0 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

// 0x021292F0's
struct DqvFieldTrigger021292f0 : DqvTrigger {
    virtual int check();
    virtual int isEnd();
    virtual void start();
};

struct DqvFieldPart021347e4 : DemoPart {
    DqvTriggerList list_;                       // 0x004
    DqvFieldTrigger02128974 screenEffect_;      // 0x108
    DqvFieldTrigger0212ad78 message_;           // 0x10C
    DqvFieldTrigger02134ba8 encount_;           // 0x110
    DqvFieldTrigger0212add8 partChange_;        // 0x114
    DqvFieldTrigger0212ad24 buttonX_;           // 0x118
    DqvFieldTrigger0212adf0 buttonB_;           // 0x11C
    DqvFieldTrigger0212acec screenChange_;      // 0x120
    DqvFieldTrigger0212accc part9_;             // 0x124
    DqvFieldTrigger0212ae3c move_;              // 0x128
    DqvFieldTrigger0212adbc unk_12c;            // 0x12C
    DqvFieldTrigger0212a7b8 unk_130;            // 0x130
    DqvFieldTrigger0212a73c buttonA_;           // 0x138
    DqvFieldTrigger0212a894 status_;            // 0x140
    DqvFieldTrigger0212aa58 buttonY_;           // 0x144
    DqvFieldTrigger0212a654 menuRequest_;       // 0x148
    DqvFieldTrigger021292f0 unk_150;            // 0x150
    DqvFieldTrigger02128330 menuRequest4_;      // 0x154
    DqvFieldTrigger0212add8 partChange2_;       // 0x158

    DqvFieldPart021347e4();
    ~DqvFieldPart021347e4();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x77C, part 8: the encounters (0x02134548)
struct DqvFieldPart02134548 : DemoPart {
    DqvFieldPart02134548();
    ~DqvFieldPart02134548();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x78C, part 6 (0x0212AC50)
struct DqvFieldPart0212ac50 : DemoPart {
    DqvFieldPart0212ac50();
    ~DqvFieldPart0212ac50();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x788, part 4 (0x0212AB30)
struct DqvFieldPart0212ab30 : DemoPart {
    DqvFieldPart0212ab30();
    ~DqvFieldPart0212ab30();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x784, part 5: window::g_MenuControl (0x0212AB6C)
struct DqvFieldPart0212ab6c : DemoPart {
    DqvFieldPart0212ab6c();
    ~DqvFieldPart0212ab6c();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x780, part 3: window::g_MessageControl (0x0212ABA8)
struct DqvFieldPart0212aba8 : DemoPart {
    DqvFieldPart0212aba8();
    ~DqvFieldPart0212aba8();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x790, part 7: the player manager (0x0212ABE4)
struct DqvFieldPart0212abe4 : DemoPart {
    DqvFieldPart0212abe4();
    ~DqvFieldPart0212abe4();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x794, part 9 (0x021346FC)
struct DqvFieldPart021346fc : DemoPart {
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08

    DqvFieldPart021346fc();
    ~DqvFieldPart021346fc();
    int isLocked();                                // 1 while unk_04 > 0
    void setLock(int flag);        // 1: unk_04 + 1, else - 1
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x7A0, part 10: the upper screen's maps (0x0212A9C0)
struct DqvFieldPart0212a9c0 : DemoPart {
    FieldImageMap imageMap_;                    // 0x04

    DqvFieldPart0212a9c0();
    ~DqvFieldPart0212a9c0();
    void open();
    void close();
    int isOpen();
    int isClose();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0xBA4, part 2: the screen effects (0x021289B0)
struct DqvFieldPart021289b0 : DemoPart {
    DqvFieldPart021289b0();
    ~DqvFieldPart021289b0();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// Two singletons FieldSystem calls in each of its phases (0x02134DA0, 0x02135124)
// the world map's effects: up to 16 CommonEffectScreens at a time (0x02134D6C-0x02135080)
struct DqvFieldUnk02134da0 {
    DqvFieldEffectPool pool_;                   // 0x0000
    cmn::CommonEffectResource resource_;        // 0x0E44
    DqvFieldEffect* effect_[16];                // 0x16B4

    static int s_count;                         // the effects running

    DqvFieldUnk02134da0();
    ~DqvFieldUnk02134da0();
    static DqvFieldUnk02134da0* getSingleton();
    void initialize();                // FieldSystem::initialize
    void terminate();                // FieldSystem::terminate
    int startEffect(int id, dss::Fix32Vector3 pos);   // start effect id at pos: its index
    void stopEffect(int index);       // stop and let go
    void draw();                // FieldSystem::draw
    void execute();                // FieldSystem::execute
};

// the world map's 3D camera (0x02135114-0x021352A4): it looks at the player's
// map position scaled down by 32 (x, 0, y), from 39.55 away
struct DqvFieldUnk02135124 {
    dss::DualCamera camera_;                    // 0x000
    int unk_10c[4];                             // 0x10C

    static const float s_distanceF;             // 39.55

    DqvFieldUnk02135124();
    ~DqvFieldUnk02135124();
    static DqvFieldUnk02135124* getSingleton();
    void initialize();                // FieldSystem::initialize
    void terminate();                // FieldSystem::terminate
    void execute();                // FieldSystem::execute
    void draw();                // FieldSystem::draw
};
