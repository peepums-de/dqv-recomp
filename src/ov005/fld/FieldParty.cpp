// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldParty.cpp, changed to DQV's
// (Thumb, ov005). The world map's party following the leader (the player manager's
// +0x1DC): DQV's party base (main's cmn::DqvPartyActionBase) keeps the trail and the
// members, and the carriage's sides (DQIV's members of this class) are its statics.
// The sides keep their distance by the members' sizes (unkfunc_dqv_020362a0, DQIV:
// 13 * Speed); DQV adds the trail laid out behind the leader (setHistoryBehind).
#pragma ipa file
#pragma thumb on
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldActionCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/PartyStatus.hpp"

THUMB DqvFieldParty::DqvFieldParty()
{
}

THUMB DqvFieldParty::~DqvFieldParty()
{
}

THUMB void DqvFieldParty::setup()
{
    unk_34 = 0;
    if (status::g_Party.basha_ != 0) {
        flagBashaArray_ = 1;
        s_moveType = 1;
    } else {
        flagBashaArray_ = 0;
        s_moveType = 0;
    }
    if (data_020d4678.unk_44 == 0 && g_cmnPartyInfo.unk_dqv_9c == 0) {
        unkfunc_dqv_02035c24();
        unkfunc_dqv_02035d18(g_cmnPartyInfo.position_, g_cmnPartyInfo.dirIdx_);
        s_bashaLPos = getMemberPosition(2);
        s_bashaRPos = s_bashaLPos;
        s_bashaLIdx = getMemberDirIdx(2);
        s_bashaRIdx = s_bashaLIdx;
        flagMoveToFirst_ = 0;
        s_countPartyArray = 0;
        s_countLFix = 0;
        s_countRFix = 0;
    }
    setStepLength(DqvFieldAction::Speed);
}

THUMB void DqvFieldParty::cleanup()
{
}

THUMB void DqvFieldParty::unkVirtual_04()
{
    s_prevDirIdx = getMemberDirIdx(2);
    unkfunc_dqv_02035df0(g_cmnPartyInfo.position_, g_cmnPartyInfo.dirIdx_);
    switch (s_moveType) {
    case 2:
        unkfunc_dqv_0203605c();
        if (flagBashaArray_ == 1) {
            getSidePos(3, s_bashaLPos, &s_bashaLPos, &s_bashaLIdx);
            getSidePos(1, s_bashaRPos, &s_bashaRPos, &s_bashaRIdx);
            setMemberPosition(6, getMemberPosition(4));
            setMemberPosition(7, getMemberPosition(5));
            setMemberDirIdx(6, getMemberDirIdx(4));
            setMemberDirIdx(7, getMemberDirIdx(5));
            setMemberPosition(4, s_bashaLPos);
            setMemberDirIdx(4, s_bashaLIdx);
            setMemberPosition(5, s_bashaRPos);
            setMemberDirIdx(5, s_bashaRIdx);
        }
        break;
    case 1:
        bashaArray();
        s_countPartyArray++;
        break;
    case 0:
        unkfunc_dqv_02035f24();
        break;
    }
}

THUMB void DqvFieldParty::bashaArray()
{
    static const dss::Fix32 speed(1.2f);
    unkfunc_dqv_02035f24();
    if (s_prevDirIdx != getMemberDirIdx(2)) {
        s_countPartyArray = 0;
    }
    getSidePos(3, s_bashaLPos, &s_bashaLPos, &s_bashaLIdx);
    getSidePos(1, s_bashaRPos, &s_bashaRPos, &s_bashaRIdx);
    setMemberPosition(6, getMemberPosition(4));
    setMemberPosition(7, getMemberPosition(5));
    setMemberDirIdx(6, getMemberDirIdx(4));
    setMemberDirIdx(7, getMemberDirIdx(5));
    setMemberPosition(4, s_bashaLPos);
    setMemberDirIdx(4, s_bashaLIdx);
    setMemberPosition(5, s_bashaRPos);
    setMemberDirIdx(5, s_bashaRIdx);
}

THUMB int DqvFieldParty::unkVirtual_00()
{
    return unkfunc_dqv_ov005_02130e54()->partyDraw_.countReal_;
}

THUMB void DqvFieldParty::setBashaArray(int flag)
{
    flagBashaArray_ = flag;
    if (flag == 1) {
        s_moveType = 1;
    } else {
        s_moveType = 0;
    }
}

THUMB void DqvFieldParty::getSidePos(int side, dss::Fix32Vector3& nowPos, dss::Fix32Vector3* nextPos, short* retIdx)
{
    int bashaIdx;
    short idx = getMemberDirIdx(2);
    dss::Fix32Vector3 bashaPos = getMemberPosition(2);
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 unk_94;
    dss::Fix32Vector3 unk_88;
    dss::Fix32 length;
    if (side == 3) {
        bashaIdx = FieldActionCalculate::getDir8RotIdx(idx, -2);
        length = unkfunc_dqv_020362a0(2, 3) + unkfunc_dqv_020362a0(4, 2);
    } else if (side == 1) {
        bashaIdx = FieldActionCalculate::getDir8RotIdx(idx, 2);
        length = unkfunc_dqv_020362a0(2, 2) + unkfunc_dqv_020362a0(5, 3);
    }
    vec = FieldActionCalculate::getVector3ByDir8(bashaIdx);
    vec.normalize();
    pos = bashaPos + vec * length;
    collisionSide(side, &pos, idx);
    s_countPartyArray = dss::clamp<int>(0, s_countPartyArray, COUNT_MAX);
    *nextPos = nowPos * (COUNT_MAX - s_countPartyArray) / COUNT_MAX + pos * s_countPartyArray / COUNT_MAX;
    *retIdx = idx;
    if (unk_34 == 1) {
        fixSidePos(side, 0);
    }
}

THUMB void DqvFieldParty::fixSidePos(int side, int fix)
{
    dss::Fix32Vector3* nextPos;
    int* cont;
    if (side == 3) {
        nextPos = &s_bashaLPos;
        cont = &s_countLFix;
    } else {
        cont = &s_countRFix;
        nextPos = &s_bashaRPos;
    }
    *cont += fix;
    *cont = (*cont > COUNT_MAX) ? COUNT_MAX : ((*cont < 0) ? 0 : *cont);
    *nextPos = getMemberPosition(2) * *cont / COUNT_MAX + *nextPos * (COUNT_MAX - *cont) / COUNT_MAX;
}

THUMB void DqvFieldParty::collisionSide(int side, dss::Fix32Vector3* nextPos, short dirIdx)
{
    dss::Fix32Vector3 colPos;
    dss::Fix32Vector3 unk_5c;
    dss::Fix32Vector3 fixVec;
    int fixIdx;
    int* cont;
    if (side == 3) {
        fixIdx = FieldActionCalculate::getDir8RotIdx(dirIdx, 2);
        cont = &s_countLFix;
    } else {
        fixIdx = FieldActionCalculate::getDir8RotIdx(dirIdx, -2);
        cont = &s_countRFix;
    }
    fixVec = FieldActionCalculate::getVector3ByDir8(fixIdx);
    fixVec.normalize();
    colPos = getMemberPosition(1) + fixVec * -13;
    int blk2X = nextPos->vx.value / 0x10000;
    int blk2Y = nextPos->vy.value / 0x10000;
    int col1 = fld::FieldStage::getSingleton()->getBlockAttr(colPos.vx.value / 0x10000, colPos.vy.value / 0x10000);
    int col2 = fld::FieldStage::getSingleton()->getBlockAttr(blk2X, blk2Y);
    if (unk_34 == 1 || col1 == 0 || col2 == 0) {
        (*cont)++;
    } else {
        (*cont)--;
    }
    *cont = (*cont > COUNT_MAX) ? COUNT_MAX : ((*cont < 0) ? 0 : *cont);
    *nextPos += fixVec * *cont * 3 / 4;
}

THUMB void DqvFieldParty::unkfunc_dqv_0213064c()
{
    s_moveType = 2;
    if (flagBashaArray_ == 1) {
        unk_34 = 1;
    }
}

THUMB dss::Fix32Vector3& DqvFieldParty::getMemberPosition(int index)
{
    return DqvPartyActionBase::getMemberPosition(index);
}

THUMB void DqvFieldParty::setMemberPosition(int index, dss::Fix32Vector3& pos)
{
    DqvPartyActionBase::setMemberPosition(index, pos);
}

THUMB short DqvFieldParty::getMemberDirIdx(int index)
{
    return DqvPartyActionBase::getMemberDirIdx(index);
}

THUMB void DqvFieldParty::setMemberDirIdx(int index, short dirIdx)
{
    DqvPartyActionBase::setMemberDirIdx(index, dirIdx);
}

THUMB void DqvFieldParty::setAllPlayerAtFirst()
{
    s_bashaLPos = g_cmnPartyInfo.position_;
    s_bashaRPos = g_cmnPartyInfo.position_;
    s_bashaRIdx = s_bashaLIdx = g_cmnPartyInfo.dirIdx_;
    unkfunc_dqv_02035d18(g_cmnPartyInfo.position_, g_cmnPartyInfo.dirIdx_);
    resetBashaCount();
}

THUMB void DqvFieldParty::resetBashaCount()
{
    s_countPartyArray = 0;
    s_countRFix = 0;
    s_countLFix = 0;
    unk_34 = 0;
    if (status::g_Party.basha_ != 0) {
        flagBashaArray_ = 1;
        s_moveType = 1;
    } else {
        flagBashaArray_ = 0;
        s_moveType = 0;
    }
}

THUMB void DqvFieldParty::setHistoryBehind(dss::Fix32Vector3& dir, short dirIdx)
{
    int index = unkfunc_dqv_ov005_02130e54()->party_.s_historyIndex;
    s_historyCount = 180;
    for (int i = 0; i < 180; i++) {
        s_historyPos[index] = g_cmnPartyInfo.position_ + dir * DqvFieldAction::Speed * 2 * i / 3;
        s_historyDirIdx[index] = dirIdx;
        s_historyLength[index] = DqvFieldAction::Speed * 2 / 3;
        if (--index < 0) {
            index = 179;
        }
    }
    unkfunc_dqv_02035f24();
}
