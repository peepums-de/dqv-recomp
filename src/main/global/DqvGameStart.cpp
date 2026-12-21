// Dragon Quest V: DQIV's src/main/cmn/ExtraMapLink.cpp (main 0x0201357C-0x02014104,
// Thumb), rewritten: the links name maps by number, DQV's setup only fills
// the exits that loop back (DQV's link table is made elsewhere: main
// 0x0202F910 on), Rura and Ranaruta are DQV's own.
#pragma ipa file
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/StageLink.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/GameFlag.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"

DqvGameStart data_020a10f8;

// DQIV's setup: the exits that lead back into the map they leave
THUMB void DqvGameStart::setup()
{
    dss::Fix32Vector3 offset;

    mapLinkDataCount_ = 0;
    rectLinkCount_ = 0;
    ruraFlag_ = 0;
    exitLoop_[0].exitIndex = 0x100001;
    exitLoop_[0].townExit = 0x100004;
    exitLoop_[0].mapNo = 0x199;
    exitLoop_[1].exitIndex = 0x100002;
    exitLoop_[1].townExit = 0x100006;
    exitLoop_[1].mapNo = 0x199;
    exitLoop_[2].exitIndex = 0x100003;
    exitLoop_[2].townExit = 0x100005;
    exitLoop_[2].mapNo = 0x199;
    exitLoop_[3].exitIndex = 0x100004;
    exitLoop_[3].townExit = 0x100001;
    exitLoop_[3].mapNo = 0x199;
    exitLoop_[4].exitIndex = 0x100005;
    exitLoop_[4].townExit = 0x100003;
    exitLoop_[4].mapNo = 0x199;
    exitLoop_[5].exitIndex = 0x100006;
    exitLoop_[5].townExit = 0x100002;
    exitLoop_[5].mapNo = 0x199;
    exitLoop_[6].exitIndex = 0x100007;
    exitLoop_[6].townExit = 0x100008;
    exitLoop_[6].mapNo = 0x1a4;
    exitLoop_[7].exitIndex = 0x100008;
    exitLoop_[7].townExit = 0x100007;
    exitLoop_[7].mapNo = 0x19a;
}

// DQIV's setExtraFieldPos
THUMB void DqvGameStart::setExtraFieldPos(dss::Fix32Vector3* pos, short* dirIdx)
{
    switch (extraLink_) {
    case 2:
        *pos += offset_;
        *dirIdx = extraIdx_;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        *pos = offset_;
        *dirIdx = extraIdx_;
        break;
    }
    if (fld::FieldStage::getSingleton()->getSearchSymbolAttach(*pos, NULL) == 0x1a) {
        pos->vy += 0x20;
    }
    extraLink_ = 0;
}

// DQIV's checkFieldLink
THUMB int DqvGameStart::checkFieldLink(int symbol)
{
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (symbol == mapLinkData_[i].nowId) {
            switch (mapLinkData_[i].type) {
            case 4:
                return 4;
            case 3:
                StageLink::setTownExitIndex(mapLinkData_[i].nextId);
                data_0209d6cc.startTown(mapLinkData_[i].nextMapNo);
                unkfunc_dqv_ov005_02130e54();
                cmn::PlayerManager::setLock(1);
                data_020d45f8.unk_6c = symbol;
                return 3;
            }
        }
    }
    return 0;
}

// DQIV's checkExtraTownPos
THUMB bool DqvGameStart::checkExtraTownPos(dss::Fix32Vector3* pos, short* dirIdx)
{
    bool result = false;
    switch (extraLink_) {
    case 5:
        *pos = extraPos_;
        *dirIdx = extraIdx_;
        result = true;
        break;
    case 13:
        *pos += offset_;
        result = true;
        break;
    }
    extraLink_ = 0;
    return result;
}

// DQIV's setExtraExitTown
THUMB void DqvGameStart::setExtraExitTown(int mapNo, int exitIndex)
{
    StageLink::setTownExitIndex(exitIndex);
    data_0209d6cc.startTown(mapNo);
    extraLink_ = 6;
    cmn::PlayerManager::setLock(1);
}

// DQIV's setExtraLinkTown
THUMB void DqvGameStart::setExtraLinkTown(int mapNo, void* pos, int dir)
{
    extraLink_ = 5;
    data_0209d6cc.startTown(mapNo);
    extraPos_ = *(dss::Fix32Vector3*)pos;
    extraIdx_ = dir;
}

// DQIV's setLinkData with an offset
THUMB void DqvGameStart::setLinkDataOffset(int nowId, int nextId, int type, int nowMapNo, int nextMapNo, dss::Fix32Vector3& offset)
{
    if (nowMapNo != 0 && nowMapNo != data_0209d6cc.mapNo_) {
        return;
    }
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (nowId == mapLinkData_[i].nowId) {
            unkfunc_dqv_0201403c(i, nowId, nextId, type, nowMapNo, nextMapNo, offset);
            return;
        }
    }
    unkfunc_dqv_0201403c(mapLinkDataCount_, nowId, nextId, type, nowMapNo, nextMapNo, offset);
    mapLinkDataCount_++;
}

// DQIV's setLinkData
THUMB void DqvGameStart::setLinkData(int nowId, int nextId, int type, int nowMapNo, int nextMapNo)
{
    dss::Fix32Vector3 offset(0, 0, 0);

    if (nowMapNo != 0 && nowMapNo != data_0209d6cc.mapNo_) {
        return;
    }
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (nowId == mapLinkData_[i].nowId) {
            unkfunc_dqv_0201403c(i, nowId, nextId, type, nowMapNo, nextMapNo, offset);
            return;
        }
    }
    unkfunc_dqv_0201403c(mapLinkDataCount_, nowId, nextId, type, nowMapNo, nextMapNo, offset);
    mapLinkDataCount_++;
}

// DQIV's checkTownMapLink (the map number through the inline accessor: the compare's operand order, docs/DECOMP.md)
THUMB int DqvGameStart::checkTownMapLink(int exitIndex)
{
    switch (extraLink_) {
    case 6:
        return 6;
    case 5:
        return 5;
    }

    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (exitIndex == mapLinkData_[i].nowId && data_0209d6cc.getMapNo() == mapLinkData_[i].nowMapNo) {
            switch (mapLinkData_[i].type) {
            case 1:
                StageLink::setTownExitIndex(mapLinkData_[i].nextId);
                data_0209d6cc.startTown(mapLinkData_[i].nextMapNo);
                TownPlayerManager::getSingleton()->setLock(1);
                return 1;
            case 2:
                extraLink_ = 2;
                offset_ = mapLinkData_[i].offsetData;
                extraIdx_ = 4;
                StageLink::setFieldSymbolIndex(mapLinkData_[i].nextId);
                data_0209d6cc.nextFieldType_ = getFieldTypeBySurface(mapLinkData_[i].nextId);
                data_0209d6cc.startField();
                TownPlayerManager::getSingleton()->setLock(1);
                data_020d4678.idoLinkIn_ = 0;
                data_020d4678.idoLinkOut_ = 0;
                return 2;
            case 4:
                return 4;
            case 13:
                offset_ = mapLinkData_[i].offsetData;
                extraLink_ = 13;
                return 0;
            case 14:
                offset_ = mapLinkData_[i].offsetData;
                extraLink_ = 13;
                StageLink::setTownExitIndex(mapLinkData_[i].nextId);
                data_0209d6cc.startTown(mapLinkData_[i].nextMapNo);
                TownPlayerManager::getSingleton()->setLock(1);
                return 1;
            case 0:
                return 0;
            }
        }
    }
    return 0;
}

// DQIV's setExtraExitField
THUMB void DqvGameStart::setExtraExitField(int mapNo, dss::Fix32Vector3* pos)
{
    extraLink_ = 2;
    offset_ = *pos;
    extraIdx_ = 4;
    StageLink::setFieldSymbolIndex(mapNo);
    data_0209d6cc.nextFieldType_ = getFieldTypeBySymbol(mapNo);
    data_0209d6cc.startField();
    cmn::PlayerManager::setLock(1);
    data_020d4678.idoLinkIn_ = 0;
    data_020d4678.idoLinkOut_ = 0;
    cmn::PlayerManager::setLock(1);
}

// DQIV's setTownINN
THUMB void DqvGameStart::setTownINN()
{
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    short dir = TownPlayerManager::getSingleton()->getDirection();
    setExtraLinkTown(data_0209d6cc.mapNo_, &pos, dir);
}

// DQIV's setMonstarBookLink
THUMB void DqvGameStart::setMonstarBookLink()
{
    g_cmnPartyInfo.unk_dqv_9c = 1;
    if (data_0209d6cc.unk_048 != 0) {
        dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
        short dir = TownPlayerManager::getSingleton()->getDirection();
        setExtraLinkTown(data_0209d6cc.prevMapNo_, &pos, dir);
    } else {
        dss::Fix32Vector3 pos = g_cmnPartyInfo.position_;
        setExtraLinkFieldAbsPos(data_0209d6cc.getFieldType(), &pos, g_cmnPartyInfo.dirIdx_);
    }
}

// DQIV's getFieldTypeBySurface
THUMB int DqvGameStart::getFieldTypeBySurface(int symbol)
{
    int id = symbol & 0xfff;
    for (unsigned int i = 0; i < FieldSymbolData::s_table.count_; i++) {
        if (id == FieldSymbolData::get(i)->uid) {
            return (signed char)(FieldSymbolData::get(i)->flags & 3);
        }
    }
    return 0;
}

// DQIV's eraseSurface
THUMB void DqvGameStart::eraseSurface(int surfaceId, int type, int mapNo)
{
    if (mapNo == 0) {
        return;
    }
    if (type == 4) {
        TownStageManager::getSingleton()->coll_.setEraseSurface(surfaceId, true);
    } else {
        TownStageManager::getSingleton()->coll_.setEraseSurface(surfaceId, false);
    }
}

// DQIV's getFieldTypeBySymbol
THUMB int DqvGameStart::getFieldTypeBySymbol(int symbol)
{
    for (unsigned int i = 0; i < FieldSymbolData::s_table.count_; i++) {
        if (symbol == FieldSymbolData::get(i)->uid) {
            return (signed char)(FieldSymbolData::get(i)->flags & 3);
        }
    }
    return 0;
}

// DQIV's checkFieldRectLinkNo
THUMB int DqvGameStart::checkFieldRectLinkNo(dss::Fix32Vector3& pos)
{
    for (int i = 0; i < rectLinkCount_; i++) {
        if (cmn::CommonCalculate::simpleAreaInCheck(rectLinkData_[i].pos[0], rectLinkData_[i].pos[1], pos) == 1) {
            return i;
        }
    }
    return -1;
}

// DQIV's checkFieldRectLinkByType
THUMB int DqvGameStart::checkFieldRectLinkByType(dss::Fix32Vector3& pos, int type)
{
    int no = checkFieldRectLinkNo(pos);
    if (no != -1 && type == rectLinkData_[no].type) {
        if (rectLinkData_[no].type == 7) {
            StageLink::setTownExitIndex(rectLinkData_[no].nextId);
            data_0209d6cc.startTown(rectLinkData_[no].nextMapNo);
            unkfunc_dqv_ov005_02130e54();
            cmn::PlayerManager::setLock(1);
            offset_ = rectLinkData_[no].pos[3];
            return rectLinkData_[no].nowId;
        }

        extraLink_ = 11;
        offset_ = rectLinkData_[no].pos[2];
        extraIdx_ = 4;
        switch (rectLinkData_[no].type) {
        case 8:
            data_0209d6cc.nextFieldType_ = 0;
            break;
        case 9:
            data_0209d6cc.nextFieldType_ = 3;
            break;
        case 10:
            break;
        }
        data_0209d6cc.startField();
        return 1;
    }
    return 0;
}

// DQIV's checkEraseSymbolNo
THUMB int DqvGameStart::checkEraseSymbolNo(int uid)
{
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (mapLinkData_[i].type == 4 && uid == mapLinkData_[i].nowId) {
            return 1;
        }
    }
    return 0;
}

// DQIV's setExtraLinkFieldAbsPos
THUMB void DqvGameStart::setExtraLinkFieldAbsPos(int fieldType, dss::Fix32Vector3* pos, int dir)
{
    cmn::PlayerManager::setLock(1);
    extraLink_ = 11;
    offset_ = *pos;
    data_0209d6cc.nextFieldType_ = fieldType;
    data_0209d6cc.startField();
    cmn::PlayerManager::setLock(1);
    extraIdx_ = dir;
}

// DQIV's setRuraLink
THUMB void DqvGameStart::setRuraLink()
{
    int town = g_charaData.getVehiclesRecordBySymbol(data_020d4478.unkfunc_dqv_0203247c());
    if (ruraFlag_ == 1) {
        town = g_charaData.getRuraTownVehiclesRecord();
        data_0209d6cc.nextFieldType_ = 0;
        StageLink::setFieldSymbolIndex(0x41);
        data_0209d6cc.startField();
    } else if (town != 0x17) {
        int symbol = VehiclesData::get(town)->symbol_;
        data_0209d6cc.nextFieldType_ = getFieldTypeBySymbol(symbol);
        StageLink::setFieldSymbolIndex(symbol);
        data_0209d6cc.startField();
    } else {
        dss::Fix32Vector3 pos(0, 0, 0);
        if (data_020d432c.check(0x19a) == 1) {
            setExtraLinkTown(0x58, &pos, 0);
        } else {
            pos.vx.value = -0x3000;
            pos.vy.value = 0x2800;
            pos.vz.value = 0x7000;
            setExtraLinkTown(0x4b, &pos, 0);
        }
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0xb);
    }
    if (g_cmnPartyInfo.unk_a0 != 10) {
        dss::Fix32Vector3 ship(0, 0, 0);
        ship.vx.value = VehiclesData::get(town)->x_;
        ship.vy.value = VehiclesData::get(town)->y_;
        data_020d4608[1] = ship;
        if (town != 0x1c) {
            ship.vx = 578.5f;
            ship.vy = 2397.0f;
        }
        data_020d4608[0] = ship;
    }
    ruraFlag_ = 0;
    data_020d4478.unkfunc_dqv_02031e58();
}

// DQIV's setRanaLink
THUMB void DqvGameStart::setRanaLink()
{
    if (g_GlobalDQ4.isPartId(4)) {
        setExtraExitTown(data_020d45f8.unk_78, data_020d45f8.unk_74);
        TownCamera::getSingleton()->unk_27c = 1;
    } else if (g_GlobalDQ4.isPartId(6)) {
        g_cmnPartyInfo.unk_dqv_9c = 1;
        dss::Fix32Vector3 pos = unkfunc_dqv_ov005_02130e54()->getPosition();
        setExtraLinkFieldAbsPos(data_0209d6cc.getFieldType(), &pos, 4);
    }
    g_cmnPartyInfo.unkfunc_dqv_02015470();
    data_020d4478.unkfunc_dqv_02031e58();
}

THUMB dss::Fix32Vector3& DqvFieldUnk02130e54::getPosition()
{
    return *position_;
}

// DQIV's setData
THUMB void DqvGameStart::unkfunc_dqv_0201403c(int index, int nowId, int nextId, int type, int nowMapNo, int nextMapNo,
                                              dss::Fix32Vector3& offset)
{
    mapLinkData_[index].nowId = nowId;
    mapLinkData_[index].nextId = nextId;
    mapLinkData_[index].type = type;
    mapLinkData_[index].offsetData = offset;
    if (nowMapNo != 0) {
        mapLinkData_[index].nowMapNo = nowMapNo;
    }
    if (nextMapNo != 0) {
        mapLinkData_[index].nextMapNo = nextMapNo;
    }
    if (g_GlobalDQ4.isPartId(4)) {
        eraseSurface(nowId, type, nowMapNo);
    }
}

// DQIV's startExitLoop: the exit leads back into the map
THUMB int DqvGameStart::startExitLoop(int exitIndex)
{
    for (int i = 0; i < 8; i++) {
        if (exitIndex == exitLoop_[i].exitIndex) {
            StageLink::setTownExitIndex(exitLoop_[i].townExit);
            data_0209d6cc.startTown(exitLoop_[i].mapNo);
            return 1;
        }
    }
    return 0;
}

THUMB void DqvGameStart::unkfunc_dqv_020140d8(int exitIndex)
{
    dss::Fix32Vector3 pos(0, 0, 0);
    setExtraExitField(0x56, &pos);
}

THUMB int DqvGameStart::unkfunc_dqv_020140f8(int symbol)
{
    if (symbol == 0x56) {
        return 1;
    }
    return 0;
}
