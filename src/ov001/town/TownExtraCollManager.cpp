// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownExtraCollManager.cpp, changed to DQV's
// DQV turns the boxes with the character's direction (no sizes per
// character any more) and keeps rectangles pushed objects may not enter.
#pragma ipa file
#include "ov000/town/TownExtraCollManager.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"

dss::Fix32 TownExtraCollManager::sleepCharaW;
dss::Fix32 TownExtraCollManager::sleepCharaH;
dss::Fix32 TownExtraCollManager::sleepCharaY;
static const dss::Fix32 unusedR1(0x333);
static const dss::Fix32 unusedR2(0x99a);

THUMB TownExtraCollManager* TownExtraCollManager::getSingleton()
{
    static TownExtraCollManager townExtraCollManager;
    return &townExtraCollManager;
}

THUMB void TownExtraCollManager::setup()
{
    for (int i = 0; i < EXTRA_COLL_COUNT_MAX; i++) {
        extraCollData_[i].id = -1;
    }
    sleepCharaW.value = 0x604;
    sleepCharaH.value = 0x85c;
    sleepCharaY.value = 0x800;
    extraCollCount_ = 0;
    rectCount_ = 0;
}

THUMB void TownExtraCollManager::resetCharaColl(int charaNo, int type)
{
    for (int i = 0; i < EXTRA_COLL_COUNT_MAX; i++) {
        if (extraCollData_[i].type == type && extraCollData_[i].id == charaNo) {
            extraCollData_[i].flag = 0;
            int objectId = extraCollData_[i].objectId;
            TownStageManager* stage = TownStageManager::getSingleton();
            coll_EraseObjId(stage->stage_.m_fld.m_coll, objectId);
        }
    }
}

THUMB void TownExtraCollManager::addCharacterColl(int ctrl, int type)
{
    dss::Fix32Vector3 vec;
    vec.vx.value = vec.vy.value = vec.vz.value = 0x1000;
    vec /= 3;
    static const dss::Fix32 bigRockR(0x119a);
    int charaNo = TownCharacterManager::getSingleton()->getCharaIndex(ctrl);
    dss::Fix32Vector3 pos(TownCharacterManager::getSingleton()->getPosition(ctrl));
    if (charaNo == 0x5a) {
        return;
    }
    if (g_cmnPartyInfo.collFlag_ == 1) {
        vec = dss::Fix32Vector3(g_cmnPartyInfo.collVec_);
    }
    short dir = TownCharacterManager::getSingleton()->getDirection(ctrl);
    for (int i = 0; i < EXTRA_COLL_COUNT_MAX; i++) {
        if (extraCollData_[i].type == TownCharacterBase::TOWN_CHARACTER_MONSTER && extraCollData_[i].id == ctrl && extraCollData_[i].flag == 0) {
            extraCollData_[i].flag = 1;
            TownStageManager::getSingleton()->addBoxCollision(pos, dir, vec, extraCollData_[i].objectId);
            return;
        }
    }
    int no = extraCollCount_;
    extraCollData_[no].objectId = -1;
    extraCollData_[no].flag = 1;
    extraCollData_[no].type = TownCharacterBase::TOWN_CHARACTER_MONSTER;
    extraCollData_[no].id = ctrl;
    TownStageManager::getSingleton()->addBoxCollision(pos, dir, vec, extraCollData_[no].objectId);
    extraCollCount_++;
}

THUMB int TownExtraCollManager::isExtraCollChara(int objectNo, int& charaNo)
{
    for (int i = 0; i < extraCollCount_; i++) {
        if (objectNo == extraCollData_[i].objectId) {
            charaNo = extraCollData_[i].id;
            return extraCollData_[i].type;
        }
    }
    return -1;
}

THUMB void TownExtraCollManager::addSleepChara(int charaNo)
{
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 pos;
    pos = TownCharacterManager::getSingleton()->getPosition(charaNo);
    short dir = TownCharacterManager::getSingleton()->getDirection(charaNo);
    vec.vy = sleepCharaY;
    vec.vx = sleepCharaW;
    vec.vz = sleepCharaH;
    if (g_cmnPartyInfo.collFlag_ == 1) {
        vec = dss::Fix32Vector3(g_cmnPartyInfo.collVec_);
    }
    for (int i = 0; i < EXTRA_COLL_COUNT_MAX; i++) {
        if (extraCollData_[i].type == TownCharacterBase::TOWN_CHARACTER_NORMAL && extraCollData_[i].id == charaNo && extraCollData_[i].flag == 0) {
            extraCollData_[i].flag = 1;
            int objectId = extraCollData_[i].objectId;
            TownStageManager* stage = TownStageManager::getSingleton();
            coll_ResetObjId(stage->stage_.m_fld.m_coll, objectId);
            return;
        }
    }
    extraCollCount_++;
    int no = extraCollCount_ - 1;
    extraCollData_[no].objectId = -1;
    extraCollData_[no].flag = 1;
    extraCollData_[no].type = TownCharacterBase::TOWN_CHARACTER_NORMAL;
    extraCollData_[no].id = charaNo;
    TownStageManager::getSingleton()->addBoxCollision(pos, dir, vec, extraCollData_[no].objectId);
}

THUMB void TownExtraCollManager::addMoveColl(int charNo, int type, dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos)
{
    switch (type) {
    case TownCharacterBase::TOWN_CHARACTER_MONSTER:
    case TownCharacterBase::TOWN_CHARACTER_MODEL:
        type = TownCharacterBase::TOWN_CHARACTER_MONSTER;
        break;
    case TownCharacterBase::TOWN_CHARACTER_SLEEP:
        type = TownCharacterBase::TOWN_CHARACTER_NORMAL;
        break;
    }
    for (int i = 0; i < extraCollCount_; i++) {
        if (extraCollData_[i].type == type && extraCollData_[i].id == charNo) {
            TownStageManager::getSingleton()->addMovePosByObjNo(extraCollData_[i].objectId, nowPos, nextPos);
        }
    }
}

THUMB int TownExtraCollManager::isInRect(dss::Fix32Vector3& pos)
{
    for (int i = 0; i < rectCount_; i++) {
        if (rect_[i].range[0] <= pos.vx && pos.vx <= rect_[i].range[1] && rect_[i].range[2] <= pos.vz && pos.vz <= rect_[i].range[3]) {
            return 1;
        }
    }
    return 0;
}

THUMB void TownExtraCollManager::addRect(dss::Fix32 minX, dss::Fix32 maxX, dss::Fix32 minZ, dss::Fix32 maxZ)
{
    dss::Fix32* rect = rect_[rectCount_].range;
    rect[0] = minX;
    rect[1] = maxX;
    rect[2] = minZ;
    rect[3] = maxZ;
    rectCount_++;
}
