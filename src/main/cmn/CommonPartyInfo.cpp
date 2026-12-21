// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/CommonPartyInfo.cpp, rewritten as DQV's
// (the ship and the raft keep map numbers, not names; no party trail or carriage
// places here; the balloon and the ship are allowed by the floor's record; a
// direction from a vector before the constructor)
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCharacterManager.hpp"

cmn::CommonPartyInfo g_cmnPartyInfo;

extern "C" int FX_Atan2Idx(int y, int x);
void unkfunc_dqv_0203475c(int v);               // DQV
void unkfunc_dqv_02034818(int v);               // DQV

// DQV: a direction for a vector on the ground (left alone when it is zero)
THUMB void unkfunc_dqv_020152c4(short* dirIdx, dss::Fix32Vector3* vec)
{
    int zero = vec->vx == dss::Fix32(0L) && vec->vz == dss::Fix32(0L);
    if (!zero) {
        *dirIdx = FX_Atan2Idx(vec->vx.value, vec->vz.value);
    }
}

THUMB cmn::CommonPartyInfo::CommonPartyInfo()
{
    this->unk_dqv_9c = 0;
    this->ikadaMapNo_ = 0;
    this->shipMapNo_ = 0;
    this->unk_a4 = 0;
    this->unk_12c = 0;
    this->unk_100 = 0;
    this->unk_fc = 0;
    this->unk_114 = 0;
    this->unk_120 = 0;
    this->unk_124 = 0;
    this->unk_128 = 0;
    this->unk_11c = 1;
    this->unk_130 = 0;
}

THUMB void cmn::CommonPartyInfo::getPartyInfo(dss::Fix32Vector3* partyPos, short* partyDirIdx)
{
    *partyPos = this->position_;
    *partyDirIdx = this->dirIdx_;
}

THUMB void cmn::CommonPartyInfo::setDirIdx(short dirIdx)
{
    this->dirIdx_ = dirIdx;
}

THUMB void cmn::CommonPartyInfo::setStartPosition()
{
    this->position_ = this->startPos_;
}

THUMB void cmn::CommonPartyInfo::setShipInfo(int mapNo, dss::Fix32Vector3* pos, short idx)
{
    this->shipMapNo_ = mapNo;
    this->shipPos_ = *pos;
    this->shipDir_ = idx;
}

THUMB short cmn::CommonPartyInfo::getShipMapNo()
{
    return this->shipMapNo_;
}

THUMB void cmn::CommonPartyInfo::getShipInfo(dss::Fix32Vector3* pos, short* idx)
{
    *pos = this->shipPos_;
    *idx = this->shipDir_;
}

THUMB void cmn::CommonPartyInfo::unkfunc_dqv_02015430(int mapNo, dss::Fix32Vector3* pos)
{
    this->ikadaMapNo_ = mapNo;
    this->ikadaPos_ = *pos;
}

THUMB int cmn::CommonPartyInfo::unkfunc_dqv_02015444()
{
    return this->ikadaMapNo_;
}

THUMB dss::Fix32Vector3 cmn::CommonPartyInfo::unkfunc_dqv_0201544c()
{
    return this->ikadaPos_;
}

THUMB void cmn::CommonPartyInfo::unkfunc_dqv_02015470()
{
    if (data_020d46f8[2] != 1 && data_020d46f8[2] != 2) {
        if (this->unk_12c == 0) {
            this->ikadaMapNo_ = 0;
            this->shipMapNo_ = 0;
        }
        this->unk_12c = 0;
    }
}

THUMB void cmn::CommonPartyInfo::callCarriage()
{
    status::g_Party.basha_ = 1;
    g_Stage.setBashaEnable(1);
    g_Stage.setBashaEnter(1);
    this->barron_ = 1;
    if (g_GlobalDQ4.isPartId(6)) {
        unkfunc_dqv_ov005_02130e54()->resetParty();
        return;
    }
    TownPlayerManager::getSingleton()->resetParty();
}

THUMB void cmn::CommonPartyInfo::unkfunc_dqv_020154f4(int v)
{
    this->unk_a0 = v;
}

THUMB void cmn::CommonPartyInfo::unkfunc_dqv_020154fc(int flag, int a, int b)
{
    if (flag == 1) {
        TownPlayerManager::getSingleton()->partyDraw_.storeMemberPositions();
        this->unk_a4 = a;
        unkfunc_dqv_0203475c(b);
        return;
    }
    unkfunc_dqv_02034818(b);
}

THUMB int cmn::CommonPartyInfo::isBalloonEnable()
{
    if (g_GlobalDQ4.isPartId(6) == 1) {
        return 1;
    }
    if (g_GlobalDQ4.isPartId(4) == 1 && !TownPlayerManager::getSingleton()->isSaveAndBattleOK()) {
        return 0;
    }
    return (char)(FloorParamData::get(g_charaData.getCurrentFloorRecord())->flags_ & 0xf);
}

THUMB int cmn::CommonPartyInfo::isShipEnable()
{
    if (g_GlobalDQ4.isPartId(6) == 1) {
        return 1;
    }
    if (data_0209d6cc.mapType_ >= 0x1e && data_0209d6cc.mapType_ <= 0x2c) {
        if (g_GlobalDQ4.isPartId(4) == 1 && !TownPlayerManager::getSingleton()->isSaveAndBattleOK()) {
            return 0;
        }
        return (char)(FloorParamData::get(g_charaData.getCurrentFloorRecord())->flags_ & 0xf);
    }
    return 1;
}
