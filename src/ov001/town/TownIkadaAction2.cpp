// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownIkadaAction2.cpp, changed to DQV's
// DQV keeps the raft's map as a number, moves the player a step ahead when
// it starts on the raft, follows the player's place while rafting, checks
// damage floors, and can be told to get on or off (unk_dqv_30, which also
// clears TownPlayerManager's unk_3ef8). The door check is
// TownPlayerManager's member; there is no singleton.
#pragma ipa file
#include "ov000/town/TownIkadaAction2.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownActionMoveToTarget.hpp"
#include "ov000/town/TownDamageFloor.hpp"
#include "ov000/town/TownDoorAction.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"

THUMB int TownIkadaAction2::setup()
{
    int ret = -1;
    ctrSurfacePoly_ = -1;
    ctrSurfaceId_ = -1;
    counter_ = 0;
    ikadaObjectId_ = TownStageManager::getSingleton()->getObjectIDfromMapUid(0x1ea);
    if (ikadaObjectId_ != -1) {
        if (g_cmnPartyInfo.rideOnType_ == cmn::RIDE_ON_SHIP_IKADA) {
            if (data_020d4678.unk_44 == 0 && g_cmnPartyInfo.unk_dqv_9c == 0) {
                dss::Fix32Vector3 dir;
                dss::Fix32 len(0x4cd);
                TownActionCalculate::getDirByIdx(dirIdx_, dir);
                dir *= len;
                position_ += dir;
            }
            ikadaPosition_ = TownStageManager::getSingleton()->getMapUidPos(0x1ea);
            position_.vy = ikadaPosition_.vy;
            if (data_020d4678.unk_44 == 0) {
                position_.vy = ikadaPosition_.vy;
            }
            setIkadaPosition(position_);
            moveMode_ = IKADA_MOVE;
            ret = ACTION_TYPE_IKADA;
        } else {
            if (g_cmnPartyInfo.unkfunc_dqv_02015444() == 0) {
                ikadaPosition_ = TownStageManager::getSingleton()->getMapUidPos(0x1ea);
                g_cmnPartyInfo.unkfunc_dqv_02015430(data_0209d6cc.mapNo_, &ikadaPosition_);
            }
            int mapNo = g_cmnPartyInfo.unkfunc_dqv_02015444();
            if (mapNo == data_0209d6cc.mapNo_) {
                ikadaPosition_ = g_cmnPartyInfo.unkfunc_dqv_0201544c();
                setIkadaPosition(ikadaPosition_);
            } else {
                TownStageManager::getSingleton()->eraseObject(0x1ea, 1);
                ikadaObjectId_ = -1;
            }
        }
    }
    return ret;
}

THUMB void TownIkadaAction2::execute()
{
    switch (moveMode_) {
    case IKADA_MOVE:
        ikadaMove();
        break;
    case GET_ON_IKADA:
    case GET_OFF_IKADA:
        gMoveToTarget.execute();
        break;
    }
}

THUMB int TownIkadaAction2::update()
{
    dss::Fix32Vector3 target;
    int ret = -1;
    switch (moveMode_) {
    case IKADA_MOVE:
        if (ctrSurfaceId_ == -1) {
            ctrSurfaceId_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(0xc);
            ctrSurfacePoly_ = TownStageManager::getSingleton()->coll_.m_surfacePolyNo[0xc];
        }
        if (TownActionCalculate::checkIkadaTalk(position_, dirIdx_, ctrSurfaceId_, ctrSurfacePoly_, 0) == true) {
            break;
        }
        {
            dss::Fix32Vector3 nowPos;
            dss::Fix32Vector3 nextPos;
            if (TownActionCalculate::checkGetDownIkada(position_, dirIdx_, target) == true || unk_dqv_30 == 2) {
                if (unk_dqv_30 == 2) {
                    target = unk_dqv_20;
                }
                TownPlayerManager::getSingleton()->setPartyToFirst(position_);
                TownPlayerManager::getSingleton()->unkVirtual_14();
                gMoveToTarget.setAction(position_, target, TownPlayerAction::getOnOffSpeed, 1, 0, ACTION_TYPE_IKADA);
                moveMode_ = GET_OFF_IKADA;
                TownPlayerManager::getSingleton()->setRemote(1);
                counter_ = 0;
            }
            ret = TownPlayerManager::getSingleton()->player_.doorAction_.startCheck();
        }
        break;
    case GET_ON_IKADA:
        if (gMoveToTarget.update() != -1) {
            moveMode_ = IKADA_MOVE;
            g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_SHIP_IKADA;
            TownPlayerManager::getSingleton()->setRemote(0);
            TownDamageFloor::getSingleton()->clear();
            if (unk_dqv_30 == 1) {
                TownPlayerManager::getSingleton()->unk_3ef8 = 0;
                unk_dqv_30 = 0;
            }
        }
        break;
    case GET_OFF_IKADA:
        if (counter_ == 10) {
            TownDamageFloor::getSingleton()->damageFlag_ = 1;
            TownDamageFloor::getSingleton()->effectFlag_ = 1;
            TownDamageFloor::getSingleton()->walkCount_ = 0;
        }
        counter_++;
        if (gMoveToTarget.update() != -1) {
            ret = ACTION_TYPE_WALK;
            g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_NONE;
            TownPlayerManager::getSingleton()->setRemote(0);
            g_cmnPartyInfo.unkfunc_dqv_02015430(data_0209d6cc.mapNo_, &ikadaPosition_);
            if (unk_dqv_30 == 2) {
                unk_dqv_30 = 0;
                TownPlayerManager::getSingleton()->unk_3ef8 = 0;
            }
        }
        break;
    }
    return ret;
}

THUMB int TownIkadaAction2::startCheck()
{
    int ret = -1;
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0xa) != -1 || unk_dqv_30 == 1) {
        dss::Fix32Vector3 target;
        dss::Fix32 len;
        if (ikadaObjectId_ != -1) {
            len = TownPlayerAction::ikadaR + TownPlayerAction::getDownL * 2;
            if (TownActionCalculate::checkGetOnShipAndIkada(position_, ikadaPosition_, dirIdx_, len) || unk_dqv_30 == 1) {
                target = ikadaPosition_;
                gMoveToTarget.setAction(position_, target, TownPlayerAction::getOnOffSpeed, 1, 1, ACTION_TYPE_IKADA);
                moveMode_ = GET_ON_IKADA;
                TownPlayerManager::getSingleton()->setRemote(1);
                TownDamageFloor::getSingleton()->clear();
                ret = ACTION_TYPE_IKADA;
            }
        }
    }
    return ret;
}

#if 0  // not in DQV: TownPlayerManager keeps the action
THUMB TownIkadaAction2* TownIkadaAction2::getSingleton()
{
    static TownIkadaAction2 townIkadaAction;
    return &townIkadaAction;
}
#endif

THUMB void TownIkadaAction2::ikadaMove()
{
    dss::Fix32Vector3 out;
    dss::Fix32Vector3 nowPos;
    dss::Fix32Vector3 nextPos;
    ikadaPosition_ = position_;
    nowPos = ikadaPosition_;
    TownActionCalculate::normalMove(ikadaPosition_, dirIdx_, TownPlayerAction::shipSpeed);
    nextPos = ikadaPosition_;
    nowPos.vy += TownPlayerAction::collR;
    nextPos.vy += TownPlayerAction::collR;
    TownStageManager::getSingleton()->boxCompute(nowPos, nextPos, TownPlayerAction::ikadaR, &out);
    nextPos = out;
    nextPos.vy = nowPos.vy - TownPlayerAction::collR;
    nowPos.vy = nowPos.vy - TownPlayerAction::collR;
    ikadaPosition_ = nextPos;
    position_ = nextPos;
    if (nowPos.vx != nextPos.vx || nowPos.vz != nextPos.vz) {
        ctrSurfacePoly_ = -1;
        ctrSurfaceId_ = -1;
    }
    TownStageManager::getSingleton()->setPosByObjectID(ikadaObjectId_, ikadaPosition_);
    TownDamageFloor::getSingleton()->checkDamageFloor(nowPos, nextPos);
}

THUMB void TownIkadaAction2::setIkadaDataByScript(int mapNo, dss::Fix32Vector3& pos)
{
    g_cmnPartyInfo.unkfunc_dqv_02015430(mapNo, &pos);
    if (mapNo == data_0209d6cc.mapNo_) {
        ikadaPosition_ = pos;
        ikadaObjectId_ = TownStageManager::getSingleton()->getObjectIDfromMapUid(0x1ea);
        TownStageManager::getSingleton()->setPosByObjectID(ikadaObjectId_, ikadaPosition_);
    } else {
        TownStageManager::getSingleton()->eraseObject(0x1ea, 1);
        ikadaObjectId_ = -1;
    }
}

THUMB void TownIkadaAction2::setIkadaPosition(dss::Fix32Vector3& pos)
{
    TownStageManager::getSingleton()->setPosByObjectID(ikadaObjectId_, pos);
    ikadaPosition_ = pos;
}

#if 0  // not in DQV: never used, its linker removed it
THUMB bool TownIkadaAction2::checkIkadaTalk(bool flag)
{
    return TownActionCalculate::checkIkadaTalk(position_, dirIdx_, ctrSurfaceId_, ctrSurfacePoly_, flag);
}
#endif
