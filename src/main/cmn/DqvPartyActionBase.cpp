// Dragon Quest V: the party that follows the leader (main 0x02035C24-0x02036410),
// the base of the town's TownPartyAction and the world map's FieldParty. Not
// in DQIV, whose parties kept their trail in CommonPartyInfo: DQV keeps the
// leader's trail and the members' places in this file's statics.
#pragma ipa file
#pragma thumb on                                // (the header's inline functions too: DQV keeps this file's setMemberPosition)
#include "main/cmn/DqvPartyActionBase.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/GlobalDQ4.hpp"

extern int data_020d473c;                       // 1 while the members are left behind (BasePartyStatus)

namespace cmn {

int DqvPartyActionBase::s_moveType;
int DqvPartyActionBase::s_countPartyArray;
short DqvPartyActionBase::s_historyDirIdx[180];
int DqvPartyActionBase::s_historyCount;
short DqvPartyActionBase::s_prevDirIdx;
short DqvPartyActionBase::s_bashaLIdx;
int DqvPartyActionBase::s_historyIndex;
short DqvPartyActionBase::s_bashaRIdx;
int DqvPartyActionBase::s_countRFix;
dss::Fix32Vector3 DqvPartyActionBase::s_historyPos[180];
dss::Fix32 DqvPartyActionBase::s_historyLength[180];
DqvPartyMember DqvPartyActionBase::s_member[8];
dss::Fix32 DqvPartyActionBase::s_stepLength;
dss::Fix32Vector3 DqvPartyActionBase::s_bashaLPos;
dss::Fix32Vector3 DqvPartyActionBase::s_bashaRPos;
int DqvPartyActionBase::s_countLFix;

static const dss::Fix32 s_minStep = dss::Fix32(1L) / 32;   // a shorter step is not kept
static const dss::Fix32 s_memberLength(0x19a);  // a member's place along the trail (x 8)
static const dss::Fix32 s_stepLengthInit(0x19a);
static const dss::Fix32 s_memberSpace(0x666);   // a member's space on each side

THUMB void DqvPartyActionBase::unkfunc_dqv_02035c24()
{
    clearHistory();
    for (int i = 0; i < 8; i++) {
        s_member[i].position_.set(0, 0, 0);
        s_member[i].unk_18 = s_memberLength * 8;
        s_member[i].unk_1c = s_memberLength * 8;
        s_member[i].dirIdx_ = 0;
        s_member[i].unk_24 = 0;
        s_member[i].spaceFront_ = s_memberSpace;
        s_member[i].spaceBack_ = s_memberSpace;
        s_member[i].spaceSide2_ = s_memberSpace;
        s_member[i].spaceSide3_ = s_memberSpace;
        updateMemberLength(i);
    }
    unk_24 = 0;
    s_stepLength = s_stepLengthInit;
    frmDirIdx_ = 0;
}

THUMB void DqvPartyActionBase::clearHistory()
{
    for (int i = 0; i < 180; i++) {
        s_historyPos[i].set(0, 0, 0);
        s_historyDirIdx[i] = 0;
        s_historyLength[i] = 0L;
    }
    s_historyIndex = 0;
    s_historyCount = 0;
}

THUMB void DqvPartyActionBase::unkfunc_dqv_02035d18(dss::Fix32Vector3& pos, short dirIdx)
{
    if (data_020d473c != 1) {
        for (int i = 0; i < 180; i++) {
            s_historyPos[i] = pos;
            s_historyDirIdx[i] = dirIdx;
            s_historyLength[i] = 0L;
        }
        s_historyIndex = 0;
        s_historyCount = 180;
    }
    for (int i = 0; i < 8; i++) {
        setMemberPosition(i, pos);
        setMemberDirIdx(i, dirIdx);
        s_member[i].nextPosition_ = pos;
        s_member[i].nextDirIdx_ = dirIdx;
    }
    s_countPartyArray = 0;
    s_countRFix = 0;
    s_countLFix = 0;
    s_bashaLIdx = dirIdx;
    s_bashaRIdx = dirIdx;
    s_bashaLPos = pos;
    s_bashaRPos = pos;
    s_prevDirIdx = dirIdx;
}

THUMB void DqvPartyActionBase::unkfunc_dqv_02035df0(dss::Fix32Vector3& pos, short& dirIdx)
{
    s_member[0].nextPosition_ = s_member[0].position_;
    s_member[0].nextDirIdx_ = s_member[0].dirIdx_;
    s_member[0].position_ = pos;
    if (!(s_member[0].unk_24 & 1)) {
        s_member[0].dirIdx_ = dirIdx;
    }
    if (data_020d473c == 1) {
        return;
    }
    dss::Fix32Vector3 step = pos - s_historyPos[s_historyIndex];
    dss::Fix32 length = step.lengthsq();
    dss::Fix32 max = s_stepLength - s_minStep;
    if (max * max < length) {
        length = s_stepLength;
    } else {
        length = length.sqrt();
    }
    if (length > s_minStep) {
        if (unk_24 == 1) {
            for (int i = 0; i < 180; i++) {
                s_historyDirIdx[i] = frmDirIdx_;
            }
            unk_24 = 0;
        }
        s_historyIndex++;
        s_historyCount++;
        s_historyCount = dss::min<int>(s_historyCount, 180);
        if (s_historyIndex >= 180) {
            s_historyIndex = 0;
        }
        s_historyPos[s_historyIndex] = pos;
        s_historyDirIdx[s_historyIndex] = dirIdx;
        s_historyLength[s_historyIndex] = length;
    }
}

THUMB void DqvPartyActionBase::unkfunc_dqv_02035f24()
{
    if (data_020d473c == 1) {
        return;
    }
    int count = dss::max<int>(5, unkVirtual_00());
    dss::Fix32 length;
    int i = 0;
    int member = 1;
    int index = s_historyIndex - 1;
    for (; i < s_historyCount; i++, index--) {
        if (index < 0) {
            index = 179;
        }
        length.value += s_historyLength[index].value;
        DqvPartyMember* m = &s_member[member];
        if (length.value >= m->unk_18.value) {
            if (m->unk_18 == dss::Fix32(0L)) {
                m->nextPosition_ = m->position_;
                m->nextDirIdx_ = m->dirIdx_;
                m->position_ = s_member[member - 1].position_;
                m->dirIdx_ = s_member[member - 1].dirIdx_;
                member++;
            } else if (index != s_historyIndex) {
                m->nextPosition_ = m->position_;
                m->nextDirIdx_ = m->dirIdx_;
                m->position_ = s_historyPos[index];
                length = 0L;
                if (!(m->unk_24 & 1)) {
                    m->dirIdx_ = s_historyDirIdx[index];
                }
                member++;
            }
            if (member >= count) {
                break;
            }
        }
    }
    if (member < count) {
        for (; member < count; member++) {
            s_member[member].position_ = s_member[member].nextPosition_;
            s_member[member].dirIdx_ = s_member[member].nextDirIdx_;
        }
    }
}

THUMB void DqvPartyActionBase::unkfunc_dqv_0203605c()
{
    int done = 0;
    dss::Fix32 speed(0x29);                     // (not used)
    int count = unkVirtual_00();
    if (s_member[0].position_ == s_member[0].nextPosition_) {
        done = 1;
        s_member[0].unk_18 = 0L;
        for (int i = 1; i < count; i++) {
            if (i > 1 && s_member[i - 1].position_ != s_member[i - 2].position_) {
                break;
            }
            if (s_member[i - 1].unk_18 == dss::Fix32(0L)) {
                dss::Fix32Vector3 step = s_member[i].position_ - s_member[i - 1].position_;
                if (step.lengthsq() < s_stepLength) {
                    s_member[i].unk_18 = 0L;
                    s_member[i].position_ = s_member[i - 1].position_;
                } else {
                    s_member[i].unk_18 -= s_stepLength;
                }
                if (s_member[i].unk_18 < dss::Fix32(0L)) {
                    s_member[i].unk_18 = 0L;
                    s_member[i].position_ = s_member[i - 1].position_;
                }
                if (s_member[i].unk_18 > dss::Fix32(0L)) {
                    done = 0;
                }
            }
            if (s_member[i].position_ != s_member[i - 1].position_) {
                done = 0;
            }
        }
    }
    unkfunc_dqv_02035f24();
    if (done == 1) {
        for (int i = 0; i < count; i++) {
            s_member[i].unk_18 = s_member[i].unk_1c;
        }
        unkfunc_dqv_02035d18(s_member[0].position_, s_member[0].dirIdx_);
        s_moveType = 0;
    }
}

THUMB void DqvPartyActionBase::unkfunc_dqv_020361d0(int index, dss::Fix32 a, dss::Fix32 b, dss::Fix32 c, dss::Fix32 d)
{
    s_member[index].spaceFront_ = a;
    s_member[index].spaceBack_ = b;
    s_member[index].spaceSide2_ = c;
    s_member[index].spaceSide3_ = d;
    updateMemberLength(index);
    if (index < 7) {
        updateMemberLength(index + 1);
    }
}

THUMB void DqvPartyActionBase::updateMemberLength(int index)
{
    if (index != 0) {
        s_member[index].unk_1c = s_member[index - 1].spaceBack_ + s_member[index].spaceFront_;
        s_member[index].unk_18 = s_member[index].unk_1c;
        if (g_GlobalDQ4.isPartId(6) == 1 && index == 6) {
            s_member[index].unk_1c = s_member[3].spaceBack_ + s_member[index].spaceFront_;
            s_member[index].unk_18 = s_member[index].unk_1c;
        }
    }
}

THUMB dss::Fix32 DqvPartyActionBase::unkfunc_dqv_020362a0(int index, int side)
{
    switch (side) {
        case 0:
            return s_member[index].spaceFront_;
        case 1:
            return s_member[index].spaceBack_;
        case 2:
            return s_member[index].spaceSide2_;
        case 3:
            return s_member[index].spaceSide3_;
    }
    return 0L;
}

THUMB void DqvPartyActionBase::unkfunc_dqv_02036308()
{
    if (unk_1c >= unk_20) {
        unk_04 = unk_10 - s_member[0].position_;
        s_moveType = 0;
    }
    for (int i = 0; i < 180; i++) {
        s_historyPos[i] += unk_04;
    }
    for (int i = 0; i < 8; i++) {
        s_member[i].position_ += unk_04;
    }
    g_cmnPartyInfo.position_ = s_member[0].position_;
    unk_1c++;
}

THUMB void DqvPartyActionBase::unkfunc_dqv_0203637c(dss::Fix32Vector3& pos, int frame)
{
    s_moveType = 5;
    unk_20 = frame;
    unk_1c = 0;
    unk_10 = pos;
    unk_04 = unk_10 - g_cmnPartyInfo.position_;
    s_member[0].position_ = g_cmnPartyInfo.position_;
    unk_04 /= frame;
}

}
