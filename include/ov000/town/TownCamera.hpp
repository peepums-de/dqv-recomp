#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Camera.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/object/BillboardCharacter.hpp"


// DQV's layout (0x2A4 long; DQIV's 0x270): DQV's DualCamera is 0x10C long,
// pointLock_ is gone, the distance change keeps its start, the angle change
// counts frames, and a target that follows a point within a box (remote 7)
struct TownCamera {
    dss::DualCamera camera_;                        // 0x000
    dss::Fix32 limitL;                              // 0x10C
    dss::Fix32 limitR;                              // 0x110
    int flagRotateL;                                // 0x114
    int flagRotateR;                                // 0x118
    int cameraLock_;                                // 0x11C
    int povLock_;                                   // 0x120
    int isPovMove_;                                 // 0x124
    int effect_;                                    // 0x128
    int remote_;                                    // 0x12C  DQV: 7 follows followPos_
    dss::Fix32Vector3 savePos_;                     // 0x130
    dss::Vector3<short> saveAngle_;                 // 0x13C
    int saveFlag_;                                  // 0x144
    cmn::MoveBase cameraMove_;                      // 0x148
    cmn::MoveBase povMove_;                         // 0x198
    cmn::MoveBase effecter_;                        // 0x1E8
    int changeDistance_;                            // 0x238
    dss::Fix32 distance_;                           // 0x23C
    dss::Fix32 addDistance_;                        // 0x240  DQV: the whole change
    dss::Fix32 endDistance_;                        // 0x244
    dss::Fix32 startDistance_;                      // 0x248  DQV
    dss::Fix32Vector3 povOffset_;                   // 0x24C
    int counter_;                                   // 0x258
    int frame_;                                     // 0x25C
    int targetChara_;                               // 0x260
    int changeAngle_;                               // 0x264
    int changeDefaultAngleFlag_;                    // 0x268
    dss::Vector3<short> changeDefaultAngle_;        // 0x26C
    dss::Vector3<short> preAngle_;                  // 0x272
    int notEqualPreAngle_;                          // 0x278  DQV: frames since the angle changed
    int unk_27c;                                    // 0x27C  DQV
    dss::Fix32Vector3 followPos_;                   // 0x280  DQV
    dss::Fix32Vector3 followMin_;                   // 0x28C  DQV
    dss::Fix32Vector3 followMax_;                   // 0x298  DQV


    // DQV: both rotation limits are -1 (NormalControl leaves L and R alone then)
    bool areLimitsUnset() {
        int unset = 0;
        if (limitL == dss::Fix32(-1L)) {
            if (limitR == dss::Fix32(-1L)) {
                unset = 1;
            }
        }
        return unset;
    }

    TownCamera();
    ~TownCamera();
    static TownCamera* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void executeRemoteTarget();                    // DQV: execute's remote target
    void executeAngleChange();                    // DQV: execute's angle change
    void executeDistanceChange();                    // DQV: execute's distance change
    void executeShake();                    // DQV: execute's shake
    void executePointOfView();                    // DQV: execute's point of view
    void executeRemoteEnd();                    // DQV: execute's end of a remote move
    void draw();
    bool setAngleNorth(short& retAngle);
    bool rotateL();                                 // DQV: true when the angle changed
    bool rotateR();
    void setLimitL(dss::Fix32 left);
    void setLimitR(dss::Fix32 right);
    void resetAngle();
    void restore();
    void store();
    void setMoveTo(dss::Fix32Vector3& target, int frame, bool absFlag);
    void setRotTo(dss::Vector3<short>& angle, int frame, bool absFlag);
    void resetCameraMove(int frame);
    void setShake(int type, int count);
    void setChangeDistance(int frame, dss::Fix32 distance);
    void resetDistance(int frame);
    bool isEndChangeDistance();
    void setPovMove(dss::Fix32Vector3 target, int frame, int flag);
    void calculatePursue(dss::Vector3short& angle, dss::Fix32Vector3& pos, dss::Fix32Vector3& target);
    void setTargetPlayer(int flag);
    void setMoveTargetPlayer(int frame);
    void setMoveTragetChara(int index);
    void setCameraLock(int flag);           // DQV: int (the script command passes its word)
    void calcDistanceAngle();                    // DQV: distance and angle from the camera's position
    void setLockPov(int flag);
    void setDefaultAngle(dss::Vector3<short>& angle);
    void clampFollowPos();                    // DQV: followPos_ kept in its box
    void setFollowBox(dss::Fix32Vector3& min, dss::Fix32Vector3& max);  // DQV: the box
    void setFollowRemote(int flag);            // DQV: follow followPos_ (remote 7)

};
