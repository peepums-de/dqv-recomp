#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/ActionBase.hpp"
#include "main/cmn/PlayerManager.hpp"

/* DQIV vtable 0x02147eac; DQV main 0x0209621C */
struct TownActionMoveToTarget : cmn::ActionBase {
    enum MOVE_TYPE {
        MOVE_TO_TARGET = 0,
        MOVE_TO_FIRST = 1,
        MOVE_END = 2
    };

    cmn::PlayerManager* player_;                // 0x04  DQV
    dss::Fix32Vector3 target_;                  // 0x08
    dss::Fix32Vector3 startPos_;                // 0x14  DQV
    dss::Fix32Vector3 nowPos_;                  // 0x20
    dss::Fix32Vector3 moveVec_;                 // 0x2C
    dss::Fix32 speed_;                          // 0x38
    int moveType_;                              // 0x3C
    int drawType_;                              // 0x40
    int nextAction_;                            // 0x44
    int partyMoveFlag_;                         // 0x48
    MOVE_TYPE moveMode_;                        // 0x4C
    int eraseFlag_;                             // 0x50
    int count_;                                 // 0x54

    virtual int setup();
    virtual void execute();
    virtual int update();
    void setAction(dss::Fix32Vector3& startPos, dss::Fix32Vector3& target, dss::Fix32 speed, int moveFlag, int drawFlag, int nextAction);
    void drawAllExec();
    void drawEraseExec(int start);
};

extern TownActionMoveToTarget gMoveToTarget;
