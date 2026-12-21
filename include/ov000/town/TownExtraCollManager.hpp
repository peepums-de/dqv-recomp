#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"

struct TownExtraCollLinkData {
    int type;                                               // 0x00
    int id;                                                 // 0x04
    int objectId;                                           // 0x08
    int flag;                                               // 0x0C
};

// DQV: an area pushed objects may not enter: min x, max x, min z, max z
struct TownExtraCollRect {
    dss::Fix32 range[4];
};

struct TownExtraCollManager {
    static const int EXTRA_COLL_COUNT_MAX = 32;

    TownExtraCollLinkData extraCollData_[EXTRA_COLL_COUNT_MAX]; // 0x000
    int extraCollCount_;                                    // 0x200
    TownExtraCollRect rect_[4];                             // 0x204  DQV
    int rectCount_;                                         // 0x244  DQV

    static dss::Fix32 sleepCharaW;
    static dss::Fix32 sleepCharaH;
    static dss::Fix32 sleepCharaY;

    static TownExtraCollManager* getSingleton();
    void setup();
    void resetCharaColl(int charaNo, int type);
    void addCharacterColl(int ctrl, int type);
    int isExtraCollChara(int objectNo, int& charaNo);
    void addSleepChara(int charaNo);
    void addMoveColl(int charNo, int type, dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos);
    int isInRect(dss::Fix32Vector3& pos);                   // DQV
    void addRect(dss::Fix32 minX, dss::Fix32 maxX, dss::Fix32 minZ, dss::Fix32 maxZ);  // DQV
};
