// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownFallAction.cpp, changed to DQV's
#pragma ipa file
#include "main/sound/SoundManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownActionMoveToTarget.hpp"
#include "ov000/town/TownActionWalk.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/status/StageStatus.hpp"
#include "main/sound/Sound.hpp"

const dss::Fix32 TownFallAction::fallStartFix(0x2000);
const dss::Fix32 TownFallAction::fallSpeed(0x225);

THUMB int TownFallAction::setup()
{
    int ret = -1;
    dss::Fix32 height;
    data_020a10f8.checkExtraTownPos(&position_, &dirIdx_);
    dss::Fix32Vector3 pos;
    pos = position_;
    partyMove_ = 0;
    sePlay_ = 0;
    count_ = 0;
    if (data_020d4478.getFallFlag() == 1) {
        cameraPos_ = position_;
        cameraPos_ = TownStageManager::getSingleton()->compute(cameraPos_, cameraPos_, TownPlayerAction::collR, TownPlayerAction::collR, TownPlayerAction::townCharaPreR, height);
        cameraPos_.vy += height - TownPlayerAction::fixR;
        TownCamera::getSingleton()->camera_.m_camera0.setTarget(cameraPos_);
        pos.vy += fallStartFix;
        position_ = pos;
        gMoveToTarget.setAction(pos, cameraPos_, fallSpeed, 1, 0, 0);
        TownCamera::getSingleton()->setCameraLock(true);
        TownPlayerManager::getSingleton()->setRemote(1);
        TownPlayerManager::getSingleton()->shadowSet_ = 1;
        TownPlayerManager::getSingleton()->partyDraw_.setAnimation(0);
        sePlay_ = 1;
        fallType_ = FALL_START;
        ret = ACTION_TYPE_FALL;
    } else {
        pos.vy += TownPlayerAction::collR;
        pos = TownStageManager::getSingleton()->compute(pos, pos, TownPlayerAction::collR, TownPlayerAction::changePreR, TownPlayerAction::changePreR, height);
        if (!(height < TownPlayerAction::fallH * -3 && unkfunc_dqv_0214baa8()->unkfunc_dqv_0214c584() == 0
              && TownStageManager::getSingleton()->coll_.m_floorPolygonNo != -1
              && TownStageManager::getSingleton()->getHitSurfaceIdByType(6) == -1)) {
            pos.vy += height - TownPlayerAction::collR;
            if (TownStageManager::getSingleton()->getHitSurfaceIdByType(6) == -1) {
                position_ = pos;
            }
        }
    }
    g_cmnPartyInfo.startPos_ = pos;
    data_020d4478.setFallFlag(0);
    return ret;
}

THUMB void TownFallAction::execute()
{
    moveMode_ = 1;
    dss::Fix32 height;
    dss::Fix32Vector3 pos;
    if (fallType_ == FALL_START) {
        if (count_ > 8) {
            gMoveToTarget.execute();
        }
        count_++;
        pos = position_;
        pos.vy += TownPlayerAction::fixR;
        TownStageManager::getSingleton()->compute(pos, pos, TownPlayerAction::collR, TownPlayerAction::collR, TownPlayerAction::collR * 2, height);
        if (TownStageManager::getSingleton()->getHitSurfaceIdByType(11) != -1) {
            setCollFall();
            count_ = 5;
        }
    } else {
        count_++;
        if (count_ == 1) {
            setFixXZ();
        }
        if (count_ < 4) {
            position_ += vecXZ_;
            return;
        }
        if (count_ == 4) {
            if (sePlay_ == 1) {
                SoundManager::playSe(0x138, 0);
            }
            return;
        }
        pos = position_;
        pos.vy += TownPlayerAction::fixR;
        TownStageManager::getSingleton()->compute(pos, pos, TownPlayerAction::collR, TownPlayerAction::collR, TownPlayerAction::collR * 2, height);
        int surface = TownStageManager::getSingleton()->getHitSurfaceIdByType(0);
        if (surface == -1 || height < fallSpeed * -1) {
            position_.vy -= fallSpeed;
        } else {
            position_.vy += height;
            if (partyMove_ == 0) {
                TownPlayerManager::getSingleton()->unkVirtual_1c();
                partyMove_ = 1;
            } else if (TownPlayerManager::getSingleton()->unkVirtual_20() == 0) {
                moveMode_ = 0;
                if (surface != -1) {
                    data_020d4478.setFallFlag(0);
                }
            }
        }
    }
    if (unkfunc_dqv_0214baa8()->unkfunc_dqv_0214c5a4() == 1) {
        data_020de37c.unk_20--;
    }
}

THUMB int TownFallAction::update()
{
    int ret = -1;
    if (fallType_ == FALL_START) {
        if (gMoveToTarget.update() != -1) {
            dss::Fix32Vector3 pos;
            dss::Fix32 height;
            TownCamera::getSingleton()->setCameraLock(false);
            data_020d4478.setFallFlag(0);
            ret = ACTION_TYPE_WALK;
            TownPlayerManager::getSingleton()->setRemote(0);
            TownPlayerManager::getSingleton()->shadowSet_ = 0;
            TownPlayerManager::getSingleton()->mapChangeSE_ = 1;
            TownPlayerManager::getSingleton()->partyDraw_.setAnimation(1);
        }
    } else if (moveMode_ == 0) {
        TownCamera::getSingleton()->setCameraLock(false);
        TownPlayerManager::getSingleton()->setRemote(0);
        TownPlayerManager::getSingleton()->shadowSet_ = 0;
        TownPlayerManager::getSingleton()->mapChangeSE_ = 1;
        TownPlayerManager::getSingleton()->partyDraw_.setAnimation(1);
        ret = ACTION_TYPE_WALK;
    }
    if (TownStageManager::getSingleton()->getExitIndex() != -1) {
        data_020d4478.setFallFlag(1);
    }
    return ret;
}

THUMB int TownFallAction::startCheck()
{
    int ret = -1;
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0xb) != -1 && TownStageManager::getSingleton()->getHitSurfaceIdByType(0) == -1) {
        setCollFall();
        ret = ACTION_TYPE_FALL;
    }
    return ret;
}

THUMB void TownFallAction::setCollFall()
{
    partyMove_ = 0;
    moveMode_ = 1;
    fallType_ = FALL_COLL;
    data_020d4478.setFallFlag(1);
    TownPlayerManager::getSingleton()->unkVirtual_1c();
    TownPlayerManager::getSingleton()->shadowSet_ = 1;
    TownPlayerManager::getSingleton()->setRemote(1);
    TownPlayerManager::getSingleton()->mapChangeSE_ = 0;
    TownPlayerManager::getSingleton()->partyDraw_.setAnimation(0);
    count_ = 0;
    sePlay_ = 1;
}

THUMB void TownFallAction::setFixXZ()
{
    static const dss::Fix32 searchLen(0xccd);
    static const dss::Fix32 sideLen(0x59a);
    dss::Fix32Vector3 dir;
    dss::Fix32Vector3 side;
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 out;
    TownActionCalculate::getDirByIdx(dirIdx_, dir);
    TownActionCalculate::getDirByIdx(dirIdx_ + 0x4000, side);
    position_ += dir * TownPlayerAction::walkSpeed;
    pos = position_ + (dir * TownPlayerAction::walkSpeed) * 6;
    int poly;
    if (TownStageManager::getSingleton()->checkCrossNumEraseSurface(position_, pos, 0x10000, 1, poly)) {
        vecXZ_.set(0, 0, 0);
    } else {
        vecXZ_ = dir * TownPlayerAction::walkSpeed / 2;
    }
    pos = position_ + side * sideLen;
    pos.vy += TownPlayerAction::collR;
    int surface = TownStageManager::getSingleton()->getHitSurfaceIdByType(0);
    TownStageManager::getSingleton()->coll_.m_surfaceType[0] = -1;
    TownStageManager::getSingleton()->searchFloorSurface(pos, TownPlayerAction::collR, searchLen, out);
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0) == 0) {
        vecXZ_ -= side * TownPlayerAction::walkSpeed;
    }
    TownStageManager::getSingleton()->coll_.m_surfaceType[0] = -1;
    TownStageManager::getSingleton()->coll_.m_surfaceType[0] = -1;
    pos = position_ - side * sideLen;
    pos.vy += TownPlayerAction::collR;
    TownStageManager::getSingleton()->searchFloorSurface(pos, TownPlayerAction::collR, searchLen, out);
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0) == 0) {
        vecXZ_ += side * TownPlayerAction::walkSpeed;
    }
    TownStageManager::getSingleton()->coll_.m_surfaceType[0] = surface;
}

THUMB void TownFallAction::exitFall()
{
    TownCamera::getSingleton()->setCameraLock(true);
    position_.vy -= fallSpeed;
}
