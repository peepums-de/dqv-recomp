// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownCamera.cpp, changed to DQV's
// DQV splits execute into steps, counts the frames since the angle changed
// (execute, not draw), works the distance change out from its start, sets
// the camera's direction when the point of view or the distance moves, and
// can follow a point kept within a box (remote 7). rotateL/R tell whether
// the angle changed and only turn the camera when CommonPartyInfo allows it.
#pragma ipa file

#include "ov000/town/TownCamera.hpp"
#include "main/dss/Display.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "main/object/DSSAObject.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/dss/DssMath.hpp"
#include "main/dss/Matrix43.hpp"

inline bool isEven() { return (getDisplayFrame() & 1) == 0; }
static const float TOWN_CAMERA_DISTANCE = 39.55f;
static const dss::Fix32Vector3 position(0, 0, 0);
static dss::Vector3<short> default_angle(-8556, 0, 0);
static dss::Fix32 distance(TOWN_CAMERA_DISTANCE);
static dss::Fix32 offset(2L);
static short cameraDirOffset = 1456;
static short cameraFov = 10;

THUMB TownCamera::TownCamera()
{
}

THUMB TownCamera::~TownCamera()
{
}

THUMB TownCamera* TownCamera::getSingleton()
{
    static TownCamera m_singleton;
    return &m_singleton;
}

THUMB void TownCamera::initialize()
{
    camera_.m_camera0.setup();
    camera_.m_camera1.setup();
    camera_.setTarget(position, 0);
    camera_.setDistance(distance);
    camera_.setRotXYZ(default_angle);
    camera_.setOffset(offset);
    camera_.m_dirOffset = cameraDirOffset;
    camera_.m_cameraNo = 1;
    camera_.unk_d0 = 0;
    camera_.unk_d4 = 0;
    short fov = cameraFov;
    camera_.m_camera0.setFOV2(fov);
    camera_.m_camera1.setFOV2(fov);
    dss::Fix32 scaleW;
    scaleW.value = 0x100;
    camera_.setScaleW(scaleW);
    restore();
    cameraLock_ = 0;
    remote_ = 0;
    saveFlag_ = 0;
    distance_ = distance;
    camera_.m_pursue = 1;
    povLock_ = 0;
    counter_ = 0;
    isPovMove_ = 0;
    unk_27c = 0;
    effect_ = 0;
    changeDefaultAngleFlag_ = 0;
    changeDefaultAngle_.vx = default_angle.vx;
    changeDefaultAngle_.vy = default_angle.vy;
    changeDefaultAngle_.vz = default_angle.vz;
    povOffset_.set(0, 0, 0);
    notEqualPreAngle_ = 1;
}

THUMB void TownCamera::terminate()
{
    if (changeDefaultAngleFlag_ == 1) {
        dss::Vector3short angle;
        angle.vx = default_angle.vx;
        angle.vy = default_angle.vy;
        angle.vz = default_angle.vz;
        angle.vy = camera_.m_camera0.getAngle().vy;
        camera_.m_camera0.setAngle(angle);
    }
    if (unk_27c == 1 || data_0209d6cc.mapNo_ == 999) {
        camera_.m_camera0.setAngle(default_angle);
    }
    store();
}

THUMB void TownCamera::execute()
{
    if (cameraLock_ == 0) {
        camera_.m_camera0.setTarget(g_cmnPartyInfo.position_);
        saveFlag_ = 0;
    } else {
        executeRemoteTarget();
        executeAngleChange();
        executeDistanceChange();
        executeShake();
        executePointOfView();
        executeRemoteEnd();
        notEqualPreAngle_ = 0;
    }
    if (preAngle_.vy != camera_.m_camera0.getAngle().vy || preAngle_.vx != camera_.m_camera0.getAngle().vx ||
        preAngle_.vz != camera_.m_camera0.getAngle().vz) {
        notEqualPreAngle_ = 1;
    }
    if (notEqualPreAngle_ > 2) {
        BillboardCharacter::changeAngle_ = 0;
    } else {
        BillboardCharacter::changeAngle_ = 1;
    }
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    short y = now->vy;
    short z = now->vz;
    preAngle_.set(now->vx, y, z);
    notEqualPreAngle_++;
}

THUMB void TownCamera::executeRemoteTarget()
{
    switch (remote_) {
    case 0:
        break;
    case 6:
        camera_.m_camera0.setTarget(g_cmnPartyInfo.position_);
        break;
    case 5:
        camera_.m_camera0.setTarget(TownCharacterManager::getSingleton()->getPosition(targetChara_));
        break;
    case 7:
        clampFollowPos();
        camera_.m_camera0.setTarget(followPos_);
        break;
    default:
        dss::Fix32Vector3 pos = camera_.m_camera0.getTarget();
        cameraMove_.execMove(pos);
        camera_.m_camera0.setTarget(pos);
        cameraMove_.moveUpdate();
        break;
    }
}

THUMB void TownCamera::executeAngleChange()
{
    if (changeAngle_ == 1) {
        dss::Vector3<short>& now = camera_.m_camera0.getAngle();
        dss::Vector3<short> angle(now.vx, now.vy, now.vz);
        cameraMove_.execRot(angle);
        camera_.m_camera0.setAngle(angle);
        if (cameraMove_.rotUpdate() == 1) {
            changeAngle_ = 0;
        }
        notEqualPreAngle_ = 1;
    }
}

THUMB void TownCamera::executeDistanceChange()
{
    if (changeDistance_ == 1) {
        if (counter_ > frame_) {
            changeDistance_ = 0;
        }
        if (counter_ < frame_) {
            distance_ = startDistance_ + addDistance_ * counter_ / frame_;
            camera_.m_camera0.setDistance(distance_);
        } else {
            camera_.m_camera0.setDistance(endDistance_);
        }
        counter_++;
    }
}

THUMB void TownCamera::executeShake()
{
    if (effect_ == 1) {
        if (cameraLock_ == 0 || remote_ == 5 || remote_ == 6) {
            effecter_.setMoveLock(1);
        } else {
            effecter_.setMoveLock(0);
        }
        dss::Fix32Vector3 effpos = camera_.m_camera0.getTarget();
        effecter_.execMove(effpos);
        camera_.m_camera0.setTarget(effpos);
        if (effecter_.moveUpdate()) {
            effect_ = 0;
        }
    }
}

THUMB void TownCamera::executePointOfView()
{
    if (povLock_ == 1) {
        dss::Fix32Vector3 povPos = camera_.m_camera0.getPosition();
        switch (remote_) {
        case 5:
        case 6:
            dss::Fix32Vector3 target = camera_.m_camera0.getTarget();
            dss::Vector3short* now = &camera_.m_camera0.getAngle();
            dss::Vector3short angle;
            angle.vx = now->vx;
            angle.vy = now->vy;
            angle.vz = now->vz;
            calculatePursue(angle, povPos, target);
            povPos += povOffset_;
            break;
        }
        if (isPovMove_ == 1) {
            dss::Fix32Vector3 oldPovPos = povPos;
            povMove_.execMove(povPos);
            povOffset_ += povPos - oldPovPos;
            if (povMove_.moveUpdate() == 1) {
                isPovMove_ = 0;
            }
        }
        camera_.m_camera0.setPosition(povPos);
        dss::Fix32Vector3& dir = camera_.m_camera0.getDirection();
        dir = camera_.m_camera0.getTarget() - camera_.m_camera0.getPosition();
        camera_.m_camera0.setDistance(dir.length());
        dir.normalize();
    }
}

THUMB void TownCamera::executeRemoteEnd()
{
    if (remote_ != 0 && cameraMove_.isEnd() == 1) {
        switch (remote_) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        default:
            remote_ = 0;
            break;
        }
    }
}

THUMB void TownCamera::draw()
{
    int a = TownStageManager::getSingleton()->stage_.m_fld.m_camera_no[0];
    int b = TownStageManager::getSingleton()->stage_.m_fld.m_camera_no[1];
    if (a == 0 && b == 0) {
        camera_.applyCamera();
        if (getDisplayFrame() & 1) {
            ((getDisplayFrame() & 1) == 0 ? &camera_.m_camera0 : &camera_.m_camera1)->calcViewDir();
        } else {
            ((getDisplayFrame() & 1) == 0 ? &camera_.m_camera0 : &camera_.m_camera1)->calcViewDir();
        }
    } else {
        dss::Camera* cam = (getDisplayFrame() & 1) == 0 ? &camera_.m_camera0 : &camera_.m_camera1;
        int no = getDisplayFrame() & 1;
        cam->m_pos.vx.value = TownStageManager::getSingleton()->GetCameraCentFX32(no).x;
        cam->m_pos.vy.value = TownStageManager::getSingleton()->GetCameraCentFX32(no).y;
        cam->m_pos.vz.value = TownStageManager::getSingleton()->GetCameraCentFX32(no).z;
        cam->m_up.vx.value = TownStageManager::getSingleton()->stage_.m_fld.m_x32_camera_vec[no].x;
        cam->m_up.vy.value = TownStageManager::getSingleton()->stage_.m_fld.m_x32_camera_vec[no].y;
        cam->m_up.vz.value = TownStageManager::getSingleton()->stage_.m_fld.m_x32_camera_vec[no].z;
        cam->m_target_pos.vx.value = TownStageManager::getSingleton()->stage_.m_fld.m_x32_camera_tag[no].x;
        cam->m_target_pos.vy.value = TownStageManager::getSingleton()->stage_.m_fld.m_x32_camera_tag[no].y;
        cam->m_target_pos.vz.value = TownStageManager::getSingleton()->stage_.m_fld.m_x32_camera_tag[no].z;
        camera_.applyG3d();
        BillboardCharacter::setCamera(!isEven() ? &camera_.m_camera0 : &camera_.m_camera1);
    }
    DSSAObjectWithCamera::camera_ = !isEven() ? &camera_.m_camera0 : &camera_.m_camera1;

    flagRotateL = 0;
    flagRotateR = 0;
}

THUMB bool TownCamera::setAngleNorth(short& retAngle)
{
    bool ret = false;
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    dss::Vector3short target;
    target.vx = now->vx;
    target.vy = now->vy;
    target.vz = now->vz;
    short ry = target.vy;
    short dy = ry > 0 ? -0x200 : 0x200;
    if (ry < 0x200 && ry > -0x200) {
        dy = 0;
        target.vy = 0;
        camera_.setRotXYZ(target);
        ret = true;
    } else {
        target.vy += dy;
        camera_.setRotXYZ(target);
    }
    retAngle = dy;
    return ret;
}

THUMB bool TownCamera::rotateL()
{
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    dss::Vector3short angle;
    angle.vx = now->vx;
    angle.vy = now->vy;
    angle.vz = now->vz;
    short old = angle.vy;
    angle.vy += 0x100;
    if (limitL == dss::Fix32(-1L)) {
        if (g_cmnPartyInfo.unk_11c == 1) {
            angle.vy = 0;
        }
    } else if (limitL != dss::Fix32(0L)) {
        if (g_cmnPartyInfo.unk_11c == 1) {
            angle.vy = dss::clamp<int>(angle.vy, -degreeToAngle(limitR), degreeToAngle(limitL));
        }
    }
    if (angle.vy == 0) {
        flagRotateL = false;
    } else {
        flagRotateL = true;
    }
    camera_.setRotXYZ(angle);
    if (old == angle.vy) {
        return false;
    }
    return true;
}

THUMB bool TownCamera::rotateR()
{
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    dss::Vector3short angle;
    angle.vx = now->vx;
    angle.vy = now->vy;
    angle.vz = now->vz;
    short old = angle.vy;
    angle.vy -= 0x100;
    if (limitR == dss::Fix32(-1L)) {
        if (g_cmnPartyInfo.unk_11c == 1) {
            angle.vy = 0;
        }
    } else if (limitR != dss::Fix32(0L)) {
        if (g_cmnPartyInfo.unk_11c == 1) {
            angle.vy = dss::clamp<int>(angle.vy, -degreeToAngle(limitR), degreeToAngle(limitL));
        }
    }
    if (angle.vy == 0) {
        flagRotateR = false;
    } else {
        flagRotateR = true;
    }
    camera_.setRotXYZ(angle);
    if (old == angle.vy) {
        return false;
    }
    return true;
}

THUMB void TownCamera::setLimitL(dss::Fix32 left)
{
    limitL = left;
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    dss::Vector3short angle;
    angle.vx = now->vx;
    angle.vy = now->vy;
    angle.vz = now->vz;
    if (limitL != dss::Fix32(0L)) {
        if (limitL == dss::Fix32(-1L)) {
            camera_.setRotXYZ(changeDefaultAngle_);
            return;
        }
        if (angle.vy > (short)degreeToAngle(limitL)) {
            angle.vy = degreeToAngle(limitL);
        }
        camera_.setRotXYZ(angle);
    }
}

THUMB void TownCamera::setLimitR(dss::Fix32 right)
{
    limitR = right;
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    dss::Vector3short angle;
    angle.vx = now->vx;
    angle.vy = now->vy;
    angle.vz = now->vz;
    if (limitR != dss::Fix32(0L)) {
        if (limitR == dss::Fix32(-1L)) {
            camera_.setRotXYZ(changeDefaultAngle_);
            return;
        }
        if (angle.vy < (short)-degreeToAngle(limitR)) {
            angle.vy = -degreeToAngle(limitR);
        }
        camera_.setRotXYZ(angle);
    }
}

THUMB void TownCamera::resetAngle()
{
    notEqualPreAngle_ = 1;
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    short y = now->vy;
    short z = now->vz;
    preAngle_.set(now->vx, y, z);
    now = &camera_.m_camera0.getAngle();
    dss::Vector3short angle;
    angle.vx = now->vx;
    angle.vy = now->vy;
    angle.vz = now->vz;
    angle.vy = 0;
    camera_.setRotXYZ(angle);
}

THUMB void TownCamera::restore()
{
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    short y = now->vy;
    short z = now->vz;
    preAngle_.set(now->vx, y, z);
    dss::Vector3short* pop = data_020d4478.popCameraAngle();
    dss::Vector3short angle;
    angle.vx = pop->vx;
    angle.vy = pop->vy;
    angle.vz = pop->vz;
    if (angle.vx == 0 && angle.vy == 0 && angle.vz == 0) {
        return;
    }
    camera_.setRotXYZ(angle);
}

THUMB void TownCamera::store()
{
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    dss::Vector3short angle;
    angle.vx = now->vx;
    angle.vy = now->vy;
    angle.vz = now->vz;
    data_020d4478.pushCameraAngle(angle);
}

THUMB void TownCamera::setMoveTo(dss::Fix32Vector3& target, int frame, bool absFlag)
{
    dss::Fix32Vector3 pos = camera_.m_camera0.getTarget();
    dss::Fix32Vector3 to;
    to = absFlag ? target : target + pos;
    cameraMove_.setActionMove(pos, to);
    if (frame) {
        cameraMove_.setMoveFrame(frame);
    }
    if (saveFlag_ == 0) {
        savePos_ = pos;
        dss::Vector3short* now = &camera_.m_camera0.getAngle();
        saveAngle_.vx = now->vx;
        saveAngle_.vy = now->vy;
        saveAngle_.vz = now->vz;
    }
    remote_ = 1;
    cameraLock_ = 1;
    saveFlag_ = 1;
}

THUMB void TownCamera::setRotTo(dss::Vector3<short>& angle, int frame, bool absFlag)
{
    if (frame == 0 && absFlag == true) {
        camera_.setRotXYZ(angle);
        return;
    }
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angleNow(now.vx, now.vy, now.vz);
    if (!absFlag) {
        angle.vx += angleNow.vx;
        angle.vy += angleNow.vy;
        angle.vz += angleNow.vz;
    }
    cameraMove_.setActionRot(angleNow, angle);
    cameraMove_.setRotFrame(frame, 0);
    if (absFlag == true && angleNow.vx == angle.vx && angleNow.vz == angle.vz && frame != 0 &&
        status::BaseActionStatus::abs(cameraMove_.getRotStep().vy) < 100) {
        cameraMove_.setRotSpeedY(100);
    }
    if (saveFlag_ == 0) {
        savePos_ = camera_.m_camera0.getTarget();
        saveAngle_.vx = angleNow.vx;
        saveAngle_.vy = angleNow.vy;
        saveAngle_.vz = angleNow.vz;
    }
    saveFlag_ = 1;
    changeAngle_ = 1;
}

THUMB void TownCamera::resetCameraMove(int frame)
{
    dss::Fix32Vector3 pos = camera_.m_camera0.getTarget();
    dss::Fix32Vector3 target = TownPlayerManager::getSingleton()->getPosition();
    if (absInt((pos - target).lengthsq().value) > 100) {
        cameraMove_.setActionMove(pos, target);
        cameraMove_.setMoveFrame(frame);
    } else {
        camera_.m_camera0.setTarget(target);
    }
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angleNow(now.vx, now.vy, now.vz);
    dss::Vector3<short> angle(0, 0, 0);    // unused, as in DQIV (its literal temps stay in .data)
    if (changeDefaultAngleFlag_ == 0) {
        cameraMove_.setActionRot(angleNow, default_angle);
        cameraMove_.setRotFrame(frame, 0);
        if (angleNow.vx == default_angle.vx && angleNow.vz == default_angle.vz && frame != 0 &&
            status::BaseActionStatus::abs(cameraMove_.getRotStep().vy) < 100) {
            cameraMove_.setRotSpeedY(100);
        }
    } else {
        cameraMove_.setActionRot(angleNow, changeDefaultAngle_);
        cameraMove_.setRotFrame(frame, 0);
        if (angleNow.vx == changeDefaultAngle_.vx && angleNow.vz == changeDefaultAngle_.vz && frame != 0 &&
            status::BaseActionStatus::abs(cameraMove_.getRotStep().vy) < 100) {
            cameraMove_.setRotSpeedY(100);
        }
    }
    resetDistance(frame);
    remote_ = 4;
    cameraLock_ = 1;
    changeAngle_ = 1;
}

THUMB void TownCamera::setShake(int type, int count)
{
    dss::Fix32Vector3 targetPos = camera_.m_camera0.getTarget();
    dss::Fix32Vector3 startPos = targetPos;
    int endframe = count << 3;
    dss::Fix32 len;
    len.value = 0x3e8;
    switch (type) {
    case 0: {
        dss::Fix32Vector3 vec;
        TownActionCalculate::getDirByIdx((short)(camera_.m_camera0.getAngle().vy + 0x4000), vec);
        targetPos += vec * len;
        effecter_.setRandomShake(startPos, targetPos, count);
        break;
    }
    case 3:
        targetPos.vy.value += 0x1f4;
        effecter_.setVibMotion(startPos, targetPos, 0xf, endframe - 0xf, endframe);
        break;
    case 1:
        targetPos.vy.value += 0x3e8;
        effecter_.setVibMotion(startPos, targetPos, 0xf, endframe - 0xf, endframe);
        break;
    case 2:
        targetPos.vy.value += 0x7d0;
        effecter_.setVibMotion(startPos, targetPos, 0xf, endframe - 0xf, endframe);
        break;
    }
    effect_ = 1;
}

THUMB void TownCamera::setChangeDistance(int frame, dss::Fix32 distance)
{
    if (frame == 0) {
        camera_.setDistance(distance);
        return;
    }
    counter_ = 0;
    frame_ = frame;
    endDistance_ = distance;
    changeDistance_ = 1;
    distance_ = (camera_.m_camera0.getTarget() - camera_.m_camera0.getPosition()).length();
    camera_.m_camera0.setDistance(distance_);
    dss::Fix32Vector3& dir = camera_.m_camera0.getDirection();
    dir = camera_.m_camera0.getTarget() - camera_.m_camera0.getPosition();
    dir.normalize();
    addDistance_ = endDistance_ - distance_;
    startDistance_ = distance_;
}

THUMB void TownCamera::resetDistance(int frame)
{
    if (frame == 0) {
        camera_.setDistance(::distance);
        return;
    }
    counter_ = 0;
    endDistance_ = ::distance;
    distance_ = (camera_.m_camera0.getTarget() - camera_.m_camera0.getPosition()).lengthsq();
    if (absInt((distance_ - ::distance * ::distance).value) <= 0x1000) {
        camera_.setDistance(::distance);
        return;
    }
    distance_ = distance_.sqrt();
    frame_ = frame;
    changeDistance_ = 1;
    camera_.setDistance(distance_);
    dss::Fix32Vector3& dir = camera_.m_camera0.getDirection();
    dir = camera_.m_camera0.getTarget() - camera_.m_camera0.getPosition();
    dir.normalize();
    addDistance_ = endDistance_ - distance_;
    startDistance_ = distance_;
}

THUMB bool TownCamera::isEndChangeDistance()
{
    return changeDistance_ == 0;
}

THUMB void TownCamera::setPovMove(dss::Fix32Vector3 target, int frame, int flag)
{
    dss::Fix32Vector3 start = camera_.m_camera0.getPosition();
    if (flag) {
        target += start;
    }
    povMove_.setAddMove(start, target, frame);
    isPovMove_ = 1;
    povLock_ = 1;
}

THUMB void TownCamera::calculatePursue(dss::Vector3short& angle, dss::Fix32Vector3& pos, dss::Fix32Vector3& target)
{
    dss::Matrix43 rotX;
    dss::Matrix43 rotY;
    dss::Fix32Vector3& vec = camera_.m_camera0.getDirection();
    rotX.unkfunc_02088698(angle.vx);
    rotY.unkfunc_020886d0(angle.vy);
    vec.setFix32(0, 0, 1);
    vec *= camera_.m_camera0.getDistance();
    vec = rotX * vec;
    vec = rotY * vec;
    pos = target + vec;
    vec *= -1;
}

THUMB void TownCamera::setTargetPlayer(int flag)
{
    if (flag == true) {
        remote_ = 6;
        cameraLock_ = 1;
    } else {
        remote_ = 0;
    }
}

THUMB void TownCamera::setMoveTargetPlayer(int frame)
{
    dss::Fix32Vector3 target = TownPlayerManager::getSingleton()->getPosition();
    setMoveTo(target, frame, true);
}

THUMB void TownCamera::setMoveTragetChara(int index)
{
    cameraLock_ = 1;
    remote_ = 5;
    targetChara_ = index;
}

THUMB void TownCamera::setCameraLock(int flag)
{
    if (!flag) {
        remote_ = 0;
    }
    cameraLock_ = flag;
}

THUMB void TownCamera::calcDistanceAngle()
{
    dss::Fix32 len = (camera_.m_camera0.getPosition() - camera_.m_camera0.getTarget()).length();
    camera_.m_camera0.setDistance(len);
    dss::Vector3<short> angle;
    dss::Fix32Vector3 dir = camera_.m_camera0.getTarget() - camera_.m_camera0.getPosition();
    dss::Vector3short* now = &camera_.m_camera0.getAngle();
    angle.vx = now->vx;
    angle.vy = now->vy;
    angle.vz = now->vz;
    dss::Fix32Vector3 vec;
    vec = dir * -1;
    if (vec.vz > dss::Fix32(0L)) {
        TownActionCalculate::getIdxByVec(angle.vy, vec);
    } else if (vec.vx < dss::Fix32(0L)) {
        vec.vz *= -1;
        vec.vx *= -1;
        TownActionCalculate::getIdxByVec(angle.vy, vec);
        angle.vy += 0x8000;
    } else {
        TownActionCalculate::getIdxByVec(angle.vy, vec);
    }
    vec.vy = 0L;
    vec.vz = vec.length() * (dir.vz > dss::Fix32(0L) ? -1 : 1);
    vec.vx = dir.vy * -1;
    if (vec.vz >= dss::Fix32(0L)) {
        TownActionCalculate::getIdxByVec(angle.vx, vec);
        angle.vx *= -1;
    } else if (vec.vx < dss::Fix32(0L)) {
        vec.vz *= -1;
        TownActionCalculate::getIdxByVec(angle.vx, vec);
    } else {
        vec.vz *= -1;
        TownActionCalculate::getIdxByVec(angle.vx, vec);
        angle.vx *= -1;
    }
    camera_.m_camera0.setAngle(angle);
    camera_.m_camera0.getDirection() = dir;
}

THUMB void TownCamera::setLockPov(int flag)
{
    povLock_ = flag;
    camera_.m_pursue = !flag;
    povOffset_.set(0, 0, 0);
    if (flag) {
        return;
    }
    calcDistanceAngle();
}

THUMB void TownCamera::setDefaultAngle(dss::Vector3<short>& angle)
{
    dss::Vector3short newAngle;
    newAngle.vx = angle.vx;
    newAngle.vy = angle.vy;
    newAngle.vz = angle.vz;
    if (newAngle.vy == 0) {
        newAngle.vy = camera_.m_camera0.getAngle().vy;
    }
    camera_.m_camera0.setAngle(newAngle);
    changeDefaultAngle_.vx = angle.vx;
    changeDefaultAngle_.vy = angle.vy;
    changeDefaultAngle_.vz = angle.vz;
    changeDefaultAngleFlag_ = 1;
}

THUMB void TownCamera::clampFollowPos()
{
    if (followPos_.vx > followMax_.vx) {
        followPos_.vx = followMax_.vx;
    } else if (followPos_.vx < followMin_.vx) {
        followPos_.vx = followMin_.vx;
    }
    if (followPos_.vz > followMax_.vz) {
        followPos_.vz = followMax_.vz;
    } else if (followPos_.vz < followMin_.vz) {
        followPos_.vz = followMin_.vz;
    }
}

THUMB void TownCamera::setFollowBox(dss::Fix32Vector3& min, dss::Fix32Vector3& max)
{
    followMin_ = min;
    followMax_ = max;
}

THUMB void TownCamera::setFollowRemote(int flag)
{
    if (flag == 1) {
        cameraLock_ = 1;
        remote_ = 7;
    } else {
        remote_ = 0;
        cameraLock_ = 0;
    }
}
