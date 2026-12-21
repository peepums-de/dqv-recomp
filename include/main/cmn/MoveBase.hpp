#pragma once
#include "main/dss/DssUtils.hpp"

namespace cmn {
    struct MoveBase {
        dss::Fix32Vector3 targetPos_;            // 0x00
        dss::Fix32Vector3 startPos_;             // 0x0C
        dss::Fix32Vector3 moveVec_;              // 0x18
        // DQV's layout (0x50 long; DQIV's 0x54), as DQV's code reads it
        // (setup, isEnd, the move type dispatch), with DQIV's names
        dss::Vector3<short> targetDirIdx_;      // 0x24
        dss::Vector3<short> startDirIdx_;       // 0x2A
        dss::Vector3<int> rotIdx_;              // 0x30  DQV: ints
        int moveType_;                          // 0x3C
        short endMoveFrame_;                    // 0x40
        short endRotFrame_;                     // 0x42
        short moveCounter_;                     // 0x44
        short rotCounter_;                      // 0x46
        short dampFrame_;                       // 0x48
        short ampFrame_;                        // 0x4A
        unsigned short flags_;                  // 0x4C  DQV: 1 moving, 2 rotating, 4 move lock, 0x40 step move
                                                //       (DQIV's moveFlag_, rotFlag_, moveLock_)

        static const dss::Fix32 grav;

        MoveBase() : targetDirIdx_(), startDirIdx_(), rotIdx_(), flags_(0) {}

        bool isMoveFlag() { return (flags_ & 1) ? true : false; }
        bool isRotFlag() { return (flags_ & 2) ? true : false; }
        bool isMoveLock() { return (flags_ & 4) ? true : false; }
        bool isStepFlag() { return (flags_ & 0x40) ? true : false; }

        void setup();
        void unkfunc_dqv_02029eac();            // DQV: 0x02029EAC, calls setup (the move stops)
        void execMove(dss::Fix32Vector3& pos);
        void execRot(dss::Vector3<short>& rot);
        int moveUpdate();
        int rotUpdate();
        bool isEnd();
        void setActionMove(dss::Fix32Vector3& start, dss::Fix32Vector3& target);
        void setActionRot(dss::Vector3<short>& start, const dss::Vector3<short>& target);
        void setMoveSpeed(dss::Fix32 speed);
        void setMoveFrame(int frame);
        void setRotFrame(int frame, int type);
        short setRot(short rot, int frame, int type);
        void simpleMove(dss::Fix32Vector3& pos);
        void simpleRot(dss::Vector3<short>& rot);
        void setSimpleRot(dss::Vector3<short>& start, dss::Vector3<short>& add, int frame);
        void setRotSpeedY(short speed);
        int simpleMoveUpdate();
        int simpleRotUpdata();
        void setVibMotion(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int amp, int damp, int frame);
        void moveVibMotion(dss::Fix32Vector3& pos);
        int updateVibMotion();
        void setRandomShake(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int count);
        void shakeExecute(dss::Fix32Vector3& pos);
        int updateShake();
        dss::Fix32Vector3 getShakeVec(int index);
        void setJumpMove(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int frame);
        void jumpExecute(dss::Fix32Vector3& pos);
        int updateJump();
        void setAddMove(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int frame);
        void moveAddExecute(dss::Fix32Vector3& pos);
        int updateMoveAdd();
        void dirMoveExec(dss::Fix32Vector3& pos);
        int updateDirMove();
        void setDirMove(dss::Fix32 value, int dir, dss::Fix32 speed);
        void setMoveLock(int flag);             // DQV
        void countExecute(dss::Fix32Vector3& pos);  // DQV: move kind 7, only counts
        int updateCount();
        dss::Vector3<short> getRotStep();       // DQV: rotIdx_ a frame
        void setStepMove(int flag);             // DQV: flag 0x40 (simpleMove steps by moveVec_)
    };
}

int absInt(int value);   // abs
