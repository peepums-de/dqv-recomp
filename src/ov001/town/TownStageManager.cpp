// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownStageManager.cpp, changed to DQV's
// DQV dropped the town data (back colours, RGB rate) and the map effect
// here, added a collision filter and queues of map object animations.
#pragma ipa file
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownExtraCollManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownExtraMapObjManager.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/status/StageStatus.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/FileLoader.hpp"
#include "ov000/town/TownCharacterManager.hpp"


static dss::Fix32 radius(1.5f);
extern const char* TOWN_MAP_PATH;

// reproduce two items of the original .data layout (DQV's .data comes out in
// the reverse order: 0.43f, 0.0f, radius's 1.5f, then TOWN_MAP_PATH)
THUMB dss::Fix32 TownStageManager::unkfunc_dataPad1()
{
    return dss::Fix32(0.0f);
}

THUMB dss::Fix32 TownStageManager::unkfunc_dataPad0()
{
    return dss::Fix32(0.43f);
}

// inline: no key function, so both vtables come with the constructor
THUMB inline bool TownCollisionFilter::isTarget(fld::FLDObject* fld, int objectId)
{
    switch (fld->GetMapObjCommonId(objectId)) {
    case 0x1130:
    case 0x1131:
    case 0x1132:
    case 0x1133:
    case 0x1134:
    case 0x1135:
    case 0x1136:
    case 0x1137:
    case 0x1138:
    case 0x1139:
    case 0x113a:
    case 0x113b:
    case 0x113c:
        return true;
    }
    return false;
}

THUMB TownStageManager::TownStageManager()
{
}

THUMB TownStageManager::~TownStageManager()
{
}

THUMB TownStageManager* TownStageManager::getSingleton()
{
    static TownStageManager m_singleton;
    return &m_singleton;
}

THUMB void TownStageManager::initialize()
{
    stage_.unkfunc_dqv_0206a8e8(data_020d46f8[1]);
    coll_.filter_ = &filter_;
    coll_.resetEraseSurface();
    if (data_0209d6cc.mapNo_ == 0x163) {
        ownRender_ = 1;
        stage_.setRender(&TownSystem::getSingleton()->renderPart_);
    } else {
        ownRender_ = 0;
    }
    stage_.setPath(TOWN_MAP_PATH);
    stage_.load(data_0209d6cc.getMapName());
    allocFlag_ = 1;
    stopScript_ = 0;
    TownExtraCollManager::getSingleton()->setup();
    g_Stage.setup(data_0209d6cc.getMapName(), data_0209d6cc.mapNo_, data_0209d6cc.mapType_);
    switch (data_0209d6cc.mapNo_) {
    case 10:
    case 0x2e:
    case 0x157:
    case 0x1df:
    case 0x1f9:
    case 0x274:
        stage_.unkfunc_dqv_0206a684(0);
        break;
    default:
        stage_.setup();
        break;
    }
    stage_.setFldColl(&coll_);
    TownCamera::getSingleton()->setLimitL(stage_.getCameraLimitL());
    TownCamera::getSingleton()->setLimitR(stage_.getCameraLimitR());
    if (!g_Stage.isCameraIcon()) {
        TownCamera::getSingleton()->resetAngle();
    }
    for (int i = 0; i < 4; i++) {
        softEraseObjId_[i] = -1;
    }
    softEraseNum_ = 0;
    setClipping(1);
    cmn::CommonEffectLocation::getSingleton()->initialize();
    if (data_020d4678.unk_44 == 0) {
        for (int i = 0; i < 2; i++) {
            data_020f3db8[i].unkfunc_dqv_0214eaa8();
        }
    }
}

THUMB void TownStageManager::terminate()
{
    cmn::CommonEffectLocation::getSingleton()->terminate();
    stage_.cleanup();
    g_Stage.cleanup();
}

THUMB void TownStageManager::execute()
{
    cmn::CommonEffectLocation::getSingleton()->execute();
    execSoftErase();
    execAnimQueue();
    unkfunc_dqv_02128074()->unkfunc_dqv_02128100();
}

THUMB void TownStageManager::draw()
{
    unkfunc_dqv_0214e56c()->execute();
    if (ownRender_ == 0) {
        stage_.draw();
    }
}

THUMB void TownStageManager::unkfunc_dqv_02141be0(int flag)
{
    if (flag) {
        stage_.m_fld.m_flag |= 4;
    } else {
        stage_.m_fld.m_flag &= ~4;
    }
    unkfunc_dqv_02045638()->unk_08 = flag;
}

THUMB bool TownStageManager::isStageExist(char* name)
{
    char path[128];
    dss::sprintf_s(path, sizeof(path), "%s/%s.lz", TOWN_MAP_PATH, name);
    if (dss::g_File.isExist(path, 1)) {
        return true;
    }
    return false;
}

THUMB dss::Fix32Vector3 TownStageManager::compute(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 radius, dss::Fix32 surfaceRad, dss::Fix32 preR, dss::Fix32& height)
{
    coll_.m_playerDirIdx = TownPlayerManager::getSingleton()->getDirection();
    return coll_.compute(nowPos, nextPos, radius, surfaceRad, preR, height);
}

THUMB int TownStageManager::getLinkMapName()
{
    if (getExitIndex() != -1) {
        int mapNo = data_0209d6cc.mapNo_;
        int link = StageLink::getName(mapNo, getExitIndex());
        if (link) {
            return link;
        }
    }
    return 0;
}

THUMB void TownStageManager::setExitPosition(dss::Fix32Vector3* pos, int index)
{
    coll_.setExitPosition(pos, index);
}

THUMB dss::Fix32Vector3 TownStageManager::getMapUidPos(int uid)
{
    dss::Fix32Vector3 ret;
    VecFx32 pos = stage_.getUidPos(uid);
    ret.vx.value = pos.x;
    ret.vy.value = pos.y;
    ret.vz.value = pos.z;
    return ret;
}

THUMB dss::Fix32Vector3 TownStageManager::getMapUidRot(int uid)
{
    int* obj = stage_.GetMapUidObj(uid);
    return *(dss::Fix32Vector3*)stage_.m_fld.GetMapObjRotFX32(*obj);
}

THUMB void TownStageManager::addMapUidPosFX32(int uid, dss::Fix32Vector3& pos)
{
    stage_.m_fld.CollAddPolyPosByMapUid(uid, (VecFx32*)&pos);
    stage_.m_fld.AddMapUidPosFX32(uid, (VecFx32*)&pos);
}

THUMB void TownStageManager::setMapUidPosFX32(int uid, dss::Fix32Vector3& pos)
{
    stage_.m_fld.SetMapUidPosFX32(uid, (VecFx32*)&pos);
}

THUMB dss::Fix32Vector3 TownStageManager::getRiseupPos(int uid, int type)
{
    dss::Fix32Vector3 ret;
    int* obj = stage_.GetMapUidObj(uid);
    switch (type) {
    case 0x44:
        for (int i = 0; i < stage_.pool_counter; i++) {
            int commonId = obj[i] == -1 ? -1 : stage_.m_fld.GetMapObjCommonId(obj[i]);
            if (commonId == 0x13ec) {
                getObjectPos(obj[i], 0, &ret);
                return ret;
            }
        }
        break;
    case 0x20:
        for (int i = 0; i < stage_.pool_counter; i++) {
            int commonId = obj[i] == -1 ? -1 : stage_.m_fld.GetMapObjCommonId(obj[i]);
            if (commonId == 0x76c) {
                getObjectPos(obj[i], 0, &ret);
                return ret;
            }
        }
        break;
    case 0x11:
        for (int i = 0; i < stage_.pool_counter; i++) {
            int commonId = obj[i] == -1 ? -1 : stage_.m_fld.GetMapObjCommonId(obj[i]);
            if (commonId == 0x4b0) {
                getObjectPos(obj[i], 0, &ret);
                return ret;
            }
        }
        break;
    case 0x4a:
        TownExtraMapObjManager::getSingleton()->getPosition(uid, ret);
        break;
    default:
        ret = TownStageManager::getSingleton()->getMapUidPos(uid);
        break;
    }
    return ret;
}

THUMB void TownStageManager::setObjectDraw(int uid, int flag, int frame)
{
    if (flag == 1) {
        stage_.repop(uid);
    }
    stage_.animLocation(uid, flag, frame);
}

THUMB int TownStageManager::getObjectIDfromMapUid(int mapUid)
{
    return *stage_.GetMapUidObj(mapUid);
}

THUMB void TownStageManager::rotObjectUid(int uid, short rot)
{
    dss::Fix32Vector3 vec;
    vec *= 0;
    vec.vy.value = rot;
    stage_.m_fld.setMapUidRotFX32(uid, (VecFx32*)&vec);
}

THUMB void TownStageManager::unkfunc_dqv_02141f10(int surfaceId)
{
    coll_unkfunc_dqv_02059f04(stage_.m_fld.m_coll, surfaceId);
}

THUMB void TownStageManager::unkfunc_dqv_02141f20(int surfaceId)
{
    coll_unkfunc_dqv_02059fa4(stage_.m_fld.m_coll, surfaceId);
}

THUMB bool TownStageManager::addBoxCollision(dss::Fix32Vector3& center, short dir, dss::Fix32Vector3& vec, int& extraId)
{
    switch (stage_.addBoxCollistion(center, dir, vec, extraId, allocFlag_)) {
    case MEMORY_ALLOC_ERROR:
    case ALLOC_MAX_OVER_ERROR:
    case NUM_MAX_OVER_ERROR:
        return false;
    }
    return true;
}

THUMB dss::Fix32Vector3 TownStageManager::getSurfaceDir(int surface)
{
    dss::Fix32Vector3 ret;
    COLL_POLY poly;
    stage_.collGetPoly(coll_GetPolyNoBySurface((COLL_HEADER*)stage_.m_fld.m_coll, surface, 0), &poly);
    ret = FldStage::getFx32Vector3(poly.normal);
    return ret;
}

THUMB bool TownStageManager::checkCrossPolygon(dss::Fix32Vector3 pos0, dss::Fix32Vector3 pos1, int polyNo)
{
    VecFx32 vec0;
    vec0 = FldStage::getVecFx32(pos0);
    VecFx32 vec1;
    vec1 = FldStage::getVecFx32(pos1);
    return coll_.checkCrossPolygon(vec0, vec1, polyNo);
}

THUMB int TownStageManager::checkCrossNumCheckUnder(dss::Fix32Vector3& pos0, dss::Fix32Vector3& pos1, int flag)
{
    VecFx32 vec0;
    vec0 = FldStage::getVecFx32(pos0);
    VecFx32 vec1;
    vec1 = FldStage::getVecFx32(pos1);
    return coll_.checkCrossNumCheckUnder(vec0, vec1, flag);
}

THUMB int TownStageManager::checkCrossNum(dss::Fix32Vector3& pos0, dss::Fix32Vector3& pos1, int flag)
{
    VecFx32 vec0;
    vec0 = FldStage::getVecFx32(pos0);
    VecFx32 vec1;
    vec1 = FldStage::getVecFx32(pos1);
    return coll_.checkCrossNum(vec0, vec1, flag);
}

THUMB int TownStageManager::checkCrossNumEraseSurface(dss::Fix32Vector3& pos0, dss::Fix32Vector3& pos1, int surface, int flag, int& polyNo)
{
    VecFx32 vec0;
    vec0 = FldStage::getVecFx32(pos0);
    VecFx32 vec1;
    vec1 = FldStage::getVecFx32(pos1);
    return coll_.checkCrossNumEraseSurface(vec0, vec1, surface, flag, polyNo);
}

THUMB bool TownStageManager::getSearchPolyDirection(dss::Fix32Vector3& dir)
{
    return getPolyDirection(dir, coll_.getSearchPolyNo());
}

THUMB bool TownStageManager::getPolyDirection(dss::Fix32Vector3& dir, int polyNo)
{
    COLL_POLY poly;
    if (TownStageManager::getSingleton()->stage_.collGetPoly(polyNo, &poly) == -1) {
        return false;
    }
    dir.vx.value = poly.normal.x;
    dir.vy.value = poly.normal.y;
    dir.vz.value = poly.normal.z;
    return true;
}

THUMB int TownStageManager::getHitSurfaceIdByType(int type)
{
    return coll_.getSurfaceByType(type);
}

THUMB dss::Fix32Vector3 TownStageManager::getHitSurfaceDirByType(int type)
{
    dss::Fix32Vector3 ret;
    ret.set(0, 0, 0);
    getPolyDirection(ret, coll_.m_surfacePolyNo[type]);
    return ret;
}

THUMB void TownStageManager::setSoftErase(int objectId)
{
    if (softEraseNum_ < 4) {
        softEraseObjId_[softEraseNum_] = objectId;
        softEraseNum_++;
    }
}

THUMB void TownStageManager::execSoftErase()
{
    for (int i = 0; i < 4; i++) {
        if (softEraseObjId_[i] != -1) {
            int alpha = stage_.m_fld.GetMapObjAlpha(softEraseObjId_[i]) - 2;
            if (alpha <= 0) {
                stage_.eraseObject(stage_.m_fld.GetMapObjUid(softEraseObjId_[i]), 1);
                softEraseObjId_[i] = -1;
                softEraseNum_--;
            } else {
                stage_.setAlpha(softEraseObjId_[i], alpha);
            }
        }
    }
}

THUMB int TownStageManager::isEndSoftErase(int objectId)
{
    int ret = 1;
    for (int i = 0; i < 4; i++) {
        if (objectId == softEraseObjId_[i]) {
            ret = 0;
        }
    }
    return ret;
}

THUMB dss::Fix32Vector3 TownStageManager::getHitSurfacePosByType(int type)
{
    dss::Fix32Vector3 ret;
    ret.set(0, 0, 0);
    stage_.collGetPolygonPos(coll_.m_surfacePolyNo[type], &ret);
    return ret;
}

THUMB int TownStageManager::getExitIndex()
{
    int polyNo = -1;
    int id = coll_.getSurfaceByType(5);
    if (id != -1) {
        return id;
    }
    id = coll_.getSurfaceByType(1);
    if (id != -1) {
        polyNo = coll_.m_surfacePolyNo[1];
    } else {
        id = coll_.getSurfaceByType(7);
        if (id != -1) {
            polyNo = coll_.m_surfacePolyNo[7];
        } else {
            id = coll_.getSurfaceByType(0x10);
            if (id != -1) {
                return id;
            }
        }
    }
    if (id == -1) {
        return -1;
    }
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    if (isPolyFacePosition(polyNo, pos) != 1) {
        id = -1;
    }
    return id;
}

THUMB bool TownStageManager::isPolyFacePosition(int polyNo, dss::Fix32Vector3& playerPos)
{
    dss::Fix32Vector3 pos(playerPos);
    COLL_POLY poly;
    if (stage_.collGetPoly(polyNo, &poly) == 1) {
        if (poly.normal.y != 0) {
            return true;
        }
        dss::Fix32Vector3 v0 = FldStage::getFx32Vector3(poly.bbox[0]);
        dss::Fix32Vector3 v1 = FldStage::getFx32Vector3(poly.bbox[1]);
        v0.vy = v1.vy = 0L;
        dss::Fix32Vector3 vec = v0 - v1;
        if (vec.lengthsq().value > 0x1000) {
            return true;
        }
        pos.vy = 0L;
        if ((pos - v0) * (v0 - v1) > dss::Fix32(0L)) {
            return false;
        }
        if ((pos - v1) * (v1 - v0) > dss::Fix32(0L)) {
            return false;
        }
    }
    return true;
}

THUMB bool TownStageManager::isPolyFacePosition(int polyNo, dss::Fix32Vector3& playerPos, dss::Fix32 len)
{
    dss::Fix32Vector3 pos(playerPos);
    COLL_POLY poly;
    if (stage_.collGetPoly(polyNo, &poly) == 1) {
        dss::Fix32Vector3 v0 = FldStage::getFx32Vector3(poly.bbox[0]);
        dss::Fix32Vector3 v1 = FldStage::getFx32Vector3(poly.bbox[1]);
        v0.vy = v1.vy = 0L;
        dss::Fix32Vector3 vec = v0 - v1;
        pos.vy = 0L;
        if ((pos - v0) * (v0 - v1) > dss::Fix32(0L)) {
            return false;
        }
        if ((pos - v1) * (v1 - v0) > dss::Fix32(0L)) {
            return false;
        }
        dss::Fix32Vector3 normal = FldStage::getFx32Vector3(poly.normal);
        if ((pos - v0) * normal > len) {
            return false;
        }
        return !((pos - v0) * normal < dss::Fix32(0L));
    }
    return false;
}

THUMB int TownStageManager::getObjectPos(int objectId, int index, dss::Fix32Vector3* pos)
{
    return coll_.getObjectPos(objectId, index, pos);
}

THUMB void TownStageManager::addMovePosByObjNo(int objNo, dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos)
{
    dss::Fix32Vector3 move = nextPos - nowPos;
    stage_.addMovePosByObjNo(objNo, move);
}

THUMB int TownStageManager::getCrossPolygonOtherSurface(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int* surface, int count, int* poly, dss::Fix32* dist, int all)
{
    return stage_.getCrossPolygonOtherSurface(start, end, surface, count, poly, dist, all);
}

THUMB void TownStageManager::collEraseMapUid(int uid)
{
    TownPlayerManager::getSingleton()->searchMapUid_ = 0;
    TownPlayerManager::getSingleton()->player_.walkAction_.searchObjectId_ = -1;
    stage_.m_fld.CollEraseMapUid(uid);
}

THUMB void TownStageManager::restartAnimQueue(int uid)
{
    for (int i = 0; i < 4; i++) {
        if (uid == animQueue_[i].uid_) {
            animQueue_[i].index_ = 0;
            setObjectDraw(uid, animQueue_[i].anim_[animQueue_[i].index_], 1);
        }
    }
}

THUMB int TownStageManager::pushAnimQueue(int uid, int anim)
{
    int found = 0;
    int slot = 0;
    for (int i = 0; i < 4; i++) {
        if (uid == animQueue_[i].uid_) {
            return animQueue_[i].push(anim);
        }
        if (animQueue_[i].uid_ == 0 && found == 0) {
            found = 1;
            slot = i;
        }
    }
    if (found == 1) {
        animQueue_[slot].clear();
        animQueue_[slot].uid_ = uid;
        animQueue_[slot].push(anim);
        return 1;
    }
    return 0;
}

THUMB void TownStageManager::execAnimQueue()
{
    for (int i = 0; i < 4; i++) {
        if (animQueue_[i].uid_ != 0 && animQueue_[i].index_ != -1) {
            int objectId = getObjectIDfromMapUid(animQueue_[i].uid_);
            if (objectId == -1) {
                animQueue_[i].clear();
            } else if (isCommonAnimationEnd(animQueue_[i].uid_)) {
                if (animQueue_[i].hasNext() == 1) {
                    setObjectDraw(objectId, animQueue_[i].next(), 0);
                } else {
                    animQueue_[i].clear();
                }
            }
        }
    }
}

const char* TOWN_MAP_PATH = "data/map";
