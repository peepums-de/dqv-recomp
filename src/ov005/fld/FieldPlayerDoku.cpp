// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldPlayerDoku.cpp, changed to DQV's
#include "ov001/fld/FieldPlayerDoku.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/sound/SoundManager.hpp"

THUMB FieldPlayerDoku* FieldPlayerDoku::getSingleton()
{
    static FieldPlayerDoku fieldPlayerDoku;
    return &fieldPlayerDoku;
}

THUMB void FieldPlayerDoku::setup()
{
    CommonWalkDamage::setup();
    topStride_ = 16;
    partyStride_ = 13;
}

THUMB int FieldPlayerDoku::checkBarrier()
{
    return false;
}

THUMB int FieldPlayerDoku::checkPoison()
{
    return blockAttr_ == 10;
}

THUMB void FieldPlayerDoku::setPartyMemberColor(int index, int type)
{
    int color = unkfunc_dqv_ov005_02130e54()->getDamageColor(type);
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCount();
    int temp = 0;
    for (int i = 0; i < count; i++) {
        if (index == status::g_Party.getPlayerIndex(i)) {
            temp = i;
            break;
        }
    }
    if (status::g_Party.basha_ == 1 && temp > 0) {
        temp += 2;
    }
    unkfunc_dqv_ov005_02130e54()->partyDraw_.partyCharacter_[temp].setColor(color);
    if (isPlaySe() == true) {
        nextSe_ = 0;
        if (type == 1) {
            SoundManager::playSe(0x13b, 0);
        }
        seCounter_ = 0;
    } else {
        setNextSe(type);
    }
    status::g_Party.isBattleModeEnabled();
}

THUMB void FieldPlayerDoku::checkDokuDamage(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos)
{
    checkWalk(nowPos, nextPos);
}

THUMB void FieldPlayerDoku::setBlockAttr(int attr)
{
    blockAttr_ = attr;
}
