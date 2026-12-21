#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "ov000/town/TownDataManager.hpp"
#include "ov000/town/DqvTownUnk0212e7fc.hpp"
#include "ov000/town/TownMapEffect.hpp"

// DQV: not in DQIV (names not known). Three town objects the stage singleton keeps;
// their code is not decompiled yet.

// ov001 0x0214df7c: the lights of map 0xA before flag 0x51. Every other frame the
// last model's palette takes a frame of data/light/light.dat or light2.dat at set
// times of a 0xB3-frame cycle, and character 0x4D fades with it (0x3c long)
struct DqvTownUnk0214df7c {
    int count_;                                 // 0x00  the palettes of this flash
    int frame_;                                 // 0x04  in the cycle
    int step_;                                  // 0x08  the palette shown
    int running_;                               // 0x0C
    fx32 rateStart_;                            // 0x10  character 0x4D's alpha rate
    fx32 rateEnd_;                              // 0x14
    int enable_;                                // 0x18
    DataObject light_;                          // 0x1C  data/light/light.dat
    DataObject light2_;                         // 0x2C  data/light/light2.dat

    DqvTownUnk0214df7c();
    ~DqvTownUnk0214df7c();
    void setup();                // sets it up
    void start(int count);
    void terminate();
    void execute();
    void setEnable(int flag);        // on or off (map object 0x204 with it)
};

// ov001 0x0214da98: a 3x3 sliding block puzzle. Blocks 1-8 are map objects 500 + n
// (collision 510 + n), their places DqvStageFlags 0x02032400/0x02032410 (0: the hole);
// standing on surface type 0x12 pushes the block into the hole (0x1c long)
struct DqvTownUnk0214da98 {
    int frame_;                                 // 0x00  the push's frames (0x5A)
    int state_;                                 // 0x04  0 ready, 1-4 pushing, 5 done
    int moveId_;                                // 0x08  TownFurnitureControlManager's
    int enable_;                                // 0x0C
    int block_;                                 // 0x10  the block pushed
    int dir_;                                   // 0x14  1 -x, 2 +x, 3 -z, 4 +z
    int se_;                                    // 0x18

    DqvTownUnk0214da98();
    ~DqvTownUnk0214da98();
    void reset();                               // the blocks back in order
    void setup();
    void placeBlock(int block, int x, int z);
    void terminate();
    void execute();
    int checkPush();                            // a push starts
    void moveBlock();
    int isActive();
};

// ov001 0x0212d9d8 (two files): the booby traps of BoobyTrapData. A floor polygon
// (FldCollision unk_dqv_15c) drops rocks from map objects; party members they reach
// lose 25 HP, and a wipeout takes half the gold (0x18 long)
struct DqvTownUnk0212d9d8 {
    int counter_;                               // 0x00  frames since it went off
    int flashFrame_;                            // 0x04  the frame the party flashes (0: missed)
    int state_;                                 // 0x08  0 ready, 1 falling, 2 done, 3 wipeout, 4 its message
    int surface_;                               // 0x0C  the polygon it went off on
    int riseupId_;                              // 0x10  the last rock (TownRiseupManager)
    int enable_;                                // 0x14  on map types 0x33 and 0x27

    DqvTownUnk0212d9d8();
    ~DqvTownUnk0212d9d8();
    void terminate();
    int unkfunc_dqv_0212d9ec();                 // sets one off under the player
    void execute();
    int getTrapIndex();                         // the record for the polygon, -1: none
    void setTrap(int index);
    int dropRocks(dss::Fix32Vector3& pos, int dir);  // dir 1: +x, 2: -x; the last rock
    void damageParty();
    bool isPartyDead();
};

// DQV: not named yet (ov001 0x02152B9C, a singleton holding the town's stage parts
// DQIV kept in TownStageManager: townData_ and mapEffect_, plus the darkness mask)
struct DqvTownUnk02152b9c {
    TownDataManager townData_;                  // 0x000
    DqvTownUnk0212e7fc mask_;                   // 0x024
    TownMapEffect mapEffect_;                   // 0x168
    DqvTownUnk0214df7c unk_234;                 // 0x234
    DqvTownUnk0214da98 unk_270;                 // 0x270
    DqvTownUnk0212d9d8 unk_28c;                 // 0x28C

    DqvTownUnk02152b9c();
    ~DqvTownUnk02152b9c();
    static DqvTownUnk02152b9c* getSingleton();                  // 0x0212EFD8
    void initialize();
    void terminate();
    void execute();
    void draw();
    void loadStage();
    void setRGBRate(dss::Fix32Vector3& rgb, int realTime);      // 0x0212F150
    void setLastModelLight(int flag);        // the last model's palette: 0 or 1 (flag)
    void setMaskAroundPlayer();                // the mask with holes around the player
    void setMaskAround(dss::Fix32Vector3* pos);  // the mask, white holes around pos
    void clearMask();                // the mask off
    void setMaskHoleSize(int size);        // the holes' sizes
    void setMaskHoleAlpha(unsigned char alpha);       // the holes' alpha
    void setTextureScaling(fx32 scaleX, fx32 scaleY);
    void getTextureScaling(fx32& scaleX, fx32& scaleY);
    void setEffect(TownMapEffect::EFFECT_TYPE type);
    void unkfunc_dqv_0212f38c();                // map type 0x33 (TownSystem::initialize)

    void setMaskAlpha(unsigned char alpha) { mask_.unkfunc_dqv_0212e968(alpha); }
};
