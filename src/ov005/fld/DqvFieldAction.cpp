// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldPlayer.cpp, changed to
// DQV's (Thumb, ov005). DQV cut DQIV's FieldPlayer into the move types' actions:
// FieldPlayer's members are DqvFieldAction's statics, and its walk, collision and
// balloon code the base's helpers, which the move types use (the walk, the ship and
// a move by gMoveToTarget in DqvFieldAction0212be64.cpp, the carriers' in the file
// before it). DQV adds the bridges' lines (tiles 7, 8, 9 and 0xE).
#pragma ipa file
#include "main/dss/DssVectorDefault.hpp"
#include "ov005/fld/FieldAction.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldPlayerManager.hpp"
#include "ov001/window/FieldWindowSystem.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/HaveEquipment.hpp"
#include "nitro/pad.h"

const dss::Fix32 DqvFieldAction::Speed(0x1800);
const dss::Fix32 DqvFieldAction::xSpeed(0x1000);
const dss::Fix32 DqvFieldAction::ySpeed(0x1000);
const dss::Fix32 DqvFieldAction::shipSearchR(0x14000);
const dss::Fix32 DqvFieldAction::unk_02136360(0x10000);
const dss::Fix32 DqvFieldAction::unk_02136364(0x3000);
const dss::Fix32 DqvFieldAction::unk_0213638c(0x2000);
const dss::Fix32 DqvFieldAction::unk_02136388(0x2000);
const dss::Fix32 DqvFieldAction::balSpeed(0x2000);
const dss::Fix32 DqvFieldAction::balXSpeed(0x1800);
const dss::Fix32 DqvFieldAction::balYSpeed(0x1800);
int DqvFieldAction::move_;

THUMB void DqvFieldAction::move(dss::Fix32 speed, dss::Fix32 xSpeed, dss::Fix32 ySpeed)
{
    int padInput = unkfunc_dqv_ov005_02130e54()->player_.padInput_;
    int dirInput = unkfunc_dqv_ov005_02130e54()->player_.dirInput_;
    speed_.vx = 0L;
    speed_.vy = 0L;
    prevDir_ = dir_;
    if (padInput != 0) {
        dirIdx_ = dirInput / 0x2000;
        move_ = 1;
        switch (dirIdx_) {
        case DIR_8_UU:
            speed_.vx = 0L;
            speed_.vy = speed * -1;
            break;
        case DIR_8_RU:
            speed_.vx = xSpeed;
            speed_.vy = ySpeed * -1;
            break;
        case DIR_8_RR:
            speed_.vx = speed;
            speed_.vy = 0L;
            break;
        case DIR_8_RD:
            speed_.vx = xSpeed;
            speed_.vy = ySpeed;
            break;
        case DIR_8_DD:
            speed_.vx = 0L;
            speed_.vy = speed;
            break;
        case DIR_8_LD:
            speed_.vx = xSpeed * -1;
            speed_.vy = ySpeed;
            break;
        case DIR_8_LL:
            speed_.vx = speed * -1;
            speed_.vy = 0L;
            break;
        case DIR_8_LU:
            speed_.vx = xSpeed * -1;
            speed_.vy = ySpeed * -1;
            break;
        }
        positionN_ = position_ + speed_;
        dir_ = dirIdx_;
    } else {
        positionN_ = position_;
        dir_ = -1;
    }
    speed_.normalize();
    speed_ *= dss::Fix32(1.2f);
}

THUMB bool DqvFieldAction::searchObject(dss::Fix32Vector3& searchPos, dss::Fix32 dr)
{
    bool ret = false;
    dss::Fix32Vector3 vec;
    int pblkX = positionN_.vx.value / 0x10000;
    int pblkY = positionN_.vy.value / 0x10000;
    int sblkX = searchPos.vx.value / 0x10000;
    int sblkY = searchPos.vy.value / 0x10000;
    int dx = pblkX - sblkX;
    int dy = pblkY - sblkY;
    if (status::HaveEquipment::getAbsoluteValue(dx) < 3 && status::HaveEquipment::getAbsoluteValue(dy) < 3) {
        vec = searchPos - positionN_;
        vec.vz = 0L;
        if (vec.lengthsq() < dr * dr) {
            ret = true;
        }
    }
    return ret;
}

THUMB void DqvFieldAction::unkfunc_dqv_0212b0c8(int blkX, int blkY)
{
    dss::Fix32Vector3 pvec = FieldActionCalculate::getVector3ByDir8(dirIdx_);
    dss::Fix32Vector3 searchPos = position_ + pvec * 8;
    dss::Vector2<dss::Fix32> kpos;
    dss::Vector2<dss::Fix32> pos;
    if (fld::FieldStage::getSingleton()->searchKanban(searchPos.vx.value, searchPos.vy.value, &kpos) != -1) {
        pos.vx = searchPos.vx;
        pos.vy = searchPos.vy;
        dss::Vector2<dss::Fix32> vec = kpos - pos;
        vec.normalize();
        dss::Vector2<dss::Fix32> pvec2(pvec.vx, pvec.vy);
        if (vec * pvec2 < dss::Fix32(0xf09)) {
            positionN_ = position_;
        }
    }
    setCollLines(blkX, blkY, 1, 1);
    FieldPlayerInfo fldPlayerInfo = { position_, positionN_, dirIdx_ };
    FieldActionCalculate::playerFixMove(&fldPlayerInfo, &fieldCollInfo_, blkX, blkY, Speed);
    positionN_ = fldPlayerInfo.nextPos;
}

THUMB void DqvFieldAction::unkfunc_dqv_0212b2e4(int blkX, int blkY)
{
    dss::Fix32Vector3 pvec = FieldActionCalculate::getVector3ByDir8(dirIdx_);
    dss::Fix32Vector3 searchPos = position_ + pvec * 8;
    dss::Vector2<dss::Fix32> kpos;
    dss::Vector2<dss::Fix32> pos;
    if (fld::FieldStage::getSingleton()->searchKanban(searchPos.vx.value, searchPos.vy.value, &kpos) != -1) {
        pos.vx = searchPos.vx;
        pos.vy = searchPos.vy;
        dss::Vector2<dss::Fix32> vec = kpos - pos;
        vec.normalize();
        dss::Vector2<dss::Fix32> pvec2(pvec.vx, pvec.vy);
        if (vec * pvec2 < dss::Fix32(0xf09)) {
            positionN_ = position_;
        }
    }
    setBridgeCollLines(blkX, blkY, 6, 6);
    FieldPlayerInfo fldPlayerInfo = { position_, positionN_, dirIdx_ };
    FieldActionCalculate::playerFixMove(&fldPlayerInfo, &fieldCollInfo_, blkX, blkY, Speed);
    positionN_ = fldPlayerInfo.nextPos;
}

THUMB void DqvFieldAction::setCollLines(int blkX, int blkY, int collLength, int fixLength)
{
    int sign[4] = { 1, -1, -1, 1 };
    dss::Fix32 base[4];
    base[0].value = blkY << 16;
    base[1].value = (blkX + 1) << 16;
    base[2].value = (blkY + 1) << 16;
    base[3].value = blkX << 16;
    for (int i = 0; i < 4; i++) {
        if (fieldCollInfo_.blockColl[i * 2] == 0) {
            fieldCollInfo_.collLine[i].value = base[i].value + ((sign[i] * 6) << 12);
            collFlag_[i] = 0;
        } else {
            fieldCollInfo_.collLine[i].value = base[i].value + ((sign[i] * collLength) << 12);
            collFlag_[i] = 1;
        }
        if (fieldCollInfo_.blockColl[FieldActionCalculate::getDir8RotIdx(i * 2, -1)] == 0
         || fieldCollInfo_.blockColl[FieldActionCalculate::getDir8RotIdx(i * 2, -2)] == 0
         || fieldCollInfo_.blockColl[FieldActionCalculate::getDir8RotIdx(i * 2, 1)] == 0
         || fieldCollInfo_.blockColl[FieldActionCalculate::getDir8RotIdx(i * 2, 2)] == 0) {
            fieldCollInfo_.fixLine[i].value = base[i].value + ((sign[i] * 6) << 12);
            collFlag_[i] = 0;
        } else {
            fieldCollInfo_.fixLine[i].value = base[i].value + ((sign[i] * fixLength) << 12);
            collFlag_[i] = 1;
        }
    }
}

int DqvFieldAction::blockType_[9];
FieldCollInfo DqvFieldAction::fieldCollInfo_;
dss::Fix32Vector3 DqvFieldAction::positionN_;
dss::Fix32Vector3 DqvFieldAction::speed_;

THUMB void DqvFieldAction::setBridgeCollLines(int blkX, int blkY, int collLength, int fixLength)
{
    if (blockType_[8] == 0xe) {
        fieldCollInfo_.collLine[0] = dss::Fix32((long)(blkY * 16 + collLength));
        fieldCollInfo_.collLine[1] = dss::Fix32((long)(blkX * 16 + 7));
        fieldCollInfo_.collLine[2] = dss::Fix32((long)(blkY * 16 + 16 - collLength));
        fieldCollInfo_.collLine[3] = dss::Fix32((long)(blkX * 16 + 9));
        fieldCollInfo_.fixLine[0] = dss::Fix32((long)(blkY * 16 + fixLength));
        fieldCollInfo_.fixLine[1] = dss::Fix32((long)(blkX * 16 + 7));
        fieldCollInfo_.fixLine[2] = dss::Fix32((long)(blkY * 16 + 16 - fixLength));
        fieldCollInfo_.fixLine[3] = dss::Fix32((long)(blkX * 16 + 9));
        return;
    }
    int sign[4] = { 1, -1, -1, 1 };
    dss::Fix32 base[4];
    base[0].value = blkY << 16;
    base[1].value = (blkX + 1) << 16;
    base[2].value = (blkY + 1) << 16;
    base[3].value = blkX << 16;
    int worldNo = fld::FieldStage::getSingleton()->getFieldData()->m_cell_map.getWorldNo(blkX, blkY);
    for (int i = 0; i < 4; i++) {
        if (blockType_[i * 2] == 8 || blockType_[i * 2] == 9) {
            fieldCollInfo_.collLine[i].value = base[i].value + ((sign[i] * 9) << 12);
        } else {
            fieldCollInfo_.collLine[i].value = base[i].value + ((sign[i] * collLength) << 12);
        }
        if (getBridgeSide(i, worldNo) == 1) {
            fieldCollInfo_.fixLine[i].value = fieldCollInfo_.collLine[i].value = base[i].value + ((sign[i] * 9) << 12);
        } else {
            fieldCollInfo_.fixLine[i].value = base[i].value + ((sign[i] * fixLength) << 12);
        }
    }
}

THUMB int DqvFieldAction::getBridgeSide(int side, int worldNo)
{
    if (blockType_[8] != 7) {
        return 0;
    }
    short ano = fld::FieldStage::getSingleton()->getFieldData()->m_cell_map.m_tex[worldNo].ano;
    int hit = 0;
    switch (data_0209d6cc.getFieldType()) {
    case 3:
        switch (ano) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            hit = 1;
            break;
        }
        break;
    case 1:
    case 2:
        switch (ano) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 0x20:
        case 0x21:
        case 0x22:
            hit = 1;
            break;
        }
    default:
        switch (ano) {
        case 6:
        case 7:
        case 8:
        case 11:
            hit = 1;
            break;
        }
        break;
    }
    if (hit == 1) {
        if (blockType_[FieldActionCalculate::getDir8RotIdx(side * 2, -1)] == 8
         || blockType_[FieldActionCalculate::getDir8RotIdx(side * 2, 1)] == 8) {
            return 1;
        }
    }
    if (blockType_[side * 2] == 0xe) {
        return 1;
    }
    return 0;
}

THUMB void DqvFieldAction::balloonMove(dss::Fix32 speed, dss::Fix32 diagSpeed, int dirIdx)
{
    dss::Fix32Vector3 balVec[8] = {
        dss::Fix32Vector3(balSpeed * 0, balSpeed * -1, 0L),
        dss::Fix32Vector3(balXSpeed * 1, balYSpeed * -1, 0L),
        dss::Fix32Vector3(balSpeed * 1, balSpeed * 0, 0L),
        dss::Fix32Vector3(balXSpeed * 1, balYSpeed * 1, 0L),
        dss::Fix32Vector3(balSpeed * 0, balSpeed * 1, 0L),
        dss::Fix32Vector3(balXSpeed * -1, balYSpeed * 1, 0L),
        dss::Fix32Vector3(balSpeed * -1, balSpeed * 0, 0L),
        dss::Fix32Vector3(balXSpeed * -1, balYSpeed * -1, 0L),
    };
    int padInput = unkfunc_dqv_ov005_02130e54()->player_.padInput_;
    int dirInput = unkfunc_dqv_ov005_02130e54()->player_.dirInput_;
    if (dirIdx != -1) {
        dirIdx_ = dirIdx;
        speed_ = balVec[dirIdx] * speed;
    } else if (padInput != 0) {
        dirIdx_ = (dirInput / 0x2000) & 7;
        if (dirIdx_ % 2 == 0) {
            speed_ = balVec[dirIdx_] * speed;
        } else {
            speed_ = balVec[dirIdx_] * diagSpeed;
        }
    }
    positionN_ = position_ + speed_;
}

THUMB int DqvFieldAction::checkGetOffButton()
{
    if (dss::g_Pad.edge() & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X)) {
        if (unkvirt_10() == 1) {
            return 1;
        }
        FieldWindowSystem::getSingleton()->openCommonMessage();
        FieldWindowSystem::getSingleton()->addCommonMessage(0xc4290);
    }
    return 0;
}

THUMB int DqvFieldAction::unkvirt_10()
{
    int id;
    int index = fld::FieldStage::getSingleton()->getSearchSymbolAttach(position_, &id);
    if (index >= 0 && id != 0) {
        return 0;
    }
    int blkX = position_.vx.value / 0x10000;
    int blkY = position_.vy.value / 0x10000;
    switch (fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY)) {
    case 1:
    case 2:
    case 3:
    case 0xe:
        return 1;
    case 7: {
        int worldNo = fld::FieldStage::getSingleton()->getFieldData()->m_cell_map.getWorldNo(blkX, blkY);
        if (fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY - 1) == 8
         || fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY - 1) == 9
         || getBridgeSide(0, worldNo) == 1) {
            if (position_.vy.value < ((blkY * 16 + 9) << 12)) {
                return 0;
            }
        }
        if (fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY + 1) == 8
         || fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY + 1) == 9
         || getBridgeSide(2, worldNo) == 1) {
            if (position_.vy.value > (((blkY + 1) * 16 - 9) << 12)) {
                return 0;
            }
        }
        if (fld::FieldStage::getSingleton()->getBlockAttr2(blkX + 1, blkY) == 8
         || fld::FieldStage::getSingleton()->getBlockAttr2(blkX + 1, blkY) == 9
         || getBridgeSide(1, worldNo) == 1) {
            if (position_.vx.value > (((blkX + 1) * 16 - 9) << 12)) {
                return 0;
            }
        }
        if (fld::FieldStage::getSingleton()->getBlockAttr2(blkX - 1, blkY) == 8
         || fld::FieldStage::getSingleton()->getBlockAttr2(blkX - 1, blkY) == 9
         || getBridgeSide(3, worldNo) == 1) {
            if (position_.vx.value < ((blkX * 16 + 9) << 12)) {
                return 0;
            }
        }
        return 1;
    }
    }
    return 0;
}
