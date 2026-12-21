// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/character/TownCharacterManager.cpp, changed to DQV's
#include "ov000/town/TownCharacterManager.hpp"
#include "main/dss/Display.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownExtraCollManager.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/Commands/TownCommand.hpp"
#include "main/dss/Camera.hpp"
#include "ov003/btl/BattleActorAnimation.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include <nitro/fx/fx_atan.h>
#include "main/dss/ScreenPosition.hpp"
#include "main/data/LevelData.hpp"

THUMB TownCharacterManager::TownCharacterManager()
{
}

THUMB TownCharacterManager* TownCharacterManager::getSingleton()
{
    static TownCharacterManager m_singleton;
    return &m_singleton;
}

THUMB TownCharacterManager::~TownCharacterManager()
{
}

THUMB void TownCharacterManager::initialize()
{
    characterStorage.initialize();
    TownCharacterBase::areaCheck_ = 0;
}

THUMB void TownCharacterManager::terminate()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i]) {
            cleanup(i);
        }
    }
    characterStorage.terminate();
}

THUMB void TownCharacterManager::execute()
{
    getDisplayFrame();
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i]) {
            character_[i]->execute();
        }
    }
    TownCharacterBase::areaCheck_ = 0;
    resetCharaTalk();
}

THUMB int TownCharacterManager::setup(TOWN_CHARACTER& chara)
{
    int result = -1;
    int data = g_charaData.find(chara.charaIndex);
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] == 0) {
            if (CharaData::get(data)->getType() == TownCharacterBase::TOWN_CHARACTER_MODEL && CharaData::get(data)->getKind() == 1) {
                CharaData::get(data)->setType(TownCharacterBase::TOWN_CHARACTER_FURNITURE);
            }
            character_[i] = characterStorage.getContainer(CharaData::get(data)->getType());
            character_[i]->charaData_ = data;
            character_[i]->render_ = &TownSystem::getSingleton()->renderPart_;
            character_[i]->camera_ = &TownCamera::getSingleton()->camera_.m_camera0;
            character_[i]->setup(chara);
            character_[i]->type_ = CharaData::get(data)->getType() == TownCharacterBase::TOWN_CHARACTER_SLEEP
                                       ? TownCharacterBase::TOWN_CHARACTER_NORMAL
                                       : CharaData::get(data)->getType();
            character_[i]->data_.ctrlNo = i;
            character_[i]->setMonsterSpeak(TownCharacterBase::monsterTalk_);
            if (data_020d46f8[1] && CharaData::get(data)->getType() == TownCharacterBase::TOWN_CHARACTER_SLEEP) {
                character_[i]->unkVirtual_50(1, 1);
            }
            result = i;
            break;
        }
    }
    townCharacterCount_++;
    int type = character_[result]->type_;
    if (type == TownCharacterBase::TOWN_CHARACTER_MONSTER ||
        (unsigned int)(type - TownCharacterBase::TOWN_CHARACTER_MODEL) <= 1) {
        TownExtraCollManager::getSingleton()->addCharacterColl(result, type);
    }
    return result;
}

THUMB void TownCharacterManager::draw()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i]) {
            character_[i]->draw();
        }
    }
}

THUMB void TownCharacterManager::requestCharacterReload()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i]) {
            character_[i]->requestReload();
        }
    }
}

THUMB void TownCharacterManager::setPosing(int index, int pose)
{
    character_[index]->setPosing(pose);
}

THUMB bool TownCharacterManager::isCharacter(int index)
{
    return character_[index] != 0;
}

THUMB void TownCharacterManager::cleanup(int index)
{
    townCharacterCount_--;
    if (character_[index]->type_ == TownCharacterBase::TOWN_CHARACTER_NORMAL) {
        characterStorage.restoreContainer(TownCharacterBase::TOWN_CHARACTER_SLEEP);
    } else {
        characterStorage.restoreContainer(character_[index]->type_);
    }
    character_[index]->cleanup();
    character_[index]->data_.enable = 0;
    character_[index] = 0;
}

THUMB void TownCharacterManager::setPlayerDirection(int index)
{
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32Vector3 target = getPosition(index);
    dss::Fix32Vector3 dir = pos - target;
    dir.normalize();
    character_[index]->setSwingRoundIdx();
    setRotate(index, FX_Atan2Idx(dir.vx.value, dir.vz.value));
}

THUMB dss::Fix32Vector3& TownCharacterManager::getPosition(int index)
{
    return character_[index]->data_.position;
}

THUMB void TownCharacterManager::setRotate(int index, int rot)
{
    character_[index]->setDir(rot);
}

THUMB void TownCharacterManager::setRotate(int index, dss::Vector3<short>& rot)
{
    character_[index]->setRotation(rot);
}

THUMB void TownCharacterManager::setTalkedArea(int index, int flag)
{
    character_[index]->setSpeak(flag);
}

THUMB void TownCharacterManager::setTalked(int index, int flag)
{
    character_[index]->setTalked(flag);
}

THUMB bool TownCharacterManager::isTalked(int index)
{
    return character_[index]->getTalked();
}

THUMB void TownCharacterManager::setShadow(int index, int flag)
{
    character_[index]->setShadow(flag);
}

THUMB void TownCharacterManager::setAnimation(int index, int flag)
{
    character_[index]->setAnimation(flag);
}

THUMB void TownCharacterManager::setWriggleCharacter(int index, int flag)
{
    character_[index]->setWriggleCharacter(flag);
}

THUMB void TownCharacterManager::setNearCharacter(int index, int flag)
{
    character_[index]->setNearCharacter(flag);
}

THUMB void TownCharacterManager::setDisplay(int index, int flag)
{
    character_[index]->setDisplay(flag);
    character_[index]->setCollFlag(flag);
    int type = character_[index]->type_;
    switch (type) {
    case TownCharacterBase::TOWN_CHARACTER_MONSTER:
    case TownCharacterBase::TOWN_CHARACTER_MODEL:
        if (flag == 1) {
            TownExtraCollManager::getSingleton()->addCharacterColl(index, type);
        } else {
            TownExtraCollManager::getSingleton()->resetCharaColl(index, TownCharacterBase::TOWN_CHARACTER_MONSTER);
        }
        break;
    case TownCharacterBase::TOWN_CHARACTER_SLEEP:
        if (flag == 1) {
            TownExtraCollManager::getSingleton()->addCharacterColl(index, TownCharacterBase::TOWN_CHARACTER_SLEEP);
        } else {
            TownExtraCollManager::getSingleton()->resetCharaColl(index, TownCharacterBase::TOWN_CHARACTER_NORMAL);
        }
        break;
    }
}

THUMB void TownCharacterManager::setAlpha(int index, unsigned char alpha)
{
    character_[index]->setAlpha(alpha);
}

THUMB void TownCharacterManager::setPosition(int index, dss::Fix32Vector3& pos)
{
    character_[index]->setPosition(pos);
}

THUMB void TownCharacterManager::setSleepCharacter(int index, int flag)
{
    if (flag == 1) {
        if (character_[index]->type_ != TownCharacterBase::TOWN_CHARACTER_SLEEP && character_[index]->getCollFlag() == 1 && character_[index]->isDisplay() == 1) {
            TownExtraCollManager::getSingleton()->addSleepChara(index);
        }
    } else {
        if (character_[index]->type_ == TownCharacterBase::TOWN_CHARACTER_SLEEP && character_[index]->getCollFlag() == 1) {
            TownExtraCollManager::getSingleton()->resetCharaColl(index, TownCharacterBase::TOWN_CHARACTER_NORMAL);
        }
    }
    character_[index]->setMonsterSpeak(flag);
    character_[index]->setSleepCharacter(flag);
}

THUMB void TownCharacterManager::setCollFlag(int index, int flag)
{
    if (flag == 1) {
        if (character_[index]->type_ == TownCharacterBase::TOWN_CHARACTER_SLEEP && character_[index]->getCollFlag() == 0) {
            TownExtraCollManager::getSingleton()->addSleepChara(index);
        } else {
            TownCharacterBase* p = character_[index];
            if (p->type_ == TownCharacterBase::TOWN_CHARACTER_MONSTER) {
                TownExtraCollManager::getSingleton()->addCharacterColl(index, p->data_.charaIndex);
            }
        }
    } else {
        if (character_[index]->type_ == TownCharacterBase::TOWN_CHARACTER_SLEEP && character_[index]->getCollFlag() == 1) {
            TownExtraCollManager::getSingleton()->resetCharaColl(index, TownCharacterBase::TOWN_CHARACTER_NORMAL);
        } else if (character_[index]->type_ == TownCharacterBase::TOWN_CHARACTER_MONSTER) {
            TownExtraCollManager::getSingleton()->resetCharaColl(index, TownCharacterBase::TOWN_CHARACTER_MONSTER);
        }
    }
    character_[index]->setCollFlag(flag);
}

THUMB int TownCharacterManager::getDirection(int index)
{
    return character_[index]->getDir();
}

THUMB void TownCharacterManager::resetCharaTalk()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i]) {
            character_[i]->resetTalk();
        }
    }
}

THUMB bool TownCharacterManager::isCharacterInRange(dss::Fix32Vector3& pos, dss::Fix32& rangeSq)
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] && character_[i]->isDisplay()) {
            if ((character_[i]->data_.position - pos).lengthsq() <= rangeSq) {
                return true;
            }
        }
    }
    return false;
}

THUMB bool TownCharacterManager::charaToCharaColl(TownCharacterBase* chara, dss::Fix32* lengthSq, int* index)
{
    dss::Fix32Vector3 vec;
    dss::Fix32 RR = TownPlayerAction::collR * TownPlayerAction::collR * 4;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        TownCharacterBase* p = character_[i];
        if (p && (p->stageColl_ & 4) && p != chara && p->isDisplay() == 1) {
            vec = character_[i]->data_.position - chara->data_.position;
            if (vec.vy > dss::Fix32(1L)) {
                continue;
            }
            vec.vy = 0L;
            if (vec.lengthsq() <= RR) {
                if (lengthSq) {
                    *lengthSq = vec.lengthsq();
                }
                if (index) {
                    *index = i;
                }
                return true;
            }
        }
    }
    return false;
}

THUMB void TownCharacterManager::characterColl(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 r)
{
    dss::Fix32Vector3 vec;
    TownCharacterBase::areaCheck_ = 1;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] && character_[i]->isDisplay()) {
            dss::Fix32Vector3& target = character_[i]->data_.position;
            vec = target - nowPos;
            if (absInt(vec.vx.value) > 0x1000 || absInt(vec.vz.value) > 0x1000 || absInt(vec.vy.value) > 0x1000) {
                continue;
            }
            vec.vy = 0L;
            if (vec.lengthsq() <= TownPlayerAction::talkRR) {
                character_[i]->setSpeak(1);
            }
            if (character_[i]->getCollFlag() && character_[i]->getSpeak() && character_[i]->type_ != TownCharacterBase::TOWN_CHARACTER_SLEEP) {
                TownActionCalculate::crossCheck(nowPos, nextPos, target, r);
            }
        }
    }
}

THUMB bool TownCharacterManager::searchCharacter(dss::Fix32Vector3& pos, dss::Fix32Vector3& vecN, dss::Fix32 ctrLen, int polyNo, int farTalk)
{
    dss::Fix32 len(0x800);
    dss::Fix32Vector3 vec;
    bool found = false;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] && character_[i]->isDisplay()) {
            dss::Fix32Vector3& target = character_[i]->data_.position;
            vec = target - pos;
            if (polyNo != -1) {
                if (TownStageManager::getSingleton()->isPolyFacePosition(polyNo, target, len) == 1) {
                    dss::Fix32Vector3 normal;
                    TownStageManager::getSingleton()->getPolyDirection(normal, polyNo);
                    vec.normalize();
                    if ((vec * normal).value > 0xddb) {
                        character_[i]->setSpeak(1);
                        character_[i]->setCounterTalk(1);
                        found = true;
                    }
                }
            }
            if (farTalk == 1) {
                if (vec.lengthsq() <= ctrLen * ctrLen) {
                    vec.normalize();
                    if ((vec * vecN).value > 0xddb) {
                        character_[i]->setSpeak(1);
                        character_[i]->setCounterTalk(1);
                        found = true;
                    }
                }
            }
        }
    }
    return found;
}

THUMB bool TownCharacterManager::checkTalkingNearCharacter(dss::Fix32Vector3& pos, short dirIdx, int searchObject)
{
    dss::Fix32Vector3 playerDir;
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 target;
    dss::Fix32Vector3 tempPos;
    dss::Fix32 tempDot;
    dss::Fix32 dot;
    TownActionCalculate::getDirByIdx(dirIdx, playerDir);
    int charNo = -1;
    dot.value = 0xb50;
    dss::Fix32 tempLen2;
    tempLen2.value = 0x7fffffff;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] && character_[i]->getSpeak()) {
            target = character_[i]->data_.position;
            vec = target - pos;
            vec.vy = 0L;
            if (vec.lengthsq() < tempLen2) {
                dss::Fix32Vector3 tvec(vec);
                tvec.normalize();
                tempDot = tvec * playerDir;
                if (dot < tempDot) {
                    charNo = i;
                    tempLen2 = vec.lengthsq();
                    tempPos = target;
                }
            }
        }
    }
    if (charNo != -1) {
        // DQV: these characters are not talked to from here
        switch (character_[charNo]->data_.charaIndex) {
        case 0x57:
        case 0x5a:
        case 0x5b:
        case 0x8c:
            return false;
        }
        dss::Fix32 unused;
        if (character_[charNo]->getCounterTalk() == 1 || character_[charNo]->type_ == TownCharacterBase::TOWN_CHARACTER_SLEEP) {
            if (TownStageManager::getSingleton()->checkCrossNum(pos, tempPos, 1) == 0) {
                character_[charNo]->setCounterTalk(0);
            }
            character_[charNo]->setTalked(1);
            return true;
        } else if (TownStageManager::getSingleton()->checkCrossNumCheckUnder(pos, tempPos, 1) == 0) {
            character_[charNo]->setTalked(1);
            return true;
        }
    }
    return false;
}

THUMB void TownCharacterManager::setCharaAnim(int index, short count)
{
    character_[index]->setAnimation(1);
    character_[index]->animCounter_ = count;
}

THUMB void TownCharacterManager::eventLockAllChraraAnim()
{
    BillboardCharacter::setAllCharaAnim(0);
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i]) {
            character_[i]->setAnimation(2);
        }
    }
}

THUMB int TownCharacterManager::getCharaIndex(int index)
{
    if (character_[index]) {
        return character_[index]->data_.charaIndex;
    }
    return -1;
}

THUMB void TownCharacterManager::restoreCharacterAnim()
{
    BillboardCharacter::setAllCharaAnim(1);
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i]) {
            character_[i]->setAnimation(1);
        }
    }
}

THUMB void TownCharacterManager::setAllEventLock(int flag)
{
    TownCharacterBase::allEventLock_ = flag;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i]) {
            character_[i]->setPersonalEventLock(flag);
        }
    }
}

THUMB void TownCharacterManager::setCharaAlpha(int charaIndex, unsigned char alpha)
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] && charaIndex == character_[i]->data_.charaIndex) {
            character_[i]->setAlpha(alpha);
        }
    }
}

THUMB void TownCharacterManager::cleanupChara(int charaIndex)
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] && charaIndex == character_[i]->data_.charaIndex) {
            cleanup(i);
        }
    }
}

THUMB void TownCharacterManager::setCopyPlayerChara(int index, dss::Fix32Vector3& pos, short idx, int charNo)
{
    if (character_[index] == 0) {
        return;
    }
    character_[index]->setPosition(pos);
    character_[index]->setDir(idx);
    character_[index]->changePose(charNo);
    character_[index]->setDisplay(1);
}

THUMB bool TownCharacterManager::checkIkadaTalk(dss::Fix32Vector3& target, dss::Fix32Vector3& dir)
{
    int charNo = -1;
    dss::Fix32Vector3 vec;
    dss::Fix32 farTargetsq = TownPlayerAction::collR * TownPlayerAction::collR * 3;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] && character_[i]->isDisplay()) {
            vec = target - character_[i]->data_.position;
            vec.vy = 0L;
            dss::Fix32Vector3 tvec(vec);
            tvec.normalize();
            if (vec.lengthsq() < farTargetsq) {
                farTargetsq = vec.lengthsq();
                charNo = i;
            }
        }
    }
    if (charNo != -1) {
        character_[charNo]->setSpeak(1);
        character_[charNo]->setCounterTalk(1);
        character_[charNo]->setTalked(1);
        return true;
    }
    return false;
}

THUMB void TownCharacterManager::checkObjectInTalk(int objectId)
{
    dss::Fix32 rangeSq(0x2400);
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i] && character_[i]->isDisplay()) {
            if (TownStageManager::getSingleton()->isObjectIn(objectId, character_[i]->data_.position) == 1) {
                dss::Fix32Vector3& target = character_[i]->data_.position;
                if ((target - TownPlayerManager::getSingleton()->getPosition()).lengthsq() < rangeSq) {
                    character_[i]->setSpeak(1);
                    character_[i]->setCounterTalk(1);
                }
            }
        }
    }
}

