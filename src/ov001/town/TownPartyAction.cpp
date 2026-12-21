// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownPartyAction.cpp, changed to DQV's
// DQV's party follows the leader through main's party base: the members'
// places, the leader's trail (180 steps, DQIV 128) and the move type are
// the base's statics, and DQIV's moveAllPlayerToFirst and normalMove are
// the base's functions. A formation fills the trail along its direction
// at once. Fading the members in waits for alpha 16 instead of 31 for
// character 0xE3 on map types 10 and 30, and a member can jump where it is
// (jumpInPlace). Built inline by TownPlayerManager's constructor.
#pragma ipa file
#include "ov000/town/TownPartyAction.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/PartyStatus.hpp"

THUMB void TownPartyAction::setup()
{
    if (data_020d4678.unk_44 == 0 && g_cmnPartyInfo.unk_dqv_9c == 0 && data_020d473c == 0) {
        unkfunc_dqv_02035c24();
        unkfunc_dqv_02035d18(g_cmnPartyInfo.position_, g_cmnPartyInfo.dirIdx_);
        for (int i = 0; i < 8; i++) {
            partyAlphaFlag_[i] = 0;
        }
    }
    s_moveType = 0;
    half_ = 0;
    counter_ = 0;
    fixFlag_ = 0;
    script_ = 0;
    distanceCount_ = 2;
}

THUMB void TownPartyAction::cleanup()
{
}

THUMB void TownPartyAction::unkVirtual_04()
{
}

static const dss::Fix32 unkLength(0.3f);

THUMB void TownPartyAction::resetFixPos()
{
    if (fixFlag_ != 1) {
        return;
    }
    for (int i = 1; i < 8; i++) {
        setMemberPosition(i, temp[i]);
    }
}

THUMB int TownPartyAction::unkVirtual_00()
{
    return TownPlayerManager::getSingleton()->getPartyCount();
}

THUMB dss::Fix32Vector3& TownPartyAction::getMemberPosition(int index)
{
    return s_member[index].position_;
}

THUMB short TownPartyAction::getMemberDirIdx(int index)
{
    return s_member[index].dirIdx_;
}

THUMB void TownPartyAction::setPosition()
{
    static dss::Fix32 speed(0x19a);
    switch (s_moveType) {
    case 0:
        unkfunc_dqv_02035df0(g_cmnPartyInfo.position_, g_cmnPartyInfo.dirIdx_);
        unkfunc_dqv_02035f24();
        break;
    case 2:
        unkfunc_dqv_02035df0(g_cmnPartyInfo.position_, g_cmnPartyInfo.dirIdx_);
        unkfunc_dqv_0203605c();
        break;
    case 5:
        unkfunc_dqv_02036308();
        break;
    case 3:
    case 4:
        formationMove();
        break;
    case 6:
        formationMove();
        break;
    }
    int drawCount;
    bool endFlag = true;
    if (changeAlpha_ != 1) {
        return;
    }
    status::g_Party.setDisplayMode();
    drawCount = TownPlayerManager::getSingleton()->getPartyCount();
    for (int i = 0; i < drawCount; i++) {
        if (isEqalNextPos(i) == false && partyAlphaFlag_[i] == 0) {
            partyAlphaFlag_[i] = 1;
        }
        if (partyAlphaFlag_[i] == 1) {
            TownPlayerManager::getSingleton()->unkVirtual_38(i, 4);
        }
        if (TownPlayerManager::getSingleton()->partyDraw_.charaIndex_[i] == 0xe3) {
            if (data_0209d6cc.mapType_ == 10 || data_0209d6cc.mapType_ == 30) {
                if (TownPlayerManager::getSingleton()->unkVirtual_34(i) == 16) {
                    partyAlphaFlag_[i] = 2;
                }
            } else if (TownPlayerManager::getSingleton()->unkVirtual_34(i) == 31) {
                partyAlphaFlag_[i] = 2;
            }
        } else if (TownPlayerManager::getSingleton()->unkVirtual_34(i) == 31) {
            partyAlphaFlag_[i] = 2;
        }
        if (partyAlphaFlag_[i] != 2) {
            endFlag = false;
        }
    }
    if (endFlag == true) {
        changeAlpha_ = 0;
    }
}

THUMB void TownPartyAction::setAllPotition(dss::Fix32Vector3& pos)
{
    unkfunc_dqv_02035d18(pos, g_cmnPartyInfo.dirIdx_);
}

THUMB int TownPartyAction::getDrawCount()
{
    return TownPlayerManager::getSingleton()->getPartyCount();
}

THUMB bool TownPartyAction::isEqalNextPos(int index)
{
    bool ret = 0;
    if (index < 1) {
        return false;
    }
    if (index > 8) {
        return false;
    }
    if (getMemberPosition(index) == s_member[index].nextPosition_) {
        ret = 1;
    }
    return ret;
}

THUMB void TownPartyAction::jumpInPlace(int index)
{
    s_moveType = 3;
    partyMove_[index].setJumpMove(getMemberPosition(index), getMemberPosition(index), 16);
}

THUMB void TownPartyAction::setFormation(dss::Fix32Vector3& dirVec, short dirIdx, dss::Fix32 speed)
{
    fixFlag_ = 0;
    unk_24 = 1;
    int count = getDrawCount();
    dss::Fix32Vector3 start[8];
    for (int i = 1; i < count; i++) {
        start[i] = getMemberPosition(i);
    }
    int index = s_historyIndex;
    s_historyCount = 180;
    for (int i = 0; i < 180; i++) {
        s_historyPos[index] = g_cmnPartyInfo.position_ + dirVec * i;
        s_historyDirIdx[index] = dirIdx;
        s_historyLength[index] = s_stepLength;
        if (--index < 0) {
            index = 179;
        }
    }
    unkfunc_dqv_02035f24();
    if (speed != dss::Fix32(0L)) {
        dss::Fix32Vector3 end;
        for (int i = 1; i < count; i++) {
            end = getMemberPosition(i);
            partyMove_[i].setActionMove(start[i], end);
            partyMove_[i].setMoveSpeed(speed);
        }
        s_moveType = 3;
    } else {
        s_moveType = 4;
    }
}

THUMB void TownPartyAction::formationMove()
{
    if (s_moveType == 4) {
        s_moveType = 0;
        return;
    }
    int count = getDrawCount();
    dss::Fix32Vector3 nowPos;
    dss::Fix32Vector3 nextPos;
    dss::Vector3<short> angle;
    int ret = 1;
    for (int i = 1; i < count; i++) {
        nowPos = getMemberPosition(i);
        nextPos = nowPos;
        angle.vy = getMemberDirIdx(i);
        partyMove_[i].execMove(nextPos);
        partyMove_[i].execRot(angle);
        dss::Fix32Vector3 dir = nextPos - nowPos;
        short idx = getMemberDirIdx(i);
        TownActionCalculate::getIdxByVec(idx, dir);
        setMemberPosition(i, nextPos);
        setMemberDirIdx(i, idx);
        if (partyMove_[i].moveUpdate() == 0) {
            ret = 0;
        } else {
            setMemberDirIdx(i, s_member[0].dirIdx_);
        }
    }
    if (ret == 1) {
        s_moveType = 0;
    }
}

THUMB bool TownPartyAction::isFormationEnd()
{
    return s_moveType == 0;
}

THUMB void TownPartyAction::setMoveToFirstHalfSpeed(SPEED_TYPE flag)
{
    half_ = flag;
    switch (flag) {
    case SPEED_TYPE1:
        distanceCount_ = 2;
        break;
    case SPEED_TYPE2:
        distanceCount_ = 4;
        break;
    default:
        distanceCount_ = 2;
        break;
    }
}

THUMB int TownPartyAction::isMoveFirst()
{
    return s_moveType == 2;
}

THUMB void TownPartyAction::setMoveFirst(int flag)
{
    if (data_020d473c == 1) {
        return;
    }
    if (flag == 1) {
        s_moveType = 2;
    } else {
        s_moveType = 0;
    }
}
