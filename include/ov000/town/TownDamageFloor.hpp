#pragma once
#include "globaldefs.h"
#include "main/cmn/CommonWalkDamage.hpp"

struct TownDamageFloor : cmn::CommonWalkDamage {
    // DQV: the check waits for execute (0x34 long)
    dss::Fix32Vector3 nowPos_;                  // 0x18  DQV
    dss::Fix32Vector3 nextPos_;                 // 0x24  DQV
    int check_;                                 // 0x30  DQV

    static TownDamageFloor* getSingleton();
    void setup();
    virtual int checkBarrier();
    virtual int checkPoison();
    virtual int checkSurface15();
    virtual int checkSurface9();
    virtual void setMemberEffect(int index);
    virtual void setPartyMemberColor(int index, int type);
    void checkDamageFloor(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos);
    void execute();                             // DQV
};
