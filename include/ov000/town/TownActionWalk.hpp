#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/ActionBase.hpp"

// DQV: 0x50 long, TownPlayerAction's +0x74 (DQIV: a singleton, 0x38).
// Code at ov001 0x0213387C-0x02133D70, vtable 0x02151264.
struct TownActionWalk : cmn::ActionBase
{
    int collActionFlag_;                        // 0x04
    int searchObjectId_;                        // 0x08
    int searchPolyNo_;                          // 0x0C
    int unk_10;                                 // 0x10  DQV: TownStageManager's +0xA1C
    int unk_14;                                 // 0x14  DQV: unk_10 of the frame before
    int unk_18;                                 // 0x18  DQV: TownStageManager's +0xA18
    int unk_1c;                                 // 0x1C  DQV: unk_18 of the frame before
    dss::Fix32Vector3 searchObjectPos_;         // 0x20
    int unk_2c;                                 // 0x2C
    int ctrSurfaceId_;                          // 0x30
    int idoSurfaceid_;                          // 0x34
    int searchPoly_;                            // 0x38  DQV: the collision polygon searched (talked to; TownStageManager's +0x8CC)
    int prevSearchPoly_;                        // 0x3C  DQV
    int unk_40;                                 // 0x40
    int unk_44;                                 // 0x44  DQV: 1 while on a surface of type 4 (action 15 started)
    int moveFlag_;                              // 0x48
    int unk_4c;                                 // 0x4C

    virtual int setup();
    virtual void execute();
    virtual int update();
    void clearSearch();                // DQV: forgets what was searched (the camera turned)
    int getMapUid();
    int checkMapUidObject(int mapUid);
    void checkCureFloor();
    void townCharColl(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, int flag);
    int checkMonsterEncount(int mapUid);
    int searchObject(int flag);
    int getSekaijyuUid();
};
