#pragma once
#include "main/sound/SoundManager.hpp"
#include "globaldefs.h"
#include "main/global/StageLink.hpp"
#include "main/global/DemoPart.hpp"
#include "main/dss/Render.hpp"
#include "main/status/ExcelParam.hpp"
#include "main/cmn/NonBattleActionManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"

struct TownSystem;
struct TownStageManager;
struct TownFurnitureManager;
struct TownPlayerManager;
namespace encount { struct Encount; }

// DQV: the town's parts, TownSystem's members, run by DqvPartManager
// (TownSystem::initialize registers them; like the world map's FieldSystem,
// ov005/fld/FieldParts.hpp). Their code is in ov001 before TownSystem's and
// not decompiled yet; the names are placeholders after each constructor's
// address, except the render part (TownSystem.cpp) and the event count.

// TownSystem's +0x008: the town's Render (DQIV: TownSystem::render_). Render
// is built first, the vtable comes first in the object.
struct DqvTownRenderPart : Render, DemoPart {
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// DqvTownParts.cpp emits its vtables in the reverse of this order

struct DqvTownPart02131394 : DemoPart {
    DqvTownPart02131394();
    ~DqvTownPart02131394();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart02131344 : DemoPart {
    DqvTownPart02131344();
    ~DqvTownPart02131344();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart021312d8 : DemoPart {
    DqvTownPart021312d8();
    ~DqvTownPart021312d8();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// +0x804: its count > 0 while characters are set up event-locked
struct TownEventCount : DemoPart {
    int unk04_;                                 // 0x04
    int count_;                                 // 0x08
    int unk0c_;                                 // 0x0C
    int unk10_;                                 // 0x10

    TownEventCount();
    ~TownEventCount();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
    bool isActive();                            // count_ > 0
    void unkfunc_dqv_021312b4(int flag);        // 1 counts up, else down
};

struct DqvTownPart0213116c : DemoPart {
    DqvTownPart0213116c();
    ~DqvTownPart0213116c();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart021310f4 : DemoPart {
    DqvTownPart021310f4();
    ~DqvTownPart021310f4();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart021310b8 : DemoPart {
    DqvTownPart021310b8();
    ~DqvTownPart021310b8();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart0213107c : DemoPart {
    DqvTownPart0213107c();
    ~DqvTownPart0213107c();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart02131040 : DemoPart {
    DqvTownPart02131040();
    ~DqvTownPart02131040();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart02130ff0 : DemoPart {
    DqvTownPart02130ff0();
    ~DqvTownPart02130ff0();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart02130f94 : DemoPart {
    int unk_04;                                 // 0x04
    DqvTownPart02130f94();
    ~DqvTownPart02130f94();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart0213140c : DemoPart {
    DqvTownPart0213140c();
    ~DqvTownPart0213140c();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart02130698 : DemoPart {
    DqvTownPart02130698();
    ~DqvTownPart02130698();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart0212f530 : DemoPart {
    DqvTownPart0212f530();
    ~DqvTownPart0212f530();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart0212e640 : DemoPart {
    DqvTownPart0212e640();
    ~DqvTownPart0212e640();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart02129df8 : DemoPart {
    DqvTownPart02129df8();
    ~DqvTownPart02129df8();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart02129554 : DemoPart {
    DqvTownPart02129554();
    ~DqvTownPart02129554();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

struct DqvTownPart0212d8bc : DemoPart {
    DqvTownPart0212d8bc();
    ~DqvTownPart0212d8bc();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// (DqvTownUnk0216bbfc, the town command object at ov001 0x0216BBFC: TownScriptCommand.hpp)

// part 1's members are the town's triggers; declared here, after the other parts,
// so that the files that emit both keep their vtables' order
#include "ov000/town/DqvTownTriggers.hpp"
#include "main/Commands/DqvSoundStepCommand.hpp"
#include "main/encount/TownEncountStep.hpp"

// DQV: part 1, the town's trigger list (ov001 0x02130704-0x02130F94): 29 triggers
// by priority (the part change first, the screen effect 1, ...)
struct DqvTownPart02130704 : DemoPart {
    DqvTriggerList list_;                       // 0x004
    DqvTownTrigger0212d880 screenEffect_;       // 0x108
    DqvTownTrigger02130d78 message_;            // 0x10C
    DqvTownTrigger02130d24 buttonX_;            // 0x110
    DqvTownTrigger0212ffe0 buttonY_;            // 0x114
    DqvTownTrigger0213060c shopList_;           // 0x120
    DqvTownTrigger02130e14 shopMenu_;           // 0x124
    DqvTownTrigger02130e70 fall_;               // 0x128
    DqvTownTrigger02130ea0 action_;             // 0x12C
    DqvTownTrigger02130f78 unk_130;             // 0x130
    TownEncountStep encount_;                   // 0x134
    DqvTownTrigger021305d4 talk_;               // 0x138
    DqvTownTrigger021304f0 search_;             // 0x13C
    DqvTownTrigger021300e4 partChange_;         // 0x14C
    DqvTownTrigger021301f0 start_;              // 0x150  active_ cleared by TownEventCount::initialize (action 19 on)
    DqvTownTrigger021300b4 request6_;           // 0x15C
    DqvTownTrigger02130210 request7_;           // 0x160
    DqvTownTrigger0212ffc0 eventLock_;          // 0x170
    DqvTownTrigger02130378 buttonB_;            // 0x174
    DqvTownTrigger021303c4 status_;             // 0x178
    DqvTownTrigger0212ff94 mapLink_;            // 0x17C
    DqvTownTrigger0212fdcc fieldMenu_;          // 0x180
    DqvTownTrigger0212d84c charaAnim_;          // 0x190
    DqvTownTrigger02130e88 fall2_;              // 0x194
    DqvTownTrigger0212bfa0 menuClose_;          // 0x198
    DqvTownTrigger0212c004 wipeOut_;            // 0x19C
    DqvTownTrigger02129c08 churchLoad_;         // 0x1A4
    DqvTownTrigger021286b0 unk_1ac;             // 0x1AC
    DqvTownTrigger02129270 unk_1b0;             // 0x1B0
    DqvTownTrigger02130e4c lock_;               // 0x1B4
    DqvSoundStepCommand soundStep_;             // 0x1B8

    DqvTownPart02130704();
    ~DqvTownPart02130704();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};

// DQV: 0x830 long, its singleton at ov001 0x02153398 (DQIV's members are
// gone: the parts do the work)
struct TownSystem {
    int unk_000;                                // 0x000
    int unk_004;                                // 0x004
    DqvTownRenderPart renderPart_;              // 0x008  part 2 (Render at 0x00C)
    DqvTownPart02130704 part1_;                 // 0x614
    DqvTownPart0213107c part6_;                 // 0x7D0
    DqvTownUnk02148e10 windowPart_;             // 0x7D4  part 0x15 (TownWindowSystem.hpp)
    DqvTownPart02130698 part7_;                 // 0x7D8
    DqvTownPart02131040 part5_;                 // 0x7DC
    DqvTownPart021310b8 part4_;                 // 0x7E0
    DqvTownPart02131344 part12_;                // 0x7E4
    DqvTownPart02131394 part17_;                // 0x7E8
    DqvTownPart021312d8 part8_;                 // 0x7EC
    DqvTownPart0212f530 part9_;                 // 0x7F0
    DqvTownPart02130ff0 part10_;                // 0x7F4
    DqvTownPart0213116c part11_;                // 0x7F8
    DqvTownPart021310f4 part14_;                // 0x7FC
    DqvTownPart0213140c part13_;                // 0x800
    TownEventCount eventCount_;                 // 0x804  part 16
    DqvTownPart02130f94 part15_;                // 0x818
    DqvTownPart0212e640 part18_;                // 0x820
    DqvTownPart02129df8 part19_;                // 0x824
    DqvTownPart02129554 part20_;                // 0x828
    DqvTownPart0212d8bc part3_;                 // 0x82C

    TownSystem();
    ~TownSystem();
    static TownSystem* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void draw();
    void unkfunc_dqv_0213cdcc();                // DQV: empty, TownPart::onDebugPart
};

int unkfunc_dqv_ov001_0213cdd0();               // DQV: the town's music (by the time of day)
