#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"
#include "main/fld/FLDObject.hpp"
#include "main/fld/Coll.hpp"

// DQV: decides about a map object for FldCollision (TownStageManager has one)
struct FldCollisionFilter {
    virtual bool isTarget(fld::FLDObject* fld, int objectId) = 0;
};

struct FldCollision {
    DataObject* m_coll;                         // 0x00 collision file (COLL_FILE)
    fld::FLDObject* m_fld;                      // 0x04
    int* m_collisionFlag;                       // 0x08
    int m_id;                                   // 0x0C
    int m_exitType;                             // 0x10
    int m_polyIndex;                            // 0x14
    int m_polyIndexBak;                         // 0x18
    int m_floorPolygonNo;                       // 0x1C
    // DQV: offsets from DQV's code and constructor; between 0x148 and 0x160
    // and the places of the added fields are guesses
    int m_surfaceType[22];                      // 0x020  DQV (DQIV 14)
    int m_surfacePolyNo[22];                    // 0x078  DQV
    int m_eraseSurfaceId[15];                   // 0x0D0  DQV
    int unk_dqv_10c[15];                        // 0x10C  DQV: a second surface id list (func_0206a57c)
    int m_eraseSurfaceCount;                    // 0x148  DQV
    int unk_dqv_14c;                            // 0x14C  DQV: unk_dqv_10c's count
    int m_searchObjectId;                       // 0x150  DQV
    int m_searchPolyNo;                         // 0x154
    int unk_dqv_158;                            // 0x158
    int unk_dqv_15c;                            // 0x15C  DQV: cleared by searchClear
    dss::Fix32 m_searchLen2;                    // 0x160  DQV
    dss::Fix32 m_surfaceLen;                    // 0x164  DQV
    COLL_POLY* m_nextList[30];                  // 0x168
    int m_collPolyNo[30];                       // 0x1E0
    int m_collCount;                            // 0x258
    int m_crossCount;                           // 0x25C
    short m_playerDirIdx;                       // 0x260  DQV: the player's direction (index)
    dss::Fix32Vector3 m_playerDir;              // 0x264  DQV
    fx32 m_newX;                                // 0x270
    fx32 m_newY;                                // 0x274
    fx32 m_newZ;                                // 0x278
    fx32 m_preR;                                // 0x27C
    fx32 m_radB;                                // 0x280
    fx32 m_radS;                                // 0x284
    VecFx32 m_dirVec32;                         // 0x288
    dss::Fix32 unk_dqv_294;                     // 0x294  DQV
    int unk_dqv_298;
    struct FldCollisionFilter* filter_;         // 0x29C  DQV: asked about map objects (may be 0)

    FldCollision();
    ~FldCollision();
    bool setExitPosition(dss::Fix32Vector3* pos, int index);
    dss::Fix32Vector3 compute(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 radius, dss::Fix32 surfaceR, dss::Fix32 preR, dss::Fix32& height);
    void computeCollFloor(dss::Fix32Vector3& pos, dss::Fix32 radius, dss::Fix32Vector3& fixYPos);
    void searchClear();
    void computeCollWall(const dss::Fix32Vector3& oldPos, const dss::Fix32Vector3& newPos, dss::Fix32 collRad, dss::Fix32 searchRad, dss::Fix32 preRad, dss::Fix32Vector3& retPos);
    bool checkSignPoly(const dss::Fix32Vector3& newPos, dss::Fix32Vector3& cross, int polyNo, COLL_POLY* poly);
    int characterColl(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 radius, dss::Fix32Vector3* retPos, int type);  // DQV: the polygon hit
    int getSearchObjectId();
    int getSearchPolyNo();
    int boxCompute(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 rad, dss::Fix32Vector3* retVec);
    bool checkCrossPolygon(VecFx32& pos, VecFx32& pos1, int polyNo);
    int getSurfaceByType(int type);
    int checkCrossNum(VecFx32& pos0, VecFx32& pos1, int notFloor);
    int checkCrossNumCheckUnder(VecFx32& pos0, VecFx32& pos1, int notFloor);
    int checkCrossNumEraseSurface(VecFx32 pos0, VecFx32 pos1, int surface, int notFloor, int& polyNo);
    bool getObjectPos(int objectID, int polyNo, dss::Fix32Vector3* pos);
    void searchFloorSurface(dss::Fix32Vector3& pos, dss::Fix32 radius, dss::Fix32 judgeLen, dss::Fix32Vector3& retVec);
    bool isAnimObject(int objectId);
    void setEraseSurface(int surfaceId, bool flag);
    void resetEraseSurface();
    bool isEraseSurfaceId(int surfaceId);
    void wallPolyCheck(const dss::Fix32Vector3& newPos, COLL_POLY* poly, int start, int count);
    int getFrontPoly(int polyNo, int objNo);
    bool func_0206a57c(int surfaceId);          // DQV: is it in unk_dqv_10c
    // DQV: inlined in computeCollWall and characterColl (our name)
    void updateWallSearchArea(const dss::Fix32Vector3& pos, const dss::Fix32& margin);
};

int func_02068a58();                            // DQV: the last compute's time (ticks)
