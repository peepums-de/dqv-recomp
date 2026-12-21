// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownActionWalk.cpp, changed to DQV's
// DQV keeps what was searched (the map object, the polygon and two of
// TownStageManager's collision values) from frame to frame and forgets it
// when the player turns or moves, collides with town characters through
// TownCharacterManager, checks damage floors after the move, and starts
// more actions from update (DQV's 15, 18, 19, 20; no Henge staff). The
// search and the cure floor moved to TownPlayerManager; there is no
// singleton (TownPlayerManager's player_ keeps it).
#pragma ipa file
#include "ov000/town/TownActionWalk.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownDamageFloor.hpp"
#include "ov000/town/TownExtraMapObjManager.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB int TownActionWalk::setup()
{
    searchObjectId_ = -1;
    ctrSurfaceId_ = -1;
    unk_40 = -1;
    searchPoly_ = -1;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = -1;
    unk_1c = -1;
    unk_44 = 0;
    moveFlag_ = 1;
    collActionFlag_ = -1;
    idoSurfaceid_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(5);
    ctrSurfaceId_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(0xc);
    searchObjectId_ = TownStageManager::getSingleton()->coll_.getSearchObjectId();
    searchPolyNo_ = TownStageManager::getSingleton()->coll_.getSearchPolyNo();
    unk_10 = TownStageManager::getSingleton()->coll_.unk_dqv_15c;
    unk_18 = TownStageManager::getSingleton()->coll_.unk_dqv_158;
    searchPoly_ = TownStageManager::getSingleton()->coll_.m_id;
    return -1;
}

THUMB void TownActionWalk::execute()
{
    unk_1c = unk_18;
    unk_14 = unk_10;
    prevSearchPoly_ = searchPoly_;
    collActionFlag_ = -1;
    moveFlag_ = 0;
    short nowIdx = dirIdx_;
    dss::Fix32Vector3 nowPos = position_;
    TownActionCalculate::normalMove(position_, dirIdx_, TownPlayerAction::walkSpeed);
    dss::Fix32Vector3 nextPos = position_;
    nowPos.vy += TownPlayerAction::collR;
    nextPos.vy += TownPlayerAction::collR;
    if (nowPos.vx.value != nextPos.vx.value || nowPos.vz.value != nextPos.vz.value) {
        moveFlag_ = 1;
    }
#ifdef DQ5_PC
    // Cheats > Walk through walls (towns): the step as the pad asked for it.
    // The stage's collision still runs (it gives the floor's height, and the
    // surfaces the triggers read); only its push back out of walls and
    // people, and its fall off an edge, are left out.
    const bool throughWalls = PC_CheatOn(PC_CHEAT_WALLS) != 0;
    const dss::Fix32Vector3 wantedPos = nextPos;
    if (!throughWalls)
#endif
    TownCharacterManager::getSingleton()->characterColl(nowPos, nextPos, TownPlayerAction::townCharaR);
    collActionFlag_ = TownActionCalculate::townStageColl(nowPos, nextPos, TownPlayerAction::collR, TownPlayerAction::surfaceR, TownPlayerAction::townCharaPreR);
#ifdef DQ5_PC
    if (throughWalls) {
        nextPos.vx = wantedPos.vx;
        nextPos.vz = wantedPos.vz;
        if (collActionFlag_ == 3) {
            collActionFlag_ = -1;
        }
    }
#endif
    if (dirIdx_ != nowIdx) {
        ctrSurfaceId_ = -1;
        idoSurfaceid_ = -1;
        searchPolyNo_ = -1;
        searchObjectId_ = -1;
        searchPoly_ = -1;
    }
    if (nowPos != nextPos) {
        ctrSurfaceId_ = -1;
        idoSurfaceid_ = -1;
        searchPolyNo_ = -1;
        searchObjectId_ = -1;
        searchPoly_ = -1;
        unk_10 = 0;
        unk_18 = -1;
    }
    if (ctrSurfaceId_ == -1) {
        ctrSurfaceId_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(0xc);
    }
    if (idoSurfaceid_ == -1) {
        idoSurfaceid_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(5);
    }
    if (searchObjectId_ == -1) {
        searchObjectId_ = TownStageManager::getSingleton()->coll_.getSearchObjectId();
        searchPolyNo_ = TownStageManager::getSingleton()->coll_.getSearchPolyNo();
    }
    if (unk_10 == 0) {
        unk_10 = TownStageManager::getSingleton()->coll_.unk_dqv_15c;
    }
    if (unk_18 == -1) {
        unk_18 = TownStageManager::getSingleton()->coll_.unk_dqv_158;
    }
    if (searchPoly_ == -1) {
        searchPoly_ = TownStageManager::getSingleton()->coll_.m_id;
    }
    nextPos.vy -= TownPlayerAction::collR;
    nowPos.vy -= TownPlayerAction::collR;
    TownPlayerManager::getSingleton()->player_.kaidanAction_.setPlayerFixPosition(nowPos, nextPos);
    position_ = nextPos;
    TownDamageFloor::getSingleton()->checkDamageFloor(nowPos, nextPos);
}

THUMB int TownActionWalk::update()
{
    int ret;
    if (collActionFlag_ != -1) {
        TownPlayerManager::getSingleton()->player_.fallAction_.setCollFall();
        return collActionFlag_;
    }
    ret = TownPlayerManager::getSingleton()->player_.fallAction_.startCheck();
    if (ret != -1) {
        TownPlayerManager::getSingleton()->player_.fallAction_.setCollFall();
        return ret;
    }
    ret = TownPlayerManager::getSingleton()->player_.kaidanAction_.startCheck();
    if (ret != -1) {
        return ret;
    }
    ret = TownPlayerManager::getSingleton()->player_.subeAction_.startCheck();
    if (ret != -1) {
        return ret;
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(6) != -1) {
        ret = TownPlayerManager::getSingleton()->player_.ropeAction_.startCheck();
        if (ret != -1) {
            return ret;
        }
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0xa) != -1) {
        ret = TownPlayerManager::getSingleton()->player_.shipAction_.startCheck();
        if (ret != -1) {
            return ret;
        }
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0xa) != -1) {
        ret = TownPlayerManager::getSingleton()->player_.ikadaAction_.startCheck();
        if (ret != -1) {
            return ret;
        }
    }
    if (searchObjectId_ != -1 || TownStageManager::getSingleton()->getHitSurfaceIdByType(1) != -1 ||
        TownStageManager::getSingleton()->getHitSurfaceIdByType(7) != -1) {
        ret = TownPlayerManager::getSingleton()->player_.doorAction_.startCheck();
        if (ret != -1) {
            return ret;
        }
    } else {
        TownPlayerManager::getSingleton()->player_.doorAction_.resetDoorObjects();
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0xe) != -1) {
        ret = TownPlayerManager::getSingleton()->player_.action18_.unkfunc_dqv_0212f84c();
        if (ret != -1) {
            return ret;
        }
    }
    ret = TownPlayerManager::getSingleton()->player_.action20_.unkfunc_dqv_0212e210(0);
    if (ret != -1) {
        return ret;
    }
    if (TownPlayerManager::getSingleton()->player_.action19_.unkfunc_dqv_0212b050() == 1) {
        TownPlayerManager::getSingleton()->player_.action19_.unkfunc_dqv_0212b090();
        return ACTION_TYPE_DQV_19;
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(4) != -1) {
        if (unk_44 == 0) {
            TownPlayerManager::getSingleton()->player_.action15_.unkfunc_dqv_0212fd94();
            unk_44 = 1;
            return ACTION_TYPE_BALLON_HORN;
        }
    } else {
        unk_44 = 0;
    }
    return ret;
}

THUMB void TownActionWalk::clearSearch()
{
    ctrSurfaceId_ = -1;
    idoSurfaceid_ = -1;
    searchPolyNo_ = -1;
    searchObjectId_ = -1;
    searchPoly_ = -1;
}

THUMB int TownActionWalk::getMapUid()
{
    int mapUid = TownStageManager::getSingleton()->getMapObjUid(searchObjectId_);
    if (mapUid != 0) {
        TownStageManager::getSingleton()->getObjectPos(searchObjectId_, searchPolyNo_, &searchObjectPos_);
        if (TownActionCalculate::directionCheckByPosition(position_, searchObjectPos_, dirIdx_, 0xc42) == true) {
            return mapUid;
        }
    } else {
        mapUid = TownExtraMapObjManager::getSingleton()->checkFloorMapUid(position_);
    }
    return mapUid;
}

THUMB int TownActionWalk::checkMapUidObject(int mapUid)
{
    return 0;
}
