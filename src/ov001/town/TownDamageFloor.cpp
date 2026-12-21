// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownDamageFloor.cpp, changed to DQV's
// DQV adds two surface checks and an effect for a member stepping on a
// floor, and the damage check waits for execute.
#pragma ipa file
#include "ov000/town/TownDamageFloor.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/sound/SoundManager.hpp"

// DQV keeps DQIV's constant though nothing reads it (its static initializer does)
static const dss::Fix32 DAMAGE_DISTANCE(0.5f);

THUMB TownDamageFloor* TownDamageFloor::getSingleton()
{
    static TownDamageFloor townDamageFloor;
    return &townDamageFloor;
}

THUMB void TownDamageFloor::setup()
{
    topStride_ = 16;
    partyStride_ = 8;
    check_ = 0;
    CommonWalkDamage::setup();
}

THUMB int TownDamageFloor::checkBarrier()
{
    return TownStageManager::getSingleton()->getHitSurfaceIdByType(3) != -1;
}

THUMB int TownDamageFloor::checkPoison()
{
    return TownStageManager::getSingleton()->getHitSurfaceIdByType(2) != -1;
}

THUMB int TownDamageFloor::checkSurface15()
{
    return TownStageManager::getSingleton()->getHitSurfaceIdByType(15) != -1;
}

THUMB int TownDamageFloor::checkSurface9()
{
    return TownStageManager::getSingleton()->getHitSurfaceIdByType(9) != -1;
}

THUMB void TownDamageFloor::setMemberEffect(int index)
{
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->party_.getMemberPosition(index);
    short dirIdx = TownPlayerManager::getSingleton()->party_.getMemberDirIdx(index);
    dss::Fix32Vector3 vec;
    TownActionCalculate::getDirByIdx(dirIdx, vec);
    pos += vec * dss::Fix32(0x4cd);
    pos.vy += 0x19a;
    if (TownRiseupManager::getSingleton()->riseupStorage_.spriteCounter_ < 6) {
        TownRiseupManager::getSingleton()->setupSprite(0x38e, pos, 2, 0);
    }
    if (effectWait_ == -1) {
        effectWait_ = 0;
        effectOn_ = 0;
        SoundManager::playSub(0x72, 0);
    } else {
        effectOn_ = 1;
    }
}

THUMB void TownDamageFloor::setPartyMemberColor(int index, int type)
{
    int rgb = TownPlayerManager::getSingleton()->getDamageColor(type);
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCount();
    int temp = -1;
    for (int i = 0; i < count; i++) {
        if (index == status::g_Party.getPlayerIndex(i)) {
            temp = i;
            break;
        }
    }
    if (g_Stage.isBashaEnter() && status::g_Party.basha_ != 0) {
        if (temp > 0) {
            temp += 2;
        }
    }
    TownPlayerManager::getSingleton()->partyDraw_.partyCharacter_[temp].setColor(rgb);
    if (isPlaySe() == true) {
        nextSe_ = 0;
        if (type == 0) {
            SoundManager::playSe(0x13c, 0);
        } else if (type == 1) {
            SoundManager::playSe(0x13b, 0);
        } else if (type == 2) {
            SoundManager::playSe(0x13c, 0);
        } else if (type == 10) {
            SoundManager::playSub(0x72, 0);
        }
        seCounter_ = 0;
    } else {
        setNextSe(type);
    }
    status::g_Party.setBattleMode();
}

THUMB void TownDamageFloor::checkDamageFloor(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos)
{
    check_ = 1;
    nowPos_ = nowPos;
    nextPos_ = nextPos;
}

THUMB void TownDamageFloor::execute()
{
    if (check_ == 1) {
        checkWalk(nowPos_, nextPos_);
    }
    check_ = 0;
}
