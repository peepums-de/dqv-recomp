// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/ActionBase.cpp, changed to DQV's
// (Thumb; MoveBase's move, rotate and lock flags are bits of flags_; a simple move
// interpolates between its ends unless flag 0x40 asks for DQIV's steps; a simple
// rotation interpolates too, and setRot no longer divides; setSimpleRot keeps the
// whole turn; a seventh move kind that only counts; BaseActionStatus::abs is here)
#pragma ipa file
#include "main/cmn/ActionBase.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/status/BaseActionStatus.hpp"

dss::Fix32Vector3& cmn::ActionBase::position_ = g_cmnPartyInfo.position_;
short& cmn::ActionBase::dirIdx_ = g_cmnPartyInfo.getDirIdx2();
const dss::Fix32 cmn::MoveBase::grav(0x29);

THUMB void cmn::MoveBase::setup()
{
    endMoveFrame_ = 0;
    endRotFrame_ = 0;
    moveCounter_ = 0;
    rotCounter_ = 0;
    flags_ = 0;
    moveType_ = 0;
}

THUMB void cmn::MoveBase::execMove(dss::Fix32Vector3& pos)
{
    switch (moveType_) {
    case 1:
        simpleMove(pos);
        break;
    case 2:
        moveVibMotion(pos);
        break;
    case 3:
        shakeExecute(pos);
        break;
    case 4:
        jumpExecute(pos);
        break;
    case 5:
        moveAddExecute(pos);
        break;
    case 6:
        dirMoveExec(pos);
        break;
    case 7:
        countExecute(pos);
        break;
    }
}

THUMB void cmn::MoveBase::execRot(dss::Vector3<short>& rot)
{
    simpleRot(rot);
}

THUMB int cmn::MoveBase::moveUpdate()
{
    switch (moveType_) {
    case 1:
        return simpleMoveUpdate();
    case 2:
        return updateVibMotion();
    case 3:
        return updateShake();
    case 4:
        return updateJump();
    case 5:
        return updateMoveAdd();
    case 6:
        return updateDirMove();
    case 7:
        return updateCount();
    }
    return 0;
}

THUMB int cmn::MoveBase::rotUpdate()
{
    return simpleRotUpdata();
}

THUMB bool cmn::MoveBase::isEnd()
{
    if (isMoveFlag() == 0 && isRotFlag() == 0) {
        return true;
    }
    return false;
}

THUMB void cmn::MoveBase::setActionMove(dss::Fix32Vector3& start, dss::Fix32Vector3& target)
{
    moveType_ = 1;
    startPos_ = start;
    targetPos_ = target;
    flags_ |= 1;
    moveCounter_ = 0;
}

THUMB void cmn::MoveBase::setActionRot(dss::Vector3<short>& start, const dss::Vector3<short>& target)
{
    moveType_ = 1;
    startDirIdx_ = start;
    targetDirIdx_ = target;
    flags_ |= 2;
    rotCounter_ = 0;
}

THUMB void cmn::MoveBase::setMoveSpeed(dss::Fix32 speed)
{
    moveVec_ = (targetPos_ - startPos_);
    dss::Fix32 frame = moveVec_.length() / speed;
    endMoveFrame_ = frame.value / 0x1000;
    setMoveFrame(endMoveFrame_);
}

THUMB void cmn::MoveBase::setMoveFrame(int frame)
{
    endMoveFrame_ = frame;
    int div = dss::max<int>(frame, 1);
    moveVec_ = ((targetPos_ - startPos_) / div);
}

THUMB void cmn::MoveBase::setRotFrame(int frame, int type)
{
    endRotFrame_ = frame;
    rotIdx_.vx = (short)(targetDirIdx_.vx - startDirIdx_.vx);
    rotIdx_.vy = (short)(targetDirIdx_.vy - startDirIdx_.vy);
    rotIdx_.vz = (short)(targetDirIdx_.vz - startDirIdx_.vz);
    if (frame != 0) {
        rotIdx_.vx = setRot(rotIdx_.vx, frame, type);
        rotIdx_.vy = setRot(rotIdx_.vy, frame, type);
        rotIdx_.vz = setRot(rotIdx_.vz, frame, type);
    }
}

THUMB short cmn::MoveBase::setRot(short rot, int frame, int type)
{
    if (rot == 0) {
        return rot;
    }
    switch (type) {
    case 1:
        if (rot >= 0) {
            rot = (unsigned short)(0xffff - rot);
            rot *= -1;
        }
        break;
    case 2:
        if (rot <= 0) {
            rot = (unsigned short)rot;
        }
        break;
    }
    return rot;
}

THUMB void cmn::MoveBase::simpleMove(dss::Fix32Vector3& pos)
{
    if (isMoveFlag() != 1) {
        return;
    }
    int end = endMoveFrame_;
    int count = moveCounter_;
    if (count < end) {
        if (isStepFlag() == 1) {
            pos = startPos_ + moveVec_ * count;
        } else {
            pos = (startPos_ * (endMoveFrame_ - moveCounter_) + targetPos_ * count) / end;
        }
    } else {
        pos = targetPos_;
        flags_ &= ~0x40;
    }
}

THUMB void cmn::MoveBase::simpleRot(dss::Vector3<short>& rot)
{
    if (isRotFlag() != 1) {
        return;
    }
    int end = endRotFrame_;
    int count = rotCounter_;
    if (count < end) {
        rot.vx = targetDirIdx_.vx * count / end + startDirIdx_.vx * (end - count) / end;
        rot.vy = startDirIdx_.vy + rotIdx_.vy * rotCounter_ / endRotFrame_;
        rot.vz = startDirIdx_.vz + rotIdx_.vz * rotCounter_ / endRotFrame_;
    } else {
        rot.vx = targetDirIdx_.vx;
        rot.vy = targetDirIdx_.vy;
        rot.vz = targetDirIdx_.vz;
    }
}

THUMB void cmn::MoveBase::setSimpleRot(dss::Vector3<short>& start, dss::Vector3<short>& add, int frame)
{
    endRotFrame_ = frame;
    startDirIdx_.vx = start.vx;
    startDirIdx_.vy = start.vy;
    startDirIdx_.vz = start.vz;
    targetDirIdx_.vx = start.vx + add.vx * frame;
    targetDirIdx_.vy = start.vy + add.vy * frame;
    targetDirIdx_.vz = start.vz + add.vz * frame;
    rotIdx_.vx = add.vx * frame;
    rotIdx_.vy = add.vy * frame;
    rotIdx_.vz = add.vz * frame;
    rotCounter_ = 0;
    flags_ |= 2;
}

THUMB void cmn::MoveBase::setRotSpeedY(short speed)
{
    rotIdx_.vx = 0;
    rotIdx_.vy = (short)(targetDirIdx_.vy - startDirIdx_.vy);
    endRotFrame_ = rotIdx_.vy / speed;
    endRotFrame_ = status::BaseActionStatus::abs(endRotFrame_);
    rotIdx_.vz = 0;
    rotIdx_.vy = setRot(rotIdx_.vy, endRotFrame_, 0);
    rotCounter_ = 0;
    flags_ |= 2;
}

THUMB int status::BaseActionStatus::abs(short value)
{
    if (value < 0) {
        value = -value;
    }
    return value;
}

THUMB int cmn::MoveBase::simpleMoveUpdate()
{
    if (isMoveFlag() == 1) {
        if (moveCounter_ > endMoveFrame_) {
            flags_ &= ~1;
            return 1;
        }
        moveCounter_++;
    } else {
        return 1;
    }
    return 0;
}

THUMB int cmn::MoveBase::simpleRotUpdata()
{
    if (isRotFlag() == 1) {
        if (rotCounter_ > endRotFrame_) {
            flags_ &= ~2;
            return 1;
        }
        rotCounter_++;
    } else {
        return 1;
    }
    return 0;
}

namespace cmn {
    static dss::Fix32Vector3 shakeOffset;
}

THUMB void cmn::MoveBase::setVibMotion(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int amp, int damp, int frame)
{
    endMoveFrame_ = frame;
    startPos_ = start;
    targetPos_ = start;
    moveVec_ = ((target - start) * 4 / 8);
    moveCounter_ = 0;
    dampFrame_ = damp;
    ampFrame_ = amp;
    moveType_ = 2;
    flags_ |= 1;
    shakeOffset.set(0, 0, 0);
}

THUMB void cmn::MoveBase::moveVibMotion(dss::Fix32Vector3& pos)
{
    int count = moveCounter_ % 8;
    int sign = (count < 4) ? 1 : -1;
    int step = count % 4;
    if (step >= 2) {
        step = 4 - step;
    }
    dss::Fix32Vector3 vec = (moveVec_ * (sign * step) / 2);
    if (moveCounter_ < ampFrame_) {
        vec = (vec * moveCounter_ / ampFrame_);
    } else if (moveCounter_ > dampFrame_) {
        vec = vec * (endMoveFrame_ - moveCounter_) / (endMoveFrame_ - dampFrame_);
    }
    shakeOffset += vec;
    if (isMoveLock() == 1) {
        pos += shakeOffset;
    } else {
        pos += vec;
    }
    if (moveCounter_ >= endMoveFrame_) {
        pos -= shakeOffset;
    }
}

THUMB int cmn::MoveBase::updateVibMotion()
{
    if (moveCounter_ >= endMoveFrame_) {
        flags_ &= ~1;
        return 1;
    }
    moveCounter_++;
    return 0;
}

namespace cmn {
    static dss::Fix32 randomL(0x10a);
}

THUMB void cmn::MoveBase::setRandomShake(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int count)
{
    moveType_ = 3;
    dampFrame_ = 0;
    moveCounter_ = 0;
    endMoveFrame_ = 2;
    startPos_ = start;
    dss::Fix32Vector3 vec = (target - start);
    vec.normalize();
    vec *= randomL;
    targetPos_ = start + vec;
    ampFrame_ = count * 6;
    moveVec_ = getShakeVec(dampFrame_);
    flags_ |= 1;
    shakeOffset.set(0, 0, 0);
}

THUMB void cmn::MoveBase::shakeExecute(dss::Fix32Vector3& pos)
{
    shakeOffset += moveVec_;
    if (isMoveLock() == 1) {
        pos += shakeOffset;
    } else {
        pos += moveVec_;
    }
    if (moveCounter_ == endMoveFrame_ && dampFrame_ == ampFrame_) {
        pos -= shakeOffset;
        shakeOffset.set(0, 0, 0);
    }
}

THUMB int cmn::MoveBase::updateShake()
{
    if (moveCounter_ >= endMoveFrame_) {
        dampFrame_++;
        if (dampFrame_ > ampFrame_) {
            moveType_ = 0;
            flags_ &= ~1;
            return 1;
        }
        moveVec_ = getShakeVec(dampFrame_ % 6);
        moveCounter_ = 0;
        return 0;
    }
    moveCounter_++;
    return 0;
}

THUMB dss::Fix32Vector3 cmn::MoveBase::getShakeVec(int index)
{
    dss::Fix32Vector3 vec[2];
    vec[0] = (targetPos_ - startPos_);
    vec[0].normalize();
    vec[0] *= randomL;
    vec[1].set(dss::Fix32(0L), randomL, dss::Fix32(0L));
    static const int add0[6] = {1, -2, 1, 1, -2, 1};
    static const int add1[6] = {1, 0, -1, -1, 0, 1};
    return vec[0] * add0[index] + vec[1] * add1[index];
}

THUMB void cmn::MoveBase::setJumpMove(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int frame)
{
    startPos_ = start;
    targetPos_ = target;
    endMoveFrame_ = frame;
    moveCounter_ = 0;
    moveVec_ = (target - start);
    moveVec_.vy += grav * frame * frame / 2;
    moveVec_ /= frame;
    moveType_ = 4;
    flags_ |= 1;
}

THUMB void cmn::MoveBase::jumpExecute(dss::Fix32Vector3& pos)
{
    pos += moveVec_;
    moveVec_.vy -= grav;
    if (moveCounter_ >= endMoveFrame_) {
        pos = targetPos_;
    }
}

THUMB int cmn::MoveBase::updateJump()
{
    if (moveCounter_ >= endMoveFrame_) {
        flags_ &= ~1;
        return 1;
    }
    moveCounter_++;
    return 0;
}

namespace cmn {
    static dss::Fix32Vector3 moveOffset;
}

THUMB void cmn::MoveBase::setAddMove(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int frame)
{
    endMoveFrame_ = frame;
    moveCounter_ = 0;
    moveVec_ = (target - start);
    if (frame != 0) {
        moveVec_ /= frame;
    }
    moveType_ = 5;
    flags_ |= 1;
}

THUMB void cmn::MoveBase::moveAddExecute(dss::Fix32Vector3& pos)
{
    pos += moveVec_;
}

THUMB int cmn::MoveBase::updateMoveAdd()
{
    moveCounter_++;
    if (moveCounter_ >= endMoveFrame_) {
        flags_ &= ~1;
        moveType_ = 0;
        return 1;
    }
    return 0;
}

THUMB void cmn::MoveBase::dirMoveExec(dss::Fix32Vector3& pos)
{
    pos += moveVec_;
    dss::Fix32 dist;
    dss::Fix32 speed;
    if (targetPos_.vx != dss::Fix32(0L)) {
        dist = targetPos_.vx - pos.vx;
        speed = moveVec_.vx;
    } else {
        dist = targetPos_.vy - pos.vy;
        speed = moveVec_.vy;
    }
    if (absInt(dist.value) < absInt(speed.value)) {
        moveCounter_ = 0;
    }
}

THUMB int absInt(int value)
{
    if (value < 0) {
        value = -value;
    }
    return value;
}

THUMB int cmn::MoveBase::updateDirMove()
{
    if (moveCounter_ == 0) {
        flags_ &= ~1;
        moveType_ = 0;
        return 1;
    }
    return 0;
}

THUMB void cmn::MoveBase::setDirMove(dss::Fix32 value, int dir, dss::Fix32 speed)
{
    flags_ &= ~1;
    moveType_ = 6;
    moveCounter_ = 1;
    targetPos_.set(0, 0, 0);
    moveVec_.set(0, 0, 0);
    switch (dir) {
    case 0:
        moveVec_.vy = speed;
        targetPos_.vy = value;
        break;
    case 1:
        moveVec_.vx = speed;
        targetPos_.vx = value;
        break;
    case 2:
        moveVec_.vy = speed * -1;
        targetPos_.vy = value;
        break;
    case 3:
        moveVec_.vx = speed * -1;
        targetPos_.vx = value;
        break;
    }
}

THUMB void cmn::MoveBase::setMoveLock(int flag)
{
    if (flag == 1) {
        flags_ |= 4;
    } else {
        flags_ &= ~4;
    }
}

THUMB void cmn::MoveBase::countExecute(dss::Fix32Vector3& pos)
{
}

THUMB int cmn::MoveBase::updateCount()
{
    if (moveCounter_ >= endMoveFrame_) {
        flags_ &= ~1;
        moveType_ = 0;
        return 1;
    }
    moveCounter_++;
    return 0;
}

THUMB dss::Vector3<short> cmn::MoveBase::getRotStep()
{
    dss::Vector3<short> step;
    step.vx = rotIdx_.vx / endRotFrame_;
    step.vy = rotIdx_.vy / endRotFrame_;
    step.vz = rotIdx_.vz / endRotFrame_;
    return step;
}

THUMB void cmn::MoveBase::setStepMove(int flag)
{
    if (flag == 1) {
        flags_ |= 0x40;
    } else {
        flags_ &= ~0x40;
    }
}
