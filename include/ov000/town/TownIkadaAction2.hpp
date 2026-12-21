#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/ActionBase.hpp"

/* vtable 0x02147d8c */
struct TownIkadaAction2 : cmn::ActionBase {
    enum IKADA_MOVE_TYPE {
        IKADA_MOVE = 0,
        GET_ON_IKADA = 1,
        GET_OFF_IKADA = 2
    };

    int ikadaObjectId_;                         // 0x04
    int ctrSurfaceId_;                          // 0x08
    int ctrSurfacePoly_;                        // 0x0C
    int counter_;                               // 0x10
    dss::Fix32Vector3 ikadaPosition_;           // 0x14
    dss::Fix32Vector3 unk_dqv_20;               // 0x20  DQV: where to get off when unk_dqv_30 is 2
    int moveMode_;                              // 0x2C
    int unk_dqv_30;                             // 0x30  DQV: 1 gets on, 2 gets off wherever the raft is

    // DQV: no getSingleton (TownPlayerManager keeps the actions) and no checkIkadaTalk
    virtual int setup();
    virtual void execute();
    virtual int update();
    int startCheck();
    void ikadaMove();
    void setIkadaDataByScript(int mapNo, dss::Fix32Vector3& pos);   // DQV: the map's number
    void setIkadaPosition(dss::Fix32Vector3& pos);
};
