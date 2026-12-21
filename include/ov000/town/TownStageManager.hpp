#pragma once
#include "globaldefs.h"
#include "main/fld/FldCollision.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/StageLink.hpp"
#include "main/fld/FLDObject.hpp"
#include "main/fld/FldStage.hpp"

struct TownStageManager;

// DQV: map objects of these common ids (0x1130-0x113C) count for FldCollision
struct TownCollisionFilter : FldCollisionFilter {
    virtual bool isTarget(fld::FLDObject* fld, int objectId);  // inline (the .cpp)
};

// DQV: animation numbers queued for one map object (ov001 0x0212e264-0x0212e2e4)
struct TownAnimQueue {
    int anim_[4];                               // 0x00
    int uid_;                                   // 0x10  the map object (0: free)
    signed char index_;                         // 0x14  the one playing
    signed char count_;                         // 0x15

    TownAnimQueue();
    int hasNext();
    void clear();
    int push(int anim);
    int next();
};

// DQV: not named yet
// DQV: the particles over a map (snow, petals, stars, leaves, sparkles;
// src/main/effect/DqvParticle.cpp, main 0x02044D14-0x02045EEC, ARM)
namespace dss { struct DualCamera; }
struct DqvParticle;
struct DqvUnk02045638 {
    dss::DualCamera* camera_;                   // 0x00  the town's or the world map's
    int unk_04;                                 // 0x04  1 while particles run
    int unk_08;                                 // 0x08  1: paused (menus, effects)
    int count_;                                 // 0x0C  particles moving
    dss::Fix32 scaleMin_;                       // 0x10
    dss::Fix32 scaleMax_;                       // 0x14
    dss::Fix32 height_;                         // 0x18  the start heights' range (its sign: up or down)
    dss::Fix32Vector3 velocityBase_;            // 0x1C
    dss::Fix32Vector3 velocityRange_;           // 0x28
    DqvParticle* particles_;                    // 0x34  196 of them
    unsigned char unk_38[0x658 - 0x38];

    DqvUnk02045638();
    ~DqvUnk02045638();
    void unkfunc_dqv_0204568c();                // the camera (the world map's FieldSystem calls these five)
    void unkfunc_dqv_02045710(int type);        // the kind's sizes and speeds
    void unkfunc_dqv_020459c0(int type);        // starts: 0 snow, 1 petals, 2 stars, 3 leaves, else sparkles
    void unkfunc_dqv_02045a8c(int index);       // a particle's start
    void unkfunc_dqv_02045c00();                // ends
    void unkfunc_dqv_02045dfc(int count);       // fewer fade out, more fade in
    void unkfunc_dqv_02045c4c();                // ends if running
    void unkfunc_dqv_02045c64();                // moves them
    void unkfunc_dqv_02045ce0();                // draws them
};
DqvUnk02045638* unkfunc_dqv_02045638();         // a singleton
// DQV: the circle that closes on the player and opens again after a member was renamed
// (data_020ef2f0.unk_3c), drawn with the stage singleton's darkness mask (0x10 long)
struct DqvTownUnk02128074 {
    int done_;                                  // 0x00  1: nothing to do
    int closing_;                               // 0x04
    int size_;                                  // 0x08  the holes' size
    unsigned char alpha_;                       // 0x0C  the mask's alpha (twice)

    DqvTownUnk02128074();
    ~DqvTownUnk02128074();
    void unkfunc_dqv_021280b0();                // starts it (DqvJisanRenameMenu)
    void unkfunc_dqv_02128100();                // each frame (TownStageManager::execute)
};
DqvTownUnk02128074* unkfunc_dqv_02128074();     // a singleton
#include "ov000/town/DqvTownUnk0214e56c.hpp"
// DQV: two of them (main 0x020F3DB8, constructed in src/main/town/DqvTownUnk020f3db8.cpp)
struct DqvTownUnk020f3db8 {
    int unk_00;
    dss::Fix32Vector3 unk_04;
    int unk_10;
    int unk_14;
    dss::Fix32 unk_18;
    dss::Fix32Vector3 unk_1c;
    dss::Fix32Vector3 unk_28;
    int unk_34;
    int unk_38;

    DqvTownUnk020f3db8();
    void unkfunc_dqv_0214eaa8();
    void unkfunc_dqv_0214eab8(int uid, int flag, dss::Fix32 size);  // picks the object (map uid) and its cell size
    void unkfunc_dqv_0214eb70();                // moves it a frame
    void unkfunc_dqv_0214ec04(int dir, dss::Fix32 speed);  // starts a move one cell in dir (0 +z, 1 +x, 2 -z, 3 -x)
};
extern DqvTownUnk020f3db8 data_020f3db8[2];

// DQV's layout (its constructor and code); DQIV's townData_ and mapEffect_ are gone
struct TownStageManager {
    FldStage stage_;                                                                // 0x000 (0x8C0 long)
    FldCollision coll_;                                                             // 0x8C0 (0x2A0 long)
    TownCollisionFilter filter_;                                                    // 0xB60  DQV
    int ownRender_;                                                                 // 0xB64  DQV: 1 on map 0x163 (draws itself)
    int unk_dqv_b68;
    int allocFlag_;                                                                 // 0xB6C
    int softEraseObjId_[4];                                                         // 0xB70
    int softEraseNum_;                                                              // 0xB80
    int stopScript_;                                                                // 0xB84
    TownAnimQueue animQueue_[4];                                                    // 0xB88  DQV

    TownStageManager();
    ~TownStageManager();
    static TownStageManager* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void draw();
    bool isStageExist(char* name);
    int getLinkMapName();                       // DQV: the linked map's number (DQIV: its name)
    void setExitPosition(dss::Fix32Vector3* pos, int index);
    dss::Fix32Vector3 getMapUidPos(int uid);
    dss::Fix32Vector3 getMapUidRot(int uid);    // DQV
    void unkfunc_dqv_02141be0(int flag);        // DQV
    void unkfunc_dqv_02141f10(int surfaceId);   // DQV: marks the polygons of a surface
    void unkfunc_dqv_02141f20(int surfaceId);   // DQV: unmarks them
    void restartAnimQueue(int uid);             // DQV
    int pushAnimQueue(int uid, int anim);       // DQV
    void execAnimQueue();                       // DQV
    int getMapObjCommonId(int objectId)         // DQV (inline): -1 for no object
    {
        int commonId = -1;
        if (objectId != -1) {
            commonId = stage_.m_fld.GetMapObjCommonId(objectId);
        }
        return commonId;
    }
    void addMapUidPosFX32(int uid, dss::Fix32Vector3& pos);
    void setMapUidPosFX32(int uid, dss::Fix32Vector3& pos);
    int characterColl(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 radius, dss::Fix32Vector3* retPos, int type) { return coll_.characterColl(oldPos, newPos, radius, retPos, type); }  // DQV
    void collAddPolyPosByMapUid(int uid, dss::Fix32Vector3& pos) { stage_.m_fld.CollAddPolyPosByMapUid(uid, (VecFx32*)&pos); }  // DQV
    dss::Fix32Vector3 getRiseupPos(int uid, int type);
    void setObjectDraw(int uid, int flag, int frame);
    void rotObjectUid(int uid, short rot);
    dss::Fix32Vector3 getSurfaceDir(int surface);
    void setSoftErase(int objectId);
    void execSoftErase();
    int isEndSoftErase(int objectId);
    int getExitIndex();
    bool isPolyFacePosition(int polyNo, dss::Fix32Vector3& playerPos);
    int getCrossPolygonOtherSurface(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int* surface, int count, int* poly, dss::Fix32* dist, int all);
    void collEraseMapUid(int uid);
    static dss::Fix32 unkfunc_dataPad0();
    static dss::Fix32 unkfunc_dataPad1();

    void setCollision(int id, int flag) { stage_.setMapUidOnOff(id, flag); }
    void setCollisionObject(int id) { stage_.m_fld.CollResetMapUid(id); }
    void setCameraNo(int channel, int screen) { stage_.m_fld.SetCameraNo(channel, screen); }
    void eraseObject(int uid, int flag) { stage_.eraseObject(uid, flag); }
    void setAlpha(int obj, int alpha) { stage_.setAlpha(obj, alpha); }
    int getMapObjUid(int obj) { return stage_.m_fld.GetMapObjUid(obj); }
    int getObjWallNo(int obj, int wall) { return stage_.getObjWallNo(obj, wall); }
    void collEraseObject(int obj) { coll_EraseObjId(stage_.m_fld.m_coll, obj); }
    int collGetObjId(int poly) { return coll_GetObjId(stage_.m_fld.m_coll, poly); }  // DQV
    int collGetPolyBySurface(int surface) { return coll_GetPolyNoBySurface(stage_.m_fld.m_coll, surface, 0); }  // DQV (our name)
    void collResetObject(int obj) { coll_ResetObjId(stage_.m_fld.m_coll, obj); }
    void commonAnim(int obj, int frame) { stage_.commonAnim(obj, frame); }
    void setPosByObjectID(int id, dss::Fix32Vector3& pos) { stage_.setPosByObjectID(id, pos); }
    void searchFloorSurface(dss::Fix32Vector3& pos, dss::Fix32 r, dss::Fix32 len, dss::Fix32Vector3& out) { coll_.searchFloorSurface(pos, r, len, out); }
    void computeCollFloor(dss::Fix32Vector3& pos, dss::Fix32 r, dss::Fix32Vector3 next) { coll_.computeCollFloor(pos, r, next); }
    void eventAnim(int id, int flag) { stage_.eventAnim(id, flag); }
    void setClipping(int clip) { stage_.m_fld.clipping = clip; }
    void addGroupPos(int mask, dss::Fix32Vector3& add) { stage_.addGroupPos(mask, add); }  // DQV
    void addGroupRot(int mask, dss::Fix32Vector3& add) { stage_.addGroupRot(mask, add); }  // DQV
    void setMapUidRot(int uid, dss::Fix32Vector3& rot) { stage_.m_fld.setMapUidRotFX32(uid, (VecFx32*)&rot); }  // DQV
    void setBoxTest(int flag) { stage_.m_fld.m_box_test = flag; }
    VecFx32& GetCameraCentFX32(int no) { return stage_.m_fld.m_x32_camera_pos[no]; }
    void setClipDistance(dss::Fix32 dist) { stage_.m_fld.m_bbox_far = dist.value; }
    int isCommonAnimationEnd(int uid) { return stage_.IsCommonAnimationEnd(uid); }
    void setMapUidAlpha(int uid, int alpha, int priority) { stage_.m_fld.SetMapUidAlpha(uid, alpha, priority); }
    void boxCompute(dss::Fix32Vector3& pos, dss::Fix32Vector3& next, dss::Fix32 r, dss::Fix32Vector3* out) { coll_.boxCompute(pos, next, r, out); }
    dss::Fix32Vector3 compute(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 radius, dss::Fix32 surfaceRad, dss::Fix32 preR, dss::Fix32& height);
    int getObjectIDfromMapUid(int mapUid);
    int getHitSurfaceIdByType(int type);
    bool checkCrossPolygon(dss::Fix32Vector3 pos0, dss::Fix32Vector3 pos1, int polyNo);
    int checkCrossNumEraseSurface(dss::Fix32Vector3& pos0, dss::Fix32Vector3& pos1, int surface, int flag, int& polyNo);
    bool getSearchPolyDirection(dss::Fix32Vector3& dir);
    dss::Fix32Vector3 getHitSurfaceDirByType(int type);
    dss::Fix32Vector3 getHitSurfacePosByType(int type);
    int getObjectPos(int objectId, int index, dss::Fix32Vector3* pos);
    bool addBoxCollision(dss::Fix32Vector3& center, short dir, dss::Fix32Vector3& vec, int& extraId);  // DQV: turned by dir
    void addMovePosByObjNo(int objNo, dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos);
    bool isPolyFacePosition(int polyNo, dss::Fix32Vector3& playerPos, dss::Fix32 len);
    bool getPolyDirection(dss::Fix32Vector3& dir, int polyNo);
    bool isObjectIn(int objectId, dss::Fix32Vector3& pos) { return stage_.getObjectIn(objectId, pos); }
    int checkCrossNum(dss::Fix32Vector3& pos0, dss::Fix32Vector3& pos1, int flag);
    int checkCrossNumCheckUnder(dss::Fix32Vector3& pos0, dss::Fix32Vector3& pos1, int flag);
    int characoterColl(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 rad, dss::Fix32Vector3* retVec, int flag)
    {
        return coll_.characterColl(oldPos, newPos, rad, retVec, flag);
    }
};
