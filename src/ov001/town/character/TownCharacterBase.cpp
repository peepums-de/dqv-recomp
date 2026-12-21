// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/character/TownCharacterBase.cpp, changed to DQV's
// DQV's range 0x02137ee8-0x0213a148, in DQV's order (its vtable, 0x02151438,
// says which empty function is which). What DQV changes: the character's
// flags are renumbered (no motion lock: rot frame 0x400, voice 0x800; new
// 0x1000-0x8000 for following a map object and a leader), the position and
// script fields are read through references, characters moving on their
// own stand still during a town event, fades go to fadeAlpha_, the move
// setters no longer lift the event lock, and the pushed-object move slides
// along walls and around characters. getAlpha is in another file
// (0x021286a4). unkfunc_resetStatics is gone from DQV's code, but its data
// (resetValue) is still there, and it gives the file DQV's statics layout.
#pragma ipa file
#include "ov000/town/TownCharacter.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Display.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownExtraCollManager.hpp"
#include "ov000/town/TownActionWalk.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov000/Commands/TownCommand.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/Random.hpp"
#include "main/fld/FldStage.hpp"
#include "main/status/BaseStatus.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"

static const dss::Fix32 fixLen(0x333);

int TownCharacterBase::areaCheck_;
int TownCharacterBase::allEventLock_;
int TownCharacterBase::monsterTalk_;

THUMB TownCharacterBase::TownCharacterBase() : collFlag_(1)
{
}

THUMB TownCharacterBase::~TownCharacterBase()
{
}

THUMB void TownCharacterBase::setup(TOWN_CHARACTER& chara)
{
    data_.enable = 1;
    data_.charaIndex = chara.charaIndex;
    data_.dir = chara.dir;
    data_.position = chara.position;
    data_.flag.flag_ = 0;
    simpleMove_.setup();
    moveType_ = MOVE_TYPE_NONE;
    stageColl_ = 0;
    animCounter_ = 0;
    rgbFrame_ = -1;
    mapNo_ = -1;
    fadeAlpha_ = 0x1f;
    switch (CharaData::get(charaData_)->getVoice()) {
    case 0:
        voice_ = cmn::TalkSoundManager::MESSAGESOUND_NONE;
        break;
    case 1:
        voice_ = cmn::TalkSoundManager::MESSAGESOUND_HIGH;
        break;
    case 2:
        voice_ = cmn::TalkSoundManager::MESSAGESOUND_MIDDLE;
        break;
    case 3:
        voice_ = cmn::TalkSoundManager::MESSAGESOUND_LOW;
        break;
    }
    if (TownSystem::getSingleton()->eventCount_.isActive() == 1) {
        setPersonalEventLock(1);
    }
}

THUMB void TownCharacterBase::setDir(int dir)
{
    data_.dir = dir;
}

THUMB int TownCharacterBase::getDir()
{
    return 0;
}

THUMB void TownCharacterBase::setRotation(dss::Vector3<short>& rot)
{
}

THUMB void TownCharacterBase::setDrawDir(unsigned short dir)
{
}

THUMB void TownCharacterBase::setShadow(int flag)
{
}

THUMB void TownCharacterBase::setAnimation(int flag)
{
}

THUMB void TownCharacterBase::setNearCharacter(int flag)
{
}

THUMB void TownCharacterBase::setDisplay(int flag)
{
}

THUMB int TownCharacterBase::isDisplay()
{
    return 0;
}

THUMB void TownCharacterBase::setSleepCharacter(int flag)
{
}

THUMB void TownCharacterBase::setWriggleCharacter(int flag)
{
}

THUMB void TownCharacterBase::setAlpha(unsigned char alpha)
{
}

THUMB void TownCharacterBase::changePose(int set)
{
}

THUMB void TownCharacterBase::restorePose()
{
}

THUMB void TownCharacterBase::requestReload()
{
}

THUMB void TownCharacterBase::unkVirtual_50(int a, int b)
{
}

THUMB int TownCharacterBase::unkVirtual_54()
{
    return 0;
}

THUMB void TownCharacterBase::setBoxTestOff(int flag)
{
}

THUMB void TownCharacterBase::setScale(dss::Fix32 scale)
{
}

THUMB void TownCharacterBase::setScriptData(TOWN_SCRIPT_DATA& script)
{
    script_ = script;
    script_.isEnd = 0;
}

THUMB int TownCharacterBase::isScriptEnd()
{
    return script_.isEnd;
}

THUMB void TownCharacterBase::execWait()
{
    int& counter = script_.counter;
    int& frame = script_.frame;
    int& isEnd = script_.isEnd;
    if ((bool)(data_.flag.flag_ & 0x80) == true) {
        return;
    }
    if (++counter >= frame) {
        isEnd = 1;
    }
}

THUMB void TownCharacterBase::execMove()
{
    if (getTalked() == 1) {
        return;
    }
    dss::Fix32Vector3& position = data_.position;
    dss::Fix32Vector3 oldPos = position;
    dss::Fix32Vector3 newPos = oldPos;
    simpleMove_.execMove(newPos);
    if (TownPlayerManager::getSingleton()->charaColl_ == 1 && collFlag_ == 1) {
        if ((areaCheck_ == 1 && (bool)(data_.flag.flag_ & 1) == true) || areaCheck_ == 0) {
            dss::Fix32Vector3 dirVec = newPos - oldPos;
            dss::Fix32Vector3 playerPos = TownPlayerManager::getSingleton()->getPosition();
            playerPos.vy = newPos.vy;
            dss::Fix32Vector3 vec = playerPos - newPos;
            if (vec.lengthsq().value < ((TownPlayerAction::collR * TownPlayerAction::collR) * 4).value + 0x12c) {
                dirVec.normalize();
                vec.normalize();
                dss::Fix32 dot = vec * dirVec;
                if (dot.value > 0x165) {
                    // DQV: a character this one leads steps back too
                    if (data_.flag.flag_ & 0x4000) {
                        int led = m_talk_enable;
                        TownCharacterManager::getSingleton()->character_[led]->unkfunc_dqv_0213a0f4();
                    }
                    return;
                }
            }
        }
    }
    int stageColl = stageColl_;
    if ((stageColl & 1) || (stageColl & 2)) {
        TownStageManager::getSingleton()->characoterColl(oldPos, newPos, TownPlayerAction::collR, &newPos, stageColl);
    }
    if ((bool)(data_.flag.flag_ & 8) == false) {
        setDir(moveIdx_);
    }
    setPosition(newPos);
    if (stageColl_ & 4) {
        if (TownCharacterManager::getSingleton()->charaToCharaColl(this, 0, 0) == 1) {
            setPosition(oldPos);
            return;
        }
    }
    unk_dqv_158 = 2;
    if (simpleMove_.moveUpdate() != 1) {
        return;
    }
    if (moveType_ == MOVE_TYPE_TO_PARTY) {
        setNextMoveToParty();
        setSimpleMove();
        return;
    }
    moveType_ = MOVE_TYPE_NONE;
    script_.isEnd = 1;
}

THUMB void TownCharacterBase::setPosition(dss::Fix32Vector3& pos)
{
    data_.position = pos;
}

THUMB void TownCharacterBase::execRiseup()
{
    int& type = script_.num[0];
    int& handle = script_.num[1];
    int& counter = script_.counter;
    int& isEnd = script_.isEnd;
    if (counter == 0) {
        dss::Fix32Vector3& position = data_.position;
        handle = TownRiseupManager::getSingleton()->setup(type, position);
    }
    if (TownRiseupManager::getSingleton()->isFinish(handle)) {
        isEnd = 1;
    }
    counter++;
}

THUMB void TownCharacterBase::setColor(int r, int g, int b)
{
}

THUMB void TownCharacterBase::execTremble()
{
    dss::Fix32Vector3& origin = script_.node[0];
    int& direction = script_.num[0];
    int& counter = script_.counter;
    int& frame = script_.frame;
    int& level = script_.num[1];
    int& roop = script_.num[2];
    int n;
    if (roop == 0) {
        roop = 16;
    }
    switch (level) {
    case 0:
        n = 1;
        break;
    case 1:
        n = 2;
        break;
    case 2:
        n = 4;
        break;
    case 3:
        n = 8;
        break;
    }
    if (counter == 0) {
        origin = data_.position;
    }
    dss::Fix32Vector3 pos = origin;
    int val;
    switch (direction) {
    case 0:
        val = pos.vy.value;
        break;
    case 1:
        val = pos.vx.value;
        break;
    case 2:
        val = pos.vz.value;
        break;
    }
    int cycle = roop;
    int current = counter % cycle;
    if (current < cycle / 2) {
        if (current < cycle / 4) {
            val += 0x100 / n;
        } else {
            val -= 0x100 / n;
        }
    } else {
        if (current < cycle * 3 / 4) {
            val -= 0x100 / n;
        } else {
            val += 0x100 / n;
        }
    }
    switch (direction) {
    case 0:
        pos.vy.value = val;
        break;
    case 1:
        pos.vx.value = val;
        break;
    case 2:
        pos.vz.value = val;
        break;
    }
    setPosition(pos);
    if (++counter < frame) {
        return;
    }
    setPosition(origin);
    script_.isEnd = 1;
}

THUMB void TownCharacterBase::setCollFlag(int flag)
{
    collFlag_ = flag;
}

THUMB int TownCharacterBase::getCollFlag()
{
    return collFlag_;
}

THUMB void TownCharacterBase::execute()
{
    if ((bool)(data_.flag.flag_ & 0x80) == true) {
        return;
    }
    if (TownSystem::getSingleton()->eventCount_.isActive() == 1) {
        // DQV: during an event, characters moving on their own stand still
        switch (moveType_) {
        case MOVE_TYPE_AREA:
        case MOVE_TYPE_PURSUE:
        case MOVE_TYPE_PASSIVE:
        case MOVE_TYPE_RANDOM:
        case MOVE_TYPE_REVESE:
            return;
        }
    } else if ((bool)(data_.flag.flag_ & 0x20) == true && (bool)(data_.flag.flag_ & 0x40) == true) {
        data_.flag.flag_ &= ~0x40;
        setDir(swingIdx_);
    }
    switch (moveType_) {
    case MOVE_TYPE_AREA:
        execAreaMove();
        break;
    case MOVE_TYPE_ROOT:
        execRootMove();
        break;
    case MOVE_TYPE_PURSUE:
        execPursueMove();
        break;
    case MOVE_TYPE_TO_PARTY:
    case MOVE_TYPE_SIMPLE_MOVE:
        if (data_.flag.flag_ & 0x4000) {
            // DQV: the position before the step, for unkfunc_dqv_0213a0f4
            unk_dqv_114 = data_.position;
            if (unk_dqv_158 == 1) {
                break;
            }
        }
        execMove();
        break;
    case MOVE_TYPE_JUMP:
        jumpMove();
        break;
    case MOVE_TYPE_PASSIVE:
        execMovePassive();
        break;
    case MOVE_TYPE_RANDOM:
        execMoveRandom();
        break;
    case MOVE_TYPE_REVESE:
        execMoveReverse();
        break;
    case MOVE_TYPE_WAIT:
        execMoveWait();
        break;
    case MOVE_TYPE_FOLLOW_MAP_UID:
        unkfunc_dqv_0213a028();
        break;
    }
    if ((bool)(data_.flag.flag_ & 0x10) == true) {
        dss::Vector3<short> angle;
        angle.vy = getDir();
        simpleMove_.execRot(angle);
        setDir(angle.vy);
        if (simpleMove_.rotUpdate() == 1) {
            data_.flag.flag_ &= ~0x10;
        }
    }
    if (changeAlphaType_ != CHANGE_NONE) {
        changeAlpha();
    }
    if (rgbFrame_ == -1) {
        return;
    }
    changeRGB();
}

THUMB void TownCharacterBase::changeRGB()
{
    if (rgbFrame_ >= 0) {
        switch (rgbChangeType_) {
        case RGB_CHANGE1:
            setRGB += addRGB;
            setPaletteRate(setRGB.vx, setRGB.vy, setRGB.vz);
            break;
        case RGB_CHANGE2: {
            unsigned char r = setRGB.vx.value / 4096;
            unsigned char g = setRGB.vy.value / 4096;
            unsigned char b = setRGB.vz.value / 4096;
            dss::Fix32 rate;
            rate.value = (rgbFrameMax_ - rgbFrame_) << 12;
            rate /= rgbFrameMax_;
            setPaletteRate(r, g, b, rate);
            break;
        }
        }
    }
    rgbFrame_--;
}

THUMB void TownCharacterBase::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
}

THUMB void TownCharacterBase::changeAlpha()
{
    static int fadeData[10] = {10, 9, 9, 8, 8, 7, 6, 4, 2, 0};
    static int blinkFrame[6] = {7, 6, 6, 5, 4, 3};
    switch (changeAlphaType_) {
    case CHANGE_FADE_IN1:
    case CHANGE_FADE_OUT1: {
        int index = dss::clamp<int>(0, alphaCounter_ * 10 / alphaFrame_, 9);
        unsigned char fadeIn = changeAlphaType_ == CHANGE_FADE_IN1 ? 1 : 0;
        unsigned char alpha;
        if (fadeIn) {
            alpha = fadeData[9 - index] * fadeAlpha_ / 10;
        } else {
            alpha = fadeData[index] * fadeAlpha_ / 10;
        }
        remoteAlpha_ = alpha;
        remoteAlpha_ = status::BaseStatus::getClampValue(0, remoteAlpha_, (unsigned char)fadeAlpha_);
        setAlpha(remoteAlpha_);
        break;
    }
    case CHANGE_FADE_IN2:
    case CHANGE_FADE_OUT2: {
        int prevIndex = (alphaCounter_ - 1) * 6 / alphaFrame_;
        int index = dss::clamp<int>(0, alphaCounter_ * 6 / alphaFrame_, 5);
        unsigned char setA = changeAlphaType_ == CHANGE_FADE_IN2 ? fadeAlpha_ : 0;
        unsigned char resetA = changeAlphaType_ == CHANGE_FADE_IN2 ? 0 : fadeAlpha_;
        if (blinkCounter_ == blinkFrame[index] || prevIndex != index) {
            blinkCounter_ = 0;
            setAlpha(setA);
        }
        if (blinkCounter_ == 0) {
            setAlpha(setA);
        } else if (blinkCounter_ == 3) {
            setAlpha(resetA);
        }
        blinkCounter_++;
        break;
    }
    case CHANGE_LINEARLY:
        remoteAlpha_ += alphaAdd_;
        remoteAlpha_ = status::BaseStatus::getClampValue(0, remoteAlpha_, (unsigned char)fadeAlpha_);
        setAlpha(remoteAlpha_);
        if (remoteAlpha_ == 0 || remoteAlpha_ == fadeAlpha_) {
            script_.isEnd = 1;
            alphaAdd_ = 0;
        }
        break;
    }
    if (alphaCounter_ >= alphaFrame_) {
        switch (changeAlphaType_) {
        case CHANGE_FADE_OUT1:
        case CHANGE_FADE_OUT2:
            setDisplay(0);
            break;
        }
        changeAlphaType_ = CHANGE_NONE;
    }
    alphaCounter_++;
}

THUMB void TownCharacterBase::execPursueMove()
{
    if (moveData_.counter >= 60) {
        moveData_.counter = 0;
    }
    if (moveData_.counter >= 30) {
        moveData_.counter++;
        return;
    }
    static dss::Fix32 length2(0xb33);
    dss::Fix32Vector3 oldPos = getPosition();
    int drawCharaCount = TownPlayerManager::getSingleton()->getPartyCount();
    dss::Fix32Vector3 vec = (TownPlayerManager::getSingleton()->party_.getMemberPosition(drawCharaCount) - oldPos);
    if (vec.lengthsq() < fixLen * fixLen) {
        return;
    }
    dss::Fix32Vector3 vec2 = (TownPlayerManager::getSingleton()->getPosition() - oldPos);
    if (collFlag_ == 1) {
        if (vec2.lengthsq() < length2 * length2) {
            return;
        }
    }
    short idx = getDir();
    if (moveData_.counter % 60 < 30 && (getDisplayFrame() & 1)) {
        vec.normalize();
        dss::Fix32Vector3 newPos = oldPos + vec * moveData_.speed;
        TownStageManager::getSingleton()->characoterColl(oldPos, newPos, TownPlayerAction::collR, &newPos, 3);
        setPosition(newPos);
        vec = newPos - oldPos;
        TownActionCalculate::getIdxByVec(idx, vec);
        setDir(idx);
    }
    moveData_.counter++;
}

THUMB void TownCharacterBase::checkMoveColl(dss::Fix32Vector3& pos1, dss::Fix32Vector3& pos2, dss::Fix32& ret, dss::Fix32& min)
{
    dss::Fix32 temp = ret;
    if (TownStageManager::getSingleton()->stage_.collCrossCheckPoly(pos1, pos2, &temp, 1) == -1) {
        return;
    }
    if (!(temp < min)) {
        return;
    }
    min = temp;
    ret = temp;
    if (ret <= TownPlayerAction::townCharaPreR) {
        moveData_.vector[3].vz.value = 0;
        moveData_.vector[3].vy.value = 0;
        return;
    }
    moveData_.vector[3].vy = (ret - TownPlayerAction::townCharaPreR) / moveData_.speed;
    moveData_.vector[3].vz.value = moveData_.vector[3].vy.value / 4096;
}

THUMB void TownCharacterBase::execAreaMove()
{
    if (moveData_.counter == 80) {
        moveData_.counter = 0;
    }
    static const dss::Fix32 Len(0x2800);
    if (moveData_.counter == 0) {
        unsigned char param = dssrand::rand(4);
        int dir = TownActionCalculate::getIdxByParam(param);
        setDir(dir);
        moveData_.vector[3].vx.value = dir;
        moveData_.vector[2] = TownActionCalculate::getParamVec(param);
        data_.flag.flag_ &= ~0x200;
        if (stageColl_ & 1) {
            data_.flag.flag_ |= 0x200;
            moveData_.vector[3].vz.value = 35;
            dss::Fix32Vector3 add;
            add = TownActionCalculate::getParamVec(param - 1 < 0 ? 3 : param - 1);
            dss::Fix32Vector3 pos1 = data_.position + add * TownPlayerAction::collR;
            dss::Fix32Vector3 pos2 = pos1 + moveData_.vector[2] * (moveData_.speed * 40 + TownPlayerAction::townCharaPreR);
            pos1.vy += TownPlayerAction::collR;
            pos2.vy += TownPlayerAction::collR;
            dss::Fix32 retLen = Len;
            dss::Fix32 tempLen = Len;
            checkMoveColl(pos1, pos2, retLen, tempLen);
            add = TownActionCalculate::getParamVec(param + 1 > 3 ? 0 : param + 1);
            pos1 = data_.position + add * TownPlayerAction::collR;
            pos2 = pos1 + moveData_.vector[2] * (moveData_.speed * 40 + TownPlayerAction::townCharaPreR);
            pos1.vy += TownPlayerAction::collR;
            pos2.vy += pos1.vy;
            checkMoveColl(pos1, pos2, retLen, tempLen);
            pos1 = data_.position;
            pos2 = pos1 + moveData_.vector[2] * (moveData_.speed * 40 + TownPlayerAction::townCharaPreR);
            pos1.vy += TownPlayerAction::collR;
            pos2.vy = pos1.vy;
            checkMoveColl(pos1, pos2, retLen, tempLen);
        }
        moveData_.vector[2] *= moveData_.speed;
    }
    if (moveData_.counter < 35) {
        dss::Fix32Vector3 oldPos = getPosition();
        dss::Fix32Vector3 newPos = oldPos + moveData_.vector[2];
        if (moveData_.vector[0].vx > newPos.vx || moveData_.vector[0].vz > newPos.vz ||
            moveData_.vector[1].vx < newPos.vx || moveData_.vector[1].vz < newPos.vz) {
            moveData_.counter++;
            return;
        }
        if ((bool)(data_.flag.flag_ & 0x200) && moveData_.counter >= moveData_.vector[3].vz.value) {
            moveData_.counter++;
            return;
        }
        if ((areaCheck_ == 1 && (bool)(data_.flag.flag_ & 1) == true) || areaCheck_ == 0) {
            dss::Fix32Vector3 vec1 = (TownPlayerManager::getSingleton()->getPosition() - newPos);
            if (vec1.lengthsq().value < ((TownPlayerAction::townCharaR * TownPlayerAction::townCharaR) * 4).value + 0x190) {
                dss::Fix32Vector3 vec2 = moveData_.vector[2];
                dss::Fix32 dot = vec1 * vec2;
                if (dot > dss::Fix32(0L)) {
                    moveData_.counter++;
                    return;
                }
            }
        }
        if (stageColl_ & 2) {
            TownStageManager::getSingleton()->characoterColl(oldPos, newPos, TownPlayerAction::collR, &newPos, 2);
        }
        setPosition(newPos);
        if (stageColl_ & 4) {
            if (TownCharacterManager::getSingleton()->charaToCharaColl(this, 0, 0) == 1) {
                setPosition(oldPos);
                moveData_.counter++;
                return;
            }
        }
        if (!(bool)(data_.flag.flag_ & 8)) {
            setDir(moveData_.vector[3].vx.value);
        }
    }
    moveData_.counter++;
}

THUMB void TownCharacterBase::execRootMove()
{
}

THUMB void TownCharacterBase::setMoveToParty()
{
    moveType_ = MOVE_TYPE_TO_PARTY;
    dss::Fix32Vector3 target1;
    switch (script_.num[0]) {
    case 0:
        moveType_ = MOVE_TYPE_NONE;
        return;
    case 1:
        script_.node[2] = script_.node[1];
        script_.node[1].vz = script_.node[0].vz;
        break;
    case 2:
        script_.node[2] = script_.node[1];
        script_.node[1].vx = script_.node[0].vx;
        break;
    default:
        moveType_ = MOVE_TYPE_NONE;
        return;
    }
    dss::Fix32 length0 = ((script_.node[1] - script_.node[0])).length();
    dss::Fix32 length1 = ((script_.node[2] - script_.node[1])).length();
    int tempFrame = script_.frame;
    script_.num[1] = tempFrame * (length1 / (length0 + length1)).value / 4096;
    script_.frame = tempFrame * (length0 / (length0 + length1)).value / 4096;
}

THUMB void TownCharacterBase::setNextMoveToParty()
{
    script_.node[1] = script_.node[2];
    script_.node[0] = data_.position;
    script_.frame = script_.num[1];
    script_.counter = 0;
    moveType_ = MOVE_TYPE_NONE;
}

THUMB void TownCharacterBase::setSimpleMove()
{
    if (moveType_ != MOVE_TYPE_TO_PARTY) {
        moveType_ = MOVE_TYPE_SIMPLE_MOVE;
    }
    simpleMove_.setActionMove(script_.node[0], script_.node[1]);
    simpleMove_.setMoveFrame(script_.frame);
    short idx = getDir();
    dss::Fix32Vector3 dirVec = script_.node[1] - script_.node[0];
    TownActionCalculate::getIdxByVec(idx, dirVec);
    moveIdx_ = idx;
}

THUMB void TownCharacterBase::setSimpleRot(short idx, int frame, int mode)
{
    data_.flag.flag_ |= 0x10;
    dss::Vector3<short> start;
    dss::Vector3<short> end;
    start.set(0, 0, 0);
    end.set(0, 0, 0);
    start.vy = getDir();
    end.vy = idx;
    simpleMove_.setActionRot(start, end);
    simpleMove_.setRotFrame(frame, mode);
}

THUMB void TownCharacterBase::setJumpMove(dss::Fix32Vector3 endPos, int frame)
{
    moveType_ = MOVE_TYPE_JUMP;
    dss::Fix32Vector3& position = data_.position;
    dss::Fix32Vector3 pos = position;
    simpleMove_.setJumpMove(pos, endPos, frame);
    script_.isEnd = 0;
}

THUMB void TownCharacterBase::jumpMove()
{
    dss::Fix32Vector3& position = data_.position;
    dss::Fix32Vector3 pos = position;
    simpleMove_.execMove(pos);
    if (simpleMove_.moveUpdate() == 1) {
        moveType_ = MOVE_TYPE_NONE;
        script_.isEnd = 1;
    }
    setPosition(pos);
}

THUMB void TownCharacterBase::setLockRot(int lockRot)
{
    if (lockRot == 1) {
        data_.flag.flag_ |= 8;
    } else {
        data_.flag.flag_ &= ~8;
    }
}

THUMB void TownCharacterBase::setPosing(int index)
{
    if (index == data_.charaIndex) {
        restorePose();
    } else {
        changePose(index);
    }
}

THUMB void TownCharacterBase::setMotion(int index, int flag)
{
}

THUMB bool TownCharacterBase::isMotion()
{
    return false;
}

THUMB void TownCharacterBase::setMovePassive()
{
    static const dss::Fix32 passiveSpeed(0x19a);
    moveType_ = MOVE_TYPE_PASSIVE;
    moveData_.frame = 0;
    moveData_.counter = 0;
    moveData_.speed = passiveSpeed;
}

// DQV: moves a pushed object (pos) one step along dir, away from the one
// pushing it (from), or the other way when that is blocked
THUMB void TownCharacterBase::unkfunc_dqv_0213931c(dss::Fix32Vector3& pos, dss::Fix32Vector3& from, dss::Fix32Vector3& dir)
{
    int poly = -1;
    dss::Fix32 speed;
    dss::Fix32Vector3 test;
    if (dir * (pos - from) >= dss::Fix32(0L)) {
        speed = moveData_.speed;
        test = pos + dir * (TownPlayerAction::collR + speed);
        if (TownStageManager::getSingleton()->getCrossPolygonOtherSurface(pos, test, 0, 0, &poly, 0, 0) <= 0) {
            pos += dir * speed;
            return;
        }
        dir *= -1;
        test = pos + dir * (TownPlayerAction::collR + speed);
        if (TownStageManager::getSingleton()->getCrossPolygonOtherSurface(pos, test, 0, 0, &poly, 0, 0) <= 0) {
            pos += dir * speed;
            return;
        }
    } else {
        dir *= -1;
        speed = moveData_.speed;
        test = pos + dir * (TownPlayerAction::collR + speed);
        if (TownStageManager::getSingleton()->getCrossPolygonOtherSurface(pos, test, 0, 0, &poly, 0, 0) <= 0) {
            pos += dir * speed;
            return;
        }
        dir *= -1;
        test = pos + dir * (TownPlayerAction::collR + speed);
        if (TownStageManager::getSingleton()->getCrossPolygonOtherSurface(pos, test, 0, 0, &poly, 0, 0) <= 0) {
            pos += dir * speed;
        }
    }
}

THUMB void TownCharacterBase::execMovePassive()
{
    if (areaCheck_ == 1 && (bool)(data_.flag.flag_ & 1) == true) {
        dss::Fix32Vector3 nowPos = getPosition();
        dss::Fix32Vector3 playerPos = g_cmnPartyInfo.position_;
        dss::Fix32Vector3 vec = nowPos - playerPos;
        vec.vy = 0L;
        if (absInt(vec.vy.value) > TownPlayerAction::townCharaR.value) {
            return;
        }
        if (vec.lengthsq() <= (TownPlayerAction::townCharaR * TownPlayerAction::townCharaR) * 4 ||
            type_ == TOWN_CHARACTER_SLEEP || type_ == TOWN_CHARACTER_MODEL) {
            moveData_.counter++;
            if (moveData_.counter % 40 > 20 || moveData_.counter % 2 != 0) {
                return;
            }
            if (TownPlayerManager::getSingleton()->player_.walkAction_.moveFlag_ == 0) {
                return;
            }
            dss::Fix32Vector3 prevPlayerPos = g_cmnPartyInfo.prev_position_;
            short idx = getDir();
            TownActionCalculate::getIdxByVec(idx, vec);
            unsigned char dir = TownActionCalculate::getParamDir4ByIdx(idx);
            vec = TownActionCalculate::getParamVec(dir);
            if (type_ == TOWN_CHARACTER_NORMAL) {
                setDir(idx);
            }
            dss::Fix32Vector3 nextPos = nowPos + vec * moveData_.speed;
            dss::Fix32Vector3 retPos;
            dss::Fix32 r = TownPlayerAction::collR;
            if (type_ == TOWN_CHARACTER_SLEEP) {
                r = TownPlayerAction::collR * 3 / 2;
            }
            int poly = TownStageManager::getSingleton()->characoterColl(nowPos, nextPos, r, &retPos, 3);
            int hitWall = 0;
            if (retPos.vx != nextPos.vx || retPos.vz != nextPos.vz) {
                hitWall = 1;
                // DQV: slide along the wall it hit
                COLL_POLY info;
                if (TownStageManager::getSingleton()->stage_.collGetPoly(poly, &info)) {
                    vec = FldStage::getFx32Vector3(info.bbox[0]) - FldStage::getFx32Vector3(info.bbox[1]);
                    vec.vy = 0L;
                    vec.normalize();
                    unkfunc_dqv_0213931c(retPos, playerPos, vec);
                    vec = retPos - playerPos;
                    vec.vy = 0L;
                    if (vec.lengthsq() <= (TownPlayerAction::collR * TownPlayerAction::collR) * 4) {
                        return;
                    }
                }
            }
            setPosition(retPos);
            dss::Fix32 len1;
            dss::Fix32 len2;
            int index1 = -1;
            int index2 = -1;
            if (TownCharacterManager::getSingleton()->charaToCharaColl(this, &len1, &index1) == 1) {
                if (hitWall == 0) {
                    // DQV: against another character, a quarter turn
                    short side = dir - 1;
                    if (side < 0) {
                        side = 3;
                    }
                    vec = TownActionCalculate::getParamVec(side);
                    unkfunc_dqv_0213931c(retPos, playerPos, vec);
                    vec = retPos - playerPos;
                    vec.vy = 0L;
                    if (vec.lengthsq() <= (TownPlayerAction::collR * TownPlayerAction::collR) * 4) {
                        setPosition(nowPos);
                        return;
                    }
                    setPosition(retPos);
                    if (TownCharacterManager::getSingleton()->charaToCharaColl(this, &len2, &index2) == 1) {
                        if (!(len1 < len2) || index1 != index2) {
                            setPosition(nowPos);
                            return;
                        }
                    }
                } else {
                    setPosition(nowPos);
                    return;
                }
            }
            if (TownExtraCollManager::getSingleton()->isInRect(retPos) == 1) {
                setPosition(nowPos);
                return;
            }
            if (type_ == TOWN_CHARACTER_SLEEP) {
                TownExtraCollManager::getSingleton()->addMoveColl(data_.ctrlNo, type_, nowPos, retPos);
            }
        }
    }
}

THUMB void TownCharacterBase::setMoveReverse()
{
    moveType_ = MOVE_TYPE_REVESE;
    moveData_.speed = TownPlayerAction::walkSpeed / 4;
}

THUMB void TownCharacterBase::execMoveReverse()
{
    dss::Fix32Vector3 playerPos = g_cmnPartyInfo.position_;
    dss::Fix32Vector3 prevPlayerPos = g_cmnPartyInfo.prev_position_;
    if ((playerPos == prevPlayerPos)) {
        return;
    }
    dss::Fix32Vector3 vec = playerPos - prevPlayerPos;
    vec.normalize();
    switch (TownActionCalculate::getParamDir4ByIdx(getDir())) {
    case 0:
    case 2:
        vec.vz *= -1;
        break;
    case 1:
    case 3:
        vec.vx *= -1;
        break;
    }
    dss::Fix32Vector3 nowPos = getPosition();
    dss::Fix32Vector3 nextPos = nowPos + vec * moveData_.speed;
    dss::Fix32Vector3 retPos;
    moveData_.counter++;
    if (checkPlayerColl(nextPos) == 1) {
        return;
    }
    TownStageManager::getSingleton()->characoterColl(nowPos, nextPos, TownPlayerAction::collR, &retPos, 3);
    if (TownCharacterManager::getSingleton()->charaToCharaColl(this, 0, 0) == 1 || retPos.vx != nextPos.vx || retPos.vz != nextPos.vz) {
        setPosition(nowPos);
        return;
    }
    setPosition(retPos);
}

THUMB void TownCharacterBase::setMoveRandom()
{
    moveType_ = MOVE_TYPE_RANDOM;
    moveData_.frame = 0;
    moveData_.counter = 0;
    moveData_.speed = TownPlayerAction::walkSpeed / 4;
}

THUMB void TownCharacterBase::execMoveRandom()
{
    switch (moveData_.counter) {
    case -1: {
        dss::Fix32Vector3 playerPos = g_cmnPartyInfo.position_;
        dss::Fix32Vector3 prevPlayerPos = g_cmnPartyInfo.prev_position_;
        if (playerPos != prevPlayerPos) {
            moveData_.counter++;
        }
        return;
    }
    case 30:
        moveData_.counter = -1;
        return;
    }
    if (moveData_.counter == 0) {
        short dir = dssrand::rand(4) << 14;
        if ((bool)(data_.flag.flag_ & 8) == false) {
            setDir(dir);
        }
        moveData_.vector[3].vx.value = dir;
        TownActionCalculate::getDirByIdx(dir, moveData_.vector[2]);
        moveData_.vector[2].normalize();
        moveData_.vector[2] *= moveData_.speed;
    }
    dss::Fix32Vector3 nowPos = getPosition();
    dss::Fix32Vector3 nextPos = nowPos + moveData_.vector[2];
    dss::Fix32Vector3 retPos;
    moveData_.counter++;
    if (checkPlayerColl(nextPos) == 1) {
        return;
    }
    TownStageManager::getSingleton()->characoterColl(nowPos, nextPos, TownPlayerAction::collR, &retPos, 3);
    if (TownCharacterManager::getSingleton()->charaToCharaColl(this, 0, 0) == 1 || retPos.vx != nextPos.vx || retPos.vz != nextPos.vz) {
        setPosition(nowPos);
        return;
    }
    setPosition(retPos);
}

THUMB bool TownCharacterBase::checkPlayerColl(dss::Fix32Vector3& newPos)
{
    dss::Fix32Vector3 vec1 = (TownPlayerManager::getSingleton()->getPosition() - newPos);
    if (vec1.lengthsq() < (TownPlayerAction::townCharaR * TownPlayerAction::townCharaR) * 4) {
        dss::Fix32Vector3 vec2 = moveData_.vector[2];
        vec2.normalize();
        vec1.normalize();
        dss::Fix32 dot = vec1 * vec2;
        if (dot > dss::Fix32(0L)) {
            return true;
        }
    }
    return false;
}

THUMB void TownCharacterBase::setSwingRoundIdx()
{
    if ((bool)(data_.flag.flag_ & 0x40) == false) {
        swingIdx_ = getDir();
    }
    data_.flag.flag_ |= 0x40;
}

THUMB void TownCharacterBase::setFadeType(int type, int frame)
{
    alphaCounter_ = 0;
    alphaFrame_ = frame;
    changeAlphaType_ = type;
    blinkCounter_ = 0;
    fadeAlpha_ = 0x1f;
    switch (changeAlphaType_) {
    case CHANGE_FADE_IN1:
    case CHANGE_FADE_IN2:
        setDisplay(1);
        setAlpha(0);
        break;
    default:
        fadeAlpha_ = getAlpha();
        break;
    }
}

THUMB bool TownCharacterBase::isEndFade()
{
    return changeAlphaType_ == CHANGE_NONE;
}

THUMB void TownCharacterBase::setChangePaletteRate(dss::Fix32Vector3& rgb, int rgbFrame)
{
    rgbChangeType_ = RGB_CHANGE1;
    addRGB = (rgb - setRGB) / rgbFrame;
    rgbFrame_ = rgbFrame;
}

THUMB void TownCharacterBase::setChangePaletteRate(unsigned char r, unsigned char g, unsigned char b, int rgbFrame)
{
    rgbChangeType_ = RGB_CHANGE2;
    setRGB.vx.value = r << 12;
    setRGB.vy.value = g << 12;
    setRGB.vz.value = b << 12;
    rgbFrame_ = rgbFrame;
    rgbFrameMax_ = rgbFrame_;
}

THUMB bool TownCharacterBase::isEndPalletRate()
{
    return rgbFrame_ == -1;
}

THUMB void TownCharacterBase::setPersonalEventLock(int flag)
{
    if (flag == 1) {
        data_.flag.flag_ |= 0x80;
    } else {
        data_.flag.flag_ &= ~0x80;
    }
}

THUMB void TownCharacterBase::setMonsterSpeak(int flag)
{
    if (flag == 1) {
        data_.flag.flag_ |= 0x100;
    } else {
        data_.flag.flag_ &= ~0x100;
    }
}

THUMB void TownCharacterBase::setMoveBigRock()
{
}

THUMB void TownCharacterBase::execMoveBigRock()
{
}

THUMB void TownCharacterBase::setMapUid(int uid)
{
}

THUMB void TownCharacterBase::resetTalk()
{
    data_.flag.flag_ &= ~2;
    data_.flag.flag_ &= ~1;
    data_.flag.flag_ &= ~4;
    if (data_.flag.flag_ & 0x4000) {
        unk_dqv_158 = 0;
    }
}

THUMB bool TownCharacterBase::getSpeak()
{
    return (bool)(data_.flag.flag_ & 1);
}

THUMB void TownCharacterBase::setSpeak(int flag)
{
    if (flag == 1) {
        data_.flag.flag_ |= 1;
    } else {
        data_.flag.flag_ &= ~1;
    }
}

THUMB bool TownCharacterBase::getTalked()
{
    return (bool)(data_.flag.flag_ & 2);
}

THUMB void TownCharacterBase::setTalked(int flag)
{
    if (flag == 1) {
        data_.flag.flag_ |= 2;
    } else {
        data_.flag.flag_ &= ~2;
    }
}

THUMB void TownCharacterBase::setCounterTalk(int flag)
{
    if (flag == 1) {
        data_.flag.flag_ |= 4;
    } else {
        data_.flag.flag_ &= ~4;
    }
}

THUMB bool TownCharacterBase::getCounterTalk()
{
    return (bool)(data_.flag.flag_ & 4);
}

THUMB bool TownCharacterBase::isRotEnd()
{
    return !(bool)(data_.flag.flag_ & 0x10);
}

THUMB void TownCharacterBase::setSwingRound(int flag)
{
    if (flag == 1) {
        data_.flag.flag_ |= 0x20;
    } else {
        data_.flag.flag_ &= ~0x20;
    }
}

THUMB void TownCharacterBase::execMoveWait()
{
    waitCounter_--;
}

THUMB void TownCharacterBase::setRotFrame(int frame, short idx, int flag, int typeA)
{
    data_.flag.flag_ |= 0x10;
    dss::Vector3<short> start(0, getDir(), 0);
    short r;
    if (flag == 0) {
        r = -idx;
    } else {
        r = idx;
    }
    dss::Vector3<short> rot(0, r, 0);
    simpleMove_.setSimpleRot(start, rot, frame);
    if (typeA == 1) {
        data_.flag.flag_ |= 0x400;
    }
}

THUMB bool TownCharacterBase::isRotFrameEnd()
{
    if ((bool)(data_.flag.flag_ & 0x400) == true) {
        data_.flag.flag_ &= ~0x400;
        return true;
    }
    return isRotEnd();
}

THUMB void TownCharacterBase::setVoice(int voice)
{
    if (voice == cmn::TalkSoundManager::MESSAGESOUND_STOP) {
        data_.flag.flag_ &= ~0x800;
        return;
    }
    data_.flag.flag_ |= 0x800;
    voice_ = (cmn::TalkSoundManager::MESSAGESOUND)voice;
}

THUMB bool TownCharacterBase::checkVoice()
{
    return (bool)(data_.flag.flag_ & 0x800);
}

THUMB cmn::TalkSoundManager::MESSAGESOUND TownCharacterBase::getVoice()
{
    return voice_;
}

THUMB void TownCharacterBase::setPaletteRate(unsigned char r, unsigned char g, unsigned char b, dss::Fix32 rate)
{
}

THUMB void TownCharacterBase::setPalletRate(dss::Fix32 rate)
{
}

// DQV: follow a map object (move type 12, unkfunc_dqv_0213a028): at its
// position plus offset; face 0: the way it moves, 1: as the object faces,
// 2: as it was
THUMB void TownCharacterBase::unkfunc_dqv_02139fd8(int uid, dss::Fix32Vector3& offset, int face)
{
    script_.num[3] = uid;
    script_.node[3] = offset;
    moveType_ = MOVE_TYPE_FOLLOW_MAP_UID;
    switch (face) {
    case 0:
        data_.flag.flag_ |= 0x1000;
        break;
    case 1:
        data_.flag.flag_ |= 0x2000;
        break;
    case 2:
        data_.flag.flag_ &= ~0x1000;
        data_.flag.flag_ &= ~0x2000;
        break;
    }
}

THUMB void TownCharacterBase::unkfunc_dqv_0213a028()
{
    dss::Fix32Vector3& position = data_.position;
    dss::Fix32Vector3 oldPos = position;
    dss::Fix32Vector3 pos = TownStageManager::getSingleton()->getMapUidPos(script_.num[3]);
    pos += script_.node[3];
    setPosition(pos);
    if (data_.flag.flag_ & 0x1000) {
        short idx = getDir();
        dss::Fix32Vector3 vec = pos - oldPos;
        TownActionCalculate::getIdxByVec(idx, vec);
        setDir(idx);
    }
    if (data_.flag.flag_ & 0x2000) {
        dss::Fix32Vector3 rot = TownStageManager::getSingleton()->getMapUidRot(script_.num[3]);
        setDir(rot.vy.value);
    }
}

THUMB void TownCharacterBase::unkfunc_dqv_0213a0cc(int flag, int talk)
{
    if (flag == 1) {
        m_talk_enable = talk;
        data_.flag.flag_ |= 0x4000;
    } else {
        data_.flag.flag_ &= ~0x4000;
    }
}


THUMB void TownCharacterBase::unkfunc_dqv_0213a0f4()
{
    if (unk_dqv_158 == 2) {
        setPosition(unk_dqv_114);
        simpleMove_.moveCounter_--;
        simpleMove_.flags_ |= 1;
    } else {
        unk_dqv_158 = 1;
    }
}

THUMB void TownCharacterBase::unkfunc_dqv_0213a12c(int flag)
{
    if (flag == 1) {
        data_.flag.flag_ |= 0x8000;
    } else {
        data_.flag.flag_ &= ~0x8000;
    }
}

static const int resetValue = 0;

void TownCharacterBase::unkfunc_resetStatics()
{
    const int& value = resetValue;
    allEventLock_ = value;
    monsterTalk_ = value;
}

#if 0  // not in DQV: never used, its linker removed it
THUMB void TownCharacterBase::execVanish()
{
    int cycle = script_.num[0];
    if (script_.counter % cycle < cycle / 2) {
        setDisplay(0);
    } else {
        setDisplay(1);
    }
    if (++script_.counter >= script_.frame) {
        setDisplay(1);
        script_.isEnd = 1;
    }
}

THUMB bool TownCharacterBase::checkMonsterSpeak()
{
    return (bool)(data_.flag.flag_ & 0x100);
}

THUMB void TownCharacterBase::setEnableLockWait(int frame)
{
    waitCounter_ = frame;
    moveType_ = MOVE_TYPE_WAIT;
}

THUMB bool TownCharacterBase::isMoveWaitEnd()
{
    return waitCounter_ <= 0;
}

THUMB void TownCharacterBase::setMotionLock(int flag)
{
    if (flag == 1) {
        data_.flag.flag_ |= 0x400;
        setAnimation(0);
    } else {
        data_.flag.flag_ &= ~0x400;
        setAnimation(1);
    }
}

THUMB bool TownCharacterBase::isMotionLock()
{
    return (bool)(data_.flag.flag_ & 0x400);
}

THUMB void TownCharacterBase::setSurechigaiMapNo(int no)
{
    mapNo_ = no;
}

THUMB int TownCharacterBase::getSurechigaiMapNo()
{
    return mapNo_;
}
#endif
