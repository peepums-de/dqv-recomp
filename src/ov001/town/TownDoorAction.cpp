// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownDoorAction.cpp, changed to DQV's
#pragma ipa file
#include "ov000/town/TownDoorAction.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov000/town/TownFurnitureControl.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/Commands/CommonCommand.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/sound/Sound.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/cmn/PartyTalk.hpp"

static const dss::Fix32 length(0x1800);

THUMB int TownDoorAction::setup()
{
    dss::Fix32 len;
    len.value = 0x11f4;
    wDoor1_ObjNo_ = -1;
    wDoor2_ObjNo_ = -1;
    sDoor_ObjNo_ = -1;
    tDoor_ObjNo_ = -1;
    doorType_ = DOOR_S;
    openType_ = DOOR_OPEN_KEY;
    doorKeyType_ = KEY_NONE;
    judgeType_ = JUDGE_KEY;
    eventDoorCount_ = 0;
    message_ = 0;
    crackOrin_ = 0;
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    pos.vx += 0x46;
    pos.vz += 0x46;
    pos.vy += 0x64;
    short dirIdx = TownPlayerManager::getSingleton()->getDirection();
    dss::Fix32Vector3 dir;
    TownActionCalculate::getDirByIdx(dirIdx, dir);
    dss::Fix32Vector3 end = pos - dir * len;
    int exitIndex = StageLink::getTownExitIndex();
    coll_GetPolyNoBySurface(TownStageManager::getSingleton()->stage_.m_fld.m_coll, exitIndex, 0);
    int poly;
    int surface[2] = { 0x10000, 0x70000 };
    if (data_020d4678.unk_44 == 1) {
        return -1;
    }
    TownStageManager::getSingleton()->getCrossPolygonOtherSurface(pos, end, surface, 2, &poly, NULL, 0);
    if (poly != -1) {
        int obj = coll_GetObjId(TownStageManager::getSingleton()->stage_.m_fld.m_coll, poly);
        if (obj != -1) {
            int commonId = TownStageManager::getSingleton()->getMapObjCommonId(obj);
            if (isDoorObject(commonId) == true) {
                if (checkOpen(obj, commonId, 1) == false) {
                    return -1;
                }
                int uid = TownStageManager::getSingleton()->getMapObjUid(obj);
                if (uid == 0) {
                    return -1;
                }
                if (doorType_ == DOOR_W) {
                    int obj2 = TownActionCalculate::searchPairWdoor(obj, NULL, NULL);
                    int uid2 = TownStageManager::getSingleton()->getMapObjUid(obj2);
                    TownFurnitureManager::getSingleton()->openDoor(uid);
                    TownFurnitureManager::getSingleton()->openDoor(uid2);
                    TownStageManager::getSingleton()->eraseObject(uid, 1);
                    TownStageManager::getSingleton()->eraseObject(uid2, 1);
                } else {
                    TownFurnitureManager::getSingleton()->openDoor(uid);
                    TownStageManager::getSingleton()->eraseObject(uid, 1);
                }
            }
        }
    }
    return -1;
}

THUMB void TownDoorAction::execute()
{
    if (counter_ == 0) {
        switch (doorType_) {
        case DOOR_S:
            setDoorS(backupObj_);
            Sound::sePlayDirect(0x134);
            break;
        case DOOR_T:
            Sound::sePlayDirect(0x136);
            setDoorT(backupObj_);
            break;
        case DOOR_W:
            setDoorW(backupObj_);
            Sound::sePlayDirect(0x135);
            break;
        }
    }
    counter_++;
}

THUMB int TownDoorAction::update()
{
    int ret = -1;
    int w1 = TownStageManager::getSingleton()->getMapObjUid(wDoor1_ObjNo_);
    int w2 = TownStageManager::getSingleton()->getMapObjUid(wDoor2_ObjNo_);
    int s = TownStageManager::getSingleton()->getMapObjUid(sDoor_ObjNo_);
    int t = TownStageManager::getSingleton()->getMapObjUid(tDoor_ObjNo_);
    switch (doorType_) {
    case DOOR_W:
        if (w1 == 0 || w2 == 0) {
            ret = nextAction_;
        }
        if (w1 != 0 && TownStageManager::getSingleton()->stage_.IsCommonAnimationEnd(w1) == true) {
            TownStageManager::getSingleton()->collEraseObject(wDoor1_ObjNo_);
            TownStageManager::getSingleton()->setSoftErase(wDoor1_ObjNo_);
            TownFurnitureManager::getSingleton()->openDoor(w1);
            ret = nextAction_;
        }
        if (w2 != 0 && TownStageManager::getSingleton()->stage_.IsCommonAnimationEnd(w2) == true) {
            TownStageManager::getSingleton()->collEraseObject(wDoor2_ObjNo_);
            TownStageManager::getSingleton()->setSoftErase(wDoor2_ObjNo_);
            TownFurnitureManager::getSingleton()->openDoor(w2);
            ret = nextAction_;
        }
        break;
    case DOOR_S:
        if (s == 0) {
            ret = nextAction_;
        }
        if (s != 0 && TownStageManager::getSingleton()->stage_.IsCommonAnimationEnd(s) == true) {
            TownStageManager::getSingleton()->collEraseObject(sDoor_ObjNo_);
            TownStageManager::getSingleton()->setSoftErase(sDoor_ObjNo_);
            TownFurnitureManager::getSingleton()->openDoor(s);
            ret = nextAction_;
        }
        break;
    case DOOR_T:
        if (t == 0) {
            return nextAction_;
        }
        if (TownStageManager::getSingleton()->isEndSoftErase(tDoor_ObjNo_)) {
            TownFurnitureManager::getSingleton()->openDoor(t);
            ret = nextAction_;
        }
        break;
    }
    if (ret != -1) {
        TownPlayerManager::getSingleton()->resetMapLink((RESET_EXIT_LOCK_TYPE)1);
        TownPlayerManager::getSingleton()->setRemote(0);
    }
    return ret;
}

THUMB void TownDoorAction::resetDoorObjects()
{
    prev_w1_objNo_ = -1;
    prev_w2_objNo_ = -1;
    prev_s_objNo_ = -1;
    prev_tDoorNo_ = -1;
    wDoor1_ObjNo_ = -1;
    wDoor2_ObjNo_ = -1;
    sDoor_ObjNo_ = -1;
    tDoor_ObjNo_ = -1;
    message_ = 0;
}

THUMB int TownDoorAction::startCheck()
{
    int ret = -1;
    wDoor1_ObjNo_ = -1;
    wDoor2_ObjNo_ = -1;
    sDoor_ObjNo_ = -1;
    tDoor_ObjNo_ = -1;
    message_ = 0;
    if (checkSurface() == true) {
        TownPlayerManager::getSingleton()->lockMapLink((EXIT_LOCK_TYPE)1);
        nextAction_ = TownPlayerManager::getSingleton()->player_.actionType_;
        TownPlayerManager::getSingleton()->setRemote(1);
        ret = ACTION_TYPE_DOOR;
        if (nextAction_ == 0x12) {
            nextAction_ = ACTION_TYPE_WALK;
        }
    } else if (checkObject() == true) {
        TownPlayerManager::getSingleton()->lockMapLink((EXIT_LOCK_TYPE)1);
        nextAction_ = TownPlayerManager::getSingleton()->player_.actionType_;
        TownPlayerManager::getSingleton()->setRemote(1);
        ret = ACTION_TYPE_DOOR;
        if (nextAction_ == 0x12) {
            nextAction_ = ACTION_TYPE_WALK;
        }
    }
    if (message_ == 1) {
        ui_MsgSndSet(0x30);
        int obj = TownStageManager::getSingleton()->coll_.getSearchObjectId();
        int msg = -1;
        int count = 1;
        switch (openType_) {
        case DOOR_NOT_OPEN_KEY:
            if (checkOpenMessage(obj) == true) {
                if (haveKey_ == KEY_NONE) {
                    msg = 0xc45b2;
                } else {
                    msg = 0xc45b4;
                }
            }
            TownStageManager::getSingleton()->coll_.m_surfaceType[1] = -1;
            TownStageManager::getSingleton()->coll_.m_surfaceType[7] = -1;
            break;
        case DOOR_NOT_OPEN_EVENT:
            if (checkOpenMessage(obj) == true) {
                msg = eventMessage_;
            }
            TownStageManager::getSingleton()->coll_.m_surfaceType[1] = -1;
            TownStageManager::getSingleton()->coll_.m_surfaceType[7] = -1;
            break;
        case DOOR_NOT_OPEN_MAP_ID:
            TownStageManager::getSingleton()->collEraseObject(obj);
            break;
        case DOOR_CRACK_ORIN:
            msg = 0xb99e;
            count = 2;
            break;
        }
        if (msg != -1) {
            TownWindowSystem::getSingleton()->openMessage(msg, count);
            cmn::PartyTalk::getSingleton()->setPreMessageNo(msg);
        }
    }
    prev_w1_objNo_ = wDoor1_ObjNo_;
    prev_w2_objNo_ = wDoor2_ObjNo_;
    prev_s_objNo_ = sDoor_ObjNo_;
    prev_tDoorNo_ = tDoor_ObjNo_;
    return ret;
}

THUMB bool TownDoorAction::checkSurface()
{
    dss::Fix32 dist;
    dss::Fix32Vector3 dir;
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 end;
    int surface = TownStageManager::getSingleton()->getHitSurfaceIdByType(1);
    int poly;
    if (surface != -1 || TownStageManager::getSingleton()->getHitSurfaceIdByType(7) != -1) {
        if (surface != -1) {
            dir = TownStageManager::getSingleton()->getHitSurfaceDirByType(1);
            pos = TownStageManager::getSingleton()->getHitSurfacePosByType(1);
            poly = TownStageManager::getSingleton()->coll_.m_surfacePolyNo[1];
        } else {
            dir = TownStageManager::getSingleton()->getHitSurfaceDirByType(7);
            pos = TownStageManager::getSingleton()->getHitSurfacePosByType(7);
            poly = TownStageManager::getSingleton()->coll_.m_surfacePolyNo[7];
        }
        start = pos + dir;
        end = pos - dir * length;
        int hit;
        int surfaces[2] = { 0x10000, 0x70000 };
        TownStageManager::getSingleton()->getCrossPolygonOtherSurface(start, end, surfaces, 2, &hit, NULL, 0);
        if (hit != -1) {
            int obj = coll_GetObjId(TownStageManager::getSingleton()->stage_.m_fld.m_coll, hit);
            if (checkOpen(obj, TownStageManager::getSingleton()->getMapObjCommonId(obj), 1) == true) {
                return true;
            }
        }
    }
    return false;
}

THUMB bool TownDoorAction::checkObject()
{
    int obj = TownStageManager::getSingleton()->coll_.getSearchObjectId();
    int commonId = TownStageManager::getSingleton()->getMapObjCommonId(obj);
    if (commonId == -1) {
        return false;
    }
    return checkOpen(obj, commonId, 0) == true;
}

THUMB bool TownDoorAction::checkOpen(int objNo, int commonId, int noFaceCheck)
{
    if (isDoorObject(commonId) == false) {
        return false;
    }
    int uid = TownStageManager::getSingleton()->stage_.m_fld.GetMapObjUid(objNo);
    if (uid == 0) {
        return false;
    }
    int polyNo = TownStageManager::getSingleton()->coll_.getSearchPolyNo();
    COLL_POLY poly;
    int found = TownStageManager::getSingleton()->stage_.collGetPoly(polyNo, &poly);
    if (noFaceCheck == 0 && found == 1) {
        dss::Fix32Vector3 normal = FldStage::getFx32Vector3(poly.normal);
        dss::Fix32Vector3 rot = TownStageManager::getSingleton()->getMapUidRot(uid);
        dss::Fix32Vector3 dir;
        TownActionCalculate::getDirByIdx(rot.vy.value, dir);
        dss::Fix32 dot = normal * dir;
        if (absInt(dot.value) <= 0xb50) {
            return false;
        }
    }
    openType_ = (DOOR_OPEN_TYPE)getOpenType(objNo);
    if (openType_ != DOOR_OPEN_KEY && openType_ != DOOR_OPEN_EVENT) {
        return false;
    }
    backupObj_ = objNo;
    counter_ = 0;
    return true;
}

THUMB bool TownDoorAction::isDoorObject(int commonId)
{
    bool ret = true;
    switch (commonId) {
    case 0x1130:
        doorKeyType_ = KEY_NONE;
        doorType_ = DOOR_S;
        break;
    case 0x1131:
        doorKeyType_ = KEY_TOUZOKU;
        doorType_ = DOOR_S;
        break;
    case 0x1132:
        doorKeyType_ = KEY_MAHOU;
        doorType_ = DOOR_S;
        break;
    case 0x1133:
    case 0x1134:
    case 0x1135:
        doorKeyType_ = KEY_NONE;
        doorType_ = DOOR_S;
        break;
    case 0x1136:
        doorType_ = DOOR_T;
        doorKeyType_ = KEY_SAIGO;
        break;
    case 0x1137:
        doorKeyType_ = KEY_NONE;
        doorType_ = DOOR_W;
        break;
    case 0x1138:
        doorKeyType_ = KEY_TOUZOKU;
        doorType_ = DOOR_W;
        break;
    case 0x1139:
        doorKeyType_ = KEY_MAHOU;
        doorType_ = DOOR_W;
        break;
    case 0x113a:
    case 0x113b:
    case 0x113c:
        doorKeyType_ = KEY_NONE;
        doorType_ = DOOR_W;
        break;
    default:
        ret = false;
        break;
    }
    return ret;
}

THUMB void TownDoorAction::setDoorT(int objNo)
{
    if (TownStageManager::getSingleton()->stage_.m_fld.GetMapObjUid(objNo) != 0) {
        TownStageManager::getSingleton()->setSoftErase(objNo);
    }
    tDoor_ObjNo_ = objNo;
}

THUMB void TownDoorAction::setDoorS(int objNo)
{
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 dir;
    static const dss::Fix32Vector3 front(0, 0, -1);
    static const dss::Fix32Vector3 side(1, 0, 0);
    dss::Fix32 dot;
    dss::Fix32 unused;
    short rot = TownStageManager::getSingleton()->stage_.getObjectRotIdxY(objNo);
    TownStageManager::getSingleton()->getObjectPos(objNo, 0, &pos);
    TownActionCalculate::getDirByIdx(rot, dir);
    vec = pos - position_;
    dot = vec * dir;
    sDoor_ObjNo_ = objNo;
    if (dot > dss::Fix32(0L)) {
        TownStageManager::getSingleton()->commonAnim(sDoor_ObjNo_, 4);
    } else {
        TownStageManager::getSingleton()->commonAnim(sDoor_ObjNo_, 2);
    }
}

THUMB void TownDoorAction::setDoorW(int objNo)
{
    dss::Fix32Vector3 door1;
    dss::Fix32Vector3 door2;
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 dir;
    dss::Fix32Vector3 cross;
    TownActionCalculate::getDirByIdx(dirIdx_, dir);
    int pair = TownActionCalculate::searchPairWdoor(objNo, &door1, &door2);
    wDoor1_ObjNo_ = objNo;
    wDoor2_ObjNo_ = pair;
    vec = door2 - door1;
    cross = vec % dir;
    if (cross.vy > dss::Fix32(0L)) {
        TownStageManager::getSingleton()->commonAnim(wDoor1_ObjNo_, 4);
        TownStageManager::getSingleton()->commonAnim(wDoor2_ObjNo_, 2);
    } else {
        TownStageManager::getSingleton()->commonAnim(wDoor1_ObjNo_, 2);
        TownStageManager::getSingleton()->commonAnim(wDoor2_ObjNo_, 4);
    }
}

THUMB int TownDoorAction::getOpenType(int objNo)
{
    int uid = TownStageManager::getSingleton()->getMapObjUid(objNo);
    if (uid == 0) {
        return DOOR_NOT_OPEN_MAP_ID;
    }
    for (int i = 0; i < eventDoorCount_; i++) {
        if (uid == eventDoor_[i].uid) {
            DOOR_OPEN_TYPE type = eventDoor_[i].type;
            switch (type) {
            case DOOR_NOT_OPEN_EVENT:
                message_ = 1;
                return eventDoor_[i].type;
            case DOOR_OPEN_EVENT:
            case DOOR_LOCK:
                return eventDoor_[i].type;
            }
        }
    }
    if (data_020d432c.check(0x1a6)) {
        haveKey_ = KEY_SAIGO;
    } else if (data_020d432c.check(0x171)) {
        haveKey_ = KEY_MAHOU;
    } else if (data_020d432c.check(0xa4)) {
        haveKey_ = KEY_TOUZOKU;
    } else {
        haveKey_ = KEY_NONE;
    }
    if (doorKeyType_ <= haveKey_) {
        return DOOR_OPEN_KEY;
    }
    message_ = 1;
    return DOOR_NOT_OPEN_KEY;
}

THUMB bool TownDoorAction::checkOpenMessage(int objNo)
{
    bool ret = false;
    switch (doorType_) {
    case DOOR_W:
        if (objNo != prev_w1_objNo_ && objNo != prev_w2_objNo_) {
            ret = true;
        }
        wDoor1_ObjNo_ = objNo;
        break;
    case DOOR_S:
        if (objNo != prev_s_objNo_) {
            ret = true;
        }
        sDoor_ObjNo_ = objNo;
        break;
    case DOOR_T:
        if (objNo != prev_tDoorNo_) {
            ret = true;
        }
        tDoor_ObjNo_ = objNo;
        break;
    }
    return ret;
}

THUMB void TownDoorAction::setEventDoor(int uid, DOOR_OPEN_TYPE type)
{
    for (int i = 0; i < eventDoorCount_; i++) {
        if (uid == eventDoor_[i].uid) {
            eventDoor_[i].type = type;
            return;
        }
    }
    eventDoor_[eventDoorCount_].uid = uid;
    eventDoor_[eventDoorCount_].type = type;
    eventDoorCount_++;
}

THUMB void TownDoorAction::scriptOpen(int uid1, int uid2, int type)
{
    int obj1;
    int obj2;
    scriptDoor1Uid_ = uid1;
    scriptDoor2Uid_ = uid2;
    obj1 = TownStageManager::getSingleton()->getObjectIDfromMapUid(scriptDoor1Uid_);
    if (scriptDoor2Uid_ != 0) {
        obj2 = TownStageManager::getSingleton()->getObjectIDfromMapUid(scriptDoor2Uid_);
    }
    switch (type) {
    case 0:
        scriptType_ = DOOR_OPEN;
        TownStageManager::getSingleton()->commonAnim(obj1, 2);
        setDoorFlag(scriptDoor1Uid_, scriptType_, true);
        if (uid2 == 0) {
            break;
        }
        setDoorFlag(scriptDoor2Uid_, DOOR_OPEN, true);
        TownStageManager::getSingleton()->commonAnim(obj2, 4);
        return;
    case 1:
        scriptType_ = DOOR_OPEN;
        setDoorFlag(scriptDoor1Uid_, scriptType_, true);
        TownStageManager::getSingleton()->commonAnim(obj1, 4);
        if (uid2 == 0) {
            break;
        }
        setDoorFlag(scriptDoor2Uid_, scriptType_, true);
        TownStageManager::getSingleton()->commonAnim(obj2, 2);
        return;
    case 2:
        scriptType_ = DOOR_CLOSE;
        setDoorFlag(scriptDoor1Uid_, scriptType_, true);
        TownStageManager::getSingleton()->commonAnim(obj1, 7);
        if (uid2 == 0) {
            break;
        }
        setDoorFlag(scriptDoor2Uid_, scriptType_, true);
        TownStageManager::getSingleton()->commonAnim(obj2, 6);
        return;
    case 3:
        scriptType_ = DOOR_CLOSE;
        setDoorFlag(scriptDoor1Uid_, scriptType_, true);
        TownStageManager::getSingleton()->commonAnim(obj1, 6);
        if (uid2 == 0) {
            break;
        }
        setDoorFlag(scriptDoor2Uid_, scriptType_, true);
        TownStageManager::getSingleton()->commonAnim(obj2, 7);
        return;
    case 4:
        scriptType_ = DOOR_OPEN;
        TownStageManager::getSingleton()->commonAnim(obj1, 1);
        setDoorFlag(scriptDoor1Uid_, scriptType_, false);
        if (scriptDoor2Uid_ != 0) {
            TownStageManager::getSingleton()->commonAnim(obj2, 1);
            setDoorFlag(scriptDoor2Uid_, scriptType_, false);
        }
        scriptDoor1Uid_ = 0;
        scriptDoor2Uid_ = 0;
        return;
    case 5:
        scriptType_ = DOOR_CLOSE;
        TownStageManager::getSingleton()->commonAnim(obj1, 1);
        setDoorFlag(scriptDoor1Uid_, scriptType_, false);
        if (scriptDoor2Uid_ != 0) {
            TownStageManager::getSingleton()->commonAnim(obj2, 1);
            setDoorFlag(scriptDoor2Uid_, scriptType_, false);
        }
        scriptDoor1Uid_ = 0;
        scriptDoor2Uid_ = 0;
        break;
    }
}

THUMB bool TownDoorAction::scriptEnd()
{
    bool ret = true;
    if (scriptDoor1Uid_ != 0) {
        if (TownStageManager::getSingleton()->isCommonAnimationEnd(scriptDoor1Uid_) == false) {
            ret = false;
        } else {
            if (scriptType_ == DOOR_OPEN) {
                TownFurnitureControlManager::getSingleton()->setFurnitureFade(scriptDoor1Uid_, 0xf, 1, 0);
            }
            scriptDoor1Uid_ = 0;
        }
    }
    if (scriptDoor2Uid_ != 0) {
        if (TownStageManager::getSingleton()->isCommonAnimationEnd(scriptDoor2Uid_) == false) {
            ret = false;
        } else {
            if (scriptType_ == DOOR_OPEN) {
                TownFurnitureControlManager::getSingleton()->setFurnitureFade(scriptDoor2Uid_, 0xf, 1, 0);
            }
            scriptDoor2Uid_ = 0;
        }
    }
    return ret;
}

THUMB void TownDoorAction::setDoorFlag(int uid, int type, bool flag)
{
    TownStageManager::getSingleton()->setCollision(uid, 0);
    int obj = TownStageManager::getSingleton()->getObjectIDfromMapUid(uid);
    if (type == DOOR_OPEN) {
        TownStageManager::getSingleton()->collEraseMapUid(uid);
        TownFurnitureManager::getSingleton()->openDoor(uid);
        TownStageManager::getSingleton()->stage_.setAlpha(obj, 0x1f);
        if (flag == false) {
            TownStageManager::getSingleton()->setCollision(uid, 1);
        }
    }
    if (type == DOOR_CLOSE) {
        if (flag == true) {
            TownFurnitureControlManager::getSingleton()->setFurnitureFade(uid, 0xf, 0, 0);
            TownStageManager::getSingleton()->stage_.setAlpha(obj, 0);
        } else {
            TownStageManager::getSingleton()->stage_.setAlpha(obj, 0x1f);
        }
        TownStageManager::getSingleton()->setCollisionObject(uid);
        TownFurnitureManager::getSingleton()->closeDoor(uid);
    }
}

