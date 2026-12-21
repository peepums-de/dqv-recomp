#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/cmn/DqvPartyActionBase.hpp"

enum SPEED_TYPE {
    SPEED_DEFALUT = 0,
    SPEED_TYPE1 = 1,
    SPEED_TYPE2 = 2
};

// DQV: 0x340 long, on main's party base (the members' places and the move
// type are its statics); DQIV's names. Built inline by TownPlayerManager's
// constructor, no destructor. DQIV's moveAllPlayerToFirst and normalMove
// are the base's in DQV.
struct TownPartyAction : cmn::DqvPartyActionBase {
    // vtable 0x02151968
    virtual int unkVirtual_00();
    virtual void unkVirtual_04();
    virtual dss::Fix32Vector3& getMemberPosition(int index);
    virtual short getMemberDirIdx(int index);

    int changeAlpha_;                           // 0x02C
    int half_;                                  // 0x030
    int script_;                                // 0x034
    int fixFlag_;                               // 0x038
    dss::Fix32Vector3 temp[8];                  // 0x03C
    int partyAlphaFlag_[8];                     // 0x09C
    cmn::MoveBase partyMove_[8];                // 0x0BC
    int distanceCount_;                         // 0x33C

    void setup();
    void cleanup();
    void resetFixPos();
    void setPosition();
    void setAllPotition(dss::Fix32Vector3& pos);
    int getDrawCount();
    bool isEqalNextPos(int index);
    void jumpInPlace(int index);         // DQV: the member jumps where it is
    void setFormation(dss::Fix32Vector3& dirVec, short dirIdx, dss::Fix32 speed);
    void formationMove();
    bool isFormationEnd();
    void setMoveToFirstHalfSpeed(SPEED_TYPE flag);
    int isMoveFirst();                          // DQV: s_moveType is 2 (DQIV: moveFirstFlag_)
    void setMoveFirst(int flag);                // DQV: 1 sets s_moveType 2, 0 clears it
};
