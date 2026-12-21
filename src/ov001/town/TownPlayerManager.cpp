// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownPlayerManager.cpp, changed to DQV's
// DQV keeps the player's actions as members of player_, moves the party's
// places into main's party base, and runs the frame from another part of
// the town (initialize, setup, execute, the player's actions, the map links
// and draw are called one by one). It drops DQIV's encounter lock, Manya's
// dance, the church messages and the menu talk and search (the search is
// unkfunc_dqv_0213e81c), and adds a script move that follows a map object
// (type 8), a list of map objects the script lets the player search, the
// members' widths from CharacterWidthData and a third damage colour.
// The whole file is Thumb, the inline virtuals it emits too (FLDObject.hpp
// comes first: it has an ARM asm inline).
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "ov000/town/TownPlayerManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownDamageFloor.hpp"
#include "ov000/town/TownExtraMapObjManager.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

static dss::Fix32Vector3 position(0, 0, 0);

THUMB TownPlayerManager::TownPlayerManager()
{
}

THUMB TownPlayerManager* TownPlayerManager::getSingleton()
{
    static TownPlayerManager m_singleton;
    return &m_singleton;
}

THUMB TownPlayerManager::~TownPlayerManager()
{
}

THUMB void TownPlayerManager::initialize()
{
    int i;
    for (i = 0; i < 16; i++) {
        unk_60[i] = 0;
    }
    flagMapLink_ = 0;
    effectPosFlag_ = 0;
    charaColl_ = 1;
    locked_ = 0;
    remoteFlag_ = 0;
    unk_3e78 = 0;
    mapLinkStarted_ = 0;
    unk_3ef8 = 0;
    unk_3efc = 0;
    unk_3f00 = 0;
    partyDraw_.setup();
    exitLock_ = 0;
    cameraRot_ = ROT_NONE;
    prev_cameraRot_ = ROT_NONE;
    txCounter_ = 0;
    scriptColl_ = 0;
    defaultClip_ = 2;
    if (data_0209d6cc.mapNo_ == 0x1c2) {
        defaultClip_ = 0;
    }
    TownStageManager::getSingleton()->setBoxTest(defaultClip_);
    if (data_0209d6cc.mapType_ != data_0209d6cc.prevMapType_) {
        g_cmnPartyInfo.unkfunc_dqv_02015470();
    }
}

THUMB void TownPlayerManager::terminate()
{
    if (!data_0209d6cc.isNextPart(5)) {
        data_0209d6cc.isAreaChange();
        if (unk_3ef0 != 0 && unk_3ef4 == 0) {
            SoundManager::playSe(0x131, 0);
        }
    } else {
        g_cmnPartyInfo.unk_130 = flagMapLink_;
    }
    if (data_0209d6cc.isNextPart(6)) {
        data_020d4478.setFallFlag(0);
    }
    partyDraw_.cleanup();
}

THUMB void TownPlayerManager::execute()
{
    unk_3e78 = 1;
    g_cmnPartyInfo.unk_e4[0] = 0;
    searchMapUid_ = 0;
    g_cmnPartyInfo.prev_position_ = g_cmnPartyInfo.position_;
    if (prev_cameraRot_ != ROT_NONE || cameraRot_ != ROT_NONE) {
        setCameraRot();
    }
    normalExec();
    unkfunc_02133764();
    unkfunc_dqv_0213eb8c();
}

THUMB void TownPlayerManager::unkfunc_dqv_0213d0e8()
{
    if (unk_3e78 == 1 && (locked_ == 0 || unk_3ef8 == 1)) {
        player_.update();
    }
}

THUMB void TownPlayerManager::draw()
{
    setShadow();
    if (effectPosFlag_ == 0) {
        partyDraw_.setPosition(0, g_cmnPartyInfo.position_);
        partyDraw_.setRotate(0, g_cmnPartyInfo.dirIdx_);
        party_.setPosition();
    } else {
        partyDraw_.setPosition(0, effectPos_);
        dss::Fix32Vector3 tempPos(g_cmnPartyInfo.position_);
        g_cmnPartyInfo.position_ = effectPos_;
        partyDraw_.setRotate(0, g_cmnPartyInfo.dirIdx_);
        party_.setPosition();
        g_cmnPartyInfo.position_ = tempPos;
    }
    for (int i = 1; i < partyDraw_.countReal_; i++) {
        partyDraw_.setPosition(i, party_.getMemberPosition(i));
        partyDraw_.setRotate(i, party_.getMemberDirIdx(i));
    }
    party_.resetFixPos();
    partyDraw_.execute();
    partyDraw_.drawMembers();
}

THUMB void TownPlayerManager::setup()
{
    partyDraw_.setExcute(1);
    scriptType_ = 0;
    allShadowReset_ = 1;
    shadowSet_ = 0;
    mapChangeSE_ = 1;
    int exitIndex = StageLink::getTownExitIndex();
    dss::Fix32Vector3 pos;
    if (exitIndex != -1 && data_020d4678.unk_44 == 0 && g_cmnPartyInfo.unk_dqv_9c == 0) {
        TownStageManager::getSingleton()->setExitPosition(&pos, exitIndex);
        status::HaveEquipment::getAbsoluteValue(exitIndex);
        setPosition(pos);
        g_cmnPartyInfo.startPos_ = pos;
        flagMapLink_ = 1;
        dss::Fix32Vector3 dirVec = TownStageManager::getSingleton()->getSurfaceDir(exitIndex);
        if (dirVec.vy <= dss::Fix32(0x333)) {
            short idx = 0;
            TownActionCalculate::getIdxByVec(idx, dirVec);
            g_cmnPartyInfo.setDirIdx(idx);
            exitDirIdx_ = idx;
        }
        exitPos_ = pos;
    }
    player_.setup();
    party_.setup();
    unkfunc_dqv_0213ebd8();
    if (status::g_BattleResult.playerDemolitionMessage_ == 2 && data_020d4678.unk_44 == 1) {
        flagMapLink_ = g_cmnPartyInfo.unk_130;
    } else {
        flagMapLink_ = 1;
    }
    TownStageManager::getSingleton()->coll_.searchClear();
    g_cmnPartyInfo.unk_dqv_9c = 0;
    data_020d4678.unk_44 = 0;
    data_020d4678.menuTalk_ = 0;
    data_020d4678.menuSearch_ = 0;
    data_020d4678.ropeLink_ = 0;
    partyDraw_.setAnimation(1);
    idoMess_ = 0;
    tabiLink_ = 0;
    walkCounter_ = 0;
    unk_3ebc = 0;
    BillboardCharacter::setAllCharaAnim(1);
    if (player_.actionType_ != ACTION_TYPE_FALL) {
        TownCamera::getSingleton()->camera_.m_camera0.setTarget(g_cmnPartyInfo.position_);
        dss::Fix32Vector3 cameraPos = TownCamera::getSingleton()->camera_.m_camera0.getPosition();
        dss::Fix32Vector3 target = TownCamera::getSingleton()->camera_.m_camera0.getTarget();
        dss::Vector3short* now = &TownCamera::getSingleton()->camera_.m_camera0.getAngle();
        dss::Vector3short angle;
        angle.vx = now->vx;
        angle.vy = now->vy;
        angle.vz = now->vz;
        TownCamera::getSingleton()->calculatePursue(angle, cameraPos, target);
        TownCamera::getSingleton()->camera_.m_camera0.setPosition(cameraPos);
    }
}

THUMB void TownPlayerManager::cleanup()
{
    player_.cleanup();
    party_.cleanup();
}

THUMB void TownPlayerManager::unkfunc_02133764()
{
}

THUMB void TownPlayerManager::normalExec()
{
    if (!cmn::PlayerManager::isLock() || unk_3ef8 == 1) {
        g_cmnPartyInfo.unk_c0[1] = 1;
        player_.execute();
        dss::Fix32Vector3 prevPos(g_cmnPartyInfo.prev_position_);
        dss::Fix32Vector3 nextPos(g_cmnPartyInfo.position_);
        if (prevPos != nextPos) {
            switch (player_.actionType_) {
            case ACTION_TYPE_WALK:
            case ACTION_TYPE_ROPE:
            case ACTION_TYPE_KAIDAN:
            case ACTION_TYPE_FRAME_MOVE:
                partyDraw_.setWriggleCharaAll(1);
                break;
            default:
                partyDraw_.setWriggleCharaAll(0);
                break;
            }
            if (isLock()) {
                return;
            }
            walkCounter_++;
            unk_a0++;
            if (unk_a0 >= 0xf0) {
                unk_a0 = 0;
                cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016ea8();
            }
        } else {
            partyDraw_.setWriggleCharaAll(0);
        }
        return;
    }
    dss::Fix32Vector3 pos(getPosition());
    dss::Vector3<short> angle;
    angle.set(0, getDirection(), 0);
    switch (scriptType_) {
    case 8: {
        dss::Fix32Vector3 target = TownStageManager::getSingleton()->getMapUidPos(scriptMapUid_);
        target += scriptMapUidOffset_;
        dss::Fix32Vector3 vec = target - pos;
        setPosition(target);
        TownActionCalculate::getIdxByVec(angle.vy, vec);
        setDirection(angle.vy);
        return;
    }
    case 6:
        if (unkVirtual_20() == 0) {
            setLock(0);
            scriptType_ = 7;
        }
        return;
    case 7:
        return;
    }
    if (scriptType_ != 0) {
        scriptExecute();
    }
    if (scriptRotFlag_ == 1) {
        scriptMove_.execRot(angle);
        setDirection(angle.vy);
        if (scriptMove_.rotUpdate() == 1) {
            scriptRotFlag_ = 0;
        }
    }
    if (player_.actionType_ == ACTION_TYPE_FALL) {
        player_.fallAction_.exitFall();
    }
}

THUMB int TownPlayerManager::mormalMapLink()
{
    int mapNo = TownStageManager::getSingleton()->getLinkMapName();
    if (mapNo == 0) {
        flagIdoLink_ = 0;
        return 0;
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(5) != -1 &&
        TownStageManager::getSingleton()->getHitSurfaceIdByType(6) == -1 && flagIdoLink_ == 0) {
        return 0;
    }
    if (flagMapLink_ == 0) {
        flagMapLink_ = 1;
        if (mapChangeSE_ == 1) {
            unk_3ef0 = 1;
        }
        if (mapNo == 999) {
            int id = StageLink::getSymbolIndex();
            StageLink::setFieldSymbolIndex(id);
            data_0209d6cc.nextFieldType_ = data_020a10f8.getFieldTypeBySurface(id);
            data_0209d6cc.startField();
            setLock(1);
            data_020d4678.idoLinkIn_ = 0;
            data_020d4678.idoLinkOut_ = 0;
            mapLinkStarted_ = 1;
            return 1;
        }
        char name[12];
        data_0209d6cc.getMapNameOf(name, mapNo);
        if (TownStageManager::getSingleton()->isStageExist(name)) {
            StageLink::setTownExitIndex(TownStageManager::getSingleton()->getExitIndex());
            data_0209d6cc.startTown(mapNo);
            setLock(1);
            mapLinkStarted_ = 1;
            return 1;
        }
    }
    return 0;
}

THUMB int TownPlayerManager::execMapLink()
{
    mapLinkStarted_ = 0;
    if (unk_3e78 == 0) {
        return 0;
    }
    int exitIndex = TownStageManager::getSingleton()->getExitIndex();
    if (exitIndex == -1 || exitLock_ != 0) {
        flagMapLink_ = 0;
        flagIdoLink_ = 0;
        return 0;
    }
    if (flagMapLink_ == 0) {
        int type = exitIndex & 0xffff0000;
        if (type == 0x70000 && (exitIndex & 0xfff) >= 300) {
            player_.action16_.unkfunc_dqv_0212fcb4(exitIndex, 0);
            player_.actionType_ = ACTION_TYPE_DQV_16;
            return 1;
        }
        if ((exitIndex & 0xfff) >= 200) {
            if (g_cmnPartyInfo.position_ != g_cmnPartyInfo.prev_position_) {
                player_.action16_.unkfunc_dqv_0212fcb4(exitIndex, 0);
                player_.actionType_ = ACTION_TYPE_DQV_16;
                return 1;
            }
            return 0;
        }
        if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0x10) != -1 &&
            data_020a10f8.startExitLoop(exitIndex)) {
            SoundManager::playSe(0x470, 0);
            flagMapLink_ = 1;
            mapLinkStarted_ = 1;
            return 1;
        }
        if (data_0209d6cc.mapNo_ == 0x51 && type == 0x70000) {
            flagMapLink_ = 1;
            data_020a10f8.setExtraLinkFieldAbsPos(0, (dss::Fix32Vector3*)&data_020d45f8.unk_28, 4);
            if (mapChangeSE_ == 1) {
                unk_3ef0 = 1;
            }
            return 1;
        }
        int ret = data_020a10f8.checkTownMapLink(exitIndex);
        if (ret == 4) {
            return 0;
        }
        if (ret != 0) {
            if (mapChangeSE_ == 1) {
                unk_3ef0 = 1;
            }
            setLock(1);
            flagMapLink_ = 1;
            mapLinkStarted_ = 1;
            return 1;
        }
    }
    return mormalMapLink();
}

THUMB void TownPlayerManager::inputPad(int padDir)
{
    player_.inputPad(padDir);
}

THUMB void TownPlayerManager::inputClear()
{
    player_.inputClear();
}

THUMB void TownPlayerManager::resetParty()
{
    int drawExtra = partyDraw_.unk_dqv_2590;
    status::g_Party.setDisplayMode();
    if (partyDraw_.countReal_ != 0) {
        partyDraw_.cleanup();
        partyDraw_.setup();
        int count = partyDraw_.countReal_;
        for (int i = 0; i < count; i++) {
            partyDraw_.setPosition(i, party_.getMemberPosition(i));
            partyDraw_.setRotate(i, party_.getMemberDirIdx(i));
        }
    }
    unkfunc_dqv_0213ebd8();
    unkVirtual_18();
    partyDraw_.unk_dqv_2590 = drawExtra;
    switch (player_.actionType_) {
    case ACTION_TYPE_SHIP:
        unkVirtual_28();
        break;
    case ACTION_TYPE_IKADA:
        unkVirtual_24();
        break;
    }
}

THUMB void TownPlayerManager::lockMapLink(EXIT_LOCK_TYPE type)
{
    exitLock_ |= type;
}

THUMB void TownPlayerManager::resetMapLink(RESET_EXIT_LOCK_TYPE type)
{
    exitLock_ &= ~type;
}

THUMB void TownPlayerManager::setPosition(dss::Fix32Vector3& pos)
{
    g_cmnPartyInfo.position_ = pos;
}

THUMB dss::Fix32Vector3& TownPlayerManager::getPosition()
{
    return g_cmnPartyInfo.position_;
}

THUMB void TownPlayerManager::setPartyToFirst(dss::Fix32Vector3& pos)
{
    g_cmnPartyInfo.position_ = pos;
    party_.setAllPotition(pos);
}

THUMB void TownPlayerManager::setDirection(short dirIdx)
{
    g_cmnPartyInfo.setDirIdx(dirIdx);
}

THUMB short TownPlayerManager::getDirection()
{
    return g_cmnPartyInfo.dirIdx_;
}

THUMB void TownPlayerManager::setFormation(int frmDir, int charaDir, dss::Fix32 speed)
{
    dss::Fix32Vector3 frmVec;
    short dirIdx = TownActionCalculate::getIdxByParam(charaDir);
    frmVec = TownActionCalculate::getParamVec(frmDir);
    frmVec.normalize();
    frmVec *= TownPlayerAction::walkSpeed;
    setDirection(dirIdx);
    party_.setFormation(frmVec, dirIdx, speed);
    frmVec *= -1;
    TownActionCalculate::getIdxByVec(dirIdx, frmVec);
    party_.frmDirIdx_ = dirIdx;
    frmDirIdx_ = dirIdx;
}

THUMB void TownPlayerManager::setRemote(int flag)
{
    remoteFlag_ = flag;
    if (flag == 1) {
        TownDamageFloor::getSingleton()->check_ = 0;
        TownDamageFloor::getSingleton()->unkfunc_dqv_02015b08();
    }
}

THUMB bool TownPlayerManager::isLock()
{
    if (remoteFlag_ == 1 || cmn::PlayerManager::isLock() == 1) {
        return true;
    }
    return false;
}

THUMB void TownPlayerManager::setLock(int lock)
{
    if (locked_ == 0) {
        partyDraw_.setExcute(0);
        TownCharacterManager::getSingleton()->setAllEventLock(1);
        TownCharacterManager::getSingleton()->eventLockAllChraraAnim();
        partyDraw_.setAnimation(2);
        partyDraw_.setWriggleCharaAll(0);
        TownStageManager::getSingleton()->setBoxTest(0);
        TownDamageFloor::getSingleton()->check_ = 0;
        TownDamageFloor::getSingleton()->unkfunc_dqv_02015b08();
    }
    cmn::PlayerManager::setLock(lock);
    player_.inputClear();
    if (locked_ == 0) {
        partyDraw_.setExcute(1);
        charaColl_ = 1;
        TownCharacterManager::getSingleton()->setAllEventLock(0);
        TownCharacterManager::getSingleton()->restoreCharacterAnim();
        partyDraw_.setAnimation(1);
        TownStageManager::getSingleton()->setBoxTest(defaultClip_);
    }
}

THUMB void TownPlayerManager::setCameraRotToNorth()
{
    switch (cameraRot_) {
    case ROT_TO_NORTH:
    case ROT_TO_NORTH_END:
    case ROT_TO_NORTH_FREE:
        return;
    }
    cameraRot_ = ROT_TO_NORTH;
    setLock(1);
}

THUMB void TownPlayerManager::setCameraRot()
{
    short dirIdx = getDirection();
    short prevDirIdx = dirIdx;
    switch (cameraRot_) {
    case ROT_NONE:
    case ROT_TO_NORTH_END:
    case ROT_TO_NORTH_FREE:
        break;
    case ROT_TO_NORTH: {
        short addAngle = 0;
        if (TownCamera::getSingleton()->setAngleNorth(addAngle) == true) {
            cameraRot_ = ROT_TO_NORTH_END;
            setLock(0);
        } else if (unkfunc_dqv_0214baa8()->unkfunc_dqv_0214c5a4() == 1) {
            data_020de37c.unk_20--;
        }
        if (player_.actionType_ != ACTION_TYPE_ROPE) {
            setDirection(addAngle + dirIdx);
        }
        flagMapLink_ = 1;
        break;
    }
    case ROT_TO_R: {
        bool changed = TownCamera::getSingleton()->rotateR();
        if (TownCamera::getSingleton()->flagRotateR == 1 && player_.actionType_ != ACTION_TYPE_ROPE && changed == true) {
            dirIdx = (unsigned short)(short)(dirIdx - 0x100);
            setDirection(dirIdx);
        }
        break;
    }
    case ROT_TO_L: {
        bool changed = TownCamera::getSingleton()->rotateL();
        if (TownCamera::getSingleton()->flagRotateL == 1 && player_.actionType_ != ACTION_TYPE_ROPE && changed == true) {
            dirIdx = (unsigned short)(short)(dirIdx + 0x100);
            setDirection(dirIdx);
        }
        break;
    }
    }
    prev_cameraRot_ = cameraRot_;
    if (cameraRot_ != ROT_TO_NORTH && cameraRot_ != ROT_TO_NORTH_END) {
        cameraRot_ = ROT_NONE;
    }
    if (dirIdx != prevDirIdx) {
        player_.walkAction_.clearSearch();
    }
}

THUMB void TownPlayerManager::setSimpleMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, int frame)
{
    setLock(1);
    scriptMove_.setActionMove(prev, next);
    scriptMove_.setMoveFrame(frame);
    scriptType_ = 1;
    party_.script_ = 1;
    party_.fixFlag_ = 0;
}

THUMB void TownPlayerManager::setSpeedMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, dss::Fix32 speed)
{
    setLock(1);
    static const dss::Fix32 defaultSpeed(0x66);
    speed = defaultSpeed * speed;
    scriptMove_.setActionMove(prev, next);
    scriptMove_.setMoveSpeed(speed);
    scriptType_ = 1;
    party_.script_ = 1;
    party_.fixFlag_ = 0;
}

THUMB void TownPlayerManager::setJumpMove(dss::Fix32Vector3& endPos, int frame)
{
    dss::Fix32Vector3 pos = getPosition();
    scriptMove_.setJumpMove(pos, endPos, frame);
    scriptType_ = 2;
    for (int i = 0; i < partyDraw_.countReal_; i++) {
        partyDraw_.partyCharacter_[i].setShadowFlag(0);
    }
    setLock(1);
}

THUMB bool TownPlayerManager::isFinish()
{
    return scriptType_ == 0;
}

THUMB void TownPlayerManager::setMapUidMove(int flag, int mapUid, dss::Fix32Vector3& offset)
{
    if (flag == 1) {
        scriptType_ = 8;
        scriptMapUid_ = mapUid;
        scriptMapUidOffset_ = offset;
    } else {
        scriptType_ = 0;
    }
}

THUMB void TownPlayerManager::setCameraRotType(CAMERA_ROT_TYPE type)
{
    if (prev_cameraRot_ != ROT_TO_NORTH && prev_cameraRot_ != ROT_TO_NORTH_END) {
        cameraRot_ = type;
        return;
    }
    if (prev_cameraRot_ == ROT_TO_NORTH_END && type == ROT_NONE) {
        cameraRot_ = ROT_NONE;
    }
}

THUMB bool TownPlayerManager::isIdoLinkPos()
{
    dss::Fix32Vector3 pos = TownStageManager::getSingleton()->getHitSurfacePosByType(5);
    dss::Fix32Vector3 vec = pos - g_cmnPartyInfo.position_;
    vec.vy = 0L;
    vec.normalize();
    dss::Fix32Vector3 dir;
    TownActionCalculate::getDirByIdx(g_cmnPartyInfo.dirIdx_, dir);
    dss::Fix32 dot = vec * dir;
    return dot.value >= 0x424;
}

THUMB int TownPlayerManager::getDamageColor(int type)
{
    switch (type) {
    case 1:
        return TownPartyDraw::colorDoku;
    case 0:
        return TownPartyDraw::colorBarrier;
    case 2:
        return TownPartyDraw::color_dqv_0214ee08;
    }
    return 0x7fff;
}

THUMB void TownPlayerManager::setShadow()
{
    static const dss::Fix32 fixMax(0x2cd);
    static const dss::Fix32 shadowHeight(0x5000);
    if (shadowSet_ == 1) {
        int i;
        int floorPoly = TownStageManager::getSingleton()->coll_.m_floorPolygonNo;
        dss::Fix32Vector3 floorPos;
        TownStageManager::getSingleton()->stage_.collGetPolygonPos(floorPoly, &floorPos);
        allShadowReset_ = 0;
        dss::Fix32Vector3 position(g_cmnPartyInfo.position_);
        for (i = 0; i < getPartyCount(); i++) {
            dss::Fix32Vector3 pos = party_.getMemberPosition(i);
            if (position.vx == pos.vx && position.vz == pos.vz) {
                if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0) == -1 || floorPoly == -1) {
                    partyDraw_.partyCharacter_[i].setShadowAlpha(0);
                } else {
                    floorPos.vx = pos.vx;
                    floorPos.vz = pos.vz;
                    partyDraw_.partyCharacter_[i].setShadowPos(&floorPos);
                    dss::Fix32 vol = (shadowHeight - (pos.vy - floorPos.vy)) / shadowHeight * 12;
                    if (vol < dss::Fix32(0L)) {
                        vol = 0L;
                    }
                    int alpha = vol.value / 4096;
                    alpha = (unsigned char)alpha;
                    alpha = status::BaseStatus::getClampValue(0, alpha, 12);
                    partyDraw_.partyCharacter_[i].setShadowAlpha(alpha);
                    partyDraw_.partyCharacter_[i].setShadowStay(0);
                }
            }
        }
    } else if (allShadowReset_ == 0) {
        partyDraw_.partyCharacter_[0].setShadowStay(1);
        partyDraw_.partyCharacter_[0].setShadowAlpha(12);
        int floorPoly = TownStageManager::getSingleton()->coll_.m_floorPolygonNo;
        dss::Fix32Vector3 floorPos;
        TownStageManager::getSingleton()->stage_.collGetPolygonPos(floorPoly, &floorPos);
        allShadowReset_ = 1;
        dss::Fix32Vector3 position(g_cmnPartyInfo.position_);
        for (int i = 1; i < getPartyCount(); i++) {
            dss::Fix32Vector3 pos = party_.getMemberPosition(i);
            int value = pos.vy.value - floorPos.vy.value;
            if (value >= 0 && value < 0x3c) {
                partyDraw_.partyCharacter_[i].setShadowStay(1);
                partyDraw_.partyCharacter_[i].setShadowAlpha(12);
            } else {
                allShadowReset_ = 0;
            }
        }
    }
}

THUMB void TownPlayerManager::checkMenuAction(int action)
{
    setRemote(1);
    switch (action) {
    case cmn::MENU_RURA_SUCCESS:
        player_.actionType_ = ACTION_TYPE_RURA;
        partyDraw_.setExcute(0);
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        player_.ruraAction_.startCheck();
        break;
    case cmn::MENU_RURA_FAILED:
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        player_.ruraFailedAction_.startCheck();
        player_.actionType_ = ACTION_TYPE_RURA_FAILED;
        break;
    case cmn::MENU_TALK:
        player_.actionType_ = ACTION_TYPE_HENGE;
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        player_.action14_.unkfunc_dqv_0212faa0();
        break;
    case cmn::MENU_SEARCH:
        player_.actionType_ = ACTION_TYPE_SORATOBU;
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        player_.action13_.unkfunc_dqv_0212f96c();
        break;
    case 8:
        data_020d4478.unkfunc_dqv_02032474(data_020d45f8.unk_7c);
        player_.actionType_ = ACTION_TYPE_RURA;
        partyDraw_.setExcute(0);
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        player_.ruraAction_.startCheck();
        break;
    case 9:
        data_020a13f8 = 1;
        player_.actionType_ = ACTION_TYPE_RURA;
        partyDraw_.setExcute(0);
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        player_.ruraAction_.startCheck();
        break;
    case 12:
        setRemote(1);
        player_.actionType_ = ACTION_TYPE_DQV_16;
        player_.action16_.unkfunc_dqv_0212fcb4(0, 1);
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        break;
    }
}

THUMB void TownPlayerManager::scriptExecute()
{
    dss::Fix32Vector3 nowPos = getPosition();
    dss::Fix32Vector3 nextPos = nowPos;
    short dirIdx = getDirection();
    scriptMove_.execMove(nextPos);
    if (rotLock_ == 1) {
        setDirection(dirIdx);
    } else if (nextPos != nowPos) {
        dss::Fix32Vector3 vec = nextPos - nowPos;
        short idx = getDirection();
        TownActionCalculate::getIdxByVec(idx, vec);
        setDirection(idx);
    }
    int coll = scriptColl_;
    if ((coll & 2) || (coll & 1)) {
        TownStageManager::getSingleton()->characoterColl(nowPos, nextPos, TownPlayerAction::collR, &nextPos, coll);
    }
    if (scriptColl_ & 4) {
        dss::Fix32Vector3 collPos(nextPos);
        TownCharacterManager::getSingleton()->characterColl(nowPos, nextPos, TownPlayerAction::townCharaR);
        if (nextPos != collPos) {
            nextPos = nowPos;
            scriptMove_.unkfunc_dqv_02029eac();
            scriptType_ = 6;
            unkVirtual_1c();
        }
    }
    setPosition(nextPos);
    if (player_.actionType_ == ACTION_TYPE_IKADA) {
        player_.ikadaAction_.setIkadaPosition(nextPos);
    }
    if (scriptType_ == 4) {
        player_.ikadaAction_.setIkadaPosition(nextPos);
    }
    if (scriptMove_.moveUpdate() == 1) {
        party_.script_ = 0;
        party_.fixFlag_ = 0;
        switch (scriptType_) {
        case 2:
            partyDraw_.partyCharacter_[0].setShadowFlag(1);
            unkVirtual_1c();
            scriptType_ = 3;
            break;
        case 3:
            if (unkVirtual_20() == 0) {
                scriptType_ = 0;
                setLock(0);
                for (int i = 0; i < partyDraw_.countReal_; i++) {
                    partyDraw_.partyCharacter_[i].setShadowFlag(1);
                }
            }
            break;
        default:
            scriptType_ = 0;
            shadowSet_ = 0;
            setLock(0);
            break;
        }
    }
}

THUMB void TownPlayerManager::setScriptRot(int frame, short idx, int flag)
{
    scriptRotFlag_ = 1;
    dss::Vector3<short> start(0, getDirection(), 0);
    short add;
    if (flag == 0) {
        add = -idx;
    } else {
        add = idx;
    }
    dss::Vector3<short> rot(0, add, 0);
    scriptMove_.setSimpleRot(start, rot, frame);
}

THUMB void TownPlayerManager::setStartEraseParty()
{
    party_.changeAlpha_ = 1;
    for (int i = 1; i < getPartyCount(); i++) {
        partyDraw_.setAlpha(i, 0);
    }
}

THUMB void TownPlayerManager::rizeupSet(int icon)
{
    riseupIndex_ = TownRiseupManager::getSingleton()->setup(icon, getPosition());
}

THUMB bool TownPlayerManager::rizeupEnd()
{
    return TownRiseupManager::getSingleton()->isFinish(riseupIndex_);
}

THUMB int TownPlayerManager::getInpasMapObj()
{
    return player_.walkAction_.getMapUid();
}

THUMB bool TownPlayerManager::getPlayerCopyInfo(int playerNo, dss::Fix32Vector3& pos, short& idx, int& charNo)
{
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < count; i++) {
        if (playerNo == status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_) {
            charNo = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.getIconIndex();
            pos = party_.getMemberPosition(i);
            idx = party_.getMemberDirIdx(i);
            partyDraw_.setAlpha(i, 0);
            return true;
        }
    }
    return false;
}

THUMB void TownPlayerManager::setIkadaSpeedMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, dss::Fix32 speed)
{
    setSpeedMove(prev, next, speed);
    scriptType_ = 4;
}

THUMB void TownPlayerManager::setIkadaFrameMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, int frame)
{
    setSimpleMove(prev, next, frame);
    scriptType_ = 4;
}

THUMB void TownPlayerManager::unkfunc_dqv_0213e748()
{
    scriptType_ = 4;
    player_.actionType_ = ACTION_TYPE_IKADA;
    player_.ikadaAction_.moveMode_ = 0;
}

THUMB void TownPlayerManager::rizeupSetParty(int charaNo, int markNo)
{
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < count; i++) {
        if (charaNo == status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_) {
            TownRiseupManager::getSingleton()->setup(markNo, party_.getMemberPosition(i));
        }
    }
}

THUMB void TownPlayerManager::setVanAndBasha()
{
    partyDraw_.setVanAndBasha();
}

THUMB bool TownPlayerManager::isSaveAndBattleOK()
{
    bool ret = true;
    if (player_.actionType_ == ACTION_TYPE_ROPE || player_.actionType_ == ACTION_TYPE_FALL) {
        ret = false;
    }
    if (!player_.kaidanAction_.isSaveOK()) {
        ret = false;
    }
    return ret;
}

THUMB void TownPlayerManager::unkVirtual_3c()
{
}

THUMB int TownPlayerManager::unkfunc_dqv_0213e81c(int flag)
{
    int uid = TownExtraMapObjManager::getSingleton()->checkFloorMapUid(g_cmnPartyInfo.position_);
    int front = 0;
    if (uid != 0) {
        searchMapUid_ = uid;
        front = 1;
        TownFurnitureManager::getSingleton()->checkObject(uid, 0, front, front);
        if (TownFurnitureManager::getSingleton()->prevCheck_ == 2 || TownFurnitureManager::getSingleton()->prevCheck_ == 3) {
            cmn::PartyTalk::getSingleton()->resetPartyTalk();
            return 1;
        }
    }
    int objectId = player_.walkAction_.searchObjectId_;
    uid = TownStageManager::getSingleton()->getMapObjUid(objectId);
    if (uid == 0) {
        front = 1;
        uid = TownStageManager::getSingleton()->coll_.unk_dqv_15c;
    }
    if (uid != 0) {
        searchMapUid_ = uid;
        if (front == 0 && unkfunc_dqv_0213ea50(uid) == 1) {
            front = 1;
        } else {
            front = 0;
        }
        if (TownFurnitureManager::getSingleton()->checkObject(uid, front, flag, 0)) {
            int commonId = TownStageManager::getSingleton()->getMapObjCommonId(objectId);
            if (commonId == 0xc1c || commonId == 0xd48) {
                player_.walkAction_.searchObjectId_ = -1;
            }
            return 1;
        }
    }
    if (player_.walkAction_.checkMapUidObject(uid) == 1) {
        setLock(1);
        data_020d4678.encountMapUid_ = uid;
        return 1;
    }
    return 0;
}

THUMB int TownPlayerManager::unkfunc_dqv_0213e93c()
{
    if (player_.actionType_ == ACTION_TYPE_ROPE) {
        return 0;
    }
    int surface = player_.walkAction_.idoSurfaceid_;
    if (surface != -1 && TownStageManager::getSingleton()->getHitSurfaceIdByType(6) == -1) {
        TownStageManager::getSingleton()->coll_.m_surfaceType[5] = surface;
        if (isIdoLinkPos() == true) {
            flagIdoLink_ = 1;
            data_020d4678.idoLinkIn_ = 1;
            data_020d4678.idoLinkDirIdx_ = getDirection();
            data_020d4678.idoLinkPos_ = dss::Fix32Vector3(getPosition());
            flagMapLink_ = 0;
            return 1;
        }
    }
    return 0;
}

THUMB bool TownPlayerManager::unkfunc_dqv_0213e9e8()
{
    int surfaceId;
    int polyNo;
    int objectId;
    objectId = player_.walkAction_.searchObjectId_;
    surfaceId = player_.walkAction_.ctrSurfaceId_;
    polyNo = player_.walkAction_.searchPolyNo_;
    dss::Fix32 ctrLen;
    ctrLen = TownPlayerAction::walkCtrLen;
    TownActionCalculate::townCharaColl(g_cmnPartyInfo.position_, surfaceId, objectId, polyNo, ctrLen);
    if (TownActionCalculate::checkTalking(g_cmnPartyInfo.position_, g_cmnPartyInfo.dirIdx_, objectId) == true) {
        return true;
    }
    return false;
}

THUMB bool TownPlayerManager::unkfunc_dqv_0213ea50(int mapUid)
{
    dss::Fix32Vector3 vec = getPosition() - TownStageManager::getSingleton()->getMapUidPos(mapUid);
    vec.vy = 0L;
    vec.normalize();
    dss::Fix32Vector3 dir = TownStageManager::getSingleton()->getMapUidRot(mapUid);
    TownActionCalculate::getDirByIdx(dir.vy.value, dir);
    dss::Fix32 dot = vec * dir;
    return dot.value <= -0x6c3;
}

THUMB int TownPlayerManager::unkVirtual_40()
{
    int front = 0;
    int uid = TownExtraMapObjManager::getSingleton()->checkFloorMapUid(g_cmnPartyInfo.position_);
    if (uid <= 0) {
        uid = player_.walkAction_.searchObjectId_;
        uid = TownStageManager::getSingleton()->getMapObjUid(uid);
        if (uid == 0) {
            uid = TownStageManager::getSingleton()->coll_.unk_dqv_15c;
        } else if (unkfunc_dqv_0213ea50(uid) == 1) {
            front = 1;
        }
    }
    if (uid > 0) {
        if (TownFurnitureManager::getSingleton()->checkCoffer(uid) == 1) {
            return 0;
        }
        if (front == 1) {
            int index = TownFurnitureManager::getSingleton()->getFurnitureIndex(uid);
            if (index != -1 && TownFurnitureManager::getSingleton()->checkRevMessage(index) == 1) {
                return 0;
            }
        }
        for (int i = 0; i < 16; i++) {
            if (uid == unk_60[i]) {
                searchMapUid_ = uid;
                return 1;
            }
        }
        if (unk_3efc <= uid && unk_3f00 >= uid) {
            searchMapUid_ = uid;
            return 1;
        }
    }
    return 0;
}

THUMB void TownPlayerManager::unkfunc_dqv_0213eb8c()
{
    if (player_.action19_.unk_d38 != 0) {
        player_.action19_.unkfunc_dqv_0212a844();
        int count = TownCharacterManager::getSingleton()->townCharacterCount_;
        for (int i = 0; i < count; i++) {
            if (TownCharacterManager::getSingleton()->character_[i]->moveType_ == 0xc) {
                TownCharacterManager::getSingleton()->character_[i]->unkfunc_dqv_0213a028();
            }
        }
    }
}

THUMB void TownPlayerManager::unkfunc_dqv_0213ebd8()
{
    dss::Fix32 defaultWidth(0x666);
    CharacterWidthData::load();
    int count = CharacterWidthData::s_table.count_;
    dss::Fix32 width0;
    dss::Fix32 width1;
    dss::Fix32 width2;
    dss::Fix32 width3;
    for (int i = 0; i < partyDraw_.countReal_; i++) {
        int charaNo = partyDraw_.charaIndex_[i];
        for (int j = 0; j < count; j++) {
            if (charaNo == ((CharacterWidthRecord*)CharacterWidthData::s_table.get(j, CharacterWidthData::s_buffer, CharacterWidthData::s_file, CharacterWidthData::s_arg))->charaNo_) {
                width0 = ((CharacterWidthRecord*)CharacterWidthData::s_table.get(j, CharacterWidthData::s_buffer, CharacterWidthData::s_file, CharacterWidthData::s_arg))->width0_;
                width1 = ((CharacterWidthRecord*)CharacterWidthData::s_table.get(j, CharacterWidthData::s_buffer, CharacterWidthData::s_file, CharacterWidthData::s_arg))->width1_;
                if (width0 == dss::Fix32(0L)) {
                    width0 = defaultWidth;
                }
                if (width1 == dss::Fix32(0L)) {
                    width1 = defaultWidth;
                }
                if (width2 == dss::Fix32(0L)) {
                    width2 = defaultWidth;
                }
                if (width3 == dss::Fix32(0L)) {
                    width3 = defaultWidth;
                }
                party_.unkfunc_dqv_020361d0(i, width0, width1, width2, width3);
                break;
            }
        }
    }
    CharacterWidthData::unload();
}
